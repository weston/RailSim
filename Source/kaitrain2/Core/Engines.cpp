#include "Engines.h"
#include "Janney.h"
#include <algorithm>
namespace rail {
namespace {
double radiusRodLength(double pin,double radius){
    const auto pivot=rockerBearing(pin,radius,1);
    return std::hypot(valveCenter-pivot.x,radius+valveHeight+leverHigh-(pivot.z-rockerPin+diePin));
}
}
std::vector<Mechanism> mechanism(const Spec& s,Car role,int car){
    if(role==Car::Coach && s.helper(car))return mechanism(ridePreset(Series::C57),Car::Lead,0);
    std::vector<Mechanism> list;
    const bool wagon=s.freight() && role!=Car::Lead && !(s.series==Series::M250 && role==Car::Tail);
    const bool plain=(wagon && !(s.kintaro() && car==1 && role==Car::Coach)) || s.steam() || s.series==Series::JNR103 || s.series==Series::KiHa40 || s.series==Series::DD51;
    const auto centre=s.steam() && role==Car::Lead?WheelCentre::Spokes:plain?WheelCentre::Plain:WheelCentre::Disc;
    auto axle=[&](double x,double r=.43){list.push_back({Part::Axle,x,r,0,0,centre});};
    if((s.swallow() && role==Car::Tail) || (s.imperial() && (car==1 || role==Car::Tail))){
        auto a=axles(s,role,car);
        for(int j:{0,2}){
            axle(a[j]);axle((a[j]+a[j+1])*.5);axle(a[j+1]);
        }
    }else if(s.aichi()){
        if(role==Car::Lead){
            // DT113 driving pairs with the closer TR106A carrying
            // wheels under the centre cab.
            for(double d:{3.43,9.,14.57}){
                double pitch=d==9.?.8:1.1;
                axle(-d+pitch);
                axle(-d-pitch);
            }
        }else for(double x:axles(s,role,car))axle(x,.405);
    }else if(s.kintaro()){
        bool motor=role==Car::Lead || (role==Car::Coach && car==1);
        for(double x:axles(s,role,car))axle(x,motor?.56:.405);
    }else if(s.momotaro()){
        if(role==Car::Lead){
            for(double d:{3.7,9.1,14.5})for(double x:{1.25,-1.25})axle(x-d,.56);
        }else for(double x:axles(s,role,car))axle(x,.405);
    }else if(s.railCargo()){
        const int index=role==Car::Lead?0:role==Car::Coach?car:15;
        bool powered=s.parcelMotor(index);
        for(double x:axles(s,role,index))list.push_back({Part::Axle,x,powered?.43:.405,0,0,WheelCentre::Disc});
    }else if(s.nanatsu()){
        // DF200-7000 on three powered trucks. Each Series 77 trailer
        // has its own four smaller wheels per side on TR407K frames.
        const auto x=axles(s,role);
        if(role==Car::Lead){
            for(double d:{x[0],x[1],1.15-s.length()*.5,-1.15-s.length()*.5,x[2],x[3]})axle(d,.455);
        }else for(double d:x)axle(d,.405);
    }else if(s.jnrLocal()){
        const double r=s.yate70() && role==Car::Coach && s.localMotor(car)?.455:.43;
        for(double x:axles(s,role,car))axle(x,r);
    }else if(s.articulated()){
        // Each car owns the axle pair beneath its trailing end. Only the
        // leading cab needs an extra pair at the nose. Both VSE ends run on
        // smaller wheels to leave room under the observation seats.
        const auto x=axles(s,role);
        const double front=s.vse()?.381:.43;
        if(role==Car::Lead){axle(x[0],front);axle(x[1],front);}
        const double r=role==Car::Tail?front:.43;
        axle(x[2],r);axle(x[3],r);
    }else if(role!=Car::Lead || !s.locomotive() || s.series==Series::M250){
        const double r=s.sonic()?.405:s.k47()?.455:s.eastI() && role==Car::Coach && car==2?.41:s.kintetsu()?.44:.43;
        for(double x:axles(s,role,car))axle(x,r);
    }else if(s.steam()){
        auto g=steamLayout(s.series);
        for(int i=0;i<g.pilot;i++)axle(g.pilotX(i),g.pilotRadius);
        const bool box=s.bodySeries()==Series::D51 || s.series==Series::C57 || s.bodySeries()==Series::C58 || s.series==Series::C62;
        for(int i=0;i<g.drivers;i++){
            auto style=box?(i==1?WheelCentre::MainBox:WheelCentre::Box)
                :(i==1?WheelCentre::MainSpokes:WheelCentre::Spokes);
            list.push_back({Part::Driver,-g.first-i*g.spacing,g.radius,0,0,style});
        }
        for(int i=0;i<g.trailing;i++)axle(g.trailingX(i),g.trailingRadius);
        if(s.series!=Series::C11)for(double x:g.tenderX(s))axle(x,g.tenderRadius);
        for(int side:{-1,1}){
            double pin=-g.first-g.spacing,link=slideCenter-pin;
            list.push_back({Part::CouplingRod,-g.first,g.radius,side,(g.drivers-1)*g.spacing});
            list.back().bearings=g.drivers;
            list.push_back({Part::ConnectingRod,pin,g.radius,side,link});
            list.push_back({Part::Piston,pin,g.radius,side,link});
            double pitch=rockerBearing(pin,g.radius,side).x-pin;
            list.push_back({Part::ReturnCrank,pin,g.radius,side});
            list.push_back({Part::EccentricRod,pin,g.radius,side,std::hypot(pitch,.416-rockerPin)});
            list.push_back({Part::ExpansionLink,pin,g.radius,side,rockerTip});
            const double reach=radiusRodLength(pin,g.radius);
            list.push_back({Part::RadiusRod,pin,g.radius,side,reach});
            list.push_back({Part::Valve,pin,g.radius,side});
            list.push_back({Part::CombinationLever,pin,g.radius,side,leverLow+leverHigh});
            list.push_back({Part::UnionLink,pin,g.radius,side,unionLength});
        }
        for(auto& p:list)if(p.kind!=Part::Axle){
            p.crank=g.stroke*.5;
            p.bore=g.bore;
        }
    }else if(s.bodySeries()==Series::EH500){
        for(double start:{0.,-s.length()/2})for(double x:{-1.54,-3.58,-7.92,-9.96})axle(start+x);
    }else{
        for(double centre:{-2.96,-s.length()/2,-s.length()+2.96})
            for(double x:{-1.09,1.09})axle(centre+x);
    }
    return list;
}
namespace {
Frame valvePose(const Mechanism& part,double angle,V pin){
    const double r=part.radius;
    const V center{part.x,part.side*1.343,r};
    const double c=std::cos(angle),s=std::sin(angle);
    pin.y=center.y;
    if(part.kind==Part::ReturnCrank)return {pin,{c,0,-s},{0,1,0},{s,0,c}};
    const V eccentric=center+V{s,0,c}*eccentricity;
    const V bearing=rockerBearing(part.x,r,part.side);
    // Intersection of the two circles centred on the return pin and
    // the fixed trunnion. Choose the lower intersection on both sides
    // for a continuous stroke, even at dead centre or in reverse.
    const double pitch=bearing.x-center.x, rise=bearing.z-center.z-rockerPin;
    const double rodSquared=pitch*pitch+rise*rise;
    V axis=bearing-eccentric;
    double d=axis.norm();
    axis=axis*(1./d);
    double along=(d*d+rodSquared-rockerPin*rockerPin)/(2.*d);
    double down=std::sqrt(std::max(0.,rodSquared-along*along));
    const V bottom=eccentric+axis*along+V{axis.z,0,-axis.x}*down;
    auto between=[](V p,V q){
        const V u=(q-p).unit();
        return Frame{p,u,{0,1,0},{-u.z,0,u.x}};
    };
    if(part.kind==Part::EccentricRod)return between(eccentric,bottom);
    Frame rocker=between(bottom,bearing);
    if(part.kind==Part::ExpansionLink)return rocker;
    // Piston valve with inside admission. The die is below the fixed
    // pivot for forward running. The union link takes its other input
    // from the piston crosshead. Both constrain the combination lever.
    const V die=rocker.point({diePin,0,0});
    const double main=slideCenter-part.x,dz=pin.z-r;
    const V slide{pin.x+std::sqrt(main*main-dz*dz),0,r};
    const V anchor=crossPin(slide,part.side);
    const double spindle=r+valveHeight;
    const double length=radiusRodLength(part.x,r);
    // Solve the horizontal closure error for sin(lever tilt). The two
    // square roots are the horizontal projections of the rigid links.
    // Five bounded Newton steps give sub-micron closure on every set.
    double u=0.;
    for(int i=0;i<5;i++){
        const double c=std::sqrt(1.-u*u);
        const double up=spindle+leverHigh*c-die.z;
        const double down=spindle-leverLow*c-anchor.z;
        const double a=std::sqrt(length*length-up*up);
        const double b=std::sqrt(unionLength*unionLength-down*down);
        const double span=leverHigh+leverLow;
        const double gap=die.x+a-anchor.x-b-span*u;
        const double slope=(up*leverHigh/a+down*leverLow/b)*u/c-span;
        u=std::clamp(u-gap/slope,-.72,.72);
    }
    const V axisUp{u,0,std::sqrt(1.-u*u)};
    const double rodRise=spindle+axisUp.z*leverHigh-die.z;
    const V top=die+V{std::sqrt(length*length-rodRise*rodRise),0,rodRise};
    const V valve=top-axisUp*leverHigh;
    const V bottomPin=valve-axisUp*leverLow;
    if(part.kind==Part::RadiusRod)return between(die,top);
    if(part.kind==Part::CombinationLever)return between(bottomPin,top);
    if(part.kind==Part::UnionLink)return between(anchor,bottomPin);
    return {valve};
}
}
Frame Mechanism::pose(double distance)const{
    auto rotate=[](V o,double angle){
        double c=std::cos(angle),s=std::sin(angle);
        return Frame{o,{c,0,-s},{0,1,0},{s,0,c}};
    };
    double angle=distance/radius;
    if(kind==Part::Axle || kind==Part::Driver)return rotate({x,0,radius},angle);
    // The two cranks are quartered. The piston follows the exact projection
    // of a fixed-length connecting rod onto the horizontal crosshead guide.
    angle+=side<0?pi/2:0.;
    V pin{x+crank*std::cos(angle),side*(kind==Part::CouplingRod?1.047:1.184),radius-crank*std::sin(angle)};
    if(kind==Part::CouplingRod)return {pin};
    if(kind>=Part::ReturnCrank)return valvePose(*this,angle,pin);
    double a=std::asin((pin.z-radius)/length);
    if(kind==Part::ConnectingRod)return rotate(pin,a);
    return {{pin.x+length*std::cos(a),pin.y,radius}};
}
Model Mechanism::mesh()const{
    Model m;
    if(kind==Part::Axle){
        m=buildAxle(centre);
        for(auto& pair:m.meshes)for(auto& v:pair.second.vertices){
            v.x*=float(radius/.43);v.z*=float(radius/.43);
        }
    }else if(kind==Part::Driver){
        return buildDrivers(centre,radius,crank);
    }else return motionSteel(*this);
    return m;
}
namespace {
void lamp(Model& m,V p,double r,bool tail=false){
    m.tube(Paint,p,p+V{.162,0,0},r*1.3,32);
    m.tube(Stripe,p+V{.16,0,0},p+V{.214,0,0},r*1.086,32);
    m.tube(tail?RedLight:Light,p+V{.213,0,0},p+V{.223,0,0},r,32);
}
void steps(Model& m,double x,double y){
    for(int i=0;i<4;i++)m.box(Alloy,{x,y,.4+i*.223},{.594,.176,.049});
    for(double dx:{-.273,.273})m.box(Iron,{x+dx,y,.732},{.042,.142,.726});
}
void coal(Model& m,double x,double span,double z){
    for(int i=0;i<104;i++){
        double a=(i*43%107)/106.-.5,b=(i*67%109)/108.-.5;
        V p{x+span*.89*a,b*1.973,z-.653*b*b-.42*a*a};
        m.tube(i%6?Rubber:Iron,p,p+V{.117*std::sin(i),.08,.159},.161+i%4*.032,5);
    }
}
}
Model buildSteam(const Spec& s,bool movingHandle,Model* chassis,Model* cover,bool helper){
    Model m;
    // Leave the frame-mounted cylinders and guide bars with the rods
    // when the works crane lifts the boiler and cab.
    Model& frame=chassis?*chassis:m;
    auto g=steamLayout(s.series);
    double L=s.nose(),length=s.length(),r=g.barrel,h=2.425+r*.25,w=s.halfWidth();
    bool tank=s.series==Series::C11;
    double end=tank?L+3.14:L+2.65;
    frame.box(Iron,{-(end+.41)*.5,0,1.095},{end-.41,1.29,.457});
    frame.box(Paint,{-.551,0,1.058},{.484,2.64,.386});
    const double link=length+(s.tandem()?.357:s.gap()*.5);
    knuckle(frame,-link,-1);
    trainPipe(frame,-length,-1,.522);
    frame.tube(Iron,{-length-.041,-1.064,1.081},{-length-.041,1.064,1.081},.018,8);
    frame.tube(Iron,{-length-.041,-.167,1.081},{-link+.181,-.018,1.047},.016,7);
    steamBoiler(m,s);
    steamCylinders(frame,g,cover);
    for(int k:{-1,1}){
        double y=w*k;
        if(s.series!=Series::Yamaguchi){
            m.box(Paint,{-L*.5-.195,k*1.073,1.724},{L-.529,.643,.118});
            m.box(Silver,{-L*.5-.241,k*1.398,1.732},{L-.647,.019,.052});
        }
        m.tube(Iron,{-1.35,k*(r+.077),h+.147},{-L,k*(r+.077),h+.147},.03);
        for(double x=1.57;x<L;x+=.66)m.tube(Silver,{-x,k*r,h+.147},{-x,k*(r+.11),h+.147},.018,7);
        for(int j=0;j<3;j++)m.tube(j==2?Stripe:Iron,{-2.17,k*(r+.051),1.95+j*.097},{-L,k*(r+.051),1.95+j*.097},.036);
        if(!s.degoichi()){
            for(double x:{-.584,-1.491})frame.tube(Alloy,{x,k*1.186,1.161},{x,k*1.186,2.136},.031);
            frame.tube(Silver,{-.584,k*1.186,2.136},{-1.491,k*1.186,2.136},.025);
            lamp(frame,{-.517,k*.913,1.342},.082,true);
        }
        if(tank){
            m.box(Paint,{-L*.691,k*.92,2.228},{L*.577,.827,1.133});
            for(double z:{1.751,2.744})m.tube(Alloy,{-L,k*1.339,z},{-L*.404,k*1.339,z},.021);
            m.tube(Iron,{-L*.67,k*1.056,2.791},{-L*.67,k*1.056,2.877},.151,16);
        }
        // Cab side windows and open threshold.
        m.box(Paint,{-L-.481,y,1.781},{.955,.06,1.06});
        m.box(Paint,{-L-.481,y,3.644},{.955,.06,.75});
        m.box(Glazing,{-L-.478,y,2.787},{.908,.044,.971});
        m.box(Paint,{-L-2.414,y,2.621},{.367,.062,2.821});
        m.box(Paint,{-L-1.597,y,3.663},{1.277,.062,.686});
        if(k<0){
            m.box(Paint,{-L-1.597,y,1.781},{1.266,.062,1.06});
            m.box(Glazing,{-L-1.597,y,2.805},{1.266,.032,1.016});
        }
        for(double dx:{.966,2.229})m.tube(Stripe,{-L-dx,y,1.251},{-L-dx,y,3.415},.027);
        m.box(Paint,{-L,k*.764,2.024},{.09,1.391,1.53});
        m.box(Glazing,{-L,k*1.059,3.232},{.052,.643,.872});
        m.box(Paint,{-L,k*.363,3.326},{.109,.763,1.422});
        m.box(Paint,{-L,k*1.417,3.392},{.103,.114,1.344});
        steps(m,-L-1.6,y*.95);
    }
    m.box(BoilerBlack,{-L-1.338,0,1.208},{2.791,w*2,.08});
    m.box(Alloy,{s.door(),(1.79+w)/2,1.243},{1.251,1.79-w,.048});
    m.box(Paint,{-L-1.25,0,3.84},{2.73,w*2,.346});
    m.box(Paint,{-L-2.599,0,2.561},{.084,w*2,2.671});
    double start=tank?L+2.61:L+2.908,span=length-start-.166,mid=-start-span*.5;
    m.box(Paint,{mid,0,1.672},{span,2.65,1.489});
    for(int k:{-1,1}){
        m.box(Paint,{mid,1.302*k,2.604},{span,.097,.544});
        if(s.series!=Series::Yamaguchi && s.series!=Series::Hitoyoshi)m.box(Stripe,{mid,k*1.359,1.89},{span,.018,.036});
        for(double x=.12;x<span;x+=.224)m.tube(Alloy,{-start-x,k*1.318,1.252},{-start-x,k*1.341,1.252},.018,6);
    }
    if(tank)coal(m,mid,span,2.718);
    steamDetails(m,s,frame,helper);
    steamCab(m,s,frame);
    backplate(m,s);
    if(!movingHandle)m.mount(regulator(),regulatorPose(s,Motion{}));
    return m;
}
}
