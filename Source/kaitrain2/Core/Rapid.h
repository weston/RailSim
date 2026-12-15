#pragma once
#include "Geometry.h"

namespace rail {
// Tokyo-end car 4 carries both service rooms, car 5 has seats at both ends.
void rapidCabin(Model&,int car,Seating*,bool separateChairs);
}
