#include "Journey.h"
#include <algorithm>
namespace rail {
namespace {
// A cosine easement keeps the station tangent and limits grade to 1.1%.
V center(double s) {
    const double a=std::max(0.,s-70.);
    return {s,41.*(1-std::cos(a/260.)),2.1*(1-std::cos(a/200.))};
}
Frame aligned(V p,V axis) {
    V f=axis.unit(),l=V{0,0,1}.cross(f).unit();
    return {p,f,l,f.cross(l)};
}
}
Frame track(double s){return aligned(center(s),center(s+.1)-center(s-.1));}
Frame carriage(double distance,int index) {
    double m=distance-index*pitch-length*.5;
    V front=center(m+8.4),rear=center(m-8.4);
    Frame frame=aligned((front+rear)*.5,front-rear);
    frame.origin=frame.point({length*.5,0,0});
    return frame;
}
void Motion::advance(const Spec& s,const Controls& input,double dt) {
    if(input.brake) automatic=false;
    if((input.power || automatic) && !input.brake) open=false;
    if(speed>0) open=false;
    door=std::clamp(door+dt*(open?1.35:-1.35),0.,1.);
    if(door>0 || open) {acceleration=0;return;}
    const double mass=42000.*s.cars+8000, grade=track(position).forward.z;
    const double resistance=mass*9.81*(.00165+grade)+mass*.00013*speed+4.7*speed*speed;
    const double traction=std::min({mass*9.81*.16,52000.*s.cars,1550000.*s.cars/std::max(1.,speed)});
    const double distance=endOfLine-position;
    const double cap=s.speedKmh/3.6;
    const double safe=std::sqrt(std::max(0.,2.*.91*(distance-1.)));
    const bool stop=distance<1.5 || speed>=safe || input.brake;
    const bool power=(automatic||input.power) && speed<cap;
    double goal=((power?traction:0.)-resistance)/mass;
    if(stop) goal=-1.28;
    else if(speed>=cap) goal=std::min(goal,-.15);
    acceleration+=std::clamp(goal-acceleration,-1.4*dt,.92*dt);
    double next=std::max(0.,speed+acceleration*dt);
    position=std::min(endOfLine,position+.5*(speed+next)*dt);
    speed=position>=endOfLine?0.:next;
    if(!speed){acceleration=0;if(distance<2.)automatic=false;}
}
void Journey::home(){auto old=train;*this=Journey{};train=old;}
void Journey::look(double h,double v){
    yaw+=h; tilt=std::clamp(tilt+v,-1.31,1.31);
}
void Journey::change(View target){
    if(target==View::Design && (run.position!=0 || run.speed>0 || onboard))return;
    if((target==View::Driver || target==View::Seat) && !onboard)return;
    if(target==View::Driver || target==View::Seat)foot={train.door(),0,platform};
    view=target;assist=0;yaw=0;tilt=0;
    if(target==View::Seat){yaw=1.31;tilt=-.025;}
    if(target==View::Driver)tilt=-.092;
    if(target==View::Walk && !onboard){yaw=-2.58;tilt=-.04;}
    if(target==View::Chase){yaw=.34;tilt=.148;}
    if(target==View::Design){yaw=.28;tilt=.07;}
}
void Journey::doors(){
    if(run.position==0 && run.speed==0 && !run.automatic && !assist && std::abs(foot.y-1.65)>.55)
        run.open=!run.open;
}
void Journey::action(){
    if(view!=View::Walk){change(View::Walk);return;}
    if(assist){assist=0;return;}
    if(!onboard){run.open=true;assist=foot.y>5.2?3:1;}
    else change(View::Driver);
}
void Journey::walk(double dt,const Controls& c){
    double door=train.door();
    V move{c.forward*std::cos(yaw)+c.side*std::sin(yaw),c.forward*std::sin(yaw)-c.side*std::cos(yaw),0};
    if(move.norm()>.01)assist=0;
    if(assist) {
        // Reach the clear strip in front of the canopy columns before following the platform.
        V to=V{assist==3?foot.x:door,assist==3?4.8:assist==1?2.55:0.,platform}-foot;
        if(assist==3){
            for(int i=0;i<14;i++){
                double dx=foot.x-(-1.-8*i);
                double obstacle=foot.y>=8.24 && i%2?1.84:foot.y>=6.87?.45:0.;
                if(std::abs(dx)<obstacle)to={std::copysign(1.,dx),0,0};
            }
        }
        if(to.norm()<.025) {
            if(assist==3)assist=1;
            else if(assist==1){if(run.door>=.999)assist=2;}
            else {assist=0;foot={door,0,platform};yaw=0;tilt=-.04;}
            return;
        }
        move=to.unit()*std::min(1.,to.norm()/(dt*3.7));
        double desired=std::atan2(to.y,to.x);
        yaw+=std::remainder(desired-yaw,2*pi)*dt*5;
    }
    if(move.norm()>1)move=move.unit();
    V p=foot+move*(dt*(assist?3.7:2.85));
    bool through=std::abs(p.x-door)<.43 && run.door>=.999 && run.position==0;
    if(!onboard){
        p.x=std::clamp(p.x,-109.,12.); p.y=std::clamp(p.y,through?0.:2.01,8.3);
        // Slide along the support columns and benches instead of crossing their footprints.
        for(int i=0;i<14;i++){
            double x=-1.-8*i;
            auto avoid=[&](double centerY,double halfX,double halfY){
                if(std::abs(p.x-x)<halfX && std::abs(p.y-centerY)<halfY){
                    if(std::abs(foot.x-x)>=halfX)p.x=foot.x;
                    else p.y=centerY+std::copysign(halfY,foot.y-centerY);
                }
            };
            avoid(6.38,.45,.49);
            if(i%2)avoid(7.75,1.84,.49);
        }
        if(through && p.y<1.67)onboard=true;
    } else {
        p.x=std::clamp(p.x,-24.35,-train.nose()+.62);
        double cabin=p.x<door-.95?.31:1.12;
        p.y=std::clamp(p.y,-cabin,through?2.1:cabin);
        if(through && p.y>=1.67)onboard=false;
    }
    foot=p;
}
void Journey::tick(double dt,Controls c){
    if(view==View::Design)return;
    remainder+=std::clamp(dt,0.,.25);
    constexpr double step=1./120;
    while(remainder+1e-10>=step) {
        remainder-=step;time+=step;
        if(view==View::Walk)walk(step,c);
        bool safe=onboard && !assist && (run.door==0 || foot.y<1.11);
        if(!safe){run.automatic=false;c.power=false;}
        run.advance(train,c,step);
    }
}
Camera Journey::camera()const {
    Frame f=carriage(run.position,0);
    double sway=std::sin(run.position*.39)*std::min(.018,run.speed*.0006);
    V dir{std::cos(yaw)*std::cos(tilt),std::sin(yaw)*std::cos(tilt),std::sin(tilt)};
    V eye=foot+V{0,0,1.58};
    if(view==View::Walk && !onboard)return {eye,eye+dir,70};
    if(view==View::Driver)eye={-train.nose()-.29,.22,3.092};
    if(view==View::Seat)eye={train.door()-3.06,.99,2.56};
    if(view==View::Chase || view==View::Design) {
        V focus=f.point({view==View::Design?-8.:-5.,0,1.65});
        return {focus+dir*(view==View::Design?21.:25.),focus,view==View::Design?49.:56.};
    }
    if(view==View::Trackside) {
        double marker=std::floor((run.position+14)/120)*120+90;
        V pos=track(marker).point({0,-6,1.75});
        return {pos,f.point({-8,0,1.6}),36};
    }
    eye.y+=sway;eye.z+=sway*.45;
    return {f.point(eye),f.point(eye+dir),view==View::Driver?76.:72.};
}
const char* Journey::hint()const {
    if(view==View::Design)return "Describe your train";
    if(assist)return "Boarding";
    if(run.position>endOfLine-2 && run.speed<.05)return "End of test line   ·   R  Return to station";
    if(!onboard && view!=View::Walk)return "E  Back to platform     C  Create a train";
    if(!onboard)return "E  Walk aboard     C  Create a train     WASD  Walk";
    if(view==View::Walk)return "E  Drive     2  Window seat     O  Doors";
    return "↑  Power     ↓  Brake     A  Auto     H  Horn";
}
}
