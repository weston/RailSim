#include "Engines.h"
#include "Janney.h"
#include "Yamaguchi.h"
#include "Ginga.h"
#include "Swallow.h"
#include "Umekoji.h"
#include "Hito.h"
#include "NumberPlate.h"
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
void railings(Model& m,double height,int side,bool firstD51){
    const double k=side;
    auto post=[&](double x,double y,double z){return V{x,y*k,z};};
    if(firstD51){
        // 1 has clean cheeks on the buffer beam with polished full
        // height grab rails, open steps and no bank of air hoses.
        const double top=2.357;
        for(double y:{1.179,1.316}){
            m.tube(Silver,post(-.349,y,1.026),post(-.349,y,top-.057),.019);
            pipe(m,Silver,post(-.349,y,top-.057),post(-.349,y,top),
                post(-.349,1.247,top),.019,7);
            for(double z:{1.073,1.237}){
                m.tube(Alloy,post(-.419,y,z),post(-.307,y,z),.034);
                m.tube(Stripe,post(-.311,y,z),post(-.298,y,z),.018,6);
            }
        }
        for(double z:{.563,.871}){
            m.box(Iron,post(-.706,1.257,z),{.436,.319,.051});
            m.box(Alloy,post(-.482,1.257,z+.015),{.021,.312,.052});
            for(int i=0;i<5;i++)
                m.box(Seal,post(-.856+i*.076,1.246,z+.031),{.041,.274,.021});
        }
        for(double x:{-.912,-.491})m.box(Paint,post(x,1.133,.816),{.052,.069,.541});
        m.tube(Paint,post(-1.326,1.296,1.704),post(-1.326,1.296,2.072),.024,9);
        m.tube(Iron,post(-1.326,1.222,2.072),post(-1.326,1.314,2.072),.028,9);
        m.tube(Silver,post(-1.326,1.296,2.071),post(-.349,1.316,2.153),.019,10);
        m.tube(Silver,post(-.23,0,1.204),post(-.23,1.24,1.204),.019);
        for(double y:{.412,.854})m.tube(Stripe,post(-.339,y,1.204),post(-.206,y,1.204),.026);
        // Three footholds step up beside the low rectangular tool locker.
        for(int j=0;j<3;j++){
            const double x=-.54-.223*j;
            m.box(Iron,post(x,.792,1.571+.09*j),{.204,.208,.028});
            m.box(Paint,post(x+.062,.772,1.526+.09*j),{.027,.151,.101});
        }
        return;
    }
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
    // The larger train pipe occupies the driver's side. The remaining
    // hoses return beneath the footplate through separate elbows.
    for(int i=0;i<2;i++){
        const double y=.779+i*.153;
        m.tube(Iron,post(-.384,y,.954),post(-.232,y,.954),.059,10);
        m.tube(Seal,post(-.263,y,.954),post(-.175,y,.851),.042,8);
        m.tube(Iron,post(-.175,y,.851),post(-.164,y,.755),.047,8);
        m.tube(Alloy,post(-.17,y,.814),post(-.163,y,.776),.049,8);
        pipe(m,Rubber,post(-.164,y,.76),post(.027,y,.067),post(-.536,y+.119,.502),.032);
        m.tube(Iron,post(-.519,y+.119,.496),post(-.618,y+.129,.587),.048,9);
        m.tube(Paint,post(-.618,y+.129,.591),post(-.618,y+.129,.995),.043,8);
    }
    m.tube(Seal,post(-.201,1.115,1.161),post(-.201,1.115,.648),.042);
    m.tube(Paint,post(-.418,1.115,1.166),post(-.174,1.115,1.166),.066);
    m.tube(Iron,post(-.224,.367,1.191),post(-.224,1.181,1.191),.026);
    for(double y:{.405,.861,1.173})
        m.tube(Iron,post(-.36,y,1.196),post(-.185,y,1.196),.031,8);
    m.tube(Seal,post(-.495,.931,1.393),post(-.313,.931,1.393),.119,20);
    m.tube(Rust,post(-.313,.931,1.393),post(-.295,.931,1.393),.087,20);
}

