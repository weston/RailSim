#pragma once
#include "Fleet.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
namespace rail {
// Mono source. The audio callback owns phase and noise state.
class Sound {
    uint32_t seed=829;
    double t=0,drive=0,axle=0,wind=0,level=0;
public:
    float sample(double rate,double speed,bool horn,Series series=Series::E5) {
        seed=seed*1664525u+1013904223u;
        double dt=1/rate;
        t+=dt;
        double v=std::min(speed/40.,1.);
        wind+=(double(seed)/2147483648.-1-wind)*.095;
        const bool diesel=series==Series::KiHa40;
        const bool suburban=series==Series::E233 || series==Series::E235;
        const bool classic=series==Series::Zero || diesel;
        drive+=dt*(diesel?28+38*std::min(1.,speed/13.):suburban?76+speed*9.1:classic?38+speed*4.4:48+speed*6.2);
        axle+=speed*dt;
        level+=((horn?1.:0.)-level)*dt*16;
        auto tone=[](double phase){return std::sin(phase*6.283185307179586);};
        double motor=.018*tone(drive)+.011*tone(drive*2.001)+.004*tone(drive*4.);
        if(diesel)motor=.059*tone(drive)+.037*tone(2*drive)+.024*tone(3*drive)+.065*wind;
        if(suburban)motor+=.018*tone(drive*3.);
        double roll=wind*(.035+.42*v+.24*v*std::exp(-std::fmod(axle,12.5)*6.));
        double whistle=.092*level*(tone(370*t)+tone(466.16*t)+.44*tone(740*t));
        if(classic)whistle=.109*level*(tone(294*t)+.82*tone(349.23*t)+.51*tone(588*t));
        if(suburban)whistle=.089*level*(tone(440*t)+tone(554.37*t)+.36*tone(880*t));
        return float(roll+motor*((diesel?.38:.14)+v)+whistle);
    }
};
}
