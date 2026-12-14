#include "Corridor.h"
#include <algorithm>

namespace rail {
namespace {
// Changing brake pressure ramps the deceleration. The same integral
// drives the dashboard prediction and each fixed step of the attempt.
constexpr double jerk=1.28;
struct Distance {
    double metres,speed,deceleration,seconds;
};
Distance coastTo(double speed,double decel,double set,double dt){
    const double ramp=std::copysign(jerk,set-decel);
    double span=std::min(dt,std::abs(set-decel)/jerk);
    bool stopped=speed<=span*(decel+.5*ramp*span);
    if(stopped){
        // Positive solution of v = a*t + j*t²/2 without cancellation
        // for very short stops from a nearly stationary train.
        const double root=std::sqrt(std::max(0.,decel*decel+2*ramp*speed));
        span=2*speed/std::max(1.e-10,decel+root);
    }
    const double along=span*(speed-span*(.5*decel+ramp*span/6.));
    if(stopped)return {along,0,0,span};
    const double after=speed-span*(decel+.5*ramp*span);
    const double hold=std::min(dt-span,after/set);
    return {along+hold*(after-.5*set*hold),std::max(0.,after-set*hold),decel+ramp*span,span+hold};
}
}

bool StopAttempt::begin(const Spec& train,const Motion& run,double load,const Corridor* line){
    if(active||!line||line->provingGround||line->authority>=0||
       std::abs(line->distance-run.position-210.)>.02||run.open||run.door||run.automatic||
       run.speed<1.||run.speed>60./3.6+.001||!std::isfinite(run.position+run.speed+load)||load<0)return false;
    entry=run;
    target=line->distance-1.;
    const double tare=train.type().tonnes*train.cars+8.;
    const double tons=tare+std::max(0.,load);
    // Approximate the level platform's rolling resistance at entry.
    // Loaded trains take more distance with the same lever setting.
    coast=.0162+.00013*run.speed+4.7*run.speed*run.speed/(tons*1000.);
    strength=(train.steam()?1.07:train.conventional()?1.17:1.235)*std::max(.78,tare/tons);
    active=true;
    return true;
}
void StopAttempt::reset(Motion& run){
    run=entry;
    time=lever=0.;
    entryKph=-1;
    running=finished=rescued=false;
}
double StopAttempt::projection(const Motion& run,double brake)const{
    const double decel=coast+strength*std::clamp(brake,0.,1.);
    auto result=coastTo(run.speed,std::max(0.,-run.acceleration),decel,1500.);
    return run.position-target+result.metres;
}
double StopAttempt::entryError(const Motion& run,double brake)const{
    // Use a frame moving at the entry speed to find where the train
    // reaches 30 km/h. Then add back the distance travelled by that frame.
    constexpr double limit=30./3.6;
    const double set=coast+strength*std::clamp(brake,0.,1.);
    auto rest=coastTo(std::max(0.,run.speed-limit),std::max(0.,-run.acceleration),set,1500.);
    return run.position-(target-108.)+rest.metres+rest.seconds*limit;
}
double StopAttempt::guide(const Motion& run,double miss,bool platform)const{
    if(finished)return lever;
    double low=0,high=1;
    for(int j=0;j<18;++j){
        const double mid=(low+high)*.5;
        const double error=platform?entryError(run,mid):projection(run,mid);
        if(error>miss)low=mid;
        else high=mid;
    }
    return (low+high)*.5;
}
void StopAttempt::advance(Motion& run,double step){
    if(!running||finished)return;
    if(projection(run,1.)>.62)rescued=true;
    const double set=coast+strength*(rescued?1.:std::clamp(lever,0.,1.));
    auto next=coastTo(run.speed,std::max(0.,-run.acceleration),set,step);
    time+=next.seconds;
    if(entryKph<0&&run.position+next.metres>=target-108.)
        entryKph=3.6*next.speed;
    run.position=std::min(target+1.,run.position+next.metres);
    run.speed=next.speed;
    run.acceleration=-next.deceleration;
    if(run.speed<1.e-8||run.position>=target+1.){
        run.speed=run.acceleration=0;
        finished=true;
        running=false;
    }
}
}