// Boiler fittings are outside the smokebox door, below the cab sight lines.
// Leave room between the running board and the swept envelopes of the rods.
void auxiliaries(Model& m,const Spec& s,double r,double h){
    const double L=s.nose();
    const bool old=s.bodySeries()==Series::Mogul || s.series==Series::Consolidation;
    const bool heavy=s.bodySeries()==Series::D51 || s.series==Series::C62;
    // The feedwater heater sits across the pilot on these two classes.
    if(s.series==Series::C57 || s.bodySeries()==Series::C58){
        m.tube(Paint,{-.659,-.817,1.729},{-.659,.817,1.729},.203,24);
        for(double k:{-1.,1.}){
            m.tube(Iron,{-.659,k*.667,1.729},{-.659,k*.713,1.729},.225,24);
            m.tube(Iron,{-.659,k*.813,1.729},{-.659,k*.839,1.729},.174,20);
            pipe(m,Paint,{-.658,k*.83,1.728},{-.616,k*1.152,1.72},{-1.425,k*.949,2.114},.061,6);
        }
    }else if(!old){
        m.box(Paint,{-.993,0,1.613},{.323,1.002,.389});
        m.box(Iron,{-.824,0,1.606},{.025,.84,.305});
        m.box(Paint,{-.806,0,1.61},{.025,.777,.251});
        m.tube(Alloy,{-.761,-.142,1.662},{-.761,.142,1.662},.018);
        for(double y:{-.142,.142})m.tube(Alloy,{-.824,y,1.662},{-.76,y,1.662},.021);
    }
    for(double k:{-1.,1.}){
        // Superheater line, split braces and curved sanding pipes from
        // the high saddle down to the leading driving axle.
        const double y=k*(r+.053);
        const double z=h+r*.554;
        const double x=-L*(old?.45:.554);
        V line{-L+.283,k*(r*.845+.047),z};
        m.tube(Iron,line,{-1.33,line.y,line.z},.038,8);
        pipe(m,Iron,line,line+V{-.132,0,0},line+V{-.163,-.139*k,-.065},.038,5);
        for(double a=1.54;a<L;a+=1.09){
            m.tube(Alloy,{-a,line.y,z},{-a-.029,line.y,z},.049,8);
            m.tube(Paint,{-a,line.y,z},{-a,line.y*.883,z-.055},.017,6);
        }
        for(double dir:{-1.,1.}){
            double start=x+dir*.126;
            V elbow{start+dir*.212,y,h-.024};
            pipe(m,Iron,{start,k*.321,h+r+.129},{start+dir*.21,y,h+.675},elbow,.026,7);
            pipe(m,old?Stripe:Iron,elbow,{start+dir*.32,y,2.311},
                {start+dir*.794,k*1.049,1.657},.026,6);
            m.tube(Alloy,elbow,elbow+V{0,0,.058},.046,6);
        }
        // Horizontal reservoir with end caps. The air pump on the
        // opposite running board has a distinct finned silhouette.
        double a=-L+1.646,offset=heavy?1.203:1.124;
        double radius=heavy?.197:.169;
        if(k>0){
            const double b=s.series==Series::Consolidation?1.409:1.038;
            double zc=1.832+radius;
            m.tube(Paint,{a-b,k*offset,zc},{a+b,k*offset,zc},radius,24);
            for(double dir:{-1.,1.}){
                V p{a+dir*b,offset,zc};
                m.tube(Iron,p,p+V{.038*dir,0,0},radius*.84,18);
                m.tube(Stripe,p+V{.039*dir,0,0},p+V{.093*dir,0,0},.051,8);
                m.tube(Iron,{a+dir*.693*b,offset,zc},{a+dir*.693*b+.071,offset,zc},radius+.012,20);
                m.box(Iron,{a+dir*.693*b+.035,offset,1.836},{.11,.298,.124});
                pipe(m,Iron,p+V{.086*dir,0,0},p+V{.351*dir,0,0},p+V{.241*dir,-.29,.195},.027,6);
            }
        }else{
            const int count=heavy?2:1;
            for(int j=0;j<count;j++){
                double dx=a+.451*j;
                V base{dx,k*offset,1.802};
                auto cyl=[&](Surface mat,double z,double top,double rad,int sides=14){
                    m.tube(mat,base+V{0,0,z},base+V{0,0,top},rad,sides);
                };
                cyl(Paint,0.,.857,.094);
                cyl(Paint,.036,.412,.165);
                cyl(Paint,.557,.843,.148);
                for(int i=0;i<7;i++)cyl(Iron,.045+.048*i,.067+.048*i,.187);
                for(double z:{.395,.541,.788})cyl(Iron,z,z+.043,.173);
                cyl(Stripe,.853,.909,.073,8);
                pipe(m,Iron,base+V{0,0,.889},base+V{0,0,1.118},{dx+.445,y,h+.161},.041,6);
                pipe(m,Paint,base+V{0,-.132,.247},base+V{0,-.391,.038},base+V{.311,-.185,-.086},.031,5);
            }
            pipe(m,Stripe,{-L+.018,y,2.4},{a-.466,k*1.318,2.422},{a,k*offset,2.377},.022,8);
        }
        if(old){
            // Curved splasher and bright step up onto the higher footboard.
            auto p=[&](int i,double edge){
                double u=i/12.;
                return V{-.841-u*1.221,k*edge,1.549+.237*u*u*(3.-2.*u)};
            };
            for(int i=0;i<12;i++){
                m.quad(Paint,p(i,.913),p(i+1,.913),p(i+1,1.425),p(i,1.425));
                m.beam(Silver,p(i,1.425),p(i+1,1.425),.034,.063);
            }
            const double height=h-.264;
            m.box(Paint,{-2.126,k*1.118,(height+1.753)*.5},{.399,.453,height-1.753});
            m.box(Iron,{-2.126,k*1.118,height},{.451,.518,.069});
            for(double dy:{-.112,.112}){
                V a{-2.127,k*(1.118+dy),height};
                m.tube(Stripe,a,a+V{0,0,.132},.066,10);
            }
        }
    }
}

