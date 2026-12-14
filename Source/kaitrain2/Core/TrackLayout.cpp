#include "Corridor.h"
#include <algorithm>

namespace rail {
// Hold the full width over both platform tangents, even when a saved
// ticket has a shorter distance than the current train normally uses.
// Use a quintic so curvature as well as direction agrees at both joins.
double Corridor::trackSpacing(double s)const{
    if(loop)return returning?-localOffset(s):localOffset(s);
    if(tracks!=2)return 0.;
    if(course.empty()||openSpacing==12.)return 12.;
    const double end=course.front().metres;
    const double run=approachLength;
    const double d=std::min(s,distance-s)-end;
    if(d<=0.||run<=0.)return 12.;
    if(d>=run)return openSpacing;
    const double u=d/run;
    return std::lerp(12.,openSpacing,u*u*u*(10.+u*(-15.+6.*u)));
}

// Keep the abutments, streets, bridge frames and both halves of the
// scenery centred about the pair. Their original section runs from 0 to
// 12 m. A gradual sideways offset keeps that width available to the town
// without displacing the player's path or the fixed geographic survey.
Frame Corridor::roadside(double s)const{
    auto f=track(s,this);
    if(tracks==2&&openSpacing!=12.)f.origin=f.point({0,.5*(trackSpacing(s)-12.),0});
    return f;
}

// Derive the alignment from the same rail centres used for the bogies.
// Away from a station both lines share the same normal. Only the two
// transitions need the extra samples to turn the sleepers and rail seats.
Frame Corridor::otherTrack(double s,Frame f)const{
    const double width=trackSpacing(s);
    f.origin=f.point({0,width,0});
    if(width!=openSpacing&&width!=12.){
        auto sample=[&](double t){return track(t,this).point({0,trackSpacing(t),0});};
        f.forward=(sample(s+.5)-sample(s-.5)).unit();
        f.left=V{0,0,1}.cross(f.forward).unit();
        f.up=f.forward.cross(f.left);
    }
    return f;
}
}
