#include "Corridor.h"
#include "Saloon.h"
#include <algorithm>
namespace rail {
namespace {
// Look back along longer trains. Keep the nose and the receding
// coaches in frame on narrow phones, including during the portal blend.
double flyAim(const Corridor* line,const Spec& train){
    return line && line->outing && train.cars>4?33.:11.;
}
// Bring a wide fly-by back toward the railway before the inland terrain
// resumes. Both banks use the same distances in either direction.
double flightRange(const Corridor* line,double position){
    if(!line||!line->across(position))return 0;
    const double d=line->chainage(position);
    double u=std::clamp(std::min(d-30240.,44800.-d)/2250.,0.,1.);
    return u*u*(3.-2.*u);
}
// The chase camera can reach up to 35 metres past a portal. Ease its
// orbit into the bore before the lens gets there, in either direction.
double enclosed(const Corridor* line,double position){
    if(!line)return 0;
    const int section=int(std::floor(position/160));
    double distance=160.;
    for(int i=section-1;i<=section+1;i++){
        if(line->section(i).structure==2)
            distance=std::min(distance,std::max(i*160.-position,position-(i+1)*160.));
    }
    const double u=std::clamp((160.-distance)/124.,0.,1.);
    return u*u*(3.-2.*u);
}
// The vault falls away on both sides of the railway. Keep a margin for
// the spring line fittings and the camera's near plane on banked views.
V inBore(const Frame& tube,double side,double height){
    return tube.point({0,std::clamp(side,-3.69,3.69),std::clamp(height,1.37,4.78)});
}
// A cosine easement keeps the station tangent and limits grade to 1.1%.
V center(double s,const Corridor* line) {
    if(line)return line->point(s);
    const double a=std::max(0.,s-70.);
    // Integrate dx/ds so that the argument remains rail distance even on the
    // tightest curve. The station and the initial 70 m are still tangent.
    static const auto x=[]{
        std::array<double,4097> table{};
        for(size_t i=1;i<table.size();++i){
            double mid=(double(i)-.5)*.5;
            double dy=41./260.*std::sin(mid/260.),dz=2.1/200.*std::sin(mid/200.);
            table[i]=table[i-1]+.5*std::sqrt(1.-dy*dy-dz*dz);
        }
        return table;
    }();
    double step=std::min(a*2.,double(x.size()-1));
    size_t index=std::min(size_t(step),x.size()-2);
    double forward=s-a+std::lerp(x[index],x[index+1],step-index)+a-step*.5;
    return {forward,41.*(1-std::cos(a/260.)),2.1*(1-std::cos(a/200.))};
}
Frame aligned(V p,V axis) {
    V f=axis.unit(),l=V{0,0,1}.cross(f).unit();
    return {p,f,l,f.cross(l)};
}
}
Frame track(double s,const Corridor* line){
    // A five-metre chord interpolates between integrated tangents. It
    // keeps buildings, poles and the far ends of ground strips aligned.
    const double half=line&&!line->bends.empty()?2.5:.1;
    return aligned(center(s,line),center(s+half,line)-center(s-half,line));
}
Frame carriage(double distance,int car,const Spec& spec,double offset,const Corridor* line,
               bool reverse,bool otherTrack) {
    // Measure in the direction of the consist, even for a passing train
    // travelling towards us. Flipping a finished pose swaps the overhangs
    // on asymmetric cars and separates shared pivots on curved track.
    const double sign=reverse?-1.:1.;
    const double length=spec.length(car),end=distance-sign*spec.carOffset(car);
    const double lead=spec.truckInset(car,false),tail=spec.truckInset(car,true);
    // Sample the opposite rail at each pivot. The spacing can change
    // within one carriage as the tracks curve past an island platform.
    auto ride=[&](double s){
        if(!otherTrack || !line)return center(s,line);
        return track(s,line).point({0,line->trackSpacing(s),0});
    };
    V front=ride(end-sign*lead),rear=ride(end-sign*(length-tail));
    Frame frame=aligned((front+rear)*.5,front-rear);
    frame.origin=frame.point({length*.5+(lead-tail)*.5,0,0});
    if(spec.maxPair() && (car==7 || car==8)){
        // Make both extended drawbars end on the same point. Each cab
        // keeps the angle implied by its own two truck centres. Share
        // their small overhang error instead of forcing a truck to
        // pivot about a point several metres ahead of the wheelset.
        const int other=15-car;
        const double otherEnd=distance-sign*spec.carOffset(other);
        const double a=spec.truckInset(other,false),b=length-spec.truckInset(other,true);
        const V first=center(otherEnd-sign*a,line),last=center(otherEnd-sign*b,line);
        auto tip=[&](int i){return i==7?length-maxRecess:maxRecess;};
        const auto partner=aligned((first+last)*.5,first-last);
        const V theirs=partner.point({(a+b)*.5-tip(other),0,1.092});
        const V ours=frame.point({-tip(car),0,1.092});
        frame.origin=frame.origin+(theirs-ours)*.5;
    }
    frame.origin.y+=offset;
    return frame;
}
// Sample the unused fraction of the 120 Hz tick for display only. A 60 Hz
// screen can receive alternately one and three physics ticks, or none on
// high-refresh screens. Use one common pose for body, wheels and camera.
Motion Motion::displayed(double fraction,int direction,double end)const{
    auto shown=*this;
    if(speed<=0 || fraction<=0)return shown;
    const double dt=std::min(fraction,1./120.);
    const double dx=dt*(speed+.5*dt*acceleration);
    shown.position=std::clamp(position+direction*std::max(0.,dx),0.,std::max(position,end));
    return shown;
}
Motion Journey::displayMotion()const{
    if(view==View::Design && train.locomotive()){
        auto shown=run;
        shown.position=170;shown.open=false;shown.door=0;
        return shown;
    }
    if(stop.active&&!stop.running)return run;
    const double limit=line&&line->authority>=0?std::min(length(),line->authority):length();
    return run.displayed(remainder,direction,limit);
}
void Motion::advance(const Spec& s,const Controls& input,double dt,int direction,double freightTonnes,const Corridor* line) {
    const double terminal=line?line->distance:endOfLine;
    const bool following=line&&direction>0&&line->authority>=0&&line->authority<terminal;
    const double end=following?std::clamp(line->authority,position,terminal):terminal;
    if(input.brake) automatic=false;
    if((input.power || automatic) && !input.brake) open=false;
    if(speed>0) open=false;
    door=std::clamp(door+dt*(open?1.35:-1.35),0.,1.);
    if(door>0 || open) {acceleration=0;return;}
    const double mass=1000.*(s.tareTonnes()+std::max(0.,freightTonnes)), grade=track(position,line).forward.z*direction;
    const double resistance=mass*9.81*(.00165+grade)+mass*.00013*speed+4.7*speed*speed;
    // Short journeys compress the run-up and braking zones. Keep real
    // metres, seconds, wheel speeds and traction limits at the rail.
    const bool quick=line&&line->shortRide;
    const bool express=quick&&!s.conventional();
    // Starting effort on the four M250 motors is a gameplay estimate.
    // Full runs reach the rated 168 kN at about 75 km/h. Short rides
    // give heavy freight a longer power band to fit the run-up.
    const bool heavy=s.hauledGoods() || s.railCargo() || s.swallow() || s.degoichi() || s.imperial();
    // On the Hudson, one engine pulls thirteen unpowered coaches.
    // Include low-speed rolling resistance in the rated starting effort.
    const double startKN=s.maxSet()?s.tareTonnes()*((s.e1()?1.60:1.65)/3.6+.00165*9.81):
                         s.imperial()?130.:s.umekoji()?94.:s.degoichi()?166.:s.swallow()?162.:s.aichi()?164.8:s.kintaro()?411.9:s.momotaro()?294.:s.railCargo()?289.:s.type().forceKN*s.cars;
    // The DD51 oil train weighs over ten times the locomotive.
    // C62 2 hauls the full express solo, even on mountain trips.
    // Give them a little more run-up assistance on the compressed
    // routes, including those with a climb just before the station.
    const double force=startKN*1000.*(quick && s.maxSet()?2.57:quick && (s.aichi() || s.swallow())?1.79:express || (quick && heavy)?1.35:1.);
    const double powerW=s.installedKW()*1000.*(express?3.25:quick?(s.aichi()?4.35:s.swallow()?3.76:heavy?2.76:1.24):1.);
    const double traction=std::min({mass*9.81*.16,force,powerW/std::max(1.,speed)});
    const double distance=direction>0?end-position:position;
    const double cap=s.speedKmh/3.6;
    const double safe=std::sqrt(std::max(0.,2.*(express?1.25:.91)*(distance-1.)));
    const bool stop=distance<1.5 || speed>=safe || input.brake;
    const bool power=(automatic||input.power) && speed<cap;
    double goal=((power?traction:0.)-resistance)/mass;
    if(stop) goal=express?-1.65:-1.28;
    else if(quick&&power)goal=std::min(goal,(cap-speed)*1.08);
    else if(speed>=cap) goal=std::min(goal,-.15);
    acceleration+=std::clamp(goal-acceleration,-1.4*dt,.92*dt);
    double next=std::max(0.,speed+acceleration*dt);
    if(quick&&next>cap){next=cap;acceleration=0;}
    position=std::clamp(position+direction*.5*(speed+next)*dt,0.,end);
    speed=(direction>0?position>=end:position<=0)?0.:next;
    if(!speed){acceleration=0;if(!following&&distance<2.)automatic=false;}
}
int shortRideMetres(const Spec& spec,double freightTonnes){
    // Once per model, run the actual controller on level track. Reserve
    // the approach plus a little cruise, then align the platform to a
    // 160 m streaming boundary. Freight plans assume a full load.
    Corridor road;
    road.shortRide=true;
    road.distance=30000;
    Motion run;
    run.automatic=true;
    const double cap=spec.speedKmh/3.6;
    for(int i=0;i<30*180&&run.speed<cap-.05;++i)
        run.advance(spec,{},1./30,1,freightTonnes,&road);
    const double braking=cap*cap/(2.*(spec.conventional()?.91:1.25));
    // Leave room to cruise before the approach on uphill runs.
    // The Azusa and White Sonic reach 130 km/h later in the mountains.
    const int climb=spec.azusa()?3:(spec.paleo() || spec.sonic())?1:0;
    return 160*(int(std::ceil((run.position+braking+cap*14.)/160.))+climb);
}
void Trial::measure(double distance,double speed,const Motion& after,double dt,double terminal){
    if(finished||(!elapsed&&!after.speed))return;
    const double travel=after.position-distance;
    constexpr double target=60/3.6;
    if(!sixty&&speed<target&&after.speed>=target)
        sixty=elapsed+dt*(target-speed)/(after.speed-speed);
    if(speed>=target&&after.speed<target)
        brakeAt=distance+travel*(speed-target)/(speed-after.speed);
    if(!kilometre&&distance<1000&&after.position>=1000)
        kilometre=elapsed+dt*(1000-distance)/travel;
    while(travel>0&&sampled<sections-1){
        const double mark=terminal*(sampled+1)/sections;
        if(after.position<mark)break;
        trace[++sampled]=int(std::round(3.6*(speed+(after.speed-speed)*(mark-distance)/travel)));
    }
    elapsed+=dt;
    peak=std::max(peak,after.speed*3.6);
    if(after.speed==0){
        if(after.position>=terminal-2){
            if(brakeAt>0)braking=after.position-brakeAt;
            sampled=sections;
            finished=true;
        }else brakeAt=0;
    }
}
double Journey::length()const{return line?line->distance:endOfLine;}
bool Journey::atPlatform()const{return run.speed==0 && (run.position==0||(line&&run.position>=length()-2.));}
bool Journey::stepOut(){
    if(!line||!onboard||!atPlatform())return false;
    run.automatic=false;run.open=true;
    walkCar=0;change(View::Walk);
    foot={train.door(),0,platform};
    yaw=pi*.5;assist=4;
    return true;
}
void Journey::home(){auto old=train;*this=Journey{};train=old;}
void Journey::look(double h,double v){
    yaw+=h;
    // Positive input looks up. Orbit cameras point back at the train, so
    // lower the eye toward the horizon instead of tilting it down from above.
    if(view==View::Chase || view==View::Design)
        tilt=std::clamp(tilt-v,0.,1.31);
    else
        tilt=std::clamp(tilt+v,-1.31,1.31);
}
void Journey::change(View target){
    if(target==View::Design && (run.position!=0 || run.speed>0 || onboard))return;
    if((target==View::Driver || target==View::Seat) && !onboard)return;
    if(target==View::Walk && onboard && view==View::Seat && seatCar>=0 &&
       !train.locomotive() && !train.splitLevel()){
        walkCar=seatCar;
        foot={chosenEye.x,0,platform};
    }
    seatCar=seatIndex=-1;
    if(target==View::Driver || target==View::Seat)walkCar=0;
    if(target==View::Driver || target==View::Seat)foot={train.door(),0,platform};
    bool hasDecks=train.splitLevel() && train.cars>=3;
    deck=target==View::Seat && hasDecks?(deck+1)%3:0;
    view=target;assist=0;yaw=0;tilt=0;
    if(target==View::Seat){yaw=train.freight()?.786:1.31;tilt=-.025;}
    if(target==View::Driver)tilt=train.steam()?-.172:train.metro()?-.212:train.suburban()?-.186:
        train.series==Series::JR205 || train.kihaPair()?-.184:
        train.loft()?-.204:train.powerDesk() || train.expressDesk()?-.154:
        train.series==Series::KiHa40||train.series==Series::JNR103||train.series==Series::JNR201?-.157:
        train.category()==Group::Local?-.117:-.092;
    if(target==View::Walk && !onboard){yaw=-2.58;tilt=-.04;}
    if(target==View::Chase){yaw=line&&line->outing?-.093:-.165;tilt=.066;}
    if(target==View::Fly){
        lens=59;
        const double aim=flyAim(line,train);
        drone=aim>11.?V{33.,-21.,15.3}:atPlatform()?V{29,-4.01,7.72}:V{33.,-24.,15.};
        yaw=std::atan2(-drone.y,-drone.x-aim);
        tilt=std::atan2(1.8-drone.z,std::hypot(drone.x+aim,drone.y));
    }
    if(target==View::Design){yaw=.28;tilt=.07;}
}
bool Journey::sit(int carIndex,int seat,V cushion,double facing){
    const double lowestSeat=suburbanGreen(train,carIndex)?greenLower+.412:1.1;
    if(!onboard || assist || train.freight() || carIndex<0 || carIndex>=train.cars || seat<0 ||
       !std::isfinite(facing) || !std::isfinite(cushion.norm()) || cushion.x>=0 ||
       cushion.x<=-train.length(carIndex) || std::abs(cushion.y)>=train.halfWidth() ||
       cushion.z<lowestSeat || cushion.z>3.)return false;
    change(View::Seat);
    seatCar=carIndex;seatIndex=seat;
    deck=cushion.z>2.?1:cushion.z<1.4?2:0;
    chosenEye=cushion+V{.044*std::cos(facing),.044*std::sin(facing),deck?.666:.737};
    if(train.commuter())yaw=facing;
    else if(std::abs(cushion.y)>.86 || deck)yaw=cushion.y>0?1.33:-1.33;
    else yaw=facing+std::copysign(.65,-cushion.y*std::cos(facing));
    return true;
}
bool Journey::lookout(V p,double heading,double pitch,double fov){
    const auto range=flightRange(line,run.position);
    if(!onboard || !std::isfinite(heading) || !(p.x>=-225 && p.x<=172 && std::abs(p.y)<=79.+range*861. &&
       p.z>=1.08 && p.z<=86.+range*199. && std::abs(pitch)<=1.31 && fov>=24 && fov<=80))return false;
    change(View::Fly);
    drone=p;yaw=std::remainder(heading,2*pi);tilt=pitch;lens=fov;
    return true;
}
void Journey::fly(double dt,double forward,double side,double up){
    if(view!=View::Fly)return;
    const double range=flightRange(line,run.position);
    const double reach=79.+range*861.;
    const double pace=17.+range*std::min(91.,5.+.35*std::abs(drone.y));
    const double scale=std::clamp(dt,0.,.10)*pace/std::max(1.,std::hypot(forward,side));
    drone.x=std::clamp(drone.x+scale*(forward*std::cos(yaw)+side*std::sin(yaw)),-225.,172.);
    drone.y=std::clamp(drone.y+scale*(forward*std::sin(yaw)-side*std::cos(yaw)),-reach,reach);
    drone.z=std::clamp(drone.z+scale*up*.68,1.08,86.+range*199.);
}
void Journey::doors(){
    if(atPlatform() && !run.automatic && !assist && std::abs(foot.y-train.halfWidth())>.55)
        run.open=!run.open;
}
void Journey::action(){
    if(view!=View::Walk){change(View::Walk);return;}
    if(assist){assist=0;return;}
    if(!onboard){
        run.open=true;
        if(line&&line->provingGround&&run.position==0){
            assist=foot.y<1.93?5:foot.x>12.1?7:foot.y>5.2?3:1;
        }else assist=foot.y>5.2?3:1;
    }
    else change(View::Driver);
}
void Journey::walk(double dt,const Controls& c){
    double door=train.door();
    const bool plant=line&&line->provingGround&&run.position==0;
    V move{c.forward*std::cos(yaw)+c.side*std::sin(yaw),c.forward*std::sin(yaw)-c.side*std::cos(yaw),0};
    if(move.norm()>.01)assist=0;
    if(assist==4){
        if(run.door>=.999){
            foot.y+=dt*2.25;
            if(foot.y>train.halfWidth()+.02)onboard=false;
            if(foot.y>=3.7){assist=0;yaw=-pi*.5;}
        }
        return;
    }
    if(assist) {
        // Reach the clear strip in front of the canopy columns before following the platform.
        V to=V{assist==3?foot.x:door,assist==3?4.8:assist==1?2.55:0.,platform}-foot;
        // Cross the embedded rails beyond the lifting jacks, turn up
        // the ramp, then walk along the inspection deck to the cab.
        if(assist==5)to={29.1-foot.x,-2.68-foot.y,0};
        if(assist==6)to={29.1-foot.x,4.22-foot.y,0};
        if(assist==7)to={11.6-foot.x,4.22-foot.y,0};
        if(assist==3&&!plant){
            for(int i=0;i<14;i++){
                double dx=foot.x-(-1.-8*i);
                double obstacle=foot.y>=8.24 && i%2?1.84:foot.y>=6.87?.45:0.;
                if(std::abs(dx)<obstacle)to={std::copysign(1.,dx),0,0};
            }
        }
        if(to.norm()<.025) {
            if(assist==5||assist==6)assist++;
            else if(assist==3||assist==7)assist=1;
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
    bool through=offset==0 && walkCar==0 && std::abs(p.x-door)<.43 && run.door>=.999 && atPlatform();
    if(!onboard){
        if(plant){
            p.x=std::clamp(p.x,-111.33,34.74);
            if(foot.x>=26.4 && p.x<26.4 && foot.y<2.01&&foot.y>-2.01)p.x=26.4;
            if(p.x>=26.4)p.y=std::clamp(p.y,-3.21,7.57);
            else if(foot.y<0)p.y=std::clamp(p.y,-3.21,-2.01);
            else p.y=std::clamp(p.y,through?0.:2.01,7.57);
            const double f=p.y<0?1.:std::clamp((p.x-12.)/14.,0.,1.);
            p.z=std::lerp(platform,-.04,f);
            if(through && p.y>=0 && p.y<train.halfWidth()+.02)onboard=true;
            foot=p;
            return;
        }
        p.x=std::clamp(p.x,-109.,12.); p.y=std::clamp(p.y,through?0.:2.01,line?5.01:8.3);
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
        if(through && p.y<train.halfWidth()+.02)onboard=true;
    } else {
        if(train.locomotive())p.x=std::clamp(p.x,-train.nose()-2.097,-train.nose()-.42);
        else if(train.splitLevel())p.x=std::clamp(p.x,-train.length()+.65,-train.nose()+.62);
        else{
            if(walkCar+1<train.cars && p.x< -train.length(walkCar)-train.gap()/2){
                p.x+=train.length(walkCar)+train.gap();
                ++walkCar;
            }else if(walkCar>0 && p.x>train.gap()/2){
                --walkCar;
                p.x-=train.length(walkCar)+train.gap();
            }
            if(!walkCar)p.x=std::min(p.x,-train.nose()+.62);
            if(walkCar==train.cars-1)p.x=std::max(p.x,-train.length()+train.rearNose()+.72);
        }
        double cabin=walkCar||p.x<door-.95?(train.commuter()?.81:.31):1.12;
        if(train.tsubame() && !through)cabin=.236;
        if(!walkCar && !train.conventional() && !train.maxSeries() && !through){
            // Guide a walking player into the opening behind the driver's
            // seat without narrowing the platform entrance or the desk.
            const double away=std::abs(p.x+train.nose()+cabLining(train,false));
            cabin=std::min(cabin,.294+std::max(0.,away-.124)*2.77);
        }
        if(!train.locomotive()&&(p.x< -train.length(walkCar)+.75 || (walkCar&&p.x>-.75)))cabin=.29;
        p.y=std::clamp(p.y,-cabin,through?2.1:cabin);
        if((train.fiveAcross() || rowByCar(train)) && !greenCar(train,walkCar) && !train.tsubame() && !through){
            bool rear=walkCar==train.cars-1;
            double x=rear?-train.length()-p.x:p.x;
            double start=(walkCar==0 || rear?train.nose():0.)+2.18;
            double blend=std::clamp(std::min(-x-start,train.length(walkCar)+x-.23)*1.6,0.,1.);
            const bool pair=(train.kamome() && walkCar<3) || (train.railStar() && walkCar>=3);
            bool flipped=rear && !train.comfortSeries() && !train.kamome();
            double center=(granClass(train,walkCar)?-.361:pair?0.:flipped?-.255:.255)*blend;
            double room=cabin*(1.-blend)+.147*blend;
            p.y=std::clamp(p.y,center-room,center+room);
        }
        if(through && p.y>=train.halfWidth()+.02)onboard=false;
    }
    foot=p;
}
void Journey::walkAboard(double dt,Controls input){
    if(view==View::Walk && onboard && offset>0)walk(std::clamp(dt,0.,.1),input);
}
void Journey::tick(double dt,Controls c){
    if(view==View::Design)return;
    remainder+=std::clamp(dt,0.,.25);
    constexpr double step=1./120;
    while(remainder+1e-10>=step) {
        remainder-=step;time+=step;
        if(stop.active){
            stop.advance(run,step);
            continue;
        }
        if(view==View::Walk)walk(step,c);
        bool safe=onboard && !assist && (run.door==0 || foot.y<1.11);
        if(!safe){run.automatic=false;c.power=false;}
        const double distance=run.position,before=run.speed;
        run.advance(train,c,step,1,freightTonnes,line);
        if(line&&line->provingGround)trial.measure(distance,before,run,step,line->distance);
    }
}
V driverEye(const Spec& train,bool rear,bool outing){
    V eye={-(rear?train.rearNose():train.nose())+train.deskAdvance(rear)-.29,
           train.conventional()?.56:.22,3.092+train.cabRise()};
    // Sit directly behind the left screen and the single controller.
    if(train.suburban())return {eye.x-.072,.734*train.halfWidth()/1.65,3.096};
    if(train.kihaPair())return {-train.nose()+.131,.797,3.011};
    if(train.metroSet())return {-train.nose()+.043,.728*train.halfWidth()/1.65,3.057};
    if(train.metro())return {eye.x+.094,.728*train.halfWidth()/1.65,3.103};
    // In the long commuter sets the partition is a real wall just
    // behind the driver. Keep the eye on the cab side of that wall.
    if(train.jnrLocal())eye.x=-train.nose()+.043;
    if(train.series==Series::JR205)return {eye.x+(train.yate25()?-.02:.072),.747*train.halfWidth()/1.65,3.067};
    // A forward driving posture opens the sight line past the desk.
    if(outing && train.commuter() && !train.jnrLocal()){
        // Leave the whole dial above the phone controls in a deep
        // instrument hood. Newer cars have a lower desk and wider glass.
        bool deep=train.series==Series::JNR103 || train.series==Series::JNR201;
        eye.x+=deep?.139:.41;
        eye.z+=.065;
    }
    if(train.series==Series::Rapit)eye.z-=.116;
    // Look through the left facet, clear of the emergency door post.
    if(train.shima())eye.y=.693;
    if(train.series==Series::WhiteSonic || train.azusa() || train.series==Series::ShikiShima || train.series==Series::E259)
        eye.y=.385*train.halfWidth()/1.65;
    if(train.loft()){eye.z+=.071;eye.y=.22;}
    if(train.category()==Group::Local){
        if(train.series==Series::KiHa40)eye.x+=.142;
        if(train.series==Series::JNR103||train.series==Series::KiHa40)eye.y=.797;
        if(train.series==Series::JNR201)eye.y=.406;
        eye.z=3.046;
    }
    if(!rear && train.steam())eye={-train.nose()-1.246,1.066,3.146};
    return eye;
}
Camera Journey::camera()const {
    Frame f=car(0);
    if(direction<0 && (view==View::Driver || view==View::Chase || view==View::Trackside || view==View::Fly)){
        f=car(train.cars-1);
        f.origin=f.point({-train.length(),0,0});
        f.forward=f.forward*(-1);f.left=f.left*(-1);
    }
    V dir{std::cos(yaw)*std::cos(tilt),std::sin(yaw)*std::cos(tilt),std::sin(tilt)};
    V eye=foot+V{0,0,1.58};
    if(view==View::Fly){
        // A bounded local flight volume follows the selected train even
        // while the streamed corridor changes coordinate origin.
        auto position=f.point(drone);
        auto gaze=f.forward*dir.x+f.left*dir.y+f.up*dir.z;
        const double at=displayMotion().position+drone.x;
        if(const double blend=enclosed(line,at);blend>0){
            const auto tube=track(at,line);
            const auto confined=inBore(tube,drone.y,drone.z);
            const auto focus=f.point({-flyAim(line,train),0,1.8});
            const auto original=(focus-position).unit();
            position=position+(confined-position)*blend;
            // Preserve the framing of the lead car as the camera moves
            // inwards. Leave the view alone if the player is looking away.
            const auto target=focus-position;
            const double lock=std::clamp((.48-(original-gaze).norm())/.28,0.,1.);
            const double distance=std::clamp((target.norm()-3.)/6.,0.,1.);
            gaze=(gaze+(target.unit()-original)*(lock*lock*(3.-2.*lock)*distance)).unit();
        }
        return {position,position+gaze,lens};
    }
    if(view==View::Walk){
        if(!onboard && !line)return {eye,eye+dir,70};
        f=car(walkCar);
    }
    if(view==View::Driver)eye=driverEye(train,direction<0,line&&line->outing);
    if(view==View::Seat)eye=train.commuter()?V{train.door()-2.41,-1.05,2.47}:
        train.rearBoarding()?V{train.door()+3.06,.99,2.56}:V{train.door()-3.06,.99,2.56};
    if(view==View::Seat && train.freight())eye={-train.nose()+.582,.713,3.037+train.cabRise()};
    if(view==View::Seat && train.locomotive() && !train.freight()){
        f=car(1);
        eye={train.cars==2?-train.length()+7.105:-4.231,.96,2.511};
    }
    if(view==View::Seat && deck){
        f=car(grandHikariSet(train)?6:1);
        double centre=grandHikariSet(train)?-train.length()*.5:deckBay(train,splitRows(train)/2);
        eye={centre+.08,.82,deck==1?3.26:1.574};
    }
    if(view==View::Seat && seatCar>=0){
        f=car(seatCar);eye=chosenEye;
    }
    if(view==View::Chase || view==View::Design) {
        V focus=f.point({train.locomotive()?-8.9:view==View::Design?-8.:-5.,0,1.65});
        if(train.locomotive() && view==View::Design)return {f.point({8.9,10.8,3.16}),f.point({-7.15,0,1.982}),56};
        if(view==View::Design)return {focus+dir*21.,focus,49.};
        const double at=displayMotion().position,blend=enclosed(line,at);
        V position=focus+(f.forward*dir.x+f.left*dir.y+f.up*dir.z)*(25.-3.*blend);
        if(blend>0){
            auto frame=track(at-(train.locomotive()?8.9:5.)+dir.x*22.,line);
            const auto p=position-frame.origin;
            auto component=[&](V axis){return p.x*axis.x+p.y*axis.y+p.z*axis.z;};
            const auto safe=inBore(frame,component(frame.left),component(frame.up));
            position=position+(safe-position)*blend;
        }
        const double open=line&&line->outing?34.:43.;
        return {position,focus,std::lerp(open,56.,blend)};
    }
    if(view==View::Trackside) {
        double marker=direction>0?std::floor((run.position+19)/100)*100+62:
            std::ceil((run.position-train.trainLength()-.55-19)/100)*100-62;
        V pos=track(marker,line).point({0,line?-4.18:-6.,1.75});
        pos.y+=offset;
        const auto aim=f.point({-8,0,1.6});
        return {pos,aim,24+29*std::clamp(1.-(pos-aim).norm()/36.,0.,1.)};
    }
    // Keep the whole image of a window or instrument fixed to the car,
    // including its up direction on gradients. Only player input can move
    // the eye relative to the cabin.
    return {f.point(eye),f.point(eye+dir),view==View::Driver?76.:72.,f.up};
}
const char* Journey::hint()const {
    if(view==View::Design)return "Choose your train";
    if(assist)return "Boarding";
    if(run.position>length()-2 && run.speed<.05)return "End of test line   ·   R  Return to station";
    if(!onboard && view!=View::Walk)return "E  Back to platform     C  Choose train";
    if(!onboard)return "E  Walk aboard     C  Choose train     WASD  Walk";
    if(view==View::Seat && train.splitLevel() && train.cars>=3){
        if(deck==1)return "Upper deck     2   Go downstairs";
        if(deck==2)return "Lower deck     2   Front car";
        return "Front car     2   Go upstairs";
    }
    if(view==View::Walk)return "E  Drive     2  Window seat     O  Doors";
    return "↑  Power     ↓  Brake     A  Auto     H  Horn";
}
}
