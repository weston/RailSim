#pragma once
#include "Geometry.h"

namespace rail {
// Local orthogonal axes allow the same cast type on the cab, tender or
// a front panel. Height is the capital height, in construction metres.
void numberPlate(Model&,V center,V normal,V right,std::string_view text,double height,
                 Surface type=Stripe,Surface face=Rubber,bool frame=true);
}
