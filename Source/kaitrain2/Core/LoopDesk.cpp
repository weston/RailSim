#include "CabDetail.h"
#include "NumberPlate.h"

namespace rail {
namespace {
void monitor(Model& m,V p,int n){
    // Deep rectangular bezels, vertical load bars and live LCD. Both
    // are hooded by the one curved instrument shelf.
    m.box(Seal,p+V{.066,0,0},{.111,.469,.333});
    m.box(Iron,p+V{.016,0,0},{.019,.442,.306});
    m.box(Rubber,p+V{.012,0,0},{.013,.415,.281});
    auto screen=[&](double d,double h){return p+V{.004,d,h};};
    const double u=n*.25;
    const double right=n?-.194:-.007;
    m.decal(Panel,screen(.194,.105),screen(.194,-.098),screen(right,-.098),screen(right,.105),
            u+.001,1./512.,u+.249,144./512.);
    for(int i=0;i<12;i++){
        const double y=-.185+i*.0335;
        m.box(i%4?Alloy:Display,p+V{.003,y,-.121},{.004,.026,.009});
    }
    for(double dz:{-.146,.146})for(double y:{.211,-.211})
        m.tube(Silver,p+V{.002,y,dz},p+V{.008,y,dz},.006,6);
}
void jumpSeat(Model& m,V p){
    m.box(Iron,p+V{0,0,-.31},{.421,.447,.08});
    m.tube(Alloy,p-V{0,0,.31},p,.075,14);
    m.box(Seal,p,{.41,.468,.108});
    upholster(m,CabSlate,p+V{-.014,0,.077},{.242,.268,.064},{.053,.044,.047});
    upholster(m,CabSlate,p+V{-.246,0,.381},{.069,.257,.351},{.052,.044,.054});
    upholster(m,Enamel,p+V{-.246,0,.769},{.068,.226,.072},{.051,.038,.042});
    for(int j:{-1,1}){
        m.box(Iron,p+V{-.117,.289*j,.14},{.044,.025,.289});
        m.box(Console,p+V{0,.289*j,.279},{.361,.059,.05});
    }
}
}
void loopDesk(Model& m,const Spec& s){
    using namespace desk;
    V p{.937-s.nose(),0.,2.736+deskRise(s)};
    m.box(CabSlate,p+V{.382,.758,-.674},{.465,1.341,1.23});
    m.box(Iron,p+V{.21,.712,-.013},{.318,1.32,.367});
    m.box(Console,p+V{-.106,.719,-.316},{.51,1.21,.173});
    m.box(CabSlate,p+V{-.133,.708,-.227},{.563,1.157,.039});
    m.tube(CabSlate,p+V{-.38,.123,-.287},p+V{-.38,1.297,-.287},.077,24);
    m.box(Iron,p+V{-.458,.758,-.298},{.016,.505,.082});
    for(int i=0;i<2;i++){
        monitor(m,p+V{0,i?.436:1.008,0},i);
        const V base=p+pivot(s,i);
        m.box(Iron,base,{.328,.123,.018});
        m.box(Rubber,base+V{0,0,.009},{.277,.067,.012});
        for(int j=-4;j<=4;j++)m.box(j?Silver:Yellow,base+V{j*.026,.049,.012},{.003,.013,.005});
        for(int j:{-1,1}){
            m.tube(Silver,base+V{.142*j,0,0},base+V{.142*j,0,.011},.009,7);
            m.box(Iron,p+V{.149,.71+i*.033+j*.163,-1.086},{.298,.168,.018});
        }
    }
    // The pointer remains centred on the left-hand speed scale, including
    // when observed at non-standard body widths in the cab viewer.
    Model gauge;
    const double y=meterOffset(s);
    roundSpeedometer(gauge,s,p+V{-.005,y,0});
    for(auto& [key,surface]:gauge.meshes)for(auto& v:surface.vertices){
        v.y=float(y+(v.y-y)*.793*1.65/s.halfWidth());
        v.z=float(p.z+(v.z-p.z)*.793);
    }
    m.mount(gauge,{});
    visor(m,Console,p+V{-.059,.722,0},.558,.237,.18);
    for(double z:{.091,.032,-.028,-.087})
        indicator(m,p+V{.021,.724,z},z>.04?RedLight:z>0?Yellow:Shell);
    keys(m,p+V{-.137,.776,-.203},4,true);
    rotary(m,p+V{-.277,.805,-.204},false);
    rotary(m,p+V{-.265,.663,-.204},true);
    numberPlate(m,p+V{-.473,.742,-.289},{-1,0,0},{0,-1,0},"LS01",.043,Shell,Seal,false);
    // Recessed right-side information console, with a radio and switch
    // bank below. The central aisle behind it leads to the end door.
    Frame face=plane(p+V{-.089,-.198,-.026},.449,.338);
    Model console;
    console.box(CabSlate,{.098,0,0},{.183,.679,.399});
    for(int i=-4;i<=4;i++)console.box(Iron,{.209,i*.066,0},{.034,.044,.337});
    m.mount(console,face);
    screen(m,face,2,.538);
    m.box(CabSlate,p+V{-.04,-.246,-.662},{.378,.583,.811});
    for(int i=0;i<3;i++){
        V c=p+V{-.236,-.246,-.424-i*.183};
        m.box(Seal,c,{.034,.532,.144});
        m.box(Iron,c-V{.019,0,0},{.02,.499,.109});
        m.box(CabMist,c+V{-.036,.127,0},{.018,.184,.062});
        for(int j=0;j<4;j++)m.box(Console,c+V{-.039,-j*.061,0},{.046,.027,.073});
    }
    callSet(m,p+V{-.033,1.316,.025},false);
    m.box(Seal,p+V{.063,1.338,-.447},{.223,.19,1.089});
    for(int j=0;j<7;j++)m.box(Iron,p+V{-.056,1.341,-.393-.03*j},{.013,.144,.011});
    m.box(Iron,p+V{-.098,.733,-1.194},{.61,.922,.079});
    for(int j=-4;j<=4;j++)m.box(Silver,p+V{-.097,.736+.08*j,-1.15},{.542,.016,.012});
    jumpSeat(m,{-s.nose()-.156,.775,1.78});
}
}
