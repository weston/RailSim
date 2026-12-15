#pragma once
#include "Geometry.h"

namespace rail::stars {
// The engine is index zero. Number the seven towed cars as on the train,
// 1 at the Blue Moon observation window and 7 at the Deluxe Suite.
constexpr double scale=1.468/1.65,floor=1.196,spring=3.471,crown=4.08;
constexpr double ceiling=3.483,inside=1.567;
struct Plan {
    int car;
    bool saloon()const{return car<=2;}
    bool deluxe()const{return car==7;}
    bool locker()const{return car==4 || car==6;}
    int suites()const{return saloon()?0:car==3?1:car==5?3:2;}
    int roomSide()const{return car%2?-1:1;}
    double end()const{return deluxe()?20.25:20.;}
    double suiteStart(int j)const{
        if(car==3)return 1.511;
        if(car==5)return 1.477+5.614*j;
        if(deluxe())return j?10.384:1.591;
        return 6.954+6.004*j;
    }
    double suiteEnd(int j)const{
        if(car==3)return 8.519;
        if(deluxe())return j?20.142:10.384;
        return suiteStart(j+1);
    }
    bool bathFirst(int j)const{return deluxe()?j==1:car==3 || (car==5?j!=1:j==0);}
    double partition(int j)const{return bathFirst(j)?suiteStart(j)+1.529:suiteEnd(j)-1.529;}
    double bed(int j)const{return partition(j)+(bathFirst(j)?1.327:-1.327);}
    double lounge(int j)const{
        if(deluxe())return j?17.748:3.422;
        return bathFirst(j)?suiteEnd(j)-1.088:suiteStart(j)+1.088;
    }
};
constexpr double keyboard=11.862,center=-.487,keyHeight=floor+.752,keyPitch=.02358/scale;
// Two long hinges face inwards. Fold only the 301 pair for the cutaway.
constexpr double mattressHeight=floor+.491,hingeHalf=1.038,bedSide=.376;
Model bedding(int dir,bool join=false);
void chair(Model&,V,double yaw,Surface);
void light(Model&,V,double r=.081);
void ceramic(Model&,V,double r=.061,Surface inside=Tea);
void divider(Model&,double d,int corridor);
void bedrooms(Model&,Plan,Seating*,bool separate);
void compass(Model&,V centre,V normal,double r);
void machinery(Model&,const Spec&,double start,double end);
void coach(Model&,const Spec&,Plan,Doors*,Seating*,bool separate);
void roof(Model&,Plan);
void rooms(Model&,Plan,Seating*,bool separate);
}
