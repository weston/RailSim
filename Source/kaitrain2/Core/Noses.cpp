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
void destination(Model& m,const char* text,double x,double z,double cell){
    static constexpr int glyphs[][5]={
        {2,5,7,5,5},{6,5,6,5,6},{3,4,4,4,3},{6,5,5,5,6},{7,4,6,4,7},{7,4,6,4,4},
        {3,4,5,5,3},{5,5,7,5,5},{7,2,2,2,7},{1,1,1,5,2},{5,5,6,5,5},{4,4,4,4,7},
        {5,7,7,5,5},{5,7,7,7,5},{2,5,5,5,2},{6,5,6,4,4},{2,5,5,7,3},{6,5,6,5,5},
        {3,4,2,1,6},{7,2,2,2,2},{5,5,5,5,7},{5,5,5,5,2},{5,5,7,7,5},{5,5,2,5,5},
        {5,5,2,2,2},{7,1,2,4,7}};
    int count=int(std::string_view(text).size());
    m.box(Seal,{x,0,z},{.046,cell*(count*4+3),cell*7.6});
    for(int i=0;i<count;i++)for(int row=0;row<5;row++)for(int col=0;col<3;col++)
        if(glyphs[text[i]-'A'][row] & (4>>col))
            m.box(Light,{x+.024,cell*(i*4+col-count*2+1),z+(2-row)*cell},{.004,cell*.76,cell*.76});
}
namespace {
void conventional(Model& m,const Spec& s,bool rear){
    bool local=s.series==Series::KiHa40,airport=s.series==Series::E259,sleep=s.series==Series::Sunrise;
    bool old=s.series==Series::JNR103,orange=s.series==Series::JNR201,
         steel=s.series==Series::JR205,ginza=s.series==Series::Ginza,oct=s.series==Series::Osaka;
    double L=s.nose(),rise=s.cabRise(),height=s.roof();
    double base=local?.98:.92, lower=2.15+rise,upper=3.335+rise;
    double taper=s.series==Series::M250?.873:s.series==Series::EH500?.19:old?.12:orange?.15:steel?.22:ginza?.34:oct?.44:airport?.64:sleep?.52:local?.24:.42;
    auto front=[&](double y,double z){
        double corner=1-std::sqrt(std::max(0.,1-std::pow(y/1.65,2)));
        double rake=(s.series==Series::M250?.733:s.series==Series::EF210?.354:s.series==Series::EH500?.143:old?.005:orange?.063:steel?.091:ginza?.035:oct?.115:sleep?.62:airport?.42:local?.04:.235)*ease((z-lower+.35)/1.83);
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
            Surface mat=local?Paint:Body;
            if(s.locomotive()){
                mat=i==0?Iron:i==2?Stripe:i<2?Body:Paint;
                if(s.series==Series::EH500 && i>3)mat=Seal;
                if(s.series==Series::M250 && i>2)mat=Body;
            }else if(old)mat=Paint;
            else if(orange || ginza)mat=i>3?Seal:Paint;
            else if(steel)mat=i==3?Paint:i>3?Seal:Body;
            else if(oct)mat=i>1 && y<1.42?Seal:Body;
            else if(s.commuter())mat=y>1.41?Body:i==3?Paint:i==2?Stripe:i>3?Seal:Alloy;
            else if(airport && y<.72)mat=Seal;
            else if(sleep && i==0)mat=Paint;
            if(i==6){
                bool glass=y<(local?1.50:airport?.97:sleep?1.32:1.40);
                if(local && y<.46)glass=false;
                if(glass)mat=Glazing;
                if(!local && (y<.027 || (y>1.32&&y<1.46)))mat=Seal;
            }
            if((i==5||i==7) && !local && !old)mat=Seal;
            m.smooth(mat,front(a,z),front(b,z),front(b,top),front(a,top),
                normal(a,z),normal(b,z),normal(b,top),normal(a,top));
        }
        // Roll the upper corners into the roof. The front destination panel follows the same rake.
        auto crown=[&](double u){return height-.36+.36*std::sqrt(std::max(0.,1-std::pow(u/1.65,6)));};
        Surface cap=ginza?Stripe:old?Paint:s.commuter()?Seal:local?Paint:airport&&y<1.02?Seal:Body;
        m.quad(cap,front(a,height-.36),front(b,height-.36),front(b,crown(b)),front(a,crown(a)));
        m.quad(airport?Paint:local?Alloy:Body,front(a,crown(a)),front(b,crown(b)),{-L,b,crown(b)},{-L,a,crown(a)});
        m.quad(Iron,front(b,base),front(a,base),{-L,a,base},{-L,b,base});
    }
    for(double side:{-1.,1.}){
        for(int i=0;i<9;++i){
            double z=levels[i],top=levels[i+1];
            Surface mat=(local||ginza||orange||old)?Paint:i==3&&steel?Paint:Body;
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
        }else if(oct){
            const V corners[]={{.08,0,1.12},{.08,side*.91,1.12},{-.042,side*1.373,1.58},
                {-.125,side*1.373,3.125},{-.049,side*.923,3.58},{-.028,0,3.58}};
            for(int i=0;i<5;i++){
                m.beam(Silver,corners[i],corners[i+1],.168,.144);
                m.tube(Paint,corners[i]+V{.085,0,0},corners[i+1]+V{.085,0,0},.052,8);
            }
            for(double z:{1.24,3.46}){
                double baseX=z<2?.006:-.095;
                m.beam(Iron,{baseX,side*1.21,z-.14},{baseX,side*1.49,z+.14},.3,.24);
                for(int i:{-1,0,1})for(int k:{-1,1})
                    lamp(m,{baseX+.174,side*(1.34+.071*i+.04*k),z+.071*i-.04*k},.029,rear);
            }
        }else if(old || orange || steel || ginza){
            if(orange || steel){
                for(double y:{1.02,1.28})lamp(m,front(side*y,1.782),.084,rear);
                for(double z:{1.47,1.54,1.61})m.tube(Stripe,front(side*.22,z),front(side*.82,z),.018);
            }else{
                lamp(m,front(side*1.174,1.69),.066,true);
                lamp(m,front(side*.165,3.629)+V{.066,0,0},.105,rear);
            }
            if(old || steel)m.tube(Seal,front(side*.54,lower),front(side*.54,upper),.033);
        }else if(airport){
            m.tube(Seal,front(side*1.18,1.86),front(side*1.18,2.47),.149,18);
            for(double h:{1.98,2.24})lamp(m,front(side*1.18,h)+V{.14,0,0},.092,rear);
        }else if(sleep){
            for(double y:{.94,1.245})lamp(m,front(side*y,1.59),.117,rear);
        }else{
            lamp(m,front(side*1.04,3.548),local?.114:.073,rear);
            if(!local)lamp(m,front(side*1.24,3.548),.061,rear);
        }
        if(local){
            lamp(m,front(side*1.242,1.806),.079,true);
            for(double z:{1.11,1.22,1.33,1.44})m.box(Iron,{-.006,side*.9,z},{.021,.36,.026});
            m.tube(Alloy,{.048,side*.46,1.26},{.048,side*.46,2.19},.017);
        }
        m.beam(sleep?Paint:Body,{-.19,side*.49,.545},{-.39,side*1.43,.61},.28,.46);
        m.box(Iron,{-.38,side*1.22,.84},{.55,.31,.24});
    }
    if(old || ginza){
        destination(m,ginza?"GINZA":"LOCAL",.076,1.972,.024);
        for(int j=0;j<4;j++)m.tube(Silver,{.01,-.55,1.33+j*.06},{.01,.55,1.33+j*.06},.012);
    }else if(orange || steel || oct)destination(m,oct?"OSAKA":steel?"LOCAL":"CHUO",.054,1.812,.026);
    else if(local)destination(m,"LOCAL",front(0,3.55).x+.04,3.55,.025);
    if(local){
        m.box(Seal,{.025,0,2.219},{.083,.899,2.347});
        m.box(Paint,{.07,0,2.219},{.031,.806,2.247});
        m.box(Seal,{.101,0,2.788},{.04,.55,.816});
        m.box(Silver,{.114,-.29,2.102},{.04,.032,.197});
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
    else if(spec.scenic())buildPanorama(m,spec,rear);
    else if(spec.conventional())conventional(m,spec,rear);
    else shinkansen(m,spec,rear);
    if(!animatedWiper)buildWiper(m,spec,-1);
}
}
