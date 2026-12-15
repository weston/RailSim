#include "Seto.h"
#include "NumberPlate.h"

namespace rail::seto {
namespace {
// The soft edges are part of the mesh. The same quilt can sit on a
// longitudinal berth, across a twin room or folded on the carpet.
void bundle(Model& m,Surface cloth,V center,V half,double twist,double lift){
    // Start under the folded edge, work up through the seam and finish
    // on the crown. A pillow has softer ends than the two folded quilts.
    struct Band {double radius,height,radial,up,light;};
    constexpr Band shape[]={
        {.836,-1.,.35,-.86,.41},{.982,-.629,.866,-.51,.68},
        {1.,-.062,1.,.011,.86},{.971,.47,.816,.562,.91},
        {.873,.79,.382,.935,.978},{.53,1.,.112,.993,1.}};
    const bool pillow=half.z>.081;
    constexpr int n=22;
    struct Point{V p,normal;double light;};
    Point prior[n]{},next[n]{};
    auto& mesh=m.meshes[cloth];
    auto start=uint32_t(mesh.vertices.size());
    for(int row=0;row<6;row++){
        auto [radius,h,radial,up,light]=shape[row];
        for(int j=0;j<n;j++){
            double a=(j+.237)*2*pi/n,co=std::cos(a),si=std::sin(a);
            auto curve=[](double x,double p){return std::copysign(std::pow(std::abs(x),p),x);};
            double u=curve(co,pillow?.619:.45),v=curve(si,pillow?.591:.436);
            double fold=.577*std::sin(a*5.+h*.627+half.x*42.)+.423*std::cos(a*7.+h*.552);
            double corners=std::pow(std::abs(co*si*2.),3);
            double pinch=1.+fold*.033-(pillow?.118:0.)*h*h*corners;
            double x=half.x*radius*u*pinch+.009*h,y=half.y*radius*v*pinch+.006*h;
            double z=half.z*(h-(pillow?.32:.082)*corners*radius)+fold*lift;
            V p=center+V{x-y*twist,y+x*twist,z};
            V normal=V{radial*curve(co,1.42)+.084*fold,radial*curve(si,1.42)-.107*fold,
                       up+.066*fold}.unit();
            next[j]={p,normal,light+.072*fold};
        }
        if(row)for(int j=0;j<n;j++){
            const int k=(j+1)%n;
            const auto a=prior[j],b=prior[k],c=next[k],d=next[j];
            m.smooth(cloth,a.p,b.p,c.p,d.p,a.normal,b.normal,c.normal,d.normal);
            for(double shade:{a.light,b.light,c.light,d.light})
                mesh.vertices[start++].u=float(-6.+shade);
        }
        std::copy_n(next,n,prior);
    }
    const auto crown=center+V{.011,.007,half.z*1.081};
    for(int j=0;j<n;j++){
        const int k=(j+1)%n;
        // Keep the top smooth right up to the gathered corners.
        m.triangle(cloth,prior[j].p,prior[k].p,crown);
        for(auto normal:{prior[j].normal,prior[k].normal,V{0,0,1}}){
            auto& vertex=mesh.vertices[start++];
            vertex.nx=float(normal.x);vertex.ny=float(normal.y);vertex.nz=float(normal.z);
            vertex.u=-5.f;
        }
    }
}
void bedding(Model& m,V c,double width,double length,bool full=true){
    const double a=length*.5,b=width*.5;
    auto& cotton=m.meshes[Linen].vertices;
    size_t first=cotton.size();
    upholster(m,Linen,c+V{0,0,-.056},{a,b,.056},{.071,.064,.034},false);
    for(;first<cotton.size();first++){
        auto& v=cotton[first];
        v.u=float(-3.+(v.x-c.x)/a);
        v.v=float((v.y-c.y)/b);
    }
    // Piped edge above the plinth. Folds stacked at the head leave
    // clear space for sitting at the foot of the bed.
    m.box(Plaster,c+V{0,0,-.107},{length-.047,width-.033,.022});
    double w=std::min(.333,b*.84);
    V fold=c+V{a-.39,.006,0};
    bundle(m,Linen,fold+V{0,0,.047},{.345,w,.051},.011,.008);
    bundle(m,Fabric,fold+V{-.012,0,.118},{.34,w-.002,.048},-.037,.009);
    bundle(m,Linen,fold+V{.066,-.019,.194},{.228,w*.872,.087},-.061,.013);
    if(full){
        // A set of folded striped night clothes with a linen sash.
        const V shirt=fold+V{.056,-.016,.283};
        bundle(m,IvoryWeave,shirt,{.184,.156,.029},-.086,.005);
        m.box(Linen,shirt+V{-.027,0,.034},{.088,.184,.004});
        m.box(CherryWood,shirt+V{-.057,.012,.037},{.006,.121,.002});
    }
}
void alarm(Model& m,V c){
    // Wall-mounted clock, radio grille and light controls face into
    // the room. Flush details use ink on the escutcheon.
    m.box(Timber,c+V{.006,0,0},{.02,.301,.351});
    m.box(Plaster,c,{.021,.279,.334});
    auto ink=[&](Surface s,double y,double z,double w,double h,double lip=.011){
        auto p=[&](double v,double t){return c+V{-lip,y+v*w,z+t*h};};
        m.quad(s,p(.5,-.5),p(-.5,-.5),p(-.5,.5),p(.5,.5));
    };
    ink(Iron,.059,.053,.092,.097);
    for(int i=-6;i<=6;i++)ink(Alloy,.059,.053+i*.0066,.085,.0029,.012);
    ink(Seal,.057,-.077,.116,.044);
    // Seven-segment 6:10 display. Each digit mask uses abcdefg.
    auto digit=[&](double y,int bits){
        for(int i=0;i<7;i++)if(bits & (1<<i)){
            int v[]={0,-1,-1,0,1,1,0},t[]={2,1,-1,-2,-1,1,0};
            ink(Safflower,y+.008*v[i],-.077+.007*t[i],v[i]?.0027:.015,v[i]?.013:.0026,.013);
        }
    };
    digit(.091,125);digit(.049,6);digit(.021,63);
    for(int i:{-1,1})ink(Safflower,.07,-.077+.006*i,.003,.003,.013);
    for(int i=0;i<3;i++){
        V p=c+V{-.01,-.085,-.102+.06*i};
        m.tube(Iron,p,p+V{-.014,0,0},.014,7);
        ink(Linen,.094-.038*i,-.122,.021,.01);
    }
    ink(Carmine,-.092,.106,.05,.069);
    ink(Seal,-.092,.109,.027,.041,.012);
    m.tube(Bronze,c+V{-.01,-.016,.076},c+V{-.027,-.016,.076},.024,9);
}
void lamp(Model& m,V p,double w){
    m.box(Timber,p+V{.021,0,.009},{.096,w+.033,.076});
    m.box(DeckLamp,p,{.069,w,.053});
}
void coatHook(Model& m,V p){
    m.tube(Alloy,p,p+V{.121,0,0},.011,7);
    V top=p+V{.082,0,-.081};
    m.tube(Silver,top,p+V{.082,0,0},.006,6);
    for(int k:{-1,1})
        m.beam(Plaster,top,top+V{0,.261*k,-.131},.024,.028);
    m.beam(Bronze,top+V{0,.255,-.13},top+V{0,-.255,-.13},.008,.01);
}
// The aisle-side partition carries a sliding leaf and a recessed latch.
// Follow the roof roll in each transverse bulkhead. At mattress height
// some upper rooms are wider than they are at the reading lamp.
void walls(Model& m,const Room& r,double half,double inside,double top,bool door=true){
    const double h=top-r.floor;
    for(int k:{-1,1}){
        const double x=(half-.011)*k;
        auto edge=[&](double z){
            double high=std::max(z-2.66,0.)/1.07;
            double low=std::max(.92-z,0.)/.675;
            return 1.579-.424*high*high-.31*low*low;
        };
        double start=r.floor;
        for(double end:{.92,2.66,2.889,3.207,3.521,3.729,top}){
            if(start>=end)continue;
            double upperEdge=std::min(top,end);
            double a=start-r.floor,b=upperEdge-r.floor;
            m.quad(CamphorWood,{x,inside,a},{x,edge(start),a},{x,edge(upperEdge),b},{x,inside,b});
            start=upperEdge;
        }
    }
    m.box(CamphorWood,{0,inside,h*.5},{half*2,.028,h});
    m.box(Timber,{0,inside+.031,.057},{half*2,.038,.112});
    if(door){
        m.box(Timber,{-.323,inside+.016,h*.484},{.682,.025,h*.963});
        m.box(CherryWood,{-.323,inside+.026,h*.483},{.651,.025,h*.935});
        V handle={-.061,inside+.046,std::min(h*.59,.846)};
        m.box(Timber,handle,{.064,.017,.249});
        m.tube(Silver,handle+V{0,.016,-.104},handle+V{0,.016,.104},.011,7);
        m.box(Silver,handle+V{0,0,.177},{.049,.029,.06});
        m.box(Plaster,{-.305,inside-.016,h*.77},{.176,.009,.093});
        numberPlate(m,{-.305,inside-.019,h*.77},{0,-1,0},{1,0,0},std::to_string(r.number),.048,Timber,Plaster,false);
    }
}
// Floors, eaves and center light. The upper and lower decks share the
// same 60 mm slab, with a separate ceiling lining underneath.
void deck(Model& m,double length,double inside,double floor,double top){
    double out=floor<.8?1.387:1.55;
    m.box(Carpet,{0,.5*(out+inside),-.034},{length,out-inside,.068});
    double z=top-floor;
    m.box(Plaster,{0,.5*(inside+1.163),z-.019},{length,1.163-inside,.038});
    if(top<3.521)m.box(Plaster,{0,1.354,z-.019},{length,.393,.038});
    m.box(Timber,{0,inside+.161,z-.053},{length,.203,.039});
    m.box(DeckLamp,{0,inside+.161,z-.075},{length*.67,.061,.018});
}

void smallRoom(Model& m,const Room& r,Seating& places){
    const bool bunk=r.kind==Kind::TwinBunk,solo=r.kind==Kind::Solo;
    const bool high=solo && r.upper();
    const double top=solo&&!high?soloUpper-.068:r.floor==lower?upper-.068:3.723;
    const double width=solo?.781:.884,y=high?.972:1.051,pad=high?.142:solo?.226:.381;
    const double reach=top-r.floor;
    deck(m,pitch,.354,r.floor,top);
    walls(m,r,.5*pitch,.363,top,true);
    if(r.floor==lower){
        m.box(CamphorWood,{0,1.49,.396},{pitch,.143,.397});
        m.box(CamphorWood,{0,1.36,.167},{pitch,.112,.334});
    }
    m.box(Timber,{0,y,(pad-.092)*.5},{1.97,width-.021,pad-.092});
    bedding(m,{0,y,pad},width,1.921,!high);
    places.push_back({{-.221,y,pad},pi});
    const double foot=pad+.167;
    m.box(Timber,{-.93,.618,foot},{.126,.428,.069});
    if(!(solo && high)){
        m.box(DeckLamp,{-.93,.618,foot-.042},{.083,.327,.022});
        m.box(Timber,{-.596,.586,.06},{.519,.037,.117});
        for(int i=0;i<9;i++)m.box(CharcoalWeave,{-.767+i*.041,.566,.063},{.018,.005,.08});
    }
    const double clockHeight=high?.532:pad+.519;
    alarm(m,{.98,high?.733:.737,clockHeight});
    lamp(m,{.95,.729,std::min(reach-.167,clockHeight+.387)},.432);
    if(bunk){
        // The hinged berth is shown deployed. The ladder clears both
        // windows and the narrow writing ledge.
        const double berth=1.505;
        m.box(CherryWood,{0,.989,berth-.141},{1.998,.797,.081});
        bedding(m,{0,.989,berth},.772,1.929,false);
        places.push_back({{-.218,.989,berth},pi});
        for(int s:{-1,1}){
            const double x=s*.859;
            m.beam(Alloy,{x,1.417,berth-.149},{x,.592,berth-.149},.058,.079);
            m.tube(Alloy,{x,.592,berth-.149},{x,.592,berth+.226},.012,8);
        }
        m.tube(Silver,{-.858,.598,berth+.224},{.858,.598,berth+.224},.012,8);
        for(double x:{.488,.821})m.tube(Alloy,{x,.474,.007},{x,.583,berth+.193},.019,9);
        for(int i=0;i<6;i++)
            m.box(Timber,{.654,.483+.014*i,.194+.226*i},{.342,.096,.029});
        lamp(m,{.94,.794,berth+.617},.379);
    }else coatHook(m,{-1.006,.872,reach-.167});
}
void twin(Model& m,const Room& r,Seating& places){
    deck(m,widePitch,-.862,r.floor,upper-.067);
    walls(m,r,.5*widePitch,-.831,upper-.067);
    m.box(CamphorWood,{0,1.389,.286},{widePitch,.072,.575});
    m.box(CherryWood,{0,1.422,.568},{widePitch,.269,.037});
    // One long headboard and a pair of transverse single beds.
    m.box(CamphorWood,{0,-.683,.866},{widePitch-.024,.219,1.712});
    m.box(Timber,{0,-.552,.807},{widePitch-.042,.047,.584});
    m.box(Silver,{0,-.525,.808},{widePitch-.053,.014,.519});
    m.box(CamphorWood,{0,-.503,.79},{.415,.095,.694});
    Model clock;
    alarm(clock,{});
    m.mount(clock,{{0,-.442,.846},{0,-1,0},{1,0,0}});
    m.box(Oak,{0,-.374,.451},{.458,.437,.052});
    m.box(Timber,{0,-.398,.217},{.347,.293,.418});
    for(double x:{-.687,.687}){
        m.box(Timber,{x,.409,.14},{.878,1.874,.287});
        Model bed;
        bedding(bed,{0,0,0},.873,1.89);
        m.mount(bed,{{x,.41,.388},{0,-1,0},{1,0,0}});
        places.push_back({{x,.597,.388},.5*pi});
        m.box(Timber,{x,-.525,1.353},{.45,.157,.089});
        m.box(DeckLamp,{x,-.485,1.328},{.392,.116,.067});
        double side=x*.189;
        m.tube(Plaster,{side,-.313,.481},{side,-.313,.579},.035,11);
        m.tube(Linen,{side,-.313,.57},{side,-.313,.579},.037,11);
    }
}
void washBasin(Model& m){
    // Oval enamel basin with a rolled lip, overflow and bent tap.
    auto ring=[](double angle,double radius,double h){
        return V{.835+std::cos(angle)*.236*radius,-.39+std::sin(angle)*.179*radius,h};
    };
    for(int i=0;i<20;i++){
        double a=i*pi/10,b=a+pi/10;
        auto band=[&](double x,double y,double h,double z){
            m.quad(Linen,ring(a,x,h),ring(b,x,h),ring(b,y,z),ring(a,y,z));
        };
        band(.816,1.,.71,.791);band(1.,.955,.791,.809);
        band(.955,.912,.809,.811);band(.912,.771,.811,.743);
        band(.771,.089,.743,.73);
    }
    m.tube(Alloy,{.835,-.39,.728},{.835,-.39,.732},.031,12);
    m.tube(Alloy,{1.08,-.39,.715},{1.08,-.39,.942},.022,11);
    m.tube(Silver,{1.08,-.39,.942},{.97,-.39,.942},.018,11);
    m.tube(Alloy,{.97,-.39,.949},{.97,-.39,.91},.014,9);
    m.box(Timber,{1.135,-.377,1.293},{.053,.582,.658});
    m.box(Silver,{1.099,-.377,1.293},{.026,.544,.621});
    lamp(m,{1.108,-.369,1.674},.491);
}
void deluxe(Model& m,const Room& r,Seating& places){
    deck(m,widePitch,-.86,r.floor,3.729);
    walls(m,r,.5*widePitch,-.821,3.729);
    m.box(CherryWood,{.062,.998,.15},{2.139,1.043,.308});
    m.box(Timber,{.004,.498,.264},{2.113,.047,.068});
    m.box(CocoaWeave,{1.087,.881,.678},{.124,1.029,.993});
    bedding(m,{.011,.977,.411},.956,1.963);
    places.push_back({{-.184,.977,.411},pi});
    alarm(m,{.995,.687,.937});
    lamp(m,{1.088,.689,1.357},.449);
    m.box(CamphorWood,{.877,-.38,.335},{.522,.664,.67});
    m.box(Timber,{.883,-.398,.643},{.521,.668,.099});
    m.box(Oak,{.413,-.401,.696},{1.476,.647,.052});
    m.box(CamphorWood,{-.265,-.473,.347},{.028,.483,.65});
    for(int i=0;i<4;i++)m.box(CherryWood,{.877,-.034,.213+i*.117},{.472,.034,.086});
    washBasin(m);
    // Light bentwood chair with a deep green cushion.
    upholster(m,MossFabric,{.101,.018,.407},{.202,.212,.061},{.056,.059,.038});
    for(int k:{-1,1}){
        for(double y:{-.139,.169})
            m.tube(CherryWood,{.101+.18*k,y,.016},{.101+.171*k,y,.371},.019,7);
        m.tube(Oak,{.101+.18*k,.164,.341},{.101+.195*k,.204,.767},.016,8);
    }
    for(int j=-5;j<5;j++){
        auto p=[](int i){return V{.101+.246*std::sin(i*.301),.049+.186*std::cos(i*.301),.763};};
        m.beam(Oak,p(j),p(j+1),.039,.082);
    }
    coatHook(m,{-1.153,.877,1.281});
}

void carpetBay(Model& m,const Room& r,Seating& places){
    const double h=r.upper()?3.721-matUpper:matUpper-matFloor-.086;
    constexpr double edge=matPitch*.5;
    m.box(Timber,{0,.357,-.043},{matPitch,2.317,.086});
    m.box(SandWeave,{0,.352,.009},{matPitch-.015,2.275,.019});
    m.box(Plaster,{0,.218,h-.021},{matPitch,1.969,.042});
    if(!r.upper())m.box(Plaster,{0,1.371,h-.021},{matPitch,.342,.042});
    auto divider=[&](double x){
        // The divider falls away in a fillet toward the communal
        // foot of the sleeping deck.
        auto rim=[&](int i){
            return V{x,.478-.518*std::cos(i*.05*pi),.056+(h-.098)*(1.-std::sin(i*.05*pi))};
        };
        for(int j=0;j<10;j++){
            V a=rim(j),b=rim(j+1);
            m.quad(CamphorWood,a,b,{x,b.y,0},{x,a.y,0});
            m.beam(Oak,a,b,.054,.035);
        }
        m.box(CamphorWood,{x,.823,h*.5},{.041,.688,h});
        if(r.upper()){
            m.box(CamphorWood,{x,1.288,.361},{.041,.248,.722});
            m.box(CamphorWood,{x,1.454,.181},{.041,.097,.362});
        }else m.box(CamphorWood,{x,1.35,h*.5},{.041,.432,h});
    };
    divider(edge);
    if(r.number==13)divider(-edge);
    m.box(CherryWood,{0,1.458,.097},{matPitch,.129,.196});
    m.box(Oak,{-.246,1.239,.168},{.359,.273,.042});
    m.box(Linen,{-.281,1.242,.239},{.157,.081,.103});
    m.box(DeckLamp,{.268,1.093,h-.072},{.232,.118,.076});
    m.box(Timber,{-.116,.63,h-.041},{.177,.21,.033});
    for(int i=0;i<7;i++)m.box(Iron,{-.177+i*.021,.63,h-.059},{.009,.169,.006});
    bundle(m,Linen,{.06,-.406,.063},{.289,.187,.054},.022,.004);
    bundle(m,IvoryWeave,{.07,-.394,.177},{.278,.171,.064},-.026,.005);
    if(!r.upper() && r.number%2==0){
        for(int i:{-1,1}){
            double x=-edge+i*.208;
            m.tube(Alloy,{x,-.943,.02},{x,-.799,1.346},.018,7);
            m.tube(Oak,{x,-.803,1.319},{x,-.803,1.628},.021,7);
        }
        for(int j=0;j<5;j++)m.box(Oak,{-edge,-.922+j*.026,.244+j*.214},{.441,.102,.037});
    }
    places.push_back({{0,.36,.019},-.5*pi});
}
void lounge(Model& m){
    m.box(Plaster,{0,0,2.393},{2.581,2.388,.086});
    for(int k:{-1,1}){
        m.box(Timber,{0,.754*k,2.307},{2.549,.251,.091});
        m.box(DeckLamp,{0,.754*k,2.27},{2.401,.187,.035});
        m.box(Timber,{1.238*k,0,1.077},{.064,3.073,2.15});
        m.box(CamphorWood,{1.238*k,0,2.166},{.064,2.722,.442});
        m.box(Alloy,{1.195*k,0,1.033},{.033,.869,2.027});
        m.box(Seal,{1.169*k,0,1.074},{.036,.807,1.792});
        m.box(MillGlass,{1.144*k,0,1.074},{.024,.737,1.679});
        for(int j=0;j<38;j++)m.box(Zinc,{1.129*k,0,.289+j*.033},{.009,.731,.012});
        m.box(Timber,{0,1.382*k,.626},{2.358,.335,.106});
        m.box(Oak,{0,1.357*k,.694},{2.359,.395,.051});
        m.tube(Silver,{-.979,.637*k,.268},{.979,.637*k,.268},.017,10);
        for(double side:{-1.,1.}){
            double x=.964*side;
            m.tube(Alloy,{x,.637*k,.045},{x,.637*k,.762},.043,11);
            m.tube(Silver,{x,.637*k,.022},{x,.637*k,.069},.091,13);
            m.box(Timber,{.739*side,.637*k,.774},{.638,.102,.076});
            upholster(m,Oak,{.739*side,.637*k,.817},{.329,.063,.04},{.038,.03,.032},false);
        }
        for(double x:{-.606,0.,.606}){
            m.tube(Alloy,{x,.917*k,.022},{x,.917*k,.396},.043,13);
            m.tube(Silver,{x,.917*k,.019},{x,.917*k,.042},.139,15);
            upholster(m,Timber,{x,.917*k,.376},{.193,.191,.045},{.056,.048,.037},false);
            upholster(m,IvoryWeave,{x,.917*k,.429},{.191,.189,.036},{.052,.043,.031},false);
        }
    }
}
void passage(Model& m,const Spec& s,int car){
    const bool cab=car==0 || car==6;
    const double a=cab?3.307:.021,b=s.length(car)-.021,low=cab?5.463:5.398;
    auto path=[&](double front,double back,double h,double side,double width){
        m.box(Carpet,{-(front+back)*.5,side,h-.053},{back-front,width,.106});
    };
    if(motor(car))path(a,b,landing,0.,3.078);
    else{
        double lo=car==3?5.952:low,hi=car==3?15.363:low+pitch*5;
        path(a,lo,landing,0,3.072);
        path(hi,b,landing,0,3.072);
        path(lo,hi,lower-.017,0,2.71);
        if(car==3)path(3.599,17.731,landing,-1.189,.677);
        else path(lo,hi,upper-.008,0,.764);
    }
    for(double x:{a+.032,b-.032}){
        if(cab && x<a+.1)continue;
        m.box(Timber,{-x,0,2.374},{.041,3.036,2.21});
        m.box(CamphorWood,{-x,0,3.654},{.041,2.217,.369});
        m.box(Alloy,{-x,0,2.328},{.057,.944,2.102});
        m.box(Iron,{-x,0,2.328},{.061,.807,2.08});
        m.box(MillGlass,{-x,0,2.667},{.065,.594,.91});
    }
    double gateX=-gate(s,car);
    m.box(Plaster,{gateX,0,3.477},{2.019,2.524,.084});
    m.box(DeckLamp,{gateX,0,3.419},{1.554,.253,.047});
}
}

void furniture(Model& m,const Spec& s,int car,const std::vector<Room>& rooms,Seating* seats){
    passage(m,s,car);
    for(const Room& r:rooms){
        const double k=r.side<0?-1.:1.;
        Frame frame{{-r.at,0,r.floor},{k,0,0},{0,k,0}};
        Model part;
        Seating places;
        switch(r.kind){
            case Kind::Nobi:carpetBay(part,r,places);break;
            case Kind::Lounge:lounge(part);break;
            case Kind::Twin:twin(part,r,places);break;
            case Kind::Deluxe:deluxe(part,r,places);break;
            default:smallRoom(part,r,places);break;
        }
        m.mount(part,frame);
        if(seats)for(auto place:places)
            seats->push_back({frame.point(place.position),place.facing+(k<0?pi:0.)});
    }
}
}
