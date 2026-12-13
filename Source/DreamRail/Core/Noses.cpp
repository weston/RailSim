#include "Geometry.h"
#include <algorithm>

namespace rail {
namespace {
double ease(double x){x=std::clamp(x,0.,1.);return x*x*(3-2*x);}
double curve(double x,double power){return std::copysign(std::pow(std::abs(x),power),x);}

// Each section is a rounded rectangle with independent roof, belt line and keel.
// t is distance back from the coupler as a fraction of the adjustable nose length.
struct Section {double roof,keel,belt,breadth,crown,power;};
Section section(Series id,double t){
    double tip=1.38,cap=.165,beam=.84,flare=.67,upper=.57,step=.51,rise=.485;
    double tuck=.22,power=.575,base=.71,roof=3.81;
    switch(id){
        case Series::E6:tip=1.24;cap=.118;beam=.94;flare=.56;upper=.55;rise=.535;tuck=.34;power=.66;break;
        case Series::E7:tip=1.10;cap=.25;beam=.58;flare=.78;upper=.68;step=.91;rise=.37;tuck=.13;power=.69;break;
        case Series::N700S:tip=1.05;cap=.196;beam=1.27;flare=.52;upper=.47;step=.80;rise=.46;tuck=.29;power=.51;break;
        case Series::Doctor:tip=1.03;cap=.21;beam=1.17;flare=.61;upper=.43;step=.89;rise=.47;tuck=.18;power=.59;break;
        case Series::Zero:tip=1.78;cap=.43;beam=1.14;flare=.57;upper=.94;step=.25;rise=.635;tuck=.08;power=.85;break;
        case Series::Jet500:tip=1.12;cap=.23;beam=.45;flare=.95;upper=.41;step=1.02;rise=.36;tuck=.08;power=1.;break;
        case Series::MaxE4:tip=1.18;cap=.165;beam=1.22;flare=.72;upper=.54;step=.57;rise=.465;tuck=.28;roof=4.37;break;
        default:break;
    }
    double taper=std::sqrt(std::max(0.,1.-std::pow(std::max(0.,1-t/cap),2)));
    double top=tip+taper*(upper+step*ease(t/.83)+(roof-tip-upper-step)*ease((t-rise)/(1-rise)));
    double bottom=tip-taper*(base+(tip-.29-base)*ease(t/.62));
    double waist=tip+(1.95-tip)*ease(t/.95);
    double width=taper*(beam+(1.65-beam)*ease(t/flare));
    return {top,bottom,waist,width,tuck*ease((t-.43)/.32)*(1-ease((t-.78)/.22)),power+(.575-power)*ease((t-.8)/.2)};
}
V shell(Series id,double length,double t,double a){
    auto s=section(id,t);
    double z=curve(-std::cos(a),s.power),y=curve(std::sin(a),s.power);
    double narrowing=1-s.crown*std::max(0.,z);
    if(id==Series::N700S || id==Series::Doctor)
        narrowing-=.23*ease((t-.22)/.2)*(1-ease((t-.56)/.23))*ease((z-.20)/.45);
    double width=s.breadth*narrowing;
    if(id==Series::Jet500 || id==Series::E6){
        // Wrap the lower skin smoothly around the wheelset envelope.
        double x=length*t;
        double shoulder=ease((x-1.04)/2.26)*(1-ease((x-6.31)/3.14));
        double lower=1-ease((z+.33)/.61);
        width+=std::max(0.,1.49-width)*shoulder*lower;
        y=std::lerp(y,curve(std::sin(a),.44),shoulder*lower);
        s.keel=std::lerp(s.keel,.25,shoulder);
    }
    return {-length*t,y*width,s.belt+z*(z>0?s.roof-s.belt:s.belt-s.keel)};
}
Surface finish(Series id,int station,int angle){
    if(angle>77 && station>22)return Alloy;
    switch(id){
        case Series::E6:
            if(angle<=21)return Paint;
            if(angle<27)return Stripe;
            return Body;
        case Series::E7:
            if(angle<19)return Paint;
            if(angle<=23)return Stripe;
            return Body;
        case Series::N700S:case Series::Doctor:

            return Paint;
        case Series::Zero:return angle>57?Paint:Body;
        case Series::Jet500:
            if(angle<21 && station<91)return Stripe;
            return Body;
        case Series::MaxE4:return angle==47?Stripe:angle>47?Paint:Body;
        default:return angle==47 && station>=28?Stripe:angle<48?Paint:Body;
    }
}
void lamp(Model& m,V p,double radius,bool rear){
    m.tube(Seal,p,p+V{.042,0,0},radius*1.26,28);
    m.tube(Silver,p+V{.041,0,0},p+V{.051,0,0},radius*1.09,28);
    m.tube(rear?RedLight:Light,p+V{.05,0,0},p+V{.062,0,0},radius,28);
}
void streamlined(Model& m,const Spec& spec,bool rear){
    auto id=spec.series;
    double L=spec.nose();
    auto point=[&](double t,double a){return shell(id,L,t,a);};
    auto normal=[&](double t,double a){
        if(t<.001)return V{1,0,0};
        return (point(t+.0001,a)-point(t-.0001,a)).cross(point(t,a+.0001)-point(t,a-.0001)).unit();
    };
    // A variable spacing around the roof keeps the curved windshield perimeter smooth.
    int begin=id==Series::Zero?59:id==Series::Jet500?52:id==Series::E7?55:id==Series::MaxE4?57:64;
    int end=id==Series::Zero?84:id==Series::Jet500?91:97;
    auto arc=[&](int i,int k){
        double a=k*2*pi/96,da=a-pi;
        if(id==Series::E6 && i<61){
            // Keep the red/silver boundary on a shared vertex ring all the way to the tip.
            constexpr double split=11*pi/48;
            double boundary=split+.785*(1-ease((i-31.)/30.));
            double distance=std::abs(da);
            double warped=distance<=split?distance*boundary/split:
                boundary+(distance-split)*(pi-boundary)/(pi-split);
            return pi+std::copysign(warped,da);
        }
        if(i<begin || i>end || std::abs(da)>.95)return a;
        double blend=std::sin(pi*(i-begin)/(end-begin));
        double width=id==Series::Zero?.80:id==Series::Jet500?.29+.40*blend:
            id==Series::E6?.30+.21*blend:.35+.36*blend;
        if(std::abs(da)<.07)da*=.22;
        return pi+da*(1+(width/.6545-1)*std::min(1.,(.95-std::abs(da))/.28));
    };
    for(int i=0;i<100;i++)for(int j=0;j<96;j++){
        double t=i*.01,u=(i+1)*.01;
        double a=arc(i,j),b=arc(i,j+1),c=arc(i+1,j),e=arc(i+1,j+1);
        int d=std::abs(2*j+1-96);
        Surface s=finish(id,i,d);
        if(i>=begin && i<end && d<=19){
            bool post=d==1 && (id==Series::E5 || id==Series::Zero || id==Series::MaxE4);
            s=i==begin||i==end-1||d==19||post?Seal:Glazing;
        }
        if(id!=Series::Zero){
            int inner=21,outer=29,start=begin-6,stop=begin+1;
            if(id==Series::Jet500 || id==Series::Doctor){inner=5;outer=17;start=begin-7;stop=begin-1;}
            if(id==Series::E6){inner=21;outer=27;start=begin-5;stop=begin+7;}
            if(id==Series::N700S){inner=23;outer=33;start=45;stop=52;}
            if(id==Series::E7){inner=27;outer=33;start=38;stop=47;}
            if(i>=start && i<stop && d>=inner && d<=outer)
                s=i==start||i==stop-1||d==inner||d==outer?Seal:(rear?RedLight:Light);
            if(id==Series::Doctor && i>36 && i<45 && d<7)s=Seal;
        }
        m.smooth(s,point(t,a),point(u,c),point(u,e),point(t,b),normal(t,a),normal(u,c),normal(u,e),normal(t,b));
    }
    for(double t:{.095,.245,.98})for(int j=0;j<96;++j)
        m.tube(t==.095?Iron:Alloy,point(t,j*pi/48),point(t,(j+1)*pi/48),.006,5);
    for(int sign:{-1,1}){
        if(id==Series::Zero){
            V p=point(.128,sign*pi*.5);
            lamp(m,p+V{.018,0,0},.165,rear);
            m.beam(Silver,p+V{.082,-.17,0},p+V{.082,.17,0},.015,.018);
        }
        auto at=[&](int k){
            double a=pi+sign*(.125+.032*k),t=(begin+2+k*.62)*.01;
            return point(t,a)+normal(t,a)*.019;
        };
        for(int i=0;i<10;++i)m.tube(Rubber,at(i),at(i+1),.014,6);
        for(int i=31;i<100;++i)m.tube(Alloy,point(i*.01,sign*1.07),point((i+1)*.01,sign*1.07),.008,5);
    }
    // Conform the thin accent stripes to the loft and taper each one to a separate point.
    auto ribbon=[&](Surface mat,double start,double lo,double hi,double sweep){
        auto edge=[&](int i,int sign,double offset){
            double progress=i/54.,t=start+progress*(1-start);
            auto q=section(id,t);
            double centre=.5*(hi+lo)+sweep*(1-ease(progress));
            double z=centre+offset*(hi-lo)*ease(progress*2.);
            double ratio=(z-q.belt)/(z>=q.belt?q.roof-q.belt:q.belt-q.keel);
            double angle=sign*std::acos(std::clamp(-curve(ratio,1/q.power),-1.,1.));
            return point(t,angle)+V{0,sign*.014,0};
        };
        int bands=hi-lo>.35?16:4;
        for(int k:{-1,1})for(int i=0;i<54;i++)for(int j=0;j<bands;j++){
            double a=j/double(bands)-.5,b=(j+1)/double(bands)-.5;
            m.quad(mat,edge(i,k,a),edge(i+1,k,a),edge(i+1,k,b),edge(i,k,b));
        }
    };
    if(id==Series::Doctor || id==Series::N700S){
        ribbon(Stripe,.605,1.76,2.018,.197);
        ribbon(Stripe,.719,1.612,1.67,.11);
    }else if(id==Series::E7){
        ribbon(Stripe,.13,1.76,1.866,-.53);
        ribbon(Paint,.65,1.612,1.67,-.27);
    }else if(id==Series::Zero || id==Series::Jet500)ribbon(Paint,.81,2.07,3.21,.08);
    if(id==Series::Zero){
        for(int i=0;i<40;++i){
            auto dome=[&](int k,double r){double a=k*pi/20;return V{.026-.34*r*r,r*.74*std::cos(a),1.78+r*.63*std::sin(a)};};
            for(int ring=0;ring<10;ring++){
                double r=ring*.1;
                m.quad(Body,dome(i,r+.1),dome(i+1,r+.1),dome(i+1,r),dome(i,r));
            }
            m.tube(Alloy,dome(i,1.),dome(i+1,1.),.012,6);
        }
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
void conventional(Model& m,const Spec& s,bool rear){
    bool local=s.series==Series::KiHa40,airport=s.series==Series::E259,sleep=s.series==Series::Sunrise;
    bool loop=s.series==Series::E235;
    double L=s.nose(),rise=s.cabRise(),height=sleep?4.35:airport?4.17:3.81;
    double base=local?.98:.92, lower=2.15+rise,upper=3.335+rise;
    double taper=airport?.64:sleep?.52:local?.24:loop?.28:.42;
    auto front=[&](double y,double z){
        double corner=1-std::sqrt(std::max(0.,1-std::pow(y/1.65,2)));
        double rake=(sleep?.62:airport?.42:loop?.06:local?.04:.235)*ease((z-lower+.35)/1.83);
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
            if(loop)mat=y>1.51||i<3?Paint:Seal;
            else if(s.commuter())mat=y>1.41?Body:i==3?Paint:i==2?Stripe:i>3?Seal:Alloy;
            else if(airport && y<.72)mat=Seal;
            else if(sleep && i==0)mat=Paint;
            if(i==6){
                bool glass=y<(local?1.50:airport?.97:sleep?1.32:1.40);
                if(local && y<.46)glass=false;
                if(glass)mat=Glazing;
                if(!local && (y<.027 || (y>1.32&&y<1.46)))mat=Seal;
            }
            if((i==5||i==7) && !local)mat=Seal;
            m.smooth(mat,front(a,z),front(b,z),front(b,top),front(a,top),
                normal(a,z),normal(b,z),normal(b,top),normal(a,top));
        }
        // Roll the upper corners into the roof. The front destination panel follows the same rake.
        auto crown=[&](double u){return height-.36+.36*std::sqrt(std::max(0.,1-std::pow(u/1.65,6)));};
        Surface cap=s.commuter()?Seal:local?Paint:airport&&y<1.02?Seal:Body;
        m.quad(cap,front(a,height-.36),front(b,height-.36),front(b,crown(b)),front(a,crown(a)));
        m.quad(airport?Paint:local?Alloy:Body,front(a,crown(a)),front(b,crown(b)),{-L,b,crown(b)},{-L,a,crown(a)});
        m.quad(Iron,front(b,base),front(a,base),{-L,a,base},{-L,b,base});
    }
    for(double side:{-1.,1.}){
        for(int i=0;i<9;++i){
            double z=levels[i],top=levels[i+1];
            Surface mat=local?Paint:i==3&&s.series==Series::E233?Paint:Body;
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
        if(loop){
            for(int i=0;i<11;i++)for(int k=0;k<18;k++){
                auto tile=front(side*(.04+.079*k),1.59+i*.039);
                double r=.039-.003*i;
                m.box(Paint,tile+V{.005,0,0},{.011,1.93*r,r});
            }
            for(int i=0;i<18;++i){
                double z=1.14+.138*i;
                m.tube(Paint,front(side*1.53,z),front(side*1.53,z+.14),.065);
            }
        }
        if(airport){
            m.tube(Seal,front(side*1.18,1.86),front(side*1.18,2.47),.149,18);
            for(double h:{1.98,2.24})lamp(m,front(side*1.18,h)+V{.14,0,0},.092,rear);
        }else if(sleep){
            for(double y:{.94,1.245})lamp(m,front(side*y,1.59),.117,rear);
        }else{
            lamp(m,front(side*1.04,3.548),local?.114:.073,rear);
            if(!loop && !local)lamp(m,front(side*1.24,3.548),.061,rear);
        }
        if(local){
            lamp(m,front(side*1.242,1.806),.079,true);
            for(double z:{1.11,1.22,1.33,1.44})m.box(Iron,{-.006,side*.9,z},{.021,.36,.026});
            m.tube(Alloy,{.048,side*.46,1.26},{.048,side*.46,2.19},.017);
        }
        m.beam(sleep?Paint:loop?Iron:Body,{-.19,side*.49,.545},{-.39,side*1.43,.61},.28,.46);
        m.box(Iron,{-.38,side*1.22,.84},{.55,.31,.24});
    }
    if(s.commuter() || local)destination(m,local?"LOCAL":loop?"YAMANOTE":"CHUO",front(0,3.55).x+.04,3.55,local?.025:.034);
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
    // Coupler knuckle, anti-climber and jumper hoses.
    m.box(Iron,{-.105,0,.755},{.77,.31,.24});
    m.box(Alloy,{.302,0,.753},{.16,.44,.31});
    m.box(Shadow,{.392,.022,.758},{.028,.215,.159});
    for(double side:{-1.,1.}){
        for(int j=0;j<9;++j){
            auto hose=[&](int i){return V{-.017,side*(.27+i*.049),.844-.39*std::sin(i*pi/9)};};
            m.tube(Rubber,hose(j),hose(j+1),.031,6);
        }
    }
}
}
void buildNose(Model& m,const Spec& spec,bool rear){
    if(spec.conventional())conventional(m,spec,rear);
    else streamlined(m,spec,rear);
}
}
