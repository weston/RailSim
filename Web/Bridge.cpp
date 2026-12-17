// Browser bridge for the fleet, 3D game and Midori company. Japan dispatches use the same vehicles.
#include "Engines.h"
#include "CabDetail.h"
#include "Kokuden.h"
#include "Parcels.h"
#include "Koki.h"
#include "Kintaro.h"
#include "Aichi.h"
#include "GranClass.h"
#include "Gunma.h"
#include "Yamaguchi.h"
#include "Swallow.h"
#include "Max.h"
#include "Umekoji.h"
#include "Kushiro.h"
#include "Hayabusa.h"
#include "Supreme.h"
#include "PS208.h"
#include "J21Roof.h"
#include "Morioka.h"
#include "Seto.h"
#include "Kansai.h"
#include "Odakyu.h"
#include "Vse.h"
#include "Lse.h"
#include "Shima.h"
#include "Hinotori.h"
#include "Narita.h"
#include "Azusa.h"
#include "Sonic.h"
#include "Skyliner.h"
#include "Laview.h"
#include "Spacia.h"
#include "Saphir.h"
#include "Shiki.h"
#include "Mizukaze.h"
#include "SevenStars.h"
#include "Jacobs.h"
#include "Bogie.h"
#include "Tsubame.h"
#include "Play.h"
#include "Corridor.h"
#include "Sound.h"
#include <emscripten/bind.h>
#include <tuple>

