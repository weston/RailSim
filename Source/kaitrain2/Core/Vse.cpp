#include "Vse.h"
#include "CarGlass.h"
#include "NumberPlate.h"

namespace rail::vse {
namespace {
constexpr double shoulder=2.974;
double crown(double y,bool cafe){
    return shoulder+(cafe?.532:.941)*std::sqrt(std::max(0.,1.-std::pow(std::abs(y)/1.65,2.604)));
}
struct Skin {
    Model& m;
    int k;
    Saloon p;
    double y(double lift=0)const{return k*(1.65+lift);}
    void sheet(Surface mat,double a,double b,double z,double h,double lift=0)const{
        if(a>=b || z>=h)return;
        const double v=y(lift);
        m.quad(mat,{-a,v,z},{-b,v,z},{-b,v,h},{-a,v,h});
    }
    void belt(double a,double b)const{
        sheet(Stripe,a,b,1.719,1.788,.006);
    }
    void wall(double a,double b)const{
        sheet(Paint,a,b,p.floor(),shoulder);
        sheet(Oak,a,b,p.floor(),ledge,-.082);
        sheet(Linen,a,b,ledge,shoulder,-.082);
        belt(a,b);
    }
    // The long window ribbon has almost square corners, with a wide
    // pillar by the bulkhead and much smaller joints at each seat pair.
    void panes(double a,double b,int count,bool large=false)const{
        const double z=1.871,h=large?2.783:2.611;
        sheet(Paint,a,b,p.floor(),z);
        sheet(Paint,a,b,h,shoulder);
        sheet(Oak,a,b,p.floor(),z,-.082);
        sheet(Linen,a,b,h,shoulder,-.082);
        belt(a,b);
        const double d=-(a+b)/2;
        m.box(CherryWood,{d,y(-.113),z-.037},{b-a,.192,.068});
        m.box(Silver,{d,y(-.144),z-.098},{b-a,.126,.021});
        m.box(Iron,{d,y(-.051),h+.005},{b-a,.112,.031});
        for(int i=0;i<count;i++){
            const double start=std::lerp(a,b,double(i)/count),end=std::lerp(a,b,double(i+1)/count);
            const double x=-(start+end)/2,w=end-start,v=(z+h)/2;
            glass::window(m,x,y(),w-.056,v,h-z-.059,w,Seal,(h-z)/2,.121);
            glass::window(m,x,y(-.081),w-.067,v,h-z-.06,w,Linen,(h-z)/2,.121,true,true);
            if(i && i+1<count && (i==1 || i==count-2)){
                const double u=i==1?-start:-end;
                m.box(Seal,{u,y(-.05),v},{.221,.102,h-z});
                m.box(CherryWood,{u,y(-.111),v},{.191,.028,h-z});
            }
        }
    }
    void entry(Model& leaf,double d,double w,bool staff=false)const{
        const double floor=p.floor(),h=staff?2.911:floor+1.857;
        sheet(Paint,d-w*.5,d+w*.5,h,shoulder);
        sheet(Linen,d-w*.5,d+w*.5,h,shoulder,-.081);
        const double bar=staff?.307:p.end()?.529:.116;
        const double center=staff?2.364:p.end()?2.246:2.019;
        const double size=staff?.641:p.end()?.709:1.462;
        // The door lights sit towards the closing edge. The end doors
        // face each other across the train when turned for car 10.
        const double bias=staff?0.:p.end()?-.067:(p.car>=5?-.253:.253);
        const double x=-d+bias,band=.5*size+.031,span=w-.036-2*std::abs(bias);
        glass::window(leaf,x,y(-.005),bar,center,size,span,Paint,band,.107);
        glass::window(leaf,x,y(-.07),bar,center,size,span,Linen,band,.107,true,true);
        auto stamp=[&](double a,double b,double z,double top){
            if(a>=b || z>=top)return;
            leaf.box(Paint,{.5*(a+b),y(-.023),.5*(z+top)},{b-a,.046,top-z});
            leaf.box(Linen,{.5*(a+b),y(-.059),.5*(z+top)},{b-a,.03,top-z});
        };
        const double left=-d-w/2+.018,right=-d+w/2-.018;
        stamp(left,right,floor+.014,center-band);
        stamp(left,right,center+band,h-.011);
        if(bias>0)stamp(left,x-span*.5,center-band,center+band);
        if(bias<0)stamp(x+span*.5,right,center-band,center+band);
        for(int n:{-1,1}){
            leaf.box(Seal,{-d+n*(w*.5-.013),y(-.039),.5*(h+floor)},{.025,.074,h-floor});
            leaf.box(Seal,{-d,y(-.042),n>0?h-.01:floor+.014},{w,.071,.022});
            m.box(Alloy,{-d+n*w*.5,y(-.064),.5*(h+floor)},{.018,.129,h-floor});
        }
        leaf.box(Stripe,{-d,y(.006),1.753},{w-.029,.014,.069});
        leaf.box(Alloy,{-d,y(-.078),floor+.109},{w-.063,.026,.184});
        m.box(Silver,{-d,y(-.03),floor-.023},{w+.094,.141,.038});
        if(staff){
            leaf.box(Seal,{-d+.139,y(.012),1.998},{.126,.022,.116});
            leaf.tube(Alloy,{-d+.114,y(.033),1.997},{-d+.201,y(.033),1.997},.014,8);
        }else{
            m.box(Body,{-d-(w*.5+.097)*(p.car>=5?1:-1),y(.016),2.63},{.124,.031,.217});
            m.box(Carmine,{-d-(w*.5+.097)*(p.car>=5?1:-1),y(.023),2.838},{.081,.036,.067});
        }
    }
    void windows(double length)const{
        // Place the two different café facades from the same drawing.
        // The accessible seats in car 8 displace two of the compartments.
        const double a=p.cafe()?8.546:p.gate(),b=a-p.opening()*.5,c=a+p.opening()*.5;
        const bool turn=p.car==7;
        auto fill=[&](double x,double v,int n=0){
            if(turn){double r=length-v;v=length-x;x=r;}
            if(n)panes(x,v,n,p.cafe());else wall(x,v);
        };
        if(p.end()){
            wall(seam,b);wall(c,8.173);
            panes(8.173,15.842,6);
            wall(15.842,16.339);
            entry(m,16.679,.68,true);
            wall(17.019,length);
            numberPlate(m,{-5.526,y(.009),1.581},{0,double(k),0},{-double(k),0,0},
                        "ROMANCECAR VSE",.119,Iron,Paint,false);
        }else if(!p.cafe()){
            const double first=p.car<5?2.037:.711,last=p.car<5?length-.711:length-2.037;
            const double gate=p.car<5?a:length-a;
            wall(0,p.car<5?b:first);
            if(p.car<5)wall(c,first);else wall(last,gate-p.opening()*.5);
            panes(first,last,6);
            wall(p.car<5?last:gate+p.opening()*.5,length);
        }else{
            fill(0,.623);
            fill(.623,3.87,2);
            if((k==1)!=turn){
                fill(3.87,4.458);fill(4.458,7.356,2);fill(7.356,b);
                fill(c,length);
            }else{
                fill(3.87,b);
                fill(c,9.579);fill(9.579,11.067,1);fill(11.067,length);
            }
            const double label=((k==1)!=turn)?11.214:5.854;
            const double x=turn?label-length:-label;
            const V normal{0,double(k),0},right{-double(k),0,0};
            numberPlate(m,{x,y(.016),2.686},normal,right,"SUPER EXPRESS 50000",.095,Iron,Paint,false);
            numberPlate(m,{x+.236*k,y(.016),2.391},normal,right,"ROMANCECAR",.193,Stripe,Paint,false);
            numberPlate(m,{x-1.025*k,y(.016),2.391},normal,right,"VSE",.193,Iron,Paint,false);
        }
    }
};

void underside(Model& m,const Saloon& p,double length){
    const double start=p.end()?seam:1.615,end=length-1.615;
    const int count=p.end()?7:8;
    const double width=(end-start)/count;
    const double lo=p.end()?seam:0.;
    m.box(Iron,{-.5*(lo+length),0,.891},{length-lo,3.138,.089});
    m.box(Carpet,{-.5*(lo+length),0,p.floor()-.052},{length-lo,3.162,.104});
    for(int k:{-1,1}){
        const Skin skin{m,k,p};
        skin.sheet(Paint,lo,length,.808,p.floor());
        skin.sheet(Seal,lo,length,.789,.809);
        skin.sheet(Alloy,lo,length,.773,.789);
        for(int j=0;j<count;j++){
            const double x=-(start+(j+.5)*width);
            m.box(Iron,{x,skin.y(-.111),.543},{width-.007,.166,.573});
            m.box(Paint,{x,skin.y(-.036),.52},{width-.016,.062,.545});
            m.box(Seal,{x,skin.y(-.024),.241},{width-.018,.054,.026});
            m.box(Body,{x+.232*width,skin.y(.003),.681},{.213,.017,.043});
            m.box(Alloy,{x+.232*width,skin.y(.016),.681},{.169,.013,.023});
            if((p.car==1 || p.car==8) && j%4==2){
                for(int b=0;b<10;b++)m.box(Iron,{x-.384+.071*b,skin.y(.008),.466},{.047,.026,.254});
            }
        }
        for(int d:{-1,1}){
            if(p.end() && d>0)continue;
            double x=d==1?-start:-end,y=skin.y(-.01);
            m.quad(Paint,{x,y,.778},{x+.186*d,y,.778},{x+.071*d,y,.671},{x,y,.242});
            m.box(Alloy,{d==1?-.291:.291-length,skin.y(-.036),.888},{.563,.152,.161});
        }
    }
}
void vestibule(Model& m,const Saloon& p,double length,bool front){
    auto point=[&](double d,double y,double z){return V{front?d:-length-d,y,z};};
    const double z=p.floor();
    for(int k:{-1,1}){
        m.box(Paint,point(-.031,1.035*k,1.899),{.063,1.219,2.148});
        m.box(Console,point(-.023,.438*k,2.063),{.091,.059,1.877});
        m.box(Linen,point(-.069,1.019*k,2.039),{.051,1.104,1.914});
    }
    m.box(Paint,point(-.042,0,2.934),{.071,.941,.116});
    m.box(Alloy,point(-.04,0,z-.106),{.078,1.017,.203});
    // Each end contributes a cuff. The wider half fits over its neighbour
    // with enough travel for opposite yaw either side of a shared axle.
    const bool wide=p.car==9 || front;
    for(int j=0;j<=32;j++){
        const double y=-1.65*std::cos(j*pi/32.);
        if(j){
            const double a=-1.65*std::cos((j-1)*pi/32.);
            m.quad(Paint,point(0,a,shoulder),point(0,y,shoulder),point(0,y,crown(y,p.cafe())),point(0,a,crown(a,p.cafe())));
        }
    }
    for(int i=0;i<5;i++){
        const double x=.011+.067*i,b=x+.067;
        const double width=(wide?1.188:1.021)+(i%2?.06:0);
        const V contour[]={{0,-width,z},{0,-width,2.855},{0,-width+.39,3.256},
                           {0,width-.39,3.256},{0,width,2.855},{0,width,z}};
        for(int j=0;j<5;j++){
            auto at=[&](int n,double d){
                V edge=contour[n];
                return point(d,edge.y,edge.z+(n==2 || n==3?(wide?.168:0.)+(i%2?.059:0.):0.));
            };
            m.quad(i%2?Iron:Rubber,at(j,x),at(j,b),at(j+1,b),at(j+1,x));
            if(i){
                const double step=(i%2?-.06:.06);
                auto delta=[&](int j){
                    return V{0,j<=2?-step:step,j==2 || j==3?step:0.};
                };
                m.quad(Rubber,at(j,x),at(j,x)+delta(j),at(j+1,x)+delta(j+1),at(j+1,x));
            }
        }
    }
    m.box(Iron,point(.153,0,z-.067),{.344,.939,.084});
}
}

void body(Model& m,const Spec& s,int car,Doors* doors,Seating* seats,bool separate){
    const auto p=plan(car);
    const double length=s.length(car),start=p.end()?seam:0.;
    for(int k:{-1,1}){
        const Skin skin{m,k,p};
        skin.windows(length);
        const double gate=!p.end() && car>=5?length-p.gate():p.gate();
        skin.entry(doors && k==(car==9?-1:1)?(*doors)[0]:m,gate,p.opening());
    }
    for(int i=0;i<48;i++){
        auto profile=[&](int j){
            double y=-1.65*std::cos(j*pi/48.);
            return V{-start,y,crown(y,p.cafe())};
        };
        auto normal=[&](V v){
            return V{0,crown(v.y-.0001,p.cafe())-crown(v.y+.0001,p.cafe()),.0002}.unit();
        };
        const V a=profile(i),b=profile(i+1),d{start-length,0,0};
        m.smooth(Paint,a,a+d,b+d,b,normal(a),normal(a),normal(b),normal(b));
        m.quad(Iron,{-start,a.y,.883},{-start,b.y,.883},{-length,b.y,.883},{-length,a.y,.883});
    }
    underside(m,p,length);
    vestibule(m,p,length,false);
    if(!p.end())vestibule(m,p,length,true);
    cabin(m,seats,p,separate);
}
void roof(Model& m,int car){
    const auto p=plan(car);
    if(p.cafe()){
        m.box(Alloy,{-6.625,0,3.493},{12.684,1.673,.146});
        m.box(Paint,{-6.625,0,3.579},{6.674,1.847,.145});
        for(double x:{-4.061,-6.625,-9.189}){
            m.box(Iron,{x,0,3.642},{1.375,1.438,.044});
            for(int i=-7;i<=7;i++)m.box(Alloy,{x+i*.091,0,3.668},{.032,1.429,.018});
        }
        for(double at:{1.874,11.376})for(int k:{-1,1}){
            m.box(Iron,{-at,k*.61,3.583},{1.667,.098,.056});
            m.box(Paint,{-at,k*.817,3.572},{1.871,.114,.162});
        }
    }else if(p.end()){
        m.box(Paint,{-8.39,0,3.924},{.434,.253,.082});
        m.tube(Iron,{-8.39,0,3.954},{-8.461,0,4.137},.037,9);
        for(int k:{-1,1}){
            m.box(Paint,{-7.942,k*1.244,3.559},{.316,.194,.128});
            m.box(Seal,{-7.792,k*1.244,3.579},{.031,.165,.099});
        }
    }
}
}
