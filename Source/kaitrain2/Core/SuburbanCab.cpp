#include "Engines.h"

namespace rail {
namespace {
// Cross-section of the console top, rolled toward the driving seat.
void rim(Model& m,Surface s,V from,double y,double r) {
    V along{0,y,0};
    auto arc=[&](int i) {return V{-std::cos(i*pi/14),0,std::sin(i*pi/14)};};
    for(int i=0;i<7;i++){
        V u=arc(i),v=arc(i+1),a=from+u*r,b=from+v*r;
        m.smooth(s,a,b,b+along,a+along,u,v,v,u);
    }
}
void bolt(Model& m, V p, double r=.005){
    m.tube(Silver,p-V{.003,0,0},p+V{.002,0,0},r,8);
    m.box(Iron,p-V{.0032,0,0},{.0008,r*1.5,.0012});
}
void windscreenTrim(Model& m,const Spec& spec){
    const double L=spec.nose();
    // The destination board and the rear of the headlamps sit behind a
    // service cupboard, above the blind cassette. Dimensions are in metres.
    m.box(Iron,{-.565,0,3.531},{.152,2.978,.27});
    m.box(Zinc,{-.713,0,3.69},{.409,2.83,.04});
    m.box(Zinc,{-.597,0,3.391},{.184,2.941,.024});
    for(int k=-1;k<=1;k++){
        double y=k*.97;
        m.box(Zinc,{-.648,y,3.535},{.044,.966,.263});
        m.box(Alloy,{-.676,y,3.414},{.026,.96,.015});
        for(int side:{-1,1}){
            double at=y+side*.364;
            m.box(Iron,{-.683,at,3.407},{.017,.094,.036});
            m.tube(Silver,{-.699,at-.039,3.399},{-.699,at+.039,3.399},.007,10);
            for(double dy:{-.033,.033})bolt(m,{-.694,at+dy,3.419},.0038);
            bolt(m,{-.671,y+side*.45,3.628});
        }
    }
    for(double side:{-1.,1.}){
        for(int i=0;i<2;i++)for(int j=0;j<6;j++){
            const double y=(1.09+i*.132)*side,z=3.51+j*.017;
            m.box(Iron,{-.671,y,z},{.004,.095,.009});
            m.box(Alloy,{-.675,y,z+.004},{.008,.101,.003});
        }
        m.box(Alloy,{-.64,side*1.445,3.504},{.28,.099,.253});
        V top{-.604,side*1.433,3.422},low{-.558,side*1.463,2.125};
        m.beam(Zinc,low,top,.127,.117);
        m.beam(Iron,low-V{.026,side*.083,0},top-V{.026,side*.083,0},.052,.066);
        m.beam(Seal,low-V{.01,side*.122,0},top-V{.01,side*.122,0},.034,.026);
        m.box(Zinc,{-(L+.58)*.5,side*1.604,3.502},{L-.58,.059,.235});
        m.box(Alloy,{-(L+.58)*.5,side*1.594,3.389},{L-.58,.073,.034});
        m.box(Seal,{-(L+.58)*.5,side*1.61,2.142},{L-.58,.046,.036});
        for(double z:{2.182,2.78,3.32})bolt(m,{-.696,side*1.454,z});
        for(int j=0;j<2;j++){
            const double x=-.59-j*.027;
            m.box(Seal,{x,side*.712,3.365},{.035,1.405,.03});
            m.tube(j?Alloy:Iron,{x,side*.022,3.353},{x,side*1.399,3.353},.012,12);
        }
        for(int i=0;i<5;i++)
            m.box(Iron,{-.733,side*(.01+i*.004),3.577},{.03,.002,.13});
    }
    // Etched vehicle roster plate and latches on the inspection panel.
    const double uv=spec.series==Series::E235?149.:0.;
    m.box(Iron,{-.674,.747,3.536},{.011,.206,.122});
    m.decal(Panel,{-.681,.846,3.59},{-.681,.846,3.482},{-.681,.648,3.482},{-.681,.648,3.59},
            (uv+1)/1024,321./512,(uv+148)/1024,429./512);
    m.box(Console,{-.744,0,3.562},{.145,.702,.205});
    m.box(Alloy,{-.819,0,3.562},{.018,.669,.174});
    m.box(Seal,{-.83,0,3.533},{.031,.566,.021});
    m.box(Zinc,{-.838,0,3.551},{.032,.575,.015});
    for(double y:{-.305,.305})for(double z:{3.507,3.622})bolt(m,{-.83,y,z});
}

void plinth(Model& m,double x,bool loop){
    // Pale service panels, dark vented back facing the windscreen and
    // the steel footrest below the driver's seat.
    Surface enamel=loop?CabMist:Zinc;
    m.box(enamel,{x+.365,0,1.861},{.56,2.586,1.183});
    m.box(enamel,{x+.112,0,2.429},{.902,2.641,.106});
    m.box(Alloy,{x+.101,0,2.369},{.883,2.632,.021});
    for(int i=-1;i<=1;i++){
        double y=i*.839;
        m.box(Iron,{x+.634,y,2.287},{.038,.821,.724});
        m.box(Console,{x+.66,y,2.291},{.017,.794,.706});
        for(int j=0;j<8;j++)m.box(Rubber,{x+.671,y,2.428+.025*j},{.01,.629,.014});
        m.box(Seal,{x+.082,y,1.881},{.019,.793,.847});
        m.box(i==1?Alloy:enamel,{x+.069,y,1.881},{.018,.779,.829});
        m.box(Iron,{x+.059,y+.262,2.207},{.02,.107,.055});
        m.box(Silver,{x+.046,y+.262,2.206},{.01,.084,.018});
    }
    m.box(Seal,{x-.192,.672,1.54},{.566,.654,.102});
    for(int i=0;i<11;i++)m.box(Rubber,{x-.446+.046*i,.672,1.598},{.029,.628,.017});
    m.box(Iron,{x+.048,-.187,1.997},{.035,.388,.274});
    for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++){
        V p{x+.023,-.187+.102*i,1.997+j*.071};
        m.tube(Rubber,p,p+V{.014,0,0},.032);
        m.tube(i==1?Display:Iron,p,p-V{.011,0,0},.023);
    }
    m.box(Console,{x+.328,0,2.648},{.545,2.394,.33});
    // Slatted demister ducts, stitched anti-glare mat and the rolled lip.
    rim(m,Rubber,{x-.047,-1.194,2.829},2.388,.017);
    m.box(Seal,{x+.279,0,2.833},{.652,2.39,.026});
    m.box(Iron,{x+.227,0,2.849},{.006,2.366,.006});
    for(double side:{-1.,1.}){
        const double y=side*.622;
        m.box(Rubber,{x+.347,y,2.848},{.141,.934,.004});
        for(int i=-4;i<=4;i++){
            const double d=y+i*.102;
            for(int j=0;j<6;j++)m.box(Iron,{x+.306+j*.017,d,2.85},{.006,.096,.006});
        }
        for(double d:{-.446,.446})m.box(Console,{x+.348,y+d,2.853},{.128,.016,.006});
        m.box(Console,{x+.214,side*1.198,2.659},{.524,.032,.355});
        m.box(Silver,{x+.325,side*1.251,2.484},{.269,.069,.009});
    }
}

void controls(Model& m,V v,bool loop){
    // Button and key selector between the two left monitors.
    for(int i=-1;i<=1;i++){
        V c=v+V{.006,.264,.092*i};
        m.tube(Rubber,c,c-V{.024,0,0},.043,24);
        m.tube(i<0?Shell:i?Carmine:Iron,c-V{.023,0,0},c-V{.046,0,0},.034,24);
        if(!i){
            m.box(Seal,c-V{.062,0,0},{.036,.042,.019});
            m.tube(Alloy,c-V{.083,0,0},c-V{.116,.018,.025},.008);
        }
    }
    // A separate radio panel with a recessed selector and speaker.
    V radio=v+V{-.009,-.455,.036};
    m.box(Iron,radio,{.043,.148,.203});
    m.box(Carmine,radio+V{-.023,0,.037},{.012,.115,.106});
    m.tube(Seal,radio+V{-.044,0,.035},radio+V{-.026,0,.035},.043,16);
    m.tube(Silver,radio+V{-.048,0,.035},radio+V{-.04,0,.035},.018);
    for(int j=-1;j<=1;j++){
        V p=radio+V{-.024,.035*j,-.054};
        m.box(Seal,p,{.013,.028,.052});
        m.box(j==1?Display:Alloy,p-V{.009,0,.01},{.007,.018,.02});
    }
    for(int i=0;i<7;i++)m.box(Rubber,radio+V{.008,-.107,.009*i},{.012,.052,.004});
    // Intercom beside the switch bank, with the cable hanging over
    // the front of the pale desk.
    V phone=v+V{-.218,-.579,-.138};
    m.box(Console,phone,{.238,.076,.052});
    for(int i:{-1,1}){
        m.box(Seal,phone+V{.083*i,0,.035},{.049,.068,.043});
        m.box(loop?Alloy:Linen,phone+V{.082*i,0,.062},{.052,.078,.046});
    }
    m.box(loop?Alloy:Linen,phone+V{0,0,.076},{.189,.057,.028});
    V previous=phone+V{-.095,0,.064};
    for(int i=1;i<=26;i++){
        double t=i/26.;
        V next=phone+V{-.095-.089*std::sin(t*pi),.099*t,.064-.188*t-.362*std::sin(pi*t*t)};
        m.tube(Rubber,previous,next,.009,6);
        if(i%2==0)m.tube(Iron,next,next+(previous-next)*.114,.011,6);
        previous=next;
    }
    m.box(Console,v+V{-.227,-.241,-.165},{.187,.337,.036});
    for(int i=0;i<4;i++)for(int j=0;j<2;j++){
        V p=v+V{-.199-.069*j,-.346+.071*i,-.144};
        m.box(Iron,p,{.06,.065,.019});
        m.box(Rubber,p+V{0,0,.013},{.047,.057,.02});
        m.box(i==1?Display:Silver,p+V{.007,0,.025},{.01,.041,.005});
    }
    V arm=v+V{-.311,.029,-.176};
    m.box(Rubber,arm,{.163,.377,.084});
    m.tube(Seal,arm+V{-.072,-.164,.002},arm+V{-.072,.164,.002},.042,14);
}

void monitor(Model& parent,V v,bool loop,int number){
    // The right-hand screen angles in towards the driver. On the E235
    // it sits further back under an extended hood.
    const bool side=number==2;
    double yaw=side?(loop?.23:.181):.021,rake=loop?.277:.182;
    V right{std::cos(yaw),-std::sin(yaw),0};
    Frame face{v,right*std::cos(rake)-V{0,0,std::sin(rake)},
               {std::sin(yaw),std::cos(yaw),0},V{0,0,std::cos(rake)}+right*std::sin(rake)};
    Model part;
    part.box(loop?CabSlate:Console,{.022,0,0},{.052,.505,.332});
    part.box(Rubber,{-.006,0,.009},{.026,.467,.276});
    double u=number*.25;
    part.decal(Panel,{-.02,.214,.133},{-.02,.214,-.116},{-.02,-.214,-.116},{-.02,-.214,.133},
               u+.001,1./512,u+.249,144./512);
    part.decal(Panel,{-.006,.185,-.133},{-.006,.185,-.158},{-.006,-.185,-.158},{-.006,-.185,-.133},
               u+.001,148./512,u+.249,172./512);
    for(int k:{-1,1}){
        for(int i:{-1,1})bolt(part,{-.005,k*.238,i*.147},.004);
        part.box(Seal,{-.016,.24*k,0},{.035,.02,.295});
    }
    part.box(Seal,{-.021,0,.152},{side?.135:.082,.506,.019});
    parent.mount(part,face);
}

void stool(Model& m,double x,bool loop){
    V s{x,.697,1.904};
    m.box(Iron,s-V{0,0,.526},{.417,.455,.131});
    m.tube(Alloy,s-V{0,0,.49},s-V{0,0,.048},.097,12);
    m.box(Rubber,s-V{0,0,.106},{.444,.541,.066});
    m.box(CabBlue,s,{.502,.556,.157});
    m.tube(CabBlue,s+V{.242,-.277,.002},s+V{.242,.277,.002},.078,12);
    m.beam(loop?CabBlue:Fabric,s+V{-.239,0,.012},s+V{-.341,0,.751},.553,.151);
    m.tube(CabBlue,s+V{-.336,-.266,.74},s+V{-.336,.266,.74},.078,12);
    for(int k:{-1,1}){
        m.tube(Alloy,s+V{-.215,k*.292,.124},s+V{-.215,k*.292,.303},.026);
        m.box(Rubber,s+V{-.044,k*.292,.321},{.423,.057,.046});
    }
}
}

