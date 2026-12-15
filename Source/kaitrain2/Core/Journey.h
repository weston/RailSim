#pragma once
#include "Design.h"
#include <array>
#include <cmath>

namespace rail {
constexpr double pi=3.141592653589793;
constexpr double platform=1.27, endOfLine=1280.;
struct V {
    double x=0,y=0,z=0;
    V operator+(V p)const{return {x+p.x,y+p.y,z+p.z};}
    V operator-(V p)const{return {x-p.x,y-p.y,z-p.z};}
    V operator*(double f)const{return {x*f,y*f,z*f};}
    double norm()const{return std::sqrt(x*x+y*y+z*z);}
    V unit()const{return *this*(1./(norm()+1e-20));}
    V cross(V v)const{return {y*v.z-z*v.y,z*v.x-x*v.z,x*v.y-y*v.x};}
};
struct Frame {
    V origin,forward{1,0,0},left{0,1,0},up{0,0,1};
    V point(V p)const{return origin+forward*p.x+left*p.y+up*p.z;}
};
class Corridor;
Frame track(double distance,const Corridor* line=nullptr);
// A passing consist can face either way, even at car zero. Measure
// distance at the leading coupler and count cars from that end.
Frame carriage(double distance,int car,const Spec& spec,double offset=0,const Corridor* line=nullptr,
               bool otherTrack=false,int direction=1);
struct Controls {
    double forward=0,side=0;
    bool power=false, brake=false;
};
enum class View { Walk, Driver, Seat, Chase, Trackside, Design, Fly };
struct Camera { V eye, target; double fov; V up{0,0,1}; };
// Relative to the leading end of the selected car. The shop uses the
// same seated position as a driver setting out on a Japan route.
V driverEye(const Spec& train,bool rear,bool outing);
struct Motion {
    double speed=0,position=0,acceleration=0,door=1;
    bool open=true,automatic=false;
    Motion displayed(double fraction,int direction,double end)const;
    void advance(const Spec&,const Controls&,double dt,int direction=1,double freightTonnes=0,const Corridor* line=nullptr);
};
// Distance in streamed sections needed for a short trip at rated speed.
int shortRideMetres(const Spec& spec,double freightTonnes);
// Measurements start on first motion, independent of boarding or camera
// time. Sample speed by distance so even unlike trains can share a trace.
struct Trial {
    static constexpr int sections=36;
    std::array<int,sections+1> trace{};
    int sampled=0;
    double elapsed=0,peak=0,sixty=0,kilometre=0,braking=0,brakeAt=0;
    bool finished=false;
    void measure(double distance,double speed,const Motion& after,double dt,double terminal);
};
// A reversible attempt on the straight, level final approach. Only the
// local vehicle moves until the driver accepts the stop. The dispatcher
// holds the booked train at the entry point through any retries.
struct StopAttempt {
    Motion entry;
    double target=0,lever=0,coast=0,strength=0,time=0,entryKph=-1;
    bool active=false,running=false,finished=false,rescued=false;
    bool begin(const Spec& train,const Motion& run,double load,const Corridor* line);
    void reset(Motion& run);
    double projection(const Motion& run,double brake)const;
    double entryError(const Motion& run,double brake)const;
    double guide(const Motion& run,double miss=0,bool platform=false)const;
    void advance(Motion& run,double step);
};
class Journey {
    friend class Play;
    double remainder=0;
    int assist=0;
    void walk(double dt,const Controls& input);
public:
    Spec train;
    const Corridor* line=nullptr;
    double length()const;
    bool atPlatform()const;
    bool stepOut();
    int walkCar=0;
    double freightTonnes=0;
    Motion run;
    Trial trial;
    StopAttempt stop;
    double offset=0;
    int direction=1;
    // Inspect locomotives between gantries, away from the platform columns.
    // This is a display pose only. Cancelling cannot move the actual train.
    Motion displayMotion()const;
    Frame car(int index)const{return carriage(displayMotion().position,index,train,offset,line);}
    void walkAboard(double dt,Controls input);
    View view=View::Walk;
    V drone{};
    double lens=59;
    bool lookout(V position,double heading,double pitch,double fov);
    void fly(double dt,double forward,double side,double up);
    V foot{6.15,6.66,platform};
    bool onboard=false;
    int deck=0; // 0 vestibule car, 1 upstairs, 2 downstairs
    int seatCar=-1,seatIndex=-1;
    V chosenEye{};
    bool sit(int carIndex,int seat,V cushion,double facing);
    int interiorCar()const{
        if(!onboard || view==View::Chase || view==View::Trackside || view==View::Fly)return -1;
        if(view==View::Walk)return walkCar;
        if(view==View::Driver && direction<0)return train.cars-1;
        if(view==View::Seat && seatCar>=0)return seatCar;
        return view==View::Seat && (deck || (train.locomotive() && !train.freight()))?1:0;
    }
    double yaw=-2.58, tilt=-.04;
    double time=0;
    void tick(double dt,Controls input);
    void look(double horizontal,double vertical);
    void action();
    void doors();
    void change(View);
    void home();
    Camera camera()const;
    const char* hint()const;
};
}
