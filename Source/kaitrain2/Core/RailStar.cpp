#include "Supreme.h"
#include "NumberPlate.h"

namespace rail {
namespace {
constexpr V up{0,0,1};
constexpr double side=.93;

// A cream-coloured folding ring with a small flat section at the hinge.
void cupRing(Model& seat,V center,int k){
    auto rim=[&](int i,double r,double h){
        double a=2.*pi*i/24.;
        return center+V{r*std::cos(a),k*std::max(-.049,r*std::sin(a)),h};
    };
    for(int i=0;i<24;i++){
        for(double r:{.048,.058})
            seat.quad(Plaster,rim(i,r,-.006),rim(i+1,r,-.006),rim(i+1,r,.006),rim(i,r,.006));
        for(double h:{-.006,.006})
            seat.quad(Plaster,rim(i,.048,h),rim(i,.058,h),rim(i+1,.058,h),rim(i+1,.048,h));
    }
    seat.tube(Alloy,center+V{-.042,-k*.052,0},center+V{.042,-k*.052,0},.01,8);
}

Model boothSeat(){
    Model m;
    // Facing pairs. A thick square head roll projects into the seat,
    // above three stitched sections of a slightly raked back.
    m.box(Console,{-.042,0,-.292},{.339,.412,.329});
    m.box(Timber,{-.016,0,-.16},{.476,.511,.045});
    upholster(m,CocoaWeave,{.031,0,-.074},{.253,.244,.088},{.053,.052,.058},false);
    for(int i=0;i<3;i++){
        const double z=.112+i*.167;
        upholster(m,CocoaWeave,{-.213-.137*z,0,z},{.091,.245,.085},{.031,.041,.025},false);
    }
    upholster(m,CocoaWeave,{-.253,0,.643},{.119,.254,.132},{.063,.047,.052});
    constexpr double x[]={-.386,-.356,-.204,-.138,-.117,-.116,-.127};
    constexpr double z[]={.722,.789,.795,.771,.717,.633,.549};
    auto cloth=[](int i,int j){
        double y=i/5.;
        return V{x[j]+.002*std::cos(y*11.),.134*y,z[j]+.015*y*y};
    };
    for(int i=-5;i<5;i++)for(int j=0;j<6;j++)
        m.quad(IvoryWeave,cloth(i,j),cloth(i+1,j),cloth(i+1,j+1),cloth(i,j+1));
    for(int k:{-1,1}){
        const double y=.264*k;
        m.box(CabMist,{-.045,y,-.001},{.412,.049,.28});
        upholster(m,CocoaWeave,{-.012,y,.137},{.216,.033,.046},{.038,.012,.021},false);
    }
    return m;
}

void teakTable(Model& m,V c,int k){
    V toward{0,double(k),0};
    // Three leaves with nickel hinges, a retaining strap on the wall
    // and a grip above the half-round drinks shelf.
    m.box(CabSlate,c-up*.044,{.434,.974,.064});
    for(int j:{-1,0,1}){
        auto b=c+V{j*.242,0,.024};
        upholster(m,Oak,b,{.12,.475,.019},{.009,.021,.008},false);
        if(j==0)continue;
        for(int s:{-1,1}){
            V hinge=c+V{j*.121,s*.388,.01};
            m.tube(Alloy,hinge-toward*.041,hinge+toward*.041,.009,8);
            m.box(Silver,hinge+V{0,s*.089,0},{.043,.012,.021});
        }
    }
    for(double x:{-.056,.056})
        m.box(Seal,c+V{x,k*.069,.045},{.009,.127,.004});
    m.box(Seal,c+V{0,k*.132,.045},{.119,.009,.004});
    V h=c-toward*.481-up*.011;
    m.box(Iron,h,{.264,.019,.039});
    for(int i:{-1,1})m.box(Alloy,h+V{.109*i,-.018*k,0},{.019,.039,.017});
    m.box(Silver,h-toward*.043,{.226,.019,.015});
    for(int i=0;i<24;i++){
        auto p=[&](int j){return h+V{std::cos(j*pi/24.)*.255,-k*std::sin(j*pi/24.)*.166,-.089};};
        const V a=p(i),b=p(i+1);
        m.triangle(Console,h-up*.089,a,b);
        m.quad(Iron,a,b,b-up*.029,a-up*.029);
    }
    V upright=c+toward*.412-up*.313;
    m.box(Timber,upright,{.303,.081,.644});
    m.beam(Iron,upright,c-toward*.202-up*.084,.047,.078);
    // Individual brass table lamp between the windows.
    V post=c+toward*.427+up*.048;
    m.tube(Bronze,post,post+up*.019,.056,18);
    m.tube(Bronze,post,post+up*.208,.011,12);
    m.tube(DeckLamp,post+up*.141,post+up*.259,.049,20);
    m.tube(Silver,post+up*.259,post+up*.266,.055,20);
    m.tube(Bronze,post+up*.132,post+up*.141,.052,20);
}
}

ComfortSeat railStarChair(bool paired){
    auto chair=seat700(paired);
    if(!paired)return chair;
    auto& [base,pan,back]=chair;
    // A Rail Star saloon seat occupies the same envelope as a 700
    // Green Car seat, with a wraparound blue cushion and cream arms.
    auto cloth=back.meshes.extract(CocoaWeave);
    cloth.key()=IndigoWeave;
    back.meshes.insert(std::move(cloth));
    base=Model{};
    pan=Model{};
    upholster(pan,IndigoWeave,{.083,0,-.036},{.243,.266,.082},{.081,.039,.054},false);
    upholster(base,CabMist,{.018,0,-.118},{.304,.274,.037},{.041,.026,.026},false);
    for(int k:{-1,1}){
        const double y=k*.287;
        V elbow{-.116,y,.096};
        base.box(Plaster,{.021,y,.018},{.442,.062,.286});
        base.beam(Plaster,elbow+V{-.089,0,.081},elbow+V{-.008,0,-.192},.081,.059);
        base.box(Oak,{.246,y,.131},{.134,.061,.09});
        upholster(base,GoldWeave,{-.002,y,.185},{.212,.031,.027},{.036,.012,.023},false);
        base.box(Plaster,{.314,y,.153},{.028,.061,.079});
        base.tube(Console,{.234,y,.195},{.285,y,.195},.016,10);
        cupRing(base,{.255,y-k*.058,.219},-k);
        upholster(back,IndigoWeave,{-.119,k*.226,.099},{.084,.036,.172},{.041,.017,.081},false);
    }
    return chair;
}

Model fixedRailStarChair(bool paired){
    Model model;
    for(const auto& section:railStarChair(paired))model.mount(section,{});
    return model;
}

void railStarVents(Model& m,const RowPlan& p,int car){
    for(int k:{-1,1})for(int j=0;j<p.rows;j++){
        V v{-p.start-(j+.5)*p.pitch,k*1.151,3.109};
        m.tube(CabMist,v-up*.024,v,.073,14);
        m.tube(Plaster,v-up*.029,v-up*.023,.054,12);
        m.box(Iron,v-up*.03,{.025,.066,.005});
    }
    if(car<4)return;
    // Office seats at the first bulkhead in cars 5–8.
    const double d=car==7?-1.:1.;
    for(double y:{-1.231,-.602,.602,1.231}){
        V tray{(car==7?-p.back():-p.start)-d*.164,y,2.003};
        m.box(CabMist,tray,{.316,.501,.044});
        m.box(Oak,tray+up*.026,{.302,.487,.009});
        m.box(Console,tray+V{d*.14,0,.119},{.021,.129,.071});
        for(double f:{-.011,.011})
            m.box(Seal,tray+V{d*.125,f,.122},{.011,.005,.021});
    }
}

void privateRooms(Model& m,const RowPlan& p,Seating* seats){
    const Model chair=boothSeat();
    // Before buildCar reverses car 8, row 13 is nearest its nose.
    for(int k:{-1,1}){
        const V toward{0,double(k),0};
        for(int i=0;i<3;i++){
            V rim{-p.start-2.*i*p.pitch,k*side,2.307};
            m.box(Plaster,rim,{.059,1.266,2.06});
            m.box(CabMist,rim-toward*.636,{.074,.046,2.051});
        }
        for(int r=0;r<2;r++){
            V o{-p.start-(1+2*r)*p.pitch,k*side,1.748};
            for(const int j:{-1,1}){
                for(int a:{-1,1}){
                    V at=o+V{(p.pitch-.391)*j,.291*a,0};
                    m.mount(chair,{at,{-double(j),0,0},{0,-double(j),0},up});
                    if(seats)seats->push_back({at,j<0?0.:pi});
                }
                const double w=p.pitch-.429;
                V post{o.x+(p.pitch-w*.5)*j,k*.309,2.287};
                m.box(Plaster,post,{w,.047,2.004});
                m.box(Timber,post+V{-j*(w*.5-.033),0,0},{.066,.061,2.016});
            }
            teakTable(m,o+V{0,k*.116,.26},k);
            m.box(CabMist,{o.x,k*.309,3.238},{1.07,.076,.184});
            const int room=3-2*r+(k<0);
            numberPlate(m,{o.x,k*.265,3.217},toward*(-1.),{-double(k),0,0},
                        std::to_string(room),.104,Plaster,CabSlate);
            m.box(Plaster,{o.x,k*.821,3.207},{1.727,.081,.298});
            m.tube(StripLamp,{o.x-.778,k*.763,3.176},{o.x+.778,k*.763,3.176},.021,10);
        }
    }
}
}
