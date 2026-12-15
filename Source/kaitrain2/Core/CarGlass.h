#pragma once
#include "Geometry.h"

namespace rail::glass {
// Fill the width of a wall segment, including the return around the glazing.
void window(Model&,double x,double y,double width,double z,double h,double span,Surface surround,
            double band=.57,double exponent=.39,bool inside=false,bool reveal=false);
}
