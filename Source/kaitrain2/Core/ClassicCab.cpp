#include "Geometry.h"
#include "CabDetail.h"
namespace rail {
namespace desk {
void legend(Model& m,V at,int label,double width=.061){
    V dy{0,width*.5,0},dz{0,0,width*.171};
    m.decal(Panel,at+dy+dz,at+dy-dz,at-dy-dz,at-dy+dz,
            (64*label+2)/1024.,176./512.,(64*label+62)/1024.,198./512.);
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

void gate(Model& m,V stem){
    m.box(Alloy,stem,{.258,.112,.012});
    m.box(Rubber,stem+V{0,0,.007},{.228,.029,.005});
    for(int i=0;i<9;i++)
        m.box(Seal,stem+V{-.103+.025*i,-.038,.007},{.005,i%4?.014:.024,.001});
}
void stick(Model& m,V stem,V tilt,Surface tip){
    V top=stem+tilt;
    m.tube(Silver,stem,top,.015,14);
    m.tube(Iron,top-V{0,0,.048},top,.028,14);
    ball(m,top,tip,.047);
}
}
void classicDesk(Model& m,const Spec& spec){
    using namespace desk;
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
    const V up=scaleUp();
    m.mount(plate,{{x+.937,y,2.736},{up.z,0,-up.x},{0,1,0},up});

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
    brakeBase(m,V{x+.937,0,2.736}+pivot(spec,1),paint,false);
    if(first){
        const V small{x+.74,.012,2.484};
        gate(m,small);
        stick(m,small,{.003,0,.107},Rubber);
    }
    gate(m,V{x+.937,0,2.736}+pivot(spec,0));
    m.box(Silver,{x+.878,y,2.485},{.056,.127,.015});
    m.decal(Panel,{x+.904,y+.061,2.494},{x+.852,y+.061,2.494},
            {x+.852,y-.061,2.494},{x+.904,y-.061,2.494},624./1024.,244./512.,759./1024.,305./512.);
}

namespace desk {
// Inside the black instrument surround of a 103. The edges roll over the
// front plate and continue into the demister shelf under the windscreen.
void visor(Model& m,Surface finish,V p,double half,double depth,double h){
    double r=.064;
    for(int k:{-1,1}){
        V last{p.x,p.y+k*(half-r),p.z+h};
        for(int i=1;i<=8;i++){
            V next{p.x,p.y+k*(half-r+r*std::sin(pi*i/16)),p.z+h-r+r*std::cos(pi*i/16)};
            auto offset=V{depth,0,0};
            m.quad(finish,last,last+offset,next+offset,next);
            m.beam(Seal,last,next,.011,.012);
            last=next;
        }
        m.box(finish,last+V{depth*.5,0,-h+r*.5},{depth,.014,2*h-r});
    }
    for(int k:{-1,1}){
        double w=k>0?2*(half-r):2*half;
        m.box(finish,p+V{depth*.5,0,h*k},{depth,w,.012});
        m.box(Iron,p+V{0,0,h*k},{.016,w,.011});
    }
}
void circularMeter(Model& m,V p){
    m.tube(Seal,p+V{.001,0,0},p+V{.089,0,0},.141,48);
    m.tube(Iron,p-V{.005,0,0},p+V{.02,0,0},.135,48);
    // A raised rim surrounds the hand without capping the face.
    for(int i=0;i<48;i++){
        auto point=[&](int j,double r,double x){return p+V{x,std::sin(j*pi/24.)*r,std::cos(j*pi/24.)*r};};
        m.quad(Alloy,point(i,.136,-.005),point(i+1,.136,-.005),point(i+1,.124,.001),point(i,.124,.001));
    }
    instrumentFace(m,p-V{.0057,0,0},.124,418,410,95);
}
void schedule(Model& m,V p,double w){
    m.box(Seal,p,{.076,w+.03,.389});
    m.box(Alloy,p-V{.041,0,0},{.014,w+.013,.365});
    m.box(Linen,p-V{.05,0,0},{.008,w,.343});
    V side{0,w*.49,0};
    for(int i=0;i<4;i++){
        auto edge=[&](int j){return p+V{-.055,0,.158-.081*j};};
        auto a=edge(i),b=edge(i+1);
        m.decal(Panel,a+side,b+side,b-side,a-side,
                (192*i+1)/1024.,203./512.,(192*i+191)/1024.,235./512.);
    }
    m.box(Iron,p+V{-.063,0,.176},{.021,.122,.046});
    m.box(Alloy,p+V{-.078,0,.176},{.014,.105,.029});
    for(int k:{-1,1})screw(m,p+V{-.086,.037*k,.176});
}
void crank(Model& m,V hub,bool power){
    V tip=hub+V{-.061,power?-.221:.221,0};
    m.tube(Silver,hub,tip,.021,12);
    m.tube(power?Rubber:Oak,(hub+tip)*.5,tip,.03,14);
    if(power)ball(m,tip,Linen,.034);
    else {
        m.tube(Iron,tip,tip+V{-.002,.008,0},.029,14);
        m.tube(Silver,tip+V{-.002,.008,0},tip+V{-.004,.015,0},.019,14);
    }
}
Model vintageHandle(const Spec& s,int index){
    Model m;
    if(s.rotaryHandle(index))crank(m,{},!index);
    else stick(m,{},{0,0,s.series==Series::JR205?.172:.167},Rubber);
    return m;
}

void vintageStands(Model& m,const Spec& s,Surface paint){
    // Locate each base from the same pivot used to move the handles.
    // Steam return trailers retain a pair of fixed auxiliary controls.
    const V datum{.937-s.nose(),0,2.736};
    for(int j=0;j<2;j++){
        const bool fixed=s.steam();
        if(!fixed && !s.rotaryHandle(j)){
            V slot=datum+pivot(s,j);
            m.box(paint,slot-V{0,0,.059},{.28,.146,.105});
            m.box(Iron,slot-V{.135,0,.049},{.021,.154,.087});
            for(int side:{-1,1})screw(m,slot+V{-.145,side*.048,-.049});
            gate(m,slot);
            continue;
        }
        const V offset=j?V{.689-.937,-.29,2.677-2.736}:V{.71-.937,1.185,2.682-2.736};
        const V hub=datum+(fixed?offset:pivot(s,j)),p=hub-V{0,0,.083};
        m.tube(paint,p-V{0,0,.319},p,.136,24);
        m.tube(Iron,p,p+V{0,0,.019},.138,24);
        m.tube(Alloy,p+V{0,0,.019},p+V{0,0,.026},.117,24);
        for(int i=0;i<9;i++){
            double a=.27+i*.89/8.;
            V at{-.098*std::sin(a),(j?1:-1)*.098*std::cos(a),.027};
            m.box(i==8?Carmine:Rubber,p+at,{.01,.009,.003});
        }
        m.tube(Rubber,p,hub,.059,16);
        m.tube(Iron,hub,hub+V{0,0,.019},.056,16);
        m.tube(Alloy,hub+V{0,0,.018},hub+V{0,0,.034},.026,10);
        if(fixed)crank(m,hub,!j);
    }
}
void radio(Model& m,V p){
    m.box(Iron,p,{.222,.339,.161});
    m.box(Seal,p-V{.116,0,0},{.02,.332,.141});
    for(int i=0;i<5;i++)m.box(Iron,p+V{-.13,.066,.038-.017*i},{.012,.126,.009});
    m.box(Alloy,p+V{-.128,-.059,.035},{.013,.076,.027});
    for(double y:{-.059,-.127})rotary(m,p+V{-.129,y,-.023},false);
}

// Twin square meter plates and a shallow green cowl. Keep the loose
// working card on a separate easel to the right of the needles.
void urbanDesk(Model& m,double x,double y){
    V p{x+.949,y,2.736};
    circularMeter(m,p);
    dial(m,p+V{-.01,-.323,0},.124,0);
    for(double dy:{0.,-.323}){
        m.box(Rubber,p+V{.064,dy,0},{.079,.289,.281});
        for(int a:{-1,1})for(int b:{-1,1})
            screw(m,p+V{.024,dy+a*.128,b*.123});
    }
    m.box(CabGreen,p+V{.107,-.011,.012},{.11,1.254,.416});
    visor(m,CabGreen,p+V{-.073,-.011,.022},.627,.245,.217);
    for(int bank=0;bank<2;bank++){
        V q=p+V{.019,.305-bank*.556,.169};
        m.box(Iron,q,{.024,.52,.054});
        for(int i=-4;i<=4;i++)m.box(i==2-bank?Display:i==-3?Carmine:Seal,
            q+V{-.013,.052*i,0},{.009,.034,.037});
    }
    m.box(Rubber,p+V{.04,.386,-.011},{.043,.163,.241});
    for(int k=0;k<5;k++){
        V q=p+V{.015,.416,.072-.042*k};
        m.box(k==1?Yellow:Iron,q,{.01,.043,.031});
        m.box(k==4?Display:Iron,q-V{0,.062,0},{.01,.043,.031});
    }
    for(int k:{-1,1})rotary(m,p+V{.038,.211,k*.069},k>0);
    schedule(m,{x+.933,-.164,2.729},.354);
    radio(m,{x+1.035,-.468,2.722});
    desk::callSet(m,{x+.912,1.454,2.507},true);
    desk::keys(m,{x+.824,.692,2.516},5,true);
    for(int k=0;k<3;k++)rotary(m,{x+.707,.583+.083*k,2.459},k!=2);
}
}

// Older suburban cabs use a narrow cluster with a separate timetable
// holder. The DD51 puts the two brake gauges to the left of its speed dial.
void vintageDesk(Model& m,const Spec& spec){
    using namespace desk;
    auto type=spec.series;
    bool diesel=type==Series::DD51,local=type==Series::KiHa40;
    bool early=type==Series::JNR103;
    double x=-spec.nose(),y=meterOffset(spec);
    Surface paint=early?Seal:type==Series::JNR201?Iron:CabGreen;
    if(spec.kihaPair()){
        // Compact desk to the left of the centre gangway. The gauges,
        // brake stand and speed needle use the active cab pivots.
        m.box(paint,{x+1.203,.784,2.681},{.381,1.414,.419});
        m.box(paint,{x+.994,.784,2.431},{.774,1.441,.104});
        m.box(Rubber,{x+.603,.784,2.429},{.034,1.445,.077});
        m.box(paint,{x+1.181,.784,2.893},{.489,1.449,.042});
        m.box(Seal,{x+1.196,.784,2.916},{.519,1.453,.014});
        m.box(Alloy,{x+.927,.784,2.905},{.027,1.454,.038});
        vintageStands(m,spec,paint);
    }else{
        m.box(paint,{x+1.203,0,2.683},{.388,2.68,.421});
        m.box(paint,{x+1.102,0,2.458},{.779,2.697,.106});
        m.box(Rubber,{x+.727,0,2.466},{.047,2.714,.081});
        vintageStands(m,spec,paint);
    }
    if(type==Series::JR205){
        m.box(paint,{x+1.266,0,2.939},{.414,2.715,.056});
        m.box(Seal,{x+1.266,0,2.971},{.414,2.715,.01});
        urbanDesk(m,x,y);
        return;
    }
    if(!spec.kihaPair()){
        m.box(paint,{x+1.196,0,2.898},{.539,2.715,.051});
        m.box(Seal,{x+1.196,0,2.925},{.54,2.715,.011});
        m.box(Alloy,{x+.918,0,2.901},{.024,2.701,.016});
    }
    V cluster{x+.991,y,2.714};
    if(early){
        m.box(Rubber,cluster+V{.048,-.409,0},{.092,1.193,.352});
        visor(m,Rubber,cluster-V{.104,.409,0},.597,.161,.188);
        radio(m,{x+1.196,1.246,3.011});
        schedule(m,{x+.922,-.268,2.84},.258);
    }
    if(type==Series::JNR201){
        visor(m,Seal,cluster-V{.094,.006,0},.73,.141,.193);
        m.box(Seal,cluster+V{.03,0,0},{.059,1.403,.346});
        schedule(m,{x+.922,-.537,2.732},.226);
    }
    if(local){
        m.box(paint,cluster+V{.033,-.292,0},{.053,1.288,.392});
        m.box(paint,{x+1.063,.71,2.927},{.391,1.366,.063});
        m.box(Iron,{x+.858,.71,2.928},{.027,1.357,.035});
        m.box(Seal,{x+.942,.504,2.896},{.074,.551,.052});
        for(int j=0;j<8;j++)m.box(j==3?Carmine:j==5?Yellow:Rubber,
            {x+.897,.736-.066*j,2.894},{.016,.041,.026});
        radio(m,{x+1.173,spec.kihaPair()?1.405:1.307,3.037});
    }
    if(diesel){
        m.box(paint,{x+1.041,.926,2.693},{.101,1.012,.43});
        m.box(Seal,{x+.966,.76,2.904},{.12,.937,.058});
        m.box(Iron,{x+.989,1.157,2.956},{.143,.204,.114});
        m.tube(Rubber,{x+.911,1.157,2.957},{x+.899,1.157,2.957},.053,18);
        m.tube(Carmine,{x+.899,1.157,2.957},{x+.879,1.157,2.957},.042,18);
        schedule(m,{x+.951,-.053,2.754},.434);
    }
    circularMeter(m,cluster+V{-.042,0,.022});
    int n=early?3:local?2:diesel?2:4;
    for(int i=0;i<n;i++){
        int slot=diesel?i+1:early||local?-1-i:i<2?i+1:1-i;
        int kind=i;
        if(early)kind=(i+3)%4;
        if(type==Series::JNR201)kind=(i+2)%4;
        auto p=cluster+V{-.032,.268*slot,.001};
        dial(m,p,.122,kind);
        legend(m,p+V{.027,0,-.144},kind?kind==1?11:kind-1:0,.069);
        for(int k:{-1,1})screw(m,p+V{.028,k*.094,.112});
    }
    if(diesel||local){
        double pos=y-(spec.kihaPair()?.762:local?.88:.302);
        // Raise the tachometer past the top of the brake handle. The
        // original console's low row would be hidden at maximum travel.
        V p{x+.953,pos,2.686};
        m.box(Seal,p+V{.057,0,.03},{.096,.223,.242});
        dial(m,p+V{0,0,.057},.081,4);
        for(double sign:{-1.,1.})rotary(m,p+V{0,.049*sign,-.051},false);
    }
    for(int i=0;i<2;i++){
        double dy=early||local?.502:diesel?.933:.344;
        auto p=V{x+.884,dy+i*.161,2.524};
        m.box(paint,p,{.235,.158,.092});
        for(int k:{-1,1}){
            V a=p+V{-.121,.034*k,0};
            rotary(m,a,i==1);
            m.box(Seal,p+V{.03,.032*k,.05},{.065,.026,.009});
        }
    }
    for(double v:{-.946,.893}){
        if(spec.kihaPair() && v<0)continue;
        m.box(Seal,{x+1.264,v,2.931},{.119,.707,.011});
        for(int i=-5;i<=5;i++)m.box(Iron,{x+1.264,v+.06*i,2.938},{.09,.019,.006});
    }
}
}