void suburbanCab(Model& m,const Spec& spec){
    const bool loop=spec.series==Series::E235;
    const V v{-spec.nose()+.937,0.,2.736+deskRise(spec)};
    // The left monitor has the scale and numeric speed side by side.
    // Use the shared pointer position even at the reversed cab.
    Model gauge;
    roundSpeedometer(gauge,spec,v+V{0,meterOffset(spec),0});
    for(auto& [key,surface]:gauge.meshes)for(auto& p:surface.vertices){
        p.y=float(meterOffset(spec)+(p.y-meterOffset(spec))*.785*1.65/spec.halfWidth());
        p.z=float(v.z+(p.z-v.z)*.785);
    }
    m.mount(gauge,{});
    m.box(Console,v+V{.078,.75,0},{.129,.81,.342});
    m.box(Seal,v+V{.025,.75,0},{.034,.787,.308});
    m.box(Rubber,v+V{.008,.868,0},{.016,.293,.242});
    m.decal(Panel,v+V{-.002,1.001,.104},v+V{-.002,1.001,-.104},
            v+V{-.002,.735,-.104},v+V{-.002,.735,.104},.001,1./512.,.249,144./512.);
    for(double y:{.402,1.076})for(int i=-2;i<=2;i++){
        V key=v+V{-.006,y,.051*i};
        m.box(Iron,key,{.024,.059,.038});
        m.box(i==-1 && y>1?Display:Rubber,key-V{.015,0,0},{.011,.046,.028});
        m.box(Silver,key-V{.021,0,.001},{.004,.021,.005});
    }
    for(double y:{.352,1.15}){
        m.box(Seal,v+V{.009,y,0},{.097,.027,.341});
        for(double z:{-.14,.14})bolt(m,v+V{-.04,y,z});
    }
    monitor(m,v+V{-.053,-.064,0},loop,1);
    monitor(m,v+V{loop?-.111:-.077,-.893,0},loop,2);
    m.box(Iron,v+V{.041,0,0},{.062,2.355,.339});
    m.box(Rubber,v+V{-.047,.716,.168},{.088,.944,.026});
    Model cabinet;
    plinth(cabinet,v.x,loop);
    // Sweep the back of the hood down from the rim so the driver sees
    // the rails and the lower signals over the demister ducts.
    for(auto& [key,surface]:cabinet.meshes)for(auto& p:surface.vertices){
        if(p.z>2.77){
            p.z-=float((p.x-v.x)*.203);
            V n=V{p.nx+.203*p.nz,p.ny,p.nz}.unit();
            p.nx=float(n.x);p.ny=float(n.y);p.nz=float(n.z);
        }
        p.z-=.095f;
    }
    m.mount(cabinet,{});
    windscreenTrim(m,spec);
    controls(m,v,loop);
    stool(m,-spec.nose()-.079,loop);
    // One-handle controller, notched quadrant and polished end caps.
    V base=v+V{-.27,.728,-.157};
    m.box(loop?CabSlate:Iron,base,{.264,.365,.049});
    m.box(Seal,base+V{0,0,.015},{.235,.183,.041});
    m.box(Rubber,base+V{0,0,.036},{.189,.068,.015});
    for(int i=-5;i<=5;i++)m.box(i==0?Yellow:Shell,base+V{.019*i,.132,.025},{.004,.026,.003});
}

