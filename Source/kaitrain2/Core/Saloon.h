#pragma once
#include "Fleet.h"
#include <algorithm>

namespace rail {
// Coach dimensions used by both the seat anchors and the ride manifest.
struct Saloon {
    double front,back,pitch,first,last;
};
inline constexpr double rearLanding=2.1,rearDoorWidth=1.24;
// Behind the driving seat, immediately ahead of the first platform door.
inline constexpr double cabPartition=.783;
inline Saloon saloon(const Spec& s,double nose){
    double back=s.length()-(s.conventional()?rearLanding:.2);
    if(s.fiveAcross()){
        // The 700's shorter luggage bay leaves space for three more
        // ordinary rows. Each window lines up with a row of five seats.
        constexpr double spacing=1.04;
        const bool hikari=s.series==Series::Bullet700;
        const double front=nose?nose+2.23:(hikari?4.22:5.69);
        int count=hikari?17:14;
        if(nose)count=s.series==Series::N700S?8:std::clamp(int((back-front-1.8)/spacing),5,13);
        back=std::min(back-.15,front+count*spacing);
        const double pitch=(back-front)/count;
        return {front,back,pitch,front+pitch*.5+.091,back-.345};
    }
    const double pitch=s.category()==Group::Luxury?2.28:s.scenic()?1.54:s.series==Series::E259?1.39:1.19;
    return {nose+2.23,back,pitch,nose+3.25,back-.48};
}
// In the two-plus-three coaches, keep a second landing behind the
// luggage racks. A long custom nose can use up that room in a cab car.
inline bool rearEntry(const Spec& s,double nose){
    return s.conventional() || (s.fiveAcross() &&
        saloon(s,nose).back<=s.length()-rearLanding-.104);
}
// Platform-level landings and paired stairs at both ends. Keep all the
// reserved rows, with their windows, in the uninterrupted central span.
inline constexpr double deckLanding=1.967,deckEnd=3.789;
inline constexpr double lowerDeck=.911,upperDeck=2.546;
// The Max driving cars have a short double-deck section between the
// cab vestibule and the end gangway. Its front door stays at nose+1.6.
inline double deckStart(double nose){return nose>0.?nose+.45:0.;}
inline int splitRows(const Spec& s,double nose=0.){
    const int rows=int((s.length()-4.6)/(s.series==Series::Sunrise?1.74:1.35));
    if(!nose)return rows;
    return std::max(1,int((s.length()-deckStart(nose)-2*deckEnd)/1.148));
}
inline double deckPitch(const Spec& s,double nose=0.){
    return (s.length()-deckStart(nose)-2*deckEnd)/splitRows(s,nose);
}
inline double deckBay(const Spec& s,int row,double nose=0.){
    return -deckStart(nose)-deckEnd-(row+.5)*deckPitch(s,nose);
}
struct Model;
void deckFloors(Model&,const Spec&,double height,double nose);
void entryTrim(Model&,const Spec&,double a,double b,int side);
inline int bulletSeats(const Spec& s){
    auto places=[&](double nose){
        if(s.maxSeries() || (!nose && s.splitLevel()))return 8*splitRows(s,nose);
        const auto rows=saloon(s,nose);
        int seats=0;
        for(double x=rows.first;x<rows.last;x+=rows.pitch){
            // Only one seat fits beside the last vestibule in a five-across cab car.
            seats+=s.fiveAcross()?(nose && x+rows.pitch>rows.back?1:5):4;
        }
        return seats;
    };
    return places(s.nose())+places(s.rearNose())+(s.cars-2)*places(0.);
}
}
