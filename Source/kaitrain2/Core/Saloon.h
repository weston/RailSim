#pragma once
#include "Fleet.h"
#include <algorithm>
#include <bit>

namespace rail {
// Coach dimensions used by both the seat anchors and the ride manifest.
struct Saloon {
    double front,back,pitch,first,last;
};
inline constexpr double rearLanding=2.1,rearDoorWidth=1.24;
// Behind the driving seat, immediately ahead of the first platform door.
inline constexpr double cabPartition=.783;
// W9 still has the two extra rows later taken out for the car 8 desk.
inline double cabLining(const Spec& s,bool rear){
    // Car 1 of S51 boards through the cab, ahead of the partition.
    if(s.eastI() && !rear)return 1.081;
    return s.nozomi500() && rear?.124:cabPartition;
}
// The 4600 trailer has to line up with platform gates for the shorter
// train that shares the track. Its fourth doorway sits closer to the third.
inline bool yamanote(const Spec& s){return s.series==Series::E235 && s.cars==11;}
inline bool offsetTrailer(const Spec& s,int car){return yamanote(s) && car==9;}
// The base E-01 formation starts at the Atami end. Cars 4 and 5
// have end saloons above the bogies and two decks between them.
inline bool shonan(const Spec& s){return s.series==Series::E233 && s.cars==10;}
// T1 starts at the Tokyo end. Both Green Cars have two-leaf doors.
inline bool chuo(const Spec& s){return s.series==Series::Chuo && s.cars==12;}
inline bool ls01(const Spec& s){return s.osakaLoop() && s.cars==8;}
inline bool loopCarFour(const Spec& s,int car){return ls01(s) && car==3;}
inline bool citySet(const Spec& s){return yamanote(s) || shonan(s) || chuo(s);}
inline bool chuoToilet(const Spec& s,int car){return chuo(s) && car==5;}
inline bool suburbanGreen(const Spec& s,int car){return (shonan(s) || chuo(s)) && (car==3 || car==4);}
inline bool shonanBoxes(const Spec& s,int car){return shonan(s) && (car<2 || car>=8);}
inline bool pairedDoors(const Spec& s,int car){return s.commuter() && (chuo(s) || !suburbanGreen(s,car));}
inline constexpr double greenDoor=4.063,greenOpening=.942,greenUpper=2.314,greenLower=.524;
inline constexpr double rapidDoor=3.207,rapidOpening=1.30;
inline constexpr double rapidPivot=.903,rapidPitch=.97;
inline bool standbyArm(const Spec& s,int car){
    if(s.azusa())return car==1;
    if(s.narita())return car==4;
    if(shonan(s))return car==6;
    if(chuo(s) || ls01(s))return car==1;
    return s.suburban() && (!yamanote(s) || car==5);
}
// Full-length N1, J70 and V9 formations. The shorter workshop consists use
// their original saloon and door layout, including in existing saves.
inline bool yamabiko(const Spec& s){return s.series==Series::E2 && s.cars==10;}
inline bool kagayakiSet(const Spec& s){return s.series==Series::E7 && s.cars==12;}
inline bool granClass(const Spec& s,int car){
    return (kagayakiSet(s) || s.hayabusa()) && car==s.cars-1;
}
inline bool firstHikari(const Spec& s){return s.series==Series::Zero && s.cars==12;}
inline bool buffetCar(const Spec& s,int car){return firstHikari(s) && (car==4 || car==8);}
// On a type 35, the two entrances flank the forty-seat saloon.
// The first is in the middle of the car, next to the buffet.
inline constexpr double buffetDoor=11.16,buffetExit=21.08;
inline bool grandHikariSet(const Spec& s){return s.series==Series::Bullet100 && s.cars==16;}
inline bool rowByCar(const Spec& s){
    return yamabiko(s) || grandHikariSet(s) || firstHikari(s) || kagayakiSet(s) ||
        s.hayabusa() || s.tsubame() || s.mini() || s.set500() || s.comfortSeries() || s.kamome();
}
inline bool hikariDeck(const Spec& s,int car){return grandHikariSet(s) && car>=6 && car<=9;}
inline bool diningCar(const Spec& s,int car){return grandHikariSet(s) && car==7;}
// Car 10 loses a row on each deck to the conductor's compartment.
inline int hikariRows(int car){return car==7?0:car==9?9:10;}
// The last car is assembled from its own cab end and then turned around.
// "Fore" always means toward that end, even on car 17.
inline bool foreOnly(const Spec& s,int car){
    if(s.mini())return s.series==Series::E8 || (car>0 && car<6);
    return firstHikari(s) && (car==6 || car==7);
}
inline bool greenCar(const Spec& s,int car){
    if(s.hayabusa() || s.k47())return car==8;
    if(s.nozomi500() || s.tokaidoSeats())return car>=7 && car<=9;
    if(s.mini())return car==0;
    return (yamabiko(s) && car==8) || foreOnly(s,car) || (kagayakiSet(s) && car==10);
}
inline bool aftOnly(const Spec& s,int car){
    if(s.nanatsu())return car==2 || car==3 || car==5;
    if(s.mizukaze())return car>=2 && car<=7;
    if(s.shiki())return car==1 || car==5 || car==8;
    if(s.saphir())return car!=3 && car!=4;
    if(s.spacia())return car!=1;
    if(s.laview())return car==0 || car==7;
    if(s.skyliner())return car==7;
    if(s.azusa())return car>0 && car<8;
    if(s.gse())return !car || car>=4;
    if(s.lse())return car>=5;
    if(s.vse())return car>=5 && car!=9;
    if(s.kansai())return car%2==0 || car==5;
    if(s.shima())return car==0 || car==4 || car==5;
    if(s.hinotori())return car==0 || car==7;
    if(s.k47())return car==8;
    if(s.comfortSeries())return false;
    if(s.hayabusa())return car==8 || car==9;
    if(s.mini())return !foreOnly(s,car);
    if(s.set500())return car==0 || car==s.cars-1 || greenCar(s,car);
    return (greenCar(s,car) && !foreOnly(s,car)) || hikariDeck(s,car) ||
           (s.tsubame() && (car==0 || car==5));
}
inline double aftLanding(const Spec& s,int car){
    if(s.kamome()){
        if(car==0)return 3.52;
        if(car==2 || car==4)return 3.63;
    }
    if(s.mini() && car==0 && aftOnly(s,car))return s.length()+s.door()+rearDoorWidth/2;
    return rearLanding;
}
// Move the door past the accessible washroom on the E6 and E8, and
// the smaller washrooms in the middle of the E8.
inline double gateOffset(const Spec& s,int car){
    if(s.kamome()){
        if(car==2)return 2.037;
        if(car==3)return 1.729;
        if(car==4)return -.394;
    }
    if(!s.mini() || s.l3() || s.series==Series::E3)return 0.;
    if(car==1)return 4.484;
    if(s.series==Series::E8 && (car==3 || car==4))return 2.187;
    return 0.;
}
// Seat masks in A, B, C, D order, from Tokyo toward the other end.
// These represent missing seats, luggage racks and the spaces for a
// wheelchair in car 12. The last cab is built in reverse row order.
inline int miniPlaces(const Spec& s,int car,int row,int rows){
    const int number=car==6?rows-row:row+1;
    if(s.l3()){
        if(car==0)return number==rows?0b1001:0b1011;
        return car==1 && number==1?0b1011:0b1111;
    }
    if(car==0 && number==rows)return s.series==Series::E3?0b1011:0b1001;
    if(s.series==Series::E3)return car==1 && number==1?0b1011:0b1111;
    if(car==1){
        if(number==rows)return 0b1100;
        if(number==1)return 0b1001;
        if(s.series==Series::E8 && number<=3)return number==2?0b1001:0b1100;
    }
    if(car==6 && s.series==Series::E8)return number==rows?0b1100:0b1111;
    if(car>=2 && number==1)return 0b0011;
    return 0b1111;
}
struct RowPlan {
    int rows,omitted;
    bool green;
    double start,pitch;
    bool suite=false,swivel=false,mini=false,paired=false;
    double back()const{return start+pitch*rows;}
    int places()const{return rows*(suite?3:(green||swivel||mini||paired)?4:5)-omitted;}
};
// A, B, C, D, E. Omit C in the short rows on either side of a
// vestibule. In the four-across cars the first and last rows lose
// the aisle seat on the two-seat side of the original floor plan.
inline int places500(const Spec& s,int car,int row){
    if(s.nozomi500()){
        if(greenCar(s,car))return 0b1111;
        if(car==10 && row==0)return 0b00111;
        if((car==0 || car==15) && row<2)return 0b11011;
        return 0b11111;
    }
    if(car==5)return 0b1111;
    if(car==3 || car==4)return row==0 || row==(car==3?19:18)?0b1011:0b1111;
    if(((car==0 || car==2 || car==6) && row<2) || (car==6 && row>=9))return 0b11011;
    return 0b11111;
}
inline int style500(const Spec& s,int car){
    if(s.nozomi500())return greenCar(s,car)?3:0;
    return car==5?2:car==3 || car==4?1:0;
}
// U38 in its 723-seat configuration. The first pair in each of the
// 20-row cars gave way to a luggage rack. Leave the aisle place free
// in the wheelchair rows of cars 1, 5 and 9.
inline int placesE5(int car,int row,int rows){
    if(car==9)return 0b111;
    if(car==8)return row==rows-1?0b1011:0b1111;
    if(car%2==1 && !row)return 0b00111;
    if((car==0 || car==4) && row==rows-1)return 0b11011;
    return 0b11111;
}
// The first three cars of Y1 have pairs of reserved seats. The other
// three have an extra C seat. Racks take the window pairs at both ends.
inline int placesKamome(int car,int row,int rows){
    const bool rack=row==0 || row==rows-1;
    if(car==2)return row>=rows-2?0b0001:0b1111;
    if(car<3)return rack?0b0011:0b1111;
    return rack?0b00111:0b11111;
}
inline RowPlan rowPlan(const Spec& s,int car){
    constexpr int n1[]={15,20,20,22,8,22,16,17,8,20,20,16};
    constexpr int f1[]={10,20,17,20,17,18,12,20,17,20,16,6};
    constexpr int j70[]={11,20,17,20,15,20,17,20,13,13};
    constexpr int v9[]={13,20,18,20,16,20,0,0,0,0,15,20,18,20,18,13};
    const bool hikari=grandHikariSet(s),early=firstHikari(s);
    const bool green=greenCar(s,car),end=car==0 || car==s.cars-1;
    const double nose=end?s.nose():0.;
    if(s.kamome()){
        constexpr int y1[]={11,20,12,18,18,13};
        const double front=nose+2.23+gateOffset(s,car);
        const double room=s.length(car)-aftLanding(s,car)-front;
        const int rows=std::min(y1[std::clamp(car,0,5)],std::max(1,int((room-.24)/.888)));
        const double pitch=std::min(1.04,(room-.24)/rows);
        const double slack=room-rows*pitch;
        const double start=front+std::min(slack-.116,car==2?1.278:end?2.064:slack*.51);
        return {rows,car==2?6:4,false,start,pitch,false,false,false,car<3};
    }
    if(s.k47()){
        // The renewed set has a single Green Car, and two wide
        // spaces for wheelchairs in the former service car.
        constexpr int rows47[]={10,16,14,16,19,16,12,16,13,11};
        const double front=nose+(green?1.04:2.23);
        const double room=s.length(car)-rearLanding-front;
        const int rows=std::min(rows47[std::clamp(car,0,9)],std::max(1,int((room-.31)/.889)));
        const double pitch=std::min(green?1.16:.98,(room-.31)/rows);
        const double slack=room-rows*pitch;
        return {rows,car==6?2:0,green,front+std::min(slack*.5,car==6?.681:end?1.162:2.644),pitch};
    }
    if(s.railStar()){
        // Four private rooms flank the middle aisle behind the cab in
        // car 8. They occupy four window rows, two per pair of rooms.
        constexpr int e1[]={13,20,16,20,18,18,13,13};
        const double front=nose+2.23;
        const double room=s.length(car)-rearLanding-front;
        const int rows=std::min(e1[std::clamp(car,0,7)],std::max(1,int((room-.28)/.874)));
        const double pitch=std::min(car>=3?1.06:1.04,(room-.28)/rows);
        const double slack=room-rows*pitch;
        return {rows,car==6?2:0,false,front+std::min(slack*.5,end?.409:car==6?2.36:1.208),
                pitch,false,false,false,car>=3};
    }
    if(s.tokaidoSeats()){
        // J21, C37 and J1 before the later S Work and wheelchair-space refits.
        // The last two rows of car 11 omit 12C and 13C.
        constexpr int seats16[]={13,20,17,20,18,20,15,17,16,17,13,20,18,20,16,15};
        const double front=nose+2.23;
        const double room=s.length(car)-rearLanding-front;
        const int rows=std::min(seats16[std::clamp(car,0,15)],std::max(1,int((room-.28)/.874)));
        const double pitch=std::min(green?1.16:1.04,(room-.28)/rows);
        const double slack=room-rows*pitch;
        // Leave the larger service space at the far end of car 1 and
        // at the accessible vestibule of car 11.
        return {rows,car==10?2:0,green,front+std::min(slack*.5,end?.409:car==10?.622:1.208),pitch};
    }
    if(s.hayabusa()){
        constexpr int u38[]={6,20,17,20,12,20,17,20,14,6};
        const bool suite=granClass(s,car);
        const int rows=u38[std::clamp(car,0,s.cars-1)];
        const double front=nose+(suite?1.26:green?.38:2.23);
        const double room=s.length(car)-rearLanding-front;
        if(suite)return {rows,0,false,front+.946,1.30,true};
        const double pitch=std::min(green?1.16:1.04,(room-.316)/rows);
        const double spare=room-rows*pitch;
        int places=0;
        for(int i=0;i<rows;i++)places+=std::popcount(unsigned(placesE5(car,i,rows)));
        return {rows,(green?4:5)*rows-places,green,front+spare*(green?.764:car==4?.712:.486),pitch};
    }
    if(s.set500()){
        constexpr int kodama[]={11,20,16,20,19,17,11,11};
        constexpr int w9[]={11,20,18,20,19,20,15,17,16,17,13,20,19,20,18,13};
        const int rows=(s.kodama()?kodama:w9)[std::clamp(car,0,s.cars-1)];
        const int style=style500(s,car),across=style?4:5;
        int omitted=0;
        for(int r=0;r<rows;++r)omitted+=across-std::popcount(unsigned(places500(s,car,r)));
        const double first=end?nose+cabLining(s,car==s.cars-1)+.006:green?.254:2.23;
        const double room=s.length(car)-rearLanding-first;
        // Car 16 keeps the same doorway clearance despite the final
        // two rows. Reserve more space beyond the shorter half-pitch.
        const double clearance=s.nozomi500() && car==15?.328:.24;
        const double pitch=std::min(style>=2?1.16:1.02,(room-clearance)/rows);
        // The former service counter and accessible facilities are
        // behind the last window of car 7.
        const double lead=s.kodama() && car==6?.73:s.kodama() && car==2?.64:(room-rows*pitch)*.5;
        return {rows,omitted,green,first+lead,pitch,false,false,false,style!=0};
    }
    if(s.mini()){
        constexpr int l3[]={7,17,15,17,16,16,14};
        constexpr int l63[]={6,17,15,17,16,15,13};
        constexpr int g7[]={7,11,17,16,16,15,11};
        constexpr int komachi[]={6,9,15,15,17,15,8};
        const int count=(s.l3()?l3:s.series==Series::E3?l63:s.series==Series::E8?g7:komachi)[std::clamp(car,0,6)];
        const double front=nose+(aftOnly(s,car)?1.04:2.23+gateOffset(s,car));
        const double room=s.length(car)-front-(foreOnly(s,car)?.513:aftLanding(s,car));
        const int rows=std::clamp(int((room-.379)/.806),1,count);
        const double pitch=std::min(green?1.16:.98,(room-.379)/rows);
        int omitted=0;
        for(int row=0;row<rows;row++)omitted+=4-std::popcount(unsigned(miniPlaces(s,car,row,rows)));
        const double margin=room-rows*pitch;
        const double offset=green || end?.46:car==1?.38:.186;
        return {rows,omitted,green,front+margin*offset,pitch,false,false,true};
    }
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
    if(s.railStar())return 7000+rowPlan(s,car).rows+(car>=3?50:0);
    if(s.kamome())return 8000+car;
    if(s.nozomi500()){
        const auto plan=rowPlan(s,car);
        return 1500+plan.rows+(plan.green?100:0);
    }
    if(s.kodama())return 500+car;
    if(s.tsubame())return 800+car;
    if(s.mini()){
        const auto plan=rowPlan(s,car);
        if(s.l3())return 4100+car;
        return 1100+plan.rows*10+plan.omitted;
    }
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
        const bool hikari=s.bodySeries()==Series::Bullet700;
        const double front=nose?nose+2.23:(hikari?4.22:5.69);
        int count=hikari?17:14;
        if(nose)count=s.bodySeries()==Series::N700S?8:std::clamp(int((back-front-1.8)/spacing),5,13);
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
// The two Max generations share a deck plan but differ in room lengths,
// the number of cars with six seats across and which end has a flat room.
namespace maxi {
struct Plan {
    bool first;
    int car;
    bool second=false;
    constexpr int number()const{return car+1+(second?8:0);}
    constexpr bool end()const{return car==0 || car==(first?11:7);}
    constexpr bool green()const{return first?car>=8 && car<=10:car>=6;}
    constexpr bool six()const{return car<(first?4:3);}
    constexpr bool accessible()const{return first?car==7 || car==8:car==5 || car==7;}
    constexpr bool kiosk()const{return car==(first?7:4);}
    constexpr bool cartLift()const{return !first && kiosk();}
    constexpr double liftSill()const{return frontRoom()+deckLanding;}
    constexpr int lower()const{return end()?(first?40:car?25:35):first && (car==7 || car==8)?45:55;}
    constexpr int upper()const{
        if(green())return first?(car==8?30:36):car==7?18:36;
        if(six())return (car?66:48)-(first?(car?0:2):car?2:8);
        return first && car==7?46:lower();
    }
    constexpr int flat()const{
        return first?(car==3 || car==4?14:0):car==1 || car==3?14:car==5?12:0;
    }
    constexpr int places()const{return lower()+upper()+flat();}
    constexpr bool fore()const{return first?car==4:car!=3;}
    constexpr double extension()const{return kiosk()?3.961:flat()?3.361:0.;}
    constexpr double frontRoom()const{return fore()?extension():0.;}
    constexpr double rearRoom()const{return extension()-frontRoom();}
    // The longer E4 nose leaves just over 7 m between the landings.
    constexpr double flight()const{return !first && end()?3.177:deckEnd;}
    constexpr double length()const{return end()?(first?25.775:25.425):24.45;}
    double a()const{return end()?deckStart(first?9.4:11.5):frontRoom();}
    double b()const{return length()-rearRoom();}
    constexpr int rows(int floor)const{
        return floor==2?(flat()?3:0):floor==0?lower()/5:
               green()?(first || car==6?9:5):first && car==7?10:lower()/5;
    }
    constexpr int count(int floor,int row)const{
        if(floor==2)return flat()==12 || row==(fore()?0:2)?4:5;
        if(floor==0)return 5;
        if(green())return (car==8 && row>=6) || (!first && car==7 && row==0)?2:4;
        if(six())return (first && car) || (row && row+1<rows(1))?6:5;
        if(first && car==7 && row<2)return 3;
        return 5;
    }
    constexpr int style(int floor)const{
        return floor==1?(green()?0:six()?1:2):floor==0 && six()?3:4;
    }
    double pitch(int floor)const{
        return floor==1 && green()?1.16:.98;
    }
    double middle(int floor)const{
        if(floor==2)return fore()?frontRoom()*.5:length()-rearRoom()*.5;
        return (a()+b())*.5;
    }
    double row(int floor,int index)const{
        return middle(floor)+(index-(rows(floor)-1)*.5)*pitch(floor);
    }
};
constexpr int capacity(bool first){
    int sum=0;
    for(int car=0;car<(first?12:8);car++)sum+=Plan{first,car}.places();
    return sum;
}
static_assert(capacity(true)==1235 && capacity(false)==817);
}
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
void deckFloors(Model&,const Spec&,double height,double nose,int car=1,bool cutaway=false);
void entryTrim(Model&,const Spec&,double a,double b,int side);
inline int bulletSeats(const Spec& s){
    // East i is a work train. The game lets guests ride in the green
    // desk chairs and the crew lounge on all six cars.
    if(s.eastI())return 6+8+12+4+12+4;
    if(s.maxSet())return maxi::capacity(s.e1())*(s.maxPair()?2:1);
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
