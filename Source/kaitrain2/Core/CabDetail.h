#pragma once
#include "Geometry.h"
namespace rail {
// Front-end fittings use the same unscaled 3.30 m construction width as
// the body panels. The complete car is sized to the series in Vehicle.cpp.
void drawgear(Model&,const Spec&);
void shinkansen(Model&,const Spec&,bool rear,Doors* noseDoors=nullptr,bool p12=false);
struct WiperSweep {
    double bottom,top,reach;
    bool pair;
    // Upright blades are measured from the centreline of the windscreen.
    double offset=0.;
    // Reverse the motor and the sweep on the glass together. Used by
    // right-parking arms and units that park both blades in the middle.
    bool parkRight=false;
    // Positive for a radial sweep on the two flat panes of a V screen.
    // The shader uses the same change in depth per metre across the cab.
    double rake=0.;
};
WiperSweep windscreen(const Spec&);
void grandHikari(Model&,const Spec&,bool rear);
WiperSweep hikariSweep();
V hikariScreen(const Spec&,double t,double y,double gap);
void roundNose(Model&,const Spec&,bool rear,Doors* leaves=nullptr);
WiperSweep roundSweep(const Spec&);
void roundBlades(Model&,const Spec&,double sweep);
V loopPoint(Series,double y,double z,double gap);
void loopFront(Model&,const Spec&,bool rear);
void loopDesk(Model&,const Spec&);
void commuterFront(Model&,const Spec&,bool rear);
void localFront(Model&,const Spec&,bool rear);
struct Headboard {
    V center;
    double width,height;
    V run;
    double runWidth,runHeight;
    double slope=0.;
};
Headboard headboard(const Spec&);
WiperSweep localGlass(const Spec&);
void uprightBlades(Model&,const Spec&,double);
V powerPoint(Series,double y,double z,double depth);
WiperSweep powerGlass(const Spec&);
void powerCab(Model&,const Spec&,bool rear);
V suburbanPoint(Series,double y,double z,double depth);
void crewDoor(Model&,const Spec&,int side,V(*edge)(Series,double,double,double));
void destination(Model&,const char*,double x,double z,double cell,double y=0.);
namespace desk {
Frame plane(V center,double yaw=0.,double rake=0.);
// Instrument atlas order is speed, route and consist.
void screen(Model&,const Frame&,int index,double width,bool narrow=false,bool covered=false);
void callSet(Model&,V anchor,bool light);
void masterStand(Model&,V base,Surface paint);
void keys(Model&,V center,int n,bool dark=false);
void indicator(Model&,V point,Surface color);
void dial(Model&,V center,double radius,int type);
void visor(Model&,Surface,V center,double halfWidth,double depth,double halfHeight);
void circularMeter(Model&,V center);
void schedule(Model&,V center,double width);
void rotary(Model&,V at,bool on);
// Pivot height and reach relative to the speedometer. Lateral position
// is measured from the unscaled centreline like the rest of the desk.
V pivot(const Spec&,int index);
void ball(Model&,V center,Surface,double radius);
void stick(Model&,V stem,V tilt,Surface tip);
void brakeBase(Model&,V hub,Surface shell,bool dome);
Model bulletHandle(const Spec&,int index);
Model vintageHandle(const Spec&,int index);
Model freightHandle(const Spec&,int index);
void freight(Model&,const Spec&);
void intercity(Model&,const Spec&);
void metro(Model&,const Spec&);
}
}
