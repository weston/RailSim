#pragma once
#include "Geometry.h"

namespace rail::laview {
// Seibu 001, formation A. Measure the end cars outwards from each
// rounded cab and reverse the Ikebukuro end after all fittings are in.
constexpr double seam=1.219,top=3.752,spring=3.392,floor=1.135,pitch=1.07;
constexpr double partition=3.732,doorway=1.947;
constexpr double cabinWidth=1.4,scale=cabinWidth/1.65;
struct Plan {
    int car,rows;
    double first;
    bool cab()const{return !car || car==7;}
    bool rear()const{return car==7;}
    bool shortBay()const{return car!=4 && car!=7;}
    double at(int row)const{
        if(!car && row>=6)return first+6*pitch+.16+(row-6)*1.567;
        return first+pitch*row;
    }
    double start()const{return first-.535;}
    double stop()const{return start()+(!car?9:rows)*pitch;}
    bool chair(int row,int i)const{return car || row<6 || i==3;}
    int windows(int side)const{return car==0?(side<0?6:5):(rows+1)/2;}
    double y(int i)const{return (i<2?-1.:1.)*(i==0 || i==3?1.234:.614);}
};
inline Plan plan(int car){
    switch(car){
        case 0:return {car,8,4.366};
        case 4:return {car,12,6.744};
        case 7:return {car,12,4.372};
        default:return {car,15,3.534};
    }
}
V point(double y,double z,double raise);
V section(int j,bool upper);
void cab(Model&,const Spec&,bool rear);
void body(Model&,const Spec&,int car,Doors*,Seating*,bool separate);
void roof(Model&,int car);
void interior(Model&,const Spec&,Plan,Seating*,bool separate);
Model chair();
}
