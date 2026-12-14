#include "Geometry.h"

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
        case E6: return {CabSlate,CabMist,Iron,.266,.691,.208,.251,true};
        case E8: return {CabSlate,CabMist,CabSlate,.196,.625,.205,.224,true};
        case E7: return {Iron,CabMist,CabSlate,.178,.545,.23,.237,true};
        case MaxE4: return {CabBlue,Iron,CabSlate,.156,.472,.169,.19,true};
        case E3: return {CabSlate,Iron,Iron,.17,.505,.207,.183,true};
        default: return {CabSlate,CabSlate,Iron,.133,.418,.165,.166,true};
    }
}
// A monitor with inset glazing, removable side rails, screen keys and
// a row of engraved legends. +Y faces left when seated at the controls.
void screen(Model& parent,const Frame& plane,Series id,int n,double width){
    const bool jet=id==Series::Jet500;
    const bool narrow=id==Series::E3 || jet || id==Series::MaxE4 || id==Series::MaxE1;
    const bool covered=id==Series::Doctor||id==Series::Bullet700||id==Series::Bullet300;
    double w=std::min(width*.5-.011,narrow?.213:.246);
    const double h=narrow?.108:.125;
    Model unit;
    unit.box(Seal,{-.003,0,0},{.027,2*w,2*h+.064});
    unit.box(Iron,{-.016,0,0},{.009,2*w-.014,2*h+.047});
    unit.box(Rubber,{-.022,0,.012},{.008,2*w-.045,2*h+.013});
    const double u=.25*n;
    auto lcd=[&](double top,double bottom,double d,double x,double a,double b){
        unit.decal(Panel,{x,d,top},{x,d,bottom},{x,-d,bottom},{x,-d,top},
                   u+.001,a/512.,u+.249,b/512.);
    };
    lcd(.009+h,.022-h,w-.032,-.0265,1,144);
    lcd(-h+.011,-h-.024,w-.049,-.0215,148,172);
    for(int k:{-1,1}){
        const double y=k*(w-.016);
        unit.box(Seal,{-.023,y,0},{.012,.023,2*h+.034});
        for(double dz:{h+.012,-h-.012}){
            V v{-.032,y,dz};
            unit.tube(Silver,v,v+V{.005,0,0},.0044,6);
            unit.box(Iron,v,{.001,.006,.001});
        }
        for(int j=-3;j<=3;j++){
            V key{-.03,y,.026*j};
            unit.box(covered?Rubber:Iron,key,{.011,.016,.018});
            unit.box(j==-3 && k==1?Display:Silver,key-V{.006,0,0},{.002,.01,.002});
        }
        // Padded eyebrow on both sides of the most recessed monitors.
        if(covered)unit.box(Console,{-.052,y,0},{.047,.016,2*h+.045});
    }
    unit.box(Rubber,{-.031,0,h+.024},{covered?.118:.062,w*2,.023});
    parent.mount(unit,plane);
}

void lever(Model& m,double x,double y,bool brake,bool bar,Surface handle){
    // Raised scale beside the gate, brushed shaft, split hand grip and
    // thumb button. The detents follow the long axis of the slot.
    V pivot{x,y,2.483};
    m.box(Iron,pivot,{.224,.107,.009});
    m.box(Seal,pivot+V{0,0,.005},{.203,.033,.006});
    for(int i=0;i<11;i++)m.box((i==5?Display:Silver),pivot+V{(i-5)*.019,.03,.005},
                               {.003,i%5?.013:.025,.002});
    const V v=V{brake?.115:-.267,0,1}.unit();
    auto end=pivot+v*(bar?.147:.12);
    m.tube(Seal,pivot,pivot+v*.039,.013,12);
    m.tube(Alloy,pivot+v*.039,end,.011,12);
    m.tube(Iron,end-v*.042,end,.018,12);
    if(bar){
        auto at=[&](double d){return end+V{0,d,0};};
        m.tube(Iron,at(-.075),at(.075),.028,18);
        for(int k:{-1,1}){
            m.tube(handle,at(k*.017),at(k*.076),.032,18);
            m.tube(Rubber,at(k*.076),at(k*.079),.026,16);
            m.tube(k==1?Silver:Seal,at(k*.079),at(k*.083),.014,12);
        }
    }else{
        m.tube(handle,end-v*.016,end+v*.042,.028,16);
        m.tube(handle,end+v*.042,end+v*.046,.024,16);
        m.tube(Silver,end+v*.046,end+v*.047,.014,12);
    }
}

void callSet(Model& m,V anchor,bool light){
    // Train radio handset. Keep the flex on the side console so it never
    // spans the speedometer or the driver's view through the windscreen.
    Surface finish=light?Enamel:Seal;
    m.box(Iron,anchor+V{.018,0,.017},{.261,.105,.044});
    for(int k:{-1,1}){
        V mid=anchor+V{k*.086,0,.058};
        m.tube(Rubber,mid-V{0,0,.019},mid,.041,12);
        m.tube(finish,mid,mid+V{0,0,.023},.046,12);
        m.tube(finish,mid+V{0,0,.023},mid+V{0,0,.033},.038,12);
    }
    m.box(finish,anchor+V{0,0,.079},{.19,.053,.029});
    m.box(Alloy,anchor+V{0,-.027,.073},{.109,.002,.004});
    V end=anchor+V{-.099,0,.065};
    for(int i=1;i<=18;++i){
        const double t=i/18.;
        V p=anchor+V{-.099-.219*std::sin(t*pi),.074*t,.065-.109*t-.176*std::sin(t*pi*t)};
        m.tube(Cable,end,p,.007,5);
        end=p;
    }
}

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

void bulletDesk(Model& m,const Spec& spec){
    const auto id=spec.series;
    const auto layout=consoleFor(id);
    const bool jet=id==Series::Jet500, inspection=id==Series::Doctor;
    const bool legacy=id==Series::E3 || id==Series::E2 || spec.maxSeries();
    const bool twin=jet||!layout.eastern||legacy;
    const double shift=-spec.nose()+spec.deskAdvance();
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
        screen(desk,plane,id,n,(a-b).norm());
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
    auto grips=id==Series::Bullet800?Timber:Rubber;
    if(twin)lever(desk,.672,.59,true,!jet,grips);
    lever(desk,.681,-.144,false,!layout.eastern,grips);
    desk.box(Seal,{.759,.218,2.484},{.115,.306,.008});
    desk.decal(Panel,{.811,.367,2.489},{.707,.367,2.489},{.707,.069,2.489},{.811,.069,2.489},
               .003,242./512.,.243,307./512.);
    // Pair of spring-loaded selectors.
    for(double y:{.05,.382}){
        desk.tube(Alloy,{.816,y,2.478},{.816,y,2.49},.025,16);
        desk.tube(Seal,{.816,y,2.49},{.816,y,2.521},.018,16);
        desk.box(Silver,{.816,y,2.522},{.026,.004,.002});
    }
    callSet(desk,{.574,.939,2.481},!layout.eastern);
    if(!twin){
        const V base{.679,.557,2.484};
        desk.tube(Iron,base,base+V{0,0,.023},.063,32);
        desk.tube(Seal,base+V{0,0,.023},base+V{0,0,.047},.043,24);
        desk.tube(CabMist,base+V{0,0,.041},base+V{0,0,.072},.036,24);
        desk.tube(CabMist,base+V{0,0,.071},base+V{0,0,.079},.03,24);
        desk.tube(Silver,base+V{0,0,.078},base+V{0,0,.081},.024,20);
    }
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
