#pragma once
#include "Geometry.h"

namespace rail::heritage {
// Punch a rounded corner into a rectangular opening. The outside
// rectangle is flush with the wall and the gasket returns to the glass.
void inset(Model&,V center,V across,V normal,double width,double height,double radius,
           Surface skin,Surface rim=Seal,Surface glass=Glazing,double recess=.025);
}
