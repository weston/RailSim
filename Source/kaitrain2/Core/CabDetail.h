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
};
WiperSweep windscreen(const Spec&);
void commuterFront(Model&,const Spec&,bool rear);
void destination(Model&,const char*,double x,double z,double cell);
}
