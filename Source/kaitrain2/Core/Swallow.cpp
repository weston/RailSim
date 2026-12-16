#include "Swallow.h"
#include "Bogie.h"
#include "CoachWindow.h"
#include "Janney.h"
#include "NumberPlate.h"

namespace rail::swallow {
namespace {
constexpr double threshold=1.114,top=3.103;
struct Side {
    Model& m;
    Plan p;
    int k;
    V at(double d,double z,double offset=0.)const{return {-d,k*(half+offset),z};}
    V n()const{return {0,double(k),0};}
    V r()const{return {-double(k),0,0};}
    void panel(double a,double b,double low=1.053,double high=hip)const{
        if(b<=a || high<=low)return;
        auto face=[&](Surface s,double offset,double l,double h){
            if(l>=h)return;
            m.quad(s,at(a,l,offset),at(b,l,offset),at(b,h,offset),at(a,h,offset));
        };
        face(Body,0,low,high);
        face(p.wood(),-.127,std::max(low,floor),std::min(high,2.012));
        face(p.dining()?Plaster:p.wood(),-.127,std::max(low,2.012),high);
        face(PersimmonWood,-.132,std::max(low,floor),std::min(high,1.314));
    }
    void light(double d,double w,bool opaque=false,bool high=false)const{
        double a=d-w*.5,b=d+w*.5;
        const double low=high?2.163:sill,top=p.first()?2.979:lintel;
        panel(a,b,1.053,low);
        panel(a,b,top);
        Surface rail=p.dining()?Alloy:Body;
        heritage::inset(m,at(d,(low+top)*.5),r(),n(),w,top-low,.027,Body,rail,opaque?CabMist:Glazing,.032);
        double z=(top+low)*.5;
        for(double x:{a,b}){
            m.box(p.wood(),at(x,z,-.095),{.037,.126,top-low+.023});
            m.box(rail,at(x,z,.001),{.025,.03,top-low+.024});
            m.box(Bronze,at(x,z,-.154),{.012,.018,top-low+.026});
        }
        for(double h:{low,top}){
            m.box(p.wood(),at(d,h,-.092),{w+.029,.122,.041});
            m.box(rail,at(d,h,.001),{w+.024,.036,.027});
        }
        m.box(p.wood(),at(d,low-.046,-.194),{w+.054,.133,.061});
        m.box(Bronze,at(d,low-.015,-.243),{w+.033,.014,.025});
        m.box(Alloy,at(d,low+.018,-.036),{w-.052,.057,.031});
        m.box(Iron,at(d-.018,low+.037,-.021),{.128,.048,.036});
        if(!p.third()&&!p.dining()&&!opaque){
            for(int j:{-1,1}){
                double edge=d+j*(w*.5-.038);
                // Tied drapes narrow around the centre band.
                for(int v=0;v<5;v++){
                    auto q=[&](double t){return at(edge-j*(.024*v+.076*t),z+t,-.196-.027*(v%2));};
                    m.beam(p.first()?GoldWeave:SandWeave,q(.442),q(-.096),.064,.041);
                    m.beam(p.first()?GoldWeave:SandWeave,q(-.096),q(-.413),.052,.042);
                }
                m.box(Bronze,at(edge-.043*j,z-.112,-.239),{.177,.037,.046});
            }
        }
    }
    void gate(double d,Doors* doors,int which=0)const{
        Model& leaf=doors && k==1?(*doors)[which]:m;
        const double low=2.109,high=2.889;
        auto field=[&](double x,double a,double b,double w){
            leaf.box(Body,at(x,(a+b)*.5,-.061),{w,.049,b-a});
            leaf.box(p.wood(),at(x,(a+b)*.5,-.094),{w,.029,b-a});
        };
        panel(d-doorHalf,d+doorHalf,top);
        field(d,threshold,low,2.*doorHalf);
        field(d,high,top,2.*doorHalf);
        for(int j:{-1,1}){
            field(d+.336*j,low,high,.103);
            m.box(Seal,at(d+doorHalf*j,2.126,-.04),{.022,.089,2.041});
            m.box(p.wood(),at(d+(doorHalf+.051)*j,2.146,-.144),{.097,.123,2.004});
            m.tube(Alloy,at(d+.461*j,1.181,.07),at(d+.461*j,2.103,.07),.019,9);
            for(double z:{1.181,2.103})m.tube(Iron,at(d+.461*j,z),at(d+.461*j,z,.079),.028,9);
        }
        heritage::inset(leaf,at(d,(high+low)*.5,-.036),r(),n(),.568,high-low,.023,Body,
                        p.first()?Bronze:Seal,Glazing,.036);
        leaf.box(Seal,at(d,1.634,-.043),{.611,.031,.702});
        leaf.box(Body,at(d,1.637,-.029),{.576,.032,.654});
        double opening=d>10?1.:-1.;
        double hinge=d+.372*opening;
        for(double z:{1.342,2.063,2.745}){
            m.tube(Iron,at(hinge,z-.067,-.042),at(hinge,z+.067,-.042),.029,9);
        }
        V latch=at(d-.299*opening,2.004,-.029);
        leaf.tube(Bronze,latch,latch+n()*.061,.029,10);
        leaf.beam(Silver,latch+n()*.061,latch+n()*.061-V{.107*opening,0,0},.029,.027);
        m.box(Iron,at(d,.997,-.087),{.856,.241,.186});
        m.box(Alloy,at(d,1.104,-.089),{.816,.285,.033});
        m.box(Iron,at(d,.847,-.033),{.747,.251,.043});
        for(int j:{-1,1})m.box(Iron,at(d+.336*j,.946,-.023),{.042,.171,.197});
    }
    void luggage()const{
        const double d=2.882;
        for(int side:{-1,1}){
            double x=d+side*.308;
            for(double u:{-.274,.274})
                m.box(Body,at(x+u,2.085,.018),{.036,.104,1.893});
            panel(x-.31,x-.246);
            light(x,.492);
            panel(x+.246,x+.31);
            m.box(Body,at(x,1.558,.031),{.536,.073,.84});
            for(double z:{1.243,1.867,2.946})m.box(Iron,at(x,z,.067),{.542,.024,.03});
            for(int i=0;i<4;i++){
                double a=x+(i-1.5)*.083;
                m.tube(Alloy,at(a,2.079,.007),at(a,2.836,.007),.011,6);
            }
        }
        m.box(Iron,at(d,1.071),{1.406,.193,.074});
        m.box(Body,at(d,3.089,.046),{1.41,.122,.119});
        m.box(Silver,at(d,1.713,.098),{.212,.031,.044});
    }
    void build(const Spec& s,Doors* doors)const{
        double from=.042;
        auto pane=[&](double d,double w,bool opaque=false,bool high=false){
            panel(from,d-w*.5);
            light(d,w,opaque,high);
            from=d+w*.5;
        };
        auto door=[&]{
            double d=-entryCenter(s,roleOf(s,p.car),0,p.car);
            panel(from,d-doorHalf);
            gate(d,doors);
            from=d+doorHalf;
        };
        if(p.guard()){
            pane(.573,.497);
            panel(from,2.267);
            luggage();
            from=3.497;
            pane(7.103,.532,true);
        }else if(!p.dining())door();
        if(p.third() || p.second()){
            if(p.second()){
                pane(1.67,.572,true);
                pane(2.874,.625);
            }
            for(int i=0;i<p.rows();i++)pane(p.bay(i),p.third()?.624:1.014);
            if(p.guard())door();
            else pane(18.62,.573,true);
        }else if(p.dining()){
            for(int i=0;i<5;i++)pane(tableAt(i),1.174);
            if(k>0){
                pane(11.831,1.071);
                for(int i=0;i<4;i++)pane(13.31+i*.898,.759,true,true);
            }else{
                pane(11.833,.759);
                for(int i=0;i<4;i++)pane(13.355+i*1.236,.986);
            }
        }else{
            pane(1.952,.596,true);pane(3.22,.707);
            for(int i=0;i<4;i++)pane(4.684+i*1.075,.782);
            for(int i=0;i<3;i++)pane(9.098+i*1.207,.936);
            for(int i=0;i<3;i++)pane(13.409+i*1.612,1.421);
        }
        panel(from,p.end()-.044);
        double a=p.dining() || p.guard()?.072:1.113,b=p.guard()?18.279:p.end()-.079,d=(a+b)*.5;
        if(!p.dining()){
            m.box(Body,at(d,3.007,.024),{b-a,.051,.069});
            m.box(Body,at(d,1.989,.019),{b-a,.043,.079});
        }
        if(p.first() || p.second())m.box(p.band(),at(d,1.877,.013),{b-a,.019,.159});
        m.box(Iron,at(d,1.097,-.009),{b-a,.041,.056});
        m.box(Body,at(p.end()*.5,3.186,.003),{p.end()-.12,.032,.036});
        m.tube(Body,at(.082,hip),at(p.end()-.071,hip),.031,8);
        for(double x:{.051,p.end()-.048}){
            m.tube(Body,at(x,1.052,-.051),at(x,hip,-.051),.052,11);
            m.box(Body,at(x,2.185,-.097),{.095,.132,2.255});
        }
    }
};

V arch(double d,int j,bool inside=false){
    double t=(j-16.)/16.;
    double q=t*t;
    return {-d,t*(inside?1.304:half),3.802-(inside?.135:0)-.247*q-.245*q*q*q*q};
}
void canopy(Model& m,Plan p,bool vents=true){
    double end=p.end();
    for(int j=0;j<32;j++){
        m.quad(CabSlate,arch(.024,j),arch(span-.025,j),arch(span-.025,j+1),arch(.024,j+1));
        m.quad(Linen,arch(.024,j,true),arch(end-.043,j,true),arch(end-.043,j+1,true),arch(.024,j+1,true));
        if(p.first())m.quad(Plaster,arch(end-.043,j,true),arch(span-.034,j,true),
                         arch(span-.034,j+1,true),arch(end-.043,j+1,true));
    }
    for(int k:{-1,1}){
        for(int i=0;i<32;i++){
            double d=k>0?.024:span-.025;
            m.triangle(Body,{-d,0,hip},arch(d,i),arch(d,i+1));
            m.beam(Iron,arch(d,i),arch(d,i+1),.037,.047);
        }
        m.tube(CabSlate,{-.03,k*1.364,3.349},{-span+.035,k*1.364,3.349},.035,9);
    }
    if(!vents)return;
    // The Maite's clerestory has blanked-over sides and a long cap.
    if(p.first()){
        m.box(Iron,{-span*.5,0,3.81},{19.026,1.325,.206});
        for(int i=0;i<14;i++){
            double a=(i-7)*.103,b=a+.103;
            auto f=[](double d,double y){return V{-d,y,3.976-.119*y*y};};
            m.quad(CabSlate,f(.182,a),f(.182,b),f(19.318,b),f(19.318,a));
            for(double d:{.182,19.318})m.quad(Iron,f(d,a),f(d,b),f(d,b)-up*.175,f(d,a)-up*.175);
        }
        for(int k:{-1,1}){
            m.box(CabSlate,{-span*.5,.687*k,3.801},{19.093,.133,.233});
            for(int j=0;j<14;j++){
                V c{-1.088-1.329*j,k*.739,3.821};
                m.box(Iron,c,{.864,.048,.126});
                m.box(BoilerBlack,c+V{0,k*.019,0},{.812,.031,.076});
            }
        }
    }else{
        int count=p.dining()?7:p.guard()?8:9;
        for(int i=0;i<count;i++){
            double d=1.643+16.184*i/(count-1);
            if(p.dining() && i>3)d+=.834;
            V c{-d,p.dining()&&i>3?.437:0.,3.822};
            m.box(Iron,c,{.368,.525,.188});
            m.box(CabSlate,c+up*.102,{.469,.623,.069});
            m.box(Seal,c+up*.137,{.303,.467,.018});
            for(int k:{-1,1}){
                for(double y:{0.,.049})m.box(CabSlate,c+V{-.006,.279*k,y},{.323,.066,.021});
                m.box(CabSlate,c+V{.177*k,0,.129},{.037,.538,.037});
            }
        }
        if(p.dining()){
            V f{-14.425,-.456,3.717};
            m.tube(Seal,f,f+up*.386,.14,18);
            m.tube(Iron,f+up*.391,f+up*.463,.197,16);
            m.box(CabSlate,{-15.731,-.472,3.816},{1.085,.549,.251});
        }
    }
}

void gangway(Model& m,Plan p,int k){
    double d=k>0?0:span;
    auto at=[&](double y,double z,double offset=0.){return V{-d+k*offset,y,z};};
    V r{0,double(k),0},n{double(k),0,0};
    for(int side:{-1,1}){
        m.box(Body,at(.902*side,2.171,-.047),{.116,.947,2.301});
        m.box(p.wood(),at(.902*side,2.178,-.114),{.049,.943,2.203});
        for(int i=0;i<8;i++){
            double t=.041+i*.027;
            m.box(i%2?Seal:Rubber,at(.513*side,2.181,t),{.028,i%2?.139:.103,2.112});
            m.box(i%2?Seal:Rubber,at(.254*side,3.215,t),{.029,.529,i%2?.124:.088});
        }
        m.box(Iron,at(.389*side,2.203),{.152,.094,2.212});
        m.tube(Body,at(.8*side,1.147,.027),at(.8*side,2.677,.027),.031,8);
        m.tube(Alloy,at(1.128*side,1.499,.055),at(1.128*side,2.204,.055),.019,9);
    }
    m.box(Body,at(0,3.206),{.091,.912,.223});
    m.box(p.wood(),at(0,1.602),{.076,.766,.885});
    m.box(p.wood(),at(0,3.001),{.074,.772,.224});
    heritage::inset(m,at(0,2.471,.042),r,n,.647,.891,.049,p.wood(),Seal,Glazing,.024);
    m.box(Iron,at(0,1.12,.039),{.127,2.434,.13});
    m.box(CabSlate,at(0,1.163,.108),{.281,.91,.064});
    knuckle(m,-d+.25*k,k);
}

void triple(Model& m,double x){
    for(double j:{-1.,1.}){
        double y=j*1.097;
        // The centre wheel sits between two swinging bolster beams.
        m.box(Iron,{x,y,.738},{4.231,.184,.157});
        for(double dx:{-1.74,0.,1.74}){
            V c{x+dx,y,.43};
            m.box(Iron,c+up*.217,{.382,.211,.292});
            m.box(Seal,c,{.32,.223,.362});
            m.tube(Iron,c,c+V{0,j*.143,0},.148,12);
            m.box(CabSlate,c+V{0,j*.137,0},{.19,.033,.179});
            for(double dir:{-1.,1.}){
                m.beam(Iron,c+V{dir*.303,0,.313},c+V{dir*.201,0,-.146},.056,.047);
                m.tube(Alloy,c+V{dir*.064,j*.136,.061},c+V{dir*.064,j*.175,.061},.018,7);
            }
        }
        for(double dx:{-.862,.862}){
            V c{x+dx,y,.444};
            m.box(Seal,c,{1.041,.185,.131});
            for(double dir:{-1.,1.}){
                m.beam(Iron,c+V{dir*.498,0,0},c+V{dir*.398,0,.337},.148,.116);
                for(int i=0;i<6;i++)
                    m.beam(CabSlate,c+V{0,j*.104,-.091+.037*i},c+V{dir*(.481-.034*i),j*.104,.037*i},.119,.024);
            }
            m.box(Iron,c+V{0,j*.124,.039},{.103,.165,.295});
        }
    }
}
void underframe(Model& m,Model& trucks,const Spec& s,Plan p){
    auto role=roleOf(s,p.car);
    const auto a=axles(s,role,p.car);
    for(int j:{0,2}){
        const double x=(a[j]+a[j+1])*.5;
        if(s.sixAxleCoach(p.car))triple(trucks,x);
        else{
            truckFrame(trucks,s,role,x,1.25,p.car);
            for(double k:{-1.,1.})for(double dx:{-1.25,1.25}){
                V c{x+dx,k*1.137,.43};
                trucks.box(Iron,c,{.391,.151,.266});
                trucks.tube(Iron,c,c+V{0,k*.115,0},.142,12);
                trucks.box(CabSlate,c+V{0,k*.124,0},{.133,.037,.141});
                for(int j:{-1,1})for(int i=0;i<4;i++){
                    V p=c+V{j*.278,0,.083+.041*i};
                    trucks.tube(i%2?Iron:Seal,p,p+up*.031,.076,9);
                }
            }
        }
    }
    m.box(Iron,{-span*.5,0,1.099},{19.433,2.617,.178});
    m.box(p.wood(),{-span*.5,0,floor-.029},{19.478,2.624,.059});
    for(int k:{-1,1}){
        double y=k*.799;
        m.box(Iron,{-9.75,y,.945},{19.114,.146,.197});
        m.tube(Seal,{-.236,y,.878},{-19.264,y,.878},.031,8);
        // Battery box, air reservoir and axle-driven lighting dynamo.
        V c{k<0?-6.246:-12.785,y,.659};
        m.box(Iron,c,{1.791,.618,.623});
        for(int i=0;i<4;i++){
            V o=c+V{.423*(i-1.5),k*.315,0};
            m.box(Seal,o,{.398,.053,.541});
            m.box(CabSlate,o+V{0,k*.049,0},{.352,.041,.509});
            m.box(Iron,o+V{0,k*.074,.135},{.169,.025,.052});
        }
        V a{-9.496,y,.681};
        m.tube(Iron,a-V{.684,0,0},a+V{.684,0,0},.237,16);
        for(double t:{-.574,.534})m.tube(Seal,a+V{t,0,0},a+V{t+.053,0,0},.251,12);
        double x=k>0?-5.594:-13.808;
        m.tube(Iron,{x,y-.262,.701},{x,y+.262,.701},.251,14);
        m.box(Seal,{x,k*.775,.899},{.392,.571,.234});
        if(p.first() || p.dining()){
            m.box(Iron,{-11.11,y,.731},{1.199,.656,.573});
            for(int j=0;j<7;j++)m.box(CabSlate,{-11.11,y+k*.344,.508+.062*j},{.989,.039,.032});
        }
    }
}
}

Frame swing(const Spec& s,int car,double t,int which){
    auto role=roleOf(s,car);
    const double center=entryCenter(s,role,which,car);
    double dir=center<-10?1.:-1.;
    // The hinge is by the end wall. Move the latch into the vestibule
    // without swinging any part of the door out over the platform.
    V pivot{center-dir*.372,half-.042,0};
    double a=-dir*(pi*.5)*t*t*(3.-2.*t);
    Frame f{{},{std::cos(a),std::sin(a),0},{-std::sin(a),std::cos(a),0}};
    f.origin=pivot-f.point(pivot);
    return f;
}

Model coach(const Spec& s,int car,Seating* seats,Model* trucks,Doors* doors,bool separateInterior){
    Model m;
    Plan plan{car};
    for(int k:{-1,1}){
        Side{m,plan,k}.build(s,doors);
        if(plan.first() && k<0)observation(m,separateInterior);
        else gangway(m,plan,k);
    }
    canopy(m,plan);
    underframe(m,trucks?*trucks:m,s,plan);
    interior(m,plan,seats);
    return m;
}
}

