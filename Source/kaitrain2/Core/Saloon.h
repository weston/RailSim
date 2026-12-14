#pragma once
#include "Fleet.h"
#include <algorithm>

namespace rail {
// Coach dimensions used by both the seat anchors and the ride manifest.
struct Saloon {
    double front,back,pitch,first,last;
};
inline Saloon saloon(const Spec& s,double nose){
    double back=s.length()-(s.conventional()?2.1:.2);
    const double front=nose+2.23+(s.fiveAcross() && !nose?3.46:0.);
    if(s.fiveAcross())back=std::min(back-.15,front+(nose?8:14)*1.04);
    const double pitch=s.fiveAcross()?(back-front)/(nose?8:14):
        s.category()==Group::Luxury?2.28:s.scenic()?1.54:s.series==Series::E259?1.39:1.19;
    const double first=s.fiveAcross()?front+pitch*.5+.091:nose+3.25;
    return {front,back,pitch,first,back-(s.fiveAcross()?.345:.48)};
}
inline int splitRows(const Spec& s){
    return int((s.length()-4.6)/(s.series==Series::Sunrise?1.74:1.35));
}
inline int bulletSeats(const Spec& s){
    auto places=[&](double nose){
        if(!nose && s.splitLevel())return 8*splitRows(s);
        const auto rows=saloon(s,nose);
        int seats=0;
        for(double x=rows.first;x<rows.last;x+=rows.pitch){
            // Only one seat fits beside the last vestibule in a five-across cab car.
            seats+=s.fiveAcross()?(nose && x+rows.pitch>rows.back?1:5):4;
        }
        return seats;
    };
    return 2*places(s.nose())+(s.cars-2)*places(0.);
}
}
