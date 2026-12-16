#include "Swallow.h"
#include "NumberPlate.h"

namespace rail::vintage {
namespace {
constexpr V up{0,0,1};

// The two backs share the wooden frame between bays. Seat anchors are
// independent of the rack so the same geometry works on either side.
void bench(Model& m,V center,int k,Seating* seats,Surface fabric,bool classic){
    for(double sign:{-1.,1.}){
        auto at=[&](double x,double y,double z){return center+V{sign*(x-.5*pitch),k*y,z};};
        m.box(CamphorWood,at(.247,0,1.399),{.394,.803,.366});
        m.box(Timber,at(.047,0,2.008),{.086,.828,.992});
        m.box(CherryWood,at(.042,0,2.548),{.098,.863,.119});
        m.box(Timber,at(.048,0,2.611),{.103,.863,.02});
        m.box(CamphorWood,at(.043,-.418,2.072),{.098,.048,1.059});
        m.box(CherryWood,at(.252,-.394,1.413),{.393,.025,.245});
        for(double x:{.081,.404})m.box(Bronze,at(x,-.412,1.459),{.018,.012,.136});
        upholster(m,fabric,at(.291,0,1.588),{.237,.409,.075},{.034,.022,.067},false);
        upholster(m,fabric,at(.117,0,2.058),{.052,.402,.421},{.041,.025,.053},false);
        m.box(CamphorWood,at(.081,0,1.674),{.097,.83,.067});
        // Cast support with a black lacquer arm. At the end
        // the foot sits on a brass kick plate by the aisle.
        m.beam(Alloy,at(.344,-.426,1.233),at(.326,-.426,1.812),.041,.031);
        m.beam(Alloy,at(.403,-.426,1.812),at(.078,-.426,1.819),.05,.041);
        m.box(Bronze,at(.344,-.426,1.231),{.096,.079,.044});
        upholster(m,classic?Timber:Iron,at(.229,-.431,1.847),{.201,.033,.029},{.019,.015,.02},false);
        if(!classic){
            m.box(CherryWood,at(.064,-.427,2.463),{.142,.042,.169});
            m.tube(Bronze,at(.097,-.458,2.453),at(.097,-.487,2.453),.036,10);
            m.box(Timber,at(.158,-.453,2.454),{.171,.049,.018});
        }
        for(double y:{-.211,.211})if(seats)
            seats->push_back({at(.321,y,1.664),sign>0?0.:pi});
    }
    // A little timber ledge below each sash, with a metal edging.
    V base=center+V{0,k*.316,1.937};
    m.box(CherryWood,base,{.556,.179,.056});
    m.box(Bronze,base+V{0,-k*.087,0},{.559,.011,.047});
    m.box(Iron,base+V{0,-k*.023,.032},{.137,.124,.031});
    m.box(Alloy,base+V{0,-k*.032,.049},{.116,.093,.011});
}
void rack(Model& m,double from,double to,int k,int bays){
    const double x=-(from+to)*.5,length=to-from;
    for(int j=0;j<7;j++){
        const double y=(.839+.065*j)*k;
        m.tube(j?Timber:Bronze,{-from,y,3.023},{-to,y,3.023},j?.015:.022,7);
    }
    for(int j=0;j<=bays;j++){
        const double d=from+pitch*j;
        V a{-d,.831*k,2.998},b{-d,1.244*k,2.998};
        m.beam(Linen,a,b,.041,.037);
        m.beam(Linen,a+V{0,.03*k,0},b+up*.181,.037,.024);
        m.box(Linen,b+up*.078,{.067,.046,.254});
        m.tube(Bronze,b+up*.147,b+up*.147-V{0,.028*k,0},.021,8);
    }
    m.box(CherryWood,{x,1.246*k,3.265},{length,.112,.156});
    m.box(Timber,{x,1.209*k,3.171},{length,.109,.041});
    for(int j=0;j<4;j++)m.box(CherryWood,{x,1.234*k,1.441+.139*j},{length,.086,.133});
}
void partition(Model& m,double x,double dir,int number){
    for(double k:{-1.,1.}){
        m.box(CamphorWood,{x,k*.843,2.247},{.059,.849,2.088});
        m.box(Timber,{x,k*.425,2.247},{.076,.052,2.088});
        m.box(CherryWood,{x,k*.831,1.592},{.073,.672,.509});
        m.box(Timber,{x,k*1.179,2.277},{.08,.037,2.013});
        m.box(CabSlate,{x,k*.794,2.541},{.087,.497,.639});
        m.box(Linen,{x,k*.794,2.541},{.091,.456,.599});
        for(int i=0;i<3;i++)
            m.box(i==0?IndigoWeave:Body,{x,k*.794,2.687-.166*i},{.094,.351,.066});
    }
    m.box(CamphorWood,{x,0,3.407},{.059,1.324,.439});
    numberPlate(m,{x+.043*dir,0,3.328},{dir,0,0},{0,dir,0},std::to_string(number),.133,Linen,Iron);
}
void globe(Model& m,double d){
    V hub{-d,0,3.637};
    m.tube(Bronze,hub,hub-up*.073,.231,20);
    m.tube(Iron,hub-up*.064,hub-up*.092,.178,20);
    auto oval=[&](int i,int j){
        const double h=i*pi/12.,t=j*pi/10.;
        return hub+V{.159*std::cos(h)*std::cos(t),.159*std::cos(h)*std::sin(t),-.091-.128*std::sin(h)};
    };
    for(int i=0;i<6;i++)for(int j=0;j<20;j++)
        m.quad(Light,oval(i,j),oval(i,j+1),oval(i+1,j+1),oval(i+1,j));
}
}
void compartment(Model& m,const Spec& s,int car,Seating* seats){
    const int bays=count(s,car);
    const double from=first(s,car)-pitch*.5,to=from+bays*pitch;
    const bool green=s.degoichi() && car>1 && car<s.cars-1;
    for(int k:{-1,1}){
        rack(m,from,to,k,bays);
        for(int j=0;j<bays;j++)bench(m,{-first(s,car)-j*pitch,.824*k,0},k,seats,
            green?RiverWeave:IndigoWeave,s.degoichi()&&!green);
    }
    partition(m,-from+.039,-1.,car);
    partition(m,-to-.039,1.,car);
    for(int j=0;j<9;j++)globe(m,1.589+2.042*j);
    for(int j=0;j<10;j++){
        m.box(Carpet,{-.5*(to+from),.081*(j-4.5),1.202},{to-from,.078,.009});
    }
    for(int k:{-1,1}){
        m.box(Bronze,{-.5*(to+from),k*.413,1.208},{to-from,.012,.008});
        if(guard(s,car)){
            // Two equipment cupboards in the guard's compartment.
            m.box(CamphorWood,{-to-.281,k*.859,1.539},{.482,.752,.631});
            m.box(Timber,{-to-.362,k*.859,1.884},{.673,.808,.059});
            m.box(CabSlate,{-to-.337,k*.863,1.967},{.237,.43,.109});
            m.box(Plaster,{-to-.347,k*.871,2.025},{.21,.369,.014});
            m.tube(Iron,{-to-.372,k*.831,2.154},{-to-.372,k*.831,2.306},.035,10);
        }
    }
}
}
