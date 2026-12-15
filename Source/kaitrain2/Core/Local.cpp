#include "CabDetail.h"
#include "Express.h"
#include "NumberPlate.h"
#include "Osaka400.h"
#include "Kiha.h"
#include "Parcels.h"
#include "Koki.h"
#include "Kintaro.h"
#include "Aichi.h"
#include <algorithm>

// Conventional Japanese cab fronts. All dimensions are metres before the
// final loading-gauge scaling in buildCar. +X faces out of the windscreen.
namespace rail {
namespace {
using enum Series;
double blend(double p){p=std::clamp(p,0.,1.);return p*p*(3.-2.*p);}
V point(Series id,double y,double z,double gap=0.){
    if(id==Loop323)return loopPoint(id,y,z,gap);
    if(id==Chuo || id==E233 || id==E235)return suburbanPoint(id,y,z,gap);
    const double u=std::abs(y);
    if(id==Osaka){
        // The windscreen projects beyond all four light clusters. The
        // second crease continues into the sloped cab side windows.
        double x=-.013*y*y-.052*(z-1.42)-.332*std::max(0.,u-1.19);
        x-=.313*blend((u-1.314)/.336);
        return {x+gap,y,z};
    }
    double radius=id==Ginza?.287:id==KiHa40?.321:id==JNR103?.174:id==JNR201?.129:.197;
    double a=std::clamp((u-1.65+radius)/radius,0.,1.);
    double x=-radius*(1.-std::sqrt(std::max(0.,1.-a*a)));
    x-=(id==JR205?.086:id==JNR201?.047:id==KiHa40?.038:id==Ginza?.028:.006)*blend((z-1.854)/1.739);
    x-=(id==Ginza?.027:id==KiHa40?.02:.006)*y*y;
    x-=(id==JR205?.069:.039)*blend((1.244-z)/.306);
    x-=(id==Ginza?.174:.084)*blend((z-3.444)/.366);
    return {x+gap,y,z};
}
struct ShellFace {
    Series id;
    V p(double y,double z,double gap=0.)const{return point(id,y,z,gap);}
    V normal(double y,double z)const{
        if(std::abs(y)>1.64999)return {0.,y>0?1.:-1.,0.};
        return (p(y+.00001,z)-p(y-.00001,z)).cross(p(y,z+.00001)-p(y,z-.00001)).unit();
    }
    void strip(Model& m,Surface mat,double a,double b,double z,double h,double lift=0.)const{
        m.smooth(mat,p(a,z,lift),p(b,z,lift),p(b,h,lift),p(a,h,lift),
                 normal(a,z),normal(b,z),normal(b,h),normal(a,h));
    }
    // Radiused pressure seals form a real aperture. Each horizontal strip
    // spans only one pane, so the mullions and door posts remain opaque.
    void pane(Model& m,Surface mat,double a,double b,double y0,double y1,
              double bottom,double top,Surface trim=Rubber)const{
        constexpr int n=40;
        auto edge=[&](int j,double increase,double gap){
            double t=2*pi*j/n;
            auto arc=[](double x){return std::abs(x)<1e-8?0.:std::copysign(std::pow(std::abs(x),.252),x);};
            return p((y0+y1)*.5+(.5*(y1-y0)+increase)*arc(std::cos(t)),
                (top+bottom)*.5+(.5*(top-bottom)+increase)*arc(std::sin(t)),gap);
        };
        auto outside=[&](int j){
            double t=2*pi*j/n;
            double r=std::max(std::abs(std::cos(t)),std::abs(std::sin(t)));
            return p((a+b)*.5+(b-a)*.5*std::cos(t)/r,2.76+.69*std::sin(t)/r);
        };
        for(int i=0;i<n;i++){
            m.quad(mat,outside(i),outside(i+1),edge(i+1,.055,0.),edge(i,.055,0.));
            m.quad(trim,edge(i,.055,0.),edge(i+1,.055,0.),edge(i+1,.032,.014),edge(i,.032,.014));
            m.quad(Seal,edge(i,.032,.014),edge(i+1,.032,.014),edge(i+1,0.,-.018),edge(i,0.,-.018));
        }
        for(int j=0;j<n/2;j++){
            auto glass=[&](int i){return edge(i,0.,-.018);};
            V a=glass(j),b=glass(j+1),c=glass(n-j-1),d=glass(n-j);
            m.smooth(Glazing,a,b,c,d,normal(a.y,a.z),normal(b.y,b.z),normal(c.y,c.z),normal(d.y,d.z));
        }
    }
};

void shell(Model& m,const Spec& s,ShellFace f){
    const auto id=s.bodySeries();
    const bool old=id==JNR103,black=id==JNR201,ginza=id==Ginza,diesel=id==KiHa40;
    const bool steel=id==JR205,oct=id==Osaka;
    const double edge=oct?1.313:diesel?1.405:ginza?1.362:1.453;
    const Surface base=steel||oct?Body:Paint;
    const double levels[]={.938,1.063,1.185,1.28,1.54,1.599,1.84,1.95,2.038,2.07};
    auto crown=[](double y){return 3.45+.36*std::sqrt(std::max(0.,1.-std::pow(y/1.65,6)));};
    auto arch=[](double y,double z){return V{0.,(1.08/1.65)*std::pow(y/1.65,5),(z-3.45)/.36}.unit();};
    for(int k:{-1,1}){
        auto y=[&](int i){return k*(i<=20?edge*i/20.:edge+(1.65-edge)*std::sin((i-20)*pi/24.));};
        for(int i=0;i<32;i++){
            double a=y(i),b=y(i+1);
            if(a>b)std::swap(a,b);
            double mid=std::abs((a+b)*.5);
            for(int j=0;j<9;j++){
                const double z=levels[j];
                Surface mat=base;
                if(oct && mid<1.316 && z>1.06)mat=Seal;
                if(steel && z>=1.54 && z<1.84)mat=z<1.599 && !s.yate25()?Stripe:Paint;
                if(steel && z>=(s.yate25()?2.038:1.84) && mid<edge)mat=Seal;
                if(black && z>=(s.t101()?1.95:1.84) && mid<edge)mat=Seal;
                if(ginza && z==1.95)mat=s.ginzaRetro()?Paint:Stripe;
                if(ginza && z>2.03 && mid<edge)mat=Seal;
                f.strip(m,mat,a,b,z,levels[j+1]);
            }
            // Cheek above the lights and curved return to the roof.
            if(i>=20)f.strip(m,base,a,b,2.07,3.45);
            double za=crown(a),zb=crown(b);
            Surface top=ginza?Stripe:oct?Body:(steel||black)&&i<20?Seal:base;
            V p=f.p(a,za),q=f.p(b,zb);
            m.smooth(top,f.p(a,3.45),f.p(b,3.45),q,p,f.normal(a,3.45),f.normal(b,3.45),
                     f.normal(b,zb),f.normal(a,za));
            Surface roof=ginza?Stripe:(mid>1.368?base:Alloy);
            m.smooth(roof,p,q,{-s.nose(),b,zb},{-s.nose(),a,za},
                     arch(a,za),arch(b,zb),arch(b,zb),arch(a,za));
            m.quad(Iron,f.p(b,.938),f.p(a,.938),{-s.nose(),a,.938},{-s.nose(),b,.938});
            if(!oct && !diesel && !s.t101()){
                double z=steel?1.867:ginza?1.071:1.862;
                f.strip(m,steel||ginza?Silver:base,a,b,z,z+.022,.013);
            }
        }
        crewDoor(m,s,k,point);
    }
    if(s.yate70()){
        f.pane(m,Paint,-edge,edge,-1.346,1.346,2.261,3.246,Paint);
        for(int k:{-1,1}){
            V c=f.p(.456*k,2.753,-.011);
            m.box(Seal,c,{.062,.076,1.032});
            m.box(Silver,c+V{.037,0,0},{.031,.042,1.029});
            m.box(Alloy,c-V{.038,0,0},{.042,.068,1.031});
        }
        V id=f.p(-.891,3.098,-.054);
        m.box(Seal,id,{.016,.362,.217});
        numberPlate(m,id+V{.009,0,0},{1,0,0},{0,1,0},"70",.135,Paint,Seal,false);
    }else if(old){
        f.pane(m,Paint,-edge,-.49,-1.357,-.553,2.282,3.285,Alloy);
        f.pane(m,Paint,-.49,.49,-.427,.427,2.282,3.285,Alloy);
        f.pane(m,Paint,.49,edge,.553,1.357,2.282,3.285,Alloy);
    }else if(s.t101()){
        // The guard's full-height corner pane sits beside the central
        // pillar. The wide driver's light has its own raised sill.
        f.pane(m,Seal,-edge,-.471,-1.346,-.566,2.319,3.213,Iron);
        f.pane(m,Seal,-.471,edge,-.361,1.358,2.337,3.115,Iron);
        V label=f.p(-1.123,3.035,-.046);
        m.box(CabGreen,label,{.015,.381,.171});
        numberPlate(m,label+V{.007,0.,0.},{1,0,0},{0,1,0},"T101",.085,Linen,CabGreen,false);
        for(int i=-18;i<18;i++){
            double a=i*.081,b=a+.081;
            auto edge=[](double y){return 3.759-.122*std::pow(y/1.458,4);};
            m.quad(Paint,f.p(a,edge(a),.019),f.p(b,edge(b),.019),
                   f.p(b,crown(b),.002),f.p(a,crown(a),.002));
        }
        for(int k:{-1,1}){
            V a=f.p(k*1.437,1.982,.021),b=f.p(k*1.437,3.598,.021);
            m.beam(Paint,a,b,.039,.037);
            m.beam(Paint,b,f.p(k*1.377,3.667,.013),.049,.039);
        }
        f.strip(m,Paint,-1.452,1.452,1.945,1.997,.017);
    }else if(s.yate25()){
        // The route blinds occupy the two upper lights. Underneath,
        // the left pane carries the green formation card.
        f.pane(m,Seal,-edge,-.476,-1.362,-.564,2.414,3.232,Iron);
        f.pane(m,Seal,-.476,edge,-.384,1.356,2.414,3.257,Iron);
        V card=f.p(-.867,3.095,-.047);
        m.box(CabGreen,card,{.022,.298,.175});
        numberPlate(m,card+V{.014,0,0},{1,0,0},{0,1,0},"25",.124,Paint,CabGreen,false);
        // An unpainted stainless eyebrow follows the cab roof.
        auto arc=[](double y){return 3.705-.123*std::pow(y/1.458,4);};
        for(int i=-18;i<18;i++){
            double a=i*.081,b=a+.081;
            m.quad(Body,f.p(a,arc(a),.016),f.p(b,arc(b),.016),
                   f.p(b,crown(b),.002),f.p(a,crown(a),.002));
        }
        for(int k:{-1,1}){
            V a=f.p(1.427*k,2.041,.021),b=f.p(1.427*k,3.551,.021);
            m.beam(Stripe,a,b,.034,.031);
            m.beam(Stripe,b,f.p(1.354*k,3.632,.018),.044,.041);
        }
    }else if(black||steel){
        f.pane(m,Seal,-edge,-.49,-1.373,-.556,2.266,steel?3.379:3.245,Iron);
        f.pane(m,Seal,-.49,edge,-.427,1.37,2.266,steel?3.379:3.245,Iron);
    }else if(ginza){
        for(auto edgePair:{std::pair{-edge,-.616},std::pair{-.616,.247},std::pair{.247,edge}}){
            double a=edgePair.first,b=edgePair.second;
            f.pane(m,s.ginzaRetro()?Paint:Seal,a,b,a+.072,b-.072,2.207,3.26,Iron);
            if(!s.ginzaSet())continue;
            for(double y:{a+.042,b-.042}){
                V lower=f.p(y,2.112,.021),upper=f.p(y,3.556,.016);
                m.beam(s.ginzaRetro()?Paint:Seal,lower,upper,.029,.031);
            }
            for(double z:{2.104,3.571})
                m.beam(s.ginzaRetro()?Paint:Iron,f.p(a,z,.017),f.p(b,z,.017),.039,.025);
        }
        if(s.ginzaSet()){
            for(int k:{-1,1})for(int i=0;i<12;i++){
                double a=i*.111*k,b=a+.111*k;
                auto edge=[&](double u){return f.p(u,3.568-.027*u*u,.021);};
                m.quad(Stripe,edge(a),edge(b),f.p(b,crown(b),.002),f.p(a,crown(a),.002));
                f.strip(m,s.ginzaRetro()?Paint:Silver,std::min(a,b),std::max(a,b),2.003,2.038,.026);
            }
            V label=f.p(1.212,3.122,-.041);
            m.box(CabGreen,label,{.018,.187,.148});
            numberPlate(m,label+V{.011,0,0},{1,0,0},{0,1,0},s.ginzaRetro()?"40":"08",.091,Linen,CabGreen,false);
        }
    }else if(diesel){
        f.pane(m,Paint,-edge,-.455,-1.34,-.532,2.305,3.295);
        f.pane(m,Paint,-.455,.455,-.285,.285,2.333,3.127);
        f.pane(m,Paint,.455,edge,.532,1.34,2.305,3.295);
    }else{
        f.pane(m,Seal,-edge,0.,-1.207,-.085,2.208,3.24);
        f.pane(m,Seal,0.,edge,.085,1.207,2.208,3.24);
    }
}

void lens(Model& m,V center,double r,bool on,bool tail=false,Surface rim=Alloy){
    auto ring=[&](Surface mat,double z,double end,double radius,int sides=20){
        m.tube(mat,center+V{z*r,0,0},center+V{end*r,0,0},radius*r,sides);
    };
    ring(Iron,-.548,.124,1.223);
    ring(rim,.081,.344,1.177);
    ring(Rubber,.336,.427,1.001);
    ring(tail?(on?RedLight:Carmine):(on?Light:Alloy),.418,.499,.865);
    ring(tail?(on?RedLight:Carmine):(on?Light:Seal),.498,.559,.582);
    if(on)m.lamps.push_back({center+V{.559*r,0,0},r*.865});
    if(on && !tail)for(double dy:{-.36,0.,.36})
        m.beam(Silver,center+V{.56*r,dy*r,-r*.689},center+V{.56*r,dy*r,r*.689},.003,.004);
}

void guard(Model& m,const Spec& s,int side){
    const double k=side;
    bool metro=s.metro(),diesel=s.series==KiHa40;
    for(double y:{.569,1.134}){
        m.box(Iron,{-.335,k*y,.798},{.364,.144,.318});
        m.box(Alloy,{-.25,k*y,.603},{.142,.184,.103});
    }
    if(metro){
        m.box(Shadow,{-.445,k*.959,.732},{.447,.962,.423});
        m.box(Body,{-.653,k*1.431,.717},{.586,.142,.466});
        m.box(Alloy,{-.635,k*1.493,.618},{.617,.143,.066});
        m.box(Alloy,{-.635,k*1.505,.768},{.617,.143,.041});
        if(s.bodySeries()==Ginza){
            m.box(Body,{-.194,k*.961,.589},{.214,.251,.47});
            m.box(Seal,{-.077,k*.961,.587},{.029,.134,.168});
        }
    }else if(s.t101()){
        // White snow skirt. Leave the central notch and the two side
        // slots open so the coupler and pipes are visible from above.
        auto p=[&](double y,double h){return V{-.044-.326*std::max(0.,y-1.268),k*y,h};};
        V a=p(0.,.302),b=p(.454,.302),c=p(.454,.544),d=p(0.,.544);
        m.quad(Enamel,a,b,c,d);
        V e=p(.632,.458),f=p(1.124,.458),g=p(1.124,.302);
        m.quad(Enamel,b,c,e,p(.632,.302));
        m.quad(Enamel,e,f,g,p(.632,.302));
        m.quad(Enamel,g,f,p(1.299,.458),p(1.299,.326));
        m.quad(Enamel,p(1.117,.452),p(1.117,.938),p(1.299,.938),p(1.299,.452));
        V h=p(1.569,.933),j=p(1.569,.434);
        m.quad(Enamel,p(1.299,.326),p(1.299,.938),h,j);
        m.quad(Enamel,h,j,j-V{.483,0,-.029},h-V{.483,0,0});
        m.beam(Alloy,a,g,.037,.023);
        m.beam(Alloy,g,j,.031,.021);
        m.beam(Iron,p(1.166,.438),p(1.166,.928),.024,.021);
        for(double z:{.373,.575,.871}){
            V r=p(1.217,z);
            m.tube(Alloy,r,r+V{.021,0,0},.019,7);
        }
    }else if(s.yate25()){
        // Open lower skirt, with a short return over each step.
        auto p=[&](double y,double z){return V{-.068-.531*std::max(0.,y-1.276),k*y,z};};
        V a=p(0,.288),b=p(.745,.288),c=p(.745,.493),d=p(0,.493);
        m.quad(Enamel,a,b,c,d);
        V e=p(1.262,.288),f=p(1.262,.605);
        m.quad(Enamel,b,e,f,p(.851,.605));
        m.triangle(Enamel,c,p(.851,.605),b);
        m.quad(Enamel,p(1.161,.596),p(1.161,.921),p(1.266,.921),p(1.266,.594));
        V g=p(1.547,.391),h=p(1.547,.915);
        m.quad(Enamel,e,g,h,p(1.26,.921));
        m.quad(Enamel,g,g-V{.41,0,-.06},h-V{.41,0,0},h);
        m.beam(Alloy,a,e,.028,.027);
        m.beam(Stripe,e,g,.026,.023);
        for(double z:{.461,.814}){
            V q=p(1.307,z);
            m.tube(Body,q,q+V{.019,0,0},.021,8);
        }
    }else if(s.series!=JNR103){
        // Folded sheet pilot and rolled lower edge, bolted to the hangers.
        const double w=diesel?1.22:1.47;
        V a{-.083,k*.481,.441},b{-.136,k*.561,.912},c{-.239,k*w,.94};
        V d{-.173,k*w,.491},e{-.103,k*(w-.236),.347};
        Surface base=diesel?Alloy:Iron;
        m.quad(base,a,b,c,d);m.triangle(base,a,d,e);
        m.quad(base,c,c-V{.314,0,0},d-V{.402,0,0},d);
        m.beam(Iron,a,b,.049,.094);
        m.beam(Alloy,a,e,.027,.029);
        m.beam(Seal,e,d,.034,.034);
        for(double t:{.2,.81}){
            V p=a+(b-a)*t;
            m.tube(Alloy,p,p+V{.061,0,0},.026,7);
        }
    }else{
        // No full fairing on this version of the 103. Expose the hoses
        // and the square equipment cases below the end beam.
        m.box(Iron,{-.326,k*1.234,.699},{.417,.451,.437});
        for(double y:{.953,1.134}){
            m.tube(Rubber,{-.117,k*y,.784},{-.006,k*y,.342},.046,9);
            m.tube(Alloy,{-.023,k*y,.416},{-.005,k*y,.34},.052,8);
        }
    }
}

// The Chuo service blind is a separate box bolted to the steel face.
// The Web presentation scrolls a printed sheet behind this aperture.
void chuoBox(Model& m,ShellFace f){
    for(int k:{-1,1}){
        m.box(Paint,{.042,k*.396,1.571},{.104,.103,.516});
        m.tube(Paint,{-.019,k*.335,1.624},{.119,k*.335,1.624},.067,10);
        V a=f.p(k*1.01,1.47,.013),b=f.p(k*1.151,1.568,.021);
        for(auto c:{a,b})m.tube(Paint,c,c+V{.061,0,0},.013,8);
        m.tube(Paint,a+V{.061,0,0},b+V{.061,0,0},.014,9);
    }
    m.box(Paint,{.141,0.,1.561},{.187,1.161,.593});
    m.box(Paint,{.236,0.,1.604},{.036,.944,.368});
    m.box(Iron,{.259,0.,1.604},{.014,.917,.347});
    m.box(Linen,{.267,0.,1.604},{.009,.881,.32});
    for(int k:{-1,1}){
        m.box(Paint,{.249,k*.451,1.605},{.052,.031,.358});
        m.box(Paint,{.242,0,1.604+k*.167},{.064,.931,.024});
        for(double h:{1.324,1.781})m.tube(Alloy,{.224,k*.527,h},{.243,k*.527,h},.016,7);
    }
    m.box(Paint,{.129,0.,1.146},{.296,.731,.054});
    m.box(Alloy,{.178,0.,1.178},{.179,.643,.014});
    for(int i=-4;i<=4;i++)m.box(Paint,{.188,.073*i,1.187},{.159,.019,.009});
}

// Crown-shaped farewell board of the 26 June 1988 Yamanote run.
void farewell(Model& m){
    for(int i=-8;i<8;i++){
        ShellFace{JNR103}.strip(m,Silver,i*.171,(i+1)*.171,2.047,2.114,.024);
    }
    constexpr double width=1.018;
    constexpr double h[]={2.022,1.766,2.034,1.766,2.022};
    for(int j=0;j<4;j++){
        const double y=(j-2)*width*.5,u=(j-1)*width*.5;
        V a{.136,y,1.146},b{.136,u,1.146},c{.136,u,h[j+1]},d{.136,y,h[j]};
        m.quad(CabBlue,a,b,c,d);
        for(auto side:{std::pair{d,c},std::pair{a,b}})m.beam(Bronze,side.first,side.second,.043,.031);
        if(j==0 || j==3)m.beam(Bronze,j?b:a,j?c:d,.041,.036);
    }
    for(int k:{-1,1}){
        for(double z:{1.204,1.739})m.tube(Paint,{-.022,k*.667,z},{.134,k*.667,z},.043,9);
        for(int j=0;j<2;j++){
            double y=(j?1.141:.287)*k,h=j?1.556:1.843;
            V a{j?.061:.19,y,h},b=a+V{0,k*.194,0};
            for(auto c:{a,b})m.tube(Paint,c-V{j?.082:.201,0,0},c,.017,7);
            m.tube(Paint,a,b,.016,8);
        }
        for(double z:{1.243,1.761})m.tube(Silver,{.131,k*.924,z},{.148,k*.924,z},.02,8);
    }
    auto type=[&](double z,std::string_view text,double height,Surface mat){
        numberPlate(m,{.14,0,z},{1,0,0},{0,1,0},text,height,mat,CabBlue,false);
    };
    type(1.825,"103",.109,Yellow);
    type(1.578,"YAMANOTE",.175,Linen);
    type(1.308,"1988.6.26",.118,Enamel);
}

void lowerFace(Model& m,const Spec& s,ShellFace f,bool rear){
    const auto id=s.bodySeries();
    bool steel=id==JR205,diesel=id==KiHa40,ginza=id==Ginza;
    drawgear(m,s);
    for(int k:{-1,1}){
        guard(m,s,k);
        if(id==Osaka)continue;
        double y=k*(ginza?1.221:diesel?1.17:1.172);
        V c=f.p(y,steel?1.341:ginza?1.564:diesel?1.726:1.309,.044);
        lens(m,c,steel?.082:.076,rear,true,steel?Silver:Paint);
        if(steel)lens(m,f.p(y,1.724,.045),.134,!rear);
        if(s.yate25()){
            V a=f.p(k*.054,1.959,.044),b=f.p(k*.559,1.959,.044);
            m.tube(Stripe,a,b,.018,10);
            for(V p:{a,b})m.tube(Silver,p-V{.056,0.,0.},p,.021,10);
            m.box(Body,{.016,k*.853,1.084},{.103,.628,.046});
            m.box(Alloy,{.032,k*.853,1.061},{.089,.624,.023});
        }
        if(!ginza && !s.jnrLocal()){
            double z=steel?1.978:diesel?1.963:1.857;
            double begin=diesel?.54:.108,end=diesel?1.087:steel?.722:.823;
            V a=f.p(k*begin,z,.078),b=f.p(k*end,z,.078);
            for(auto v:{a,b})m.tube(Alloy,v-V{.088,0,0},v,.019,7);
            m.tube(steel?Silver:Alloy,a,b,.017,8);
            m.box(Iron,{-.023,k*.867,.936},{.225,1.146,.036});
            m.box(Alloy,{.071,k*.867,.954},{.066,1.151,.018});
        }
        if((id==JNR103 || id==JNR201) && !s.jnrLocal()){
            m.beam(Paint,f.p(k*.931,1.486,.013),f.p(k*1.386,1.486,.018),.039,.042);
            m.beam(Paint,f.p(k*1.059,1.312,.016),f.p(k*1.259,1.312,.016),.052,.192);
        }
        if(diesel){
            lens(m,f.p(k*1.096,3.549,.066),.14,!rear,false,Paint);
            for(double z:{1.312,1.565,1.818}){
                V p=f.p(k*.483,z,.085);
                m.tube(Silver,p,p+V{0,k*.124,.022},.015,7);
                for(double u:{0.,.124})m.tube(Paint,p+V{0,k*u,0},p+V{-.091,k*u,0},.018,7);
            }
            for(double y:{.791,1.316}){
                V p=f.p(k*y,1.218,.132);
                m.tube(Paint,p,p-V{.142,0,0},.091,12);
                m.tube(Iron,p,p+V{.022,0,0},.061,10);
            }
            m.beam(Paint,f.p(k*.277,1.292,.067),f.p(k*.404,1.754,.074),.117,.091);
        }
        if(steel){
            m.beam(Silver,f.p(k*.164,1.113,.048),f.p(k*1.339,1.113,.048),.05,.034);
            m.tube(Alloy,f.p(k*1.386,1.04,.045),f.p(k*1.386,1.151,.045),.016,8);
        }
    }
    if(id==Osaka)return;
    if(ginza || diesel){
        double a=ginza?-.616:-.455,b=ginza?.247:.455;
        double low=ginza?1.146:1.103,top=ginza?3.447:3.231;
        for(double y:{a,b}){
            m.tube(Seal,f.p(y,low,.015),f.p(y,top,.012),.022,8);
            m.tube(ginza?Seal:Paint,f.p(y+.019,low,.029),f.p(y+.019,top,.027),.017,8);
        }
        for(double z:{low,top})m.beam(Seal,f.p(a,z,.023),f.p(b,z,.023),.043,.034);
        if(ginza){
            const char* serial=s.ginzaRetro()?(rear?"1040":"1140"):s.ginzaSet()?(rear?"1008":"1108"):"1101";
            numberPlate(m,f.p((a+b)*.5,1.553,.032),{1,0,0},{0,1,0},serial,.136,Iron,Paint,false);
            const Surface lip=s.ginzaRetro()?Paint:Alloy;
            for(double z:{1.007,1.04,1.073})m.box(lip,{.015,0,z},{.038,2.845,.017});
            if(s.ginzaSet()){
                for(int i:{-1,1}){
                    V p=f.p(i*1.067,1.091,.062);
                    m.box(lip,p,{.094,.714,.048});
                    for(double y:{-.264,.264})m.box(Iron,p+V{.021,y,-.024},{.083,.037,.039});
                }
                for(double u:{a+.179,b-.179}){
                    V p=f.p(u,1.189,.041);
                    m.tube(Iron,p-V{0,.052,0},p+V{0,.052,0},.021,9);
                }
            }
        }else{
            m.box(Iron,{.076,-.299,2.088},{.04,.157,.063});
            m.tube(Silver,{.106,-.327,2.089},{.106,-.131,2.089},.022,8);
            m.box(Alloy,{.093,0,1.086},{.26,.919,.049});
            m.tube(Paint,{.081,-.326,1.214},{.081,.326,1.214},.024);
        }
    }else{
        m.box(Alloy,{.018,0,.996},{.184,.846,.031});
        m.box(Iron,{.061,0,.97},{.112,.698,.028});
        if(s.t101())chuoBox(m,f);
        else if(s.yate70())farewell(m);
        else if(!s.yate25())numberPlate(m,f.p(-1.16,2.089,.035),{1,0,0},{0,1,0},
                    id==JNR103?"241":steel?"35":"136",.082,Shell,Paint,false);
    }
    if(s.ginzaRetro()){
        // Set 1140 recalls the single lantern above the escape door.
        V p=f.p(0.,3.644,.041);
        m.tube(Seal,p-V{.18,0,0},p+V{.077,0,0},.207,32);
        m.tube(Iron,p+V{.074,0,0},p+V{.103,0,0},.199,32);
        lens(m,p+V{.11,0,0},.147,!rear,false,Seal);
        for(int k:{-1,1}){
            V q=p+V{.043,k*.206,.018};
            m.tube(Iron,q,q+V{0,k*.044,.0},.04,12);
            m.beam(Seal,q,p+V{.017,k*.153,-.174},.039,.029);
        }
    }else if(id==JNR103||ginza||id==JNR201){
        bool dark=id==JNR201;
        Surface color=dark?Seal:ginza?Stripe:Paint;
        double z=dark?3.514:3.563;
        V c=f.p(0,z,s.t101()?-.031:.075);
        if(!s.t101())m.box(color,c-V{.066,0,0},{.192,.438,.353});
        for(double k:{-1.,1.}){
            V p=c+V{0,k*(s.t101()?.241:.191),0};
            m.tube(color,p-V{.167,0,0},p+V{.032,0,0},s.t101()?.16:.181,24);
            lens(m,p+V{s.t101()?.041:.057,0,0},s.t101()?.106:dark?.117:.121,!rear,false,dark && !s.t101()?Iron:Alloy);
        }
    }
}

// On the 400 the octagonal face sits forward of the stainless flanks.
// Each diagonal corner has a black recess for two rows of small LEDs.
void octagon(Model& m,ShellFace f,bool rear){
    for(int k:{-1,1}){
        auto rim=[&](double y,double z){return f.p(y*k,z,.084);};
        V edges[]={rim(0,1.092),rim(.933,1.092),rim(1.307,1.474),rim(1.307,3.204),
                   rim(.904,3.605),rim(0,3.605)};
        for(int i=0;i<5;i++){
            V a=edges[i],b=edges[i+1];
            m.beam(Body,a-V{.076,0,0},b-V{.076,0,0},.136,.119);
            m.beam(Paint,a,b,.071,.083);
            m.beam(Silver,a+V{.021,0,-.029},b+V{.021,0,-.029},.01,.013);
        }
        m.quad(Seal,f.p(0,3.443,.033),f.p(.907*k,3.443,.033),edges[4],edges[5]);
        for(double z:{1.271,3.405}){
            double sign=z>2?1.:-1.;
            // Planar socket on the diagonal, proud of the rolled corner.
            auto housing=[&](double y,double height){
                return V{.052-.052*(z-1.42)-(y-1.313)*.388,k*y,z+height*sign};
            };
            V a=housing(1.024,.228),b=housing(1.376,-.209);
            V c=housing(1.543,-.098),d=housing(1.497,.206);
            auto pad=[&](double x,double y){
                return a*((1.-x)*(1.-y))+b*(x*(1.-y))+c*(x*y)+d*((1.-x)*y);
            };
            m.quad(Seal,a,b,c,d);
            // Close the silver fascia between the octagon and the lamp.
            V edge1=z>2?edges[4]:edges[1],edge2=z>2?edges[3]:edges[2];
            m.quad(Body,edge1-V{.048,0,0},edge2-V{.048,0,0},b,a);
            for(auto edge:{std::pair{a,b},std::pair{b,c},std::pair{c,d},std::pair{d,a}}){
                m.beam(Alloy,edge.first,edge.second,.038,.033);
                m.quad(Body,edge.first,edge.second,edge.second-V{.329,0,0},edge.first-V{.329,0,0});
            }
            for(int j=0;j<3;j++){
                for(double row:{.28,.59}){
                    V center=pad(.315+j*.207,row);
                    m.lamps.push_back({center+V{.033,0,0},.028});
                    m.tube(Iron,center-V{.037,0,0},center+V{.023,0,0},.044,9);
                    m.tube(rear?RedLight:Light,center+V{.024,0,0},center+V{.033,0,0},.028,10);
                }
            }
        }
        for(double y:{.025,.051})m.beam(Iron,f.p(k*y,1.207,.024),f.p(k*y,3.54,.017),.015,.019);
        m.quad(Glazing,f.p(k*1.407,1.577,.044),f.p(k*1.516,1.721,.066),
                       f.p(k*1.516,3.124,.066),f.p(k*1.407,3.225,.044));
        for(double z:{1.58,3.189})
            m.beam(Silver,f.p(k*1.405,z,.051),f.p(k*1.647,z+(z>3.?-.091:.096),.034),.071,.076);
    }
    numberPlate(m,f.p(-.638,1.722,.041),{1,0,0},{0,1,0},"406-02",.123,Shell,Seal,false);
}

void signCabinet(Model& m,Series id){
    bool older=id==JNR103||id==JNR201||id==KiHa40;
    Surface trim=older?Moss:id==Osaka?Console:Alloy;
    double floor=id==JNR201?3.246:3.288, rear=id==Osaka?-.502:-.389;
    const double span=.947;
    m.box(Iron,{rear+.088,0,floor+.173},{.173,2.905,.333});
    for(int k=-1;k<=1;k++){
        double y=k*span;
        m.box(trim,{rear-.021,y,floor+.174},{.04,span-.007,.312});
        m.box(Rubber,{rear-.039,y,floor+.035},{.023,span-.025,.022});
        for(double u:{-.404,.404}){
            V c{rear-.045,y+u,floor+.278};
            m.tube(Alloy,c,c-V{.009,0,0},.012,7);
            m.box(Iron,{rear-.053,y+u,floor+.051},{.031,.067,.032});
        }
        if(k==0){
            for(int i=0;i<6;i++)m.box(Iron,{rear-.041,y,floor+.114+i*.024},{.009,.534,.012});
        }else{
            m.box(Seal,{rear-.057,y,floor+.181},{.037,.253,.092});
            m.box(Alloy,{rear-.072,y,floor+.181},{.02,.224,.039});
        }
    }
    // Roller blind stored just above the aperture.
    m.tube(Seal,{rear+.036,-1.326,floor},{rear+.036,1.326,floor},.028);
    m.tube(Alloy,{rear+.036,-1.232,floor},{rear+.036,1.232,floor},.029);
    for(int k:{-1,1}){
        double y=k*(id==Osaka?1.227:1.392);
        m.box(trim,{rear+.146,y,2.839},{.14,.077,.941});
        m.box(Seal,{rear+.069,y,2.957},{.027,.029,.683});
        for(double z:{2.661,3.181}){
            V p{rear+.042,y,z};
            m.tube(Silver,p,p+V{.029,0,0},.012,7);
        }
    }
}
}

Headboard headboard(const Spec& s){
    if(s.kihaPair())return {{-.176,0,3.463},.685,.207,{-.192,-.763,1.568},.391,.124};
    if(s.osaka400())return {{-.031,.63,3.32},.784,.199,{-.064,-.63,1.62},.581,.103};
    switch(s.bodySeries()){
        case E233:return {{-.213,0,3.543},1.587,.267,{-.025,-1.065,1.988},.387,.098};
        case Loop323:return {{-.168,-.957,3.36},.814,.2,{-.069,0,3.39},.648,.218,.157};
        case E235:return {{-.059,0,3.543},1.587,.267,{-.046,-1.065,1.988},.387,.098};
        case JNR103:return {{.084,.921,3.514},.782,.236,{.083,-.941,3.514},.607,.195};
        case JNR201:return {{.027,.911,3.482},.809,.221,{.026,-.96,3.482},.553,.19};
        case JR205:return {{-.021,.645,3.459},.879,.174,{-.022,-.936,3.459},.485,.154};
        case Ginza:return {{.013,.811,3.418},.819,.208,{-.006,-.969,3.423},.46,.166};
        case Osaka:return {{-.049,.683,3.334},.767,.175,{-.062,-.689,3.345},.481,.149};
        case KiHa40:return {{.113,0,3.486},.776,.236,{.076,-.875,1.585},.369,.123};
        default:return {};
    }
}

void localFront(Model& m,const Spec& s,bool rear){
    if(s.kihaPair())return kiha::front(m,s,rear);
    if(s.osaka400())return osaka400::front(m,s,rear);
    const auto id=s.bodySeries();
    const ShellFace f{id};
    shell(m,s,f);
    signCabinet(m,id);
    lowerFace(m,s,f,rear);
    if(id==Osaka)octagon(m,f,rear);
    const bool rollsign=id==JNR103||id==KiHa40;
    const auto board=headboard(s);
    for(bool run:{false,true}){
        V p=run?board.run:board.center;
        double w=run?board.runWidth:board.width,h=run?board.runHeight:board.height;
        m.box(rollsign?Paint:Seal,p-V{.068,0,0},{.095,w+.088,h+.079});
        m.box(rollsign?Alloy:Iron,p-V{.034,0,0},{.032,w+.048,h+.038});
        m.box(Seal,p-V{.028,0,0},{.027,w+.014,h+.013});
        if(run){
            numberPlate(m,p-V{.016,0,0},{1,0,0},{0,1,0},s.ginzaRetro()?"71":id==Ginza?"77":id==Osaka?"14":s.yate70()?"25":s.t101()?"09T":"125",h*.595,Shell,Seal,false);
        }else{
            const char* name=id==Ginza?"GINZA":id==Osaka?"OSAKA":id==JNR201?"CHUO":"LOCAL";
            destination(m,name,p.x-.029,p.z,std::min(.024,h*.132),p.y);
        }
    }
    if(s.ginzaSet())return;
    for(double y:{-.914,.914}){
        V p{-s.nose()+.467,y,3.747};
        m.box(id==Ginza?Stripe:Alloy,p,{.413,.248,.154});
        m.tube(Seal,p+V{0,0,.045},p+V{0,0,.153},.048,10);
        m.tube(Alloy,p+V{0,0,.146},p+V{0,0,.299},.021,8);
    }
}
WiperSweep localGlass(const Spec& s){
    if(s.kihaPair())return {2.444,3.128,.34,true,.949,true};
    if(s.osaka400())return {2.023,3.131,.436,true,.641,true};
    switch(s.bodySeries()){
        case JNR103:return {2.309,3.219,.337,true,.951};
        case JNR201:return {2.293,3.194,.342,true,.956};
        case JR205:return {2.291,3.159,.347,true,.954};
        case Loop323:return {2.219,3.183,.352,true,.917};
        case Ginza:return {2.257,3.201,.245,true,.973};
        case Osaka:return {2.257,3.186,.448,true,.648};
        case KiHa40:return {2.343,3.174,.308,true,.927};
        default:return {2.171,3.178,.539,true,.703};
    }
}

void uprightBlades(Model& m,const Spec& s,double sweep){
    const WiperSweep w=windscreen(s);
    auto p=[&](double y,double z,double depth){
        if(s.aichi())return aichi::point(y,z,depth);
        if(s.kintaro())return kintaro::point(y,z,depth);
        if(s.momotaro())return koki::point(y,z,depth);
        if(s.railCargo())return parcel::point(y,z,depth);
        if(s.kihaPair())return V{kiha::face+depth,y,z};
        if(s.osaka400())return osaka400::glassPoint(y,z,depth);
        if(s.category()==Group::Local)return point(s.bodySeries(),y,z,depth);
        if(!s.locomotive())return express::Hull(s).point(y,z,depth);
        double offset=s.series==DD51 && s.nose()>5.?s.nose()-2.4:0.;
        return powerPoint(s.bodySeries(),y,z,depth-offset);
    };
    const double u=std::clamp(sweep,-1.,1.)*(w.parkRight?-1.:1.);
    for(int k:{-1,1}){
        if(k<0 && !w.pair)continue;
        double y=w.pair?k*(w.offset-u*w.reach):u*w.reach;
        double x=w.pair?k*(w.offset-w.reach*.62):0.,z=w.bottom-.138;
        if(s.aichi()){x=k*1.076;z=3.562;}
        if(s.kintaro()){x=k*1.022;z=2.541;}
        if(s.momotaro()){x=k*1.207;z=2.669;}
        if(s.railCargo()){x=k*.925;z=2.611;}
        if(s.kihaPair()){x=k*.804;z=2.331;}
        if(s.osaka400()){x=k*.703;z=1.786;}
        if(s.laview()){x=k*.678;z=1.821;}
        if(s.shiki()){x=k*.347;z=1.928;}
        if(s.mizukaze()){x=k*.354;z=3.359;}
        if(s.nanatsu()){x=k*.881;z=3.493;}
        if(s.saphir()){x=k*.691;z=1.764;}
        V pivot=p(x,z,.064);
        m.tube(Rubber,pivot-V{.093,0,0},pivot,.049,12);
        m.tube(Alloy,pivot,pivot+V{.015,0,0},.032,7);
        auto blade=[&](double t,bool upper){
            return p(y+(w.pair?-k:1)*u*(t-.5)*.051,w.bottom+t*(w.top-w.bottom),
                .013+(upper?.018+.023*std::sin(pi*t):0.));
        };
        V joint=blade(.397,true);
        auto arm=[&](double t,double gap){
            return p(std::lerp(x,joint.y,t)-gap,std::lerp(z,joint.z,t),.061+.024*std::sin(pi*t));
        };
        int n=s.laview()?10:s.scenic() || s.nanatsu()?6:1;
        for(int j=0;j<n;j++){
            double a=double(j)/n,b=double(j+1)/n;
            m.beam(Rubber,arm(a,0.),arm(b,0.),.027,.023);
            m.beam(Iron,arm(a,k*(.051-.024*a)),arm(b,k*(.051-.024*b)),.013,.013);
        }
        for(int j=0;j<9;j++)for(bool spring:{false,true}){
            m.beam(spring?Iron:Rubber,blade(j/9.,spring),blade((j+1)/9.,spring),.018,spring?.011:.023);
        }
        m.box(Iron,joint,{.04,.061,.056});
    }
}
}
