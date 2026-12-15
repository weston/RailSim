#pragma once
#include "Geometry.h"

namespace rail::kansai {
// 50706 faces the airport. Distances are measured from the near end
// while building the shell, before rotating car 6. Columns are counted
// from the mountain side, as on the operator's seating plan.
struct Layout {
    int car,rows;
    double start;
    bool super()const{return car>=4;}
    bool cab()const{return car==0 || car==5;}
    bool turns()const{return car==5;}
    bool motor()const{return car==1 || car==3 || car==4;}
    double pitch()const{return super()?1.2:1.03;}
    double center(int i)const{return start+i*pitch();}
    double front()const{return start-.5*pitch();}
    double back()const{return front()+rows*pitch();}
    bool present(int row,int column)const{
        if(car==2 && row==rows-1 && column<2)return false;
        if(super() && column==3)return false;
        if(super() && column==1 && row==rows-1)return false;
        if(car==4 && column==1 && !row)return false;
        return true;
    }
    double lateral(int column)const{
        double y=super()?column==0?1.129:column==1?.506:-1.017:
                   column==0?1.183:column==1?.603:column==2?-.603:-1.183;
        return turns()?-y:y;
    }
};
inline Layout plan(int car){
    constexpr Layout data[]={{0,11,7.068},{1,15,4.603},{2,12,3.473},
                             {3,12,4.146},{4,11,4.018},{5,8,7.215}};
    return data[car];
}
inline constexpr double join=4.897,crew=5.596,gateWidth=1.;
inline constexpr double hinge=.742,hingeHeight=3.483;
void body(Model&,const Spec&,int car,Doors*,Seating*,bool separate,bool bins);
void interior(Model&,const Spec&,const Layout&,Seating*,bool separate,bool bins);
void roof(Model&,const Spec&,int car);
Model chair(bool super);
Model lid(bool super);
}
