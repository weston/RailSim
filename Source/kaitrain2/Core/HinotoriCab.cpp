#include "Hinotori.h"
#include "Express.h"

namespace rail::hino {
// One raked canopy. The side returns sweep much further back than the
// middle of the screen. The wiper linkage samples this surface too.
V point(double y,double z,double outward){
    const double a=std::abs(y);
    const double t=express::unit((z-1.853)/2.282);
    const double corner=.041*a*a+.453*express::arc(y,1.187);
    const double x=.049+.422*t+2.541*(1.-std::sqrt(1.-std::pow(t,1.631)))+
                   corner*(1.-.832*t)+.185*std::max(0.,1.817-z);
    return {-x+outward,y,z};
}
namespace {
double crown(double y){
    return 3.775+.36*std::sqrt(std::max(0.,1.-std::pow(y/1.65,6)));
}
// The dark eyebrow wraps around the upper saloon sight line. The two
// lookouts are separated by an internal transom behind the continuous pane.
constexpr double edge[]={.95,.984,1.24,1.746,1.796,1.841,1.916,1.96,2.065,
    2.237,2.29,2.44,2.614,2.846,3.064,3.244,3.403,3.427,3.452,3.57,3.646,3.748,
    3.815,3.88,3.94,3.988,4.042,4.084,4.106,4.121,4.13,4.135};
double height(double y,int i){
    return i<=21?edge[i]:std::lerp(edge[21],crown(y),(edge[i]-edge[21])/(4.135-edge[21]));
}
V normal(double y,double z){
    auto dy=point(y+.0001,z,0)-point(y-.0001,z,0);
    auto dz=point(y,z+.0001,0)-point(y,z-.0001,0);
    return dy.cross(dz).unit();
}
Surface face(double a,int i){
    if(i==0)return Rubber;
    if(i<4)return Paint;
    const double limit=1.237;
    if(a>limit)return Paint;
    if(a<1.141 && ((i>=10 && i<16) || (i>=18 && i<23)))return Glazing;
    if(i>=27)return Body;
    return Seal;
}
void canopy(Model& m){
    constexpr double strips[]={0.,.124,.311,.467,.551,.656,.826,.98,1.073,1.141,
        1.157,1.187,1.237,1.286,1.364,1.423,1.489,1.548,1.594,1.625,1.641,1.65};
    for(int k:{-1,1})for(size_t j=1;j<std::size(strips);j++){
        double a=k*strips[j-1],b=k*strips[j];
        if(k<0)std::swap(a,b);
        for(int i=0;i<31;i++){
            if(i<=1 && std::abs(a+b)<1.102)continue; // recess for emergency coupler
            auto p=[](double y,int n){return point(y,height(y,n),0.);};
            V r=p(a,i),s=p(b,i),t=p(b,i+1),u=p(a,i+1);
            m.smooth(face(std::abs(a+b)*.5,i),r,s,t,u,normal(a,r.z),normal(b,s.z),normal(b,t.z),normal(a,u.z));
        }
        auto r=point(a,crown(a),0.),t=point(b,crown(b),0.);
        auto up=[](V p){return V{0.,.663*std::pow(p.y/1.65,5),(p.z-3.775)/.36}.unit();};
        Surface shoulder=std::abs(a+b)*.5>1.563?Paint:Body;
        m.smooth(shoulder,r,t,{-seam,b,t.z},{-seam,a,r.z},up(r),up(t),up(t),up(r));
    }
    for(int k:{-1,1}){
        const double y=1.65*k;
        auto station=[&](int i,int col){
            const V p=point(y,height(y,i),0);
            // Rounded triangular side lights sweep up behind the lower
            // windscreen. Their bottom edge remains above the gold band.
            // Run the window belt up into the roof shoulder and keep
            // its two long edges level with the passenger windows.
            double u[]={0.,.046,.126,.158,.853,.889,1.};
            // The lookout rises to a point immediately ahead of the
            // crew door. The shallow lower return is nearly horizontal.
            if(col==2 || col==3){
                const double inset=i<=9?.317:i==10?.278:i==11?.183:i==12?.163:
                                   i==13?.181:i==14?.207:i==15?.27:.344;
                u[col]+=inset;
            }
            if(col==4)u[col]=i<=10?.667:i==11?.796:i>=16?.635:.823;
            return V{std::lerp(p.x,-seam,u[col]),y,p.z};
        };
        for(int i=0;i<31;i++)for(int j=0;j<6;j++){
            Surface s=i==0?Rubber:i<10 || i>=20 || j==0?Paint:Seal;
            if(i>=11 && i<16 && j==3)s=Glazing;
            m.quad(s,station(i,j),station(i,j+1),station(i+1,j+1),station(i+1,j));
        }
        for(int j=0;j<6;j++){
            const double z=1.854+j*.079,t=z+.018+j*.009,u=1.654*k;
            m.quad(Body,{-.777-.064*j,u,z},{-seam,u,z},{-seam,u,t},{-.814-.064*j,u,t});
        }
        m.quad(Stripe,{-.782,k*1.652,1.803},{-seam,k*1.652,1.736},
                       {-seam,k*1.652,1.797},{-.782,k*1.652,1.86});
    }
}
void lights(Model& m,bool rear){
    // Two rows of twenty individual cells. Each pair shares one halo.
    for(int k:{-1,1}){
        for(int i=0;i<10;i++)for(int row=0;row<2;row++){
            const double y=k*(.052+.1*i),z=1.895+.074*row;
            const V p=point(y,z,.017),n=V{1.,y*.076,.112}.unit();
            m.tube(Iron,p-n*.011,p,.044,12);
            m.tube(Silver,p,p+n*.006,.034,12);
            const V lens=p+n*.009;
            m.tube(rear?Console:Light,p+n*.006,lens,.027,12);
            if(!rear && row==0)m.lamps.push_back({lens,.034,n});
        }
        V p=point(k*1.068,1.917,.018),n=V{1,.087*k,.113}.unit();
        m.tube(Rubber,p-n*.009,p,.061,14);
        m.tube(rear?RedLight:Carmine,p,p+n*.011,.048,14);
        if(rear)m.lamps.push_back({p+n*.011,.046,n});
    }
}
void skirt(Model& m){
    constexpr double sections[]={0.,.551,.628,.784,1.073,1.237,1.423,1.548,1.625,1.65};
    for(int k:{-1,1}){
        auto ring=[&](double a,int i){
            const V v=point(k*a,.95,0);
            const double r=express::unit((a-.954)/.696);
            switch(i){
                case 0:return v;
                case 1:return v+V{-.039,0,-.194};
                case 2:return v+V{-.081,0,-.53+.077*r};
                case 3:return v+V{-.164,0,-.611+.112*r};
                default:return v+V{-.181,0,-.676+.112*r};
            }
        };
        for(int i=0;i<4;i++){
            for(int j=1;j<9;j++){
                double a=sections[j],b=sections[j+1];
                m.quad(i==3?Rubber:j==1?Seal:Paint,ring(a,i),ring(a,i+1),ring(b,i+1),ring(b,i));
            }
            V a=ring(1.65,i),b=ring(1.65,i+1);
            auto r=[&](V v){return V{-seam,v.y,.914+.049*(v.z-.41)};};
            m.quad(i==3?Rubber:Paint,a,b,r(b),r(a));
        }
        auto q=point(.551*k,1.24,0);
        m.quad(Seal,q,{-1.116,q.y,1.24},{-1.116,q.y,.338},ring(.551,3));
        m.quad(Seal,q,point(0.,1.24,0.),{-1.116,0,1.24},{-1.116,q.y,1.24});
        for(size_t i=1;i<std::size(sections);i++){
            const V a=ring(sections[i-1],4),b=ring(sections[i],4);
            m.quad(Rubber,a,b,{-seam,b.y,.896},{-seam,a.y,.896});
        }
    }
    m.box(Seal,{-1.117,0,.793},{.089,1.157,.911});
    m.box(Iron,{-.751,0,.845},{.843,.313,.157});
    m.box(Rubber,{-.371,0,.89},{.201,.481,.274});
    m.box(Iron,{-.267,0,.898},{.079,.318,.169});
    m.box(Rubber,{-.222,0,.897},{.013,.205,.084});
    m.box(Rubber,{-.638,0,.463},{.607,1.102,.243});
    m.box(Paint,{-.339,0,.449},{.058,1.102,.217});
    for(int k:{-1,1})m.tube(Alloy,{-.413,.193*k,.841},{-.263,.193*k,.841},.036,10);
}
}
void cab(Model& m,const Spec&,bool rear){
    canopy(m);
    lights(m,rear);
    skirt(m);
    m.box(Console,{-2.197,0,1.082},{2.096,3.19,.116});
    m.box(CabSlate,{-4.721,0,1.664},{.087,3.129,1.068});
    for(int k:{-1,1}){
        m.box(Seal,{-4.712,.579*k,3.052},{.063,.043,1.733});
        m.box(Glazing,{-4.72,1.069*k,3.052},{.017,.934,1.713});
        m.box(Silver,{-4.68,1.027*k,2.209},{.038,1.105,.026});
        m.box(Seal,{-4.703,1.55*k,3.06},{.069,.067,1.744});
    }
    m.box(Glazing,{-4.721,0,3.052},{.018,1.118,1.713});
    m.box(Seal,{-4.707,0,3.926},{.072,3.077,.095});
    m.box(Console,{-4.682,-.257,2.293},{.072,.234,.113});
    m.box(Silver,{-4.61,-.257,2.293},{.074,.227,.038});
}
}
