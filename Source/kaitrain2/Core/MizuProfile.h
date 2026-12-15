#pragma once
#include "Mizukaze.h"

namespace rail::mizu {
constexpr double capRun=.726,arc=1.65-capRun;
inline double top(double y){
    const double t=y/capRun;
    return crown-(crown-spring)*t*t;
}
inline double width(double z){
    if(z<1.968){
        const double x=std::clamp((1.968-z)/1.024,0.,1.);
        return 1.65-.115*x*x*x;
    }
    double t=std::clamp((z-shoulder)/(spring-shoulder),0.,1.);
    return capRun+arc*std::sqrt(1.-t*t);
}
inline double upper(double y){
    if(y<=capRun)return top(y);
    double t=(y-capRun)/arc;
    return shoulder+(spring-shoulder)*std::sqrt(std::max(0.,1.-t*t));
}
inline std::vector<double> bends(){
    std::vector<double> levels={1.112,1.243,1.408,1.633,1.814,1.968,shoulder};
    for(int i=1;i<12;i++)levels.push_back(shoulder+(spring-shoulder)*std::sin(i*pi/24.));
    return levels;
}
}
