#include "Express.h"

namespace rail::express {
namespace {
void daylight(Model& m,const Hull& h){
    // Twin roof lights follow the curved leading edge. Keep the central
    // rib and outer quarter panels in the champagne body finish.
    for(int k:{-1,1}){
        auto pt=[&](int i,double t,double lift){
            double y=k*(.116+1.278*std::sin(i*pi/42.));
            double x=h.point(y,h.roof(y)).x;
            return V{std::lerp(x-.024,-h.length+.275,t),y,h.roof(y)+lift};
        };
        for(int i=0;i<21;i++){
            int a=k>0?i:i+1,b=k>0?i+1:i;
            m.quad(Glazing,pt(a,0,.031),pt(b,0,.031),pt(b,1,.031),pt(a,1,.031));
            m.quad(Seal,pt(a,0.,.019),pt(b,0.,.019),pt(b,1.,.019),pt(a,1.,.019));
            for(double x:{0.,.581,1.})
                m.beam(Iron,pt(i,x,.045),pt(i+1,x,.045),.032,.026);
        }
        for(int i:{0,21})m.beam(Paint,pt(i,0,.049),pt(i,1,.049),.089,.026);
    }
}
void shiki(Model& m,const Hull& h,bool rear){
    const Window w{1.178,2.391,3.526,.0,-.007,.053};
    h.shell(m,w,Paint,Paint);
    h.visor(m,w);
    daylight(m,h);
    // The tall black observation mask has a rolled outer edge and four
    // separate vertical lamps on either side of the control room glass.
    h.mask(m,1.507,1.42,2.398,.101,1.465,Seal);
    for(int k:{-1,1}){
        for(int j=0;j<16;j++){
            double a=j/16.,b=(j+1)/16.;
            auto point=[&](int qi,double t){
                double z=std::lerp(2.362,3.658,t);
                double edge=1.519-.136*t;
                return h.point(k*std::lerp(1.163,edge,qi/6.),z,.023);
            };
            for(int i=0;i<6;i++)m.quad(Seal,point(i,a),point(i+1,a),point(i+1,b),point(i,b));
        }
        for(int i=0;i<4;i++){
            double y=k*(1.354-i*.027),z=1.921+.368*i;
            h.oval(m,Iron,y,z,.171,.354,.478,.029,.0,-k*.011);
            h.oval(m,Rubber,y,z,.145,.327,.502,.036,.0,-k*.011);
            h.oval(m,rear?RedLight:Light,y,z,.082,.237,.486,.053,.0,-k*.011);
        }
        h.line(m,Iron,0,1.409,1.445*k,1.508,.017,.021,14);
        h.line(m,Silver,1.526*k,2.406,1.387*k,3.617,.014,.041);
        h.line(m,Stripe,1.48*k,1.596,1.639*k,1.872,.018,.016);
        V p=h.point(1.65*k,1.89);
        m.beam(Stripe,p,{-h.length,k*1.65,1.946},.021,.031);
        for(double z:{2.133,2.162})h.line(m,Stripe,0.,z,k*.556,z,.006,.028,7);
        for(int i=0;i<6;i++){
            double y=.078+i*.049,z=2.152-.013*i;
            h.line(m,Body,k*y,z-.041,k*(y+.045),z+.024,.006,.039,2);
        }
        // Slanting cab access grab rails below the corner lights.
        double x=-h.length+.868;
        m.beam(Paint,{x,k*1.65,2.312},{x+.568,k*1.65,3.489},.079,.106);
        m.beam(Alloy,{x-.091,k*1.671,1.823},{x+.161,k*1.671,2.269},.03,.027);
        m.beam(Iron,{x-.091,k*1.65,1.823},{x-.091,k*1.68,1.823},.031,.029);
        m.beam(Iron,{x+.161,k*1.65,2.269},{x+.161,k*1.68,2.269},.031,.029);
    }
    h.pilot(m,.558,Paint,.428,.336,.069);
    h.oval(m,Iron,0.,1.018,.893,.365,.255,.013);
    m.box(Paint,{-.313,0,.414},{.389,1.462,.171});
    drawgear(m,h.s);
}
void mizukaze(Model& m,const Hull& h,bool rear){
    const Window w{1.328,3.144,4.149,.053,-.135,.18};
    const Window lounge{1.582,1.908,2.947,.192,-.018,.114};
    h.shell(m,w,Paint,Paint,lounge);
    h.visor(m,w);
    // Raised observation deck, wraparound rails and twin pairs of low
    // round lamps. Each rail turns aft onto the side of the car.
    const int n=31;
    for(int k:{-1,1}){
        auto balustrade=[&](int i,int row,double pull=0.){
            double t=i*pi/(2*n),y=1.694*std::sin(t),u=y/1.694;
            double rise=.369*u*u+.433*std::pow(u,8.);
            double x=.056-.882*(1.-std::cos(t))-.89*std::pow(u,6.);
            return V{x-pull,k*y,1.862+.147*row+rise};
        };
        for(int i=0;i<n;i++){
            for(int j=0;j<5;j++){
                // Roll the capping through the corner. No end cap or
                // separate shadow block is needed inside each joint.
                auto section=[&](int t,double u,double v){
                    double a=t*pi/(2*n);
                    V out{std::cos(a),k*std::sin(a),0.};
                    return balustrade(t,j)+out*(u*(j==4?.027:.017))+V{0.,0.,v*(j==4?.026:.018)};
                };
                auto ribbon=[&](Surface mat,double u,double v,double x,double y){
                    m.quad(mat,section(i,u,v),section(i+1,u,v),section(i+1,x,y),section(i,x,y));
                };
                ribbon(Iron,-1.,-1.,.96,-1.);
                ribbon(j==4?Silver:Stripe,.96,-1.,1.,.67);
                ribbon(Silver,1.,.67,.67,1.);
                ribbon(Stripe,.67,1.,-1.,1.);
                ribbon(Iron,-1.,1.,-1.,-1.);
            }
            V p=balustrade(i,0),q=balustrade(i+1,0);
            V a=h.point(p.y*.95,p.z-.08),b=h.point(q.y*.95,q.z-.08);
            m.quad(Paint,p,q,b,a);
            if(i%5==2)m.tube(Iron,balustrade(i,0,.026),balustrade(i,4,.026),.024,7);
            if(i%6==1){
                V anchor=balustrade(i,0,.028);
                m.tube(Alloy,anchor,h.point(anchor.y*.951,anchor.z-.109,-.016),.016,7);
            }
        }
        for(int j=0;j<5;j++){
            V p=balustrade(n,j);
            V end{-h.length+.176,k*1.657,p.z+.379};
            m.beam(j==4?Silver:Stripe,p,end,.031,.031);
            m.tube(Stripe,end,end-V{0,k*.061,0},.032,7);
        }
        for(double y:{.962,1.255}){
            const double z=1.576+.029*y;
            h.projector(m,y*k,z,y>1.1?.094:.073,rear?RedLight:Light,.026,Stripe);
        }
        h.line(m,Stripe,0.,1.091,1.621*k,1.184,.016,.022,22);
        h.line(m,Silver,0.,3.031,1.536*k,3.031,.017,.038,22);
        // An actual deck behind the rail, with front-facing chairs.
        for(double y:{.428,1.013}){
            double x=std::max(-h.length+.4,-1.74);
            m.box(Oak,{x,k*y,1.635},{.531,.462,.192});
            m.box(Fabric,{x,k*y,1.766},{.542,.462,.087});
            m.beam(Fabric,{x-.191,k*y,1.735},{x-.309,k*y,2.415},.485,.146);
            m.box(Linen,{x-.246,k*y,2.348},{.031,.351,.145});
        }
    }
    m.box(Carpet,{-h.length*.5-.534,0,1.318},{h.length-1.071,2.929,.062});
    // Fit a low ceiling under the upper control room.
    double z=3.021;
    for(int i=-12;i<12;i++){
        auto p=[&](int j){return h.point(1.565*j/12.,z,-.041);};
        V a=p(i),b=p(i+1);
        m.quad(Console,a,b,{-h.length,b.y,z},{-h.length,a.y,z});
    }
    h.pilot(m,.799,Paint,1.174,.218,.168);
    m.box(Paint,{-.481,0,.258},{.497,1.764,.087});
    drawgear(m,h.s);
    m.box(Iron,{.161,0,.767},{.175,.526,.318});
    m.box(Seal,{.267,0,.767},{.121,.497,.281});
    m.box(Iron,{.396,0,.741},{.176,.547,.321});
    m.box(Seal,{.467,0,.742},{.064,.514,.281});
}
}
void cruiseTrain(Model& m,const Hull& h,bool rear){
    if(h.id==Series::Mizukaze)mizukaze(m,h,rear);
    else shiki(m,h,rear);
}
}