// Original enamel artwork for the excursion. The sun rises through
// the valley behind two overlapping ridges of the Tanigawa range.
void gunmaMark(Model& m,double z){
    const V c{-.541,0,z},n{1,0,0};
    m.beam(Paint,c-n*.461,c,.133,.154);
    m.tube(Rubber,c-n*.045,c,.381,60);
    m.tube(Silver,c,c+n*.031,.374,60);
    m.tube(Stripe,c+n*.032,c+n*.043,.351,60);
    m.tube(CabBlue,c+n*.043,c+n*.047,.334,60);
    auto p=[&](double y,double dz,double depth=.052){return c+V{depth,y,dz};};
    m.tube(Plaster,p(.091,.139),p(.091,.139,.055),.099,36);
    for(int i=0;i<10;i++){
        double a=i*.68-.695;
        m.tube(Plaster,p(.091+.113*std::cos(a),.139+.113*std::sin(a)),
               p(.091+.141*std::cos(a),.139+.141*std::sin(a)),.0033,5);
    }
    auto peak=[&](Surface mat,double a,double b,double x,double h,double d){
        m.triangle(mat,p(a,-.024,d),p(b,-.024,d),p(x,h,d));
        m.quad(Shell,p(std::lerp(x,a,.4),std::lerp(h,-.024,.4),d+.001),
               p(x,h,d+.001),p(std::lerp(x,b,.47),std::lerp(h,-.024,.47),d+.001),
               p(x+.008,h-.047,d+.001));
    };
    peak(CabMist,-.161,.302,.175,.148,.058);
    peak(CabTurquoise,-.329,.083,-.127,.204,.061);
    peak(Blue,-.236,.277,-.035,.117,.064);
    for(double k:{1.,-1.})
        for(int j=0;j<4;j++){
            double y=k*(.216+j*.027),h=.043-(j%3)*.017;
            m.triangle(CabGreen,p(y-.028,-.029,.068),p(y+.028,-.029,.068),p(y,h,.068));
        }
    m.beam(Stripe,p(-.321,-.031,.07),p(.321,-.031,.07),.009,.009);
    numberPlate(m,p(0,-.105,.069),n,{0,1,0},"SL GUNMA",.069,Shell,Paint,false);
    numberPlate(m,p(0,-.217,.069),n,{0,1,0},"498",.081,Stripe,Paint,false);
}