// The 20 m steel coaches use the same pressed openings, deck hinges,
// corridors and TR trucks as the later 44 series. Their smaller windows
// are centred on a pair of facing benches, with two doors on each side.
namespace rail::vintage {
using namespace swallow;

Model coach(const Spec& s,int car,Seating* seats,Model* trucks,Doors* doors,bool separateInterior){
    Model m;
    const Plan plan{car};
    const auto role=roleOf(s,car);
    const bool last=car==s.cars-1,parcels=s.parcels(car);
    const bool old=last&&s.degoichi();
    for(int k:{-1,1}){
        Side side{m,plan,k};
        double from=.043;
        auto gate=[&](int j){
            const double d=-entryCenter(s,role,j,car);
            side.panel(from,d-doorHalf);
            side.gate(d,doors,j);
            from=d+doorHalf;
        };
        auto pane=[&](double d,double w){
            side.panel(from,d-.5*w);
            side.light(d,w);
            from=d+.5*w;
        };
        if(parcels){
            // A sliding pair for the baggage room and a separate,
            // narrower passenger vestibule at the end of the coach.
            pane(1.125,.54);
            pane(2.284,.637);
            side.panel(from,hatch-panel);
            side.panel(hatch-panel,hatch+panel,1.053,1.195);
            side.panel(hatch-panel,hatch+panel,3.089);
            for(int sign:{-1,1}){
                m.box(Body,side.at(hatch+sign*(panel+.019),2.121,-.049),{.066,.169,1.966});
                if(!separateInterior||k>0)m.mount(shutter(k,sign),{});
            }
            for(double z:{1.169,3.141}){
                m.box(Iron,side.at(hatch,z,.038),{3.715,.213,.064});
                m.box(Body,side.at(hatch,z,.146),{3.715,.036,.127});
            }
            for(double z:{.593,.846})m.box(Iron,side.at(hatch,z,-.013),{1.693,.313,.076});
            for(int j:{-1,1})m.box(Iron,side.at(hatch+.679*j,.82,-.093),{.072,.11,.593});
            from=hatch+panel;
            pane(6.021,.692);
            pane(7.335,.718);
            for(double x:{1.125,2.284,6.021,7.335})for(int j=0;j<3;j++)
                m.tube(Iron,side.at(x-.319,2.16+j*.241,-.179),side.at(x+.319,2.16+j*.241,-.179),.019,8);
            side.panel(from,7.92);
            side.light(8.26,.68,true);
            from=8.6;
        }else gate(0);
        for(int j=0;j<count(s,car);j++){
            const double d=first(s,car)+j*pitch;
            if(old){pane(d-.368,.607);pane(d+.368,.607);}
            else pane(d,1.054);
        }
        if(guard(s,car)){
            pane(17.143,.762);
            for(int i=0;i<3;i++){
                const double z=2.152+i*.163;
                m.tube(Alloy,side.at(16.716,z,.044),side.at(17.57,z,.044),.012,8);
            }
        }
        gate(parcels?0:1);
        side.panel(from,span-.043);
        for(double d:{.051,span-.048}){
            m.tube(Body,side.at(d,1.052,-.051),side.at(d,hip,-.051),.052,11);
            m.box(Body,side.at(d,2.185,-.097),{.095,.132,2.255});
        }
        // Raised belt rails, flanged steel panels and the eaves gutter.
        for(double z:{1.957,3.019}){
            const double a=parcels?6.121:1.09;
            m.box(Body,side.at((18.41+a)*.5,z,.019),{18.41-a,.04,.062});
            m.box(Iron,side.at((18.41+a)*.5,z-.034,.008),{18.41-a,.016,.008});
        }
        for(int j=parcels?3:0;j<8;j++)
            m.box(Body,side.at(1.693+j*2.228,1.539,.006),{.018,.016,.818});
        m.tube(Body,side.at(.071,hip),side.at(19.408,hip),.033,8);
        m.box(Body,side.at(9.75,1.13),{17.253,.051,.087});
        if(!s.degoichi()){
            numberPlate(m,side.at(9.75,1.356,.009),side.n(),side.r(),last?"33":"35",.121,Linen,Body,false);
            for(double d:{1.314,18.18}){
                m.box(CabSlate,side.at(d,2.785,.015),{.197,.051,.191});
                numberPlate(m,side.at(d,2.782,.048),side.n(),side.r(),std::to_string(car),.119,Linen,Body,false);
            }
        }
        gangway(m,plan,k);
        if(last){
            // End markers, fold brackets and a ladder on the guard's end.
            V c{-19.542,k*1.047,1.708},out{-1,0,0};
            m.tube(Iron,c,c+out*.086,.14,16);
            m.tube(Alloy,c+out*.081,c+out*.115,.115,16);
            m.tube(RedLight,c+out*.116,c+out*.134,.086,16);
            m.lamps.push_back({c+out*.134,.086,out});
            m.box(Iron,c-up*.217,{.128,.169,.087});
            m.tube(Iron,c-up*.219,c-up*.219+out*.091,.027,8);
            const double y=-.934+k*.175;
            m.tube(Iron,{-19.673,y,1.234},{-19.673,y,3.623},.023,9);
            for(double z:{1.329,2.487,3.243})m.tube(Iron,{-19.502,y,z},{-19.675,y,z},.024,9);
        }
    }
    if(last)for(int j=0;j<9;j++){
        const double z=1.33+.269*j;
        m.tube(Alloy,{-19.673,-1.109,z},{-19.673,-.759,z},.02,8);
    }
    canopy(m,plan);
    underframe(m,trucks?*trucks:m,s,plan);
    compartment(m,s,car,seats);
    if(parcels)stores(m,separateInterior);
    return m;
}
}

