#include "Kushiro.h"

namespace rail::kushiro {
namespace {
void torus(Model& m,V o,Surface s,double r,double wire,int steps=24){
    auto a=[&](int i){return o+V{r*std::cos(i*2.*pi/steps),r*std::sin(i*2.*pi/steps),0};};
    for(int i=0;i<steps;i++)m.tube(s,a(i),a(i+1),wire,6);
}
void ironPot(Model& m,V o){
    // Meridian of a daruma stove, from the ash pan to the cooking ring.
    struct Ring { double r,h; };
    constexpr Ring rows[]={{.124,-.672},{.161,-.646},{.161,-.615},{.128,-.581},
                           {.116,-.484},{.149,-.422},{.195,-.379},{.227,-.31},
                           {.239,-.233},{.232,-.175},{.216,-.128},{.183,-.09},
                           {.164,-.083},{.166,-.052},{.199,-.041},{.199,-.028},{.122,-.028}};
    auto point=[&](Ring ring,double a){return o+V{ring.r*std::cos(a),ring.r*std::sin(a),ring.h};};
    for(size_t j=1;j<std::size(rows);j++)for(int i=0;i<36;i++){
        auto a=rows[j-1],b=rows[j];
        double angle=i*pi/18.,next=(i+1)*pi/18.;
        auto n=[&](double t){return V{(b.h-a.h)*std::cos(t),(b.h-a.h)*std::sin(t),a.r-b.r}.unit();};
        m.smooth(j>13?Iron:CabSlate,point(a,angle),point(a,next),point(b,next),point(b,angle),
                 n(angle),n(next),n(next),n(angle));
    }
    auto p=[&](double x,double y,double h){return o+V{x,y,h};};
    m.box(Iron,p(0,0,-.692),{.371,.35,.085});
    m.box(BoilerBlack,p(0,-.05,-.711),{.325,.332,.049});
    m.tube(Seal,p(0,0,-.073),p(0,0,-.045),.134,24);
    m.tube(Hearth,p(0,0,-.052),p(0,0,-.034),.103,24);
    for(int j=0;j<18;j++){
        double t=j*2.41,r=.021+.079*(j%4)/3.;
        V c=p(r*std::cos(t),r*std::sin(t),-.049);
        m.tube(j%3?BoilerBlack:Carmine,c,c+V{.011,.009,.022+.003*(j%3)},.021+j%3*.004,6);
    }
    torus(m,p(0,0,-.059),Iron,.17,.009);
    // Rim, access hatch, three vents, hinge and drop handle.
    m.box(CabSlate,p(0,-.194,-.247),{.281,.111,.237});
    m.box(Iron,p(0,-.25,-.247),{.257,.026,.217});
    m.box(CabSlate,p(0,-.265,-.247),{.233,.027,.19});
    m.tube(Iron,p(0,-.277,-.247),p(0,-.291,-.247),.086,26);
    m.tube(CabSlate,p(0,-.29,-.247),p(0,-.302,-.247),.068,26);
    for(int j=0;j<3;j++){
        double t=j*2*pi/3+pi*.5;
        V a=p(.042*std::cos(t),-.303,-.247+.042*std::sin(t));
        m.tube(Seal,a,a+V{0,-.003,0},.019,11);
        m.tube(Hearth,a+V{0,-.002,0},a+V{0,-.005,0},.011,10);
    }
    m.tube(Bronze,p(0,-.296,-.247),p(0,-.327,-.247),.016,9);
    m.tube(BoilerBlack,p(0,-.327,-.247),p(-.014,-.344,-.345),.012,8);
    for(double h:{-.318,-.181}){
        m.box(Iron,p(.136,-.266,h),{.083,.043,.038});
        m.tube(BoilerBlack,p(.136,-.28,h-.021),p(.136,-.28,h+.021),.015,7);
    }
    m.box(Iron,p(-.148,-.284,-.246),{.116,.051,.031});
    m.tube(Bronze,p(-.199,-.28,-.244),p(-.199,-.311,-.244),.017,8);
    m.box(Iron,p(0,-.123,-.598),{.236,.113,.114});
    for(int j=-4;j<=4;j++)m.box(Seal,p(j*.023,-.181,-.592),{.015,.012,.063});
    m.box(Iron,p(0,-.207,-.666),{.293,.198,.026});
    // The wire rack is separate from the iron lip. Leave a clear
    // top plane for the small food model in the shop.
    torus(m,p(0,0,-.006),Zinc,.257,.0055,44);
    for(int i=-9;i<=9;i++){
        double d=.025*i,x=std::sqrt(.257*.257-d*d);
        m.tube(Alloy,p(d,-x,-.004),p(d,x,-.004),.0021,5);
        m.tube(Zinc,p(-x,d,-.009),p(x,d,-.009),.0021,5);
    }
}
}

void stove(Model& m,Plan plan){
    V o=plan.grill();
    auto p=[&](double x,double y,double z){return V{o.x+x,y,z};};
    ironPot(m,o);
    m.box(Iron,p(0,.869,1.214),{1.089,.917,.054});
    m.box(CabSlate,p(0,.869,1.241),{1.021,.861,.024});
    // A three-sided tubular guard. Low turns keep the sill and
    // outside view unobstructed when seated in the next bay.
    double rail=2.147;
    for(double k:{-1.,1.}){
        double x=.541*k;
        m.tube(PersimmonWood,p(x,.356,rail),p(x,1.271,rail),.022,9);
        for(double y:{.356,.907,1.26}){
            m.tube(PersimmonWood,p(x,y,floor),p(x,y,rail),.021,9);
            m.tube(BoilerBlack,p(x,y,1.191),p(x,y,1.229),.048,10);
        }
        m.tube(Iron,p(x,.362,1.321),p(x,1.251,1.321),.016,7);
        m.box(Alloy,p(x,1.142,1.713),{.052,.172,.081});
    }
    for(double z:{rail,1.321})
        m.tube(PersimmonWood,p(-.541,.356,z),p(.541,.356,z),.021,9);
    m.tube(CabSlate,p(0,.915,1.771),p(0,1.146,1.866),.093,21);
    m.tube(CabSlate,p(0,1.145,1.815),p(0,1.145,2.898),.088,19);
    m.tube(CabSlate,p(0,1.145,2.859),p(0,.083,3.425),.088,19);
    m.tube(CabSlate,p(0,.083,3.374),p(0,.083,4.111),.089,19);
    for(double z:{1.972,2.188,2.713,2.846,3.864,4.061}){
        double y=z>3.? .083:1.145;
        m.tube(Iron,p(0,y,z),p(0,y,z+.019),.094,20);
    }
    m.tube(BoilerBlack,p(0,.083,3.419),p(0,.083,3.465),.202,22);
    m.box(Iron,p(0,.083,3.846),{.486,.486,.117});
    m.tube(Seal,p(0,.083,4.119),p(0,.083,4.127),.093,17);
    for(int k:{-1,1})m.box(CabSlate,p(k*.061,.083,4.144),{.016,.103,.119});
    m.tube(Iron,p(0,.083,4.192),p(0,.083,4.223),.143,18);
    // Open coal scuttle and shovel by the rail.
    const double dx=plan.cafe()?.896:-.896;
    m.box(Iron,p(dx,.814,1.316),{.498,.594,.24});
    m.box(Seal,p(dx,.814,1.452),{.492,.58,.031});
    for(int j=0;j<57;j++){
        double a=(j*31%59)/59.-.5,b=(j*43%59)/59.-.5;
        V c=p(dx+a*.411,.829+.493*b,1.467-.046*(a*a+b*b));
        m.tube(j%4?BoilerBlack:Iron,c,c+V{.031,-.027,.049},.039+j%3*.01,5);
    }
    for(double k:{-1.,1.}){
        m.box(CabSlate,p(dx+k*.24,.814,1.409),{.018,.596,.147});
        m.box(CabSlate,p(dx,.814+k*.29,1.409),{.474,.014,.145});
    }
    m.box(Iron,p(dx,.897,1.551),{.17,.186,.021});
    m.tube(CherryWood,p(dx,.836,1.551),p(dx,.456,1.643),.017,9);
}
}
