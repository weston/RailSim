#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
namespace rail {
// Mono source. The audio callback owns phase and noise state.
class Sound {
    uint32_t seed=829;
    double t=0,drive=0,axle=0,wind=0,level=0;
public:
    float sample(double rate,double speed,bool horn) {
        seed=seed*1664525u+1013904223u;
        double dt=1/rate;
        t+=dt;
        double v=std::min(speed/40.,1.);
        wind+=(double(seed)/2147483648.-1-wind)*.095;
        drive+=dt*(48+speed*6.2);axle+=speed*dt;
        level+=((horn?1.:0.)-level)*dt*16;
        auto tone=[](double phase){return std::sin(phase*6.283185307179586);};
        double motor=.018*tone(drive)+.011*tone(drive*2.001)+.004*tone(drive*4.);
        double roll=wind*(.035+.42*v+.24*v*std::exp(-std::fmod(axle,12.5)*6.));
        double whistle=.092*level*(tone(370*t)+tone(466.16*t)+.44*tone(740*t));
        return float(roll+motor*(.14+v)+whistle);
    }
};
}
