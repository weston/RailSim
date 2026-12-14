#include "Engines.h"
#include <algorithm>
#include <tuple>

namespace rail {
namespace {
void pipe(Model& m,Surface metal,V a,V control,V b,double radius,int steps=9){
    V from=a;
    for(int i=1;i<=steps;i++){
        const double t=double(i)/steps;
        const V end=a*((1.-t)*(1.-t))+control*(2.*t*(1.-t))+b*(t*t);
        m.tube(metal,from,end,radius,7);
        from=end;
    }
}
void railings(Model& m,double height,int side){
    const double k=side;
    auto post=[&](double x,double y,double z){return V{x,y*k,z};};
    m.tube(Paint,post(-.403,1.286,1.317),post(-.403,1.286,height-.107),.029,10);
    pipe(m,Paint,post(-.403,1.286,height-.107),post(-.403,1.286,height),
        post(-.54,1.286,height),.029,6);
    m.tube(Paint,post(-.54,1.286,height),post(-1.338,1.286,height),.029);
    m.tube(Paint,post(-.403,1.286,1.83),post(-1.461,1.286,1.83),.025);
    m.tube(Paint,post(-.934,1.286,1.301),post(-.934,1.286,height),.025);
    for(int j=0;j<5;j++){
        const double z=.461+.183*j;
        m.box(Iron,post(-.872,1.309,z),{.541,.322,.052});
        for(double y:{1.241,1.342,1.4})
            m.beam(Seal,post(-1.138,y,z+.027),post(-.604,y,z+.027),.019,.012);
    }
    for(double x:{-1.131,-.618})
        m.beam(Paint,post(x,1.432,.391),post(x,1.354,1.276),.043,.043);
    m.tube(Iron,post(-1.261,.636,1.406),post(-1.261,.636,2.52),.067);
    m.beam(Paint,post(-.967,.663,1.581),post(-1.462,1.188,2.082),.072,.052);
    for(int i=0;i<3;i++){
        const double y=.47+i*.146;
        m.tube(Iron,post(-.289,y,.736),post(-.289,y,1.014),.05);
        m.tube(Alloy,post(-.289,y,.766),post(-.289,y,.845),.056,8);
        pipe(m,Rubber,post(-.289,y,.736),post(-.087,y,.091),post(-.702,y+.181,.528),.038);
    }
    m.tube(Seal,post(-.201,1.115,1.161),post(-.201,1.115,.648),.042);
    m.tube(Paint,post(-.418,1.115,1.166),post(-.174,1.115,1.166),.066);
    m.tube(Iron,post(-.224,.367,1.191),post(-.224,1.181,1.191),.026);
    for(double y:{.405,.861,1.173})
        m.tube(Iron,post(-.36,y,1.196),post(-.185,y,1.196),.031,8);
    m.tube(Seal,post(-.495,.931,1.393),post(-.313,.931,1.393),.119,20);
    m.tube(Rust,post(-.313,.931,1.393),post(-.295,.931,1.393),.087,20);
}

// An original winter-service plate. Raised gold rim and a crane over
// a marsh, cut into two enamelled panels on the front of the C11.
void winterPlate(Model& m,double z){
    const V c{-.718,0,z};
    const double radius=.364;
    for(auto [surface,forward,r]:{std::tuple{Rubber,.0,radius+.021},std::tuple{Stripe,.047,radius},
           std::tuple{Carmine,.063,radius-.014}}){
        m.tube(surface,c+V{forward,0,0},c+V{forward+.021,0,0},r,48);
    }
    auto p=[&](double x,double y){return c+V{.088,x,y};};
    for(int i=0;i<48;i++){
        const auto point=[&](int j){
            const double a=2.*pi*j/48;
            return p(.315*std::cos(a),.315*std::sin(a));
        };
        m.tube(Stripe,point(i),point(i+1),.0047,5);
    }
    m.tube(Stripe,p(-.121,.115),p(-.121,.115)+V{.004,0,0},.066,24);
    for(double k:{-1.,1.}){
        m.quad(Linen,p(.018,-.054),p(k*.069,.062),p(k*.264,.138),p(k*.117,.006));
        m.quad(Linen,p(.018,-.054),p(k*.092,.001),p(k*.251,.03),p(k*.148,-.047));
        m.quad(Linen,p(.015,-.054),p(-.015,-.056),p(k*.031,-.159),p(k*.047,-.152));
    }
    pipe(m,Linen,p(.016,-.057),p(.107,.134),p(.086,.189),.015,7);
    m.beam(Stripe,p(.08,.188),p(.175,.169),.012,.02);
    for(int j=0;j<3;j++){
        double half=.186-j*.048,level=-.186-j*.028;
        m.beam(Stripe,p(-half,level),p(half,level),.012,.011);
    }
    for(double y:{-.109,.109})m.box(Iron,{-.867,y,z},{.232,.041,.689});
}
void cabPlate(Model& m,V origin,V normal,V right,int side){
    // Cast characters on a blackened brass plate. The cab and smokebox
    // mountings use the same local axes.
    const double scale=side?.89:1.;
    const auto p=[&](double x,double y,double z){
        return origin+normal*x+right*(y*scale)+V{0,0,z*scale};
    };
    auto panel=[&](double x,double r,double h,Surface mat){
        m.quad(mat,p(x,-r,-h),p(x,r,-h),p(x,r,h),p(x,-r,h));
    };
    panel(0,.423,.139,Rubber);
    panel(.006,.411,.128,Stripe);
    panel(.01,.395,.114,Seal);
    const auto line=[&](double x,double y,double a,double b,double size){
        m.beam(Stripe,p(.017,x,y),p(.017,a,b),size,size);
    };
    for(int i=0;i<14;i++){
        const auto arc=[&](int n){
            const double a=.68+n*(2*pi-1.36)/14.;
            return p(.017,-.306+.049*std::cos(a),.078*std::sin(a));
        };
        m.tube(Stripe,arc(i),arc(i+1),.012,6);
    }
    for(double c:{-.192,-.081,.101,.321}){
        line(c,-.079,c,.078,.022);
        line(c,.078,c-.031,.048,.018);
        line(c-.036,-.078,c+.035,-.078,.017);
    }
    line(.158,.077,.247,.077,.021);
    line(.247,.077,.191,-.08,.022);
    for(double x:{-.373,.373})m.tube(Iron,p(.012,x,.0),p(.03,x,.0),.011,6);
}
} // namespace


void steamDetails(Model& m,const Spec& s){
    const auto g=steamLayout(s.series);
    const double L=s.nose(),r=g.barrel,h=2.425+r*.25;
    const bool winter=s.series==Series::C11;
    m.box(Paint,{-1.937,0,1.55},{1.721,1.133,.903});
    m.box(Iron,{-1.982,0,1.853},{1.692,r*1.91,.437});
    m.box(Seal,{-1.108,0,1.398},{1.541,2.14,.253});
    for(int j=0;j<7;j++)m.box(Paint,{-.39-j*.143,0,1.534},{.119,2.64,.052});
    m.box(Iron,{-.34,0,1.262},{.135,2.687,.1});
    for(int i=-9;i<=9;i++){
        if(std::abs(i)<2)continue;
        for(double z:{.947,1.177})m.tube(Iron,{-.325,i*.131,z},{-.284,i*.131,z},.029,7);
    }
    m.tube(Seal,{-.087,0,.607},{-.087,0,.983},.092,14);
    m.box(Paint,{.141,.169,.757},{.33,.161,.279});
    m.box(Paint,{.285,.091,.757},{.122,.173,.234});
    m.box(Iron,{.241,-.158,.765},{.145,.147,.243});
    m.tube(Alloy,{.21,.131,.625},{.21,.131,.946},.049,10);
    for(double z:{.944,.618})m.tube(Iron,{.21,.131,z},{.21,.131,z+.025},.067,10);

    for(int k:{-1,1}){
        railings(m,2.191,k);
        for(int j=0;j<g.drivers;j++){
            const double x=-g.first-j*g.spacing;
            const double y=k*.902;
            // Shoe carriers stay inboard of the coupling rods, whose
            // inner face sweeps 1.005 m from the centreline.
            for(double q:{-1.,1.}){
                const double hanger=x+q*(g.radius+.094);
                m.beam(Paint,{hanger,y,g.radius-.216},{hanger,y,1.569},.059,.041);
                m.tube(Iron,{hanger,y,1.43},{hanger,y+k*.073,1.43},.069,9);
                for(int t=0;t<4;t++){
                    auto v=[&](int i){
                        const double angle=-.31+i*.155;
                        return V{x+q*(g.radius+.042)*std::cos(angle),k*.792,
                            g.radius+(g.radius+.042)*std::sin(angle)};
                    };
                    m.beam(Iron,v(t),v(t+1),.088,.076);
                }
                m.tube(Seal,{hanger,y,g.radius-.204},{hanger,y+k*.039,g.radius-.204},.056,8);
            }
            m.tube(Iron,{x,k*.632,g.radius},{x,k*.947,g.radius},.094,22);
            m.tube(Paint,{x,k*.917,g.radius},{x,k*.969,g.radius},.076,7);
            // Leaf spring stack and the equalising beam above the axle.
            for(int t=0;t<5;t++){
                const double dx=.54-.062*t;
                V center{x,k*.61,1.425+.036*t};
                for(double dir:{-1.,1.})m.beam(Paint,center,center+V{dir*dx,0,.096},.109,.033);
            }
            m.box(Iron,{x,k*.622,1.515},{.14,.18,.209});
            for(double dir:{-1.,1.})
                m.beam(Iron,{x+dir*.501,k*.65,1.599},{x+dir*.63,k*.58,1.214},.076,.102);
        }
        for(int i=0;i<g.trailing;i++){
            const double x=-g.first-(g.drivers-1)*g.spacing-1.64-i*1.28;
            const double y=k*.961;
            m.beam(Iron,{x-.681,y,.784},{x+.64,y,.784},.063,.191);
            for(double dir:{-1.,1.}){
                m.beam(Paint,{x,y,.543},{x+.454*dir,y,.846},.164,.128);
                m.beam(Paint,{x+.454*dir,y,.847},{x+.454*dir,y,1.288},.112,.097);
                for(int t=0;t<6;t++){
                    V p{x+.453*dir,y,.837+t*.042};
                    m.tube(Iron,p,p+V{0,0,.031},.084,10);
                }
            }
            m.tube(Seal,{x,y,.454},{x,y+k*.112,.454},.192,16);
            m.tube(Iron,{x,y+k*.112,.454},{x,y+k*.142,.454},.139,12);
            m.box(Paint,{x,y+k*.129,.454},{.164,.061,.151});
        }
        // Drain lines, cylinder end cover, running board brackets.
        m.tube(Seal,{-1.492,k*1.184,g.radius},{-1.446,k*1.184,g.radius},.322,24);
        m.tube(Paint,{-1.454,k*1.184,g.radius},{-1.414,k*1.184,g.radius},.28,24);
        m.tube(Iron,{-1.416,k*1.184,g.radius},{-1.377,k*1.184,g.radius},.092,16);
        for(int j=0;j<12;j++){
            const double t=j*pi/6.;
            V p{-1.421,k*(1.184+.24*std::sin(t)),g.radius+.24*std::cos(t)};
            m.tube(Iron,p,p+V{.033,0,0},.024,6);
        }
        m.tube(Paint,{-1.594,k*1.324,g.radius-.259},{-1.631,k*1.338,.23},.047);
        m.tube(Alloy,{-1.886,k*1.473,.477},{-2.512,k*1.473,.477},.021);
        for(double x=-2.71;x> -L+.27;x-=1.11){
            m.beam(Paint,{x,k*.534,1.234},{x,k*1.288,1.702},.076,.105);
            m.box(Iron,{x,k*1.329,1.642},{.072,.124,.097});
        }
        m.tube(Iron,{-1.09,k*1.366,1.627},{-L+.307,k*1.366,1.627},.027);
        m.box(Seal,{-L*.537,k*1.267,1.556},{L-.81,.137,.127});
        for(int j=0;j<3;j++){
            const double z=1.313+.079*j;
            pipe(m,j==2?Alloy:Iron,{-2.047,k*1.428,z},{-1.753,k*1.481,z+.54},{-1.716,k*1.211,1.768},.021);
        }
    }
    if(!winter)return;
    cabPlate(m,{-.868,0,h+.361},{1,0,0},{0,1,0},0);
    winterPlate(m,h-.262);


    // The top of the tank engine's bunker is almost level with the
    // cab sill. A narrow gutter runs around a shallow arched roof.
    const auto roof=[&](double x,int j,double lower){
        const double y=1.541*(j-16)/16.;
        return V{x,y,4.211-.071*y*y-lower};
    };
    for(int j=0;j<32;j++){
        for(double down:{0.,.085})
            m.quad(Paint,roof(-L+.32,j,down),roof(-L-2.86,j,down),roof(-L-2.86,j+1,down),roof(-L+.32,j+1,down));
        for(double x:{-L+.32,-L-2.86})
            m.quad(Iron,roof(x,j,0),roof(x,j+1,0),roof(x,j+1,.085),roof(x,j,.085));
    }
    m.box(Paint,{-L-1.399,0,4.226},{.964,1.173,.156});
    for(int k:{-1,1}){
        const double y=k*1.356;
        m.tube(Paint,{-L+.31,k*1.524,4.047},{-L-2.86,k*1.524,4.047},.056);
        m.tube(Iron,{-L-2.6,k*1.444,4.047},{-L-2.6,k*1.444,1.183},.033);
        for(double z:{2.298,3.281}){
            m.beam(Paint,{-L,k*1.455,z},{-L-.981,k*1.455,z},.122,.073);
            m.beam(Iron,{-L+.024,k*.718,z+.417},{-L+.024,k*1.37,z+.417},.073,.062);
        }
        for(double x:{-.036,-.886,-.932})
            m.beam(Paint,{-L+x,k*1.452,2.28},{-L+x,k*1.452,3.33},.089,.09);
        for(double z:{1.332,2.238,3.372,3.983}){
            const double width=z>3?2.503:.855;
            for(double x=.108;x<width;x+=.135){
                V p{-L-x,k*1.448,z};
                m.tube(Iron,p,p+V{0,k*.023,0},.018,6);
            }
        }
        cabPlate(m,{-L-.487,k*1.462,2.011},{0,double(k),0},{-double(k),0,0},k);
        // Tank seams, inspection hatches, feed water pipes and handrail.
        for(double z:{1.86,2.214,2.683}){
            for(int j=0;j<=33;j++){
                V a{-L*.416-j*.136,k*1.328,z};
                m.tube(Iron,a,a+V{0,k*.024,0},.014,6);
            }
        }
        for(double x:{-3.4,-4.91,-6.414,-7.856}){
            m.beam(Paint,{x,y,1.813},{x,y,2.749},.035,.017);
            m.tube(Paint,{x,y,2.744},{x,k*1.376,2.971},.026,7);
            m.tube(Iron,{x,k*1.225,2.773},{x,k*1.225,2.867},.046,10);
        }
        m.tube(Paint,{-3.363,k*1.377,2.953},{-L+.203,k*1.377,2.953},.027);
        m.tube(Iron,{-3.309,k*1.332,2.801},{-L+.129,k*1.332,2.801},.032);
        m.tube(Paint,{-3.383,k*1.136,2.735},{-3.383,k*1.136,2.925},.159,22);
        m.tube(Iron,{-3.383,k*1.136,2.909},{-3.383,k*1.136,2.956},.178,22);
        pipe(m,Iron,{-3.474,k*1.24,2.723},{-3.034,k*1.211,2.884},{-3.034,k*.701,3.132},.054);
        for(int j=0;j<2;j++){
            const double x=-2.479-j*.343;
            m.tube(Paint,{x,k*1.105,1.825},{x,k*1.105,2.587},.137,14);
            for(int n=0;n<8;n++){
                const double z=1.86+n*.074;
                m.tube(Iron,{x,k*1.105,z},{x,k*1.105,z+.03},.151,14);
            }
            pipe(m,Iron,{x,k*1.141,1.92},{x,k*1.421,1.89},{x-.312,k*1.169,1.235},.039);
        }
        for(double x:{-3.716,-6.41}){
            for(double z:{2.128,2.264,2.4}){
                m.tube(Paint,{x,y,z},{x,y+k*.052,z},.04,8);
                m.tube(Iron,{x,y+k*.052,z},{x+.319,y+k*.052,z},.019,7);
                m.tube(Paint,{x+.319,y,z},{x+.319,y+k*.052,z},.04,8);
            }
        }
        for(double x:{-L-2.7,-12.29})m.tube(Paint,{x,k*1.306,2.76},{x,k*1.306,3.317},.034);
        for(double z:{3.006,3.296})
            m.tube(Iron,{-L-2.7,k*1.306,z},{-12.29,k*1.306,z},.027);
        m.tube(Iron,{-L-2.793,k*.517,1.424},{-12.437,k*1.33,1.364},.105);
        // Sloping pilot and the short lower snow blade.
        const V low{.226,.073*k,.138},right{-.296,1.451*k,.187};
        const V top{-.133,.067*k,.607},rear{-.476,1.332*k,.856};
        m.quad(Paint,low,right,rear,top);
        m.beam(Iron,low,right,.072,.062);
        m.beam(Seal,top,rear,.093,.09);
        for(int j=0;j<5;j++){
            const double t=(j+.5)*.2;
            m.beam(Paint,low+(right-low)*t,top+(rear-top)*t,.046,.068);
        }
    }
    // Whistle, steam lines and sand delivery pipes on the upper boiler.
    for(double k:{-.626,.626}){
        for(double x:{-4.33,-5.97}){
            pipe(m,Iron,{x,k*.54,3.49},{x+.175,k*1.277,3.259},{x-.29,k*1.72,2.797},.024);
        }
        m.tube(Iron,{-2.41,k,3.136},{-7.64,k,3.136},.039);
        for(int j=0;j<11;j++){
            double x=-2.61-j*.414;
            m.tube(Iron,{x,k,3.136},{x+.048,k,3.136},.053);
        }
        m.tube(Stripe,{-6.48,k*.52,3.23},{-6.48,k*.52,3.75},.048);
        m.tube(Stripe,{-6.48,k*.52,3.644},{-6.48,k*.52,3.805},.079);
    }
}
}
