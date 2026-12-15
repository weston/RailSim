#include "GranClass.h"
#include "NumberPlate.h"
#include <cmath>

namespace rail {
namespace {
// Tangent patches on the six faces of a rounded rectangular cushion.
// The radii can differ so a flat head pillow still has generous corners.
void cushion(Model& m,Surface finish,V center,V half,V radius){
    const V inner=half-radius;
    const V axes[]={{1,0,0},{0,1,0},{0,0,1}};
    const double a[]={inner.x,inner.y,inner.z},r[]={radius.x,radius.y,radius.z};
    struct Point {V p,n;};
    for(int j=0;j<3;++j)for(double sign:{-1.,1.}){
        int u=(j+1)%3,v=(j+2)%3;
        if(sign<0)std::swap(u,v);
        auto sample=[&](int b,int c){
            V offset=axes[j]*(sign*a[j])+axes[u]*(b<3?-a[u]:a[u])+axes[v]*(c<3?-a[v]:a[v]);
            auto t=[](int i){return i<3?(i-2)*.5:(i-3)*.5;};
            V n=(axes[j]*sign+axes[u]*t(b)+axes[v]*t(c)).unit();
            return Point{center+offset+V{n.x*r[0],n.y*r[1],n.z*r[2]},
                V{n.x/r[0],n.y/r[1],n.z/r[2]}.unit()};
        };
        for(int b=0;b<5;++b)for(int c=0;c<5;++c){
            auto p=sample(b,c),q=sample(b+1,c),s=sample(b+1,c+1),w=sample(b,c+1);
            m.smooth(finish,p.p,q.p,s.p,w.p,p.n,q.n,s.n,w.n);
        }
    }
}

void seatBack(Model& m){
    cushion(m,Plaster,{.013,0,.395},{.071,.266,.401},{.052,.091,.091});
    for(double k:{-1.,1.}){
        cushion(m,Plaster,{.069,k*.216,.38},{.057,.054,.361},{.039,.043,.09});
        m.tube(Linen,{.128,k*.212,.127},{.128,k*.212,.621},.004,6);
    }
    // Diamond stitching pinches the leather between individual tufts.
    // Share edge normals so the embossing catches light from the side.
    constexpr double w=.177;
    auto sample=[](int i,int j){
        const double y=(i-9)*w/9,z=.053+j*.019;
        const double u=std::cos((i+j)*pi/6.),v=std::cos((i-j)*pi/6.);
        return V{.085+.005*(1.+u)*(1.+v),y,z};
    };
    auto normal=[&](int i,int j){
        return (sample(i+1,j)-sample(i-1,j)).cross(sample(i,j+1)-sample(i,j-1)).unit();
    };
    for(int i=0;i<18;++i)for(int j=0;j<26;++j){
        m.smooth(Plaster,sample(i,j),sample(i+1,j),sample(i+1,j+1),sample(i,j+1),
            normal(i,j),normal(i+1,j),normal(i+1,j+1),normal(i,j+1));
    }
    for(int d:{-1,1})for(int t=-18;t<=42;t+=12){
        // Trace only the seam valleys. Trim the diagonals at the piping.
        int lo=std::max(0,d>0?-t:t-26),hi=std::min(18,d>0?26-t:t);
        if(lo>=hi)continue;
        V a=sample(lo,t+d*lo)+V{.0014,0,0},b=sample(hi,t+d*hi)+V{.0014,0,0};
        V gap{0,-d*.0011,.0011};
        m.quad(Oak,a-gap,b-gap,b+gap,a+gap);
    }
    cushion(m,Linen,{.126,0,.621},{.069,.211,.129},{.064,.089,.093});
}

void shell(Model& m){
    cushion(m,Rubber,{-.084,0,-.462},{.329,.328,.058},{.052,.039,.027});
    m.box(Console,{-.172,0,-.291},{.437,.53,.321});
    m.box(Iron,{.019,0,-.143},{.361,.528,.071});
    cushion(m,Timber,{-.608,0,.203},{.026,.328,.614},{.016,.078,.11});
    for(double k:{-1.,1.}){
        cushion(m,Console,{-.172,k*.316,-.167},{.453,.048,.306},{.07,.029,.092});
        m.box(Light,{.21,k*.273,-.477},{.029,.097,.012});
        m.box(Silver,{.219,k*.315,.128},{.119,.098,.021});
        m.tube(Iron,{.22,k*.314,.137},{.22,k*.314,.142},.039,16);
        m.tube(Rubber,{.22,k*.314,.14},{.22,k*.314,.144},.032,16);
        cushion(m,Plaster,{-.131,k*.318,.157},{.279,.046,.031},{.051,.02,.023});
        // Fixed side cheeks, with a curved leading edge inside the shell.
        constexpr V edge[]={{.089,0,.126},{-.032,0,.199},{-.127,0,.315},
            {-.225,0,.617},{-.29,0,.735},{-.354,0,.791},{-.463,0,.815},{-.591,0,.815}};
        for(int i=0;i<7;++i){
            V p=edge[i]+V{0,k*.31,0},q=edge[i+1]+V{0,k*.31,0};
            for(double t:{-1.,1.}){
                V a=p+V{0,t*k*.022,0},b=q+V{0,t*k*.022,0};
                if(t*k<0)std::swap(a,b);
                m.quad(t<0?Plaster:Timber,a,b,{b.x,b.y,.122},{a.x,a.y,.122});
            }
            m.beam(Plaster,p,q,.047,.016);
            m.tube(Silver,p+V{0,.022*k,0},q+V{0,.022*k,0},.008,8);
        }
    }
    m.box(Seal,{.012,-.271,.072},{.163,.015,.081});
    for(int j=-1;j<=1;j++)m.tube(j?Silver:Light,{j*.043+.012,-.269,.078},
        {j*.043+.012,-.257,.078},j?.011:.016,10);
    V start{-.371,.318,.741};
    for(int i=1;i<=7;++i){
        V next{-.371+.249*i/7.,.318-.036*i/7.,.741-.161*i*i/49.};
        m.tube(Silver,start,next,.013,8);
        start=next;
    }
    V end=start+V{.038,-.018,-.078};
    m.tube(Alloy,start,end,.021,12);
    m.tube(Light,end,end+V{.003,-.002,-.006},.017,12);
}
}

Recliner buildRecliner(){
    Recliner pieces;
    shell(pieces[0]);
    cushion(pieces[1],Plaster,{0,0,-.063},{.237,.275,.063},{.051,.037,.042});
    seatBack(pieces[2]);
    cushion(pieces[3],Plaster,{0,0,-.174},{.055,.254,.174},{.049,.043,.039});
    return pieces;
}

std::array<Frame,4> reclinerFrames(double fraction){
    double t=std::isfinite(fraction)?std::clamp(fraction,0.,1.):0.;
    t=t*t*(3.-2.*t);
    auto rotate=[](V p,double angle){
        double c=std::cos(angle),s=std::sin(angle);
        return Frame{p,{c,0,s},{0,1,0},{-s,0,c}};
    };
    // Slide forward as the back tilts. Both limits keep the moving
    // parts inside a 1.30 metre bay, even if the next chair is upright.
    V slide{.211*t,0,.003*t};
    return {Frame{},rotate(slide,.067*t),
        rotate(slide+V{-.203,0,-.009*t},(.18*(1.-t)+pi*.25*t)),
        rotate(slide+V{.191,0,-.115+.018*t},.026+.574*t)};
}

void granSaloon(Model& m,const RowPlan& layout,Seating* seats,bool drawSeats){
    const double front=-layout.start+.764,back=-layout.back()-.111;
    const double middle=(front+back)/2,span=front-back;
    m.box(Carmine,{middle,0,1.274},{span,3.169,.012});
    m.box(Linen,{middle,0,3.334},{span,2.209,.035});
    for(int k:{-1,1}){
        double x=k==1?front:back;
        m.box(Timber,{x,0,3.182},{.074,3.172,.389});
        constexpr double aisle=.361;
        for(double d:{-1.,1.}){
            double edge=aisle+d*.441;
            double w=1.58-std::abs(edge);
            m.box(Timber,{x,edge+d*w*.5,2.133},{.074,w,1.727});
            m.box(Silver,{x-.036*k,edge,2.139},{.028,.019,1.739});
            m.box(Silver,{x-.043*k,edge+d*w*.5,1.394},{.013,w,.026});
            m.box(Silver,{x-.043*k,edge+d*w*.5,2.296},{.013,w,.011});
        }
        numberPlate(m,{x-.043*k,aisle,3.133},{-double(k),0,0},{0,-double(k),0},"12",.108,Light,Console);
        m.box(Timber,{middle,k*1.568,1.778},{span,.035,1.012});
        m.box(Silver,{middle,k*1.541,2.271},{span,.056,.023});
        m.box(Timber,{middle,k*1.564,3.108},{span,.037,.217});
        m.box(Console,{middle,k*1.311,3.095},{span,.53,.073});
        m.box(Light,{middle,k*1.273,3.057},{span,.027,.015});
        // A continuous curved luggage locker, split into individual doors.
        for(int j=0;j<=layout.rows;++j){
            double center=-layout.start-j*layout.pitch;
            double a=j?center+.205:front,b=j<layout.rows?center-.205:back;
            m.box(Timber,{(a+b)*.5,k*1.571,2.637},{a-b,.029,.767});
            m.box(Plaster,{center,k*1.563,2.657},{.016,.023,.941});
            if(k>0)m.box(Light,{center,0,3.309},{.021,2.009,.02});
            if(j==layout.rows)break;
            double at=center-layout.pitch*.5;
            for(int l=0;l<6;++l){
                auto point=[&](int i){
                    return V{at,k*(.963+.109*std::pow(i/6.,2)),3.345-.218*i/6.};
                };
                m.beam(Linen,point(l),point(l+1),layout.pitch-.015,.016);
            }
            m.box(Silver,{at,k*1.083,3.122},{layout.pitch-.01,.058,.018});
            m.box(Alloy,{at,k*1.03,3.161},{.142,.026,.026});
        }
    }
    const auto pieces=drawSeats?buildRecliner():Recliner{};
    const auto poses=reclinerFrames(0);
    for(int j=0;j<layout.rows;++j)for(double y:{-1.164,-.388,1.125}){
        V p{-layout.start-(j+.5)*layout.pitch,y,1.805};
        if(seats)seats->push_back({p,0.});
        if(drawSeats)for(size_t part=0;part<pieces.size();++part){
            Frame f=poses[part];
            f.origin=f.origin+p;
            m.mount(pieces[part],f);
        }
    }
}
}
