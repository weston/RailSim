#include "Gangway.h"

namespace rail {
namespace {
// Positions in the flat, unscaled coach. The far cab is turned around
// after assembly, so its inner end has the same profile as the leading car.
struct End {
    Model& m;
    const Spec& s;
    double h;
    bool split,front,receiver;
    double length;
    double x(double d)const{return front?d:-length-d;}
    V at(double d,double y,double z)const{return {x(d),y,z};}
    void skin(Surface mat,V a,V b,V c,V d,bool reverse=false)const{
        if(front!=reverse)m.quad(mat,a,b,c,d);
        else m.quad(mat,d,c,b,a);
    }
    void plate(Surface mat,double left,double right,double bottom,double top)const{
        skin(mat,at(0,left,bottom),at(0,right,bottom),at(0,right,top),at(0,left,top));
    }
    void stamping(Surface metal,bool open,double sideDepth)const{
        // Seal the space above the headliner and below the floor. A
        // rectangular end wall alone leaks sky through the two shoulders.
        for(bool top:{false,true}){
            const double z=top?3.289:1.271;
            V a=coachEdge(s,x(0),h,split,top,0);
            for(int i=1;i<=48;i++){
                const V b=coachEdge(s,x(0),h,split,top,i);
                skin(metal,a,b,at(0,b.y,z),at(0,a.y,z),!top);
                a=b;
            }
        }
        // Boxed side panels already close the outside strip at each end.
        const double edge=1.65-sideDepth;
        for(int k:{-1,1}){
            plate(metal,k<0?-edge:.463,k<0?-.463:edge,1.271,3.289);
            m.box(Linen,at(-.05,k*1.037,2.29),{.086,1.142,2.35});
            m.box(Silver,at(-.044,k*.453,2.25),{.104,.046,2.162});
        }
        m.box(Console,at(-.047,0,3.401),{.092,.982,.222});
        if(!open){
            m.box(Linen,at(-.051,0,2.27),{.087,.936,2.37});
            m.box(Console,at(-.103,0,2.27),{.04,1.02,2.03});
            plate(Iron,-.463,.463,1.271,3.289);
        }
    }
    // Short nested sleeves let the cars yaw independently on curves.
    // Each hoop is inside the body line. The two cuffs are different
    // diameters so they overlap without two coplanar surfaces.
    V hoop(double d,double inset,int i,bool top)const{
        V p=coachEdge(s,x(d),h,split,top,i);
        return {p.x,p.y*(1-inset),2.05+(p.z-2.05)*(1-inset)};
    }
    void band(Surface finish,double start,double a,double stop,double b)const{
        for(bool top:{false,true}){
            for(int i=0;i<48;i+=4)
                skin(finish,hoop(start,a,i,top),hoop(start,a,i+4,top),
                     hoop(stop,b,i+4,top),hoop(stop,b,i,top),!top);
        }
        for(int i:{0,48})
            skin(finish,hoop(start,a,i,false),hoop(start,a,i,true),
                 hoop(stop,b,i,true),hoop(stop,b,i,false),i==48);
    }
    void fullHood()const{
        const bool pale=s.bodySeries()==Series::N700S;
        band(Seal,0,.004,.016,.004);
        band(pale?Shell:Paint,.016,.004,.132,.009);
        band(Iron,.132,.009,.145,.014);
        band(pale?Linen:Rubber,.145,.014,receiver?.337:.389,receiver?.027:.021);
        // Horizontal stiffeners in the light fabric and the two halves
        // of a low damper. The cylinder is fixed to one car, the piston
        // rod to the other.
        for(int k:{-1,1}){
            if(pale)for(int j=0;j<10;j++){
                const double z=1.343+j*.217;
                double reach=receiver?.301:.338;
                m.beam(Alloy,at(.147,1.628*k,z),at(reach,k*(receiver?1.612:1.619),z),.007,.006);
            }
            const double y=k*1.62;
            m.box(Seal,at(-.196,y,1.039),{.411,.133,.287});
            m.box(Alloy,at(-.234,y,1.039),{.121,.17,.215});
            m.tube(receiver?Alloy:Rubber,at(-.174,y,1.039),at(receiver?.43:.38,y,1.039),receiver?.073:.106,12);
            m.tube(Iron,at(-.083,y,1.039),at(-.044,y,1.039),.118,12);
        }
    }
    void folds()const{
        // Pleats with bevelled shoulders around the passage.
        auto point=[&](int i,int corner){
            double width=(i%2?.854:.779)-(receiver?.045:0.);
            const double top=2.689+width;
            const V p[]={at(0,-width,1.116),at(0,-width,top-.116),at(0,-width+.116,top),
                         at(0,width-.116,top),at(0,width,top-.116),at(0,width,1.116)};
            return V{x(.052+i*.044),p[corner].y,p[corner].z};
        };
        m.box(Iron,at(.018,0,3.461),{.06,1.728,.117});
        for(int k:{-1,1}){
            m.box(Iron,at(.018,.813*k,2.29),{.076,.12,2.351});
            m.box(Alloy,at(.053,.856*k,2.319),{.016,.054,2.388});
        }
        for(int i=0;i<7;i++)for(int j=0;j<5;j++)
            skin(Rubber,point(i,j),point(i,j+1),point(i+1,j+1),point(i+1,j),true);
    }
    void services(bool open)const{
        // The car on the uphill side can sit a little higher. Run the
        // sill and lining into the neighbouring pockets to mask the seam.
        m.box(Iron,at(.27,0,.778),{.764,.314,.226});
        m.box(Alloy,at(.276,0,.79),{.211,.391,.306});
        m.box(Alloy,at(.28,0,1.217),{.719,1.161,.102});
        m.box(Rubber,at(.28,0,3.385),{.72,1.296,.189});
        for(int k:{-1,1}){
            m.box(Rubber,at(.28,k*.595,2.33),{.706,.241,2.472});
            m.box(Iron,at(.277,k*.469,1.356),{.588,.027,.156});
            if(open)m.tube(Silver,at(-.054,k*.447,2.148),at(.606,k*.447,2.148),.018,8);
            if(!s.conventional())continue;
            // Two hanging jumpers. The near heads and the ferrules are
            // still visible from platform level between commuter cars.
            for(int j=0;j<2;j++){
                double y=(.641+.233*j)*k,z=1.013-.038*j;
                V p=at(0,y,z);
                m.tube(Alloy,p,at(.08,y,z),.069,8);
                for(int i=1;i<=5;i++){
                    double t=.2*i;
                    V q=at(.57*t,y+.088*k*std::sin(pi*t),z-(.421+.116*j)*std::sin(pi*t));
                    m.tube(Rubber,p,q,.036,6);
                    p=q;
                }
            }
        }
        for(int i=0;i<5;i++)m.box(Iron,at(.083+.096*i,0,1.27),{.015,.912,.005});
    }
};
}
void gangwayEnd(Model& m,const Spec& s,double height,bool split,Car role,Surface metal,double sideDepth){
    const bool open=!s.locomotive() && !s.splitLevel();
    const auto id=s.bodySeries();
    bool hood=id==Series::N700S || id==Series::E5 || id==Series::E6 || id==Series::E7 ||
              id==Series::E8 || id==Series::E956;
    for(bool front:{false,true}){
        if(front && role!=Car::Coach)continue;
        End end{m,s,height,split,front,front || role==Car::Tail,s.length(role==Car::Coach?1:0)};
        end.stamping(metal,open,sideDepth);
        if(hood)end.fullHood();
        else end.folds();
        if(!end.receiver)end.services(open);
    }
}
}
