#include "CabDetail.h"

namespace rail {
namespace {
// The screens and pointer live in the same atlas on all three renderers.
// Three hinged panels meet the instrument binnacle at different angles.
// Offsets are from the rear seam of the aerodynamic fairing, in metres.
struct ConsoleLayout {
    Surface fascia,ledge,binding;
    double inner,outer,rake,round;
    bool eastern=false;
};
ConsoleLayout consoleFor(Series id){
    using enum Series;
    switch(id){
        case Jet500: return {CabBlue,CabSlate,CabBlue,.15,.59,.083,.218};
        case N700S: return {Console,CabSlate,Iron,.126,.355,.158,.143};
        case Bullet700: return {Iron,CabMist,Console,.067,.305,.106,.114};
        case Bullet300: return {CabSlate,Iron,CabSlate,.118,.327,.137,.172};
        case MaxE1: return {CabTurquoise,CabMist,Iron,.164,.464,.157,.186,true};
        case Doctor: return {Console,CabSlate,Yellow,.067,.305,.106,.114};
        case Bullet800: return {Console,Timber,Iron,.187,.39,.145,.145};
        case E5: return {CabSlate,CabMist,CabMist,.229,.625,.24,.266,true};
        case E956: return {CabSlate,CabTurquoise,CabMist,.261,.649,.23,.276,true};
        case E926: return {CabSlate,Iron,CabMist,.17,.505,.207,.183,true};
        case E6: return {CabSlate,CabMist,Iron,.266,.691,.208,.251,true};
        case E8: return {CabSlate,CabMist,CabSlate,.196,.625,.205,.224,true};
        case E7: return {Iron,CabMist,CabSlate,.178,.545,.23,.237,true};
        case MaxE4: return {CabBlue,Iron,CabSlate,.156,.472,.169,.19,true};
        case Tsubasa400:return {CabMist,CabSlate,Iron,.156,.497,.222,.164,true};
        case E3: return {CabSlate,Iron,Iron,.17,.505,.207,.183,true};
        default: return {CabSlate,CabSlate,Iron,.133,.418,.165,.166,true};
    }
}
void leverGate(Model& m,V pivot,int notches){
    // The fixed scale follows the long axis of the slot. Only the power
    // handle above the boot travels when the driver moves the controls.
    m.box(Iron,pivot,{.224,.107,.009});
    m.box(Seal,pivot+V{0,0,.005},{.203,.033,.006});
    for(int i=0;i<=notches;i++){
        double x=.09-.18*i/notches;
        m.box(i==0?Display:Silver,pivot+V{x,.03,.005},{.003,i%5?.013:.025,.002});
    }
}

// Brake handle, reverser and upright master controller. The light-coloured
// rotary housing on the E-series sits further out than the power slot.
void reverser(Model& m,V p){
    m.tube(Alloy,p,p+V{0,0,.008},.066,22);
    m.tube(Seal,p+V{0,0,.007},p+V{0,0,.014},.045,18);
    m.tube(Silver,p+V{0,0,.014},p+V{0,0,.083},.012,10);
    m.tube(Rubber,p+V{0,-.034,.083},p+V{0,.034,.083},.021,14);
}
}

void desk::brakeBase(Model& m,V hub,Surface shell,bool dome){
    V base=hub-V{0,0,dome?.069:.054};
    m.tube(Iron,base-V{0,0,.015},base+V{0,0,.014},.092,28);
    m.tube(Alloy,base+V{0,0,.014},base+V{0,0,.021},.087,28);
    m.tube(shell,base+V{0,0,.021},hub+V{0,0,.013},.071,28);
    for(int i=0;i<=8;i++){
        double a=i*1.049/8.;
        V mark{-.081*std::sin(a),-.081*std::cos(a),.022};
        m.box(i==8?Carmine:Seal,base+mark,{.006,.006,.003});
    }
    if(dome){
        // Rounded cap rolled over the selector. Share the same pivot
        // as the moving shaft so the root disappears under the cover.
        auto normal=[](int i,int j){
            double a=i*2*pi/28.,b=j*pi/12.;
            return V{std::cos(a)*std::cos(b),std::sin(a)*std::cos(b),std::sin(b)};
        };
        V center=hub-V{0,0,.013};
        for(int i=0;i<28;i++){
            for(int j=0;j<5;j++){
                V a=normal(i,j),b=normal(i+1,j),c=normal(i+1,j+1),d=normal(i,j+1);
                m.smooth(shell,center+a*.081,center+b*.081,center+c*.081,center+d*.081,a,b,c,d);
            }
        }
        m.tube(Silver,hub+V{0,0,.063},hub+V{0,0,.068},.022,20);
    }else{
        m.tube(shell,hub+V{0,0,.012},hub+V{0,0,.035},.078,28);
        m.tube(Alloy,hub+V{0,0,.034},hub+V{0,0,.041},.055,20);
        m.tube(Seal,hub+V{0,0,.041},hub+V{0,0,.044},.031,18);
    }
}

Model desk::bulletHandle(const Spec& s,int index){
    Model m;
    const bool classic=linearSpeedometer(s);
    const auto handle=s.series==Series::Bullet800?Timber:Rubber;
    const auto style=consoleFor(s.series);
    if(index){
        V tip{0,-(classic?.265:.24)*s.halfWidth()/1.65,0};
        m.tube(Silver,{},tip,.017,14);
        m.tube(classic?Alloy:handle,tip*.39,tip*.94,.026,16);
        m.tube(classic?Seal:handle,tip*.94,tip,.024,16);
        m.tube(Seal,tip,tip*1.018,.014,12);
        return m;
    }
    if(classic){
        stick(m,{},{0,0,.185},s.series==Series::Zero?Rubber:Linen);
        return m;
    }
    V boot{0,0,.039},end{0,0,style.eastern?.138:.147};
    m.tube(Seal,{},boot,.013,12);
    m.tube(Alloy,boot,end,.011,12);
    m.tube(Iron,end-V{0,0,.037},end,.018,12);
    if(style.eastern){
        m.tube(handle,end-V{0,.055,0},end+V{0,.055,0},.032,16);
        for(int k:{-1,1})ball(m,end+V{0,k*.055,0},handle,.032);
    }else{
        auto at=[&](double d){return end+V{0,d,0};};
        m.tube(Iron,at(-.075),at(.075),.028,18);
        for(int k:{-1,1}){
            m.tube(handle,at(k*.017),at(k*.076),.032,18);
            m.tube(Rubber,at(k*.076),at(k*.079),.026,16);
            m.tube(k==1?Silver:Seal,at(k*.079),at(k*.083),.014,12);
        }
    }
    return m;
}
namespace {

void undertray(Model& m){
    m.box(Console,{1.148,0,1.913},{.232,2.117,1.073});
    for(int i:{-1,0,1}){
        double y=.692*i;
        m.box(Seal,{1.028,y,1.949},{.023,.679,.919});
        m.box(Iron,{1.013,y,1.949},{.016,.665,.896});
        m.box(Seal,{1.,y,2.318},{.009,.148,.037});
        if(i==0){
            for(int j=0;j<13;j++)
                m.box(Seal,{1.001,0,1.847+.021*j},{.012,.459,.013});
        }else for(int j=0;j<2;j++){
            m.box(Console,{.987,y+.277,1.628+.588*j},{.061,.027,.117});
            m.tube(Silver,{.971,y+.277,1.587+.588*j},{.971,y+.277,1.67+.588*j},.012,8);
        }
    }
    m.box(Seal,{.678,.218,1.493},{.657,.687,.116});
    for(int i=0;i<11;i++)m.box(Rubber,{.436+.047*i,.218,1.557},{.027,.671,.012});
}
}

void bulletDesk(Model& m,const Spec& spec,bool rear){
    const auto id=spec.bodySeries();
    const auto layout=consoleFor(id);
    const bool inspection=id==Series::Doctor;
    const double shift=-spec.nose()+spec.deskAdvance(rear);
    roundSpeedometer(m,spec,{shift+.937,.22,2.736+deskRise(spec)});
    Model desk;
    undertray(desk);

    // The shell follows a set of stations along the wraparound console.
    // Inner angles put the speed, route and consist panels in sight of
    // the fixed eye, even in the raised and narrow-bodied cabs.
    auto xAt=[&](double y){
        const double inner=std::clamp(std::abs(y-.22)-.19,0.,.49);
        const double outer=std::max(0.,std::abs(y-.22)-.68);
        return 1.008-inner*layout.inner-outer*layout.outer;
    };
    auto face=[&](double y,double z){return V{xAt(y)+layout.rake*(z-2.715),y,z};};
    auto station=[&](double y){
        // Rolled edge follows the knee cutout, separate from the angles
        // of the displays. The extra width at left supports the handset.
        const double t=std::clamp(std::abs(y-.22)/.85,0.,1.);
        const double front=.568-layout.round*t*t*(3-2*t);
        auto hood=face(y,2.91),bottom=face(y,2.48);
        return std::array<V,12>{{
            {xAt(y)+.107,y,2.911}, hood+V{-.122,0,.001},hood+V{-.128,0,-.009},
            hood+V{-.128,0,-.026},hood-V{.001,0,.027},bottom,
            {front+.027,y,2.48},{front+.007,y,2.475},{front,y,2.46},
            {front+.006,y,2.433},{front+.028,y,2.42},{xAt(y)+.107,y,2.42}
        }};
    };
    const auto edge=layout.binding;
    const std::array<Surface,12> contour{Iron,edge,edge,Seal,layout.fascia,layout.ledge,edge,edge,edge,
                                        Rubber,Iron,Console};
    auto p=station(-1.083);
    for(int i=1;i<=46;++i){
        double y=i<=7?std::lerp(-1.083,-.95,i/7.):
                 i<=17?-.95+(i-7)*.049:i<=27?-.46+(i-17)*.049:
                 i<=34?.03+(i-27)*.38/7.:i<=44?.41+(i-34)*.049:.90+(i-44)*.0915;
        auto q=station(y);
        for(size_t j=0;j<contour.size();j++){
            const size_t next=(j+1)%contour.size();
            desk.quad(contour[j],p[j],q[j],q[next],p[next]);
        }
        if(i==1 || i==46){
            const auto& cap=i==1?p:q;
            const V anchor=cap[5]+V{.019,0,-.037};
            for(size_t j=0;j<contour.size();j++){
                const size_t next=(j+1)%contour.size();
                desk.triangle(layout.fascia,anchor,cap[i==1?next:j],cap[i==1?j:next]);
            }
        }
        p=q;
    }

    for(int n=0;n<3;n++){
        const double center=n==0?.655:n==1?-.215:-.705;
        auto a=face(center-.245,2.727),b=face(center+.245,2.727);
        auto across=(b-a).unit(),normal=across.cross({layout.rake,0,1}).unit();
        Frame plane{(a+b)*.5-normal*.004,normal,across,normal.cross(across)};
        const bool small=id==Series::E3 || id==Series::Jet500 || spec.maxSeries();
        const bool hood=id==Series::Doctor || id==Series::Bullet700 || id==Series::Bullet300;
        desk::screen(desk,plane,n,(a-b).norm(),small,hood);
        // Row of guarded pushbuttons and open indicator lamps directly
        // under each display. The signal colours stay on their own caps.
        for(int i=-2;i<=2;i++){
            const double y=center+i*.069;
            auto key=face(y,2.495)-V{.071,0,0};
            desk.tube(Seal,key-V{0,0,.017},key,.019,10);
            desk.tube(i==2?Display:i==-2 && n==2?RedLight:Silver,key,key+V{0,0,.007},.014,10);
        }
    }
    // Speedometer bezel and the pair of vertical annunciators beside it.
    desk.tube(Iron,{.954,.22,2.736},{1.051,.22,2.736},.156,48);
    for(int k:{-1,1}){
        const double y=.22+.175*k;
        desk.box(Seal,{.977,y,2.712},{.082,.034,.305});
        for(int i=0;i<8;i++){
            auto light=i==1?Light:i==4?Display:i==6&&k<0?Yellow:Iron;
            desk.box(light,{.934,y,2.587+.035*i},{.008,.023,.017});
        }
    }
    // Backlit button on the driver's left, rotary selector on the right.
    for(int k:{-1,1}){
        auto base=face(k*1.009,2.729);
        auto direction=V{-1,layout.outer*-k,0}.unit();
        desk.tube(Seal,base-direction*.029,base+direction*.019,.049,24);
        desk.tube(Silver,base+direction*.019,base+direction*.027,.04,24);
        desk.tube(k>0?RedLight:Iron,base+direction*.027,base+direction*.043,.033,20);
        for(int i=0;i<3;i++){
            auto at=face(k*1.021,2.546+.035*i)-V{.023,0,0};
            desk.tube(Silver,at+V{.037,0,0},at,.012,8);
            desk.tube(Rubber,at,at+V{-.029,0,.011},.008,8);
        }
    }
    const V datum{.937,0,2.736};
    leverGate(desk,datum+desk::pivot(spec,0),id==Series::N700S?13:10);
    desk::brakeBase(desk,datum+desk::pivot(spec,1),layout.eastern?CabMist:layout.fascia,layout.eastern);
    reverser(desk,{.713,-.346,2.479});
    desk.box(Seal,{.759,.218,2.484},{.115,.306,.008});
    desk.decal(Panel,{.811,.367,2.489},{.707,.367,2.489},{.707,.069,2.489},{.811,.069,2.489},
               .003,242./512.,.159,307./512.);
    // Pair of spring-loaded selectors.
    for(double y:{.05,.382}){
        desk.tube(Alloy,{.816,y,2.478},{.816,y,2.49},.025,16);
        desk.tube(Seal,{.816,y,2.49},{.816,y,2.521},.018,16);
        desk.box(Silver,{.816,y,2.522},{.026,.004,.002});
    }
    desk::callSet(desk,{.574,.939,2.481},!layout.eastern);
    // An extra bank at the far right of the inspection car, with
    // individual lamps for each of its seven cars.
    if(inspection){
        desk.box(Iron,{.47,-.67,2.49},{.127,.457,.02});
        for(int i=-3;i<=3;i++){
            V key{.475,-.671+i*.062,2.5};
            desk.box(Seal,key,{.096,.05,.026});
            desk.box(i==0?Yellow:Display,key+V{0,0,.015},{.041,.036,.006});
        }
    }
    m.mount(desk,{{shift,0,deskRise(spec)}});
}
}
