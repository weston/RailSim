#include "Spacia.h"
#include "CarGlass.h"
#include "Gangway.h"
#include "NumberPlate.h"

namespace rail::spx {
namespace {
constexpr double height=2.424,half=.513;
struct Side {
    Model& m;
    int k;
    double y(double d=0.)const{return k*(1.65+d);}
    void strip(Surface mat,double a,double b,double z,double h,double d=0.)const{
        if(a>=b || z>=h)return;
        V u{-a,y(d),z},v{-a,y(d),h},w{-b,y(d),h},x{-b,y(d),z};
        if(k>0)m.quad(mat,x,w,v,u);
        else m.quad(mat,u,v,w,x);
    }
    void wall(double a,double b,double z=floor,double h=spring,bool pocket=false)const{
        strip(Paint,a,b,z,h);
        strip(Stripe,a,b,z,h,pocket?-.202:-.081);
    }
    void gate(Model& leaf,double d)const{
        constexpr double z=2.238,b=.483,head=3.013;
        wall(d-doors*.5,d+doors*.5,head,spring);
        auto plate=[&](double a,double c){
            leaf.box(Paint,{-d,y(-.021),.5*(a+c)},{doors-.015,.039,c-a});
            leaf.box(Stripe,{-d,y(-.049),.5*(a+c)},{doors-.016,.022,c-a});
        };
        plate(floor,z-b);plate(z+b,head);
        for(bool in:{false,true})
            glass::window(leaf,-d,y(in?-.061:0.),.419,z,.793,doors-.015,in?Stripe:Paint,b,.227,in);
        for(int sign:{-1,1}){
            m.box(Alloy,{-d+sign*.489,y(-.035),2.066},{.021,.081,1.883});
            leaf.box(Rubber,{-d+sign*.462,y(-.029),2.066},{.013,.063,1.881});
        }
        leaf.box(Zinc,{-d,y(),floor+.034},{doors-.03,.012,.061});
        m.box(Silver,{-d,y(.006),3.045},{1.012,.052,.062});
        m.box(Iron,{-d,y(-.046),3.017},{.992,.118,.018});
        m.box(Alloy,{-d,y(-.051),floor-.024},{.997,.168,.044});
        m.box(Yellow,{-d,y(-.202),floor+.007},{.935,.073,.014});
        m.box(DeckLamp,{-d,y(-.246),3.041},{.784,.058,.035});
    }
    // A flush black arrow continues the window band across each
    // inter-car joint. The wedge stops before the platform door.
    void arrow(double d,int dir,double size=1.)const{
        double x=d+dir*.64*size;
        V a{-x,y(.004),height-half},b{-x,y(.004),height+half};
        strip(Body,std::min(d,x),std::max(d,x),height-half,height+half,.004);
        m.triangle(Body,a,b,{-x-.324*dir,y(.004),height});
    }
    void taper(double d,int dir)const{
        m.triangle(Body,{-d,y(.004),height-half},{-d,y(.004),height+half},{-d-.318*dir,y(.004),height});
    }
    // Three layers follow the six sides of the opening. Construct the
    // actual reveal through the body so a camera can look either way.
    void kumiko(double d,bool accent)const{
        constexpr double w=.558,t=.244;
        const double a=d-w,b=d+w;
        wall(a,b,floor,height-half);
        wall(a,b,height+half,spring);
        auto p=[&](int i,double size,double off){
            constexpr double x[6]={-w,-t,t,w,t,-t};
            constexpr double z[6]={0.,half,half,0.,-half,-half};
            return V{-d-x[i%6]*size,y(off),height+z[i%6]*size};
        };
        for(int i=0;i<6;i++){
            for(bool in:{false,true}){
                const double offset=in?-.083:0.;
                if(i%3!=1){
                    double u=i==0 || i==5?-a:-b;
                    m.triangle(in?Stripe:Paint,p(i,1.,offset),p(i+1,1.,offset),
                        {u,y(offset),height+half*(i<3?1.:-1.)});
                }
                auto edge=[&](int j){return p(j,in?.907:.93,offset+(in?.018:-.017));};
                m.quad(in?Linen:Body,p(i,1.,offset),p(i+1,1.,offset),edge(i+1),edge(i));
            }
            m.quad(Seal,p(i,.93,-.017),p(i+1,.93,-.017),p(i+1,.907,-.065),p(i,.907,-.065));
            m.triangle(Glazing,{-d,y(-.039),height},p(i,.926,-.039),p(i+1,.926,-.039));
        }
        if(accent){
            for(int j:{-1,1})for(int s:{-1,1}){
                const double x=-d-j*.651,z=height+s*half;
                m.triangle(Body,{x-.198,y(.005),z},{x+.198,y(.005),z},{x,y(.005),height+s*.167});
            }
        }
    }
    void observation(Plan p,double end,double gate)const{
        const bool suite=p.suite();
        const int count=suite?7:k>0?10:7;
        double start=seam;
        for(int i=0;i<count;i++){
            const double d=p.window(i);
            wall(start,d-.558);
            kumiko(d,true);
            start=d+.558;
            // The corridor face has an extra cluster on each side
            // of the widely spaced private-room windows.
            if(suite && i>=3 && k<0){
                for(int j:{-1,1}){
                    if(j<0 && i==3)continue;
                    if(j>0 && i==count-1)continue;
                    const double x=-d-.905*j;
                    for(int sign:{-1,1})
                        m.triangle(Body,{x,y(.006),height},{x-.241,y(.006),height+.438*sign},
                            {x+.24,y(.006),height+.438*sign});
                }
            }
        }
        wall(start,gate-doors*.5);
        wall(gate+doors*.5,end,floor,spring,true);
        arrow(end,-1,.563);
        if(!suite && k<0){
            numberPlate(m,{-15.514,y(.006),2.742},{0,-1,0},{1,0,0},"SPACIA",.137,Body,Paint,false);
            numberPlate(m,{-15.514,y(.006),2.441},{0,-1,0},{1,0,0},"X",.203,Body,Paint,false);
            numberPlate(m,{-15.514,y(.006),2.213},{0,-1,0},{1,0,0},"NIKKO",.068,Stripe,Paint,false);
            for(int j=-2;j<=2;j++)
                m.box(Alloy,{-17.381,y(.006),2.966+j*.046},{.354,.026,.018});
        }
    }
    void passenger(Plan p,double end,double gate)const{
        // The intermediate cars each have one window per seating row.
        // Car 5 also has two bays facing each other across a table.
        const double a=p.box()?0.:p.premium()?p.start():0.;
        const double b=p.premium()?end:p.box()?10.494:p.stop();
        wall(a,b,floor,height-half);
        wall(a,b,height+half,spring);
        if(p.premium()){
            wall(0.,gate-doors*.5,floor,spring,true);
            wall(gate+doors*.5,a);
            arrow(0,1);
            taper(a,-1);
        }else{
            wall(b,gate-doors*.5);
            wall(gate+doors*.5,p.box()?14.71:end,floor,spring,true);
            arrow(end,-1);
            taper(b,1);
        }
        double last=a;
        auto pane=[&](double x,double w){
            strip(Body,last,x-.462,height-half,height+half);
            strip(Stripe,last,x-.462,height-half,height+half,-.082);
            for(bool in:{false,true})
                glass::window(m,-x,y(in?-.082:0.),w,height,.747,.924,in?Stripe:Body,half,.182,in,in);
            m.box(Zinc,{-x,y(-.105),height-.437},{.918,.077,.055});
            last=x+.462;
        };
        if(p.box())pane(1.683,.641);
        for(int j=0;j<p.rows;j++)pane(p.at(j),.708);
        strip(Body,last,b,height-half,height+half);
        strip(Stripe,last,b,height-half,height+half,-.082);
        if(p.box()){
            wall(14.71,15.993,floor,height-half);
            wall(14.71,15.993,height+half,spring);
            for(bool in:{false,true})
                glass::window(m,-15.3515,y(in?-.082:0.),.674,height,.76,1.283,in?Stripe:Paint,half,.189,in,in);
            wall(15.993,end);
            numberPlate(m,{-17.219,y(.004),2.655},{0,double(k),0},{-double(k),0,0},"SPACIA",.174,Body,Paint,false);
            numberPlate(m,{-17.219,y(.004),2.306},{0,double(k),0},{-double(k),0,0},"X",.236,Body,Paint,false);
        }
    }
    void body(const Spec& s,Plan p,Doors* doorsOut)const{
        double gatePos=-entryCenter(s,roleOf(s,p.car),0,p.car),end=s.length(p.car);
        if(p.suite())gatePos=end-gatePos;
        if(p.cab())observation(p,end,gatePos);
        else passenger(p,end,gatePos);
        bool slide=doorsOut && k==(p.suite()?-1:1);
        gate(slide?(*doorsOut)[0]:m,gatePos);
        strip(Paint,p.cab()?seam:0.,end,1.029,floor);
        strip(Silver,p.cab()?seam:0.,end,1.023,1.049,.005);
    }
};
void machinery(Model& m,Plan p,double x){
    m.box(Iron,{x,0,.814},{9.203,2.358,.442});
    for(int k:{-1,1}){
        m.tube(Iron,{x+4.455,k*1.246,.963},{x-4.455,k*1.246,.963},.028,7);
        for(int i=-2;i<=2;i++){
            V q{x+1.817*i,k*1.041,.653};
            if(p.cab() && !i){
                for(int n:{-1,1}){
                    V u=q+V{0.,0.,n*.122};
                    m.tube(Iron,u-V{.821,0,0},u+V{.821,0,0},.112,12);
                    for(int j:{-1,1})m.tube(Alloy,u+V{j*.533,0,0},u+V{j*.586,0,0},.122,12);
                }
                continue;
            }
            m.box(Iron,q,{1.769,.403,.497});
            for(int j:{-1,1}){
                V r=q+V{.433*j,k*.211,0};
                m.box(Alloy,r,{.853,.038,.489});
                if(!p.cab() && ((i+2+p.car)%3)!=0){
                    for(int h=-3;h<=3;h++)
                        m.box(Iron,r+V{0,k*.026,.052*h},{.723,.017,.033});
                }else{
                    m.box(Zinc,r+V{0,k*.03,0},{.768,.029,.433});
                    m.box(Seal,r+V{.26,k*.058,.076},{.048,.035,.121});
                }
            }
        }
    }
}
}
void body(Model& m,const Spec& s,int car,Doors* doorsOut,Seating* seats,bool separate,bool showroom){
    const auto p=plan(car);
    const double start=p.cab()?seam:0.,end=s.length(car);
    for(int k:{-1,1})Side{m,k}.body(s,p,doorsOut);
    const V dx{start-end,0,0};
    for(int i=0;i<48;i++){
        auto a=coachEdge(s,-start,top,false,true,i),b=coachEdge(s,-start,top,false,true,i+1);
        auto n=[](V p){return V{0,.654*std::pow(p.y/1.65,5),(p.z-spring)/.36}.unit();};
        m.smooth(Paint,a,a+dx,b+dx,b,n(a),n(a),n(b),n(b));
    }
    m.box(Iron,{-.5*(start+end),0,.987},{end-start,3.192,.123});
    gangwayEnd(m,s,top,false,roleOf(s,car),Paint);
    machinery(m,p,p.cab()?-10.83:-9.75);
    interior(m,p,seats,separate,showroom);
}
void roof(Model& m,Plan p){
    const double x=p.cab()?-10.907:-9.75;
    // CU7310 cooling unit, low inlet ducts and two fan grids.
    m.box(Iron,{x,0,top+.047},{5.016,1.902,.141});
    m.box(Zinc,{x,0,top+.246},{4.886,1.922,.321});
    m.box(Alloy,{x,0,top+.411},{4.906,1.957,.041});
    for(int k:{-1,1}){
        m.box(Iron,{x,k*.961,top+.27},{4.831,.022,.049});
        for(int i=-6;i<=6;i++){
            const double u=x+i*.368;
            m.box(Alloy,{u,k*.974,top+.197},{.346,.054,.127});
            for(int j=-1;j<=1;j++)m.box(Iron,{u,k*1.001,top+.197+.039*j},{.329,.016,.018});
            if(std::abs(i)>=5)
                m.box(Iron,{u,k*.968,top+.338},{.19,.051,.057});
        }
        V center{x+k*1.302,0,top+.432};
        m.tube(Iron,center-V{0,0,.044},center,.733,30);
        m.tube(Alloy,center,center+V{0,0,.019},.177,14);
        for(int i=0;i<9;i++){
            auto q=[&](double a,double r){
                return center+V{r*std::cos(a),r*std::sin(a),.003};
            };
            double a=i*2*pi/9;
            m.quad(Zinc,q(a,.158),q(a+.39,.158),q(a+.113,.682),q(a-.194,.691));
        }
        for(int i=-9;i<=9;i++){
            double d=i*.073;
            m.box(Alloy,center+V{d,0,.022},{.017,2*std::sqrt(.535-d*d),.013});
        }
        m.box(Paint,{x,k*1.266,top-.041},{p.cab()?13.105:18.811,.073,.096});
        if(p.car==2 || p.car==4){
            m.box(Zinc,{x+k*4.562,0,top+.049},{3.873,1.207,.102});
            for(int n=-1;n<=1;n++)
                m.tube(Seal,{x+k*2.454,.234*n,top+.122},{x+k*6.647,.234*n,top+.122},.029,7);
            for(int j:{-1,1})m.box(Alloy,{x+k*8.914,j*.327,top+.153},{.589,.442,.318});
        }
    }
    if(p.cab()){
        for(double d:{-5.133,-7.217}){
            m.box(Seal,{d,0,top+.028},{.394,.218,.059});
            m.box(Zinc,{d,0,top+.137},{.154,.127,.18});
            m.box(Silver,{d,0,top+.239},{.368,.087,.036});
        }
    }
}
}
