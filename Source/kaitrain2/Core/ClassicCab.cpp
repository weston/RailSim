#include "Geometry.h"
namespace rail {
namespace {
// All parts of the front plate, including the pointer slot and both banks
// of switches, are laid out on the same raked plane in the cab.
void attach(Model& body,const Model& plate,V origin,V up){
    auto incline=[&](V p){return V{p.x*up.z+p.z*up.x,p.y,p.z*up.z-p.x*up.x};};
    for(auto& [key,part]:plate.meshes){
        auto& target=body.meshes[key];
        uint32_t base=uint32_t(target.vertices.size());
        for(auto& v:part.vertices){
            auto p=incline({v.x,v.y,v.z})+origin;
            auto n=incline({v.nx,v.ny,v.nz});
            target.vertices.push_back({float(p.x),float(p.y),float(p.z),
                                       float(n.x),float(n.y),float(n.z),v.u,v.v});
        }
        for(auto index:part.indices)target.indices.push_back(base+index);
    }
}
void legend(Model& m,V at,int label,double width=.061){
    V dy{0,width*.5,0},dz{0,0,width*.171};
    m.decal(Panel,at+dy+dz,at+dy-dz,at-dy-dz,at-dy+dz,
            (64*label+2)/1024.,213./512.,(64*label+62)/1024.,235./512.);
}
void screw(Model& m,V p){
    m.tube(Alloy,p-V{.002,0,0},p+V{.003,0,0},.006,8);
    m.box(Iron,p-V{.0024,0,0},{.0009,.008,.0018});
}
void rotary(Model& m,V at,bool on){
    m.tube(Iron,at+V{.01,0,0},at-V{.008,0,0},.026,16);
    m.tube(Alloy,at-V{.008,0,0},at-V{.012,0,0},.021,12);
    V tip=at+V{-.057,0,on?.011:-.014};
    m.tube(Silver,at,tip,.009,10);
    m.tube(Rubber,tip+V{.019,0,0},tip-V{.009,0,0},.021,14);
    m.tube(Seal,tip-V{.009,0,0},tip-V{.012,0,0},.019,14);
}
void dial(Model& m,V p,double r,int type){
    m.tube(Rubber,p+V{.03,0,0},p,r,32);
    m.tube(Alloy,p,p-V{.005,0,0},r*.915,32);
    instrumentFace(m,p-V{.0056,0,0},r*.85,292+72*type,276,34);
    m.tube(Iron,p-V{.009,0,0},p-V{.006,0,0},r*.072,10);
}
// The shape of the overhang shields the speedometer without hiding the
// upper line of figures when the camera is brought close in portrait.
void hood(Model& m,Surface paint,bool first){
    m.box(Seal,{.082,0,0},{.064,.724,.232});
    m.box(paint,{.036,0,0},{.031,.713,.222});
    m.box(Rubber,{.024,0,0},{.038,.622,.164});
    m.decal(Panel,{.003,.3,.078},{.003,.3,-.078},{.003,-.3,-.078},{.003,-.3,.078},
            0,434./512.,300./1024.,1);
    // The recessed glass is set into a metal channel.
    for(int k:{-1,1}){
        m.box(paint,{.009,k*.337,0},{.041,.052,.192});
        m.box(paint,{.008,0,k*.095},{.04,.625,.029});
        for(double z:{-.061,.061}){
            V at{-.01,k*.337,z};
            m.tube(Silver,at,at-V{.025,0,0},.007);
        }
        m.tube(Silver,{-.036,k*.337,-.066},{-.036,k*.337,.066},.0065);
        V a{.061,k*.391,-.131},b{-.117,k*.391,.092};
        V c{-.117,k*.391,.153},d{.086,k*.391,.153};
        m.quad(paint,a,b,c,d);
        m.beam(paint,a,b,.009,.007);
        m.box(Seal,{.006,k*.306,0},{.012,.011,.16});
    }
    m.box(paint,{-.016,0,.151},{.202,.79,.009});
    m.box(Seal,{-.021,0,.145},{.191,.772,.007});
    m.box(paint,{.043,0,-.163},{.05,.743,.086});
    for(int i=0;i<10;i++){
        double y=(4.5-i)*.066;
        m.box(Iron,{.017,y,-.163},{.01,.03,.062});
        m.box(Rubber,{.01,y,-.163},{.008,.022,.051});
        m.box(first?Alloy:Zinc,{.003,y,-.155-(i%4==1?.017:0.)},{.008,.014,.021});
    }
}
void ball(Model& m,V center,Surface finish,double radius){
    // Rounded handle, flattened over the shaft collar.
    constexpr int lathe=16,rows=9;
    auto ring=[](int i,int j){
        double a=i*(2*pi/lathe),b=(j-4.5)*pi/10.;
        return V{std::cos(b)*std::cos(a),std::cos(b)*std::sin(a),std::sin(b)};
    };
    for(int i=0;i<lathe;i++)for(int j=0;j<rows;j++){
        auto a=ring(i,j),b=ring(i+1,j),c=ring(i+1,j+1),d=ring(i,j+1);
        m.smooth(finish,center+a*radius,center+b*radius,center+c*radius,center+d*radius,a,b,c,d);
    }
    m.tube(finish,center+V{0,0,.985*radius},center+V{0,0,.989*radius},.157*radius,lathe);
}

void lever(Model& m,double x,double y,double h,double rake,Surface tip){
    V stem{x,y,2.484};
    m.box(Alloy,stem,{.258,.112,.012});
    m.box(Rubber,stem+V{0,0,.007},{.228,.029,.005});
    V top=stem+V{rake,0,h};
    m.tube(Silver,stem,top,.015,14);
    m.tube(Iron,top-V{0,0,.048},top,.028,14);
    ball(m,top,tip,.047);
    for(int i=0;i<9;i++){
        double dx=x-.103+.025*i;
        m.box(Seal,{dx,y-.038,2.491},{.005,i%4?.014:.024,.001});
    }
}
}
void classicDesk(Model& m,const Spec& spec){
    const bool first=spec.series==Series::Zero;
    const Surface paint=first?CabTurquoise:spec.series==Series::Bullet100?Iron:Seal;
    double x=-spec.nose(),y=meterOffset(spec);
    Model plate;
    hood(plate,paint,first);
    // The front panel is raked back while the controller top stays flat.
    plate.box(paint,{.154,-y,-.049},{.162,2.38,.427});
    plate.box(Seal,{.151,-y,.169},{.211,2.4,.014});
    for(double v:{.405,.747,-.816}){
        plate.box(Iron,{.072,v,-.036},{.006,.004,.381});
        for(double z:{-.199,.119})screw(plate,{.067,v+.016,z});
    }
    for(int i=0;i<2;i++){
        double z=.056-i*.16;
        dial(plate,{.056,.517,z},.064,i);
        legend(plate,{.072,.631,z},i?11:0);
        double at=-.505-i*.186;
        dial(plate,{.052,at,.041},.087,i+2);
        legend(plate,{.07,at,-.074},i+1,.073);
        for(int j=0;j<2;j++){
            double v=at+(j?.045:-.045);
            rotary(plate,{.063,v,-.146},j==1);
            legend(plate,{.069,v,-.206},3+i*2+j);
        }
    }
    for(int j=0;j<5;j++){
        double v=-.865-.106*j;
        plate.box(Rubber,{.054,v,.058},{.034,.081,.097});
        plate.box(j==0?RedLight:j==1?Light:Iron,{.033,v,.061},{.014,.059,.064});
        rotary(plate,{.066,v,-.094},j==1);
        legend(plate,{.069,v,-.162},7+j);
    }
    for(int k:{-1,1})for(double z:{.123,-.21})screw(plate,{.062,k*1.16-y,z});
    attach(m,plate,{x+.937,y,2.736},scaleUp());

    m.box(Console,{x+1.371,0,1.896},{.865,2.238,1.115});
    m.box(paint,{x+1.319,0,2.568},{.351,2.3,.447});
    m.box(paint,{x+1.062,0,2.388},{.876,2.403,.18});
    // Roll the pressed edge back under the lip of the counter.
    for(int i=0;i<18;i++){
        auto at=[&](int j){return V{-std::sin(pi*j/18),0,std::cos(pi*j/18)};};
        V c{x+.624,0,2.388},half{0,1.201,0},u=at(i),v=at(i+1);
        auto p=c+u*.09,q=c+v*.09;
        m.smooth(paint,p-half,p+half,q+half,q-half,u,u,v,v);
    }
    m.box(Rubber,{x+.813,.769,2.479},{.359,.004,.002});
    for(double dx:{.657,.831})for(double dz:{.753,.785})
        m.tube(Silver,{x+dx,dz,2.478},{x+dx,dz,2.481},.007,8);
    if(first){
        // Brake controller with a polished radial bar and dark end cap.
        V base{x+.759,.785,2.478};
        m.tube(Iron,base,base+V{0,0,.059},.078,28);
        m.tube(paint,base+V{0,0,.059},base+V{0,0,.093},.081,28);
        V p=base+V{0,0,.054},end=p-V{.027,.238,0};
        m.tube(Silver,p,end,.021,14);
        m.tube(Seal,end,end-V{.003,.027,0},.026,14);
        m.tube(Alloy,base+V{0,0,.092},base+V{0,0,.098},.051,20);
        lever(m,x+.74,.012,.107,.003,Rubber);
    }
    lever(m,x+.733,-.102,.185,-.043,first?Rubber:Linen);
    m.box(Silver,{x+.878,y,2.485},{.056,.127,.015});
    m.decal(Panel,{x+.904,y+.061,2.494},{x+.852,y+.061,2.494},
            {x+.852,y-.061,2.494},{x+.904,y-.061,2.494},624./1024.,244./512.,759./1024.,305./512.);
}
}
