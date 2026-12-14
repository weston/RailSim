#pragma once
#include "Geometry.h"
namespace rail {
// Front-end fittings use the same unscaled 3.30 m construction width as
// the body panels. The complete car is sized to the series in Vehicle.cpp.
void drawgear(Model&,const Spec&);
void shinkansen(Model&,const Spec&,bool rear);
struct WiperSweep {
    double bottom,top,reach;
    bool pair;
    // Upright blades are measured from the centreline of the windscreen.
    double offset=0.;
};
WiperSweep windscreen(const Spec&);
void commuterFront(Model&,const Spec&,bool rear);
void localFront(Model&,const Spec&,bool rear);
struct Headboard {
    V center;
    double width,height;
    V run;
    double runWidth,runHeight;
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
void metro(Model&,const Spec&);
}
}
