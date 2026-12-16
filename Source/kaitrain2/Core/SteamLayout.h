#pragma once
#include "Fleet.h"

namespace rail {
// Metres. Use one dimension table for the tyres, crankpins, piston
// heads, steam pulses and four exhaust beats per revolution.
struct SteamLayout {
    int pilot,drivers,trailing;
    double radius,spacing,first,barrel,bore,stroke;
    static constexpr double pilotRadius=.398,trailingRadius=.424,tenderRadius=.415;
    double pilotX(int i)const{return -1.65-1.32*i;}
    double trailingX(int i)const{return -first-(drivers-1)*spacing-1.64-i*1.28;}
    struct Tender {
        std::array<double,4> x;
        int axles;
        auto begin()const{return x.begin();}
        auto end()const{return begin()+axles;}
    };
    Tender tenderX(const Spec& s)const{
        if(s.series==Series::Hitoyoshi || s.umekoji() || s.kyuroku()){
            double first=-s.nose()-3.81,last=-s.length()+1.07;
            return {{first,(first+last)*.5,last,0.},3};
        }
        return {{-s.nose()-3.55,-s.nose()-4.79,-s.length()+2.26,-s.length()+1.02},4};
    }
};
// Prototypical wheel diameters and cylinder bore × stroke. Wheelbase,
// pilot trucks and running clearance follow the common workshop gauge.
constexpr SteamLayout steamLayout(Series s){
    switch(s){
        case Series::C62:return {2,3,2,.875,1.98,4.78,1.035,.520,.660};
        case Series::C11:return {1,3,2,.760,1.72,3.51, .753,.450,.610};
        case Series::C57:return {2,3,1,.875,1.97,4.39, .824,.500,.660};
        case Series::Paleo:case Series::Ginga:case Series::C58:return {1,3,1,.760,1.72,3.86, .856,.480,.610};
        case Series::Hitoyoshi:case Series::Mogul:return {1,3,0,.800,1.83,3.42,.749,.470,.610};
        case Series::Consolidation:return {1,4,0,.625,1.51,3.56,.85,.508,.610};
        default:return {1,4,1,.700,1.59,3.89,.960,.550,.660};
    }
}
}
