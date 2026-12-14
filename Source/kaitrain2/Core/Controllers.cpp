#include "Engines.h"
#include "CabDetail.h"

namespace rail {
V desk::pivot(const Spec& s,int index){
    if(!s.conventional()){
        if(linearSpeedometer(s))return index?V{.759-.937,.785,2.532-2.736}
                                               :V{.733-.937,-.102,2.484-2.736};
        return index?V{.678-.937,.716,2.547-2.736}
                    :V{.681-.937,-.144,2.483-2.736};
    }
    if(s.expressDesk()){
        if(s.twinLevers())return {-.27,index?.214:1.016,-.208};
        return {-.27,meterOffset(s)+.076,-.206};
    }
    if(s.powerDesk()){
        const double y=s.series==Series::M250?.916:index?.198:1.02;
        return {-.27,y,-.216};
    }
    return {-.27,.728,-.157};
}

Model masterHandle(const Spec& s,int index){
    if(!s.conventional())return desk::bulletHandle(s,index);
    if(s.powerDesk() || s.twinLevers())return desk::freightHandle(s,index);
    if(s.steam())return regulator();
    Model m;
    const double span=.156*s.halfWidth()/1.65;
    m.box(Alloy,{0,0,.063},{.036,.041,.126});
    m.tube(Seal,{0,-span,.128},{0,span,.128},.032,20);
    for(int k:{-1,1}){
        m.tube(Silver,{0,k*span,.128},{0,k*(span+.009),.128},.033,20);
        m.tube(Rubber,{0,k*span,.128},{0,k*(span+.012),.128},.024,20);
    }
    return m;
}

Frame handleFrame(const Spec& s,const Motion& run,bool rear,int index){
    if(s.steam())return regulatorPose(s,run);
    // A visual proxy for a combined controller. Pull for power and
    // push for braking. Hold the train with the doors open.
    const double brake=std::max(.66*run.door,-run.acceleration/1.28);
    const double power=run.acceleration/1.08;
    const bool twin=controllerCount(s,Car::Lead)>1;
    const double input=twin?(index?std::max(0.,brake):-std::max(0.,power)):brake>0.?brake:-power;
    const double angle=.524*std::clamp(input,-1.,1.);
    const double d=rear?-1.:1.,c=std::cos(angle),a=std::sin(angle);
    V p=pointerPosition(s,0,rear);
    V pivot=desk::pivot(s,index);
    p.x+=d*pivot.x;
    p.y=d*pivot.y*s.halfWidth()/1.65;
    p.z+=pivot.z;
    if(!s.conventional() && index==1){
        // The brake sweeps across a notched quadrant on the left.
        // Its shaft is vertical, unlike the right-hand power controller.
        const double turn=-1.049*std::clamp(input,0.,1.);
        const double co=std::cos(turn),si=std::sin(turn);
        return {p,{d*co,d*si,0},{-d*si,d*co,0},{0,0,1}};
    }
    return {p,{d*c,0,-a},{0,d,0},{d*a,0,c}};
}
}
