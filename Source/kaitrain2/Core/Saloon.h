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
// The 4600 trailer has to line up with platform gates for the shorter
// train that shares the track. Its fourth doorway sits closer to the third.
inline bool yamanote(const Spec& s){return s.series==Series::E235 && s.cars==11;}
inline bool offsetTrailer(const Spec& s,int car){return yamanote(s) && car==9;}
// The base E-01 formation starts at the Atami end. Cars 4 and 5
// have end saloons above the bogies and two decks between them.
inline bool shonan(const Spec& s){return s.series==Series::E233 && s.cars==10;}
inline bool citySet(const Spec& s){return yamanote(s) || shonan(s);}
inline bool shonanGreen(const Spec& s,int car){return shonan(s) && (car==3 || car==4);}
inline bool shonanBoxes(const Spec& s,int car){return shonan(s) && (car<2 || car>=8);}
inline bool pairedDoors(const Spec& s,int car){return s.commuter() && !shonanGreen(s,car);}
inline constexpr double greenDoor=4.063,greenOpening=.942,greenUpper=2.314,greenLower=.524;
inline bool standbyArm(const Spec& s,int car){
    if(shonan(s))return car==6;
    return s.suburban() && (!yamanote(s) || car==5);
}
// Full-length N1, J70 and V9 formations. The shorter workshop consists use
// their original saloon and door layout, including in existing saves.
inline bool yamabiko(const Spec& s){return s.series==Series::E2 && s.cars==10;}
inline bool kagayakiSet(const Spec& s){return s.series==Series::E7 && s.cars==12;}
inline bool granClass(const Spec& s,int car){return kagayakiSet(s) && car==11;}
inline bool firstHikari(const Spec& s){return s.series==Series::Zero && s.cars==12;}
inline bool buffetCar(const Spec& s,int car){return firstHikari(s) && (car==4 || car==8);}
// On a type 35, the two entrances flank the forty-seat saloon.
// The first is in the middle of the car, next to the buffet.
inline constexpr double buffetDoor=11.16,buffetExit=21.08;
inline bool grandHikariSet(const Spec& s){return s.series==Series::Bullet100 && s.cars==16;}
inline bool rowByCar(const Spec& s){
    return yamabiko(s) || grandHikariSet(s) || firstHikari(s) || kagayakiSet(s) || s.tsubame();
}
inline bool hikariDeck(const Spec& s,int car){return grandHikariSet(s) && car>=6 && car<=9;}
inline bool diningCar(const Spec& s,int car){return grandHikariSet(s) && car==7;}
// Car 10 loses a row on each deck to the conductor's compartment.
inline int hikariRows(int car){return car==7?0:car==9?9:10;}
inline bool foreOnly(const Spec& s,int car){return firstHikari(s) && (car==6 || car==7);}
inline bool greenCar(const Spec& s,int car){
    return (yamabiko(s) && car==8) || foreOnly(s,car) || (kagayakiSet(s) && car==10);
}
inline bool aftOnly(const Spec& s,int car){
    return (greenCar(s,car) && !foreOnly(s,car)) || hikariDeck(s,car) ||
           (s.tsubame() && (car==0 || car==5));
}
struct RowPlan {
    int rows,omitted;
    bool green;
    double start,pitch;
    bool suite=false,swivel=false;
    double back()const{return start+pitch*rows;}
    int places()const{return rows*(suite?3:(green||swivel)?4:5)-omitted;}
};
inline RowPlan rowPlan(const Spec& s,int car){
    constexpr int n1[]={15,20,20,22,8,22,16,17,8,20,20,16};
    constexpr int f1[]={10,20,17,20,17,18,12,20,17,20,16,6};
    constexpr int j70[]={11,20,17,20,15,20,17,20,13,13};
    constexpr int v9[]={13,20,18,20,16,20,0,0,0,0,15,20,18,20,18,13};
    const bool hikari=grandHikariSet(s),early=firstHikari(s);
    const bool green=greenCar(s,car),end=car==0 || car==s.cars-1;
    const double nose=end?s.nose():0.;
    if(s.tsubame()){
        // Original 392-seat formation. Leave space for the crew and the
        // turning seats on the shorter in-game driving car bodies.
        constexpr int u001[]={12,20,18,18,17,14};
        const double first=end?nose+.937:2.23;
        const double space=s.length()-rearLanding-first;
        const int rows=std::clamp(int((space-.449)/.857),1,u001[std::clamp(car,0,5)]);
        const double pitch=std::min(1.04,(space-.449)/rows);
        const double offset=car==2?.17:car==3?.42:car==4?.31:.5;
        return {rows,car==0 || car==4?2:0,false,first+(space-rows*pitch)*offset,pitch,false,true};
    }
    // Keep the platform door and a clear gangway on our equal-length
    // car bodies. Tighten the spacing at the cabs if necessary.
    if(buffetCar(s,car))return {8,0,false,(buffetDoor+buffetExit-8*.94)/2,.94};
    const double front=nose+(aftOnly(s,car)?1.29:2.23);
    const double room=s.length()-(foreOnly(s,car)?.78:rearLanding)-front;
    if(kagayakiSet(s)){
        // Early 934-seat layout. Leave two places clear in car 7 and
        // one in car 11. A stretched cab still needs legroom to recline.
        const int count=f1[std::clamp(car,0,11)];
        if(granClass(s,car)){
            const int rows=std::clamp(int((room-1.07)/1.3),1,count);
            return {rows,0,false,front+.919,1.3,true};
        }
        const int rows=std::clamp(int((room-.28)/.879),1,count);
        const double pitch=std::min(green?1.16:1.04,(room-.28)/rows);
        return {rows,car==6?2:int(green),green,front+std::min((room-rows*pitch)*.5,1.41),pitch};
    }
    const int count=early?n1[std::clamp(car,0,11)]:hikari?v9[std::clamp(car,0,15)]:j70[std::clamp(car,0,9)];
    const int rows=std::max(1,std::min(count,int((room-.28)/.879)));
    const double pitch=std::min(green?1.16:early?.94:hikari?1.04:.98,(room-.28)/rows);
    const double margin=room-rows*pitch;
    const int omitted=early?0:hikari?(car==10?2:0):int(green || end);
    return {rows,omitted,green,front+std::min(margin*.5,.641),pitch};
}
// Shared coach buffers use positive keys for single-deck window
// layouts. The restaurant and the two sizes of two-storey car have
// their own floors, glazing, platform doors and upholstery.
inline int cabinKey(const Spec& s,int car){
    if(s.tsubame())return 800+car;
    if(hikariDeck(s,car))return -1-hikariRows(car);
    if(buffetCar(s,car))return -35;
    const auto plan=rowPlan(s,car);
    return plan.rows+(plan.green?100:0);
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
    if(rowByCar(s)){
        int total=0;
        for(int i=0;i<s.cars;i++)
            total+=hikariDeck(s,i)?8*hikariRows(i):rowPlan(s,i).places();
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
