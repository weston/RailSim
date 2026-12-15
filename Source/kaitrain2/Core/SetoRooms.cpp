#include "Seto.h"

namespace rail::seto {
std::vector<Room> plan(int car){
    std::vector<Room> rooms;
    auto add=[&](Kind kind,int number,int side,double at,double floor){
        rooms.push_back({kind,number,side,at,floor});
    };
    if(car==2){
        for(int k:{-1,1})for(int i=0;i<5;i++){
            // Staggered bed pairs share one aisle. The short stairs are
            // inside the upper rooms, rather than two separate decks.
            int low=k<0?1+i*2:19-i*2;
            double x=5.849+i*pitch;
            add(Kind::Solo,low,k,x,soloFloor);
            add(Kind::Solo,low+1,k,x,soloUpper);
        }
        add(Kind::Lounge,0,0,16.356,landing);
    }else if(car==3){
        for(int i=0;i<6;i++)
            add(Kind::Deluxe,21+i,1,4.779+i*widePitch,upper);
        for(int i=0;i<4;i++)
            add(Kind::Twin,1+i,1,4.779+(i+1)*widePitch,lower);
    }else if(car==4){
        // A/B on the lower carpet, C/D on top. Two enclosed rooms
        // occupy the opposite end under the roof machinery.
        for(int row=0;row<14;row++){
            double x=5.688+row*matPitch;
            add(Kind::Nobi,row,1,x,matFloor);
            add(Kind::Nobi,row,1,x,matUpper);
        }
        for(int k:{-1,1})add(Kind::Single,k>0?11:12,k,19.488,landing);
    }else{
        const bool cab=car==0 || car==6;
        const int k=outward(car);
        const double first=cab?6.48:6.421;
        // Nine staggered cabins per deck. The cabin numbering on car 7
        // runs from its vestibule toward the cab.
        for(int i=0;i<9;i++){
            const int n=car==6?8-i:i;
            const double x=first+.5*pitch*i;
            add(Kind::Single,n+2,k*(i%2?-1:1),x,lower);
            add(Kind::Single,n+21,k*(i%2?-1:1),x,upper);
        }
        if(cab){
            add(Kind::Single,car==6?11:1,k,4.442,landing);
            add(Kind::TwinBunk,car==6?1:11,k,16.687,landing);
        }else{
            add(Kind::TwinBunk,1,k,4.351,landing);
            for(int side:{-1,1}){
                add(Kind::TwinBunk,side>0?11:12,side,17.268,landing);
                add(Kind::Single,side>0?13:14,side,19.349,landing);
            }
        }
    }
    return rooms;
}
}
