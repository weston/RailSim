#pragma once
#include "Design.h"
#include <cmath>

namespace rail {
constexpr double pi=3.141592653589793;
constexpr double length=25., pitch=25.55, platform=1.27, endOfLine=1280.;
struct V {
    double x=0,y=0,z=0;
    V operator+(V p)const{return {x+p.x,y+p.y,z+p.z};}
    V operator-(V p)const{return {x-p.x,y-p.y,z-p.z};}
    V operator*(double f)const{return {x*f,y*f,z*f};}
    double norm()const{return std::sqrt(x*x+y*y+z*z);}
    V unit()const{return *this*(1./(norm()+1e-20));}
    V cross(V v)const{return {y*v.z-z*v.y,z*v.x-x*v.z,x*v.y-y*v.x};}
};
struct Frame {
    V origin,forward{1,0,0},left{0,1,0},up{0,0,1};
    V point(V p)const{return origin+forward*p.x+left*p.y+up*p.z;}
};
Frame track(double distance);
Frame carriage(double distance, int index);
struct Controls {
    double forward=0,side=0;
    bool power=false, brake=false;
};
enum class View { Walk, Driver, Seat, Chase, Trackside, Design };
struct Camera { V eye, target; double fov; };
struct Motion {
    double speed=0,position=0,acceleration=0,door=1;
    bool open=true,automatic=false;
    void advance(const Spec&,const Controls&,double dt);
};
class Journey {
    double remainder=0;
    int assist=0;
    void walk(double dt,const Controls& input);
public:
    Spec train;
    Motion run;
    View view=View::Walk;
    V foot{6.15,6.66,platform};
    bool onboard=false;
    double yaw=-2.58, tilt=-.04;
    double time=0;
    void tick(double dt,Controls input);
    void look(double horizontal,double vertical);
    void action();
    void doors();
    void change(View);
    void home();
    Camera camera()const;
    const char* hint()const;
};
}