// The special train displays the No. 1 set in its fixed five-car order.
// Only the two outer cars retained the long six-wheel TR73 bogies.
namespace rail::imperial {
using namespace swallow;
namespace {
void saloonWindow(const Side& side,double d,bool tall){
    auto& m=side.m;
    const double w=tall?1.377:1.098,h=tall?1.139:1.034,lo=tall?1.937:1.962;
    const double a=d-w*.5,b=d+w*.5;
    side.panel(a,b,1.053,lo);
    side.panel(a,b,lo+h);
    heritage::inset(m,side.at(d,lo+h*.5),side.r(),side.n(),w,h,.086,Body,Stripe,Glazing,.053);
    for(int k:{-1,1}){
        m.box(CherryWood,side.at(d+k*w*.5,lo+h*.5,-.112),{.052,.163,h+.065});
        m.box(Stripe,side.at(d+k*w*.5,lo+h*.5,-.183),{.021,.036,h+.051});
        for(int j=0;j<5;j++){
            auto pleat=[&](double t){
                return side.at(d+k*(w*.5-.027*j-.058*t*t),lo+t*h,-.204-(j%2)*.026);
            };
            for(int l=0;l<4;l++)
                m.beam(SandWeave,pleat(l*.25),pleat((l+1)*.25),.038,.047);
        }
        m.box(Bronze,side.at(d+k*(w*.5-.045),lo+.436,-.251),{.211,.052,.056});
        double z=k>0?lo+h:lo;
        m.box(CherryWood,side.at(d,z,-.122),{w+.061,.171,.052});
        m.box(Stripe,side.at(d,z,-.205),{w+.071,.017,.019});
    }
    m.box(PersimmonWood,side.at(d,lo-.044,-.187),{w+.144,.222,.055});
}

void outside(const Spec& s,const Side& side,Doors* doors){
    int car=side.p.car;
    auto& m=side.m;
    auto at=[&](double d,double z,double offset=0.){return side.at(d,z,offset);};
    double from=.042;
    auto pane=[&](double d,double w,bool opaque=false){
        side.panel(from,d-w*.5);
        if(car==3)saloonWindow(side,d,w>1.2);
        else side.light(d,w,opaque);
        from=d+w*.5;
    };
    auto gate=[&](){
        double d=-entryCenter(s,roleOf(s,car),0,car);
        side.panel(from,d-doorHalf);
        side.gate(d,doors);
        from=d+doorHalf;
        if(car!=3){
            Model& leaf=doors && side.k==1?(*doors)[0]:m;
            leaf.box(Body,at(d,2.484,-.026),{.581,.057,.065});
            leaf.box(CherryWood,at(d,2.484,-.081),{.577,.054,.062});
        }else{
            m.box(Stripe,at(d,1.111,.018),{.913,.071,.038});
            m.box(Bronze,at(d,3.148,.01),{.871,.031,.024});
        }
    };
    const double goods=car==1?10.36:5.09;
    auto baggage=[&](){
        side.panel(from,goods-.84);
        for(int k:{-1,1}){
            double c=goods+.42*k;
            side.panel(c-.42,c-.294);
            side.light(c,.588);
            side.panel(c+.294,c+.42);
            m.box(Body,at(c,1.557,.016),{.834,.053,.944});
            m.box(Body,at(c,3.034,.016),{.834,.053,.261});
            m.box(Iron,at(c+.413*k,2.115,.023),{.036,.051,2.103});
            m.box(Body,at(c+.417*k,2.115,.052),{.053,.035,2.138});
            m.tube(Alloy,at(c-.365*k,1.815,.071),at(c-.365*k,2.157,.071),.016,8);
        }
        m.box(Iron,at(goods,3.224,.042),{1.913,.125,.094});
        m.box(CabSlate,at(goods,1.096,.056),{1.762,.117,.081});
        from=goods+.84;
    };
    if(car!=5)gate();
    if(car==1){
        pane(1.916,.68);
        for(double d:{3.458,5.252}){pane(d-.419,.672);pane(d+.419,.672);}
        pane(7.297,.663,true);
        pane(8.662,.611,true);
        baggage();
        pane(12.49,.638);
        pane(13.457,.616);
        for(double d:{15.343,17.548}){pane(d-.458,.739);pane(d+.458,.739);}
    }else if(car==2 || car==4){
        if(car==2)pane(2.072,.693,true);
        int count=car==2?13:8;
        for(int i=0;i<count;i++)pane((car==2?3.362:1.936)+i*.932,.725);
        if(car==2){
            pane(16.374,.685);
            pane(17.294,.685,true);
            pane(18.214,.685,true);
        }else{
            pane(9.918,.606,true);
            for(int j=0;j<5;j++){
                double d=11.632+1.679*j;
                for(double dx:{-.386,.386})pane(d+dx,.632);
            }
        }
    }else if(car==3){
        for(double d:{2.677,4.267})pane(d,1.098);
        for(double d:{6.567,8.33,10.093})pane(d,1.377);
        for(double d:{12.157,13.661,15.165,16.669,18.173})pane(d,1.098);
        // Empty gold mounting collar on the inspection excursion.
        V hub=at(8.33,1.573,.013);
        for(int j=0;j<24;j++){
            auto p=[&](double a){return hub+side.r()*(.187*std::cos(a))+up*(.187*std::sin(a));};
            m.tube(Stripe,p(j*pi/12.),p((j+1)*pi/12.),.012,6);
            if(j%4==0)m.tube(Bronze,p(j*pi/12.),p(j*pi/12.)+side.n()*.027,.022,8);
        }
    }else{
        for(double d:{1.612,2.459,3.306})pane(d,.641);
        baggage();
        pane(6.943,.714);
        pane(8.584,.724,true);
        for(double d:{10.583,12.713,14.843}){
            pane(d-.437,.684,true);
            m.box(Seal,at(d+.423,2.467,.017),{.742,.044,.86});
            for(int i=0;i<15;i++)
                m.box(Body,at(d+.423,2.065+.057*i,.049),{.727,.078,.035});
        }
        pane(17.471,.653);
        gate();
    }
    side.panel(from,span-.043);
    const double a=car==5?.078:car==3?1.371:1.109,b=car==5?18.37:19.422;
    if(car==3){
        for(double z:{1.274,3.238})m.box(Stripe,at((a+b)*.5,z,.009),{b-a,.019,.039});
        for(double d:{1.438,19.252})m.box(Bronze,at(d,1.966,.013),{.023,.028,.169});
    }else{
        auto pressing=[&](double start,double end){
            for(double h:{1.993,2.957,1.112}){
                m.box(Body,at((start+end)*.5,h,.009),{end-start,.033,.058});
                // Rivets on the cap strips. One stamped shallow diamond
                // reads as a highlight and a shadow from the platform.
                for(double d=start+.062;d<end-.041;d+=.124){
                    V c=at(d,h,.027),v=side.r()*.014,z=up*.012;
                    m.quad(Body,c-v,c+z,c+v,c+side.n()*.012);
                    m.quad(Body,c-v,c-z,c+v,c+side.n()*.012);
                }
            }
        };
        if(car==1 || car==5){pressing(a,goods-.871);pressing(goods+.871,b);}
        else pressing(a,b);
        numberPlate(m,at(9.141,1.332,.017),side.n(),side.r(),car==1?"461":car==2?"330":car==4?"340":"460",.104,Stripe,Body,false);
    }
    for(double end:{.05,19.45}){
        m.box(Body,at(end,2.19,-.089),{.102,.162,2.277});
        m.tube(Body,at(end,1.052,-.045),at(end,hip,-.045),.047,11);
    }
}

void guardEnd(Model& m){
    V dir{-1,0,0};
    for(int k:{-1,1}){
        V c{-19.546,k*1.113,1.682};
        m.tube(Body,c,c+dir*.077,.128,16);
        m.tube(Seal,c+dir*.077,c+dir*.113,.103,16);
        m.tube(RedLight,c+dir*.115,c+dir*.133,.084,16);
        m.lamps.push_back({c+dir*.133,.084,dir});
        double y=-.932+k*.164;
        m.tube(Body,{-19.678,y,1.33},{-19.678,y,3.588},.019,9);
        for(double z:{1.838,2.698,3.317})m.tube(Iron,{-19.521,y,z},{-19.676,y,z},.024,8);
    }
    for(int i=0;i<9;i++){
        double z=1.384+.266*i;
        m.tube(Body,{-19.678,-1.096,z},{-19.678,-.768,z},.018,9);
    }
}
}

Model coach(const Spec& s,int car,Seating* seats,Model* trucks,Doors* doors,bool separateInterior){
    Model m;
    Plan p{car};
    for(int k:{-1,1}){
        outside(s,Side{m,p,k},doors);
        gangway(m,p,k);
    }
    if(car==5)guardEnd(m);
    canopy(m,p,car==1);
    if(car==2 || car==3){
        V c{car==3?-16.82:-1.96,0,3.797};
        m.tube(CabSlate,c,c+up*.192,.157,18);
        m.tube(Alloy,c+up*.162,c+up*.226,.178,16);
        m.tube(CabSlate,c+up*.226,c+up*.249,.109,16);
    }
    if(car==5)for(double d:{10.934,14.155}){
        V c{-d,0,3.792};
        m.box(CabSlate,c+up*.076,{1.384,1.079,.171});
        for(int k:{-1,1}){
            V a=c+V{.281*k,0,.133};
            m.tube(Seal,a,a+up*.066,.261,14);
            m.tube(Iron,a+up*.065,a+up*.086,.221,14);
            for(int j=0;j<7;j++)
                m.box(CabSlate,a+V{.052*(j-3),0,.092},{.017,.421,.042});
        }
    }
    underframe(m,trucks?*trucks:m,s,p);
    if(car!=1)for(int k:{-1,1}){
        V c{-11.011,k*.816,.651};
        m.box(car==5?CabMist:Iron,c,{1.437,.613,.643});
        for(int j=0;j<8;j++)
            m.box(CabSlate,c+V{0,.317*k,.274-j*.072},{1.264,.053,.022});
    }
    imperial::interior(m,car,seats,separateInterior);
    return m;
}
}
