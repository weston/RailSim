#include "Engines.h"
#include <algorithm>
namespace rail {
// Axle counts follow the prototypes. Wheelbases are shortened to clear the
// tightly spaced workshop platform and the common-gauge driving trailer.
SteamLayout steamLayout(Series s){
    switch(s){
        case Series::C62:return {2,3,2,.875,1.98,4.78,1.035};
        case Series::C11:return {1,3,2,.69,1.56,3.51,.753};
        case Series::C57:return {2,3,1,.875,1.97,4.39,.824};
        case Series::C58:return {1,3,1,.76,1.72,3.86,.856};
        case Series::Mogul:return {1,3,0,.8,1.83,3.42,.749};
        case Series::Consolidation:return {1,4,0,.625,1.51,3.56,.85};
        default:return {1,4,1,.7,1.59,3.89,.96};
    }
}
std::vector<Mechanism> mechanism(const Spec& s,Car role){
    std::vector<Mechanism> list;
    auto axle=[&](double x,double r=.43){list.push_back({Part::Axle,x,r});};
    if(role!=Car::Lead || !s.locomotive() || s.series==Series::M250){
        for(double x:axles(s))axle(x);
    }else if(s.steam()){
        auto g=steamLayout(s.series);
        for(int i=0;i<g.pilot;i++)axle(-1.65-1.32*i,.398);
        for(int i=0;i<g.drivers;i++)list.push_back({Part::Driver,-g.first-i*g.spacing,g.radius});
        for(int i=0;i<g.trailing;i++)axle(-g.first-(g.drivers-1)*g.spacing-1.64-i*1.28,.424);
        if(s.series!=Series::C11)
            for(double x:{-s.nose()-3.55,-s.nose()-4.79,-s.length()+2.26,-s.length()+1.02})axle(x,.415);
        for(int side:{-1,1}){
            double pin=-g.first-g.spacing,link=-pin-3.12;
            list.push_back({Part::CouplingRod,-g.first,g.radius,side,(g.drivers-1)*g.spacing});
            list.push_back({Part::ConnectingRod,pin,g.radius,side,link});
            list.push_back({Part::Piston,pin,g.radius,side,link});
            double pitch=rockerBearing(pin,g.radius,side).x-pin;
            list.push_back({Part::ReturnCrank,pin,g.radius,side});
            list.push_back({Part::EccentricRod,pin,g.radius,side,std::hypot(pitch,.416-rockerPin)});
            list.push_back({Part::ExpansionLink,pin,g.radius,side,rockerTip});
            list.push_back({Part::RadiusRod,pin,g.radius,side,pitch+.04});
            list.push_back({Part::Valve,pin,g.radius,side});
        }
    }else if(s.series==Series::EH500){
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
    const V eccentric=center+V{s,0,c}*(r*.138);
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
    // The upper pin in this simplified fixed-cutoff gear drives the
    // valve spindle along its own guide above the main crosshead.
    const V tip=rocker.point({rockerTip,0,0});
    const double l=pitch+.04, dz=r+.498-tip.z;
    V valve=tip+V{std::sqrt(std::max(0.,l*l-dz*dz)),0,dz};
    if(part.kind==Part::RadiusRod)return between(tip,valve);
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
    double throwLength=.414*radius;
    V pin{x+throwLength*std::cos(angle),side*(kind==Part::CouplingRod?1.047:1.184),radius-throwLength*std::sin(angle)};
    if(kind==Part::CouplingRod)return {pin};
    if(kind>=Part::ReturnCrank)return valvePose(*this,angle,pin);
    double a=std::asin((pin.z-radius)/length);
    if(kind==Part::ConnectingRod)return rotate(pin,a);
    return {{pin.x+length*std::cos(a),pin.y,radius}};
}
Model Mechanism::mesh()const{
    Model m;
    if(kind==Part::Axle){
        m=buildAxle();
        for(auto& pair:m.meshes)for(auto& v:pair.second.vertices){
            v.x*=float(radius/.43);v.z*=float(radius/.43);
        }
    }else if(kind==Part::Driver){
        m.tube(Iron,{0,-.975,0},{0,.975,0},.145,20);
        for(int k:{-1,1}){
            auto pt=[&](double a,double r,double y){return V{r*std::cos(a),k*y,-r*std::sin(a)};};
            for(int i=0;i<64;i++){
                double a=i*pi/32,b=(i+1)*pi/32;
                for(double r:{radius,radius-.092})m.quad(r==radius?Silver:Iron,pt(a,r,.64),pt(b,r,.64),pt(b,r,.86),pt(a,r,.86));
                for(double y:{.64,.86})m.quad(Alloy,pt(a,radius,y),pt(a,radius-.092,y),pt(b,radius-.092,y),pt(b,radius,y));
                if(i%4==0)m.beam(Paint,pt(a,.103,.762),pt(a,radius-.06,.762),.073,.096);
            }
            V p=pt(k<0?pi/2:0.,radius*.414,0);
            // Cast crescent counterweight across the spokes opposite the pin.
            double start=(k<0?pi*1.5:pi)-.846;
            for(int i=0;i<15;i++){
                double a=start+i*.1128,b=a+.1128;
                double inner=radius*(.53+.334*std::pow((i-7.5)/7.5,2));
                double next=radius*(.53+.334*std::pow((i-6.5)/7.5,2));
                m.quad(Paint,pt(a,inner,.857),pt(a,radius-.085,.857),
                       pt(b,radius-.085,.857),pt(b,next,.857));
                m.quad(Iron,pt(a,inner,.857),pt(a,inner,.701),pt(b,next,.701),pt(b,next,.857));
            }
            m.tube(Paint,{0,k*.791,0},{0,k*.924,0},.21,24);
            m.tube(Iron,{0,k*.922,0},{0,k*.967,0},.162,18);
            m.tube(Alloy,{0,k*.964,0},{0,k*.982,0},.106,10);
            m.beam(Iron,{0,k*.891,0},p+V{0,k*.891,0},.171,.145);
            m.tube(Silver,p+V{0,k*.87,0},p+V{0,k*1.126,0},.105,24);
        }
    }else if(kind==Part::Piston){
        m.box(Alloy,{},{.275,.154,.212});
        m.tube(Silver,{0,0,0},{1.212,0,0},.054,18);
    }else if(kind>=Part::ReturnCrank){
        // Keep the separate planes of the return crank, reach rods and
        // rocker within the locomotive clearance. Pins span the gaps.
        auto boss=[&](V p,double r){
            m.tube(Alloy,p+V{0,-.077,0},p+V{0,.077,0},r,12);
            m.tube(Iron,p+V{0,side*.077,0},p+V{0,side*.095,0},r*.55,6);
        };
        if(kind==Part::ReturnCrank){
            V p{-.414*radius,0,.138*radius};
            m.beam(Alloy,{},p,.067,.096);
            boss({},.084);
            boss(p,.067);
        }else if(kind==Part::Valve){
            m.box(Alloy,{0,-side*.044,0},{.146,.163,.118});
            m.tube(Alloy,{0,-side*.107,0},{.856,-side*.107,0},.039,12);
            boss({},.056);
        }else if(kind==Part::ExpansionLink){
            for(double z:{-.043,.043})
                m.box(Iron,{length*.5,0,z},{length,.066,.037});
            for(double dx:{0.,rockerPin,rockerTip})boss({dx,0,0},dx==rockerPin?.076:.059);
        }else{
            double y=side*.051;
            m.box(Alloy,{length*.5,y,0},{length,.034,.062});
            m.box(Iron,{length*.5,y+side*.019,0},{length-.216,.006,.019});
        }
    }else{
        double x2=kind==Part::CouplingRod?-length:length;
        m.box(Alloy,{x2*.5,0,0},{length,.084,.122});
        m.box(Iron,{x2*.5,side*.044,0},{length-.32,.013,.042});
        for(double p:{0.,x2}){
            m.tube(Silver,{p,-.062,0},{p,.062,0},.135,20);
            m.tube(Iron,{p,0,0},{p,side*.098,0},.081,12);
        }
    }
    return m;
}
namespace {
void coupler(Model& m,double x){
    m.box(Iron,{x,0,.786},{.79,.36,.295});
    m.box(Alloy,{x,0,.808},{.36,.51,.214});
}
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
Model buildSteam(const Spec& s){
    Model m;
    auto g=steamLayout(s.series);
    double L=s.nose(),length=s.length(),r=g.barrel,h=2.425+r*.25,w=s.halfWidth();
    bool tank=s.series==Series::C11;
    double end=tank?L+3.14:L+2.65;
    m.box(Iron,{-(end+.41)*.5,0,1.095},{end-.41,1.29,.457});
    m.box(Paint,{-.551,0,1.058},{.484,2.64,.386});
    coupler(m,-length-.281);
    steamBoiler(m,s);
    for(int k:{-1,1}){
        double y=w*k;
        m.box(Paint,{-L*.5-.195,k*1.073,1.724},{L-.529,.643,.118});
        m.box(Silver,{-L*.5-.241,k*1.398,1.732},{L-.647,.019,.052});
        m.tube(Iron,{-1.35,k*(r+.077),h+.147},{-L,k*(r+.077),h+.147},.03);
        for(double x=1.57;x<L;x+=.66)m.tube(Silver,{-x,k*r,h+.147},{-x,k*(r+.11),h+.147},.018,7);
        for(int j=0;j<3;j++)m.tube(j==2?Stripe:Iron,{-2.17,k*(r+.051),1.95+j*.097},{-L,k*(r+.051),1.95+j*.097},.036);
        for(double x:{-.584,-1.491})m.tube(Alloy,{x,k*1.186,1.161},{x,k*1.186,2.136},.031);
        m.tube(Silver,{-.584,k*1.186,2.136},{-1.491,k*1.186,2.136},.025);
        lamp(m,{-.517,k*.913,1.342},.082,true);
        m.tube(Paint,{-1.476,k*1.184,g.radius},{-2.649,k*1.184,g.radius},.347,28);
        for(double dx:{1.502,1.677,2.449,2.61})
            m.tube(Iron,{-dx,k*1.184,g.radius},{-dx-.051,k*1.184,g.radius},.365,28);
        for(double z:{g.radius+.146,g.radius-.146})m.box(Iron,{-3.24,k*1.17,z},{1.4,.12,.072});
        m.tube(Iron,{-1.376,k*1.147,g.radius+.409},{-2.647,k*1.147,g.radius+.409},.175,18);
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
        m.box(Fabric,{-L-1.12,k*.948,1.815},{.491,.61,.145});
        m.box(Oak,{-L-1.325,k*.948,2.121},{.087,.619,.68});
    }
    m.box(Oak,{-L-1.338,0,1.219},{2.791,w*2,.102});
    m.box(Alloy,{s.door(),(1.79+w)/2,1.243},{1.251,1.79-w,.048});
    m.box(Paint,{-L-1.25,0,3.84},{2.73,w*2,.346});
    m.box(Paint,{-L-2.599,0,2.561},{.084,w*2,2.671});
    m.box(Iron,{-L-.109,0,1.808},{.212,1.08,.963});
    m.box(RedLight,{-L-.224,0,1.802},{.018,.697,.384});
    for(int i=-4;i<=4;i++)m.box(i%2?Light:Iron,{-L-.244,i*.079,1.755},{.024,.034,.316});
    double start=tank?L+2.61:L+2.908,span=length-start-.166,mid=-start-span*.5;
    m.box(Paint,{mid,0,1.672},{span,2.65,1.489});
    for(int k:{-1,1}){
        m.box(Paint,{mid,1.302*k,2.604},{span,.097,.544});
        m.box(Stripe,{mid,k*1.359,1.89},{span,.018,.036});
        for(double x=.12;x<span;x+=.224)m.tube(Alloy,{-start-x,k*1.318,1.252},{-start-x,k*1.341,1.252},.018,6);
    }
    if(tank)coal(m,mid,span,2.718);
    steamDetails(m,s);
    steamCab(m,s);
    return m;
}
}
