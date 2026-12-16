#include "Sonic.h"
#include "CarGlass.h"
#include "Gangway.h"
#include "NumberPlate.h"

namespace rail::sonic {
namespace {
struct Side {
    Model& m;
    Plan p;
    double k;
    double y(double in=0.)const{return k*(1.65-in);}
    Surface liner()const{return p.car==2?CabSlate:Linen;}
    void panel(Surface mat,double a,double b,double bottom,double high,double in=0.)const{
        if(b<=a || high<=bottom)return;
        m.quad(mat,{-a,y(in),bottom},{-b,y(in),bottom},{-b,y(in),high},{-a,y(in),high});
    }
    void wall(double a,double b,double bottom=floor,double high=brow)const{
        panel(Body,a,b,bottom,high);
        panel(liner(),a,b,bottom,high,.136);
    }
    void sill(double a,double b)const{
        panel(Body,a,b,1.119,floor);
        panel(Paint,a,b,1.062,1.119);
        panel(Stripe,a,b,.933,1.062);
        panel(Zinc,a,b,.942,1.082,.2);
    }
    void pane(double x,double width,double center,double height,double span)const{
        const double h=height*.5+.069;
        wall(x-span*.5,x+span*.5,floor,center-h);
        wall(x-span*.5,x+span*.5,center+h);
        glass::window(m,-x,y(),width,center,height,span,Body,h,.277);
        glass::window(m,-x,y(.136),width,center,height,span,liner(),h,.277,true,true);
        m.box(Plaster,{-x,y(.189),center-height*.5-.078},{span-.008,.191,.076});
        m.box(Alloy,{-x,y(.271),center-height*.5-.105},{span-.001,.032,.025});
    }
    void saloon(Room room)const{
        for(int i=0;i<room.rows;i++){
            const double d=room.row(i);
            pane(d,room.green?.891:.733,2.323,.613,room.pitch());
            const double v=room.pitch()*.5;
            V q{-d+v,y(.168),2.658};
            if(room.green){
                m.box(Copper,q,{.078,.082,.213});
                m.tube(DeckLamp,q+V{0,-k*.022,-.014},q+V{0,-k*.116,-.058},.077,15);
            }
            m.box(Seal,{-d,y(.16),2.706},{room.pitch()-.021,.078,.03});
        }
    }
    void doorway(Model& leaf)const{
        const double d=p.door(),sg=p.rear()?-1.:1.;
        constexpr double z=2.205,h=.721,head=2.992;
        const double a=d-gate*.5,b=d+gate*.5;
        wall(a,b,head);
        const double x=-d+sg*.139;
        for(bool inside:{false,true}){
            glass::window(leaf,x,y(inside?.061:0),.323,z,1.257,.593,inside?Linen:Body,h,.771,inside);
        }
        auto bead=[&](double x,double w,double lo,double hi){
            V c{x,y(.021),(lo+hi)*.5};
            leaf.box(Body,c,{w,.042,hi-lo});
            leaf.box(Linen,c+V{0,-k*.034,0},{w,.026,hi-lo});
        };
        bead(-d,.876,floor,z-h);
        bead(-d,.876,z+h,head);
        bead(-d-sg*.295,.286,z-h,z+h);
        leaf.box(Silver,{-d,y(.013),1.227},{.86,.03,.126});
        leaf.box(Stripe,{-d,y(-.006),1.202},{.856,.009,.018});
        m.box(Seal,{-d,y(.044),head},{.938,.093,.033});
        for(int j:{-1,1}){
            m.box(Seal,{-d+j*.451,y(.026),.5*(floor+head)},{.026,.071,head-floor});
            m.box(Plaster,{-d+j*.459,y(.211),.5*(floor+head)},{.072,.108,head-floor});
            m.box(Alloy,{-d+j*.44,y(.035),.5*(floor+head)},{.008,.075,head-floor});
        }
        m.box(Iron,{-d,y(.055),1.109},{gate+.019,.209,.079});
        m.box(Alloy,{-d,y(.069),floor-.002},{gate+.042,.227,.017});
        for(double t:{.02,.089,.148,.259})m.box(Silver,{-d,y(t),floor+.012},{.866,.011,.013});
        m.box(Yellow,{-d,y(.227),floor+.012},{.89,.032,.011});
        m.box(DeckLamp,{-d,y(.209),2.957},{.729,.065,.091});
        // Small destination box beside the door. The LED plate itself
        // is drawn by side-boards.js in the ride and the shop.
        m.box(Seal,{-d-sg*.837,y(.004),2.819},{.43,.027,.389});
        m.box(CabSlate,{-d-sg*.837,y(-.014),2.819},{.404,.013,.368});
        for(int i=0;i<3;i++){
            V q{-d-sg*1.171,y(),2.836+i*.078};
            m.tube(Seal,q,q+V{0,.018*k,0},.024,9);
        }
    }
    void build(Doors* doors,double len)const{
        const auto room=p.ordinary();
        double d=p.door(),start=p.cab()?step:0;
        sill(start,d-.45);sill(d+.45,len);
        doorway(doors && k==(p.rear()?-1:1)?doors->at(0):m);
        saloon(room);
        if(!p.car){
            wall(start,premium.front);
            saloon(premium);
            wall(premium.back(),9.899);
            pane(10.453,.852,2.606,.632,1.108);
            wall(11.007,d-.45);
        }else if(p.rear()){
            wall(start,room.front);
            wall(room.back(),d-.45);
            wall(d+.45,len);
        }else if(p.car==1){
            wall(0,.503);
            pane(1.145,.908,2.456,.784,1.284);
            wall(1.787,d-.45);
        }else if((p.car==3 && k<0) || p.car==4){
            wall(0,.499);
            pane(.976,.662,2.113,1.446,.954);
            wall(1.453,d-.45);
        }else wall(0,d-.45);
        if(!p.rear()){
            wall(d+.45,room.front);
            wall(room.back(),len);
        }
        const auto num=std::to_string(1+p.car);
        auto digit=[&](double dist){
            numberPlate(m,{-dist,y(-.014),1.262},{0,k,0},{-k,0,0},num,.211,Paint,Body,false);
        };
        digit(d+(p.rear()?-1.:1.)*1.54);
        if(p.cab())digit(4.941);
        if(!p.rear()){
            const double x=-d+1.038;
            numberPlate(m,{x,y(-.01),1.984},{0,k,0},{-k,0,0},"885",.109,Stripe,Body,false);
            const V c{x,y(-.012),2.217};
            m.tube(Stripe,c,c+V{0,k*.014,0},.128,18);
            m.tube(Body,c,c+V{0,k*.016,0},.097,18);
            for(int j:{-1,1})m.beam(Stripe,c+V{j*.075,k*.021,.035},c+V{0,k*.021,-.042},.019,.024);
        }
    }
};

void roofline(Model& m,Plan p,double len){
    // Raised cab duct over the Green compartment and the first seven
    // ordinary windows at the other end. Blend down to a 3.435 m roof.
    const double a=p.cab()?step:0.;
    auto cover=[&](double d){return !p.cab()?top:3.704-.269*std::clamp((d-11.59)/.791,0.,1.);};
    const Spec s=ridePreset(Series::WhiteSonic);
    for(int j=0;j<48;j++){
        auto normal=[](V v){return V{0,.655*std::pow(v.y/1.65,5),(v.z-brow)/.36}.unit();};
        V r=coachEdge(s,0,top,false,true,j),t=coachEdge(s,0,top,false,true,j+1);
        auto section=[&](V u,double d){return u+V{-d,0,cover(d)-top};};
        const int n=p.cab()?3:1;
        const double knots[]={a,p.cab()?11.59:len,12.381,len};
        for(int i=0;i<n;i++){
            const double c=knots[i],d=knots[i+1];
            const V q=section(r,c),w=section(t,c),u=section(r,d),v=section(t,d);
            m.smooth(Body,q,u,v,w,normal(r),normal(r),normal(t),normal(t));
            if(j==0 || j==47){
                V b=j==0?q:w,e=j==0?u:v;
                if(b.z>brow+.01){
                    if(e.z<=brow+.01)m.triangle(Body,b,e,{b.x,b.y,brow});
                    else m.quad(Body,b,e,{e.x,e.y,brow},{b.x,b.y,brow});
                }
            }
        }
    }
    if(p.cab())for(int k:{-1,1})for(int j=0;j<9;j++){
        m.box(Stripe,{-step-.319-j*.449,k*1.652,3.17},{.374,.015,.036});
    }
}
void equipment(Model& m,Plan p,double len){
    const double start=p.cab()?step:0.,mid=p.cab()?11.41:10.;
    m.box(Zinc,{-.5*(len+start),0,1.029},{len-start,2.943,.134});
    for(int k:{-1,1}){
        m.box(Iron,{-mid,k*.89,.924},{9.291,.672,.099});
        for(int i=0;i<6;i++){
            const double d=mid+(i-2.5)*1.436;
            V c{-d,k*.932,.677};
            if(i==2 && !p.collector()){
                for(int j:{-1,1}){
                    m.tube(Zinc,c+V{-.62,0,j*.123},c+V{.62,0,j*.123},.117,18);
                    for(double x:{-.472,.472})m.tube(Alloy,c+V{x,0,j*.123},c+V{x+.024,0,j*.123},.13,14);
                }
                continue;
            }
            m.box(Zinc,c,{1.386,.749,.512});
            for(int j:{-1,1}){
                V lid=c+V{j*.328,k*.383,0};
                m.box(Iron,lid,{.638,.039,.438});
                if((i==1 || i==4) && p.collector()){
                    for(int n=-4;n<=4;n++)m.box(Zinc,lid+V{0,k*.039,n*.044},{.617,.042,.019});
                }else m.box(Zinc,lid+V{0,k*.024,0},{.611,.024,.401});
                m.box(Alloy,lid+V{j*.188,k*.053,.039},{.023,.026,.08});
            }
        }
    }
}
}

void body(Model& m,const Spec& s,int car,Doors* doors,Seating* seats,bool separate){
    const Plan p{car};
    const double len=s.length(car);
    for(double k:{-1.,1.})Side{m,p,k}.build(doors,len);
    roofline(m,p,len);
    equipment(m,p,len);
    gangwayEnd(m,s,top,false,roleOf(s,car),Body);
    interior(m,p,seats,separate);
}

void roof(Model& m,Plan p){
    auto pack=[&](double d){
        V c{-d,0,top+.125};
        m.box(Zinc,c,{2.574,1.791,.269});
        for(int k:{-1,1}){
            const double x=-d+.648*k;
            m.box(Body,{x,0,top+.246},{1.269,1.843,.045});
            for(int side:{-1,1}){
                V v{x,side*.938,top+.114};
                m.box(Alloy,v,{1.245,.091,.203});
                m.box(Stripe,v+V{0,side*.052,0},{1.169,.025,.146});
                for(int i=-8;i<=8;i++)m.box(Body,v+V{i*.066,side*.072,0},{.021,.031,.178});
            }
            m.tube(Iron,{x,0,top+.257},{x,0,top+.279},.524,24);
            for(int j=-5;j<=5;j++)m.box(Alloy,{x,j*.084,top+.292},{2.*std::sqrt(.524*.524-j*j*.084*.084),.019,.012});
            m.tube(Alloy,{x,0,top+.272},{x,0,top+.308},.092,12);
        }
    };
    if(!p.cab())pack(p.collector()?9.51:6.221);
    pack(p.cab()?15.253:14.891);
    if(p.collector()){
        for(int j:{-1,1}){
            for(double d:{.619,4.574,5.432}){
                V v{-d,j*.599,top+.184};
                m.tube(Seal,v-V{0,0,.194},v+V{0,0,.197},.049,12);
                for(int i=-3;i<=3;i++)m.tube(Enamel,v+V{0,0,i*.051},v+V{0,0,i*.051+.023},.107,14);
            }
            m.tube(Iron,{-.619,j*.599,top+.368},{-4.574,j*.599,top+.368},.018,9);
        }
    }
}
}
