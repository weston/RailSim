#pragma once
#include "Geometry.h"

namespace rail {
// Each seat has a fixed surround, a sliding cushion, an independently
// hinged back and a folding leg rest. All four parts share the same origin.
using Recliner=std::array<Model,4>;
Recliner buildRecliner(bool hayabusa=false);
std::array<Frame,4> reclinerFrames(double fraction);
void granSaloon(Model& m,const RowPlan&,Seating*,bool drawSeats,bool hayabusa=false);
}
