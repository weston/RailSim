#include "Parcels.h"
#include "CabDetail.h"
#include "NumberPlate.h"
#include "CoachPanes.h"

namespace rail::parcel {
namespace {
constexpr double pilotX=-.394,curve=.218,eave=3.476,baseGlass=2.722,brow=3.446;
double arch(double y){
    double v=std::clamp((std::abs(y)-1.135)/.515,0.,1.);
    return eave+.316*std::sqrt(1.-v*v);
}
}
V point(double y,double z,double lift){
    const double r=std::max(0.,std::abs(y)-(1.65-curve));
    double shoulder=curve-std::sqrt(std::max(0.,curve*curve-r*r));
    double screen=.172*std::max(0.,z-2.574)+.171*std::max(0.,z-eave);
    return {pilotX-shoulder-.009*y*y-screen+lift,y,z};
}
namespace {
V normal(double y,double z){
    return (point(y+.0001,z)-point(y-.0001,z)).cross(point(y,z+.0001)-point(y,z-.0001)).unit();
}
void cab(Model& m,const Spec& s){
    constexpr double levels[]={1.001,1.213,1.668,2.574,baseGlass-.043,baseGlass,brow,eave};
    const double length=s.nose();
    for(int k:{-1,1}){
        auto width=[&](int i){
            if(i<=2)return .056*i*k;
            if(i<=24)return k*(.112+(1.36-.112)*(i-2)/22.);
            if(i<=26)return k*(1.36+.036*(i-24));
            return k*(1.65-curve+curve*std::sin((i-26)*pi/16.));
        };
        for(int i=0;i<34;i++){
            double a=width(i),b=width(i+1);
            if(a>b)std::swap(a,b);
            for(int j=0;j<7;j++){
                Surface mat=j==0?Alloy:j==1?Body:j==5 && i>=2 && i<24?Glazing:
                            j>=4 && i<=32?Seal:Paint;
                double lo=levels[j],hi=levels[j+1];
                V p=point(a,lo),q=point(b,lo),r=point(b,hi),t=point(a,hi);
                m.smooth(mat,p,q,r,t,normal(a,lo),normal(b,lo),normal(b,hi),normal(a,hi));
            }
            const double za=arch(a),zb=arch(b);
            const V p=point(a,za),q=point(b,zb);
            V r=point(a,eave),t=point(b,eave);
            if(za<=eave+.0001)m.triangle(Paint,r,t,q);
            else if(zb<=eave+.0001)m.triangle(Paint,r,t,p);
            else m.smooth(Paint,r,t,q,p,normal(a,eave),normal(b,eave),normal(b,zb),normal(a,za));
            auto n=[](double y){return V{0.,std::clamp((std::abs(y)-1.135)/.515,0.,1.)*(y<0?-.6136:.6136),
                    (arch(y)-eave)/.316}.unit();};
            m.smooth(Paint,p,q,{-length,b,zb},{-length,a,za},n(a),n(b),n(b),n(a));
            if(i<30){
                m.beam(Seal,r+V{.031,0,0},t+V{.031,0,0},.094,.042);
                m.beam(Body,r+V{.038,0,.018},t+V{.038,0,.018},.092,.014);
            }
        }
        const double y=1.65*k;
        for(int j=0;j<7;j++){
            const double z=levels[j],h=levels[j+1];
            V u=point(y,z),v=point(y,h);
            const double aft=-length+.153;
            Surface paint=j==0?Alloy:j==1?Body:Paint;
            if(j<4)m.quad(paint,u,v,{-length,y,h},{-length,y,z});
            else{
                const V p={aft,y,z},q={aft,y,h},r={-length,y,z},t={-length,y,h};
                m.quad(j==5?Glazing:Seal,u,v,q,p);
                m.quad(Paint,p,q,t,r);
            }
        }
        m.box(Seal,{-length+.153,y,3.063},{.056,.035,.794});
        m.box(Seal,{-length+.154,y,3.47},{.057,.035,.032});
        for(double z:{2.703,3.462}){
            m.box(Seal,{-1.677,k*1.65,z},{1.719,.031,.037});
            m.box(Silver,{-1.677,k*1.667,z},{1.706,.013,.011});
        }
        m.box(Seal,{-1.713,y,3.079},{.035,.037,.729});
        V handle={-length+.248,k*1.679,2.78};
        m.box(Iron,handle,{.058,.041,.137});
        m.box(Silver,handle+V{0,k*.022,0},{.024,.016,.121});
    }
    m.box(Console,{-1.368,0,3.588},{1.384,3.04,.213});
    m.box(Iron,{-2.092,0,3.633},{.186,3.038,.244});
    m.box(Seal,{-2.157,0,3.489},{.042,3.036,.052});
    // Stop the demister shelf at the back of the instruments. It
    // otherwise covers the bottom half of the two analogue dials.
    m.box(Seal,{-.931,0,2.642},{.836,3.184,.136});
    m.box(CabSlate,{-.936,0,1.918},{.926,2.961,1.375});
}

// Inset rectangular lights. Four white lamps face the direction of
// travel. The red markers live in the outer halves of the two lower banks.
void lens(Model& m,V center,double w,double h,double radius,Surface mat){
    auto pt=[&](int j){
        const int i=j/5;
        double a=pi*.5*(i-2)+pi*.125*(j%5);
        return center+V{0,(i==1 || i==2?1:-1)*(w*.5-radius)+radius*std::cos(a),
                         (i>=2?1:-1)*(h*.5-radius)+radius*std::sin(a)};
    };
    for(int j=0;j<20;j++)m.triangle(mat,center,pt(j),pt((j+1)%20));
}

void lights(Model& m,int k,bool rear){
    V p=point(k*.988,1.953,.042);
    m.box(CabSlate,p-V{.044,0,0},{.071,.742,.308});
    lens(m,p,.784,.352,.055,Alloy);
    lens(m,p+V{.007,0,0},.723,.301,.043,Shell);
    lens(m,p+V{.013,0,0},.681,.263,.037,Iron);
    lens(m,p+V{.016,0,0},.651,.244,.034,Seal);
    for(bool red:{false,true}){
        V c=p+V{.023,k*(red?.157:-.157),0};
        bool on=red==rear;
        lens(m,c,.267,.182,.041,red?Carmine:Alloy);
        V face=c+V{.004,0,0};
        lens(m,face,.232,.154,.032,on?red?RedLight:Light:red?Rubber:Iron);
        if(on)m.lamps.push_back({face,.097});
        for(int i=-3;i<=3;i++)m.box(red?Carmine:Silver,c+V{.007,.027*i,0},{.004,.002,.143});
    }
    V q=point(0,3.612,.04);
    if(k>0){
        m.box(CabSlate,q-V{.089,0,0},{.231,.668,.311});
        m.box(Seal,q+V{.034,0,0},{.027,.611,.239});
        m.box(Body,q+V{.006,0,.163},{.363,.712,.031});
    }
    V c=q+V{.057,.146*k,0};
    m.tube(Silver,c-V{.011,0,0},c,.103,18);
    m.tube(Iron,c,c+V{.006,0,0},.086,18);
    m.tube(rear?Alloy:Light,c+V{.005,0,0},c+V{.012,0,0},.078,18);
    if(!rear)m.lamps.push_back({c+V{.012,0,0},.069});
    // The amber cheek lenses sit in raised castings.
    c=point(k*.975,3.568,.086);
    m.tube(Paint,c-V{.115,0,0},c,.098,20);
    m.tube(Silver,c,c+V{.011,0,0},.086,18);
    m.tube(Rubber,c+V{.009,0,0},c+V{.014,0,0},.073,18);
    m.tube(rear?Iron:Yellow,c+V{.012,0,0},c+V{.021,0,0},.044,16);
}

void emblem(Model& m,bool rear){
    numberPlate(m,point(.82,2.442,.037),{1,0,0},{0,1,0},rear?"Mc250-4":"Mc250-3",.128,Iron,Paint,false);
    V p=point(0,2.134,.141);
    m.box(Iron,p-V{.109,0,0},{.112,.257,.574});
    for(int j=0;j<40;j++){
        auto at=[&](int n,double d,double x){
            double a=n*pi/20.;
            return p+V{x,(.446+d)*std::cos(a),(.303+d)*std::sin(a)};
        };
        m.quad(Zinc,at(j,.014,-.084),at(j+1,.014,-.084),at(j+1,.014,0),at(j,.014,0));
        m.quad(Silver,at(j,0,.011),at(j+1,0,.011),at(j+1,.014,0),at(j,.014,0));
        m.triangle(Shell,p+V{.011,0,0},at(j,0,.011),at(j+1,0,.011));
    }
    numberPlate(m,p+V{.017,0,.033},{1,0,0},{0,1,0},"KAI",.157,Body,Shell,false);
    numberPlate(m,p+V{.016,0,-.124},{1,0,0},{0,1,0},"EXPRESS",.057,CabBlue,Shell,false);
    for(int k:{-1,1}){
        m.box(Body,{pilotX+.037,.881*k,1.464},{.113,.884,.314});
        m.box(CabBlue,{pilotX+.094,.881*k,1.588},{.017,.884,.028});
        for(double d:{.477,1.184})m.box(Iron,{pilotX+.103,d*k,1.368},{.051,.036,.173});
        m.box(Iron,{pilotX+.046,k*.612,1.648},{.028,.047,.171});
    }
    m.tube(Iron,{pilotX+.077,-.479,1.397},{pilotX+.077,.479,1.397},.016,8);
}

void skirt(Model& m){
    // The shield narrows to a straight bottom, with an open pocket
    // around the coupler. A pair of air hoses returns to the low edge.
    for(int k:{-1,1}){
        auto p=[&](double d,double z){return V{pilotX+.019,d*k,z};};
        V a=p(.317,1.001),b=p(1.606,1.001),c=p(1.252,.269),d=p(.317,.269);
        m.quad(CabSlate,d,c,b,a);
        m.box(CabSlate,p(.157,.389)-V{.044,0,0},{.092,.32,.241});
        m.quad(CabSlate,b,c,{-1.167,c.y,.269},{-1.215,b.y,1.001});
        m.beam(Iron,d,c,.018,.017);m.beam(CabSlate,b,c,.024,.017);
        m.box(Iron,p(.319,.757)-V{.258,0,0},{.519,.033,.499});
        m.box(Iron,p(.154,.893)-V{.504,0,0},{.209,.329,.448});
        for(double y:{.478,1.097}){
            m.tube(Seal,p(y,.902),p(y,.902)+V{.024,0,0},.019,7);
            m.tube(Zinc,p(y,.902)+V{.022,0,0},p(y,.902)+V{.035,0,0},.013,7);
        }
        m.tube(Iron,p(.737,.747),p(.737,.747)+V{.069,0,0},.079,13);
        m.tube(Silver,p(.737,.747)+V{.068,0,0},p(.737,.747)+V{.137,0,0},.061,13);
        m.tube(Alloy,p(.737,.747)+V{.08,0,0},p(.897,.798)+V{.068,0,0},.018,7);
        auto at=[&](int j){
            double t=j/15.;
            return p(.737*(1.-t*t)+.104*t,.747-.279*std::sin(t*pi)-.365*t)+V{.123*(1.-t)+.114*std::sin(t*pi),0,0};
        };
        for(int j=0;j<15;j++)m.tube(j==1||j==13?Iron:Rubber,at(j),at(j+1),j==1||j==13?.037:.029,8);
    }
    m.box(Iron,{-.386,0,.815},{.542,.259,.217});
    m.box(Iron,{-.174,0,.829},{.289,.366,.256});
    m.box(Seal,{-.025,-.052,.827},{.017,.261,.142});
    m.box(Zinc,{-.087,.157,.827},{.185,.109,.287});
    m.tube(CabSlate,{-.079,-.152,.711},{-.079,-.152,.951},.074,12);
    m.tube(Silver,{-.084,.114,.706},{-.084,.114,.978},.044,12);
    m.box(Rubber,{-.282,0,.582},{.231,.426,.074});
}
}

void nose(Model& m,const Spec& s,bool rear){
    cab(m,s);
    for(int k:{-1,1})lights(m,k,rear);
    emblem(m,rear);
    skirt(m);
}

void door(Model& m,int k,double d){
    // The door origin of a moving leaf is x=0 until the first pose.
    panes::Field g;
    g.light(d,2.702,.408,.94,.079);
    g.build(m,k,Paint,CabSlate,[](double){return 1.65;},d-crewHalf,d+crewHalf,1.246,3.281,{},.076,0.,.019);
    for(int j=0;j<12;j++){
        const double step=crewHalf/6.;
        double a=j*step-crewHalf,b=a+step;
        auto band=[&](double x){return V{-d-x,k*1.654,1.94+.164*x};};
        m.quad(Body,{-d-a,k*1.654,1.247},{-d-b,k*1.654,1.247},band(b),band(a));
    }
    m.box(Alloy,{-d+.229,k*1.684,2.131},{.143,.04,.024});
    m.box(Iron,{-d+.278,k*1.659,2.095},{.046,.024,.132});
    for(double x:{-d-.321,-d+.321})m.box(Seal,{x,k*1.65,2.267},{.012,.018,2.042});
}
}
