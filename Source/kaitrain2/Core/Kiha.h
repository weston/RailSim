#pragma once
#include "Geometry.h"

namespace rail::kiha {
// Both power cars face their driving ends outward. The inner ends
// have the same cab shells, coupled through folded gangway hoods.
inline constexpr double floor=1.24,shoulder=3.25,lip=1.013,pitch=1.47;
inline constexpr double row=4.992,doorHalf=.484,face=-.25;
inline double crown(double y){return 3.65-.4*(1.-std::sqrt(std::max(0.,1.-std::pow(y/1.65,8))));}
void front(Model&,const Spec&,bool rear,bool coupled=false);
void body(Model&,const Spec&,bool rear,Doors*,Seating*);
void cabin(Model&,const Spec&,bool rear,Seating*);
void diesel(Model&,const Spec&);
}
