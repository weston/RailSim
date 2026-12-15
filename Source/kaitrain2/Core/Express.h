#pragma once
#include "CabDetail.h"
#include <algorithm>

namespace rail::express {
// Heights are above rail. All transverse coordinates are in the same local
// frame as the car body, before the single series-specific width correction.
inline double unit(double x){return std::clamp(x,0.,1.);}
inline double ease(double x){x=unit(x);return x*x*(3-2*x);}
inline double round(double x){return 1.-std::sqrt(std::max(0.,1.-x*x));}
inline double arc(double y,double start=0.){
    return round(std::max(0.,std::abs(y)-start)/(1.65-start));
}
inline double bend(double a,double r){return std::copysign(std::pow(std::abs(a),r),a);}

struct Window {
    double width,bottom,top;
    // Curve the upper and lower edges independently. The final corner
    // run blends into the end post without stair steps in the seal.
    double lowerCurve,upperCurve,corner;
    double post=0.;
    // Creases in the two edges, measured from the centreline.
    double lowKnee=0.,lowSlope=0.,highKnee=0.,highSlope=0.;
    double lower(double y)const;
    double upper(double y)const;
};
struct Hull {
    const Spec& s;
    Series id;
    double length,height;
    explicit Hull(const Spec& spec):s(spec),id(s.series),length(s.nose()),height(s.roof()){}
    double roof(double y)const;
    V point(double y,double z,double raise=0.)const;
    V normal(double y,double z)const;
    void sheet(Model& m,Surface mat,double a,double b,double z,double h,double lift=.0)const;
    // These fittings are projected onto the same curved surface as the
    // opening. Trim stays seated even at the limits of workshop nose travel.
    void oval(Model& m,Surface mat,double y,double z,double w,double h,double exponent,double lift,
              double pitch=0.,double skew=0.)const;
    void line(Model& m,Surface mat,double y0,double z0,double y1,double z1,double radius,double lift,int n=10)const;
    void projector(Model& m,double y,double z,double r,Surface lens,double raise=.028,Surface bezel=Silver)const;
    void mask(Model& m,double width,double z,double top,double rise,double throat,Surface color)const;
    void pilot(Model& m,double gap,Surface color,double sweep,double base,double inset=.0)const;
    void shell(Model& m,Window front,Surface skin,Surface roofMat,Window lower={})const;
    void visor(Model& m,Window wind,Surface lining=Console)const;
};
void highCab(Model&,const Hull&,bool rear);
void limitedExpress(Model&,const Hull&,bool rear);
void airportFin(Model&,Hull,bool rear);
void romancecar(Model&,const Hull&,bool rear);
void faceted(Model&,const Hull&,bool rear);
void cruiseTrain(Model&,const Hull&,bool rear);
}
namespace rail {
WiperSweep expressGlass(const Spec&);
void expressFront(Model&,const Spec&,bool rear);
}
