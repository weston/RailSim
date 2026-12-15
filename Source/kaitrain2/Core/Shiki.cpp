#include "ShikiProfile.h"
#include "CoachPanes.h"
#include "Gangway.h"
#include "NumberPlate.h"

namespace rail::shiki {
namespace {
using panes::Field;

// Hallway, bathroom and lounge windows are cut to different heights.
// Negative y looks into the room. The transoms near the carpet are as
// important to the silhouette as the larger openings at eye height.
void suites(Field& field,Plan p,int k){
    if(k>0){
        for(int j=0;j<9;j++){
            double d=4.066+1.604*j;
            for(double h:{1.831,2.841})field.light(d,h,.528,.523);
        }
        for(int j=0;j<8;j++)field.light(4.868+1.604*j,2.329,.486,.497);
        return;
    }
    for(int j=0;j<3;j++){
        const double bay=p.bed(j),bath=p.bath(j),sign=j==2?-1.:1.;
        field.light(bay,2.515,1.33,1.133,.08);
        field.light(bay,1.467,1.33,.468,.067);
        for(double h:{2.897,2.09}){
            field.light(bay-1.127*sign,h,.313,.413);
            field.light(bath,h,.376,.453,.066,SandWeave);
        }
        field.light(bay-2.049*sign,2.897,.363,.433);
    }
}
void duplex(Field& f,int k){
    if(k>0){
        for(int j=0;j<10;j++){
            double d=2.867+j*1.639;
            f.light(d,2.26,.543,.551);
            if(j==3 || j==6)continue;
            for(double h:{1.697,2.842})f.light(d+.741,h,.445,.462);
        }
        return;
    }
    for(int n:{-1,1}){
        double x=10.4+n*7.126;
        f.light(x,2.465,1.034,.942,.069,SandWeave);
        for(double h:{1.873,2.739})f.light(x+n*1.582,h,.374,.457);
    }
    for(int j=0;j<2;j++){
        f.light(6.643+j*2.361,2.206,1.367,1.175);
        f.light(7.817,1.88+.769*j,.361,.447);
        f.light(11.826+j*1.467,3.194,1.155,.849);
        for(double z:{2.446,3.407})f.light(14.46+.727*j,z,.372,.546);
    }
    for(int j=0;j<6;j++){
        f.light(5.837+.729*j,3.487,.382,.43);
        f.light(10.851+.799*j,1.239,.47,.612);
    }
}
void restaurant(Field& f,int k){
    if(k<0){
        f.light(14.328,2.751,1.071,.347);
        for(int i=0;i<5;i++){
            const double d=1.255+2.241*i;
            f.light(d,2.392,1.357,1.086);
            if(i!=2)f.light(d+(i<2?.977:-.977),2.483,.356,.689);
            if(i>1)f.light(d,3.503,1.326,.549);
        }
    }else{
        for(int i=0;i<4;i++){
            const double d=2.297+i*2.54;
            f.light(d,2.466,1.482,1.045);
            if(i>=1)f.light(d,3.523,1.483,.532);
        }
        for(int j=0;j<4;j++){
            double d=13.51+j*1.506;
            for(double h:{1.879,2.796})f.light(d,h,.493,.514);
        }
    }
}
void lookout(Field& f,bool longSide){
    // A tapered sash, a separate clerestory, then four triangular lights.
    f.cut({{3.289,2.023},{7.997,2.616},{6.581,3.773},{3.289,2.203}},.174,5);
    f.cut({{3.489,3.851},{4.456,3.431},{5.936,3.851}},.086);
    if(!longSide)return;
    f.cut({{7.219,3.778},{8.299,2.975},{9.421,3.778}},.177,4);
    f.cut({{8.464,2.606},{10.442,1.649},{9.551,3.348}},.161,4);
    f.cut({{9.948,3.298},{10.909,1.609},{12.63,3.298}},.161,4);
}
// The openings between the pale trunks rise into a second row of
// leaves. Offset the entrance on the opposite flank by nearly four metres.
void branches(Field& f,double first,int count,bool tall){
    for(int i=0;i<count;i++){
        double x=first+i*1.455,h=tall?1.048:2.033;
        f.cut({{x-.592,h},{x+.592,h},{x+.601,2.34},{x,2.991},{x-.6,2.34}},.109);
        if(!tall){
            f.cut({{x-.544,3.567},{x-.573,2.725},{x-.123,3.173}},.097);
            f.cut({{x+.544,3.567},{x+.573,2.725},{x+.123,3.173}},.097);
        }else{
            f.cut({{x-.591,3.314},{x,3.104},{x+.541,3.341},{x+.159,3.772}},.091);
            if(i<count-1){
                double d=x+.7275;
                f.cut({{d,2.559},{d+.461,3.029},{d,3.327},{d-.46,3.029}},.089);
            }
        }
    }
}
void door(Model& m,Doors* move,Plan p,int k,double d){
    const bool twin=p.lounge();
    const double w=twin?leaf:1.073,half=twin?w:w*.5;
    const double top=twin?3.178:3.186;
    for(int i=0;i<=(twin?1:0);i++){
        auto& part=move?(*move)[i]:m;
        const double x=twin?d+(i?.5:-.5)*w:d;
        Field sash;
        if(twin){
            const auto at=[&](double u,double z){return panes::P{x+u*(i?1:-1),z};};
            sash.cut({at(-.308,1.239),at(.237,1.239),at(.249,2.167),at(-.294,2.653)},.139);
            sash.cut({at(-.308,2.939),at(.219,2.337),at(.211,2.951)},.111);
        }else sash.light(x,2.729,.337,.398);
        sash.build(part,k,twin?Body:Paint,Linen,width,x-w*.5+.009,x+w*.5-.009,deck,top,bends(),.077,.004);
        part.box(Silver,{-x,k*1.613,deck+.031},{w-.027,.031,.035});
        for(int sign:{-1,1}){
            double u=x+sign*(w*.5-.009);
            for(double z:{1.486,2.85})part.tube(Seal,{-u,k*(width(z-.342)-.018),z-.342},
                {-u,k*(width(z+.342)-.018),z+.342},.015,6);
            part.box(Seal,{-u,k*1.629,2.166},{.016,.04,.694});
        }
    }
    m.box(Seal,{-d,k*1.588,top+.016},{2*half+.031,.103,.033});
    m.box(DeckLamp,{-d,k*1.446,top+.056},{2*half-.023,.054,.029});
    m.box(Silver,{-d,k*1.462,deck-.028},{2*half+.078,.358,.057});
    m.box(Stripe,{-d,k*1.282,deck+.006},{2*half+.014,.079,.013});
    for(int sign:{-1,1}){
        double v=-d+sign*(half+.012);
        m.box(twin?Body:Alloy,{v,k*1.572,(top+deck)*.5},{.033,.077,top-deck});
    }
}
void entrance(Model& m,Doors* leaves,int k,double d){
    constexpr double half=1.856;
    Field left,right;
    branches(left,3.851,k>0?2:4,k<0);
    branches(right,d+2.766,k>0?4:2,k>0);
    left.build(m,k,Paint,Linen,width,0.,d-half,.916,spring,bends());
    right.build(m,k,Paint,Linen,width,d+half,20.8,.916,spring,bends());
    for(int n:{-1,1}){
        auto at=[&](double x,double z){return panes::P{d+n*x,z};};
        Field side;
        side.cut({at(1.148,1.29),at(1.665,1.29),at(1.665,2.224),at(1.148,2.797)},.109);
        double a=d+n*leaf,b=d+n*half;
        side.build(m,k,Body,Linen,width,std::min(a,b),std::max(a,b),deck,spring,bends());
        m.tube(Silver,{-b,k*width(deck),deck},{-b,k*1.652,2.407},.011,6);
    }
    Field{}.build(m,k,Body,Linen,width,d-leaf,d+leaf,3.178,spring,bends());
    Field{}.build(m,k,Paint,Linen,width,d-half,d+half,.916,deck,bends());
    door(m,leaves,{4},k,d);
    numberPlate(m,{-d,k*1.649,3.356},{0.,double(k),0.},{-double(k),0.,0.},"E001",.111,Paint,Body,false);
}
void shutter(Model& m,double d,int k,double w){
    V c{-d,k*1.651,2.36};
    m.box(Stripe,c,{w,.013,1.539});
    m.box(Iron,c+V{0,k*.009,.018},{w-.063,.009,1.436});
    for(int j=-15;j<=15;j++)
        m.box(Paint,c+V{0,k*.021,.043*j+.018},{w-.016,.029,.029});
    for(int n:{-1,1})m.box(Paint,c+V{n*(w*.5-.023),k*.017,.015},{.044,.033,1.498});
}
void watch(Model& m,Plan p,int k){
    // Each observation lounge faces the long row of windows on its own left.
    const bool open=k>0;
    Field light;
    lookout(light,open);
    light.build(m,k,Paint,Linen,width,driver,p.end(),1.207,spring,bends());
    if(!open){
        for(int j=0;j<4;j++)shutter(m,10.442+j*1.353,k,j<2?1.17:.767);
    }
    // Traced in cast metal on the curved cheek. Keep the grille clear
    // of the large emblem, which changes position on the two flanks.
    const double center=open?13.658:16.294;
    const V c{-center,k*1.659,2.519};
    for(int j:{-1,1})for(int i:{-1,1}){
        auto q=[&](double a,double b){return c+V{j*a,0,i*b};};
        m.beam(Stripe,q(.532,0),q(.532,.565),.019,.019);
        m.beam(Stripe,q(0,.565),q(.532,.565),.019,.019);
        m.beam(Stripe,q(.071,.064),q(.071,.419),.014,.014);
        m.beam(Stripe,q(.071,.419),q(.356,.419),.014,.014);
        m.beam(Stripe,q(.356,.419),q(.356,.212),.014,.014);
        m.beam(Stripe,q(.356,.212),q(.191,.212),.014,.014);
        m.beam(Stripe,q(.191,.212),q(.191,.34),.014,.014);
    }
    numberPlate(m,c+V{0,k*.016,0},{0.,double(k),0},{-double(k),0,0},"SHIKI SHIMA",.079,Stripe,Body,false);
    for(int n=0;n<2;n++){
        double x=17.996+1.611*n;
        for(int sign:{-1,1}){
            V v{-x,k*1.656,2.452};
            m.box(Stripe,v+V{.687*sign,0,0},{.008,.004,1.361});
            m.box(Stripe,v+V{0,0,sign*.68},{1.378,.004,.009});
        }
        for(int j=0;j<3;j++)
            m.box(Stripe,{-x+.341,k*1.661,2.923-.031*j},{.256,.011,.017});
    }
}
void side(Model& m,Plan p,Doors* leaves,int k,double gate){
    if(p.cab())return watch(m,p,k);
    if(p.lounge())return entrance(m,leaves,k,k>0?gate:otherGate);
    Field f;
    if(p.deluxe()){
        duplex(f,k);
        f.build(m,k,Paint,k<0?CamphorWood:CherryWood,width,0.,p.end(),.898,spring,bends());
        return;
    }
    if(p.dining())restaurant(f,k);
    else suites(f,p,k);
    const Surface lining=p.suite() && k<0?Linen:CherryWood;
    const double a=gate-.5365,b=gate+.5365;
    Field blank;
    (p.farDoor()?f:blank).build(m,k,Paint,lining,width,0.,a,deck,spring,bends());
    (p.farDoor()?blank:f).build(m,k,Paint,lining,width,b,p.end(),deck,spring,bends());
    blank.build(m,k,Paint,lining,width,a,b,3.186,spring,bends());
    door(m,leaves,p,k,gate);
}
void sideskirt(Model& m,Plan p,const Spec& s,int k){
    const double a=p.start(),b=p.end(),h=p.deluxe()?.898:p.lounge()?.916:p.cab()?1.207:deck;
    const double first=s.truckInset(p.cab()?0:1,false),last=b-3.2;
    double band=std::min(h,.971);
    auto panel=[&](double left,double right,double leftTop,double rightTop){
        m.quad(Paint,{-left,k*width(leftTop),leftTop},{-right,k*width(rightTop),rightTop},
            {-right,k*width(h),h},{-left,k*width(h),h});
    };
    if(h>band)panel(a,b,band,band);
    // Curl under the coach between two journal cutouts. On the dining
    // car this skirt protects the dropped floor and the galley.
    for(auto [x,y]:{std::pair{a,first-1.846},{first+1.846,last-1.846},{last+1.846,b}}){
        if(x>=y)continue;
        auto edge=[&](int i,bool far){
            double r=i*pi/20.;
            const double z=band-(band-.243)*std::sin(r);
            const double d=far?y-(y==b?0.:.235)*std::sin(r):x+(x==a?0.:.235)*std::sin(r);
            return V{-d,k*(width(band)-.324*(1-std::cos(r))),z};
        };
        for(int j=0;j<10;j++){
            auto v=edge(j,false),u=edge(j,true),r=edge(j+1,false),q=edge(j+1,true);
            m.quad(Paint,v,u,q,r);
            if(x!=a)m.beam(Seal,v,r,.019,.024);
            if(y!=b)m.beam(Seal,u,q,.019,.024);
        }
        m.box(Iron,{-.5*(x+y),0,.284},{y-x-.354,2.499,.128});
        if(y-x<2)continue;
        for(int j=0;j<8;j++){
            const double d=x+.926+j*1.125;
            bool grille=p.motor() && (p.cab()?j<3 || j>=5:(j+1+p.car)%4<2);
            m.box(Stripe,{-d,k*1.606,band-.039},{1.119,.009,.007});
            for(int n:{-1,1})m.box(Body,{-d+n*.36,1.609*k,band-.079},{.059,.011,.027});
            if(!grille)continue;
            m.box(Seal,{-d,k*1.574,band-.324},{1.097,.085,.407});
            for(int n=-6;n<=6;n++)
                m.box(Stripe,{-d+n*.078,k*1.624,band-.324},{.012,.016,.411});
            for(int n=-3;n<=3;n++)
                m.box(Alloy,{-d,k*1.625,band-.32+n*.051},{1.087,.012,.009});
        }
    }
}
}

static void upperSkin(Model& m,Plan p);
void body(Model& m,const Spec& s,int car,Doors* doors,Seating* seats,bool separate){
    Plan p{car};
    for(int k:{-1,1}){
        side(m,p,k>0?doors:nullptr,k,-entryCenter(s,roleOf(s,car),0,car));
        sideskirt(m,p,s,k);
    }
    // Close the high observation floor over the leading truck. The
    // spring seat and apron must meet even under the cab step.
    if(p.cab()){
        m.box(Iron,{-4.338,0,1.287},{4.858,2.957,.349});
        for(int k:{-1,1}){
            m.box(Rubber,{-4.017,1.37*k,1.084},{3.411,.168,.097});
            m.box(Iron,{-3.768,1.359*k,1.017},{1.819,.162,.083});
            for(int j=0;j<3;j++)
                m.box(Alloy,{-2.069,1.583*k,1.226-j*.139},{.473-j*.107,.138,.029});
        }
    }
    upperSkin(m,p);
    gangwayEnd(m,s,crown,false,roleOf(s,car),Paint);
    interior(m,p,seats,separate);
}

static void upperSkin(Model& m,Plan p){
    const bool power=p.suite() && p.motor(),near=power && p.car>4;
    double first=p.start(),last=p.end();
    const double left=near?4.29:first,right=!near && power?last-4.29:last;
    // Leave headroom under the live arm. Recess just the mounting bed
    // and switchgear, with a continuous raised gutter on either side.
    for(int i=-10;i<10;i++){
        auto at=[&](double x,int j){return V{-x,.11*j,cap(.11*j)};};
        auto n=[](int j){return V{0,.019273*j,1.}.unit();};
        m.smooth(Paint,at(left,i),at(left,i+1),at(right,i+1),at(right,i),n(i),n(i+1),n(i+1),n(i));
    }
    if(power){
        double d=near?2.145:last-2.145;
        m.box(Alloy,{-d,0,3.561},{4.277,2.249,.087});
        m.box(Iron,{near?-4.31:4.31-last,0,3.703},{.062,2.209,.446});
        for(int k:{-1,1}){
            m.box(Zinc,{-d,k*1.089,3.718},{4.28,.041,.351});
            for(int i=-1;i<=1;i++)m.box(Iron,{-d+i*1.771,.91*k,3.649},{.136,.201,.096});
        }
    }
    for(int k:{-1,1}){
        m.box(Silver,{-(first+last)*.5,1.086*k,spring-.017},{last-first-.027,.055,.047});
        if(!p.cab())continue;
        for(int j=0;j<6;j++){
            double x=9.97+j*1.844;
            auto at=[&](double d,double u,double t){
                const double y=.87+u*.713;
                return V{-d,k*y,upper(y)+t};
            };
            for(int i=0;i<9;i++){
                auto l=i/9.,r=(i+1)/9.;
                Surface color=i==0 || i==8 || j==2?Silver:Iron;
                m.quad(color,at(x-.903,l,.024),at(x+.903,l,.024),at(x+.903,r,.024),at(x-.903,r,.024));
                for(int n=-4;n<=4;n++)m.beam(Alloy,at(x+n*.188,l,.033),at(x+n*.188,r,.033),.023,.018);
            }
        }
    }
}
void roof(Model& m,int car){
    Plan p{car};
    const bool power=p.suite() && p.motor(),near=power && car>4;
    const double left=near?4.29:p.start(),right=p.end()-(!near && power?4.29:0.);
    const int boxes=p.cab()?3:p.lounge() || p.dining()?1:4;
    for(int i=0;i<boxes;i++){
        const double d=p.cab()?11.44+i*3.413:p.deluxe()?(i<2?1.338+2.644*i:19.462-2.644*(i-2)):
            boxes==1?10.4:std::lerp(left+2.147,right-2.147,i/3.);
        const double span=boxes==1?4.791:2.46;
        m.box(Zinc,{-d,0,crown-.015},{span,1.681,.154});
        for(int k:{-1,1}){
            auto v=V{-d,k*.528,crown+.065};
            m.box(Iron,v,{span*.676,.488,.021});
            for(int n=-5;n<=5;n++)
                m.box(Alloy,v+V{n*.057*span,0,.02},{.026,.511,.023});
        }
        m.box(Silver,{-d,0,crown+.06},{span*.951,.442,.031});
        if(!p.cab())continue;
        for(double y:{-.136,.136}){
            m.tube(Alloy,{-d,y,4.081},{-d,y,4.184},.105,12);
            m.tube(Seal,{-d,y,4.18},{-d,y,4.188},.088,12);
        }
    }
}
}
