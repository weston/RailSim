#include "Geometry.h"
#include "CabDetail.h"
#include <algorithm>

namespace rail {
namespace {
double ease(double x){x=std::clamp(x,0.,1.);return x*x*(3-2*x);}
void lamp(Model& m,V p,double radius,bool rear){
    m.tube(Seal,p,p+V{.042,0,0},radius*1.26,28);
    m.tube(Silver,p+V{.041,0,0},p+V{.051,0,0},radius*1.09,28);
    m.tube(rear?RedLight:Light,p+V{.05,0,0},p+V{.062,0,0},radius,28);
}
}
// Original five-row light matrix. A short route name stays readable from the platform.
void destination(Model& m,const char* text,double x,double z,double cell,double y){
    static constexpr int glyphs[][5]={
        {2,5,7,5,5},{6,5,6,5,6},{3,4,4,4,3},{6,5,5,5,6},{7,4,6,4,7},{7,4,6,4,4},
        {3,4,5,5,3},{5,5,7,5,5},{7,2,2,2,7},{1,1,1,5,2},{5,5,6,5,5},{4,4,4,4,7},
        {5,7,7,5,5},{5,7,7,7,5},{2,5,5,5,2},{6,5,6,4,4},{2,5,5,7,3},{6,5,6,5,5},
        {3,4,2,1,6},{7,2,2,2,2},{5,5,5,5,7},{5,5,5,5,2},{5,5,7,7,5},{5,5,2,5,5},
        {5,5,2,2,2},{7,1,2,4,7}};
    int count=int(std::string_view(text).size());
    m.box(Seal,{x,y,z},{.046,cell*(count*4+3),cell*7.6});
    for(int i=0;i<count;i++)for(int row=0;row<5;row++)for(int col=0;col<3;col++)
        if(glyphs[text[i]-'A'][row] & (4>>col))
            m.box(Light,{x+.024,y+cell*(i*4+col-count*2+1),z+(2-row)*cell},{.004,cell*.76,cell*.76});
}
namespace {
void conventional(Model& m,const Spec& s,bool rear){
    bool airport=s.series==Series::E259,sleep=s.series==Series::Sunrise;
    double L=s.nose(),rise=s.cabRise(),height=s.roof();
    double base=.92, lower=2.15+rise,upper=3.335+rise;
    double taper=s.series==Series::M250?.873:s.series==Series::EH500?.19:airport?.64:sleep?.52:.42;
    auto front=[&](double y,double z){
        double corner=1-std::sqrt(std::max(0.,1-std::pow(y/1.65,2)));
        double rake=(s.series==Series::M250?.733:s.series==Series::EF210?.354:s.series==Series::EH500?.143:sleep?.62:airport?.42:.235)*ease((z-lower+.35)/1.83);
        return V{-taper*corner-rake-.05*ease((1.31-z)/.38),y,z};
    };
    auto normal=[&](double y,double z){
        return (front(y+.0001,z)-front(y-.0001,z)).cross(front(y,z+.0001)-front(y,z-.0001)).unit();
    };
    const double levels[]={base,1.19,1.33,1.57,1.78,lower-.09,lower,upper,upper+.06,height-.36};
    auto widthAt=[&](int j){return 1.65*std::sin((j-32)*pi/64.);};
    for(int j=0;j<64;++j){
        double a=widthAt(j),b=widthAt(j+1),y=std::abs((a+b)*.5);
        for(int i=0;i<9;i++){
            double z=levels[i],top=levels[i+1];
            Surface mat=Body;
            if(s.locomotive()){
                mat=i==0?Iron:i==2?Stripe:i<2?Body:Paint;
                if(s.series==Series::EH500 && i>3)mat=Seal;
                if(s.series==Series::M250 && i>2)mat=Body;
            }else if(airport && y<.72)mat=Seal;
            else if(sleep && i==0)mat=Paint;
            if(i==6){
                bool glass=y<(airport?.97:sleep?1.32:1.40);
                if(glass)mat=Glazing;
                if(y<.027 || (y>1.32&&y<1.46))mat=Seal;
            }
            if(i==5||i==7)mat=Seal;
            m.smooth(mat,front(a,z),front(b,z),front(b,top),front(a,top),
                normal(a,z),normal(b,z),normal(b,top),normal(a,top));
        }
        // Roll the upper corners into the roof. The front destination panel follows the same rake.
        auto crown=[&](double u){return height-.36+.36*std::sqrt(std::max(0.,1-std::pow(u/1.65,6)));};
        Surface cap=airport&&y<1.02?Seal:Body;
        m.quad(cap,front(a,height-.36),front(b,height-.36),front(b,crown(b)),front(a,crown(a)));
        m.quad(airport?Paint:Body,front(a,crown(a)),front(b,crown(b)),{-L,b,crown(b)},{-L,a,crown(a)});
        m.quad(Iron,front(b,base),front(a,base),{-L,a,base},{-L,b,base});
    }
    for(double side:{-1.,1.}){
        for(int i=0;i<9;++i){
            double z=levels[i],top=levels[i+1];
            Surface mat=Body;
            V a=front(side*1.65,z),b=front(side*1.65,top);
            auto sidePoint=[&](double t,double h,V v){return V{v.x-(L+v.x)*t,side*1.65,h};};
            if(i==6){
                for(int k=0;k<5;k++){
                    double t0[]={0,.13,.17,.76,.80,1};
                    Surface pane=k==2?Glazing:(k==1||k==3)?Seal:mat;
                    m.quad(pane,sidePoint(t0[k],z,a),sidePoint(t0[k],top,b),sidePoint(t0[k+1],top,b),sidePoint(t0[k+1],z,a));
                }
            }else m.quad(mat,a,b,{-L,b.y,top},{-L,a.y,z});
        }
        for(double edge:{lower,upper}){
            m.tube(Seal,front(side*.48,edge),front(side*1.4,edge),.023,8);
            m.tube(Seal,front(side*1.65,edge),{-L,side*1.65,edge},.025,8);
        }
        V from=front(side*1.16,lower+.04),to=front(side*.66,lower+.19);
        m.tube(Rubber,from+V{.038,0,0},to+V{.038,0,0},.018,8);
        m.tube(Rubber,to+V{.07,-side*.32,0},to+V{.07,side*.32,0},.018,7);
        if(s.locomotive()){
            for(double d:{.884,1.173})lamp(m,front(side*d,1.811),.092,rear);
            for(double z:{1.205,1.291,1.377})m.tube(Alloy,front(side*.29,z),front(side*1.138,z),.02);
            if(s.series==Series::EH500)lamp(m,front(side*.721,3.53),.089,rear);
        }else if(airport){
            m.tube(Seal,front(side*1.18,1.86),front(side*1.18,2.47),.149,18);
            for(double h:{1.98,2.24})lamp(m,front(side*1.18,h)+V{.14,0,0},.092,rear);
        }else if(sleep){
            for(double y:{.94,1.245})lamp(m,front(side*y,1.59),.117,rear);
        }
        m.beam(sleep?Paint:Body,{-.19,side*.49,.545},{-.39,side*1.43,.61},.28,.46);
        m.box(Iron,{-.38,side*1.22,.84},{.55,.31,.24});
    }
    if(sleep || airport){
        for(double k:{-.68,.68})m.tube(Alloy,front(k,1.21)+V{.01,0,0},front(k,lower-.12)+V{.01,0,0},.012,6);
        destination(m,airport?"AIRPORT":"SUNRISE",.041,lower-.49,.028);
    }
    drawgear(m,s);
}
}
void buildNose(Model& m,const Spec& spec,bool rear,bool animatedWiper){
    if(spec.series==Series::E233 || spec.series==Series::E235)commuterFront(m,spec,rear);
    else if(spec.category()==Group::Local)localFront(m,spec,rear);
    else if(spec.locomotive() && !spec.steam())powerCab(m,spec,rear);
    else if(spec.scenic())buildPanorama(m,spec,rear);
    else if(spec.conventional())conventional(m,spec,rear);
    else shinkansen(m,spec,rear);
    if(!animatedWiper)buildWiper(m,spec,-1);
}
}
