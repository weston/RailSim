#pragma once
#include "Journey.h"
#include "Saloon.h"
#include <algorithm>
#include <map>
namespace rail {
enum Surface {
    Paint, Shell, Stripe, Glazing, Seal, Silver, Alloy, Iron, Rubber, Light, RedLight,
    Linen, Fabric, Carpet, Oak, Console, Display, Concrete, Gravel, Grass, Tile, Yellow, Rust,
    Roof, Zinc, Blue, Moss, Pine, Leaf, SunLeaf, Field, Water, Timber, Plaster, Shadow, Needles, Board, Body, Midori, Hinode, Panel, Paving, Crown, Meadow, Fixtures, Asphalt, Shade, Tea, Furrow,
    Lining, Headwall, Bank, StripLamp, PortalName, RailCrown, RailWeb, Sleeper, Roadbed,
    Siding, DustSteel, MillGlass, HotSteel, Hoist, Brick, MillSign,
    Enamel, BeamShadow, Cable, Pier, Catwalk, Highway, Beacon, DeckLamp,
    Resin, WebSteel, Cladding, Skylight, PlantGlass, PlantLight, Crane, Robot, Walkway,
    ShopSign, BayMark, Snow, Rime, Ice, River, Reed, DriftShade, Girder, Carmine,
    CabTurquoise, CabGreen, CabSlate, CabBlue, CabMist, Copper, Bronze, BoilerBlack, Hearth, FireDoor,
    MossFabric, VioletFabric, RedFabric, CherryWood, PersimmonWood, CamphorWood, Safflower,
    CharcoalWeave, PlumWeave, GoldWeave, RiverWeave, SafflowerWeave, CocoaWeave,
    LilacWeave, IndigoWeave, IvoryWeave, SandWeave,
    SnowflakeCarpet, DriftIceCarpet, StraitCarpet, Count
};
struct PBR { const char* name; unsigned rgb; float metal,rough,alpha=1,glow=0; const char* map=""; };
PBR material(Surface id,const Spec& spec);
inline constexpr Surface livery[]={Paint,Stripe,Body,Fabric};
struct Vertex {float x,y,z,nx,ny,nz,u,v;};
struct Mesh { std::vector<Vertex> vertices; std::vector<uint32_t> indices; };
// Active exterior lamps only. An emissive surface can also be a gauge,
// destination board or ceiling light, none of which face down the track.
struct Lamp {
    V center;
    double radius;
    V normal{1,0,0};
};
struct Model {
    std::map<Surface,Mesh> meshes;
    std::vector<Lamp> lamps;
    void triangle(Surface,V a,V b,V c);
    void quad(Surface,V a,V b,V c,V d);
    void decal(Surface,V a,V b,V c,V d,double u0,double v0,double u1,double v1);
    void smooth(Surface,V a,V b,V c,V d,V na,V nb,V nc,V nd);
    void box(Surface,V center,V size);
    void tube(Surface,V from,V to,double radius,int steps=10);
    void beam(Surface,V from,V to,double width,double depth);
    void mount(const Model& part,const Frame& axes);
    size_t triangles()const;
};
void upholster(Model&,Surface finish,V center,V half,V radius,bool fine=true);
enum class Car { Lead, Coach, Tail };
// Indexed in assembly order. Single controls are combined handles or a
// steam regulator. Two-control cabs have power first and brake second.
inline int controllerCount(const Spec& s,Car role){
    if(role==Car::Coach || (role==Car::Tail && (s.hauledGoods() || s.nanatsu())))return 0;
    if(s.twinLevers())return 2;
    if(s.powerDesk() || s.expressDesk())return 1;
    return (s.suburban() || s.metro() || (s.steam() && role==Car::Lead))?1:0;
}
inline Car roleOf(const Spec& s,int i){
    return i==0?Car::Lead:i==s.cars-1?Car::Tail:Car::Coach;
}
// Local space at the top of the cushion. Facing is measured from forward
// around the carriage up axis. Only ticketed passenger seats are reported.
struct SeatLocation { V position; double facing; };
using Seating=std::vector<SeatLocation>;
// The local shuttle needs a cab at both ends. On a through journey the
// locomotive leads in either direction. Use a brake deck or observation
// saloon in place of the return cab and its moving gauge.
inline bool drivingCab(const Spec& s,Car role,bool oneWay){
    if(s.hauledGoods() || s.nanatsu() || s.heritage())return role==Car::Lead;
    return role==Car::Lead || (role==Car::Tail && (!oneWay || !s.locomotive() || s.series==Series::M250));
}
// Paired leaves share two transforms on a commuter car. Single sliding
// panels move toward the saloon from one or both ends of the car.
// Up to nine independent passenger gates along the open museum cars.
using Doors=std::array<Model,9>;
using FoldingDoors=std::array<Model,4>;
inline bool hasDecks(const Spec& s,Car role,int car=1){
    if(suburbanGreen(s,car))return role==Car::Coach;
    if(grandHikariSet(s))return role==Car::Coach && hikariDeck(s,car);
    return s.maxSeries() || (s.splitLevel() && role==Car::Coach);
}
// The sleeper fits two levels under a conventional-line roof.
inline double shellHeight(const Spec& s,Car role,int car=1){
    if(s.umekoji() && role!=Car::Lead)return 4.6;
    if((s.vintageCoaches() || s.imperial() || s.swallow()) && role!=Car::Lead)return 3.802;
    if(s.hitoyoshi() && role!=Car::Lead)return 3.76;
    if(s.ginga() && role!=Car::Lead)return 3.65;
    if(s.nanatsu() && role!=Car::Lead)return 4.08;
    if(s.sonic())return 3.435;
    if(s.azusa())return 3.54;
    if(s.narita())return 3.655; // Raised lookout sits above the regular saloon roof.
    if(s.hinotori())return role==Car::Coach?3.74:s.roof();
    if(s.shima())return role==Car::Coach && car!=2?3.782:4.15;
    if(!hasDecks(s,role,car) || s.seto())return s.roof();
    return grandHikariSet(s)?4.49:std::max(4.35,s.roof());
}
inline int doorGroups(const Spec& s,Car role,int car=1){
    if(s.umekoji())return role==Car::Lead?1:9;
    if(s.imperial())return 1;
    if(s.vintageCoaches())return role==Car::Lead || s.parcels(car)?1:2;
    if(s.swallow())return role==Car::Coach && car==9?0:1;
    if(s.hitoyoshi())return 1;
    if(s.ginga())return role==Car::Coach && car==1?2:1;
    if(s.shitsugen())return role==Car::Coach && car!=1?2:1;
    if(s.yamaguchi())return role==Car::Coach && (s.number35(car)==2 || s.number35(car)==4)?2:1;
    if(s.nanatsu())return 1;
    // The observation cars and car 7 have no passenger gates. Two
    // moving leaves share one opening on the Komorebi lounge.
    if(s.mizukaze())return role==Car::Coach?1:0;
    if(s.shiki())return role!=Car::Coach || car==6?0:car==4?2:1;
    if(s.eastI())return 1;
    if(s.azusa())return role==Car::Lead?2:1;
    if(s.narita())return role==Car::Tail?1:2;
    if(s.seto() || s.fittedExpress())return 1;
    if(rowByCar(s))return aftOnly(s,car) || foreOnly(s,car)?1:2;
    if(s.locomotive())return role==Car::Lead?1:0;
    return hasDecks(s,role,car) || rearEntry(s,role==Car::Coach?0.:s.nose())?2:1;
}
inline int localEntries(const Spec& s,int car=1){return s.sixDoor(car)?6:suburbanGreen(s,car)?2:s.bodySeries()==Series::Ginza || s.osakaLoop()?3:4;}
// A positive distance from the cab end, before reversing the tail car.
inline double localEntry(const Spec& s,Car role,int i,int car=1){
    if(s.osaka400()){
        const double first=role==Car::Coach?2.344:-s.door();
        return first+(18.-2.*2.344)*(i/3.);
    }
    if(s.ginzaSet()){
        const double lead=role==Car::Coach?2.93:-s.door();
        return std::lerp(lead,s.length(role==Car::Coach?1:0)-2.93,.5*i);
    }
    if(s.sixDoor(car))return 1.75+3.2*i;
    if(s.jnrLocal()){
        if(!i && role!=Car::Coach)return -s.door();
        return s.length(role==Car::Coach?1:0)-2.61-4.76*(3-i);
    }
    if(s.osakaLoop()){
        const double first=role==Car::Coach?3.034:-s.door();
        return std::lerp(first,s.length(role==Car::Coach?1:0)-3.034,.5*i);
    }
    if(citySet(s)){
        if(i==0 && role!=Car::Coach)return -s.door();
        if(i==3 && role==Car::Coach && offsetTrailer(s,car))return 16.57;
        return 2.485+5.01*i;
    }
    double first=role==Car::Coach?1.6:-s.door();
    return std::lerp(first,s.length()-1.62,double(i)/(localEntries(s)-1));
}
// Door centres in the finished car, after turning the last cab around.
inline double entryCenter(const Spec& s,Car role,int i,int car=1){
    if(s.maxSet()){
        const maxi::Plan p{s.e1(),s.maxIndex(role==Car::Lead?0:role==Car::Tail?s.cars-1:car)};
        const double d=i?p.b()-1.15:p.a()+1.15;
        return p.end() && p.car?d-s.length():-d;
    }
    if(s.imperial() && car)return car==5?-18.831:car==3?-.91:-.669;
    if(s.vintageCoaches())return role==Car::Lead?s.door():i || s.parcels(car)?-18.831:-.669;
    if(s.umekoji()){
        if(role==Car::Lead)return s.door();
        // Each gate opens directly into a bay. The last one reaches
        // the guard's platform and the folding benches.
        return role==Car::Tail && i==8?-15.814:-(1.23+1.88*i);
    }
    if(s.swallow()){
        if(role==Car::Lead)return s.door();
        if(role==Car::Tail)return -.947;
        return car==1?-18.78:-.655;
    }
    if(s.hitoyoshi()){
        if(role==Car::Lead)return s.door();
        if(role==Car::Tail)return -2.194;
        return car==1?-17.443:-.98;
    }
    if(s.ginga()){
        if(role==Car::Lead)return s.door();
        if(role==Car::Tail)return -17.449;
        return car==1 && !i?-2.116:-17.934;
    }
    if(s.shitsugen()){
        if(role==Car::Lead)return s.door();
        if(role==Car::Tail)return -2.876;
        if(car==1)return -17.924;
        if(car==2)return i?-18.846:-1.875;
        return i?-18.68:-1.124;
    }
    if(s.yamaguchi()){
        if(role==Car::Lead)return s.door();
        if(s.helper(car) && role==Car::Coach)return preset(Series::C57).door();
        int n=role==Car::Tail?s.number35(s.cars-1):s.number35(car);
        if(s.tandem())return n==5?-1.189:n==3?-19.853:(!i?-19.881:-.919);
        if(n==5)return -19.611;
        if(n==3)return -.947;
        return i?-19.881:-.919;
    }
    if(s.kihaPair()){
        const double pocket=-s.length()-s.door();
        // The outer end includes 25 cm from the face to the coupler.
        return role==Car::Tail?(i?pocket:s.door()+.25):(i?pocket-.25:s.door());
    }
    if(s.nanatsu()){
        if(role==Car::Lead)return s.door();
        return role==Car::Tail?-1.007:aftOnly(s,car)?-18.963:-1.037;
    }
    if(s.mizukaze()){
        if(role!=Car::Coach)return role==Car::Lead?s.door():-s.length()-s.door();
        constexpr double centres[]={0.,1.028,19.326,18.525,17.273,17.91,19.145,19.326,1.028};
        return -centres[car>=1 && car<=8?car:1];
    }
    if(s.shiki()){
        if(role!=Car::Coach)return role==Car::Lead?s.door():-s.length()-s.door();
        return car==4?-8.42:aftOnly(s,car)?-19.612:-1.188;
    }
    if(s.saphir()){
        if(role==Car::Lead)return s.door();
        if(role==Car::Tail)return -2.543;
        constexpr double centres[]={0.,19.34,17.467,1.132,4.217,19.034,17.467};
        return -centres[car>=1 && car<=6?car:1];
    }
    if(s.spacia()){
        if(role==Car::Lead)return s.door();
        if(role==Car::Tail)return -2.284;
        return car==1?-3.528:car==4?-12.147:-16.991;
    }
    if(s.laview())return role==Car::Lead?s.door():-1.947;
    if(s.eastI()){
        // Use the crew hatch on car 1 and the full equipment hatch on 3.
        if(role==Car::Lead)return s.door();
        if(role==Car::Tail)return -1.547;
        return car==2?-13.24:car==1?-18.335:-18.625;
    }
    if(s.skyliner()){
        if(role==Car::Lead)return s.door();
        return car==3?-2.07:car==4?-4.327:-1.016;
    }
    if(s.sonic())return role==Car::Lead?s.door():-3.39;
    if(s.azusa()){
        if(role==Car::Lead)return i?-17.918:s.door();
        if(role==Car::Tail)return -s.length()-s.door();
        return car==5?-12.328:car==2 || car==4 || car==7?-16.759:-19.212;
    }
    if(s.narita()){
        if(role==Car::Tail)return -s.length()-s.door();
        if(role==Car::Lead)return i?-18.412:s.door();
        return i?-19.291:-.709;
    }
    if(s.hinotori()){
        if(role!=Car::Coach)return role==Car::Lead?s.door():-s.length()-s.door();
        return car==3?-3.614:car==5?-3.379:-2.946;
    }
    if(s.shima()){
        if(role!=Car::Coach)return role==Car::Lead?s.door():-s.length()-s.door();
        return car==1?-4.42:car==2?-1.28:car==3?-9.975:4.86-s.length(car);
    }
    if(s.lse()){
        if(role!=Car::Coach)return role==Car::Lead?s.door():-s.length()-s.door();
        return -lseGate(car);
    }
    if(s.vse()){
        if(role!=Car::Coach)return role==Car::Lead?s.door():-s.length()-s.door();
        if(car==2 || car==7)return car==2?-8.546:8.546-s.length(car);
        return car<5?-1.087:1.087-s.length(car);
    }
    if(s.gse()){
        if(role!=Car::Coach)return role==Car::Lead?s.door():-s.length()-s.door();
        if(car==3)return -6.731;
        const double x=car==1 || car==5?2.287:2.104;
        return car<3?-x:x-s.length(car);
    }
    if(s.kansai()){
        if(role!=Car::Coach)return role==Car::Lead?s.door():-s.length()-s.door();
        return car%2==0?1.321-s.length(car):-1.291;
    }
    if(s.seto()){
        if(role!=Car::Coach)return role==Car::Lead?s.door():-s.length()-s.door();
        return car==1?-1.913:car==2 || car==4?-3.762:-2.603;
    }
    if(suburbanGreen(s,car)){
        const double at=chuo(s)?rapidDoor:greenDoor;
        return i?at-s.length():-at;
    }
    if(buffetCar(s,car))return i?-buffetExit:-buffetDoor;
    if(aftOnly(s,car))i=1;
    const bool stairs=hasDecks(s,role,car);
    double depth=s.commuter()?localEntry(s,role,i,car):
                 i?s.length(role==Car::Coach?1:0)-(stairs?1.15:aftLanding(s,car)-rearDoorWidth/2):
                 role==Car::Coach?(stairs?1.15:1.6+gateOffset(s,car)):role==Car::Tail?s.rearNose()+1.6:-s.door();
    return role==Car::Tail?depth-s.length():-depth;
}
// Test equipment and glazing vary from car to car on a shared shell.
inline bool hasTestPanels(const Spec& s){
    return s.series==Series::E956 || (s.series==Series::Doctor && s.cars==7);
}
enum class TrialPanel { Standard, Close, Small, Meeting, Tall, Split, Wide,
                        Supply, ForwardDome, Survey, RearDome, Briefing };
TrialPanel trialPanel(const Spec& s,int carIndex);
Model trialPanels(const Spec&,TrialPanel);
// The single-deck seating layouts share the car body and bogies.
Model saloonPanels(const Spec&,int car,Seating* seats);
Model tsubasaChair(int car);
Model miniChair(Series,bool green);
void miniCabin(Model&,const Spec&,const RowPlan&,int car,Seating*,bool draw);
void buffetInterior(Model& m);
Model buffetPointer();
Frame buffetSpeed(double metresPerSecond);
void hikariInterior(Model&,const Spec&,int car,Seating* seats);
void loopWall(Model&,const Spec&,Car,int car,int side,Seating*,Doors*);
void cityBay(Model&,const Spec&,Car role,int car,int gap,int side,double nearEnd,double farEnd,Seating* seats);
void cityThreshold(Model&,const Spec&,double center,int side,double width);
void greenCoach(Model&,const Spec&,int car,Doors*,Seating*,bool separateChairs);
Model rapidSeat();
struct CarBuild {
    bool animatedWiper=false;
    Seating* seats=nullptr;
    bool separateChairs=false;
    Model* trucks=nullptr;
    bool collector=true;
    bool oneWay=false;
    Doors* doors=nullptr;
    bool movingHandle=false;
    Model* pantograph=nullptr;
    int carIndex=1;
    bool separatePanels=false;
    bool animateJunior=false;
    // The covers on joining ends share a local frame at either end,
    // X toward the nose tip. They turn independently of the rear body.
    Doors* noseDoors=nullptr;
    // The workshop can expose the bore of a steam engine by lifting
    // off the outer half of both jackets.
    Model* cylinderCover=nullptr;
    // Two leaves per doorway. Only the platform side opens.
    FoldingDoors* folds=nullptr;
    Model* sash=nullptr;
    bool separateInterior=false;
    bool steerTrucks=false;
    bool separateFreight=false;
    // Zero on a single Max, one or two for the two eight-car halves.
    int maxUnit=0;
    // A train on the neighbouring line of a short scenic ride.
    bool scenicService=false;
};
// The two coach variants share their seats and running gear. Equipment
// above freight cabs is part of those locomotives and uses its own mounts.
bool collectorOn(const Spec&,int car);
void roofEquipment(Model&,const Spec&,Car,double roof,bool collector,Model* separate=nullptr,int car=1);
Model coachArm(const Spec&,int car);
Model saloonDoor(const Spec&,int car,int group);
Model platformStep();
V stepPosition(const Spec&,int car,double open);
Model chair500(int style);
void saloon500(Model&,const Spec&,const RowPlan&,int car,Seating*,bool draw);
// The replica in car 8 is a separate toy. Its two handles and three
// readouts are at rest unless a child is trying it in the shop.
inline constexpr int juniorParts=6;
inline bool juniorCar(const Spec& s,int i){return s.kodama() && i==7;}
void juniorCab(Model&,const Spec&,bool animate);
Model juniorPart(int index);
Frame juniorPose(const Spec&,int index,double kmh);
V juniorEye(const Spec&);
Model buildCar(Spec,Car,CarBuild options={});
Model buildDoor(Spec spec);
void buildNose(Model& m, const Spec& spec, bool rear,bool animatedWiper=false);
void buildWiper(Model& m,const Spec& spec,double sweep);
void suburbanCab(Model&,const Spec&);
Model masterHandle(const Spec&,int index=0);
Frame handleFrame(const Spec&,const Motion&,bool rear,int index=0);
enum class WheelCentre { Disc, Plain, Spokes, MainSpokes, Box, MainBox };
Model buildAxle(WheelCentre centre=WheelCentre::Disc);
Model buildDrivers(WheelCentre centre,double radius,double crank);
Model buildCrossing(const Corridor& line,int sector);
void rigging(Model&,const Corridor& line,int segment);
void classicDesk(Model& m,const Spec& spec);
void vintageDesk(Model& m,const Spec& spec);
void bulletDesk(Model&,const Spec&,bool rear=false);
void roundSpeedometer(Model&,const Spec&,V center);
Model buildPointer(const Spec& s);
// Driver's instrument atlas, specified in pixels on the 1024 x 512 sheet.
void instrumentFace(Model&,V center,double radius,double u,double v,double pixels);
inline double deskRise(const Spec& s){
    if(s.loft())return s.cabRise()-.093;
    if(s.suburban() || s.metro())return -.177;
    if(s.powerDesk())return s.series==Series::M250?-.088:-.05;
    if(s.expressDesk())return s.cabRise()-(s.series==Series::Rapit?.185:s.azusa() || s.series==Series::E259?.035:.082);
    return s.cabRise()-(s.category()==Group::Local?.124:0.);
}
inline double meterOffset(const Spec& s){
    if(s.osakaLoop())return .864;
    if(s.suburban())return .592;
    if(s.metro())return .728;
    if(s.series==Series::JR205)return .747;
    if(s.loft())return .22;
    if(s.series==Series::WhiteSonic || s.azusa() || s.series==Series::E259 || s.series==Series::ShikiShima)return .385;
    if(s.series==Series::JNR103 || s.series==Series::KiHa40)return .797*1.65/s.halfWidth();
    // Keep the analogue dial below the driver's line of sight in portrait.
    if(s.conventional() && s.category()!=Group::Local && !s.steam())return .56*1.65/s.halfWidth();
    return s.series==Series::JNR201?.468:.22;
}
inline V speedDial(Spec s,bool rear=false){
    if(s.steam() && !rear)return {-s.nose()-.212,1.041,2.659};
    return {-(rear?s.rearNose():s.nose())+s.deskAdvance(rear)+.937,
            meterOffset(s)*s.halfWidth()/1.65,2.736+deskRise(s)};
}
// The physical dial stays with the vehicle even when a line limits speed.
inline bool linearSpeedometer(const Spec& s){return s.classic() || s.series==Series::Bullet100;}
inline int dialRange(const Spec& s){return linearSpeedometer(s)?300:s.type().speed>200?400:200;}
inline constexpr double scaleTravel=.54;
inline V scaleUp(){return {std::sin(.37),0,std::cos(.37)};}
inline V pointerPosition(const Spec& s,double mps,bool rear=false){
    auto p=speedDial(s,rear);
    if(linearSpeedometer(s)){
        double ratio=std::clamp(mps*3.6/dialRange(s),0.,1.);
        p.y+=scaleTravel*(.5-ratio)*s.halfWidth()/1.65;
    }
    return rear?V{-s.length()-p.x,-p.y,p.z}:p;
}
inline double speedAngle(double mps,const Spec& s){
    if(linearSpeedometer(s))return 0;
    const double ratio=mps*3.6/dialRange(s);
    return (124.-248.*(ratio>1?1.:ratio<0?0.:ratio))*pi/180.;
}
Model buildRoadCar(bool van);
Model buildTraveller(bool luggage);
void buildPlatform(Model&,double end,double offset,Surface sign,const Corridor* path=nullptr);
void buildPlatformCell(Model&,const Corridor&,int segment);
Model buildStation();
inline constexpr int lineSections=4;
Model buildServiceSection(int index,int section);
Model buildDistrict(int town,int level);
Model buildLandscape(int segment);
Model buildCorridor(const Corridor& path,int segment,bool instanceTies=false);
void buildLineEquipment(Model&,const Corridor&,int segment);
void buildRelayBay(Model&,const Frame&,const Frame&,const Frame&,int bay,int count);
void buildThroughStationBay(Model&,const Corridor&,double s);
void buildLocalLines(Model&,const Corridor&,int segment,bool instanceTies);
void parapet(Model&,const Corridor&,int side,double s,bool high);
void buildWayside(Model&,const Corridor&,int segment);
void buildCrossing(Model&,const Corridor&,int segment);
void buildOpenBridge(Model&,const Corridor&,int segment);
void buildTunnel(Model&,const Corridor&,int segment);
void buildWetland(Model&,const Corridor&,int segment);
void railHead(Model&,const Frame&,const Frame&,double y);
enum class Bed;
void concreteTie(Model&,const Frame&);
// With 65 mm crowns, the clear running gauges are 1435 and 1067 mm.
inline constexpr double innerRail=.75-(1.435-1.067);
void railSeats(Model&,const Frame&,bool dual=false);
void supportTie(Model&,const Frame&,Bed);
void trackPanel(Model&,const Frame&,bool openings);
void foundationStrip(Model&,const Frame&,const Frame&,Bed);
void formationDeck(Model&,const Corridor&,int segment);
Model buildFastening(bool dual=false);
Model buildSteelworks(int level,int assembly=0);
Model buildVessel(bool ferry);
Model buildHarbour(int style);
enum class Fixture { Factory, Bridge, Cradle, Ropes, Gate, Pedestal, Turret, Boom, Forearm,
                     Welder, Cart, Fork, Total };
Model buildFixture(Fixture part);
inline constexpr double tieSpacing=.64;
// Distance between axle centres. Fixed and rotating parts must agree.
inline double bogiePitch(const Spec& s,int car=0){
    if(s.umekoji() && car)return 1.8;
    if((s.vintageCoaches() || s.imperial() || s.swallow()) && car)return s.sixAxleCoach(car)?3.48:2.5;
    if(s.hitoyoshi() && car)return 2.1;
    if(s.ginga() && car)return car==4 || car==1?2.1:2.;
    if(s.paleo() && car)return 2.1;
    if(s.shitsugen() && car)return car==2?2.45:2.1;
    if(s.number35(car))return 2.1;
    if(s.aichi())return car?1.9:2.2;
    if(s.kintaro())return car<2?2.5:s.annaka()?1.9:2.1;
    if(s.ginzaSet())return 2.;
    if(s.sonic())return 2.25;
    if(s.kihaPair() || s.railCargo())return 2.1;
    if(s.yate70() && s.localMotor(car))return 2.3;
    if(s.nanatsu())return 2.1;
    if(s.articulated() || s.kintetsu())return 2.2;
    if(!s.conventional())return 2.5;
    if(s.commuter() || s.freight() || s.gse() || s.azusa() || s.narita() || s.skyliner() || s.laview() || s.spacia() || s.saphir() || s.shiki() || s.mizukaze())return 2.1;
    return 2.3;
}
inline std::array<double,4> axles(const Spec& s,Car role=Car::Lead,int coach=1){
    const int car=role==Car::Lead?0:role==Car::Coach?coach:s.cars-1;
    double offset=s.truckInset(car,false),half=s.nanatsu() && !car?1.15:bogiePitch(s,car)*.5;
    const double rear=s.truckInset(car,true)-s.length(car);
    return {-offset+half,-offset-half,rear+half,rear-half};
}
inline V doorPosition(const Spec& s,double fraction,int group=0,Car role=Car::Lead,int car=1){
    if(aftOnly(s,car))group=1;
    double t=std::clamp(fraction,0.,1.);
    // These leaves run in the wall, inboard of the fixed pocket lights.
    if(s.kihaPair())return {(group?1.025:-1.025)*t*t*(3.-2.*t),0.,0.};
    if(s.metroSet() || s.jnrLocal())return {(group?.669:-.669)*t*t*(3.-2.*t),0.,0.};
    if(pairedDoors(s,car)){
        // Unseat first, slide into pockets behind the body, and ease
        // to a stop. Negative travel is toward the rear of the train.
        double v=std::max(0.,(t-.096)/.904);
        return {(group?.669:-.669)*v*v*(3.-2.*v),-.098*std::min(1.,t/.096),0};
    }
    if(s.hauledGoods() || s.railCargo())return {s.door()-.796*t,.112*std::min(t*7.,1.),0.};
    if(s.hitoyoshi() && role!=Car::Lead){
        double dx=role==Car::Tail?-.991:car==1?.991:-.745;
        return {dx*t*t*(3.-2.*t),0.,0.};
    }
    if(s.ginga() && role!=Car::Lead){
        double dx=role==Car::Coach && car==1 && !group?-1.084:1.084;
        return {dx*t*t*(3.-2.*t),0.,0.};
    }
    if(s.shitsugen() && role!=Car::Lead){
        double dx=car==2?.914:.962;
        if(group==0 && (role==Car::Tail || car!=1))dx=-dx;
        return {dx*t*t*(3.-2.*t),0.,0.};
    }
    if(s.yamaguchi() && role!=Car::Lead){
        if(s.helper(car) && role==Car::Coach)return {preset(Series::C57).door()-1.33*t,.103*std::min(t*7.,1.),0};
        const bool wide=(role==Car::Tail?s.number35(s.cars-1):s.number35(car))==5;
        return {((group || wide)!=s.tandem()?1.:-1.)*(wide?1.087:.876)*t*t*(3.-2.*t),0,0};
    }
    if(s.locomotive() && (!s.nanatsu() || role==Car::Lead))return {s.door()-1.33*t,.103*std::min(t*7.,1.),0};
    // Unseat a flush single door before sliding it outside the fluted
    // body. The control trailer opens toward its saloon too.
    double lift=std::min(1.,t/.156),v=std::max(0.,(t-.156)/.844);
    const bool reversed=role==Car::Tail || (s.maxPair() && car==7);
    double direction=reversed!=(group==1)?1.:-1.;
    if(s.nanatsu())return {(aftOnly(s,car)?.916:-.916)*v*v*(3.-2.*v),.119*lift*lift*(3.-2.*lift),0};
    if(s.eastI()){
        const double slide=role==Car::Lead?-.854:role==Car::Tail?-.948:car==2?1.326:.948;
        return {slide*v*v*(3.-2.*v),.12*lift*lift*(3.-2.*lift),0};
    }
    if(s.vse()){
        const double slide=role!=Car::Coach?.969:(car==2 || car==7)?1.207:1.078;
        return {direction*slide*v*v*(3.-2.*v),.113*lift*lift*(3.-2.*lift),0};
    }
    if(s.gse())return {direction*(car==3?1.019:.958)*v*v*(3.-2.*v),.109*lift*lift*(3.-2.*lift),0};
    if(s.shima())return {direction*.936*v*v*(3.-2.*v),.104*lift*lift*(3.-2.*lift),0};
    if(s.hinotori())return {direction*.926*v*v*(3.-2.*v),-.099*lift*lift*(3.-2.*lift),0};
    if(s.sonic())return {-.957*v*v*(3.-2.*v),-.098*lift*lift*(3.-2.*lift),0};
    if(s.azusa())return {(role==Car::Lead && !group?-.943:.943)*v*v*(3.-2.*v),-.105*lift*lift*(3.-2.*lift),0};
    if(s.narita())return {direction*.958*v*v*(3.-2.*v),-.101*lift*lift*(3.-2.*lift),0};
    if(s.skyliner())return {direction*1.032*v*v*(3.-2.*v),-.104*lift*lift*(3.-2.*lift),0};
    if(s.mizukaze()){
        if(role!=Car::Coach)return {};
        const double travel=car==3 || car==4?1.079:.873;
        return {(aftOnly(s,car)?travel:-travel)*v*v*(3.-2.*v),.122*lift*lift*(3.-2.*lift),0};
    }
    if(s.shiki()){
        if(!doorGroups(s,role,car))return {};
        const double slide=car==4?(group==0?.953:-.953):aftOnly(s,car)?1.106:-1.106;
        return {slide*v*v*(3.-2.*v),.136*lift*lift*(3.-2.*lift),0};
    }
    if(s.saphir()){
        const double slide=(role==Car::Tail || (role==Car::Coach && (car==3 || car==4)))?-1.046:1.046;
        return {slide*v*v*(3.-2.*v),-.109*lift*lift*(3.-2.*lift),0};
    }
    if(s.spacia()){
        const double slide=role==Car::Tail || (role==Car::Coach && car==1)?1.027:-1.027;
        return {slide*v*v*(3.-2.*v),-.103*lift*lift*(3.-2.*lift),0};
    }
    if(s.laview()){
        const double slide=role==Car::Lead?-1.079:.975;
        return {slide*v*v*(3.-2.*v),-.112*lift*lift*(3.-2.*lift),0};
    }
    if(s.kansai())return {direction*1.029*v*v*(3.-2.*v),.113*lift*lift*(3.-2.*lift),0};
    if(s.seto()){
        const double travel=role==Car::Coach && car==1?1.041:.781;
        return {(role==Car::Lead?1.:-1.)*travel*v*v*(3.-2.*v),.084*lift*lift*(3.-2.*lift),0};
    }
    double travel=suburbanGreen(s,car)?greenOpening+.026:1.346;
    return {direction*travel*v*v*(3.-2.*v),.111*lift*lift*(3.-2.*lift),0};
}
}
