#pragma once
#include "Geometry.h"

namespace rail {
// Origin at the mating surface. Drawbar, locks and contact position
// depend on the train, including whether contacts sit above or below.
void tightCoupler(Model&,double height);
}
