#pragma once
#include "Shiki.h"

namespace rail::shiki {
constexpr double spring=3.895;
inline double cap(double y){return crown-(crown-spring)*y*y/1.21;}
inline double width(double z){
    if(z<1.844)return 1.65-.047*std::pow(std::clamp((1.844-z)/.702,0.,1.),2);
    const double t=std::clamp((z-shoulder)/(spring-shoulder),0.,1.);
    return 1.1+.55*std::sqrt(1.-t*t);
}
inline double upper(double y){
    if(y<=1.1)return cap(y);
    double t=(y-1.1)/.55;
    return shoulder+(spring-shoulder)*std::sqrt(std::max(0.,1.-t*t));
}
inline std::vector<double> bends(){
    std::vector<double> levels={1.142,1.337,1.581,1.844,shoulder};
    for(int j=1;j<10;j++)levels.push_back(shoulder+(spring-shoulder)*std::sin(j*pi/20.));
    return levels;
}
}