Model masterHandle(const Spec& s){
    if(s.steam())return regulator();
    Model m;
    const double span=.156*s.halfWidth()/1.65;
    m.box(Alloy,{0,0,.063},{.036,.041,.126});
    m.tube(Seal,{0,-span,.128},{0,span,.128},.032,20);
    for(int k:{-1,1}){
        m.tube(Silver,{0,k*span,.128},{0,k*(span+.009),.128},.033,20);
        m.tube(Rubber,{0,k*span,.128},{0,k*(span+.012),.128},.024,20);
    }
    return m;
}

Frame handleFrame(const Spec& s,const Motion& run,bool rear){
    if(s.steam())return regulatorPose(s,run);
    // A visual proxy for a combined controller. Pull for power and
    // push for braking. Hold the train with the doors open.
    const double brake=std::max(.66*run.door,-run.acceleration/1.28);
    const double angle=.524*std::clamp(brake>0.?brake:-run.acceleration/1.08,-1.,1.);
    const double d=rear?-1.:1.,c=std::cos(angle),a=std::sin(angle);
    V p=pointerPosition(s,0,rear);
    p.x-=d*.27;
    p.y=d*.728*s.halfWidth()/1.65;
    p.z-=.157;
    return {p,{d*c,0,-a},{0,d,0},{d*a,0,c}};
}
}