namespace {
using namespace rail;
using emscripten::val;
using emscripten::typed_memory_view;

Play play;
std::optional<Play> midori;
Corridor corridor;
std::array<Service,maxServices> nearby;
std::array<bool,maxServices> adjacent;
int timeScale=1;
// A single tap holds the brakes until Go, even when the drone uses the
// ordinary hand controls for altitude.
bool holdBrake=false;
Sound sound;
bool ordering = false;

val object(std::initializer_list<std::pair<const char*, val>> fields) {
    auto result = val::object();
    for (auto& field : fields) result.set(field.first, field.second);
    return result;
}

// Share the usable platform length with the short-ride alignment.
int platformReach(const Spec& train){
    if(train.trainLength()<=100)return 110;
    return 110+16*int(std::ceil((train.trainLength()-100.)/16.));
}

// Frame the main crankpin on a steam engine and the first bogie on
// everything else, including the articulated and six-axle locomotives.
double wheelFocus(const Spec& s) {
    if(s.steam()){
        const auto g=steamLayout(s.series);
        return -g.first-g.spacing;
    }
    const auto gear=mechanism(s,Car::Lead);
    return (gear[0].x+gear[1].x)*.5;
}

val catalogue() {
    auto models = val::array(), families = val::array();
    for (int i=0; i<fleetSize; ++i) {
        const auto s=preset(Series(i));
        const auto ride=ridePreset(Series(i));
        const auto e=estimate(s);
        const auto& p=s.type();
        models.set(i, object({{"code",val(fleet[i].code)}, {"title",val(fleet[i].title)},
                              {"family",val(int(group(Series(i))))},{"cars",val(fleet[i].cars)},
                              {"capacity",val(e.capacity)},{"freight",val(s.freight())},
                              {"price",val(double(e.build))},{"running",val(double(e.running()))},
                              {"length",val(s.trainLength())},
                              {"wheelFocus",val(wheelFocus(ride))},{"worksFocus",val(wheelFocus(s))},
                              {"ridePlatform",val(platformReach(ride))},{"rideBody",val(ride.length())},
                              {"rideLength",val(ride.trainLength())},
                              {"rideCars",val(ride.cars)},{"rideCapacity",val(estimate(ride).capacity)},
                              {"mass",val(p.tonnes*s.cars+8)},
                              {"accel",val(p.forceKN*s.cars/(p.tonnes*s.cars+8)-.016)},
                              {"shortMetres",val(shortRideMetres(ride,s.freight()?estimate(ride).capacity:0))},
                              {"speed",val(fleet[i].speed)}}));
    }
    for (size_t i=0; i<groups.size(); ++i) families.set(i, val(groups[i]));
    return object({{"models",models},{"families",families},
                   {"distance",val(endOfLine)},{"sections",val(lineSections)},{"max",val(maxServices)}});
}

val design(const Spec& s) {
    auto e = estimate(s);
    return object({{"series",val(int(s.series))},{"paint",val(int(s.paint))},{"cars",val(s.cars)},
        {"nose",val(s.noseCm)},{"speed",val(s.speedKmh)},{"freight",val(s.freight())},
        {"steam",val(s.steam())},{"capacity",val(e.capacity)},{"build",val(double(e.build))},
        {"cost",val(double(e.running()))}});
}

val status() {
    auto& c = play.company;
    auto& j = play.game;
    auto towns = val::array(), trains = val::array();
    for (int i=0; i<2; ++i) {
        auto& t = c.towns[i];
        towns.set(i,object({{"name",val(stops[i])},{"waiting",val(t.waiting)},{"goods",val(t.goods)},
                            {"level",val(t.level())},{"traffic",val(double(t.traffic()))}}));
    }
    for (int i=0; i<c.count; ++i) {
        const auto& t = c.trains[i];
        trains.set(i,object({{"design",design(t.design)},{"load",val(t.load)},{"dwell",val(t.dwell)},
            {"destination",val(t.destination())},{"speed",val(t.run.speed*3.6)},
            {"position",val(t.run.position)},{"profit",val(double(t.total.profit()))},
            {"replacement",val(t.replacement ? int(t.replacement->series) : -1)}}));
    }
    auto result=object({
        {"office",val(play.office)},{"editing",val(play.editing())},{"ordering",val(ordering)},
        {"active",val(play.active)},{"focus",val(play.focus)},{"survey",val(play.survey)},
        {"quote",val(double(play.quote()))},{"advice",val(std::string(c.advice()))},
        {"design",design(j.train)},{"prototype",design(play.workshop().train)},
        {"onboard",val(j.onboard)},{"view",val(int(j.view))},{"walkCar",val(j.walkCar)},{"timeScale",val(timeScale)},{"hint",val(std::string(j.hint()))},{"deck",val(j.deck)},
        {"seatCar",val(j.seatCar)},{"seatIndex",val(j.seatIndex)},{"door",val(j.run.door)},
        {"acceleration",val(j.run.acceleration)},{"speed",val(j.run.speed*3.6)},{"position",val(j.run.position)},{"openDoor",val(j.run.open)},
        {"auto",val(j.run.automatic)},{"day",val(c.day())},{"rate",val(c.rate)},{"fare",val(c.fare)},
        {"open",val(c.open)},{"slots",val(c.slots())},{"cash",val(double(c.cash()))},
        {"income",val(double(c.today.sales()))},{"expenses",val(double(c.today.operations))},
        {"riders",val(double(c.today.riders))},{"tonnes",val(double(c.today.tonnes))},
        {"towns",towns},{"trains",trains}
    });
    if(j.line&&j.line->provingGround){
        const auto& t=j.trial;
        auto trace=val::array();
        for(int i=0;i<=t.sampled;i++)trace.set(i,t.trace[i]);
        result.set("trial",object({
            {"elapsed",val(t.elapsed)},{"peak",val(t.peak)},{"sixty",val(t.sixty)},
            {"kilometre",val(t.kilometre)},{"braking",val(t.braking)},{"finished",val(t.finished)},
            {"trace",trace}
        }));
    }
    if(j.stop.active){
        const auto& q=j.stop;
        const bool entering=q.entryKph<0;
        result.set("stop",object({
            {"running",val(q.running)},{"finished",val(q.finished)},{"rescued",val(q.rescued)},
            {"time",val(q.time)},{"pressure",val(q.lever)},{"guide",val(q.guide(j.run,0,entering))},
            {"entryKph",val(q.entryKph)},{"remaining",val(q.target-j.run.position)},
            {"error",val(entering?q.entryError(j.run,q.lever):q.projection(j.run,q.lever))}
        }));
    }
    return result;
}

bool command(std::string name, int n) {
    auto& c = play.company;
    auto& j = play.game;
    if(j.stop.active){
        if(name=="beginStop"&&!j.stop.finished)j.stop.running=true;
        else if(name=="pressure"&&n>=0&&n<=10000&&!j.stop.finished){
            // Stretch the last three metres of stopping precision across
            // the green band. Fingertip motion still sets the exact aim.
            bool approach=j.stop.entryKph<0;
            double guide=j.stop.guide(j.run,0,approach);
            double f=(n*.0001-guide)/.04625;
            j.stop.lever=std::abs(f)<1?
                j.stop.guide(j.run,-f*std::abs(f)*(approach?3.8:2.9),approach):n*.0001;
        }
        else if(name=="retryStop"){
            j.stop.reset(j.run);
            corridor.base=std::floor(j.run.position/160)*160.;
            j.change(View::Driver);
        }else if(name=="dock"){
            j.stop.active=false;
            j.run.automatic=!j.atPlatform();
        }else return false;
        return true;
    }
    if (midori && name=="leave")return j.stepOut();
    if (midori && name=="journeyPower" && j.onboard) {
        if(j.atPlatform()&&j.run.position>0)return false;
        holdBrake=n==0;
        j.run.automatic=!holdBrake;
        return true;
    }
    if (midori && name=="warp" && (n==1 || n==8 || n==32 || n==96)){
        timeScale=n;return true;
    }
    if (play.editing()) {
        if (name=="finish" || name=="cancel") {
            play.finish(name=="finish");
            if (name=="finish") j.home();
            ordering=false;
        } else if (name=="select" && known(Series(n))) play.select(Series(n));
        else return false;
        return true;
    }
    if (name=="manage") play.manage();
    else if (name=="test") play.explore();
    else if (name=="factory" && !play.visiting()) {
        ordering=play.office;
        return play.begin();
    } else if (play.office) {
        if (name=="purchase") return play.purchase();
        if (name=="fare") return c.setFare(c.fare+n);
        if (name=="rate" && n>=0 && n<=3) c.rate=n;
        else if (name=="inspect") play.inspect(n);
        else if (name=="follow") play.follow(n);
        else if (name=="ride" || name=="drive") return play.visit(n,name=="drive");
        else return false;
    } else if (name=="view" && ((n>=0 && n<=int(View::Trackside))||n==int(View::Fly))) play.view(View(n));
    else if (name=="action") {
        if (play.visiting()) play.view(j.view==View::Walk?View::Driver:View::Walk);
        else j.action();
    } else if (name=="auto" && j.onboard) {
        if (!play.visiting()) j.run.automatic=!j.run.automatic;
        else if (play.manual) play.control(false);
        else play.view(View::Driver);
    } else if (name=="home" && !play.visiting()) j.home();
    else if (name=="doors" && !play.visiting()) j.doors();
    else if (name=="next" && play.visiting()) return play.visit((play.active+1)%c.count,false);
    else return false;
    return true;
}

// Geometry outlives the temporary Model and any later Wasm memory growth.
val mesh(const Model& model,bool shortSection=false) {
    static_assert(sizeof(Vertex)==8*sizeof(float));
    auto parts = val::array();
    int i=0;
    for (auto& [id,m]:model.meshes) {
        if (m.indices.empty()) continue;
        auto vertices=typed_memory_view(m.vertices.size()*8,reinterpret_cast<const float*>(m.vertices.data()));
        auto indices=typed_memory_view(m.indices.size(),m.indices.data());
        // Most scenery and moving parts fit in a 16-bit element buffer. Copy
        // straight from the borrowed view. WebGL 2 reserves index 0xffff.
        auto owned=shortSection&&m.vertices.size()<=65535
            ?val::global("Uint16Array").new_(val(indices)):val(indices).call<val>("slice");
        parts.set(i++,object({{"id",val(int(id))},{"vertices",val(vertices).call<val>("slice")},
                              {"indices",owned}}));
    }
    return parts;
}

// The national timetable owns this passing train. Do not advance the
// Midori company or include this vehicle in the workshop's save.
val passing(int slot,int series,double position,bool reverse,double speed,bool otherTrack){
    if(!play.game.line||!known(Series(series))||!std::isfinite(position)||!std::isfinite(speed)
        ||slot<1||slot>maxServices)return val::null();
    auto& peer=nearby[slot-1];
    adjacent[slot-1]=otherTrack;
    // Use the seven-car passenger sets in the Shidonai loop and on
    // the Hakubi line. The short workshop 285 has different gangways.
    const auto id=Series(series);
    const bool sleeper=id==Series::Sunrise && corridor.shortRide && !corridor.course.empty();
    peer.design=otherTrack && (corridor.loop || sleeper)?ridePreset(id):preset(id);
    peer.direction=reverse?-1:1;
    // Scenic traffic on the short railway continues on the straight
    // approaches beyond the passenger stops. Otherwise a late encounter
    // leaves a stationary nose in view until it reaches the ticket limit.
    const double extension=corridor.shortRide&&!corridor.course.empty()?1280.:0.;
    peer.run.position=std::clamp(position,-extension,corridor.distance+extension);
    peer.run.speed=speed;peer.run.door=0;
    return design(peer.design);
}
bool validSlot(int slot){
    return slot>=0 && slot<=(play.game.line?maxServices:play.company.count);
}
const Spec& spec(int slot) {
    if(play.game.line&&slot>0&&slot<=maxServices)return nearby[slot-1].design;
    return slot>0 && slot<=play.company.count ? play.company.trains[slot-1].design : play.workshop().train;
}

val palette(const Spec& design) {
    auto result=val::array();
    for (int id=0;id<Count;++id) {
        auto s=material(Surface(id),design);
        result.set(id,object({{"name",val(s.name)},{"rgb",val(s.rgb)},{"metal",val(s.metal)},
            {"rough",val(s.rough)},{"alpha",val(s.alpha)},{"glow",val(s.glow)},{"map",val(s.map)}}));
    }
    return result;
}
val surfaces(int slot) {return palette(spec(slot));}

// Ask the route generator once, including the scenery visible beyond the
// platforms. This costs no mesh builds and lets the first ride omit entire
// texture sets without postponing a download until the train is underway.
val routeTextures(){
    if(!play.game.line)return val::null();
    // The street trees and windbreaks in the short routes use the same
    // atlas as the native forest, even on a snowy or all-urban stretch.
    bool canopy=!corridor.course.empty(),meadow=false,tea=false;
    if(!corridor.wetland)for(int i=-5;i<=int(corridor.distance/160)+5;++i){
        const auto cell=corridor.section(i);
        if(cell.structure==2)canopy=true;
        if(cell.structure || corridor.urban(i))continue;
        canopy=true;
        if(cell.tea)tea=true;
        if(cell.tea || (i>0 && corridor.distance-i*160.>320.))meadow=true;
    }
    return object({{"snow_01",val(corridor.wetland)},{"grass_path_2",val(!corridor.wetland)},
        {"Crown",val(!corridor.wetland)},{"Needles",val(!corridor.wetland)},
        {"Tea",val(tea)},{"Meadow",val(meadow)},{"Canopy",val(canopy)}});
}

// Fixed origin for the local sea plane, independent of the active chunk.
val seaOrigin(){
    if(!play.game.line || !corridor.across(corridor.chainage(36000)))return val::null();
    V p=corridor.point(corridor.chainage(36000));
    auto v=val::array();
    v.call<void>("push",p.x+corridor.base,p.y,p.z-bridgeElevation(36000));
    return v;
}
// A sparse copy per chunk keeps traffic on the same curves and grades
// as the road mesh, without a per-vehicle round trip across the JS bridge.
val sampleRoad(int segment,bool verge){
    static float frames[1+21*6+1];
    frames[0]=corridor.urban(segment);
    int n=1;
    for(int i=0;i<=20;++i){
        const double s=segment*160.+i*8.;
        auto f=verge?corridor.roadside(s):track(s,&corridor);
        f.origin.x+=corridor.base-segment*160.;
        for(auto v:{f.origin,f.left}){
            frames[n++]=v.x;frames[n++]=v.y;frames[n++]=v.z;
        }
    }
    // An optional world elevation after the twenty-one road samples.
    // Boats and water share the same datum, even on a climbing coast.
    if(const auto height=corridor.section(segment).water)frames[n++]=*height;
    return val(typed_memory_view(n,frames)).call<val>("slice");
}

val roadside(int segment){return sampleRoad(segment,false);}
val vergeFrames(int segment){return sampleRoad(segment,true);}

// Share one survey of the ties with the near-field fasteners. The
// former use the chunk origin and the latter the current view origin.
val tieFrames(int first,int count,double offset,int rows,bool inner=false){
    static float frames[16*256*4];
    const double pitch=160./rows;
    // A dual-gauge ticket uses one three-rail casting throughout. The
    // 5 m base panels still face forward under both sets of fixings.
    const Bed bed=rows==32?Bed::FlatSlab:corridor.section(0).bed;
    int n=0;
    auto add=[&](Frame f){
        f.origin.x+=offset;
        for(auto v:{f.forward,f.left,f.up,f.origin}){
            frames[n++]=v.x;frames[n++]=v.y;frames[n++]=v.z;frames[n++]=0;
        }
        frames[n-1]=1;
    };
    for(int i=0;i<count;i++){
        const double s=(first+i+(corridor.panels?.5:0.))*pitch;
        const auto primary=track(s,&corridor);
        for(int j=0;j<corridor.tracks;j++){
            auto f=j?corridor.otherTrack(s,primary):primary;
            add(seatFrame(f,j!=0,bed));
        }
    }
    // Append the inner sleepers to the same two instanced draws. The
    // merging portion has continuous bearers in the rail mesh instead.
    if(inner&&(corridor.localPair||corridor.loop)){
        for(int i=0;i<count;i++){
            const double s=(first+i)*pitch;
            if(corridor.localOffset(s)<2.6)continue;
            add(corridor.localTrack(s,false));
            if(corridor.localPair)add(corridor.localTrack(s,true));
        }
    }
    return val(typed_memory_view(n,frames));
}

val fasteningFrames(int first,int count){
    if(!play.game.line || count<1 || count>96 || first<-1800 ||
        first>corridor.distance*corridor.seatsPerCell()/160.+1800 || corridor.tracks<1 || corridor.tracks>2)
        return val::null();
    return tieFrames(first,count,0.,corridor.seatsPerCell());
}

val sleeperFrames(int segment){
    if(!play.game.line || segment<-8 || segment>int(corridor.distance/160)+8 ||
       corridor.tracks<1 || corridor.tracks>2)return val::null();
    const int n=corridor.seatsPerCell();
    return tieFrames(segment*n,n,corridor.base-segment*160.,n,true);
}

val panelFrames(int segment){
    if(!play.game.line||!corridor.panels||segment<-8||segment>int(corridor.distance/160)+8)return val::null();
    return tieFrames(segment*32,32,corridor.base-segment*160.,32);
}

val world(std::string kind,int a,int b) {
    if(kind=="sleeper"){
        Model tie;
        if(a<0||a>int(Bed::DualGauge))return val::array();
        const auto bed=Bed(a);
        supportTie(tie,Frame{},bed);
        if(slab(bed))trackPanel(tie,Frame{},bed==Bed::FrameSlab);
        return mesh(tie);
    }
    if(kind=="fixture"&&a>=0&&a<int(Fixture::Total))return mesh(buildFixture(Fixture(a)));
    if(kind=="vessel")return mesh(buildVessel(a==1));
    if(kind=="harbour")return mesh(buildHarbour(a));
    if(kind=="span" && play.game.line && a>=0 && a*640.<corridor.distance){
        const double base=corridor.base;
        corridor.base=corridor.chainage(a*640.);
        auto part=buildCrossing(corridor,a);
        corridor.base=base;
        return mesh(part);
    }
    if (kind=="works" && (a==1||a==2) && b>=0 && b<=6) return mesh(buildSteelworks(a,b));
    if (kind=="clamp") return mesh(buildFastening(a==int(Bed::DualGauge)));
    if (kind=="route" && play.game.line && a>=-8 && a<=int(corridor.distance/160)+8){
        double base=corridor.base;
        corridor.base=a*160.;
        const bool shortSection=b==1&&!corridor.course.empty();
        auto part=buildCorridor(corridor,a,shortSection);
        corridor.base=base;
        return mesh(part,shortSection);
    }
    if (kind=="car") return mesh(buildRoadCar(a!=0));
    if (kind=="traveller") return mesh(buildTraveller(a!=0));
    if (kind=="station") return mesh(buildStation());
    if (kind=="land" && a>=-1 && a<=8) return mesh(buildLandscape(a));
    if (kind=="town" && a>=0 && a<2 && b>=0 && b<=3) return mesh(buildDistrict(a,b));
    if (kind=="line" && a>=0 && a<maxServices && b>=0 && b<lineSections)
        return mesh(buildServiceSection(a,b));
    return val::array();
}

// Slot zero is the prototype. One through three are the company's trains.
// Only structural changes rebuild meshes. Every frame streams the corresponding
// local matrices in assembly order, including animated steam linkages.
struct Assembly {
    // Several different interiors can share the same running gear.
    std::array<std::vector<Mechanism>,4> gear;
    auto& runningGear(const Spec& s,int car){
        if(s.maxPair() && (car==7 || car==8))return gear[int(car==7?Car::Tail:Car::Lead)];
        // The TR8012 and the 103 motor cars have their own axle radii
        // and rolling phases, different from their trailer bogies.
        bool different=s.helper(car) || ((s.ginga() || s.imperial()) && car==1) || (s.shitsugen() && car==2) || (s.kintaro() && car==1) || (s.railCargo() && !s.parcelMotor(car)) || (s.eastI() && car==2) || (s.yate70() && s.localMotor(car));
        return gear[different?3:int(roleOf(s,car))];
    }
    std::array<Seating,3> seats;
    bool steer=false;
    bool independent=false;
    std::vector<Frame> pivots;
    std::map<int,Seating> cabins;
    Seating& places(const Spec& s,int car){
        const auto role=roleOf(s,car);
        if(s.degoichi() && (car==3 || car==5))return cabins[2];
        if(s.swallow())return cabins[swallow::Plan{car}.source()];
        if(s.maxSet() || s.heritage() || s.seto() || s.fittedExpress() || s.eastI() || s.nanatsu() || s.sixDoor(car))return cabins[car];
        if(s.osaka400() && car==3)return cabins[car];
        if(s.series12())return cabins[takasakiShell(s,car)];
        if(suburbanGreen(s,car) || chuoToilet(s,car) || loopCarFour(s,car))return cabins[car];
        if(shonanBoxes(s,car) && role==Car::Coach)return cabins[1];
        if(offsetTrailer(s,car))return cabins[car];
        if(rowByCar(s) && role==Car::Coach)return cabins[cabinKey(s,car)];
        return seats[int(role)];
    }
    // Keep the transform at camera precision until the renderer has
    // subtracted the eye position on long, winding routes.
    std::vector<double> data;
    void frame(Frame f) {
        for (V a:{f.forward,f.left,f.up,f.origin}) {
            data.push_back(a.x); data.push_back(a.y); data.push_back(a.z);
            data.push_back(0);
        }
        data.back()=1;
    }
};
std::array<Assembly,maxServices+1> assemblies;

enum class Stage { Shuttle, Outing, Factory, Shop, Delivery };
Stage stageFor(const Corridor* line){
    if(!line)return Stage::Shuttle;
    if(!line->provingGround)return Stage::Outing;
    return line->outing?Stage::Delivery:Stage::Factory;
}
// Four lifting cells fit in the assembly hall. Keep the full ride
// specification for the first batch so these are the actual lead car
// and trailers, never a second driving end in place of car 3 or 4.
int visibleCars(const Spec& s,Stage stage){
    return stage==Stage::Delivery?std::min(4,s.cars):s.cars;
}
void setSeats(val& item,const Seating& seats){
    if(seats.empty())return;
    std::vector<float> layout;
    layout.reserve(seats.size()*4);
    for(auto& seat:seats){
        auto p=seat.position;
        for(double v:{p.x,p.y,p.z,seat.facing})layout.push_back(float(v));
    }
    item.set("seats",val(typed_memory_view(layout.size(),layout.data())).call<val>("slice"));
}
// The portrait stops ride on the cabin plan. Looking through partition
// walls by interpolating from one sleeper to the next is disorienting.
val sunriseStops(const Spec& s,int car){
    using enum seto::Kind;
    val rooms=val::array();
    const auto floorPlan=seto::plan(car);
    const auto look=[&](seto::Kind kind,int number,const char* title,V eye,double yaw,double pitch,V bulb){
        const auto room=std::find_if(floorPlan.begin(),floorPlan.end(),[&](auto& r){
            return r.kind==kind && r.number==number;
        });
        if(room==floorPlan.end())return;
        const double k=(room->side<0?-1.:1.)*(car==6?-1.:1.);
        const double x=(car==6?room->at-s.length(car):-room->at)-s.carOffset(car);
        auto point=[&](V p){
            return object({{"x",val(x+k*p.x)},{"side",val(-k*p.y*s.halfWidth()/1.65)},{"eye",val(p.z+room->floor)}});
        };
        auto stop=point(eye);
        // In a narrow berth, a fixed eye at the entrance sees only a
        // strip of wall when looking back. Supply the view from the
        // other end so the viewer can turn about the middle of the bed.
        V across{.584,.897,eye.z};
        if(kind==Lounge)across={.839,.407,1.489};
        if(kind==Deluxe)across={.714,.943,1.284};
        if(kind==Twin)across={0,-.366,1.211};
        if(kind==Nobi)across=number==13?V{2.031,-1.121,1.611}:V{0,.513,.806};
        stop.set("across",point(across));
        stop.set("car",car);
        stop.set("title",title);
        stop.set("yaw",yaw+(k<0?pi:0.));
        stop.set("tilt",pitch);
        stop.set("lamp",point(bulb));
        rooms.call<void>("push",stop);
    };
    switch(car){
        case 0:
            look(Single,21,"Upstairs",{-.864,.491,1.162},.575,-.302,{.58,.721,1.196});
            look(Single,3,"Downstairs",{-.821,.473,1.258},.486,-.434,{.521,.726,1.243});
            break;
        case 1:
            look(TwinBunk,1,"Bunk beds",{-.885,.531,1.192},.339,-.107,{.602,.789,1.131});
            break;
        case 2:
            look(Solo,1,"Solo",{-.876,.511,1.037},.372,-.296,{.603,.729,1.028});
            look(Solo,2,"Upper Solo",{-.832,.457,.833},.318,-.207,{.539,.745,.719});
            look(Lounge,0,"Mini lounge",{-.986,-.39,1.65},.812,-.456,{.07,.289,2.072});
            break;
        case 3:
            look(Deluxe,21,"Single Deluxe",{-.969,-.656,1.383},.861,-.422,{.694,.496,1.283});
            look(Twin,1,"Sunrise Twin",{0,1.323,1.328},-pi*.5,-.484,{.041,-.036,1.276});
            break;
        case 4:
            look(Nobi,13,"Nobi Nobi",{-.284,-1.29,1.711},.452,-.199,{.916,.513,2.036});
            look(Nobi,6,"Carpet berth",{0,-.723,.819},pi*.5,-.361,{.19,.677,.947});
            break;
        case 5:
            look(Single,13,"Single",{-.894,.497,1.539},.507,-.519,{.622,.749,1.119});
            break;
        case 6:
            look(TwinBunk,1,"Top bunk",{-.903,.536,2.113},.36,-.258,{.61,.689,2.053});
            break;
    }
    return rooms;
}
val recline(double fraction){
    Assembly train;
    for(auto f:reclinerFrames(fraction))train.frame(f);
    return val(typed_memory_view(train.data.size(),train.data.data())).call<val>("slice");
}
val turnSeats(double fraction){
    Assembly train;
    for(int row:{0,1})train.frame(turntable(row,fraction));
    return val(typed_memory_view(train.data.size(),train.data.data())).call<val>("slice");
}
val shellSeats(double fraction){
    Assembly train;
    for(bool premium:{true,false})
        for(auto f:hino::position(premium,fraction))train.frame(f);
    return val(typed_memory_view(train.data.size(),train.data.data())).call<val>("slice");
}
val comfort(double fraction){
    Assembly train;
    for(bool green:{true,false}){
        auto frames=comfortFrames(green,fraction);
        train.frame(frames[1]);
        train.frame(frames[2]);
    }
    return val(typed_memory_view(train.data.size(),train.data.data())).call<val>("slice");
}
val formation(const Spec& s,Assembly& train,Stage stage,bool scenicService=false){
    const bool shop=stage==Stage::Shop,oneWay=stage!=Stage::Shuttle,factory=stage==Stage::Factory || stage==Stage::Delivery;
    const int count=visibleCars(s,stage);
    const bool operate=shop && (s.hayabusa() || s.j21());
    auto cars=val::array();
    const auto step=s.mini()?mesh(platformStep(),true):val::undefined();
    const auto swivel=chuo(s) && count>3?mesh(rapidSeat(),true):val::undefined();
    struct Shell {val plain=val::undefined(),powered=val::undefined();};
    Shell boxes,benches;
    std::map<int,val> specials,maxSeats;
    std::map<jacobs::Stand,val> trucksByType;
    train.steer=s.articulated() && !factory;
    // Only the outdoor routes need independently turning conventional
    // bogies. The lift in the factory carries an entire underframe.
    train.independent=stage==Stage::Outing && !s.locomotive() && !train.steer;
    std::map<int,val> bogies;
    std::map<std::tuple<Part,double,WheelCentre>,val> wheelsets;
    for (int i=0;i<count;++i) {
        Car role=roleOf(s,i);
        const bool collector=collectorOn(s,i);
        const bool vDeck=hikariDeck(s,i);
        const bool dedicated=vDeck || buffetCar(s,i);
        const bool deckSeats=chuo(s) && suburbanGreen(s,i);
        const bool folding=s.series12() && i>0;
        const int source=s.swallow()?swallow::Plan{i}.source():i;
        if(source!=i){
            auto copy=val::global("Object").call<val>("assign",val::object(),cars[source]);
            copy.set("offset",s.carOffset(i));
            copy.set("insignia",mesh(swallow::numbers(i),true));
            cars.set(i,copy);
            continue;
        }
        if(s.degoichi() && (i==3 || i==5)){
            auto copy=val::global("Object").call<val>("assign",val::object(),cars[2]);
            copy.set("offset",s.carOffset(i));
            copy.set("insignia",mesh(vintage::numbers(i),true));
            if(shop)copy.set("vintage",i);
            cars.set(i,copy);
            continue;
        }
        if(folding && takasakiShell(s,i)!=i){
            auto copy=val::global("Object").call<val>("assign",val::object(),cars[takasakiShell(s,i)]);
            copy.set("insignia",mesh(takasakiNumbers(s,i),true));
            cars.set(i,copy);
            continue;
        }
        if(s.jnrLocal() && kokuden::copyOf(s,i)!=i){
            auto copy=val::global("Object").call<val>("assign",val::object(),cars[kokuden::copyOf(s,i)]);
            copy.set("offset",s.carOffset(i));
            cars.set(i,copy);
            continue;
        }
        if(s.railCargo() && parcel::copyOf(i)!=i){
            cars.set(i,cars[parcel::copyOf(i)]);
            continue;
        }
        const bool unique=s.maxSet() || (s.kintaro() && i==1) || s.railCargo() || (s.osaka400() && i==3) || s.jnrLocal() || folding || s.heritage() || s.eastI() || s.fittedExpress() || s.seto() || s.nanatsu() ||
                          loopCarFour(s,i) || dedicated || offsetTrailer(s,i) || suburbanGreen(s,i) || chuoToilet(s,i);
        if(dedicated && specials.contains(cabinKey(s,i))){
            cars.set(i,specials.at(cabinKey(s,i)));
            continue;
        }
        auto& [plain,powered]=shonanBoxes(s,i)?boxes:benches;
        auto& coach=collector?powered:plain;
        const bool sharedCoach=role==Car::Coach && !unique && s.cars>3;
        if(sharedCoach && !coach.isUndefined()){
            if(s.metroSet()){
                // The matching saloons share a shell and one set of
                // door and wheel buffers. Keep their actual car origins.
                auto copy=val::global("Object").call<val>("assign",val::object(),coach);
                copy.set("offset",s.carOffset(i));
                cars.set(i,copy);
            }else if(collector && !operate && ((citySet(s) && standbyArm(s,i)) || (s.hayabusa() && i==2) || (s.j21() && i==5))){
                // This coach has a different arm position from the other
                // powered cars. Keep its windows, axles and doors shared.
                auto extra=val::global("Object").call<val>("assign",val::object(),plain);
                extra.set("pantograph",mesh(coachArm(s,i),true));
                cars.set(i,extra);
            }else cars.set(i,coach);
            continue;
        }
        auto& gear=train.runningGear(s,i);
        gear=mechanism(s,role,i);
        auto moving=val::array();
        int index=0;
        for (auto& part:gear){
            // Reuse the JS object so the renderer can instance identical
            // wheelsets without sharing their moving frames. The two
            // crossheads have handed drop arms for the union links.
            if(part.kind==Part::Axle || part.kind==Part::Driver){
                const auto key=std::tuple{part.kind,part.radius,part.centre};
                if(!wheelsets.contains(key))wheelsets.emplace(key,mesh(part.mesh(),true));
                moving.set(index++,wheelsets.at(key));
            }else{
                auto piece=part.mesh();
                if(shop && (part.kind==Part::Piston || part.kind==Part::Valve))
                    pistonRings(piece,part);
                moving.set(index++,mesh(piece,true));
            }
        }
        auto& seats=train.places(s,i);
        const bool suite=granClass(s,i) && !factory;
        const bool fitted=s.maxSet() || folding || s.heritage() || s.fittedExpress() || s.nanatsu() || deckSeats || s.tsubame() || s.mini() || s.set500() || s.comfortSeries() || s.kamome() ||
                          (s.hayabusa() && !granClass(s,i));
        const bool chairs=!shop && !s.eastI() && !s.seto() && !s.commuter() && !hasDecks(s,role,i) && !granClass(s,i) && !fitted;
        // Only lift the skirt for the front bogie in the inspection view.
        const bool splitTrucks=!train.independent && (factory || s.sonic() || s.azusa() || (shop && !train.steer && !i && s.bogieInset()>3.2 && !s.steam()));
        Model trucks,arm,cover;
        // Intermediate cars share the entire saloon, bogies and doors.
        // A detachable roof assembly avoids rebuilding those buffers just
        // to change the two cars that collect power on a long train.
        Doors doors;
        FoldingDoors leaves;
        Model sash;
        auto body=buildCar(s,role,{.animatedWiper=!shop,.seats=shop&&!suite&&!fitted&&!s.eastI()&&!s.jnrLocal()&&!s.metroSet()&&!s.kihaPair()?nullptr:&seats,
                                    .separateChairs=chairs||suite||fitted,
                                    .trucks=splitTrucks?&trucks:nullptr,.collector=!operate && (sharedCoach || collector),
                                    .oneWay=oneWay,.doors=&doors,.movingHandle=true,
                                    .pantograph=sharedCoach || (shop && s.kintaro() && i<2) || ((s.maxSet() || firstHikari(s) || s.k47() || ls01(s) || s.seto() || s.fittedExpress() || s.eastI() || s.jnrLocal()) && collector)?&arm:nullptr,
                                    .carIndex=i,.separatePanels=true,.animateJunior=shop,
                                    .cylinderCover=shop && (s.steam() || s.aichi()) && !i?&cover:nullptr,
                                    .folds=folding || s.lse()?&leaves:nullptr,.sash=shop && folding?&sash:nullptr,
                                    .separateInterior=shop && (s.maxSet() || s.heritage() || s.jnrLocal() || s.kansai() || s.gse() || s.spacia() || s.shiki() || s.mizukaze() || s.nanatsu()),
                                    .steerTrucks=train.steer || train.independent,.separateFreight=s.railCargo() || s.hauledGoods(),
                                    .scenicService=scenicService});
        if(train.steer)for(int j=0;j<int(gear.size())/2;j++){
            const auto type=jacobs::truck(s,i,j);
            if(!trucksByType.contains(type))trucksByType.emplace(type,mesh(jacobs::chassis(type),true));
            moving.set(index++,trucksByType.at(type));
        }
        const int doorPart=index;
        if(s.lse()){
            for(int j=0;j<2;j++)moving.set(index++,mesh(leaves[j],true));
        }else for(int j=0;j<doorGroups(s,role,i);j++)moving.set(index++,mesh(doors[j],true));
        if(folding)for(const auto& part:leaves)moving.set(index++,mesh(part,true));
        if(s.mini())moving.set(index++,step);
        if(buffetCar(s,i))moving.set(index++,mesh(buffetPointer(),true));
        const int juniorFirst=index;
        if(shop && juniorCar(s,i))
            for(int j=0;j<juniorParts;j++)moving.set(index++,mesh(juniorPart(j),true));
        if (drivingCab(s,role,oneWay)){
            for(int j=0;j<controllerCount(s,role);j++)
                moving.set(index++,mesh(masterHandle(s,j),true));
            moving.set(index++,mesh(buildPointer(s),true));
        }
        auto item=object({{"body",mesh(body,true)},{"parts",moving},
                          {"chairs",val(chairs)},{"width",val(s.halfWidth()/1.65)}});
        if(s.articulated() || s.helper(i))item.set("doorPart",doorPart);
        if(folding){
            const auto plan=takasakiPlan(s,i);
            auto entries=val::array();
            for(int j:{0,1})entries.set(j,-plan.gate(j));
            item.set("folding",entries);
            item.set("insignia",mesh(takasakiNumbers(s,i),true));
            if(shop){
                item.set("sash",mesh(sash,true));
                item.set("rows",plan.bays);
                item.set("start",plan.window(0));
                item.set("pitch",plan.pitch);
            }
        }
        if(!cover.meshes.empty()){
            item.set("jacket",mesh(cover,true));
            if(s.aichi()){
                item.set("cylinder",aichi::engine.x);
                item.set("stroke",int(std::round(1000.*aichi::stroke)));
                item.set("diesel",object({{"block",mesh(aichi::block(),true)},{"shaft",mesh(aichi::shaft(),true)},
                    {"piston",mesh(aichi::piston(),true)},{"link",mesh(aichi::link(),true)},
                    {"fan",mesh(aichi::fanBlades(),true)},{"fanX",val(-aichi::fan)}}));
            }else{
                item.set("cylinder",chestCenter);
                item.set("stroke",int(std::round(1000.*steamLayout(s.series).stroke)));
            }
        }
        if(!body.lamps.empty()){
            std::vector<float> lamps;
            lamps.reserve(body.lamps.size()*7);
            for(const auto& lamp:body.lamps){
                auto p=lamp.center,n=lamp.normal;
                for(double v:{p.x,p.y,p.z,lamp.radius,n.x,n.y,n.z})lamps.push_back(float(v));
            }
            item.set("lamps",val(typed_memory_view(lamps.size(),lamps.data())).call<val>("slice"));
        }
        if(!s.locomotive() || ((s.nanatsu() || s.heritage()) && i)){
            auto openings=val::array();
            const int gates=pairedDoors(s,i)?localEntries(s,i):doorGroups(s,role,i);
            for(int j=0;j<gates;j++)openings.set(j,entryCenter(s,role,j,i));
            item.set(s.lse()?"folding":pairedDoors(s,i)?"entries":"singleDoors",openings);
            item.set("upperWindows",hasDecks(s,role,i) || s.series==Series::Sunrise);
            if(deckSeats){
                item.set("swivel",swivel);
                item.set("pivot",rapidPivot*s.halfWidth()/1.65);
                item.set("deckRows",10);
                item.set("style",0);
            }
            if(vDeck || ((s.fittedExpress() || s.nanatsu() || role!=Car::Coach) && aftOnly(s,i)))item.set("aftOnly",true);
            if(diningCar(s,i))item.set("restaurant",true);
            if(buffetCar(s,i))item.set("buffet",true);
            if(shop && juniorCar(s,i)){
                const V eye=juniorEye(s);
                item.set("junior",object({{"x",val(eye.x-s.carOffset(i))},{"y",val(eye.y)},{"z",val(eye.z)},
                                          {"first",val(juniorFirst)}}));
            }
        }
        if(s.paleo()){
            item.set("span",s.length(i));
            item.set("offset",s.carOffset(i));
        }
        if(s.heritage()){
            item.set("span",s.length(i));
            item.set("offset",s.carOffset(i));
            if(i && !s.helper(i) && doorGroups(s,role,i)==1 && entryCenter(s,role,0,i)<-10)item.set("aftOnly",true);
            if(shop && s.yamaguchi() && i==s.cars-1)item.set("balcony",mesh(yama::deckDoor(),true));
            if(s.umekoji() && i){
                item.set("swing",true);
                if(shop){
                    item.set("museum",i);
                    if(i==2){
                        auto chairs=val::array();
                        for(int k:{-1,1})chairs.set(k>0?1:0,object({
                            {"side",val(k)},{"axis",val(kyoto::pivot(k))},{"level",val(kyoto::bench)},
                            {"seat",mesh(kyoto::tipSeat(k),true)}
                        }));
                        item.set("tipSeats",chairs);
                    }
                }
            }
            if(s.swallow() && i){
                item.set("insignia",mesh(swallow::numbers(i),true));
                if(i!=9)item.set("swing",true);
                if(role==Car::Tail){
                    item.set("doorPart",doorPart);
                    if(shop){
                        item.set("salon",true);
                        item.set("balcony",mesh(swallow::deckDoor(),true));
                    }
                }
            }
            if(shop && i && s.hitoyoshi())item.set("hitoyoshi",i);
            if(shop && i && s.ginga())item.set("ginga",i);
            if(s.imperial() && i){
                item.set("doorPart",doorPart);
                item.set("swing",true);
                if(shop)item.set("imperial",i);
            }
            if(s.vintageCoaches() && i){
                item.set("swing",true);
                if(s.degoichi())item.set("insignia",mesh(vintage::numbers(i),true));
                if(shop){
                    if(s.parcels(i)){
                        auto boxes=val::array();
                        for(int j=0;j<3;j++)boxes.set(j,mesh(vintage::trunks(j),true));
                        item.set("parcels",object({{"cases",boxes},{"left",mesh(vintage::shutter(-1,-1),true)},
                            {"right",mesh(vintage::shutter(-1,1),true)},{"hatch",val(vintage::hatch)},{"width",val(vintage::panel)}}));
                    }
                    item.set("vintage",i);
                    item.set("start",vintage::first(s,i));
                    item.set("rows",vintage::count(s,i));
                    item.set("pitch",vintage::pitch);
                }
            }
            if(shop && i && s.shitsugen()){
                item.set("marsh",true);
                kushiro::Plan plan{i};
                if(!plan.crane()){
                    V p=plan.grill();
                    item.set("grill",object({{"x",val(p.x)},{"side",val(p.y)},{"height",val(p.z)}}));
                }
            }
            if(s.number35(i))item.set("coach35",s.number35(i));
        }
        if(s.nanatsu()){
            item.set("span",s.length(i));
            item.set("offset",s.carOffset(i));
            if(shop && i==1)item.set("piano",object({{"d",val(stars::keyboard)},{"side",val(-stars::center*stars::scale)},
                {"height",val(stars::keyHeight)},{"pitch",val(stars::keyPitch*stars::scale)}}));
            if(shop && i==3){
                auto beds=val::array();
                for(int side:{-1,1}){
                    const double d=stars::Plan{3}.bed(0)+side*stars::hingeHalf;
                    beds.set(side>0?1:0,object({{"d",val(d)},{"y",val(-stars::bedSide*stars::scale)},
                        {"z",val(stars::mattressHeight)},{"mesh",mesh(stars::bedding(side),true)}}));
                }
                item.set("beds",beds);
            }
        }
        if(s.mizukaze()){
            item.set("span",s.length(i));
            item.set("offset",s.carOffset(i));
            if(shop && i==9)item.set("balcony",mesh(mizu::balconyDoor(true),true));
        }
        if(s.shiki()){
            item.set("span",s.length(i));
            item.set("offset",s.carOffset(i));
            if(shop && i==4){
                item.set("piano",object({{"d",val(shiki::keyboard)},{"side",val(-shiki::center*shiki::scale)},
                    {"height",val(shiki::keyHeight)},{"pitch",val(shiki::pitch*shiki::scale)}}));
            }
        }
        if(s.seto()){
            item.set("offset",s.carOffset(i));
            if(shop)item.set("rooms",sunriseStops(s,i));
            if(i==0 || i==6)item.set("aftOnly",true);
        }
        if(shop && s.sixDoor(i)){
            auto centers=val::array();
            for(int j=0;j<localEntries(s,i)-1;j++)
                centers.set(j,-.5*(localEntry(s,role,j,i)+localEntry(s,role,j+1,i)));
            item.set("tipUp",object({{"centers",centers},{"hinge",val(kokuden::hinge)},
                {"z",val(kokuden::benchHeight)},{"pan",mesh(kokuden::cushion(),true)}}));
        }
        if(shop && i==kokuden::fanCar && kokuden::uncooled(s,i)){
            auto centers=val::array();
            for(int j=0;j<kokuden::count;j++)centers.set(j,-kokuden::fanCentre(j));
            item.set("fan",object({{"centers",centers},{"z",val(kokuden::fanHeight)},
                {"tilt",val(kokuden::fanTilt)},{"rotor",mesh(kokuden::rotor(),true)}}));
        }
        if(s.eastI() || s.jnrLocal() || s.metroSet() || s.kihaPair())item.set("offset",s.carOffset(i));
        if(factory || s.osakaLoop() || s.seto() || s.eastI() || s.jnrLocal() || s.metroSet() || s.kihaPair())item.set("span",s.length(i));
        if(factory){
            auto wheels=val::array();
            int n=0;
            for(const auto& part:gear)if(part.kind==Part::Axle || part.kind==Part::Driver)
                wheels.set(n++,part.x);
            item.set("wheels",wheels);
        }
        if((i==0 || s.helper(i)) && s.steam()){
            item.set("driverRadius",steamLayout(s.helper(i)?Series::C57:s.series).radius);
            // The works lifts whole assemblies, so it keeps its normal
            // chassis nodes. Elsewhere the motion shares one rigid rig.
            if(!factory){
                auto start=std::find_if(gear.begin(),gear.end(),[](const Mechanism& p){
                    return p.kind==Part::CouplingRod;
                });
                item.set("rods",object({{"start",val(int(start-gear.begin()))},{"end",val(int(gear.size()))}}));
            }
        }
        if(train.independent){
            auto pair=val::array();
            for(int j:{0,1}){
                auto t=passengerTruck(s,i,j);
                if(!bogies.contains(t.shape))bogies.emplace(t.shape,mesh(truckTemplate(s,i,t),true));
                pair.set(j,bogies.at(t.shape));
            }
            item.set("axles",int(gear.size()));
            item.set("bogies",pair);
        }else if(splitTrucks){
            item.set("axles",int(gear.size()));
            item.set("trucks",mesh(trucks,true));
        }
        setSeats(item,seats);
        if(s.maxSet()){
            item.set("span",s.length(i));
            item.set("offset",s.carOffset(i));
            const maxi::Plan p{s.e1(),s.maxIndex(i),s.maxPair() && i>=8};
            auto levels=val::array();
            int cursor=0;
            for(int floor=0;floor<3;floor++){
                int count=floor==0?p.lower():floor==1?p.upper():p.flat();
                if(!count)continue;
                int style=p.style(floor);
                if(!maxSeats.contains(style))maxSeats.emplace(style,mesh(maxi::chair(p,style),true));
                levels.set(floor,object({{"start",val(cursor)},{"count",val(count)},{"style",val(style)},
                                         {"rows",val(p.rows(floor))},{"chair",maxSeats.at(style)}}));
                cursor+=count;
            }
            item.set("maxFloors",levels);
            if(s.maxPair())item.set("maxUnit",i<8?1:2);
            if(shop && p.kiosk())item.set("kioskAt",p.fore()?p.frontRoom()*.5:p.length()-p.rearRoom()*.5);
            if(shop && p.cartLift())item.set("lift",object({{"sill",val(p.liftSill())},
                {"boarding",val(platform)},{"lower",val(lowerDeck)},{"upper",val(upperDeck)}}));
        }
        if(suite){
            auto pieces=val::array();
            int k=0;
            for(const auto& p:buildRecliner(s.hayabusa()))pieces.set(k++,mesh(p,true));
            item.set("recliner",pieces);
        }
        if(!i && s.category()==Group::Local){
            const auto board=headboard(s);
            double scale=s.halfWidth()/1.65;
            auto place=[&](V p,double width,double height,double slope=0.){
                return object({{"x",val(p.x)},{"y",val(p.y*scale)},{"z",val(p.z)},
                               {"slope",val(slope/scale)},
                               {"width",val(width*scale)},{"height",val(height)}});
            };
            item.set("sign",object({{"destination",place(board.center,board.width,board.height,board.slope)},
                                    {"number",place(board.run,board.runWidth,board.runHeight)}}));
        }
        if(!shop && !i && windscreen(s).reach>0.){
            auto wipe=windscreen(s);
            item.set("sweep",object({{"bottom",val(wipe.bottom)},{"top",val(wipe.top)},
                {"reach",val(wipe.reach*s.halfWidth()/1.65)},{"pair",val(wipe.pair)},
                {"parkRight",val(wipe.parkRight)},{"rake",val(wipe.rake)},
                {"upright",val(s.conventional())},{"tip",val(.051*s.halfWidth()/1.65)},
                {"offset",val(wipe.offset*s.halfWidth()/1.65)}}));
            auto poses=val::array();
            for(int k=0;k<=12;++k){
                Model wiper;
                buildWiper(wiper,s,k/6.-1.);
                poses.set(k,mesh(wiper,true));
            }
            item.set("wiper",poses);
        }
        if(sharedCoach){
            plain=item;
            if(!arm.meshes.empty()){
                powered=val::global("Object").call<val>("assign",val::object(),plain);
                powered.set("pantograph",mesh(arm,true));
            }else powered=plain;
            item=coach;
            // Car 2 on T1 and LS01 has the standby arm. Keep a single-arm
            // roof ready for the other motor cars, sharing the saloon.
            if((chuo(s) || ls01(s)) && i==1 && !arm.meshes.empty()){
                powered=val::global("Object").call<val>("assign",val::object(),plain);
                powered.set("pantograph",mesh(coachArm(s,ls01(s)?4:6),true));
            }
        }else if(!arm.meshes.empty())item.set("pantograph",mesh(arm,true));
        if(dedicated)specials.emplace(cabinKey(s,i),item);
        cars.set(i,item);
    }
    if(rowByCar(s)){
        // A roof collector does not change the underlying saloon.
        std::map<int,val> cabins;
        for(int i=1;i<count && i+1<s.cars;i++){
            if(hikariDeck(s,i) || buffetCar(s,i))continue;
            const auto key=cabinKey(s,i);
            if(!cabins.contains(key)){
                auto& places=train.places(s,i);
                auto cabin=val::object();
                bool fixed=shop && !s.tsubame() && !s.mini() && !s.set500() && !s.hayabusa() &&
                           !s.comfortSeries() && !s.kamome();
                cabin.set("windows",mesh(saloonPanels(s,i,fixed?nullptr:&places),true));
                if(!fixed)setSeats(cabin,places);
                cabins.emplace(key,cabin);
            }
            auto car=val::global("Object").call<val>("assign",val::object(),cars[i],cabins.at(key));
            if(!s.mini() && (aftOnly(s,i) || foreOnly(s,i))){
                // Keep the shared axles and the correct leaf. N1's
                // first class loads at the opposite end to J70's.
                const int gate=aftOnly(s,i)?1:0;
                const auto parts=car["parts"];
                const int axles=int(train.gear[int(Car::Coach)].size());
                auto moving=parts.call<val>("slice",0,axles);
                moving.set(axles,parts[axles+gate]);
                car.set("parts",moving);
                car.set("singleDoors",car["singleDoors"].call<val>("slice",gate,gate+1));
                if(gate)car.set("aftOnly",true);
            }
            cars.set(i,car);
        }
    }
    if(s.hayabusa() || s.comfortSeries()){
        // Keep the moving pan and back separate only in the shop.
        // Flights past the full train need just two fixed seats.
        auto parts=[&](bool green){
            if(s.hayabusa())return object({{"chair",mesh(hayabusaSeat(green),true)}});
            if(!shop && s.k47())return object({{"chair",mesh(fixed200Seat(green),true)}});
            if(!shop && s.j21())return object({{"chair",mesh(fixed300Seat(green),true)}});
            if(!shop && s.railStar())return object({{"chair",mesh(fixedRailStarChair(green),true)}});
            if(!shop)return object({{"chair",mesh(fixedComfortSeat(green,s.c37()),true)}});
            auto chair=s.k47()?seat200(green):s.j21()?seat300(green):s.railStar()?railStarChair(green):s.c37()?seat700(green):comfortSeat(green);
            auto motion=val::array();
            motion.set(0,mesh(chair[1],true));
            motion.set(1,mesh(chair[2],true));
            return object({{"chair",mesh(chair[0],true)},{"comfort",motion}});
        };
        const auto first=parts(true),ordinary=parts(false);
        const auto cowling=s.j21()?mesh(j21roof::lip(s),true):val::undefined();
        for(int i=0;i<count;++i){
            auto car=cars[i];
            const auto layout=rowPlan(s,i);
            car.set("span",s.length(i));
            car.set("offset",s.carOffset(i));
            car.set("rows",layout.rows);
            car.set("pitch",layout.pitch);
            car.set("start",layout.start);
            if(s.j21()){
                if(i==4 || i==7 || i==10)car.set("insignia",cowling);
                if(shop && i==6)car.set("kiosk",mesh(kiosk300(),true));
            }
            if(s.c37() && shop && i==14)car.set("phone",mesh(booth700(),true));
            if(!layout.suite){
                const bool wide=layout.green || layout.paired;
                if(s.railStar() && i==7)car.set("fixedPlaces",16);
                val::global("Object").call<val>("assign",car,wide?first:ordinary);
                car.set("style",wide?0:1);
            }
        }
    }
    if(s.saphir()){
        const auto green=mesh(izu::chair(false),true);
        const auto premium=mesh(izu::chair(true),true);
        for(int i=0;i<count;i++){
            auto car=cars[i];
            const auto p=izu::plan(i);
            car.set("span",s.length(i));
            car.set("offset",s.carOffset(i));
            if(p.rows){
                car.set("chair",p.premium()?premium:green);
                car.set("start",p.first);
                car.set("pitch",p.pitch());
                car.set("rows",p.rows);
                car.set("style",p.premium()?0:1);
                if(shop && p.premium())car.set("ocean",true);
            }
            if(shop && p.rooms()){
                auto suites=val::array();
                for(int j=0;j<4;j++)suites.set(j,p.suite(j));
                car.set("suites",suites);
            }
        }
    }
    if(s.spacia()){
        const auto standard=mesh(spx::chair(false),true);
        const auto premium=mesh(spx::chair(true),true);
        for(int i=0;i<count;i++){
            auto car=cars[i];
            const auto p=spx::plan(i);
            car.set("span",s.length(i));
            car.set("offset",s.carOffset(i));
            if(p.rowsOnly()){
                car.set("start",p.first);
                car.set("rows",p.rows);
                car.set("pitch",p.pitch);
                car.set("style",p.premium()?0:1);
                car.set("chair",p.premium()?premium:standard);
            }
            if(shop && p.cab()){
                const double d=-entryCenter(s,roleOf(s,i),0,i);
                car.set("skylight",-s.carOffset(i)-d);
            }
        }
    }
    if(s.laview()){
        const auto seat=mesh(laview::chair(),true);
        for(int i=0;i<count;i++){
            auto car=cars[i];
            const auto p=laview::plan(i);
            car.set("span",s.length(i));
            car.set("offset",s.carOffset(i));
            car.set("start",p.first);
            car.set("rows",p.rows);
            car.set("pitch",laview::pitch);
            car.set("style",0);
            car.set("chair",seat);
            if(shop && p.cab()){
                const double glass=p.rear()?s.length(i)-laview::partition:laview::partition;
                car.set("partition",-s.carOffset(i)-glass);
            }
        }
    }
    if(s.skyliner()){
        const auto seat=mesh(ae::chair(),true);
        for(int i=0;i<count;i++){
            auto car=cars[i];
            const auto p=ae::plan(i);
            car.set("span",s.length(i));
            car.set("offset",s.carOffset(i));
            car.set("start",p.first);
            car.set("rows",p.rows);
            car.set("pitch",ae::pitch);
            car.set("style",0);
            car.set("chair",seat);
            if(shop && i==3)car.set("vending",val(-s.carOffset(i)-ae::service));
        }
    }
    if(s.sonic()){
        const auto standard=mesh(sonic::chair(false),true);
        const auto green=mesh(sonic::chair(true),true);
        for(int i=0;i<count;i++){
            auto car=cars[i];
            const sonic::Plan p{i};
            const auto r=p.ordinary();
            car.set("span",s.length(i));
            car.set("offset",s.carOffset(i));
            car.set("start",r.row(0));
            car.set("rows",r.rows);
            car.set("pitch",r.pitch());
            car.set("style",1);
            if(!i){
                auto groups=val::array();
                groups.set(0,object({{"start",val(0)},{"count",val(12)},{"style",val(0)},{"chair",green}}));
                groups.set(1,object({{"start",val(12)},{"count",val(28)},{"style",val(1)},{"chair",standard}}));
                car.set("seatGroups",groups);
                car.set("greenStart",sonic::premium.row(0));
                car.set("greenPitch",sonic::premium.pitch());
                car.set("partition",-sonic::partition);
            }else car.set("chair",standard);
        }
    }
    if(s.azusa()){
        const auto standard=mesh(azusa::chair(false),true);
        const auto green=mesh(azusa::chair(true),true);
        for(int i=0;i<count;i++){
            auto car=cars[i];
            const azusa::Plan p{i};
            car.set("span",s.length(i));
            car.set("offset",s.carOffset(i));
            car.set("start",p.row(0));
            car.set("rows",p.rows());
            car.set("pitch",p.pitch());
            car.set("style",p.green()?0:1);
            car.set("chair",p.green()?green:standard);
            car.set("number",p.number());
        }
    }
    if(s.narita()){
        const auto standard=mesh(narita::chair(false),true);
        const auto green=mesh(narita::chair(true),true);
        for(int i=0;i<count;i++){
            auto car=cars[i];
            const auto p=narita::plan(i);
            car.set("span",s.length(i));
            car.set("offset",s.carOffset(i));
            car.set("start",p.first);
            car.set("rows",p.rows);
            car.set("pitch",p.pitch());
            car.set("style",p.green()?0:1);
            car.set("chair",p.green()?green:standard);
            if(shop && !i)car.set("luggage",object({
                {"x",val(-narita::frontBag(p))},{"y",val(1.113*s.halfWidth()/1.65)},
                {"shelf",val(narita::bagFloor)},{"floor",val(narita::floor)}}));
        }
    }
    if(s.hinotori()){
        auto seat=[&](bool premium){
            const auto parts=hino::chair(premium);
            if(!shop)return object({{"chair",mesh(hino::upright(parts,premium),true)}});
            auto panels=val::array();
            for(int i=0;i<3;i++)panels.set(i,mesh(parts[i+1],true));
            return object({{"chair",mesh(parts[0],true)},{"comfort",panels}});
        };
        const auto premium=seat(true),regular=seat(false);
        for(int i=0;i<count;i++){
            auto car=cars[i];
            const auto p=hino::plan(i);
            val::global("Object").call<val>("assign",car,p.premium()?premium:regular);
            car.set("span",s.length(i));
            car.set("offset",s.carOffset(i));
            car.set("start",p.first);
            car.set("rows",p.rows);
            car.set("pitch",p.pitch());
            car.set("style",p.premium()?0:1);
        }
    }
    if(s.shima()){
        auto seats=mesh(shima::chair(),true);
        for(int i=0;i<count;i++){
            auto car=cars[i];
            const auto p=shima::plan(i);
            car.set("span",s.length(i));
            car.set("offset",s.carOffset(i));
            if(p.rows){
                car.set("chair",seats);
                car.set("start",p.first);
                car.set("rows",p.rows);
                car.set("pitch",shima::pitch);
                car.set("style",0);
            }
        }
    }
    if(s.lse()){
        auto seats=mesh(lse::chair(),true);
        for(int i=0;i<count;i++){
            auto car=cars[i];
            const auto p=lse::plan(i);
            car.set("span",s.length(i));
            car.set("offset",s.carOffset(i));
            car.set("chair",seats);
            car.set("start",p.first);
            car.set("rows",p.rows);
            car.set("pitch",lse::pitch);
            car.set("style",0);
            if(shop && p.end())car.set("gallery",lse::gallery);
        }
    }
    if(s.vse()){
        auto seats=mesh(vse::chair(),true);
        for(int i=0;i<count;i++){
            auto car=cars[i];
            const auto p=vse::plan(i);
            car.set("span",s.length(i));
            car.set("offset",s.carOffset(i));
            car.set("chair",seats);
            car.set("start",p.first);
            car.set("rows",p.rows);
            car.set("pitch",vse::pitch);
            car.set("style",0);
            if(shop && p.end())car.set("gallery",vse::gallery);
        }
    }
    if(s.gse()){
        auto seats=mesh(odakyu::chair(),true);
        auto parts=val::array();
        if(shop){
            int n=0;
            for(auto& part:odakyu::ladder())parts.set(n++,mesh(part,true));
        }
        for(int i=0;i<count;i++){
            auto car=cars[i];
            const auto p=odakyu::plan(i);
            car.set("span",s.length(i));
            car.set("offset",s.carOffset(i));
            car.set("chair",seats);
            car.set("style",0);
            car.set("rows",p.rows);
            car.set("start",p.first);
            car.set("pitch",odakyu::pitch);
            if(shop && p.end()){
                const auto at=odakyu::hinge;
                car.set("ladder",object({{"parts",parts},{"x",val(at.x)},{"y",val(at.y)},{"z",val(at.z)},
                    {"extension",val(odakyu::extension)},{"drop",val(odakyu::drop)}}));
                car.set("gallery",odakyu::observation);
            }
        }
    }
    if(s.kansai()){
        // Two templates for the whole train. The cabin anchor list keeps
        // each wheelchair opening and single seat in its actual location.
        std::map<int,val> classes;
        for(int i=0;i<count;i++){
            auto car=cars[i];
            const auto p=kansai::plan(i);
            const int style=p.super()?1:0;
            if(!classes.contains(style)){
                auto layout=object({{"chair",mesh(kansai::chair(p.super()),true)},{"style",val(style)}});
                if(shop){
                    layout.set("lid",mesh(kansai::lid(p.super()),true));
                    layout.set("hinge",kansai::hinge);
                    layout.set("hingeHeight",kansai::hingeHeight);
                }
                classes.emplace(style,layout);
            }
            val::global("Object").call<val>("assign",car,classes.at(style));
            car.set("span",s.length(i));
            car.set("offset",s.carOffset(i));
            car.set("rows",p.rows);
            car.set("start",p.start);
            car.set("pitch",p.pitch());
        }
    }
    if(s.set500() || s.kamome()){
        std::map<int,val> colours;
        for(int i=0;i<count;i++){
            auto car=cars[i];
            const auto layout=rowPlan(s,i);
            car.set("span",s.length(i));
            car.set("offset",s.carOffset(i));
            const int style=s.kamome()?std::min(i,3):style500(s,i);
            if(!colours.contains(style))colours.emplace(style,mesh(s.kamome()?kamomeSeat(style):chair500(style),true));
            car.set("chair",colours.at(style));
            car.set("style",style);
            car.set("rows",layout.rows);
            car.set("start",layout.start);
            car.set("pitch",layout.pitch);
            if(s.kodama() && i==6)car.set("pantograph",mesh(coachArm(s,i),true));
            if(s.kamome() && i>1 && i<s.cars-1){
                // Keep the bogies shared. Only the two platform doors
                // need to move to clear the equipment rooms in Y1.
                const int axles=int(train.gear[int(Car::Coach)].size());
                auto parts=car["parts"].call<val>("slice");
                auto openings=val::array();
                for(int j=0;j<2;++j){
                    const double x=entryCenter(s,Car::Coach,j,i);
                    openings.set(j,x);
                    if(x!=entryCenter(s,Car::Coach,j,1))
                        parts.set(axles+j,mesh(saloonDoor(s,i,j),true));
                }
                car.set("parts",parts);
                car.set("singleDoors",openings);
            }
        }
    }
    if(s.mini()){
        auto green=mesh(s.l3()?tsubasaChair(0):miniChair(s.series,true),true);
        auto ordinary=mesh(s.l3()?tsubasaChair(1):miniChair(s.series,false),true);
        auto open=s.l3()?mesh(tsubasaChair(5),true):ordinary;
        // All five trailers share the same running gear and shell.
        // Only the leaf moves when a larger washroom shifts the door.
        std::map<double,val> groups{{gateOffset(s,1),cars[1]["parts"]}};
        for(int i=0;i<count;i++){
            auto car=cars[i];
            const auto layout=rowPlan(s,i);
            car.set("chair",i>=5?open:i?ordinary:green);
            if(s.l3()){
                car.set("span",s.length(i));
                car.set("offset",s.carOffset(i));
                car.set("style",!i?0:i<5?1:2);
            }
            car.set("step",true);
            car.set("rows",layout.rows);
            car.set("places",layout.places());
            car.set("start",layout.start);
            car.set("pitch",layout.pitch);
            if(i>1 && i<s.cars-1){
                const auto key=gateOffset(s,i);
                if(!groups.contains(key)){
                    auto group=car["parts"].call<val>("slice",0,4);
                    group.set(4,mesh(saloonDoor(s,i,0),true));
                    group.set(5,step);
                    groups.emplace(key,group);
                }
                car.set("parts",groups.at(key));
                auto opening=val::array();
                opening.set(0,entryCenter(s,Car::Coach,0,i));
                car.set("singleDoors",opening);
                if(collectorOn(s,i))car.set("pantograph",mesh(coachArm(s,i),true));
            }
        }
    }
    if(s.tsubame()){
        for(int i=0;i<count;++i){
            auto car=cars[i];
            auto layout=rowPlan(s,i);
            car.set("swivel",mesh(tsubameSeat(i,layout.pitch),true));
            car.set("pivot",pairPivot);
            car.set("rows",layout.rows);
            if(i==4){
                // The second unit faces the other way and sits over the
                // opposite bogie. The four centre cars keep a shared body.
                car.set("pantograph",mesh(coachArm(s,i),true));
            }
        }
    }
    if(hasTestPanels(s)){
        // Give each car its own test panels while retaining the same
        // shell, running gear, doors and seat buffers as the shared coach.
        std::map<TrialPanel,val> panels;
        for(int i=1;i<count && i+1<s.cars;i++){
            const auto key=trialPanel(s,i);
            if(!panels.contains(key))panels.emplace(key,mesh(trialPanels(s,key),true));
            auto car=val::global("Object").call<val>("assign",val::object(),cars[i]);
            car.set("windows",panels.at(key));
            cars.set(i,car);
        }
    }
    if(operate && s.j21()){
        const auto base=mesh(j21roof::well(s),true);
        auto links=val::array();
        int part=0;
        for(const auto& link:j21roof::links())links.set(part++,mesh(link,true));
        for(int i:{5,8,11}){
            auto car=cars[i];
            car.set("collectorD",j21roof::position);
            if(i==8)car.set("pantograph",mesh(coachArm(s,i),true));
            else{
                car.set("pantograph",base);
                car.set("links",links);
                car.set("raised",i==11);
            }
        }
    }else if(operate){
        // In the shop both collectors have moving joints. Only upload
        // one set of links and one fairing for the pair.
        const auto base=mesh(ps208Base(s),true);
        auto links=val::array();
        int part=0;
        for(const auto& link:ps208Links())links.set(part++,mesh(link,true));
        for(int i:{2,6}){
            auto car=val::global("Object").call<val>("assign",val::object(),cars[i]);
            car.set("pantograph",base);
            car.set("links",links);
            car.set("raised",i==6);
            cars.set(i,car);
        }
    }
    if(s.railCargo()){
        // Only one box mesh is needed, even for a full sixteen-car
        // train. The shop can move each one without rebuilding a deck.
        const auto box=mesh(parcel::container(),true);
        for(int i=0;i<count;i++){
            auto placed=val::global("Object").call<val>("assign",val::object(),cars[i]);
            auto bays=val::array(),loads=val::array();
            for(int j=0;j<parcel::count(i);j++){
                bays.set(j,-parcel::bay(i,j));
                loads.set(j,box);
            }
            placed.set("cargo",loads);
            placed.set("bays",bays);
            placed.set("deck",parcel::deck);
            placed.set("cargoLength",parcel::length);
            placed.set("cargoWidth",parcel::width);
            placed.set("cargoHeight",parcel::height);
            if(s.parcelMotor(i))placed.set("collectorD",parcel::pan(i));
            placed.set("offset",s.carOffset(i));
            placed.set("span",s.length(i));
            cars.set(i,placed);
        }
    }
    if(s.kintaro()){
        auto links=val::array();
        if(shop){
            int n=0;
            for(const auto& part:kintaro::links())links.set(n++,mesh(part,true));
        }
        const auto box=s.annaka()?val::undefined():mesh(parcel::container(true),true);
        for(int i=0;i<count;i++){
            auto placed=val::global("Object").call<val>("assign",val::object(),cars[i]);
            if(i<2){
                if(shop){
                    placed.set("links",links);
                    placed.set("raised",i==1);
                }
                placed.set("collectorD",i?kintaro::unit-kintaro::collector:kintaro::collector);
            }else if(s.annaka())placed.set("insignia",mesh(taki::number(i),true));
            else{
                auto bays=val::array(),loads=val::array();
                for(int j:{0,1}){
                    bays.set(j,-koki::longBay(j));
                    loads.set(j,box);
                }
                placed.set("insignia",mesh(koki::number(i),true));
                placed.set("cargo",loads);
                placed.set("bays",bays);
                placed.set("deck",koki::deck);
                placed.set("cargoLength",parcel::length);
                placed.set("cargoWidth",parcel::width);
                placed.set("cargoHeight",parcel::height);
            }
            placed.set("offset",s.carOffset(i));
            placed.set("span",s.length(i));
            cars.set(i,placed);
        }
    }
    if(s.aichi()){
        for(int i=0;i<count;i++){
            auto placed=val::global("Object").call<val>("assign",val::object(),cars[i]);
            if(i)placed.set("insignia",mesh(oil::numbers(i),true));
            placed.set("offset",s.carOffset(i));
            placed.set("span",s.length(i));
            cars.set(i,placed);
        }
    }
    if(s.momotaro()){
        // Sixty boxes share three sets of vertices. A car holds its
        // own slot assignments and stencilled vehicle number.
        std::array<val,3> shells{mesh(koki::dryBox(0),true),mesh(koki::dryBox(1),true),mesh(koki::dryBox(2),true)};
        for(int i=0;i<count;i++){
            auto placed=val::global("Object").call<val>("assign",val::object(),cars[i]);
            if(i){
                auto bays=val::array(),loads=val::array();
                for(int j=0;j<5;j++){
                    bays.set(j,-koki::bay(j));
                    loads.set(j,shells[koki::color(i,j)]);
                }
                placed.set("insignia",mesh(koki::number(i),true));
                placed.set("cargo",loads);
                placed.set("bays",bays);
                placed.set("deck",koki::deck);
                placed.set("cargoLength",koki::boxLength);
                placed.set("cargoWidth",koki::boxWidth);
                placed.set("cargoHeight",koki::boxHeight);
            }else placed.set("collectorD",4.867);
            placed.set("offset",s.carOffset(i));
            placed.set("span",s.length(i));
            cars.set(i,placed);
        }
    }
    if(s.osakaLoop())for(int i=0;i<count;i++){
        // Bodies and door leaves repeat. The distance from the leading
        // coupler is individual to each car, including in the factory.
        auto placed=val::global("Object").call<val>("assign",val::object(),cars[i]);
        placed.set("offset",s.carOffset(i));
        cars.set(i,placed);
    }
    return cars;
}
val assemble(int slot) {
    if (!validSlot(slot)) return val::array();
    const auto* line=play.game.line;
    const bool scenic=line && slot>0 && adjacent[slot-1] && corridor.shortRide && !corridor.course.empty();
    return formation(spec(slot),assemblies[slot],stageFor(line),scenic);
}

void movingFrames(Assembly& train,const Spec& s,int i,const Motion& run,bool oneWay,bool shop,
                  Frame parent={},const Corridor* line=nullptr,bool reverse=false,bool otherTrack=false){
    const auto role=roleOf(s,i);
    const auto& gear=train.runningGear(s,i);
    if(train.independent){
        for(int j:{0,1}){
            const auto t=passengerTruck(s,i,j);
            auto pivot=steerTruck(s,i,t.x,run.position,parent,line,reverse,otherTrack);
            for(int k:{0,1})train.frame(jacobs::bearing(pivot,t.x,gear[2*j+k].pose(run.position)));
            // Turn the fittings at the rear cab. Wheelsets already
            // use their physical order relative to the leading end.
            if(t.reversed){
                pivot.forward=pivot.forward*-1.;
                pivot.left=pivot.left*-1.;
            }
            train.pivots.push_back(pivot);
        }
    }else if(train.steer){
        // Carry one frame per truck and rotate the two axles in that
        // frame. The shared truck belongs to the previous car only.
        std::array<Frame,2> pivots;
        const int pairs=int(gear.size())/2;
        for(int j=0;j<pairs;j++){
            const double x=jacobs::pivot(s,i,j);
            auto& pivot=pivots[j];
            pivot=shop?Frame{{x,0,0}}:jacobs::suspension(s,i,j,run.position,parent,line,reverse,otherTrack);
            for(int k=0;k<2;k++)
                train.frame(jacobs::bearing(pivot,x,gear[2*j+k].pose(run.position)));
        }
        for(int j=0;j<pairs;j++)train.frame(pivots[j]);
    }else for(const auto& part:gear)train.frame(part.pose(run.position));
    // VSE end doors can be inspected. In service passengers use 2 and 9.
    const double doors=s.vse() && role!=Car::Coach && !shop?0.:run.door;
    if(s.lse()){
        for(int j=0;j<2;j++)train.frame(foldingPose(s,i,j,doors));
    }else if(s.umekoji() && i){
        for(int j=0;j<doorGroups(s,role,i);j++)train.frame(kyoto::swing(s,i,j,doors));
    }else if((s.vintageCoaches() || s.imperial()) && i){
        for(int j=0;j<doorGroups(s,role,i);j++)train.frame(swallow::swing(s,i,doors,j));
    }else if(s.swallow() && i){
        if(doorGroups(s,role,i))train.frame(swallow::swing(s,i,doors));
    }else for(int j=0;j<doorGroups(s,role,i);j++)train.frame({doorPosition(s,doors,j,role,i)});
    if(s.series12() && i)for(int j=0;j<4;j++)train.frame(foldingPose(s,i,j,run.door));
    if(s.mini())train.frame({stepPosition(s,i,run.door)});
    if(buffetCar(s,i))train.frame(buffetSpeed(run.speed));
    if(shop && juniorCar(s,i))
        for(int j=0;j<juniorParts;j++)train.frame(juniorPose(s,j,run.speed*3.6));
    if (!drivingCab(s,role,oneWay)) return;
    for(int j=0;j<controllerCount(s,role);j++)train.frame(handleFrame(s,run,i!=0,j));
    V dial=pointerPosition(s,run.speed,i!=0);
    double sign=i?-1.:1.,angle=-speedAngle(run.speed,s);
    train.frame({dial,{sign,0,0},{0,sign*std::cos(angle),std::sin(angle)},
                      {0,-sign*std::sin(angle),std::cos(angle)}});
}

// The shop can examine an unowned train while a real ride is parked.
// Never borrow an active slot, overwrite seat anchors or advance its clock.
struct Exhibit {
    Spec design;
    Assembly train;
};
std::optional<Exhibit> exhibit;
// Only the facing cars are needed in this display. Build them lazily,
// leaving the player's own route and the inspected train untouched.
val showJoining(){
    if(!exhibit || !canJoin(exhibit->design.series))return val::null();
    auto cars=val::array();
    int n=0;
    for(auto end:joiningPair(exhibit->design.series)){
        auto s=ridePreset(end.id);
        auto c=buildJoiningCar(end);
        cars.set(n++,object({{"surfaces",palette(s)},{"code",val(s.type().code)},
            {"body",mesh(c.body,true)},{"left",mesh(c.leaves[0],true)},{"right",mesh(c.leaves[1],true)},
            {"head",mesh(c.head,true)},{"wheel",mesh(c.wheel,true)},{"span",val(s.length())}}));
    }
    return object({{"cars",cars},{"seconds",val(joiningSeconds)}});
}
val joiningFrames(double t){
    if(!exhibit || !canJoin(exhibit->design.series) || !std::isfinite(t))return val::null();
    Assembly poses;
    poses.data.reserve(18*16+1);
    for(auto end:joiningPair(exhibit->design.series)){
        auto p=joiningPose(end,t);
        for(const auto& f:{p.tip,p.body,p.left,p.right,p.head})poses.frame(f);
        for(auto f:p.wheels)poses.frame(f);
    }
    poses.data.push_back(joiningGap(t));
    return val(typed_memory_view(poses.data.size(),poses.data.data())).call<val>("slice");
}

val dieselPose(double angle){
    if(!exhibit || !exhibit->design.aichi() || !std::isfinite(angle))return val::null();
    Assembly train;
    train.data.reserve(25*16);
    for(auto f:aichi::cycle(angle))train.frame(f);
    return val(typed_memory_view(train.data.size(),train.data.data())).call<val>("slice");
}

val roofPose(double fraction){
    if(!exhibit || !(exhibit->design.hayabusa() || exhibit->design.kintaro() || exhibit->design.j21()) || !std::isfinite(fraction))return val::null();
    Assembly train;
    for(int i:{2,6}){
        // The active shoe leaves the wire first. Both arms move
        // together in the middle so the selected one responds promptly.
        const double lift=((i==2?fraction:1.-fraction)-.093)/.907;
        if(exhibit->design.j21()){
            for(auto f:j21roof::pose(exhibit->design,lift))train.frame(f);
        }else if(exhibit->design.kintaro()){
            for(auto f:kintaro::pose(i==6,lift))train.frame(f);
        }else for(auto f:ps208Pose(exhibit->design,i,lift))train.frame(f);
    }
    return val(typed_memory_view(train.data.size(),train.data.data())).call<val>("slice");
}
val showModel(int series){
    exhibit.reset();
    if(!known(Series(series)))return val::null();
    auto& view=exhibit.emplace();
    auto& s=view.design;
    s=ridePreset(Series(series));
    Model rail;
    auto seat=[&](bool rear){
        // Store the absolute seat and the local angle to the speedometer.
        // Transform a rear driver's position around the last coupler.
        const auto eye=driverEye(s,rear,true);
        const auto dial=speedDial(s,rear)-eye;
        return object({{"x",val(rear?-s.trainLength()-eye.x:eye.x)},
                       {"y",val(rear?-eye.y:eye.y)},{"z",val(eye.z)},
                       {"yaw",val(std::atan2(dial.y,dial.x))},
                       {"pitch",val(std::atan2(dial.z,std::hypot(dial.x,dial.y)))}});
    };
    for(double y:{-.75,.75})railHead(rail,{{-s.trainLength()-65.,0,0}},{{65,0,0}},y);
    return object({{"cars",formation(s,view.train,Stage::Shop)},{"surfaces",palette(s)},
                   {"rail",mesh(rail)},{"clip",mesh(buildFastening())},{"spacing",val(tieSpacing)},
                   {"length",val(s.trainLength())},{"nose",val(s.nose())},{"rearNose",val(s.rearNose())},
                   {"body",val(s.length())},
                   {"inset",val(s.bogieInset())},
                   {"cab",seat(false)},{"rearCab",drivingCab(s,Car::Tail,true)?seat(true):val::null()}});
}
// Sweep through coast at the centre detent. Both the instrument faces and
// the mechanical parts use this test-bench input, independent of the ride.
double modelAcceleration(double kmh){
    if(!exhibit || !std::isfinite(kmh))return 0.;
    const double fraction=std::clamp(kmh/exhibit->design.speedKmh,0.,1.);
    return (fraction-.5)*2*(fraction<.5?1.28:1.08);
}
val modelPose(double distance,double door,double kmh){
    if(!exhibit || !std::isfinite(distance) || !std::isfinite(door) || !std::isfinite(kmh))return val::null();
    const auto& s=exhibit->design;
    auto& train=exhibit->train;
    train.data.clear();
    Motion run{.speed=std::clamp(kmh,0.,double(s.speedKmh))/3.6,.position=distance,.door=std::clamp(door,0.,1.)};
    run.acceleration=modelAcceleration(kmh);
    for(int i=0;i<s.cars;i++){
        train.frame({{-s.carOffset(i),0,0}});
        movingFrames(train,s,i,run,true,true);
    }
    return val(typed_memory_view(train.data.size(),train.data.data()));
}

bool sit(int car,int index){
    int slot=play.active+1;
    if(play.office || !validSlot(slot) || car<0 || car>=spec(slot).cars)return false;
    const auto& seats=assemblies[slot].places(spec(slot),car);
    if(index<0 || size_t(index)>=seats.size())return false;
    const auto& a=seats[index];
    return play.game.sit(car,index,a.position,a.facing);
}
val pose(int slot) {
    if (!validSlot(slot)) return val::null();
    const auto& s=spec(slot);
    const bool other=slot>0&&play.game.line;
    const auto run=other?nearby[slot-1].run:slot?play.company.displayMotion(slot-1):play.workshop().displayMotion();
    auto& train=assemblies[slot];
    auto& out=train.data;
    out.clear();
    train.pivots.clear();
    out.push_back(!play.office && play.active==slot-1?play.game.interiorCar():-1);
    out.push_back(run.position);
    out.push_back(run.speed);
    const bool back=other && nearby[slot-1].direction<0;
    const bool across=other && adjacent[slot-1];
    const bool paired=across && (corridor.openSpacing<12. || corridor.loop);
    const double offset=slot && !other?serviceOffset(slot-1):0.;
    const int count=visibleCars(s,stageFor(play.game.line));
    for (int i=0;i<count;++i) {
        auto f=carriage(run.position,i,s,offset,play.game.line,back,paired);
        if(across && !paired)f.origin=f.point({0,back?-12.:12.,0});
        train.frame(f);
        movingFrames(train,s,i,run,play.game.line!=nullptr,false,f,play.game.line,back,paired);
    }
    // Keep the existing car, wheel, door and cab matrix offsets stable.
    for(const auto& pivot:train.pivots)train.frame(pivot);
    return val(typed_memory_view(out.size(),out.data()));
}

val step(double dt,double forward,double side,bool power,bool brake,double dx,double dy) {
    if (!play.office && (dx || dy)) play.game.look(dx,dy);
    if(!play.office && play.game.view==View::Fly){
        play.game.fly(dt,forward,side,int(power)-int(brake));
        power=brake=false;
    }
    if(play.game.line){
        auto& j=play.game;
        if(holdBrake){brake=true;power=false;}
        if(brake || power || !j.run.automatic || !j.onboard)timeScale=1;
        // Walk and fly in real time even at 96x. Extra steps only advance
        // the train. Manual intervention immediately restores normal time.
        j.tick(dt,{forward,side,power,brake});
        for(int i=1;i<timeScale && j.run.automatic;++i)j.tick(dt,{});
        if(!j.run.automatic)timeScale=1;
        corridor.base=std::floor(j.run.position/160)*160.;
    }else play.tick(dt,{forward,side,power,brake});
    auto cam=play.camera();
    // Platform portrait for the opening screen, leaving space for the route panel.
    if (play.office && !play.company.count && play.survey<0) {
        auto f=play.game.car(0);
        cam={f.point({9,5.9,2.75}),f.point({-5.7,0,2.08}),48};
    }
    static double data[10];
    size_t i=0;
    for (V v:{cam.eye,cam.target}) {data[i++]=v.x;data[i++]=v.y;data[i++]=v.z;}
    data[i++]=cam.fov;
    data[i++]=cam.up.x;data[i++]=cam.up.y;data[i]=cam.up.z;
    return val(typed_memory_view(10,data));
}

val samples(double rate,bool horn) {
    static float buffer[2048];
    auto& j=play.game;
    for (auto& sample:buffer) sample=sound.sample(rate,j.run.speed,horn,j.train.series);
    return val(typed_memory_view(2048,buffer));
}

// A national dispatch temporarily borrows the 3D railway. Keep all Midori
// state, including the player's workshop, out of its save and motion paths.
bool beginRun(int series,int limit,int load,bool drive) {
    if(midori || !known(Series(series)) || limit<=0 || load<0)return false;
    const auto s=preset(Series(series));
    if(load>estimate(ridePreset(s.series)).capacity)return false;
    midori=play;
    play=Play{};
    play.explore();
    auto& j=play.game;
    j.train=s;
    j.train.speedKmh=std::min(limit,s.speedKmh);
    j.freightTonnes=s.freight()?load:0;
    j.onboard=true;
    j.change(drive?View::Driver:View::Seat);
    j.run.automatic=!drive;
    return true;
}
bool useRoute(val args){
    if(!midori)return false;
    auto& j=play.game;
    const double km=args["km"].as<double>();
    auto data=args["profile"];
    if(!std::isfinite(km)||km<1||km>900||data["length"].as<int>()!=int(std::ceil(km*1000./160))+1)return false;
    corridor=Corridor{};
    corridor.distance=km*1000.;
    corridor.cityRenderer=true;
    corridor.provingGround=!args["factory"].isUndefined()&&args["factory"].as<bool>();
    const bool delivery=corridor.provingGround && !args["delivery"].isUndefined() && args["delivery"].as<bool>();
    corridor.outing=!args["trip"].isUndefined() || delivery;
    // Use the same cab geometry, doors and consist as the shop. Keep
    // the ticket's speed cap, which may be below the design speed.
    const int limit=j.train.speedKmh;
    j.train=corridor.outing?ridePreset(j.train.series):preset(j.train.series);
    j.train.speedKmh=limit;
    if(corridor.outing)corridor.platformReach=platformReach(j.train);
    corridor.shortRide=corridor.outing&&!args["short"].isUndefined()&&args["short"].as<bool>();
    corridor.wetland=!args["wetland"].isUndefined()&&args["wetland"].as<bool>();
    corridor.returning=args["reverse"].as<bool>();
    corridor.boarding=j.train.door();
    corridor.tracks=args["tracks"].as<int>()==2?2:1;
    corridor.seed=args["seed"].as<int>();
    if(corridor.outing && !args["bends"].isUndefined()){
        const auto bends=args["bends"];
        if(bends["length"].as<int>()!=int(std::round(km*25))+1)return false;
        corridor.bends=emscripten::convertJSArrayToNumberVector<float>(bends);
        for(float angle:corridor.bends)if(!std::isfinite(angle)||std::abs(angle)>.5)return false;
    }
    if(!args["industry"].isUndefined())for(int i=0;i<2;++i)
        corridor.industry[i]=std::clamp(args["industry"][i].as<int>(),0,3);
    if(!args["works"].isUndefined())for(int i=0;i<2;++i)
        corridor.works[i]=std::clamp(args["works"][i].as<int>(),0,2);
    corridor.departure=std::clamp(args["start"].as<int>(),0,6);
    corridor.arrival=std::clamp(args["end"].as<int>(),0,6);
    auto course=args["course"];
    if(!course.isUndefined()){
        if(corridor.tracks==2&&!args["openSpacing"].isUndefined()){
            corridor.openSpacing=args["openSpacing"].as<double>();
            corridor.approachLength=args["approachLength"].as<double>();
            if(!(corridor.openSpacing>=4.4&&corridor.openSpacing<=12.&&
                 corridor.approachLength>=0.&&corridor.approachLength<=320.))return false;
        }
        const int count=course["length"].as<int>();
        if(count<2||count>128)return false;
        for(int i=0;i<count;++i){
            const auto k=course[i];
            const Tangent v{k[0].as<double>(),k[1].as<double>(),k[2].as<double>()};
            if(!std::isfinite(v.metres+v.angle+v.grade)||std::abs(v.grade)>.035||
                (i&&v.metres<=corridor.course.back().metres))return false;
            corridor.course.push_back(v);
        }
        corridor.localPair=!args["localPair"].isUndefined()&&args["localPair"].as<bool>();
        if(corridor.localPair&&(corridor.tracks!=2||corridor.openSpacing!=12.))return false;
        if(!args["loop"].isUndefined()){
            const int centre=args["loop"].as<int>();
            if(corridor.tracks!=1||centre%40||centre<320||centre>corridor.distance-320)return false;
            corridor.loop=centre;
        }
        auto station=args["through"];
        if(!station.isUndefined()){
            const int begin=station["begin"].as<int>(),end=station["end"].as<int>();
            const int roof=station["roof"].as<int>();
            if(corridor.tracks!=2||begin<160||end>corridor.distance-160||begin>=end||
               begin%8||end%8||roof<int(Canopy::Castle)||roof>int(Canopy::Temporary))return false;
            corridor.through=ThroughStation{begin,end,Canopy(roof)};
        }
        if(corridor.wetland){
            corridor.riverStart=args["riverStart"].as<double>();
            if(!args["marshHalt"].isUndefined()){
                const int centre=args["marshHalt"].as<int>();
                if(corridor.tracks!=1||centre%8||centre<corridor.riverStart+256||
                   centre>corridor.distance-160)return false;
                corridor.marshHalt=centre;
            }
        }
        if(args["origin"].isString()&&args["destination"].isString())
            corridor.halls={stationHall(args["origin"].as<std::string>()),
                            stationHall(args["destination"].as<std::string>())};
    }
    for(int i=0;i<data["length"].as<int>();++i){
        auto p=data[i];
        corridor.terrain.push_back({p[0].as<double>(),p[1].as<double>(),p[2].as<int>(),
            p[3].as<double>(),p[4].as<double>(),p["length"].as<int>()>5&&p[5].as<bool>()});
        if(!corridor.course.empty()){
            corridor.terrain.back().leftBank=Land(p[6].as<int>());
            corridor.terrain.back().rightBank=Land(p[7].as<int>());
            if(p["length"].as<int>()>8){
                const int wire=p[8].as<int>();
                if(wire<int(Contact::Truss)||wire>int(Contact::Open))return false;
                corridor.terrain.back().contact=Contact(wire);
            }
            if(p["length"].as<int>()>9){
                const int bed=p[9].as<int>();
                if(bed<int(Bed::Ballast)||bed>int(Bed::DualGauge))return false;
                corridor.terrain.back().bed=Bed(bed);
                if(slab(Bed(bed)))corridor.panels=true;
            }
            if(p["length"].as<int>()>10){
                auto& cell=corridor.terrain.back();
                const int x=p[10].as<int>();
                if((x!=56&&x!=104)||cell.structure||cell.contact==Contact::Express||
                   cell.leftBank!=Land::Grass||cell.rightBank!=Land::Grass||p["length"].as<int>()!=12)
                    return false;
                cell.crossing=x;
                cell.footpath=p[11].as<bool>();
            }
        }
    }
    corridor.prepare();
    j.line=&corridor;
    j.run.position=std::clamp(args["progress"].as<double>(),0.,.99999)*corridor.distance;
    if(j.run.position>0){
        j.run.door=0;j.run.open=false;
        const double stopRate=corridor.shortRide?(j.train.conventional()?1.82:2.5):1.45;
        j.run.speed=std::min(j.train.speedKmh/3.6,std::sqrt((corridor.distance-j.run.position)*stopRate));
        if(!args["resumeSpeed"].isUndefined())
            j.run.speed=std::clamp(args["resumeSpeed"].as<double>()/3.6,0.,j.run.speed);
    }else if(args["platform"].as<bool>()){
        j.run.automatic=false;j.onboard=false;j.change(View::Walk);
        j.foot={5.3,4.62,platform};
        j.yaw=-2.79;j.tilt=.04;
        if(corridor.provingGround){
            j.run.open=false;
            j.run.door=0;
            j.foot={4.76,5.88,platform};
            j.yaw=-2.697;j.tilt=-.076;
        }
    }
    if(!args["approach"].isUndefined()&&args["approach"].as<bool>()){
        if(!j.onboard||j.view!=View::Driver||
           !j.stop.begin(j.train,j.run,j.train.freight()?j.freightTonnes:0,&corridor))return false;
    }
    corridor.base=std::floor(j.run.position/160)*160.;
    return true;
}
void authority(double metres){
    if(play.game.line) corridor.authority=std::isfinite(metres)&&metres>=0?
        std::clamp(metres,play.game.run.position,corridor.distance):-1.;
}
bool lookout(double x,double y,double z,double yaw,double pitch,double fov){
    return midori && play.game.lookout({x,y,z},yaw,pitch,fov);
}
void endRun() {
    timeScale=1;holdBrake=false;corridor=Corridor{};
    if(midori){play=*midori;midori.reset();}
}
std::string save() {
    const auto& state=midori?*midori:play;
    return state.company.save(state.draft());
}
bool restore(std::string data) {
    return play.office && play.company.ticks==0 && !play.company.open && play.company.load(data,play.game.train);
}
// Portable backups go through the same accounting and design checks as
// startup. A preview never replaces the running company or its workshop.
val inspectCompany(std::string data,bool apply) {
    Play candidate;
    if(midori || !candidate.company.load(data,candidate.game.train))return val::null();
    auto& c=candidate.company;
    auto result=object({{"day",val(c.day())},{"cash",val(double(c.cash()))},
                        {"trains",val(c.count)},{"lines",val(c.open?1:0)}});
    if(apply){
        play=candidate;
        timeScale=1;
        ordering=false;
    }
    return result;
}
}

