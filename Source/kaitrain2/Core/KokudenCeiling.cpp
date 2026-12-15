#include "Kokuden.h"
#include "NumberPlate.h"

namespace rail::kokuden {
// Each blade gets a rounded tip and a shallow twist. The hub and blades
// are the only parts of a fan that rotate.
Model rotor(){
    Model r;
    for(int j=0;j<3;j++){
        auto at=[&](int n,double k,double top){
            const double a=j*2*pi/3,t=n/14.,d=.028+.175*t;
            double x=d,y=-.038*t*t+.072*k*std::sqrt(1.-std::pow(2*t-1.,2));
            return V{x*std::cos(a)-y*std::sin(a),x*std::sin(a)+y*std::cos(a),
                .005*t+.003*top+.31*y*(1.-.78*t)};
        };
        for(int n=0;n<14;n++){
            for(int k:{-1,1}){
                auto edge=[&](int i,int h){return at(i,k,h);};
                r.quad(Enamel,edge(n,-1),edge(n+1,-1),edge(n+1,1),edge(n,1));
                auto face=[&](int i,int h){return at(i,-h,k);};
                // Omit a zero-area quad where the two edges meet.
                if(!n)r.triangle(Linen,face(0,0),face(1,k),face(1,-k));
                else if(n==13)r.triangle(Linen,face(13,k),face(14,0),face(13,-k));
                else r.quad(Linen,face(n,k),face(n+1,k),face(n+1,-k),face(n,-k));
            }
        }
    }
    r.tube(Linen,{0,0,-.031},{0,0,.058},.048,24);
    r.tube(Alloy,{0,0,-.034},{0,0,-.031},.032,24);
    return r;
}
namespace {
Model cage(){
    Model m;
    // A spun rim, concentric wire guard and eight radial supports.
    auto at=[](double a,double r,double z){return V{std::cos(a)*r,std::sin(a)*r,z};};
    auto ring=[&](Surface mat,double r,double z,double thick){
        for(int i=0;i<36;i++){
            double a=i*pi/18,b=(i+1)*pi/18;
            m.quad(mat,at(a,r-thick,z),at(b,r-thick,z),at(b,r+thick,z),at(a,r+thick,z));
            m.quad(mat,at(a,r,z-thick),at(b,r,z-thick),at(b,r,z+thick),at(a,r,z+thick));
        }
    };
    ring(Linen,.228,.042,.005);
    ring(Linen,.228,-.015,.0032);
    ring(Linen,.218,-.052,.0024);
    for(int j=1;j<=7;j++)ring(Enamel,.218-j*.022,-.052-.052*std::sin(j*pi/14.),.00176);
    for(int j=0;j<8;j++){
        double a=j*pi/4;
        V start=at(a,.065,.111);
        for(V end:{at(a,.228,.04),at(a,.228,-.016),at(a,.218,-.052),
                   at(a,.158,-.086),at(a,.085,-.104),at(a,.032,-.109)}){
            m.tube(Linen,start,end,.0027,5);
            start=end;
        }
    }
    m.tube(Enamel,{0,0,-.116},{0,0,-.103},.053,24);
    m.tube(CabBlue,{0,0,-.118},{0,0,-.115},.047,24);
    m.tube(Linen,{0,0,-.119},{0,0,-.118},.039,24);
    for(int j=0;j<3;j++){
        double a=j*2*pi/3;
        m.tube(CabBlue,at(a,.012,-.119),at(a,.012,-.12),.009,8);
    }
    m.tube(Body,{0,0,.04},{0,0,.054},.064,20);
    m.tube(Linen,{0,0,.054},{0,0,.16},.079,24);
    for(int j=0;j<16;j++){
        double a=j*pi/8;
        m.tube(Body,at(a,.078,.084),at(a,.078,.142),.004,6);
    }
    return m;
}

void fans(Model& m,double scale,bool separate){
    Model part=cage();
    if(!separate)part.mount(rotor(),{});
    double c=std::cos(fanTilt),v=std::sin(fanTilt);
    Model unit;
    unit.mount(part,Frame{{},{1,0,0},{0,c,v},{0,-v,c}});
    // Air intake and controls stay square to the headliner.
    unit.tube(Linen,{0,0,.129},{0,0,.227},.103,20);
    unit.tube(Body,{0,0,.204},{0,0,.276},.304,40);
    unit.tube(Linen,{0,0,.191},{0,0,.204},.314,40);
    unit.tube(Alloy,{0,0,.188},{0,0,.196},.266,40);
    for(int j=0;j<28;j++){
        double a=j*pi/14;
        V d{std::cos(a),std::sin(a),0},z{0,0,.184};
        unit.beam(Console,z+d*.139,z+d*.245,.016,.009);
    }
    // sizeBody will narrow the car later. Keep the fan circular.
    for(auto& [key,mesh]:unit.meshes)for(auto& p:mesh.vertices){p.y/=scale;p.ny*=scale;}
    for(int j=0;j<count;j++)m.mount(unit,{{-fanCentre(j),0,fanHeight}});
}

void screen(Model& m,double x){
    // Partition between the driving compartment and the saloon.
    for(int k=-1;k<=1;k++){
        const double y=k*.962,w=k?1.046:.878,r=k?.378:.266;
        auto rect=[&](Surface mat,double a,double b,double z1,double z2,double depth=.083){
            m.box(mat,{x,y+(a+b)*.5,(z1+z2)*.5},{depth,b-a,z2-z1});
        };
        double z=k?2.26:2.033;
        rect(Shell,-w*.5,w*.5,floor,z);
        rect(Shell,-w*.5,w*.5,3.089,ceiling);
        for(int d:{-1,1}){
            rect(Shell,d<0?-w*.5:r,d<0?-r:w*.5,z,3.089);
            rect(Seal,r*d-.018,r*d+.018,z-.016,3.105,.102);
        }
        for(double h:{z,3.089})rect(Seal,-r,r,h-.018,h+.018,.102);
        rect(Glazing,-r,r,z,3.089,.012);
        if(!k){
            for(int d:{-1,1})rect(Silver,d*.421-.014,d*.421+.014,floor,3.236,.108);
            rect(Silver,-.436,.436,3.222,3.256,.108);
            rect(Alloy,.322,.361,1.947,2.184,.151);
            rect(Console,.331,.352,1.958,2.17,.157);
        }else{
            rect(Alloy,-.414,.414,2.212,2.243,.147);
            for(double h:{2.365,2.496})m.tube(Silver,{x-.082,y-r-.021,h},{x-.082,y+r+.021,h},.014,8);
        }
    }
}

void holiday(Model& m,double x,int theme,double height){
    // Small travel posters hung across the aisle. Both sides are printed.
    V c{x,0,height};
    m.box(Linen,c,{.008,1.131,.399});
    for(double z:{-.208,.204})m.box(Silver,c+V{0,0,z},{.026,1.148,.023});
    for(int k:{-1,1}){
        m.box(Body,c+V{0,k*.433,.23},{.046,.041,.067});
        auto card=[&](double y,double z,double d){return c+V{k*d,k*y,z};};
        const auto sun=theme?Yellow:Carmine,berg=theme?CabGreen:CabBlue;
        m.box(theme?CabBlue:Shell,card(-.173,0,.006),{.003,.722,.349});
        m.tube(sun,card(-.396,.077,.008),card(-.396,.077,.01),.079,20);
        m.triangle(berg,card(-.521,-.175,.011),card(.151,-.175,.011),card(-.147,.144,.011));
        m.triangle(Linen,card(-.252,.056,.012),card(-.064,.056,.012),card(-.147,.144,.012));
        for(int j=0;j<4;j++)m.box(theme?Shell:Enamel,card(-.173,-.158+j*.014,.014),{.004,.722,.008});
        m.box(Carmine,card(.384,.117,.007),{.004,.287,.091});
        for(int j=0;j<3;j++)m.box(berg,card(.315+j*.071,-.055,.007),{.004,.045,.188-.033*j});
    }
}

void lights(Model& m,double a,double b,int k){
    const double L=b-a,mid=-.5*(a+b);
    m.box(Enamel,{mid,k*.807,3.516},{L-.06,.226,.042});
    int n=int(L/1.284);
    for(int i=0;i<n;i++){
        auto at=[&](double x){return V{-a-.5*L/n-i*L/n+x,k*.807,3.449};};
        const double d=(L/n-.178)*.5;
        m.tube(StripLamp,at(-d),at(d),.029,10);
        for(int j:{-1,1}){
            V p=at(j*(d+.019));
            m.box(Linen,p+V{0,0,.02},{.042,.112,.111});
            m.tube(Alloy,at(j*(d-.019)),at(j*(d+.011)),.032,10);
        }
    }
    m.beam(Linen,{mid,1.497*k,3.346},{mid,k*1.224,3.55},L,.073);
}

void ducts(Model& m,double begin,double L){
    const double x=-(begin+L)*.5;
    m.box(Linen,{x,0,3.465},{L-begin-.104,1.144,.144});
    for(int k:{-1,1}){
        m.box(Body,{x,k*.387,3.392},{L-begin-.223,.193,.024});
        for(int j=-2;j<=2;j++)m.box(Enamel,{x,k*(.387+j*.037),3.378},{L-begin-.308,.024,.018});
        for(int j=1;j<=11;j++)m.box(Linen,{-begin-(L-begin)*j/12,k*.387,3.373},{.024,.214,.047});
    }
}
}

void ceilingFittings(Model& m,const Spec& s,int car,bool separate,bool numbers){
    bool cab=roleOf(s,car)!=Car::Coach;
    double L=s.length(car),a=cab?s.nose():0.;
    if(cab)screen(m,-.084-a);
    m.box(Linen,{-(a+L)*.5,0,ceiling+.054},{L-a,2.99,.108});
    for(int k:{-1,1}){
        if(k>0 || !cab){
            double x=k>0?.102-L:-.102;
            for(int n:{-1,1})m.box(Shell,{x,n*.974,2.375},{.038,.991,2.284});
            m.box(Shell,{x,0,3.406},{.038,.977,.226});
            if(numbers)numberPlate(m,{x+k*.024,0,3.402},{double(k),0,0},{0,double(k),0},
                std::to_string(car+1),.107,Linen,CabGreen);
        }
        lights(m,a,L,k);
    }
    bool vintage=uncooled(s,car);
    if(vintage)fans(m,s.halfWidth()/1.65,separate && car==fanCar);
    else ducts(m,a,L);
    if(s.sixDoor(car)){
        // Circulating fans over each of the twelve doors.
        for(int j=0;j<6;j++)for(int k:{-1,1}){
            double x=-localEntry(s,Car::Coach,j,car);
            m.box(Body,{x,1.178*k,3.449},{.752,.356,.106});
            m.box(Iron,{x,1.178*k,3.389},{.716,.319,.019});
            for(int u=-4;u<=4;u++)m.box(Linen,{x,(1.178+.035*u)*k,3.375},{.704,.021,.018});
        }
        return;
    }
    // Mount the posters across the centreline between fans or below the duct.
    for(int j=0;j<5;j+=2)
        holiday(m,-.5*(fanCentre(j)+fanCentre(j+1)),(j/2+car)%2,vintage?3.274:3.125);
}
}
