#include "Geometry.h"
#include "NumberPlate.h"

namespace rail {
namespace {
// Type 35 refreshment room at the Osaka end of the car. The seats at
// the counter are free to use and are separate from the 40 ticketed places.
void top(Model& m,double x,double y,double z,double span,double width){
    // Thin red laminate over an aluminium extrusion, with rounded ends.
    constexpr int steps=5;
    constexpr double radius=.049;
    auto edge=[&](int i,double h){
        const int corner=(i/(steps+1))%4;
        double a=(corner+double(i%(steps+1))/steps)*pi*.5;
        return V{x+(corner==0 || corner==3?1:-1)*(.5*span-radius)+radius*std::cos(a),
                 y+(corner<2?1:-1)*(.5*width-radius)+radius*std::sin(a),z+h};
    };
    for(int i=0;i<4*(steps+1);i++){
        const V a=edge(i,0),b=edge(i+1,0);
        m.triangle(Carmine,{x,y,z},a,b);
        m.quad(Silver,edge(i,-.037),edge(i+1,-.037),b,a);
        m.triangle(Alloy,{x,y,z-.037},edge(i+1,-.037),edge(i,-.037));
    }
}

void swivel(Model& m,double x,Surface finish){
    auto post=[&](Surface mat,double a,double b,double r){
        m.tube(mat,{x,-.743,a},{x,-.743,b},r,14);
    };
    post(Iron,1.272,1.296,.146);
    post(Alloy,1.296,1.322,.115);
    post(Silver,1.322,1.893,.046);
    post(Console,1.848,1.93,.078);
    post(Silver,1.93,1.946,.135);
    // Continuous bent shell. Round the front lip, dish the seat pan,
    // then curl up to a short back. Sides wrap inwards at the top.
    struct Section { double y,z,w,bow; };
    constexpr Section shape[]={
        {-.94,1.945,.139,0},{-.942,1.971,.157,0},{-.93,1.983,.169,0},
        {-.887,1.989,.187,0},{-.769,1.969,.19,0},{-.654,1.971,.19,.006},
        {-.608,1.985,.19,.015},{-.582,2.024,.189,.025},{-.571,2.092,.184,.039},
        {-.558,2.168,.176,.046},{-.557,2.185,.159,.044},{-.557,2.194,.137,.039}
    };
    constexpr int last=int(std::size(shape))-1;
    auto profile=[&](int i,int j,bool under){
        const auto& s=shape[i];
        const double u=j/4.-1.;
        const double bend=std::clamp((i-5.)/3.,0.,1.);
        return V{x+u*s.w,s.y-u*u*s.bow+(under?.023*bend:0.),
                 s.z+.009*u*u*(1.-bend)-(under?.023*(1.-bend):0.)};
    };
    for(int j=0;j<8;j++){
        for(bool f:{false,true})for(int i=0;i<last;i++){
            int l=f?j+1:j,r=f?j:j+1;
            m.quad(finish,profile(i,l,f),profile(i,r,f),profile(i+1,r,f),profile(i+1,l,f));
        }
        for(int i:{0,last})m.quad(finish,profile(i,j,false),profile(i,j,true),
                                profile(i,j+1,true),profile(i,j+1,false));
    }
    for(int j:{0,8})for(int i=0;i<last;i++)
        m.quad(finish,profile(i,j,false),profile(i+1,j,false),profile(i+1,j,true),profile(i,j,true));
}

// The fan dial on the tiled bulkhead is driven by the same speed as
// the driver's instrument. Positive car Y is left when facing Osaka.
constexpr V pivot{-2.097,-1.013,2.462};
double angle(double kmh){return (.5-std::clamp(kmh/250.,0.,1.))*1.63;}
V radial(double a){return {0,std::sin(a),std::cos(a)};}
void wallDial(Model& m){
    // The bezel splays out above the needle. The glass and two nested
    // metal lips follow the shallow curve across the top of the case.
    auto arc=[](int i,double x,double trim,bool top){
        const double t=i/12.-1.;
        return pivot+V{x,t*((top?.358:.301)-trim),top?.464-.036*t*t-trim:.139+trim};
    };
    for(int i=0;i<24;i++){
        m.quad(Linen,arc(i+1,-.004,.018,false),arc(i,-.004,.018,false),
                     arc(i,-.004,.018,true),arc(i+1,-.004,.018,true));
        auto lip=[&](Surface id,double x,double a,double u,double b){
            for(bool high:{false,true})
                m.quad(id,arc(i,x,a,high),arc(i+1,x,a,high),arc(i+1,u,b,high),arc(i,u,b,high));
            if(i==0 || i==23){
                int end=i==0?0:24;
                m.quad(id,arc(end,x,a,false),arc(end,x,a,true),arc(end,u,b,true),arc(end,u,b,false));
            }
        };
        lip(Iron,.048,0.,-.015,0.);
        lip(Silver,-.015,0.,-.018,.009);
        lip(Seal,-.018,.009,-.004,.018);
    }
    for(int i=0;i<=25;i++){
        double a=angle(i*10.);
        V p=pivot+radial(a)*.355;
        m.tube(Iron,p-V{.004,0,0},p-V{.007,0,0},i%5?.0034:.0052,8);
        if(i%5==0)numberPlate(m,p+V{0,0,.035+.031*std::pow(std::abs(a)/.815,4)},{-1,0,0},{0,-1,0},
                              std::to_string(i*10),.028,Console,Body,false);
    }
    numberPlate(m,pivot+V{0,0,.227},{-1,0,0},{0,-1,0},"KM/H",.023,Console,Body,false);
}

void cup(Model& m,double x,double y,double z){
    auto disc=[&](Surface id,double a,double b,double r){
        m.tube(id,{x,y,z+a},{x,y,z+b},r,14);
    };
    disc(Linen,0,.014,.091);
    disc(Shell,.014,.083,.047);
    disc(Blue,.07,.077,.048);
    disc(Timber,.083,.084,.042);
    auto rim=[&](int i){return V{x+.043+.028*std::sin(i*pi/7),y,z+.051+.023*std::cos(i*pi/7)};};
    for(int i=0;i<7;i++)m.tube(Shell,rim(i),rim(i+1),.006,6);
}

void galley(Model& m){
    // The open section at eye height is backed by a cobalt shelf. Pairs
    // of sliding doors meet above and below it, on stainless channels.
    m.box(Shell,{-6.114,1.58,2.334},{7.86,.07,2.117});
    m.box(Blue,{-6.114,1.521,2.645},{7.79,.068,.487});
    for(double z:{1.351,1.887,2.401,2.887,3.321}) {
        m.box(Linen,{-6.114,1.466,z},{7.79,.278,.021});
        m.box(Alloy,{-6.114,1.318,z},{7.81,.028,.037});
    }
    for(int i=0;i<12;i++){
        const double x=-6.114+(i-5.5)*.647;
        m.box(Silver,{x-.323,1.318,2.651},{.019,.029,.467});
        for(double z:{1.619,2.144,3.104}){
            m.box(Enamel,{x,1.345+(i%2)*.01,z},{.641,.027,z>3?.401:.479});
            m.box(Iron,{x+(i%2?-.277:.277),1.329,z},{.013,.017,.068});
        }
        if(i%3==1){
            for(int j=0;j<4;j++)
                m.tube(Shell,{x-.215+j*.13,1.412,2.414},{x-.215+j*.13,1.412,2.512},.048,10);
        }
    }
    m.tube(Silver,{-10,1.296,2.524},{-2.192,1.296,2.524},.012);
    // Serving ledge, kick rail, sliding shutters, two hot plates,
    // a sink, swan-neck tap and a small urn.
    m.box(Console,{-6.082,.776,1.736},{6.281,.454,.925});
    m.box(Alloy,{-6.082,.776,2.179},{6.327,.517,.066});
    top(m,-6.094,.597,2.362,6.416,.421);
    m.tube(Silver,{-9.241,.363,2.176},{-2.948,.363,2.176},.018);
    m.tube(Silver,{-9.241,.39,1.419},{-2.948,.39,1.419},.026);
    for(int i=0;i<9;i++){
        double x=-3.29-.702*i;
        m.box(Linen,{x,.53,1.887},{.697,.024,.865});
        m.box(Alloy,{x,.505,2.228},{.672,.048,.161});
        m.box(Blue,{x,.513,1.642},{.69,.019,.059});
        m.box(Silver,{x,.431,1.93},{.023,.144,.823});
        if(i<2){
            m.tube(Iron,{x,.866,2.213},{x,.866,2.241},.152,16);
            m.tube(Silver,{x,.866,2.241},{x,.866,2.257},.121,16);
        }
    }
    m.box(Iron,{-7.16,.869,2.216},{.504,.291,.013});
    m.tube(Silver,{-7.483,.9,2.213},{-7.483,.9,2.409},.014);
    auto arc=[](int i){return V{-7.408-.075*std::cos(i*pi/8),.9,2.409+.075*std::sin(i*pi/8)};};
    for(int i=0;i<8;i++)m.tube(Silver,arc(i),arc(i+1),.014,8);
    m.tube(Iron,{-8.737,.841,2.211},{-8.737,.841,2.244},.171,20);
    m.tube(Silver,{-8.737,.841,2.244},{-8.737,.841,2.561},.158,20);
    m.tube(Silver,{-8.737,.841,2.561},{-8.737,.841,2.579},.165,20);
    m.tube(Iron,{-8.737,.841,2.58},{-8.737,.841,2.613},.044,12);
    m.box(Iron,{-8.554,.841,2.376},{.109,.041,.043});
    m.box(Silver,{-8.509,.841,2.362},{.028,.034,.062});
    for(int i=0;i<2;i++){
        double x=-5.63-i*1.71;
        m.box(Alloy,{x,.736,2.384},{1.302,.038,.039});
        m.box(Linen,{x,.736,2.486},{1.271,.013,.194});
        m.box(Blue,{x,.724,2.419},{1.271,.015,.021});
    }
    cup(m,-4.017,.589,2.362);
    cup(m,-4.58,.589,2.362);
}
}

Model buffetPointer(){
    Model m;
    m.box(Console,{0,0,-.047},{.007,.008,.094});
    m.box(Iron,{0,0,-.089},{.009,.011,.019});
    return m;
}
Frame buffetSpeed(double metresPerSecond){
    const double a=angle(metresPerSecond*3.6);
    V up=radial(a),axis{1,0,0};
    return {pivot+up*.343-V{.018,0,0},axis,up.cross(axis),up};
}

void buffetInterior(Model& m){
    // A clear through passage continues between the counter and galley.
    for(int k:{-1,1}){
        const double y=k*.995;
        m.box(Zinc,{-1.979,y,2.353},{.125,1.211,2.163});
        m.box(Alloy,{-2.021,k*.392,2.35},{.144,.035,2.152});
        m.box(Iron,{-2.044,y,1.351},{.021,1.183,.156});
        m.box(Silver,{-6.234,k*.508,3.307},{8.193,.049,.021});
        m.box(Light,{-6.234,k*.536,3.296},{8.193,.052,.011});
    }
    for(int j=0;j<29;j++)for(int i=0;i<18;i++){
        double z=1.468+j*.067,y=-1.565+i*.066;
        const int pick=(17*i+41*j+3*i*j)%11;
        m.quad(pick<3?Alloy:pick<9?Zinc:Enamel,{-2.054,y+.03,z-.031},{-2.054,y-.03,z-.031},
               {-2.054,y-.03,z+.031},{-2.054,y+.03,z+.031});
    }
    wallDial(m);
    galley(m);
    numberPlate(m,{-2.045,.996,2.714},{-1,0,0},{0,-1,0},"CAFE",.134,Linen,Blue,true);
    top(m,-6.172,-1.359,2.211,8.203,.462);
    m.tube(Silver,{-10.19,-1.214,1.523},{-2.168,-1.214,1.523},.023);
    m.box(Linen,{-6.176,-1.558,3.131},{8.201,.077,.153});
    for(int i=0;i<13;i++){
        double x=-2.47-.613*i;
        swivel(m,x,i/3%2?Blue:Plaster);
        if(i%3==0){
            m.beam(Alloy,{x,-1.572,1.838},{x,-1.183,2.177},.03,.049);
            m.tube(Alloy,{x,-1.574,1.523},{x,-1.214,1.523},.014,6);
        }
        if(i==2 || i==9)cup(m,x,-1.304,2.211);
    }
}
}
