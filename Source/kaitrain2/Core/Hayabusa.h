#pragma once
#include "Geometry.h"

namespace rail {
Model hayabusaSeat(bool green);
void hayabusaSaloon(Model&,const Spec&,const RowPlan&,int car,Seating*,bool drawSeats);
}
