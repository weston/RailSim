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
        case Series::Bullet100:tip=1.39;cap=.31;beam=.87;flare=.84;upper=.56;step=.83;rise=.46;tuck=.14;power=.88;break;
        case Series::Bullet200:tip=1.76;cap=.39;beam=1.26;flare=.58;upper=.97;step=.24;rise=.61;tuck=.055;power=.79;base=.94;break;
        case Series::Bullet700:tip=1.11;cap=.205;beam=1.10;flare=.61;upper=.43;step=.58;rise=.495;tuck=.33;power=.56;break;
        case Series::Bullet800:tip=1.38;cap=.244;beam=.84;flare=.74;upper=.76;step=.73;rise=.46;tuck=.095;power=.87;break;
        case Series::E8:tip=1.14;cap=.154;beam=.87;flare=.64;upper=.51;step=.66;rise=.444;tuck=.26;power=.73;break;
        case Series::E3:tip=1.06;cap=.32;beam=1.22;flare=.83;upper=.78;step=.86;rise=.33;tuck=.16;power=.69;break;
        case Series::E2:tip=1.16;cap=.21;beam=.81;flare=.89;upper=.77;step=.64;rise=.418;tuck=.16;power=.84;break;
        case Series::E6:tip=1.24;cap=.118;beam=.94;flare=.56;upper=.55;rise=.535;tuck=.34;power=.66;break;
        case Series::E7:tip=1.10;cap=.25;beam=.58;flare=.78;upper=.68;step=.91;rise=.37;tuck=.13;power=.69;break;
        case Series::N700S:{
            // The broad shoulders crest well before the narrower cabin.
            // A small crease along the coupler fairing softens toward the cab.
            const double bulge=std::sqrt(std::max(0.,1.-std::pow(std::max(0.,1-t/.227),2)));
            const double crown=1.003+bulge*(.588+.539*ease(t/.745)+1.68*ease((t-.375)/.612));
            const double floor=1.003-bulge*(.701+.116*ease(t/.31)-.104*ease((t-.46)/.54));
            const double axis=1.003+.947*ease(t/.91);
            const double half=bulge*(1.381+.269*ease(t/.561));
            return {crown,floor,axis,half,.18*ease((t-.49)/.23)*(1-ease((t-.82)/.18)),
                .761-.203*ease((t-.29)/.71)};
        }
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
    if(id==Series::N700S){
        double cut=ease((t-.218)/.269)*(1-ease((t-.565)/.214));
        narrowing-=.427*cut*ease((z-.31)/.49);
        narrowing+=.036*cut*ease((z-.091)/.14)*(1-ease((z-.34)/.12));
    }
    if(id==Series::Doctor || id==Series::Bullet700)
        narrowing-=.23*ease((t-.22)/.2)*(1-ease((t-.56)/.23))*ease((z-.20)/.45);
    double width=s.breadth*narrowing;
    if(id==Series::Jet500 || id==Series::E6 || id==Series::E8){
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
    if(id==Series::N700S) return angle>47?Zinc:Paint;
    if(angle>77 && station>22)return Alloy;
    switch(id){
        case Series::Bullet100:case Series::Bullet200:return angle>56?Paint:Body;
        case Series::Bullet700:return Paint;
        case Series::Bullet800:return angle<21 && station>=34?Seal:Paint;
        case Series::E8:return angle<=25?Paint:angle<=29?Stripe:Body;
        case Series::E3:return angle<29 && station>32?Paint:angle==31 && station>46?Stripe:Body;
        case Series::E2:return angle<29?Paint:angle==29?Stripe:Body;
        case Series::E6:
            if(angle<=21)return Paint;
            if(angle<27)return Stripe;
            return Body;
        case Series::E7:
            if(angle<19)return Paint;
            if(angle<=23)return Stripe;
            return Body;
        case Series::Doctor:return Paint;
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
    int begin=spec.classic()?59:id==Series::Bullet100?52:id==Series::E3?46:id==Series::Bullet700?61:id==Series::Jet500?52:id==Series::E7?55:id==Series::MaxE4?57:64;
    int end=spec.classic()?84:id==Series::E3?88:id==Series::Jet500?91:97;
    if(id==Series::N700S){begin=61;end=84;}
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
        if(id==Series::N700S){
            double curved=std::clamp((i-begin)/double(end-begin),0.,1.);
            double taper=std::sqrt(std::max(0.,1.-std::pow(2.*curved-1.,2)));
            double width=.411+.465*taper;
            return pi+da*(1+(width/.6545-1)*std::clamp((1.516-std::abs(da))/.837,0.,1.));
        }
        if(i<begin || i>end || std::abs(da)>.95)return a;
        double blend=std::sin(pi*(i-begin)/(end-begin));
        double width=spec.classic()?.80:id==Series::Jet500?.29+.40*blend:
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
            bool post=d==1 && (id==Series::E5 || spec.classic() || id==Series::Bullet100 || id==Series::Bullet800 || id==Series::MaxE4);
            s=i==begin||i==end-1||d==19||post?Seal:Glazing;
        }
        if(!spec.classic()){
            int inner=21,outer=29,start=begin-6,stop=begin+1;
            if(id==Series::Jet500 || id==Series::Doctor){inner=5;outer=17;start=begin-7;stop=begin-1;}
            if(id==Series::E6){inner=21;outer=27;start=begin-5;stop=begin+7;}
            if(id==Series::N700S)start=stop=0;
            if(id==Series::E7){inner=27;outer=33;start=38;stop=47;}
            if(id==Series::Bullet100){inner=3;outer=17;start=36;stop=43;}
            if(id==Series::Bullet700){inner=3;outer=15;start=50;stop=56;}
            if(id==Series::Bullet800){inner=21;outer=29;start=42;stop=54;}
            if(id==Series::E8){inner=23;outer=29;start=48;stop=65;}
            if(id==Series::E3){inner=33;outer=41;start=21;stop=34;}
            if(id==Series::E2){inner=21;outer=31;start=47;stop=54;}
            if(i>=start && i<stop && d>=inner && d<=outer)
                s=i==start||i==stop-1||d==inner||d==outer?Seal:(rear?RedLight:Light);
            if(id==Series::Doctor && i>36 && i<45 && d<7)s=Seal;
        }
        m.smooth(s,point(t,a),point(u,c),point(u,e),point(t,b),normal(t,a),normal(u,c),normal(u,e),normal(t,b));
    }
    for(double t:{.095,.245,.98})for(int j=0;j<96;++j){
        if(id==Series::N700S && t==.245)continue;
        m.tube(t==.095?Iron:Alloy,point(t,j*pi/48),point(t,(j+1)*pi/48),id==Series::N700S?.0033:.006,5);
    }
    for(int sign:{-1,1}){
        if(id==Series::N700S){
            // A flush, asymmetric teardrop lamp well with a metal lip, twin
            // reflectors and a swept lens. Follow the local skin normal.
            auto lens=[&](double t,double phase,double r,double depth){
                const double u=t+r*.034*curve(std::cos(phase),.83);
                const double a=sign*(2.316+.061*std::cos(phase)*r+r*.183*curve(std::sin(phase),.85));
                return point(u,a)+normal(u,a)*depth;
            };
            for(int i=0;i<40;i++){
                double a=2*pi*i/40,b=2*pi*(i+1)/40;
                auto ring=[&](Surface surface,double outer,double high,double inner,double low){
                    m.quad(surface,lens(.225,a,outer,high),lens(.225,b,outer,high),
                        lens(.225,b,inner,low),lens(.225,a,inner,low));
                };
                ring(Paint,1.12,.005,.999,.035);
                ring(Seal,.999,.035,.925,.035);
                ring(Silver,.925,.035,.831,.017);
                ring(Iron,.831,.017,.0,.012);
                ring(Glazing,.919,.041,.0,.071);
            }
            for(double angle:{2.261,2.408}){
                auto q=point(.209,sign*angle)+normal(.209,sign*angle)*.032;
                V d=V{.83,sign*.167,.58}.unit();
                m.tube(Silver,q-d*.049,q,.086,24);
                m.tube(rear?RedLight:Light,q,q+d*.006,.066,24);
                for(double x:{-.012,.012})for(double z:{-.012,.012}){
                    auto p=q+V{0,x,z};
                    m.tube(rear?RedLight:Light,p,p+d*.025,.01,8);
                }
            }
            // Inspection port and skirt breaks below the coupler cover.
            auto lower=point(.047,sign*.824);
            m.tube(Rubber,lower,lower+V{.023,0,0},.038,14);
            for(int k=0;k<27;++k){
                auto p=[&](int n){return point(.327+ease(n/26.)*.034,sign*(.438+.042*n));};
                m.tube(Iron,p(k),p(k+1),.004,5);
            }
        }
        if(spec.classic()){
            V p=point(.128,sign*pi*.5);
            lamp(m,p+V{.018,0,0},.165,rear);
            m.beam(Silver,p+V{.082,-.17,0},p+V{.082,.17,0},.015,.018);
        }
        if(id==Series::N700S)continue;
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
    if(id==Series::Doctor || id==Series::N700S || id==Series::Bullet700){
        ribbon(Stripe,.605,1.76,2.018,.197);
        ribbon(Stripe,.719,1.612,1.67,.11);
    }else if(id==Series::E7){
        ribbon(Stripe,.13,1.76,1.866,-.53);
        ribbon(Paint,.65,1.612,1.67,-.27);
    }else if(id==Series::Bullet800){
        ribbon(Stripe,.08,1.85,1.986,-.53);
        ribbon(Stripe,.39,1.731,1.766,-.24);
    }else if(id==Series::E3 || id==Series::E8 || id==Series::E2){
        ribbon(Stripe,id==Series::E3?.34:.42,1.922,2.04,-.49);
    }else if(spec.classic() || id==Series::Bullet100 || id==Series::Jet500)
        ribbon(Paint,id==Series::Bullet100?.67:.81,2.07,3.21,.08);
    if(spec.classic()){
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
    bool old=s.series==Series::JNR103,orange=s.series==Series::JNR201,
         steel=s.series==Series::JR205,ginza=s.series==Series::Ginza,oct=s.series==Series::Osaka;
    double L=s.nose(),rise=s.cabRise(),height=s.roof();
    double base=local?.98:.92, lower=2.15+rise,upper=(s.series==Series::E233?3.386:3.335)+rise;
    double taper=s.series==Series::M250?.873:s.series==Series::EH500?.19:old?.12:orange?.15:steel?.22:ginza?.34:oct?.44:airport?.64:sleep?.52:local?.24:loop?.28:.42;
    auto front=[&](double y,double z){
        double corner=1-std::sqrt(std::max(0.,1-std::pow(y/1.65,2)));
        double rake=(s.series==Series::M250?.733:s.series==Series::EF210?.354:s.series==Series::EH500?.143:old?.005:orange?.063:steel?.091:ginza?.035:oct?.115:sleep?.62:airport?.42:loop?.06:local?.04:.235)*ease((z-lower+.35)/1.83);
        return V{-taper*corner-rake-.05*ease((1.31-z)/.38),y,z};
    };
    auto normal=[&](double y,double z){
        return (front(y+.0001,z)-front(y-.0001,z)).cross(front(y,z+.0001)-front(y,z-.0001)).unit();
    };
    const bool e233=s.series==Series::E233;
    const double levels[]={base,1.19,e233?1.38:1.33,e233?1.566:1.57,e233?1.775:1.78,lower-.09,lower,upper,upper+.06,height-.36};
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
            else if(loop)mat=y>1.51||i<3?Paint:Seal;
            else if(s.commuter())mat=y>1.41&&!(e233&&(i==2||i==3))?Body:i==3?Paint:i==2?Stripe:i>3?Seal:Alloy;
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
            Surface mat=(local||ginza||orange||old)?Paint:i==3&&(s.series==Series::E233||steel)?Paint:Body;
            if(e233&&i==2)mat=Stripe;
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
        if(e233){
            // Narrow weather seal, washer feed and the side cab door.
            const double sy=side*1.651;
            for(double x:{-L+.12,-L+1.04}){
                m.box(Seal,{x,sy,2.345},{.015,.016,1.995});
                m.box(Silver,{x+.016,sy+side*.005,2.34},{.012,.016,1.98});
            }
            m.box(Seal,{-L+.58,sy,upper},{.94,.012,.02});
            m.box(Seal,{-L+.58,sy,1.345},{.94,.012,.02});
            m.box(Seal,{-L+.25,sy,1.98},{.092,.035,.191});
            m.tube(Silver,{-L+.25,sy+side*.028,1.927},{-L+.25,sy+side*.028,2.048},.012,10);
            for(double x:{-L+.12,-L+1.04})
                m.box(Alloy,{x,sy,1.206},{.08,.174,.097});
            m.box(Iron,{-L+.58,sy,1.161},{1.,.2,.047});
            m.tube(Seal,front(side*.97,lower+.14),front(side*1.27,lower+.86),.014,8);
            m.tube(Rubber,front(side*1.27,lower+.86),front(side*1.126,lower+.16),.019,8);
            for(double y:{.36,.57,.9,1.14,1.27})
                m.tube(Silver,front(side*y,1.043),front(side*y,1.043)+V{.028,0,0},.013,8);
        }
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
    if(old || ginza){
        destination(m,ginza?"GINZA":"LOCAL",.076,1.972,.024);
        for(int j=0;j<4;j++)m.tube(Silver,{.01,-.55,1.33+j*.06},{.01,.55,1.33+j*.06},.012);
    }else if(orange || steel || oct)destination(m,oct?"OSAKA":steel?"LOCAL":"CHUO",.054,1.812,.026);
    else if(s.commuter() || local)destination(m,local?"LOCAL":loop?"YAMANOTE":"CHUO",front(0,3.55).x+.04,3.55,local?.025:.034);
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
// Resolve the blade against the actual loft. A rigid pivot straight through
// this compound curve would cut through the centre and float near each end.
void buildWiper(Model& m,const Spec& spec,double sweep){
    if(spec.series!=Series::N700S)return;
    double u=std::clamp(sweep,-1.,1.);
    auto p=[&](double t,double y,double gap){
        auto surface=[&](double angle){return shell(spec.series,spec.nose(),t,angle);};
        double lo=pi-1.1,hi=pi+1.1;
        for(int i=0;i<18;i++){
            double a=(lo+hi)*.5;
            if(surface(a).y>y)lo=a;else hi=a;
        }
        return surface((lo+hi)*.5)+V{.35,0,.94}*gap;
    };
    double top=.781-.023*u*u,bottom=.643-.006*u*u;
    double reach=.872*u;
    auto arm=[&](int i){
        double k=i/10.;
        return p(.597+((top+bottom)*.5-.597)*k,reach*k,.068+.057*std::sin(pi*k));
    };
    for(int i=0;i<10;i++)m.tube(Rubber,arm(i),arm(i+1),.019,8);
    auto blade=[&](int i,double gap){
        double k=i/14.;
        return p(std::lerp(bottom,top,k),reach*(.846+.308*k),gap);
    };
    for(int i=0;i<14;i++){
        m.tube(Rubber,blade(i,.023),blade(i+1,.023),.018,8);
        m.tube(Iron,blade(i,.045),blade(i+1,.045),.014,6);
    }
    m.tube(Iron,arm(10),blade(7,.034),.031,10);
    m.tube(Seal,arm(0)-V{.01,0,.05},arm(0)+V{.01,0,.025},.052,12);
}
void buildNose(Model& m,const Spec& spec,bool rear,bool animatedWiper){
    if(spec.scenic())buildPanorama(m,spec,rear);else if(spec.conventional())conventional(m,spec,rear);
    else streamlined(m,spec,rear);
    if(!animatedWiper)buildWiper(m,spec,-1);
}
}