EMSCRIPTEN_BINDINGS(kaitrain2) {
    using emscripten::function;
    function("catalogue",&catalogue);
    function("beginRun",&beginRun);
    function("lookout",&lookout);
    function("endRun",&endRun);
    function("useRoute",&useRoute);
    function("authority",&authority);
    function("status",&status);
    function("command",&command);
    function("surfaces",&surfaces);
    function("roadside",&roadside);
    function("vergeFrames",&vergeFrames);
    function("routeTextures",&routeTextures);
    function("seaOrigin",&seaOrigin);
    function("fasteningFrames",&fasteningFrames);
    function("sleeperFrames",&sleeperFrames);
    function("panelFrames",&panelFrames);
    function("world",&world);
    function("assemble",&assemble);
    function("showModel",&showModel);
    function("showJoining",&showJoining);
    function("joiningFrames",&joiningFrames);
    function("modelAcceleration",&modelAcceleration);
    function("modelPose",&modelPose);
    function("recline",&recline);
    function("comfort",&comfort);
    function("shellSeats",&shellSeats);
    function("turnSeats",&turnSeats);
    function("dieselPose",&dieselPose);
    function("roofPose",&roofPose);
    function("pose",&pose);
    function("passing",&passing);
    function("sit",&sit);
    function("step",&step);
    function("samples",&samples);
    function("save",&save);
    function("restore",&restore);
    function("inspectCompany",&inspectCompany);
}
