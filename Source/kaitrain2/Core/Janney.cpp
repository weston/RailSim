#include "Janney.h"

namespace rail {
namespace {
constexpr double height=.88;
struct Point {double x,y;};
struct Casting {
    Model& m;
    double end;
    int dir;
    V p(double x,double y,double z)const{return {end+dir*x,dir*y,height+z};}
    V p(Point a,double z)const{return p(a.x,a.y,z);}
    // Horizontal sections of the head casting. Chamfer the top and
    // bottom flanges and keep the curve of the lip in plan view.
    template<size_t N>
    void slab(const Point (&rim)[N],Surface finish,double lo,double hi,double bevel=0.)const{
        Point mid{};
        for(auto a:rim){mid.x+=a.x/N;mid.y+=a.y/N;}
        auto inset=[&](Point a){return Point{std::lerp(a.x,mid.x,.116),std::lerp(a.y,mid.y,.116)};};
        for(size_t i=0;i<N;i++){
            Point a=rim[i],b=rim[(i+1)%N];
            Point t=bevel?inset(a):a,u=bevel?inset(b):b;
            m.quad(finish,p(a,lo+bevel),p(b,lo+bevel),p(b,hi-bevel),p(a,hi-bevel));
            if(bevel){
                m.quad(finish,p(a,hi-bevel),p(b,hi-bevel),p(u,hi),p(t,hi));
                m.quad(finish,p(a,lo+bevel),p(b,lo+bevel),p(u,lo),p(t,lo));
            }
            m.triangle(finish,p(t,hi),p(u,hi),p(mid,hi));
            m.triangle(finish,p(t,lo),p(u,lo),p(mid,lo));
        }
    }
    void cast(bool fine)const{
        const double edge=fine?.009:0.;
        m.box(Iron,p(-.356,0,-.011),{.457,.15,.161});
        m.box(Seal,p(-.241,0,-.071),{.107,.243,.084});
        constexpr Point socket[]={{-.288,-.072},{-.23,-.117},{-.162,-.129},{-.104,-.063},
                                  {-.092,.073},{-.123,.138},{-.219,.137},{-.288,.086}};
        slab(socket,Iron,-.117,.121,edge);
        // The guard on the left curves ahead of the socket and tapers
        // towards the other engine, just outside its pivot pin.
        constexpr Point horn[]={{-.264,.066},{-.102,.068},{-.09,.103},{-.084,.134},{-.068,.159},
                                {-.036,.184},{.005,.202},{-.012,.217},{-.092,.21},
                                {-.156,.19},{-.228,.143}};
        slab(horn,Iron,-.113,.118,edge);
        constexpr Point jaw[]={{-.123,-.097},{-.091,-.141},{-.035,-.149},{-.007,-.144},{.017,-.132},
                               {.035,-.108},{.044,-.065},{.041,-.039},{.023,-.016},{.004,-.003},
                               {-.023,-.003},{-.044,-.009},{-.059,-.026},{-.049,-.062},{-.076,-.075}};
        slab(jaw,Iron,-.104,.102,edge);
        constexpr Point web[]={{-.217,-.056},{-.193,-.139},{-.107,-.168},{-.036,-.158},
                               {-.008,-.144},{.012,-.117},{.011,-.071},{-.018,-.055},
                               {-.119,-.049},{-.177,-.049}};
        for(double k:{-1.,1.}){
            slab(web,Iron,.124*k-.02,.124*k+.02,edge);
            m.tube(Iron,p(-.037,-.102,k*.131),p(-.037,-.102,k*.149),.039,fine?16:9);
            m.tube(fine?Alloy:CabSlate,p(-.037,-.102,k*.148),p(-.037,-.102,k*.157),.027,fine?14:8);
        }
        if(!fine)return;
        // Wear faces around the knuckle pin, with a through hole in
        // the top of the tongue and a recessed web to either side.
        constexpr Point well[]={{-.172,-.091},{-.151,-.123},{-.072,-.14},{-.082,-.119},
                                {-.083,-.081},{-.141,-.075}};
        slab(well,Seal,.143,.146);
        m.tube(Alloy,p(-.013,-.028,.099),p(-.013,-.028,.105),.019,16);
        m.tube(Rubber,p(-.013,-.028,.104),p(-.013,-.028,.107),.015,16);
        m.tube(Iron,p(-.073,-.106,-.153),p(-.073,-.106,-.141),.018,9);
        m.tube(Silver,p(-.091,-.109,-.153),p(.024,-.105,-.153),.006,6);
        for(double h:{.054,-.054}){
            // Cast pockets on the outside of the flared guard.
            auto q=[&](int i,double r,double out){
                double a=i*pi/9.,u=r*.047*std::cos(a),z=h+r*.037*std::sin(a);
                return p(-.169+u,.183+.527*u+out,z);
            };
            for(int j=0;j<18;j++){
                m.quad(Iron,q(j,1.27,-.015),q(j+1,1.27,-.015),q(j+1,1.,.003),q(j,1.,.003));
                m.quad(CabSlate,q(j,1.,.003),q(j+1,1.,.003),q(j+1,.81,.001),q(j,.81,.001));
                m.triangle(Seal,q(j,.81,.001),q(j+1,.81,.001),q(0,0.,.001));
            }
        }
        // Lifting eye on top of the lock.
        m.box(CabSlate,p(-.18,.017,.136),{.07,.069,.038});
        auto eye=[&](int i){return p(-.182,.019+.032*std::cos(i*pi/7.),.163+.034*std::sin(i*pi/7.));};
        for(int i=0;i<14;i++)m.tube(Iron,eye(i),eye(i+1),.009,6);
    }
};
}

void knuckle(Model& m,double x,int direction,bool fine){
    Casting{m,x,direction}.cast(fine);
}
void trainPipe(Model& m,double x,int direction,double side){
    auto p=[&](double u,double y,double z){return V{x+direction*u,side+y,z};};
    auto socket=[&](double a,double b,double r,Surface s){
        m.tube(s,p(a,0,.902),p(b,0,.902),r,12);
    };
    socket(-.052,.099,.052,Iron);
    socket(.07,.091,.064,Alloy);
    socket(.11,.202,.031,Iron);
    socket(.101,.134,.052,CabSlate);
    m.tube(Iron,p(.119,0,.923),p(.119,0,.992),.026,9);
    const int k=side<0?-1:1;
    m.beam(Bronze,p(.119,0,.988),p(.133,.106*k,1.004),.029,.018);
    m.tube(CabSlate,p(.196,0,.902),p(.246,0,.839),.039,9);
    auto hose=[&](double t){
        return p(.241+.1*std::sin(t*pi)-.058*t,-k*(.262*t*t+.032*t),
                 .846-.374*std::sin(t*pi*.728)-.142*t);
    };
    V last=hose(0);
    for(int i=1;i<=16;i++){
        auto next=hose(i/16.);
        m.tube(i==2||i==15?Iron:Rubber,last,next,i==2||i==15?.032:.025,8);
        last=next;
    }
    V link=last+V{-.018*direction,-.064*k,.047};
    m.tube(Iron,last,link,.036,10);
    m.tube(Alloy,link,link+V{.018*direction,.023*k,.046},.049,11);
    m.tube(Iron,link+V{.018*direction,.023*k,.046},p(.013,-.26*k,.822),.008,6);
}
}
