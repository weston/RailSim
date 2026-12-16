#include "Saloon.h"
#include "NumberPlate.h"

namespace rail {
// Origin on the outside lip, in metres. The tray slides under the
// fixed sill. Its dimensions stay the same on the wider Komachi.
Model platformStep(){
    Model m;
    m.box(Iron,{0,-.177,1.211},{2.006,.348,.051});
    m.box(Alloy,{0,-.004,1.217},{2.007,.008,.055});
    m.box(Silver,{0,-.183,1.239},{1.998,.352,.009});
    m.box(Rubber,{0,-.187,1.246},{1.964,.321,.007});
    for(int i=0;i<15;++i)m.box(Console,{0,-.043-.02*i,1.25},{1.958,.007,.003});
    for(int side:{-1,1}){
        m.box(Alloy,{side*.994,-.178,1.237},{.018,.342,.02});
        m.box(Seal,{side*.802,-.224,1.176},{.118,.196,.021});
        for(double x:{.925,.963}){
            m.tube(Iron,{side*x,0,1.211},{side*x,.003,1.211},.008,8);
            m.tube(Silver,{side*x,.003,1.211},{side*x,.005,1.211},.004,6);
        }
    }
    return m;
}

V stepPosition(const Spec& s,int car,double open){
    // Finish extending while the plug door unseats. The reverse
    // sequence keeps the step available until the opening is sealed.
    double t=std::isfinite(open)?std::clamp(open/.156,0.,1.):0.;
    double y=std::lerp(s.halfWidth()+.019,1.744,t*t*(3.-2.*t));
    return {entryCenter(s,roleOf(s,car),0,car),y,0.};
}

void entryTrim(Model& m,const Spec& spec,double a,double b,int k){
    const double span=b-a,x=-(a+b)/2;
    const bool warm=spec.category()==Group::Luxury;
    auto lining=warm?Timber:Linen;
    for(int j:{-1,1}){
        double edge=x+j*span*.5;
        m.box(Seal,{edge,1.608*k,2.293},{.039,.116,2.043});
        m.box(Alloy,{edge,1.666*k,2.295},{.026,.013,2.038});
        m.box(lining,{edge+j*.081,1.547*k,2.311},{.186,.078,2.118});
        m.box(Rubber,{edge+j*.017,1.504*k,2.299},{.023,.013,2.084});
        // Return both ends of the interior grab rail into the jamb.
        double px=edge+.063*j;
        Surface hand=warm?Stripe:spec.classic()?Silver:Yellow;
        V p{px,k*1.442,1.93},q{px,k*1.442,2.682};
        m.tube(hand,p,q,.016,8);
        for(auto at:{p,q}){
            m.tube(hand,at,at+V{0,k*.067,0},.016,8);
            m.tube(Alloy,at+V{0,k*.059,0},at+V{0,k*.073,0},.033,8);
        }
    }
    m.box(Seal,{x,k*1.583,3.307},{span,.147,.032});
    m.box(lining,{x,k*1.548,3.372},{span+.35,.139,.116});
    m.box(Iron,{x,k*1.473,3.359},{.586,.024,.074});
    m.box(Light,{x,k*1.457,3.353},{.514,.014,.025});
    m.box(Alloy,{x,1.591*k,1.257},{span+.019,.181,.039});
    for(double y:{1.533,1.56,1.587,1.614})
        m.box(Iron,{x,k*y,1.278},{span-.045,.009,.003});
    m.box(Yellow,{x,k*1.648,1.28},{span-.051,.033,.005});
    if(spec.mini()){
        // Black slot below the door with a steel return and two strips
        // of non-slip flooring inside the vestibule.
        m.box(Seal,{x,k*1.658,1.218},{2.073,.019,.094});
        m.box(Alloy,{x,k*1.666,1.169},{2.106,.022,.019});
        for(double y:{1.246,1.377})m.box(Rubber,{x,k*y,1.276},{span-.063,.063,.007});
    }
    m.box(lining,{x,1.393*k,3.356},{span+.351,.258,.07});
    m.box(Light,{x,1.356*k,3.316},{span-.177,.045,.013});
}
namespace {
// One local end module, looking along +X into the carriage. The raised
// flight is to the right of the service lift, the lower flight to its left.
void stairs(Model& m,bool upper,bool sleeper,double runEnd){
    const double k=upper?-1.:1.;
    const double finish=upper?upperDeck:lowerDeck;
    const int count=upper?7:3;
    const double start=upper?deckLanding:runEnd-.912;
    const double run=(runEnd-start)/count;
    const double rise=(finish-platform)/count;
    const double y=.936*k;
    const auto stripe=sleeper?Alloy:Yellow;
    if(!upper)m.box(Carpet,{(start+deckLanding)*.5,y,platform-.044},{start-deckLanding,1.205,.088});
    for(int i=0;i<count;i++){
        const double x=start+run*i,top=platform+rise*(i+1);
        m.box(Iron,{x+.013,y,top-rise*.5-.017},{.026,1.205,std::abs(rise)+.034});
        m.box(Carpet,{x+.5*run,y,top-.021},{run,1.205,.042});
        double edge=x+(upper?.019:run-.019);
        m.box(stripe,{edge,y,top+.002},{.037,1.195,.005});
        m.box(Seal,{edge+(upper?.034:-.034),y,top+.002},{.014,1.195,.005});
    }
    const double a=upper?deckLanding+.021:start-.104;
    V delta{runEnd-a,0,finish-platform};
    auto hand=sleeper?Silver:Yellow;
    for(double side:{.413,1.44}){
        V p{a,k*side,platform+.835},q=p+delta;
        m.tube(hand,p,q,.02,9);
        for(int j=0;j<2;j++){
            V end=(j?q:p)+V{j?.085:-.1,0,0};
            m.tube(hand,j?q:p,end,.02,9);
            double d=side<1?-.101:.101;
            m.tube(hand,end,end+V{0,k*d,0},.018,8);
        }
    }
}

// In the E4 exhibit the front service hatch is cut away, so the lift
// platform and the cart are visible all the way between the landings.
// The rear of the shaft keeps the two delivery hatches and guide rails.
void shaft(Model& m,double runEnd){
    const double mid=(deckLanding+runEnd)/2,span=runEnd-deckLanding;
    m.box(Iron,{mid,0,.843},{span,.721,.055});
    m.box(Console,{mid,0,3.852},{span,.721,.097});
    m.box(Seal,{runEnd-.113,0,2.338},{.054,.685,2.97});
    for(double floor:{lowerDeck,upperDeck}){
        m.box(floor==lowerDeck?CabBlue:CabGreen,{runEnd-.158,0,floor+.567},{.036,.616,1.116});
        for(int j=0;j<10;j++)
            m.box(Iron,{runEnd-.18,0,floor+.07+j*.106},{.011,.598,.009});
        m.box(Alloy,{runEnd-.243,0,floor-.022},{.172,.646,.043});
        for(int k:{-1,1}){
            V q{deckLanding+.016,k*.344,floor+.549};
            m.box(CabBlue,q,{.036,.117,.189});
            numberPlate(m,q+V{-.023,0,0},{-1,0,0},{0,-1,0},
                        floor==lowerDeck?"1":"2",.094,Light,CabBlue,false);
        }
    }
    for(int k:{-1,1}){
        m.box(CabMist,{mid,k*.353,2.348},{span,.042,2.973});
        for(double d:{.069,.61,1.237,1.664}){
            V c{deckLanding+d,k*.322,2.353};
            m.box(Iron,c,{.073,.027,2.949});
            m.box(Alloy,c+V{0,-k*.013,0},{.021,.013,2.937});
        }
        m.box(CabBlue,{deckLanding+.039,k*.335,2.36},{.066,.099,2.932});
        m.box(Light,{deckLanding+.192,k*.324,2.345},{.034,.023,2.461});
        m.box(Alloy,{deckLanding-.012,k*.292,2.237},{.057,.024,2.507});
    }
    m.box(Seal,{deckLanding-.024,0,3.457},{.063,.676,.139});
    m.box(Yellow,{deckLanding-.057,0,3.406},{.011,.648,.009});
    m.box(Light,{deckLanding+.039,0,3.413},{.042,.551,.041});
}

void landing(Model& m,const Spec& s,double height,double runEnd,bool green,bool cutaway=false){
    bool sleeper=s.series==Series::Sunrise;
    Surface wall=sleeper?Timber:Linen;
    Surface lift=sleeper?Oak:green?CabGreen:s.series==Series::MaxE4?CabBlue:CabTurquoise;
    // Flat, flush threshold across the entire opening. The space directly
    // over the near bogie is closed off under the first stair.
    // Recess the end of the floor and liner into the bulkhead.
    const double fromEnd=.027,run=deckLanding-fromEnd,c=fromEnd+run/2;
    m.box(Carpet,{c,0,platform-.043},{run,3.226,.086});
    m.box(Iron,{c,0,1.035},{run,3.117,.281});
    m.box(wall,{c,0,3.612},{run,3.15,.091});
    m.box(Light,{1.122,0,3.557},{.128,2.769,.024});
    // Service lift cabinet, edge guards and split inspection hatch.
    double mid=(deckLanding+runEnd)/2,span=runEnd-deckLanding;
    if(cutaway)shaft(m,runEnd);
    else{
        m.box(wall,{mid,0,2.401},{span,.691,3.155});
        m.box(Iron,{deckLanding-.014,0,2.375},{.036,.727,2.21});
        m.box(lift,{deckLanding-.038,0,2.827},{.025,.679,1.255});
        m.box(lift,{deckLanding-.038,0,1.733},{.025,.679,.907});
        m.box(Seal,{deckLanding-.053,-.239,1.945},{.021,.054,.219});
        m.box(Alloy,{deckLanding-.07,-.239,1.941},{.018,.014,.179});
    }
    for(int k:{-1,1}){
        m.tube(Alloy,{deckLanding,k*.363,1.279},{deckLanding,k*.363,3.492},.047,14);
        m.box(wall,{mid,1.548*k,2.418},{span,.113,3.127});
        m.box(Seal,{deckLanding+.147,k*.784,3.458},{.341,.573,.168});
        m.box(Light,{deckLanding+.147,k*.784,3.363},{.196,.457,.022});
        if(cutaway)continue;
        numberPlate(m,{deckLanding-.055,k*.152,2.921},{-1,0,0},{0,-1,0},
                    k<0?"2F":"1F",.094,Light,Seal);
        m.box(Iron,{deckLanding-.062,k*.135,2.47},{.018,.109,.177});
        for(double dz:{-.037,.037})m.tube(dz<0?Silver:Display,
              {deckLanding-.085,k*.135,2.467+dz},{deckLanding-.071,k*.135,2.467+dz},.02,8);
    }
    m.box(wall,{(runEnd+deckLanding)*.5,0,height-.465},{span,3.126,.1});
    stairs(m,true,sleeper,runEnd);
    stairs(m,false,sleeper,runEnd);
}
}

void deckFloors(Model& m,const Spec& s,double height,double nose,int car,bool cutaway){
    const maxi::Plan p{s.e1(),car};
    const double length=s.maxSet()?p.b():s.length(),start=s.maxSet()?p.a():deckStart(nose);
    const double flight=s.maxSet()?p.flight():deckEnd;
    const double span=length-start-2*flight,centre=-(length+start)*.5;
    for(double z:{lowerDeck,upperDeck}){
        m.box(Carpet,{centre,0,z-.042},{span,3.237,.084});
        if(z==upperDeck){
            for(int k:{-1,1})
                m.box(Light,{centre,k*.881,z-.095},{span,.091,.018});
        }
    }
    if(nose){
        m.box(Carpet,{-nose-.225,0,platform-.043},{.45,3.226,.086});
        // The controls and eye move aft in the shortest workshop noses.
        // Keep the passenger door fixed and draw the cab-side lining in
        // towards it, leaving at least 75 mm clear behind the eye.
        const double trim=std::clamp(start-nose+s.deskAdvance()-.29-.075,.012,.084);
        m.box(CabSlate,{-start+.003+trim*.5,0,2.574},{trim,3.163,2.746});
        m.box(Linen,{-start-.01,0,2.437},{.036,3.163,2.37});
        m.box(Seal,{-start-.032,0,2.392},{.016,.811,2.212});
        m.box(CabMist,{-start-.044,0,2.393},{.012,.769,2.155});
        m.box(Iron,{-start-.059,-.298,2.328},{.024,.036,.237});
    }
    Model end;
    const bool showLift=cutaway && s.maxSet() && p.cartLift();
    landing(end,s,height,flight,s.maxSet() && p.green(),showLift);
    m.mount(end,{{-start,0,0},{-1,0,0},{0,-1,0}});
    if(showLift){
        end={};
        landing(end,s,height,flight,p.green());
    }
    m.mount(end,{{-length,0,0}});
}
}
