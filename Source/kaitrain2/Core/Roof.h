#pragma once
#include "Geometry.h"

namespace rail {
void singleArm(Model&,V base,int facing,bool folded);
void cityCollectors(Model&,const Spec&,int car,bool coach);
void inspectionGear(Model&,const Spec&,TrialPanel);
void inspectionHatches(Model&,const Spec&);
}
