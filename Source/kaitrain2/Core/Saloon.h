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
// Layout for the full ten-car J70. The shorter workshop consists use
// their original saloon and door layout, including in existing saves.
inline bool yamabiko(const Spec& s){return s.series==Series::E2 && s.cars==10;}
inline bool greenCar(const Spec& s,int car){return yamabiko(s) && car==8;}
struct YamabikoCabin {
    int rows;
    bool green,end;
    double start,pitch;
    double back()const{return start+pitch*rows;}
    int places()const{return rows*(green?4:5)-(green || end);}
};
inline YamabikoCabin yamabikoCabin(const Spec& s,int car){
    constexpr int count[]={11,20,17,20,15,20,17,20,13,13};
    const bool green=greenCar(s,car),end=car==0 || car==9;
    const double nose=end?s.nose():0.;
    // Keep the platform door and a clear gangway on our equal-length
    // car bodies. Only the last cab needs a tighter pitch in service.
    const double front=nose+(green?1.29:2.23);
    const double room=s.length()-rearLanding-front;
    const int rows=std::min(count[std::clamp(car,0,9)],int((room-.28)/.879));
    const double pitch=std::min(green?1.16:.98,(room-.28)/rows);
    const double margin=room-rows*pitch;
    return {rows,green,end,front+std::min(margin*.5,.641),pitch};
}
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
    if(yamabiko(s)){
        int total=0;
        for(int i=0;i<s.cars;i++)total+=yamabikoCabin(s,i).places();
        return total;
    }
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
