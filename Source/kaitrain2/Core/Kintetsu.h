#pragma once
#include "Geometry.h"

namespace rail::kintetsu {
void underframe(Model&,double mid,bool motor);
void airUnit(Model&,double h,double x,double width,double height);
void lockers(Model&,double d,double sign,int count);
void lobby(Model&,double d,double width);
}