void snowPlough(Model& m){
    // A shallow two-wing blade below the pocket. The face rolls
    // forward to a separate replaceable cutting edge at rail level.
    for(double k:{1.,-1.}){
        auto p=[&](double t,double u){
            return V{.252-.327*u+.068*std::cos(t*pi*1.57)-.197*t,
                     k*1.357*u,.186+.426*t+.157*u*u*u*u*u*u*u};
        };
        for(int i=0;i<12;i++){
            double u=i/12.,v=(i+1)/12.;
            for(int j=0;j<5;j++){
                double t=j*.2;
                m.quad(!j?Iron:Paint,p(t,u),p(t,v),p(t+.2,v),p(t+.2,u));
            }
            V stud=p(.097,v-.039);
            m.tube(Iron,stud-V{.004,0,0},stud+V{.006,0,0},.012,6);
            m.beam(Iron,p(1.,u),p(1.,v),.041,.023);
        }
        for(double t:{.229,.606,.885}){
            m.beam(Iron,p(.467,t)-V{.041,0,0},{-.531,k*t*1.21,.946},.084,.072);
            m.beam(Paint,p(.865,t)-V{.017,0,0},{-.571,k*t*1.21,.859},.063,.054);
        }
    }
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
} // namespace


void steamDetails(Model& m,const Spec& s,Model& frame,bool helper){
    const auto g=steamLayout(s.series);
    const double L=s.nose(),r=g.barrel,h=2.425+r*.25;
    const bool winter=s.series==Series::C11;
    m.box(Paint,{-1.937,0,1.55},{1.721,1.133,.903});
    m.box(Iron,{-1.982,0,1.853},{1.692,r*1.91,.437});
    frame.box(Seal,{-1.108,0,1.398},{1.541,2.14,.253});
    for(int j=0;j<7;j++)frame.box(Paint,{-.39-j*.143,0,1.534},{.119,2.64,.052});
    frame.box(Iron,{-.34,0,1.262},{.135,2.687,.1});
    for(int i=-9;i<=9;i++){
        if(std::abs(i)<2)continue;
        for(double z:{.947,1.177})frame.tube(Iron,{-.325,i*.131,z},{-.284,i*.131,z},.029,7);
    }
    knuckle(frame,.143,1);
    trainPipe(frame,-.316,1,-.513);
    frame.box(Seal,{-.315,0,.867},{.067,.416,.291});
    frame.box(Iron,{-.224,0,.749},{.203,.309,.075});
    for(double y:{-.168,.168}){
        frame.box(Iron,{-.254,y,.842},{.128,.036,.232});
        for(double z:{.77,.92})frame.tube(Alloy,{-.191,y,z},{-.171,y,z},.017,6);
    }
    frame.tube(Alloy,{-.151,-.854,1.195},{-.151,.796,1.195},.02,8);
    frame.tube(Iron,{-.162,.216,1.195},{-.036,.019,1.045},.014,8);
    for(double y:{-.791,-.259,.259,.736}){
        frame.tube(Paint,{-.322,y,1.195},{-.137,y,1.195},.034,8);
    }

    // Carry the pilot wheels on an inside frame below the cylinder block.
    const double pivotX=(g.pilotX(0)+g.pilotX(g.pilot-1))*.5;
    frame.box(Iron,{pivotX,0,.703},{.32,1.121,.194});
    frame.tube(Seal,{pivotX,0,.755},{pivotX,0,.941},.192,14);
    for(int k:{-1,1}){
        railings(frame,2.191,k,s.degoichi());
        double rail=k*.497;
        frame.box(Iron,{pivotX,rail,.693},{g.pilot==1?1.297:2.39,.151,.195});
        for(int j=0;j<g.pilot;j++){
            double x=g.pilotX(j);
            frame.tube(Paint,{x,k*.37,g.pilotRadius},{x,k*.603,g.pilotRadius},.164,18);
            frame.box(Iron,{x,rail,.527},{.326,.203,.228});
            for(int leaf=0;leaf<4;leaf++){
                V center{x,rail,.759+.033*leaf};
                double half=.494-.064*leaf;
                for(int dir:{-1,1})
                    frame.beam(Seal,center,center+V{half*dir,0,.052},.091,.026);
            }
            for(double jx:{x-.414,x+.414}){
                frame.box(Iron,{jx,rail,.79},{.057,.124,.284});
                frame.tube(Alloy,{jx,rail,.686},{jx,k*.601,.686},.044,8);
            }
        }
        // Rocker trunnion under the running board. The reach rods pass
        // on the outside and the main connecting rod passes inside it.
        V pivot=rockerBearing(-g.first-g.spacing,g.radius,k);
        frame.tube(Iron,pivot-V{0,k*.159,0},pivot,.074,14);
        for(double dx:{-.275,.275})
            frame.beam(Paint,pivot-V{0,k*.066,0},{pivot.x+dx,k*1.277,1.651},.069,.075);
        for(int j=0;j<g.drivers;j++){
            const double x=-g.first-j*g.spacing;
            const double y=k*.902;
            // Shoe carriers stay inboard of the coupling rods, whose
            // inner face sweeps 1.005 frame from the centreline.
            for(double q:{-1.,1.}){
                const double hanger=x+q*(g.radius+.094);
                frame.beam(Paint,{hanger,y,g.radius-.216},{hanger,y,1.569},.059,.041);
                frame.tube(Iron,{hanger,y,1.43},{hanger,y+k*.073,1.43},.069,9);
                for(int t=0;t<4;t++){
                    auto v=[&](int i){
                        const double angle=-.31+i*.155;
                        return V{x+q*(g.radius+.042)*std::cos(angle),k*.792,
                            g.radius+(g.radius+.042)*std::sin(angle)};
                    };
                    frame.beam(Iron,v(t),v(t+1),.088,.076);
                }
                frame.tube(Seal,{hanger,y,g.radius-.204},{hanger,y+k*.039,g.radius-.204},.056,8);
            }
            frame.tube(Iron,{x,k*.632,g.radius},{x,k*.947,g.radius},.094,22);
            frame.tube(Paint,{x,k*.917,g.radius},{x,k*.969,g.radius},.076,7);
            // Leaf spring stack and the equalising beam above the axle.
            for(int t=0;t<5;t++){
                const double dx=.54-.062*t;
                V center{x,k*.61,1.425+.036*t};
                for(double dir:{-1.,1.})frame.beam(Paint,center,center+V{dir*dx,0,.096},.109,.033);
            }
            frame.box(Iron,{x,k*.622,1.515},{.14,.18,.209});
            for(double dir:{-1.,1.})
                frame.beam(Iron,{x+dir*.501,k*.65,1.599},{x+dir*.63,k*.58,1.214},.076,.102);
        }
        for(int i=0;i<g.trailing;i++){
            const double x=g.trailingX(i),z=g.trailingRadius;
            const double y=k*.961;
            frame.beam(Iron,{x-.681,y,.784},{x+.64,y,.784},.063,.191);
            for(double dir:{-1.,1.}){
                frame.beam(Paint,{x,y,.543},{x+.454*dir,y,.846},.164,.128);
                frame.beam(Paint,{x+.454*dir,y,.847},{x+.454*dir,y,1.288},.112,.097);
                for(int t=0;t<6;t++){
                    V p{x+.453*dir,y,.837+t*.042};
                    frame.tube(Iron,p,p+V{0,0,.031},.084,10);
                }
            }
            frame.tube(Seal,{x,k*.839,z},{x,y+k*.112,z},.192,16);
            frame.tube(Iron,{x,y+k*.112,z},{x,y+k*.142,z},.139,12);
            frame.box(Paint,{x,y+k*.129,z},{.164,.061,.151});
        }
        // Running board brackets.
        for(double x=-2.71;x> -L+.27;x-=1.11){
            m.beam(Paint,{x,k*.534,1.234},{x,k*1.288,1.702},.076,.105);
            m.box(Iron,{x,k*1.329,1.642},{.072,.124,.097});
        }
        m.tube(Iron,{-1.09,k*1.366,1.627},{-L+.307,k*1.366,1.627},.027);
        m.box(Seal,{-L*.537,k*1.267,1.556},{L-.81,.137,.127});
        for(int j=0;j<3;j++){
            // Unions sit on the crown of the valve chest on every
            // class, including the small drivers on the 9600.
            const double z=g.radius+valveHeight+.123;
            V socket{chestCenter+.118*(j-1),k*1.236,z};
            frame.tube(Iron,socket,socket+V{0,0,.044},.048,12);
            frame.tube(Bronze,socket+V{0,0,.039},socket+V{0,0,.058},.037,6);
            pipe(m,j==2?Alloy:Iron,socket+V{0,0,.053},{socket.x-.013,k*1.394,1.533+.053*j},
                 {-1.716+.072*j,k*1.211,1.768},.019);
        }
    }
    if(!winter){
        auxiliaries(m,s,r,h);
        if(s.series==Series::Yamaguchi && !s.tandem())yama::d51(m,s);
        if(s.yamaguchi())yama::decorate(m,s,h,helper);
        if(s.series==Series::Ginga)ginga::mark(m,h-.155);
        if(s.series==Series::Paleo){
            const V center{-.595,0,2.339},axis{1,0,0};
            m.beam(Iron,center-axis*.414,center,.114,.104);
            m.tube(Iron,center-axis*.051,center,.402,64);
            m.tube(Bronze,center,center+axis*.014,.394,64);
            m.tube(Stripe,center+axis*.014,center+axis*.029,.383,64);
            m.tube(Body,center+axis*.029,center+axis*.038,.355,64);
            for(int i=0;i<12;i++){
                double a=i*pi/6;
                V p=center+V{.029,.369*std::cos(a),.369*std::sin(a)};
                m.tube(Bronze,p,p+axis*.012,.008,7);
            }
            numberPlate(m,center+axis*.041,axis,{0,1,0},"PALEO",.097,Stripe,Body,false);
            numberPlate(m,center+V{.041,0,-.122},axis,{0,1,0},"363",.063,Stripe,Body,false);
            for(int j=0;j<5;j++){
                const double t=j*2.*pi/5.;
                V p=center+V{.043,.077*std::sin(t),.177+.077*std::cos(t)};
                m.tube(Plaster,p,p+axis*.006,.052,16);
            }
            V stamen=center+V{.043,0,.177};
            m.tube(Yellow,stamen,stamen+axis*.007,.035,20);
        }
        if(s.umekoji())kyoto::blossom(m,{-.592,0,h-.634},1,.287);
        if(s.swallow())swallow::headboard(m,{-.589,0,h-.579},false);
        if(s.series==Series::Hitoyoshi)hito::trimEngine(m,h);
        if(s.series==Series::Gunma){
            gunmaMark(m,h-.695);
            snowPlough(frame);
        }
        return;
    }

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
        frame.quad(Paint,low,right,rear,top);
        frame.beam(Iron,low,right,.072,.062);
        frame.beam(Seal,top,rear,.093,.09);
        for(int j=0;j<5;j++){
            const double t=(j+.5)*.2;
            frame.beam(Paint,low+(right-low)*t,top+(rear-top)*t,.046,.068);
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
