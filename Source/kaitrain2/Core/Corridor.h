#pragma once
#include "Journey.h"
#include "StationHalls.h"
#include <optional>
#include <vector>

namespace rail {
inline constexpr int inlandSea=3;
inline constexpr int doubleDeck=4;
// Outside walkway on the Seto crossing and the top of the supporting slab.
inline constexpr double seaKerbOffset=9.8,seaKerbWidth=.56;
inline constexpr double bridgeDeckTop=-.885;
double bridgeElevation(double fromOkayama);
// The first three use the existing national lot, rice and tea builders.
// Remaining sections reserve the land beyond the railway for local scenery.
enum class Land { Survey, Street, Farm, Grass, Yard, Cutting, Hill, Terrace, Canal, Coast, Gorge, Elevated, Shore, Ravine, Paddies };
enum class Contact { Legacy, Truss, Bracket, Express, Open };
enum class Bed { Ballast, Direct, FlatSlab, FrameSlab, Timber, DualGauge };
inline bool slab(Bed bed){return bed==Bed::FlatSlab||bed==Bed::FrameSlab||bed==Bed::DualGauge;}
// The extra narrow-gauge rail is always on the side facing the other
// track. Turn the casting around on that track, keeping its top upright.
inline Frame seatFrame(Frame f,bool other,Bed bed){
    if(other&&bed==Bed::DualGauge){f.forward=f.forward*(-1);f.left=f.left*(-1);}
    return f;
}
struct Survey {
    double height,heading;
    int structure;
    double left,right;
    bool tea=false;
    Land leftBank=Land::Survey,rightBank=Land::Survey;
    Contact contact=Contact::Legacy;
    std::optional<double> water{}; // World height of a connected lake, canal or crossing.
    Bed bed=Bed::Ballast;
    int crossing=0; // Metres into the cell in the direction of travel.
    bool footpath=false;
};
struct Tangent { double metres,angle,grade; };

// A scenic platform beside one of the two through lines. Distances are
// always measured from the first named station, like the course knots.
enum class Canopy { Castle=1, Relay, Gorge, Temporary };
struct ThroughStation {
    int begin,end;
    Canopy canopy;
    bool contains(double s)const{return s>=begin&&s<end;}
};

// One instance per journey. Geometry chunks and the moving camera each
// choose a nearby X origin, keeping millimetre rail details at 500+ km.
class Corridor {
    std::vector<V> samples;
    double stride=5;
    void align();
    void levelWater();
public:
    std::vector<Survey> terrain;
    std::vector<Tangent> course;
    std::optional<ThroughStation> through;
    double distance=0,base=0,boarding=-12.6;
    // Metres of usable platform behind each stopping mark.
    int platformReach=110;
    // Optional bearings at 40 m intervals measured from station A.
    std::vector<float> bends;
    // Moving end of the reserved path in metres. A negative value means
    // that the destination is the next compulsory stop.
    double authority=-1;
    // A host with its own streamed city renderer can replace the lots
    // while retaining survey, roads, utilities, platforms and yards.
    bool cityRenderer=false;
    bool outing=false;
    bool shortRide=false;
    bool returning=false;
    bool provingGround=false;
    bool wetland=false;
    double riverStart=1200;
    int marshHalt=0;
    int seed=0,departure=0,arrival=0,tracks=1;
    std::array<Hall,2> halls{};
    std::array<int,2> industry{};
    std::array<int,2> works{};
    // The playing track is always the distance datum. The opposite track
    // closes in between stations, leaving the original platform untouched.
    double openSpacing=12,approachLength=0;
    // Two local lines at Yamazaki or one passing loop at Shidonai.
    // The loop centre is measured from the first named station.
    bool localPair=false;
    int loop=0;
    double localOffset(double s)const;
    Frame localTrack(double s,bool other)const;
    // Eight rail seats per five-metre panel. Apply a single pitch over
    // a whole journey, so that fastenings line up through transitions.
    bool panels=false;
    int seatsPerCell()const{return panels?256:250;}
    double trackSpacing(double s)const;
    Frame otherTrack(double s,Frame f)const;
    Frame roadside(double s)const;
    bool urban(int segment)const;
    double chainage(double s)const{return returning?distance-s:s;}
    bool across(double s)const{return section(int(s/160.)).structure==inlandSea;}
    void prepare();
    V point(double s)const;
    Survey section(int i)const;
};
}
