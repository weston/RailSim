#pragma once
#include "Geometry.h"

namespace rail {
constexpr double pairPivot=.871,placeOffset=.273;
Model tsubameSeat(int car,double pitch);
void tsubameSaloon(Model&,const RowPlan&,int car,Seating*,bool drawSeats);
// Even and odd rows move in turn. The other row stays stationary
// to leave enough space for the outer corners of the turning pair.
Frame turntable(int row,double fraction);
}
