#include "Bogie.h"
#include "Corridor.h"
#include "Ginza.h"
#include "Osaka400.h"
#include "EastI.h"
#include "Seto.h"
#include "Kansai.h"
#include "Hinotori.h"

namespace rail {
WheelWell wheelWell(Series id){
    using enum Series;
    // Adapted to the game's common gauge. Older trains have straight
    // side plates, the mini-Shinkansen have much more exposed running gear.
    switch(id){
        case Zero: case Bullet200: return {.527,2.05,.051};
        case Bullet100: return {.927,1.982,.091};
        case E2: return {.406,1.852,.619};
        case Tsubasa400: case E926: case E3: return {.872,1.746,.472};
        case E6: return {.476,1.813,.364};
        case E8: return {.751,1.745,.473};
        case MaxTwin: case MaxE4: return {.772,1.774,.436};
        case MaxE1: return {.932,1.962,.194};
        case E956: return {.486,1.965,.208};
        case Bullet300: return {.826,1.943,.127};
        case RailStar: case Bullet700: case Doctor: return {.618,1.958,.462};
        case Nozomi500: case Jet500: return {.486,1.882,.527};
        case Bullet800: return {.646,1.854,.509};
        case H5: case E5: case E7: return {.413,1.943,.327};
        case Kamome: case N700S: return {.46,1.863,.349};
        default:return {};
    }
}
namespace {
using Face=std::array<uint32_t,8>;
Vertex interpolate(const Vertex& a,const Vertex& b,double t){
    auto mix=[&](float u,float v){return float(u+(v-u)*t);};
    V normal=V{mix(a.nx,b.nx),mix(a.ny,b.ny),mix(a.nz,b.nz)}.unit();
    return {mix(a.x,b.x),mix(a.y,b.y),mix(a.z,b.z),float(normal.x),float(normal.y),float(normal.z),
            mix(a.u,b.u),mix(a.v,b.v)};
}
V xyz(const Vertex& p){return {p.x,p.y,p.z};}

// Subtract a convex aperture below each bogie from the actual shell.
// No transparent decal or material override. Both the long side panels
// and the small triangles of the nose loft use the same cutting planes.
void recess(Mesh& mesh,double center,WheelWell well,std::vector<std::pair<V,V>>& edges){
    auto& points=mesh.vertices;
    std::vector<uint32_t> retained;
    retained.reserve(mesh.indices.size());
    const auto [z,w,r]=well;
    for(size_t j=0;j<mesh.indices.size();j+=3){
        Face face={mesh.indices[j],mesh.indices[j+1],mesh.indices[j+2]};
        const auto& a=points[face[0]];const auto& b=points[face[1]];const auto& c=points[face[2]];
        if(std::min({a.z,b.z,c.z})>=z || std::min({a.x,b.x,c.x})>center+w+r*z ||
           std::max({a.x,b.x,c.x})<center-w-r*z){
            retained.insert(retained.end(),face.begin(),face.begin()+3);
            continue;
        }
        int n=3;
        // Each iteration emits the polygon outside the next plane and
        // continues with the still-covered part of the original triangle.
        for(int side:{0,-1,1}){
            auto distance=[&](uint32_t i){
                const Vertex& v=points[i];
                return side?w+(z-v.z)*r-side*(v.x-center):z-v.z;
            };
            Face inside={},outside={};
            int ni=0,no=0;
            for(int k=0;k<n;k++){
                uint32_t p=face[k],q=face[(k+1)%n];
                double d=distance(p),e=distance(q);
                if(d>=0.)inside[ni++]=p;
                if(d<=0.)outside[no++]=p;
                if((d<0. && e>0.) || (d>0. && e<0.)){
                    Vertex cross=interpolate(points[p],points[q],d/(d-e));
                    uint32_t index=uint32_t(points.size());
                    points.push_back(cross);
                    outside[no++]=inside[ni++]=index;
                }
            }
            for(int k=2;k<no;k++)
                retained.insert(retained.end(),{outside[0],outside[k-1],outside[k]});
            if(no==n && ni==n && outside==inside){
                // The triangle lies on the cutting plane. Keep it only once.
                n=0;
                break;
            }
            face=inside;
            n=ni;
            if(n<3)break;
        }
        // Return the exposed sheet edge into the opening. Only skin edges
        // need a lip. Exclude the underside and narrow trim pieces.
        for(int k=0;k<n;k++){
            V p=xyz(points[face[k]]),q=xyz(points[face[(k+1)%n]]);
            if(p.y*q.y<1.21 || (p-q).norm()<.015)continue;
            auto edge=[&](V v){return w+(z-v.z)*r-std::abs(v.x-center);};
            if((std::abs(p.z-z)<.00001 && std::abs(q.z-z)<.00001) ||
               ((p.x-center)*(q.x-center)>0 && std::abs(edge(p))<.00001 && std::abs(edge(q))<.00001))
                edges.emplace_back(p,q);
        }
    }
    mesh.indices.swap(retained);
}
// Clipping leaves the original nose rings in storage. Compact once after
// both openings, avoiding uploads of unused vertices on every carriage.
void compact(Mesh& mesh){
    std::vector<uint32_t> used(mesh.vertices.size());
    for(auto i:mesh.indices)used[i]=1;
    uint32_t count=0;
    for(size_t i=0;i<used.size();i++)if(used[i]){
        if(i!=count)mesh.vertices[count]=mesh.vertices[i];
        used[i]=count++;
    }
    mesh.vertices.resize(count);
    for(auto& i:mesh.indices)i=used[i];
}
}
void openWheelWells(Model& body,const Spec& s,bool cab){
    const auto well=wheelWell(s.series);
    if(!well.height)return;
    const int local=cab?0:1;
    const std::array centres{-s.truckInset(local,false),s.truckInset(local,true)-s.length(local)};
    std::vector<std::pair<V,V>> edges;
    for(auto& [surface,m]:body.meshes){
        if(std::none_of(m.vertices.begin(),m.vertices.end(),[&](const Vertex& v){return v.z<well.height;}))continue;
        for(double x:centres)recess(m,x,well,edges);
        compact(m);
    }
    for(auto& [p,q]:edges){
        V lip{0.,p.y>0?-.041:.041,0.};
        body.quad(Iron,p,q,q+lip,p+lip);
    }
    for(double x:centres){
        // Recessed wheelhouse and return walls block reflections off
        // the inside of the body, including on a low tracking shot.
        // A rectangular liner pokes through the slim noses of the 500
        // and mini-Shinkansen. Follow the taper above the front truck,
        // before the tail car is rotated, and fold the lip inward.
        constexpr double roof=1.065;
        const bool leading=cab && x==-s.bogieInset();
        const double depth=well.halfWidth+.061;
        const double front=leading?1.004:1.257;
        constexpr double back=1.257;
        body.quad(Shadow,{x+depth,-front,roof},{x+depth,front,roof},
                         {x-depth,back,roof},{x-depth,-back,roof});
        for(int k:{-1,1}){
            double top=x+k*depth;
            double foot=top+k*well.flare*(well.height-.34);
            double half=k>0?front:back;
            double low=leading?.797:1.041;
            body.quad(Iron,{top,-half,roof},{foot,-low,.34},{foot,low,.34},{top,half,roof});
            body.quad(Shadow,{x+depth,k*front,roof},{x-depth,k*back,roof},
                             {x-depth,k*(back-.019),roof-.046},{x+depth,k*(front-.019),roof-.046});
        }
    }
}

namespace {
// Sweep a round wire along a helix. The two seats cover both end rings.
void coil(Model& m,V base,double radius,double wire,double height){
    constexpr int segments=36,around=6;
    auto& mesh=m.meshes[Alloy];
    uint32_t first=uint32_t(mesh.vertices.size());
    for(int i=0;i<=segments;i++){
        const double t=double(i)/segments,angle=t*7.5*pi;
        V radial{std::cos(angle),std::sin(angle),0};
        V up=radial.cross({-radial.y,radial.x,height/(radius*7.5*pi)}).unit();
        for(int j=0;j<around;j++){
            double a=j*2*pi/around;
            V n=radial*std::cos(a)+up*std::sin(a);
            V p=base+radial*radius+V{0,0,t*height}+n*wire;
            mesh.vertices.push_back({float(p.x),float(p.y),float(p.z),float(n.x),float(n.y),float(n.z),0,0});
            if(!i)continue;
            uint32_t index=first+uint32_t((i-1)*around);
            uint32_t u=index+j,v=index+(j+1)%around;
            mesh.indices.insert(mesh.indices.end(),{u,u+around,v+around,u,v+around,v});
        }
    }
}

// Paired suspension springs under a broad, cast transom. On each
// axle box a wing extends out to the primary suspension at either end.
void bolster(Model& m,double center,double half,int k,bool diesel,double hub){
    const double y=k*1.027;
    m.box(Iron,{center,y,.772},{half*2+.726,.245,.195});
    m.box(Alloy,{center,y,.882},{half*2+.728,.259,.025});
    m.box(Iron,{center,y,1.002},{1.065,.34,.264});
    m.box(Iron,{center,y,.256},{1.057,.315,.085});
    m.box(Alloy,{center,y,.314},{1.061,.324,.033});
    m.box(Rubber,{center,y,.601},{.78,.264,.059});
    for(int d:{-1,1}){
        double dx=center+d*.183;
        m.tube(Iron,{dx,y,.322},{dx,y,.368},.158,12);
        coil(m,{dx,y,.353},.119,.024,.252);
        m.tube(Alloy,{dx,y,.606},{dx,y,.678},.154,12);
        V p{center+d*.446,k*1.141,.317};
        m.beam(Iron,p,{p.x+d*.036,p.y,.81},.066,.074);
        m.tube(Alloy,p+V{0,-k*.118,0},p+V{0,k*.054,0},.057,8);
        double x=center+d*half;
        m.box(Iron,{x,y,.483},{.36,.211,.323});
        m.tube(Iron,{x,k*.865,hub},{x,k*1.151,hub},.171,16);
        if(diesel)m.box(Alloy,{x,k*1.174,hub},{.259,.069,.211});
        else m.tube(Alloy,{x,k*1.148,hub},{x,k*1.177,hub},.127,16);
        m.tube(Iron,{x,k*1.172,hub},{x,k*1.214,hub},.069,10);
        for(int side:{-1,1}){
            double p=x+side*.253;
            m.beam(Iron,{x,k*1.099,.464},{p,k*1.099,.268},.092,.112);
            m.box(Iron,{p,y,.29},{.215,.279,.067});
            m.tube(Rubber,{p,y,.324},{p,y,.672},.094,10);
            for(int j=0;j<4;j++){
                V a{p,y,.371+.073*j};
                m.tube(Iron,a,a+V{0,0,.03},.119,10);
            }
            for(int h:{-1,1}){
                V b{x+side*.072,k*(diesel?1.207:1.176),hub+h*.066};
                m.tube(Silver,b,b+V{0,k*.019,0},.013,6);
            }
        }
    }
    m.tube(Iron,{center,k*1.233,.308},{center,k*1.233,.527},.064,12);
    m.tube(Silver,{center,k*1.233,.527},{center,k*1.233,.737},.037,10);
    m.tube(Alloy,{center,k*1.102,.768},{center,k*1.29,.768},.053,10);
    if(diesel){
        // Deep side beam and diagonal braces on the hooded locomotive.
        m.box(Iron,{center,k*1.168,.833},{2*half+.713,.109,.169});
        m.box(Alloy,{center,k*1.171,.916},{2*half+.713,.121,.021});
        for(int dir:{-1,1}){
            double x=center+dir*.457;
            m.beam(Iron,{x,k*1.215,.258},{x+dir*.21,k*1.215,.789},.093,.095);
            m.tube(Alloy,{x,y,.285},{x,k*1.277,.285},.056,10);
        }
    }
}

// Lateral damper with a ribbed protective gaiter. The silver piston on
// the 700 family sits just below the skirt, across the truck centreline.
void yawDamper(Model& m,double center,int k,bool mini){
    double y=k*1.251,z=mini?.462:.37;
    auto shaft=[&](Surface mat,double a,double b,double r){
        m.tube(mat,{center+a,y,z},{center+b,y,z},r,12);
    };
    shaft(Alloy,-.424,.424,.05);
    shaft(Silver,-.339,-.136,.073);
    shaft(Silver,.116,.339,.073);
    if(mini)for(int i=0;i<8;i++)shaft(Rubber,-.143+i*.035,-.112+i*.035,i%2?.092:.079);
    else shaft(Alloy,-.14,.117,.078);
    for(int d:{-1,1}){
        double x=center+d*.41;
        m.tube(Iron,{x,y-k*.181,z},{x,y+k*.041,z},.084,12);
        m.tube(Alloy,{x,y+k*.041,z},{x,y+k*.069,z},.052,10);
        m.beam(Alloy,{x,y,z},{x-d*.07,y,.689},.081,.085);
    }
}
}

namespace {
// 285 series. The low horizontal yaw damper reaches from the centre
// bracket to a tapered hanger, with an anti-roll link behind the rod.
// Its safe envelope stops short of the low floor between the two trucks.
// DT50 and TR235. Unlike the earlier swing bolster, each journal
// hangs between two short stacks below a straight welded side beam.
void yamanoteTruck(Model& m,double cx,double half,int k,bool six){
    auto at=[&](double x,double y,double z){return V{cx+x,k*y,z};};
    auto pin=[&](V p,double r,double depth,Surface mat){
        m.tube(mat,p,p+V{0,k*depth,0},r,r>.091?18:9);
    };
    m.box(Iron,at(0,1.012,.741),{2*half+.727,.242,.156});
    m.box(Iron,at(0,1.008,.629),{.654,.252,.182});
    m.box(Alloy,at(0,1.021,.814),{2*half+.753,.268,.026});
    m.tube(Iron,at(0,1.009,.784),at(0,1.009,.85),.314,24);
    m.tube(Rubber,at(0,1.009,.843),at(0,1.009,.966),.364,24);
    m.tube(Alloy,at(0,1.009,.959),at(0,1.009,.993),.319,24);
    m.tube(Iron,at(0,1.009,.988),at(0,1.009,1.071),.212,18);
    m.box(Body,at(0,1.138,.657),{.471,.065,.211});
    for(int n:{-1,1}){
        m.beam(Iron,at(n*.285,1.011,.615),at(n*.823,1.011,.736),.215,.121);
        pin(at(n*.23,1.125,.64),.106,.077,Alloy);
        pin(at(n*.626,1.138,.724),.061,.028,Alloy);
        pin(at(n*.626,1.162,.724),.038,.008,Seal);
        const double x=n*half;
        // The trailer uses rolling rubber supports under tapered caps.
        for(int j:{-1,1}){
            const double d=x+j*.296;
            m.beam(Iron,at(x,1.027,.331),at(d,1.027,.36),.173,.092);
            m.tube(Iron,at(d,1.027,.326),at(d,1.027,.417),.093,9);
            m.tube(Rubber,at(d,1.027,.394),at(d,1.027,.678),six?.112:.131,14);
            for(int i=0;i<3;i++){
                double z=.461+i*.066;
                m.tube(six && i==2?Iron:Alloy,at(d,1.027,z),at(d,1.027,z+.019),
                       six?.141-.015*i:.158-.009*i,14);
            }
            m.box(Iron,at(d,1.043,.655),{.158,.222,.084});
        }
        m.box(Body,at(x,1.122,.638),{.173,.083,.318});
        m.box(Rubber,at(x,1.167,.724),{.089,.016,.086});
        pin(at(x,.898,.43),.165,.24,Iron);
        pin(at(x,1.122,.43),.152,.048,Body);
        pin(at(x,1.165,.43),.119,.028,Rubber);
        pin(at(x,1.19,.43),.098,.029,Alloy);
        pin(at(x,1.218,.43),.069,.017,Iron);
        for(double a:{0.,2*pi/3,4*pi/3})
            pin(at(x+.06*std::cos(a),1.231,.43+.06*std::sin(a)),.014,.015,Silver);
    }
    const double dir=k>0?1.:-1.;
    m.tube(Iron,at(dir*.392,1.193,.416),at(dir*.392,1.193,.901),.021,9);
    m.tube(Silver,at(dir*.392,1.197,.416),at(dir*.428,1.197,.844),.013,8);
    pin(at(dir*.392,1.19,.433),.035,.034,Alloy);
    if(six){
        m.beam(Alloy,at(-dir*.371,.66,.445),at(dir*.303,.239,.389),.105,.084);
        pin(at(-dir*.371,.615,.445),.088,.112,Iron);
    }
}
void setoDamper(Model& m,double x,double half,int side){
    const double y=side*1.323;
    auto at=[&](double u,double z){return V{x+side*u,y,z};};
    m.box(Iron,at(0,.563),{.401,.206,.231});
    m.tube(Alloy,at(.0,.386),at(.0,.585),.063,9);
    m.tube(Alloy,at(.0,.381),at(.161,.381),.054,9);
    m.tube(Zinc,at(.101,.381),at(.536,.381),.068,12);
    m.tube(Alloy,at(.514,.381),at(.561,.381),.074,12);
    m.tube(Silver,at(.55,.381),at(.795,.381),.031,10);
    for(int i=0;i<4;i++){
        auto a=.564+.031*i;
        m.tube(Rubber,at(a,.381),at(a+.028,.381),.051,8);
    }
    for(double u:{.71,.864})m.beam(Alloy,at(.789,.377),at(u,.937),.067,.064);
    m.box(Alloy,at(.787,.906),{.24,.148,.062});
    m.tube(Alloy,at(.789,.381),at(.789,.381)+V{0,side*.089,0},.052,9);
    m.tube(Iron,at(.789,.381),at(.789,.381)+V{0,side*.102,0},.026,7);
    V pin=at(-half-.331,.408);
    m.tube(Rubber,pin,pin+V{0,0,.502},.045,8);
    m.tube(Alloy,pin+V{0,0,.112},pin+V{0,0,.366},.064,9);
    m.beam(Iron,pin,pin+V{0,-side*.331,0},.091,.083);
    // A slack cable connects the speed pickup to the frame. The axle
    // rotates independently behind the pickup.
    auto cable=[&](int j){
        const double t=j*.1;
        return V{x+side*(-half+.412*t),side*(1.209+.081*std::sin(pi*t)),
                 .431+.221*t-.201*std::sin(pi*t)};
    };
    m.tube(Alloy,cable(0),cable(0)+V{0,-side*.055,0},.077,10);
    for(int i=0;i<10;i++)m.tube(Rubber,cable(i),cable(i+1),.017,6);
}
}

static bool driven(const Spec& s,Car role,double cx,int car){
    const auto id=s.series;
    const bool hauler=role==Car::Lead && s.locomotive();
    const bool container=s.freight() && role!=Car::Lead && !(id==Series::M250 && role==Car::Tail);
    const bool idler=hauler && id==Series::DD51 && std::abs(cx+s.length()*.5)<.01;
    return s.kihaPair()?cx>-s.length()*.5:
        s.jnrLocal()?role==Car::Coach && s.localMotor(car):
        s.mizukaze()?car==0 || car==4 || car==5 || car==9:
        s.shiki()?car<3 || car>=7:
        s.saphir()?role==Car::Coach && car!=3:
        s.sonic()?car==1 || car==4 || car==5:s.eastI()?car!=2:s.azusa()?car==1 || car==2 || car==3 || car==6 || car==7:s.narita() || s.spacia()?role==Car::Coach:
        s.laview()?car==1 || car==2 || car==5 || car==6:
        s.skyliner()?car!=4 && car!=5:
        s.hinotori()?hino::plan(car).motor():
        s.shima()?role==Car::Coach && car!=2:
        s.gse()?role==Car::Coach && car!=3:
        s.kansai()?role==Car::Coach && kansai::plan(car).motor():
        s.seto()?seto::motor(car):!container && !s.steam() && !idler &&
        (!s.locomotive() || hauler || id==Series::M250);
}

Frame steerTruck(const Spec& s,int car,double x,double distance,Frame body,const Corridor* route,
                 bool reverse,bool otherTrack){
    const double sign=reverse?-1.:1.;
    const double at=distance-sign*(s.carOffset(car)-x);
    auto rail=track(at,route);
    // The second line fans out at a station. Sample its direction at
    // the truck centre, just like the sleepers and the carriage above.
    if(otherTrack && route)rail=route->otherTrack(at,rail);
    auto local=[&](V d){
        auto dot=[&](V axis){return d.x*axis.x+d.y*axis.y+d.z*axis.z;};
        return V{dot(body.forward),dot(body.left),dot(body.up)};
    };
    return {{x,0,0},local(rail.forward*sign),local(rail.left*sign),local(rail.up)};
}

RunningTruck passengerTruck(const Spec& s,int car,int pair){
    const bool flipped=car==s.cars-1 || (s.maxPair() && car==7);
    const double x=pair?s.truckInset(car,true)-s.length(car):-s.truckInset(car,false);
    const double local=flipped?-s.length(car)-x:x;
    // Most cars repeat a motor or trailer assembly. The inspection
    // bogie, pickup shoes, guide rods and six-door trailers are distinct.
    const int type=driven(s,roleOf(s,car),local,car)?1:0;
    int shape=type;
    if(s.eastI() && car==2)shape=2;
    if(s.sixDoor(car))shape+=4;
    if(s.ginzaSet())shape=2*int(car && car!=s.cars-1)+(local<-7.);
    if(s.osaka400())shape=roleOf(s,car)==Car::Coach && car!=3?1:0;
    return {shape,x,flipped};
}

Model truckTemplate(const Spec& s,int car,RunningTruck t){
    Model m;
    const double local=t.reversed?-s.length(car)-t.x:t.x;
    truckFrame(m,s,roleOf(s,car),local,bogiePitch(s,car)*.5,car);
    for(auto& [_,surface]:m.meshes)for(auto& v:surface.vertices)v.x-=float(local);
    return m;
}

// Stationary components in the wheelset coordinate system. The journal
// covers, speed pickups and dampers remain fixed as the axles turn.
void truckFrame(Model& m,const Spec& s,Car role,double cx,double halfSpacing,int car){
    const auto id=s.series;
    const bool vintage=id==Series::JNR103 || id==Series::KiHa40 || id==Series::DD51 || (s.steam() && !s.number35(car));
    const bool hauler=role==Car::Lead && s.locomotive();
    const double hub=s.sonic()?.405:s.k47()?.455:s.yate70() && role==Car::Coach && s.localMotor(car)?.455:s.nanatsu()?(hauler?.455:.405):.43;
    const bool container=s.freight() && role!=Car::Lead && !(id==Series::M250 && role==Car::Tail);
    const bool diesel=hauler && id==Series::DD51;
    if(s.eastI() && car==2)easti::measuringTruck(m,cx);
    const bool powered=driven(s,role,cx,car);
    for(int end:{-1,1}){
        m.box(Iron,{cx+end*.36,0,.612},{.203,1.96,.299});
        m.box(Iron,{cx+end*(halfSpacing+.324),0,.714},{.108,1.983,.162});
        if(!powered)continue;
        if(diesel || id==Series::KiHa40){
            double x=cx+end*halfSpacing;
            m.tube(Iron,{x,-.162,.43},{x,.162,.43},.223,14);
            m.tube(Alloy,{x,0,.43},{cx,0,.43},.063,12);
            m.tube(Iron,{x-end*.218,0,.43},{x-end*.289,0,.43},.132,12);
        }else{
            double x=cx+end*(halfSpacing-.438);
            m.tube(Iron,{x,-.534,.425},{x,.534,.425},.264,14);
            m.tube(Alloy,{x,-.21,.425},{x,.21,.425},.274,14);
            m.box(Iron,{x,end*.491,.51},{.56,.211,.41});
            m.box(Alloy,{x,end*.491,.723},{.31,.163,.036});
        }
    }
    m.tube(Iron,{cx,0,.58},{cx,0,.931},.228,16);
    for(int k:{-1,1}){
        if(vintage || container){
            bolster(m,cx,halfSpacing,k,diesel,hub);
            continue;
        }
        if(s.osaka400()){
            osaka400::truck(m,cx,k,role==Car::Coach && car!=3);
            continue;
        }
        if(s.ginzaSet()){
            ginza::truck(m,role,cx,k);
            continue;
        }
        if(s.yate25()){
            yamanoteTruck(m,cx,halfSpacing,k,s.sixDoor(car));
            continue;
        }
        double y=k*.998;
        if(s.seto())setoDamper(m,cx,halfSpacing,k);
        if(s.nanatsu()){
            yawDamper(m,cx,k,false);
            V link{cx,k*1.064,hub-.157};
            m.tube(Iron,link,link+V{0.,k*.148,0.},.074,12);
            for(int side:{-1,1}){
                V edge=link+V{side*.522,k*.065,.062};
                m.beam(Alloy,link+V{0.,.048*k,0.},edge,.073,.058);
                m.tube(Iron,edge,edge+V{0.,k*.103,0.},.054,9);
            }
        }
        if(s.shiki()){
            // Horizontal actuator under the bellows with its two
            // anchor points and a flexible electrical lead above.
            yawDamper(m,cx,k,false);
            V mount{cx,k*1.143,.597};
            m.box(Iron,mount,{.481,.153,.244});
            m.box(Rubber,mount+V{.044,k*.079,.018},{.281,.028,.171});
            for(int n:{-1,1})m.tube(Alloy,mount+V{-.163,.063*k,.061*n},
                mount+V{-.163,.097*k,.061*n},.021,7);
        }
        if(!s.conventional())yawDamper(m,cx,k,s.bodySeries()!=Series::Bullet700 && id!=Series::Doctor);
        if(hauler){
            // Tall traction frame, external equalizer and a service step.
            m.box(Iron,{cx,y,.758},{halfSpacing*2+.608,.268,.172});
            m.box(Iron,{cx,y,.336},{1.068,.286,.104});
            m.box(Alloy,{cx,y,.403},{1.086,.26,.032});
            for(int d:{-1,1}){
                double x=cx+d*.298;
                m.tube(Iron,{x,k*1.132,.424},{x,k*1.132,.696},.103,10);
                coil(m,{x,k*1.143,.415},.125,.026,.279);
            }
            m.box(Iron,{cx,k*1.234,.514},{.294,.091,.19});
            m.box(Alloy,{cx,k*1.298,.531},{.269,.042,.083});
        }
        m.box(Iron,{cx,y,.528},{1.49,.228,.273});
        m.box(Alloy,{cx,y,.672},{1.28,.254,.028});
        m.tube(Iron,{cx,y,.671},{cx,y,.744},.33,18);
        for(int h=0;h<3;h++)
            m.tube(Rubber,{cx,y,.743+.079*h},{cx,y,.808+.079*h},.283+.023*(h%2),18);
        m.tube(Alloy,{cx,y,.963},{cx,y,.997},.322,18);
        m.tube(Iron,{cx,y,.996},{cx,y,1.04},.187,14);
        for(int end:{-1,1}){
            double x=cx+end*halfSpacing;
            m.beam(Iron,{cx+end*.54,y,.52},{x,y,.761},.188,.199);
            m.box(Iron,{x+end*.067,y,.776},{.761,.208,.179});
            m.box(Alloy,{x,y,.878},{.449,.248,.036});
            m.box(Iron,{x,y,.494},{.36,.26,.315});
            for(int i=0;i<3;i++)
                m.tube(Rubber,{x,y,.564+.047*i},{x,y,.605+.047*i},.151,12);
            m.tube(Iron,{x,k*.87,hub},{x,k*1.147,hub},.177,18);
            m.tube(Alloy,{x,k*1.146,hub},{x,k*1.18,hub},.155,18);
            m.tube(Iron,{x,k*1.18,hub},{x,k*1.196,hub},.091,12);
            // Exact symmetry across the cover. Avoid platform-dependent
            // rounding of sin/cos at multiples of sixty degrees.
            constexpr double z=.124*.86602540378443864676;
            for(V bolt:{V{.124,0,0},V{.062,0,z},V{-.062,0,z},V{-.124,0,0},V{-.062,0,-z},V{.062,0,-z}}){
                V p=V{x,k*1.179,hub}+bolt;
                m.tube(Silver,p,p+V{0,k*.023,0},.017,6);
            }
            m.beam(Alloy,{x,k*1.112,.326},{cx+end*.48,k*1.112,.448},.065,.076);
            if(s.seto()){
                m.beam(Iron,{x,k*1.159,.451},{cx+end*.586,k*1.144,.588},.091,.141);
                continue;
            }
            m.tube(Iron,{cx+end*.36,k*1.207,.467},{cx+end*.688,k*1.207,.684},.074,10);
            m.tube(Silver,{cx+end*.677,k*1.207,.677},{cx+end*.949,k*1.207,.846},.035,10);
            m.box(Alloy,{x-end*.216,k*1.155,.842},{.112,.201,.114});
            // Pneumatic line over the low point in the side frame.
            auto hose=[&](int j){
                double f=j*.125;
                return V{cx+end*(.23+1.16*f),k*(1.143+.049*std::sin(pi*f)),.669+.205*f+.06*std::cos(2*pi*f)};
            };
            for(int j=0;j<8;j++)m.tube(Rubber,hose(j),hose(j+1),.025,6);
        }
    }
}
}
