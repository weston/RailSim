#pragma once
#include "Geometry.h"

namespace rail {
// x is the coupling plane, common to both vehicles on straight track.
// direction points out of this end. The two hooks are rotational copies.
void knuckle(Model& m,double x,int direction,bool fine=true);
// Brake hose and socket on the buffer beam of a steam locomotive.
void trainPipe(Model& m,double x,int direction,double side);
}
