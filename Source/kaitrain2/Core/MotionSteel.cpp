#include "Engines.h"

namespace rail {
namespace {
// Axes follow a rod from its first pin to its second. The outer faces
// widen to take the bosses. Two lips flank the hollow of the forging.
void web(Model& m,double a,double b,double y,double half,double deep,double tip=1.){
    const double span=b-a;
    auto station=[&](int j){
        constexpr double along[]={0.,.068,.156,.756,.935,1.};
        constexpr double thick[]={1.61,1.423,1.,1.,1.318,1.411};
        const double x=a+along[j]*span;
        const double h=deep*thick[j]*(1.+(tip-1.)*along[j]);
        std::array<V,16> profile{};
        for(int k=0;k<4;k++){
            double s=k==0 || k==3?-1.:1.,t=k<2?-1.:1.;
            auto edge=[&](int i,double dy,double dz){
                profile[4*k+(k%2?3-i:i)]={x,y+s*dy*half,t*dz*h};
            };
            edge(0,.57,.302);
            edge(1,1.,.548);
            edge(2,1.,.843);
            edge(3,.749,1.);
        }
        return profile;
    };
    auto p=station(0);
    for(int i=1;i<6;i++){
        auto q=station(i);
        for(int j=0;j<16;j++){
            int n=(j+1)%16;
            Surface mat=j==7 || j==15?Iron:j%2?Alloy:Silver;
            m.quad(mat,p[j],p[n],q[n],q[j]);
        }
        p=q;
    }
}

struct Bearings {
    Model& m;
    int side;
    void pin(double x,double r,double y,double depth,bool crown=true,double z=0.)const{
        auto at=[&](double v){return V{x,(y+v)*side,z};};
        m.tube(Alloy,at(-depth),at(depth),r,20);
        m.tube(Silver,at(depth-.003),at(depth+.009),r*.903,20);
        m.tube(Iron,at(depth+.009),at(depth+.014),r*.717,18);
        m.tube(Silver,at(depth+.014),at(depth+.028),r*.498,6);
        m.tube(Iron,at(depth+.028),at(depth+.032),r*.244,10);
        // Keeper crossing the nut. The small plug above is the oil cup.
        m.box(Alloy,at(depth+.029),{r*1.18,.011,r*.131});
        if(crown){
            auto oil=[&](double f){return V{x,side*y,z+f*r};};
            m.box(Iron,oil(.894),{r*.843,depth*1.39,r*.382});
            m.tube(Bronze,oil(1.081),oil(1.214),r*.199,9);
            m.tube(Silver,oil(1.214),oil(1.301),r*.249,8);
        }
    }
};

void slide(Model& m,const Mechanism& p){
    m.box(Iron,{},{.287,.132,.154});
    for(double dir:{-1.,1.}){
        m.box(Alloy,{0,0,dir*.084},{.315,.143,.032});
        m.box(Bronze,{0,0,dir*.104},{.279,.124,.012});
    }
    double y=p.side*.096;
    m.beam(Alloy,{.038,y,.032},{-.052,y,-.214},.05,.09);
    m.box(Iron,{.088,y,0},{.138,.05,.129});
    for(double z:{-.038,.038})
        m.tube(Silver,{.128,y,z},{.128,y*1.383,z},.022,6);
    // Anchor the short union link on the outer end of the drop arm.
    auto pivot=crossPin({0,p.side*1.184,0},p.side)-V{0,p.side*1.184,0};
    m.tube(Alloy,{pivot.x,y,pivot.z},pivot,.056,16);
    m.tube(Alloy,{.127,0,0},{.186,0,0},.076,16);
    m.tube(Silver,{.185,0,0},{chestCenter-slideCenter,0,0},.049,20);
}

void slottedLink(Model& m,const Mechanism& p){
    // The upper and lower rims of the slot follow the swing of the
    // reach rod. A square die sits in its lower half for forward gear.
    const double r=p.length;
    auto at=[&](int i,double offset){
        double u=r*i/10.;
        return V{u,0.,offset-.42*(u-rockerPin)*(u-rockerPin)};
    };
    for(int i=0;i<10;i++)for(double z:{-.051,.051}){
        m.beam(Iron,at(i,z),at(i+1,z),.067,.044);
        m.beam(Alloy,at(i,z)+V{0,p.side*.035,0},at(i+1,z)+V{0,p.side*.035,0},.005,.028);
    }
    m.box(Bronze,{diePin,0,-.012},{.083,.072,.058});
    Bearings b{m,p.side};
    b.pin(0.,.064,0.,.081,false);
    b.pin(rockerPin,.079,0.,.049,false);
    b.pin(diePin,.051,0.,.073,false);
    b.pin(rockerTip,.069,0.,.041,false);
}
}

Model motionSteel(const Mechanism& p){
    Model m;
    const int k=p.side;
    const Bearings b{m,k};
    const double length=p.length;
    switch(p.kind){
    case Part::CouplingRod:{
        // Forks run between adjacent axle bearings. Keep all four
        // centres on the translated bar even on the long D51 and 9600.
        double interval=length/(p.bearings-1);
        for(int i=0;i<p.bearings;i++){
            const double x=-i*interval;
            if(i)web(m,x+.07,x+interval-.07,0,.042,.056);
            b.pin(x,i==1?.129:.115,0.,.062);
            if(i>1){
                double joint=x+interval-.249;
                b.pin(joint,.073,0.,.053,false);
                m.box(Iron,{joint-.062,0,.055},{.114,.074,.033});
            }
        }
        break;
    }
    case Part::ConnectingRod:
        web(m,.064,length-.049,0,.049,.069,.711);
        b.pin(0.,.149,0.,.072);
        b.pin(length,.098,0.,.083,false);
        m.box(Alloy,{.154,0,0},{.088,.137,.221});
        for(int j:{-1,1}){
            double z=j*.087;
            m.tube(Iron,{.036,0,z},{.232,0,z},.017,10);
            m.tube(Silver,{.198,0,z},{.223,0,z},.032,6);
        }
        break;
    case Part::Piston:slide(m,p);break;
    case Part::ReturnCrank:{
        V end{-p.crank,0,eccentricity};
        m.beam(Alloy,{},end,.072,.091);
        m.beam(Silver,{0,k*.037,0},end+V{0,k*.037,0},.009,.043);
        b.pin(0.,.087,-.022,.075,false);
        b.pin(end.x,.064,0.,.08,false,end.z);
        break;
    }
    case Part::EccentricRod:
        web(m,.021,length-.027,k*.057,.018,.03);
        break;
    case Part::ExpansionLink:slottedLink(m,p);break;
    case Part::RadiusRod:
        web(m,.016,length-.023,k*.061,.017,.027,.828);
        break;
    case Part::CombinationLever:
        web(m,.022,length-.047,0,.029,.033,.91);
        b.pin(0.,.048,0.,.072,false);
        b.pin(length,.04,0.,.08,false);
        break;
    case Part::UnionLink:
        web(m,.023,length-.027,k*.047,.021,.026);
        b.pin(0.,.053,.04,.047,false);
        break;
    case Part::Valve:
        m.box(Iron,{0,-k*.054,0},{.096,.125,.092});
        m.tube(Alloy,{0,-k*.107,0},{.089,-k*.107,0},.058,14);
        m.tube(Silver,{.081,-k*.107,0},{chestCenter-valveCenter+.238,-k*.107,0},.032,14);
        b.pin(0.,.042,0.,.046,false);
        break;
    default:break;
    }
    return m;
}
}
