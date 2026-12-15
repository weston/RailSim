#include "Gangway.h"
#include "NumberPlate.h"

namespace rail {
namespace {
// The E-01 Green Cars have a lowered floor between the trucks, two
// short saloons over the axles, and glass that wraps into the roof.
// Dimensions before the standard body-width transform in buildCar().
constexpr double half=10.,endBay=4.61,ledge=3.08,crown=4.09;
constexpr double doorA=greenDoor-greenOpening*.5,doorB=greenDoor+greenOpening*.5;
constexpr double pitch=.97,openingStart=half-4.5*pitch;
double shoulder(double z){
    double t=std::max(0.,z-ledge)/(crown-ledge),u=t*t;
    return 1.65-u*(.417+.102*u*u);
}
V roofPoint(double x,int j){
    double c=std::cos(pi*j/48.);
    return {x,c*shoulder(crown),crown+.193*(1.-c*c)};
}
struct Wall {
    Model& m;
    int k;
    bool arched;
    V pt(double x,double z,double inset=0.)const{
        return {x,k*((arched?shoulder(z):1.65)-inset),z};
    }
    V normal(double z)const{
        double slope=arched?(shoulder(z-.0001)-shoulder(z+.0001))/.0002:0.;
        return V{0.,double(k),slope}.unit();
    }
    void skin(Surface mat,double x,double width,double a,double b,double inset=0.)const{
        const int n=arched && b>ledge?std::max(1,int(std::ceil((b-a)*12))):1;
        double dx=k*.5*width;
        for(int j=0;j<n;j++){
            double lo=std::lerp(a,b,double(j)/n),hi=std::lerp(a,b,double(j+1)/n);
            auto p=normal(lo),q=normal(hi);
            m.smooth(mat,pt(x+dx,lo,inset),pt(x-dx,lo,inset),pt(x-dx,hi,inset),pt(x+dx,hi,inset),p,p,q,q);
        }
    }
    void sheet(double x,double width,double a,double b,Surface outer,Surface interior=Shell)const{
        skin(outer,x,width,a,b);
        skin(interior,x,width,a,b,.071);
    }
    // Horizontal rings keep the glass, rubber reveal and inside trim
    // on the same curve. The last narrow strip is a recessed seal.
    void window(double x,double span,double floor,double top,double w,double low,double high,
                Surface outer=Body)const{
        constexpr double rubber=.026;
        const double radius=std::min(.094,.22*w);
        const int n=arched?16:9;
        sheet(x,span,floor,low,outer);
        sheet(x,span,high,top,outer);
        auto width=[&](double z){
            double t=std::max(0.,radius-std::min(z-low,high-z));
            return w*.5-radius+std::sqrt(std::max(0.,radius*radius-t*t));
        };
        double lo=low;
        for(int j=1;j<=n;j++){
            const double hi=j==n?high:std::lerp(low,high,.5-.5*std::cos(pi*j/n));
            double a=width(lo),b=width(hi);
            bool edge=j==1 || j==n;
            for(int sign:{-1,1}){
                auto at=[&](double value,double z,double d){return pt(x+sign*value,z,d);};
                for(double d:{0.,.071}){
                    m.quad(d==0.?outer:Shell,at(a,lo,d),at(b,hi,d),at(span*.5,hi,d),at(span*.5,lo,d));
                    m.quad(Seal,at(a,lo,d),at(b,hi,d),at(b-rubber,hi,.034),at(a-rubber,lo,.034));
                }
            }
            V p=normal(lo),q=normal(hi);
            m.smooth(edge?Seal:Glazing,pt(x+k*(a-rubber),lo,.034),pt(x-k*(a-rubber),lo,.034),
                pt(x-k*(b-rubber),hi,.034),pt(x+k*(b-rubber),hi,.034),p,p,q,q);
            if(edge){
                double z=j==1?low:high,u=j==1?a:b;
                m.quad(Seal,pt(x+u,z),pt(x-u,z),pt(x-u,z,.071),pt(x+u,z,.071));
            }
            lo=hi;
        }
    }
    void central(int car)const{
        constexpr double span=2*(half-endBay);
        // Lower skirts tuck under the side sheets above rail level.
        m.quad(Iron,pt(-endBay,.782),pt(endBay-2*half,.782),
                    pt(endBay-2*half,.342,.172),pt(-endBay,.342,.172));
        skin(Iron,-half,span,.781,.884);
        skin(Alloy,-half,span,.822,.861,-.008);
        skin(Stripe,-half,span,1.976,2.402);
        skin(Paint,-half,span,2.402,2.58);
        skin(Shell,-half,span,1.976,2.58,.071);
        for(int j:{-1,1}){
            double dx=openingStart-endBay,c=-half+j*(half-openingStart+.5*dx);
            sheet(c,dx,.884,1.976,Body);
            sheet(c,dx,2.58,crown,Body);
        }
        // The four wide lower panes each serve a pair of rows. Upstairs
        // the ninth row sits beside a narrow window by the stair.
        constexpr double lowerSpan=(half-openingStart)*.5;
        for(int r=0;r<4;r++){
            double x=-openingStart-(r+.5)*lowerSpan;
            window(x,lowerSpan,.884,1.976,lowerSpan-.114,.962,1.886);
            skin(Seal,x,.043,.994,1.855,.023);
        }
        double dir=car==3?1.:-1.;
        double start=-half+dir*4.5*pitch;
        for(int r=0;r<5;r++){
            double dx=(r?2.:1.)*pitch,x=start-dir*dx*.5;
            window(x,dx,2.58,crown,dx-.173,2.702,3.978);
            if(r)skin(Seal,x,.045,2.722,3.961,.022);
            start-=dir*dx;
        }
    }
};
void shells(Model& m,const Spec& s){
    const double cut=2*half-endBay;
    for(int i=0;i<48;i++){
        m.quad(Alloy,roofPoint(-endBay,i),roofPoint(-cut,i),roofPoint(-cut,i+1),roofPoint(-endBay,i+1));
        for(int d:{-1,1}){
            double x=-half+half*d;
            for(bool top:{false,true}){
                auto a=coachEdge(s,x,s.roof(),false,top,i),b=coachEdge(s,x,s.roof(),false,top,i+1);
                V v{-endBay*d,0,0};
                m.quad(top?Zinc:Alloy,a,b,b+v,a+v);
                if(top){
                    auto p=roofPoint(x+v.x,i),q=roofPoint(x+v.x,i+1);
                    m.quad(Body,a+v,b+v,q,p);
                }
            }
        }
    }
    // Close the curved returns at the ends of the raised roof.
    for(double x:{-endBay,-cut}){
        for(int k:{-1,1}){
            Wall side{m,k,true};
            for(int i=0;i<14;i++){
                double a=std::lerp(ledge,crown,i/14.),b=std::lerp(ledge,crown,(i+1)/14.);
                m.triangle(Body,{x,k*1.65,3.45},side.pt(x,a),side.pt(x,b));
            }
            m.quad(Iron,{x,k*1.65,.788},{x,k*1.478,.342},{x,0,.342},{x,0,1.181});
            m.triangle(Iron,{x,k*1.65,.788},{x,0,1.181},{x,k*1.65,1.27});
        }
    }
    const double length=2*(half-endBay);
    m.box(Iron,{-half,0,.374},{length,2.958,.064});
    for(int k:{-1,1}){
        for(int r=0;r<8;r++){
            double y=k*(.081+r*.126),z=crown+.193*(1.-std::pow(y/shoulder(crown),2));
            m.box(Silver,{-half,y,z+.006},{length-.136,.022,.029});
        }
    }
}

void vestibuleWall(Model& m,int car,int d,int k,Doors* doors){
    // Car 4 has a conductor's compartment, car 5 a washroom. Both
    // sit at the shared end, leaving three rows at the other end.
    const bool room=d==(car==3?-1:1);
    auto x=[&](double u){return -half+d*(half-u);};
    Wall wall{m,k,false};
    const double width=doorA+.002,centre=x(doorA/2);
    const double y=k*1.65;
    // The green roof stripe continues above the single sliding door.
    wall.sheet(x(endBay*.5),endBay,3.318,3.45,Stripe);
    wall.sheet(centre,width,1.27,1.38,Body);
    wall.sheet(centre,width,1.38,1.566,Stripe);
    wall.sheet(centre,width,1.566,1.775,Paint);
    wall.sheet(centre,width,1.775,2.008,Body);
    wall.sheet(centre,width,3.12,3.318,Body);
    for(int r=0;r<3;r++){
        const double p=width/3.;
        double cx=x((r+.5)*p);
        if(room && !r){
            if(car==3)wall.window(cx,p,2.008,3.12,.769,2.19,2.962);
            else wall.sheet(cx,p,2.008,3.12,Body);
        }else wall.window(cx,p,2.008,3.12,p-.109,2.081,3.052);
    }
    double dx=endBay-doorB;
    wall.sheet(x(endBay-dx*.5),dx,1.27,3.318,Body);
    m.box(Body,{x(endBay*.5),y-k*.026,1.1},{endBay,.052,.34});
    m.box(Iron,{x(greenDoor),y-k*.033,1.252},{greenOpening+.073,.204,.058});
    m.box(Seal,{x(greenDoor),y+k*.011,3.309},{greenOpening+.076,.093,.027});
    for(double u:{doorA,doorB}){
        m.box(Alloy,{x(u),y-.038*k,2.294},{.042,.122,2.042});
        m.box(Silver,{x(u),y+.027*k,2.298},{.019,.013,2.007});
    }
    m.box(Iron,{x(doorA-.091),y+.008*k,2.089},{.091,.018,.204});
    m.box(Yellow,{x(doorA-.091),y+.027*k,2.106},{.068,.026,.063});
    m.box(Yellow,{x(greenDoor),k*1.359,1.284},{greenOpening,.469,.014});
    m.tube(Silver,{x(doorA-.081),k*1.338,1.874},{x(doorA-.081),k*1.338,2.831},.023);
    Model& leaf=doors && k==1?(*doors)[d==1?0:1]:m;
    Wall panel{leaf,k,false};
    const double cx=x(greenDoor);
    panel.sheet(cx,greenOpening,1.282,1.38,Alloy);
    panel.sheet(cx,greenOpening,1.38,1.566,Stripe);
    panel.sheet(cx,greenOpening,1.566,1.775,Paint);
    panel.window(cx,greenOpening,1.775,3.309,.508,2.106,3.112,Zinc);
    for(int j:{-1,1})leaf.box(Rubber,{cx+j*(greenOpening*.5-.016),y-.023*k,2.298},{.032,.072,2.03});
    leaf.box(Alloy,{x(greenDoor),k*1.572,1.412},{.894,.028,.156});
    leaf.box(Rubber,{x(greenDoor-.363),y+.016*k,2.064},{.037,.024,.206});
    leaf.box(Silver,{x(greenDoor-.363),y+.027*k,2.073},{.02,.023,.169});
}
void landing(Model& m,int d){
    auto p=[&](double x,double y,double z){return V{-half+d*(half-x),y*d,z};};
    m.box(Carpet,p(endBay*.5,0,1.218),{endBay-.019,3.246,.104});
    m.box(Linen,p(endBay*.5,0,3.433),{endBay-.05,3.229,.045});
    // Behind the two sliding vestibule doors the stairs share a
    // centre wall. The landing is at the ordinary platform height.
    constexpr double apron=1.117;
    for(int k:{-1,1}){
        m.box(Light,p(2.06,k*.656,3.395),{3.975,.154,.031});
        for(double u:{3.34,4.581}){
            m.box(Shell,p(u,k*1.362,2.344),{.098,.476,2.148});
            m.box(Alloy,p(u,k*1.116,2.314),{.121,.039,2.058});
        }
        m.box(Plaster,p(3.344,k*.826,2.357),{.084,.602,2.144});
        m.box(Silver,p(3.344,k*.529,2.357),{.097,.027,2.16});
        const bool up=k>0;
        double rise=(up?greenUpper:greenLower)-1.27;
        int count=up?6:5;
        for(int j=0;j<count;j++){
            double base=4.558+apron*j/count;
            double height=1.27+rise*(j+1)/count;
            m.box(Alloy,p(base+apron*.5/count,k*.573,height-.111),{apron/count,1.088,.215});
            m.box(Carpet,p(base+apron*.5/count,k*.573,height-.01),{apron/count,1.079,.02});
            m.box(Yellow,p(base+.021,k*.573,height+.003),{.032,1.069,.01});
        }
        for(double y:{.111,1.024}){
            auto low=p(4.554,k*y,2.136),high=p(5.671,k*y,2.136+rise);
            m.tube(Yellow,low,high,.023,9);
            for(auto at:{low,high})m.tube(Alloy,at,at+V{0,d*k*(y>.5?.1:-.1),0},.016,7);
        }
        m.box(Shell,p(5.162,k*1.355,2.203),{1.112,.473,2.962});
        m.box(Console,p(4.492,k*1.368,3.094),{.109,.402,.309});
        numberPlate(m,p(4.424,k*1.368,3.094),{double(d),0,0},{0,double(d),0},
                    up?"2F":"1F",.137,Shell,Seal,false);
    }
    m.box(Shell,p(5.112,0,2.059),{1.154,.055,3.194});
    m.box(Plaster,p(5.663,-.821,3.103),{.077,1.564,1.732});
    m.box(Plaster,p(5.663,.813,1.463),{.077,1.548,1.583});
    m.box(Plaster,p(5.663,.767,.586),{.077,1.448,.174});
    m.box(Plaster,p(5.663,.535,3.813),{.071,1.038,.543});
    m.box(Plaster,p(5.663,-.57,2.074),{.071,1.057,.298});
    for(int k:{-1,1}){
        const bool up=k==1;
        // Level signs on the deck side of the stair. These face the
        // seats so both ends are legible from the aisle.
        double z=up?3.546:1.651;
        m.box(Iron,p(5.718,-k*.62,z),{.069,.654,.311});
        m.box(Seal,p(5.759,-k*.62,z),{.03,.601,.265});
        numberPlate(m,p(5.78,-k*.62,z),{-double(d),0,0},{0,-double(d),0},
                    up?"2F":"1F",.146,up?Display:Yellow,Seal,false);
        m.tube(Yellow,p(5.763,-k*.172,z-.404),p(5.763,-k*.65,z-.404),.02,9);
        for(double y:{.172,.65})
            m.tube(Silver,p(5.676,-k*y,z-.404),p(5.763,-k*y,z-.404),.021,8);
        for(int r=0;r<7;r++)m.box(Alloy,p(5.721,-k*1.192,z+.162-.042*r),{.034,.258,.019});
    }
}

// Pairs of reclining seats. The curved backrest, arm moulding,
// headrest cover and folding table all use the same forward direction.
void pairOfSeats(Model& m,Seating* seats,double x,int k,double floor,int facing){
    const bool blue=floor==greenUpper;
    const Surface cloth=blue?Fabric:Carmine;
    auto at=[&](double dx,double y,double h){return V{x+facing*dx,k*y,floor+h};};
    m.box(Seal,at(-.015,.931,.176),{.201,.345,.352});
    m.box(Shell,at(-.018,.931,.327),{.462,1.125,.116});
    for(double y:{.647,1.22}){
        if(seats)seats->push_back({at(0,y,.483),facing>0?0.:pi});
        m.box(cloth,at(-.018,y,.421),{.42,.503,.126});
        m.tube(cloth,at(.182,y-.247,.423),at(.182,y+.247,.423),.066,8);
        // Wide shoulders taper to the headrest. A pale shell rounds
        // the back and carries a tray and folding catch.
        auto face=[&](int i,int side,bool rear){
            constexpr double profile[][3]={{-.174,.45,.239},{-.173,.594,.229},
                {-.236,1.023,.251},{-.256,1.124,.246},{-.277,1.176,.229},{-.314,1.201,.178}};
            auto& v=profile[i];
            return at(v[0]-(rear?(i==5?.059:.116):0.),y+side*v[2],v[1]);
        };
        for(int i=0;i<5;i++){
            for(bool back:{false,true})
                m.quad(back&&i<2?Shell:cloth,face(i,1,back),face(i,-1,back),
                       face(i+1,-1,back),face(i+1,1,back));
            for(int edge:{-1,1})
                m.quad(cloth,face(i,edge,false),face(i+1,edge,false),face(i+1,edge,true),face(i,edge,true));
        }
        m.quad(cloth,face(5,1,true),face(5,-1,true),face(5,-1,false),face(5,1,false));
        m.beam(Shell,at(-.215,y,.973),at(-.266,y,1.177),.314,.012);
        m.beam(Shell,at(-.266,y,1.177),at(-.313,y,1.211),.314,.013);
        m.beam(Shell,at(-.313,y,1.211),at(-.372,y,1.209),.314,.015);
        m.beam(Shell,at(-.372,y,1.209),at(-.395,y,1.164),.314,.014);
        m.beam(Shell,at(-.335,y,.5),at(-.371,y,.862),.448,.041);
        m.box(Iron,at(-.387,y,.866),{.047,.087,.036});
        m.box(CabGreen,at(-.401,y,.775),{.028,.172,.106});
        m.box(Linen,at(-.416,y,.785),{.013,.108,.012});
        m.box(Silver,at(-.338,y,.465),{.053,.413,.024});
        m.box(CabSlate,at(-.316,y,.354),{.051,.411,.177});
        m.box(Seal,at(-.332,y,.442),{.027,.414,.027});
    }
    for(double y:{.353,.934,1.504}){
        m.beam(Shell,at(-.134,y,.372),at(-.184,y,.642),.072,.153);
        m.box(Seal,at(-.013,y,.643),{.402,.071,.067});
        m.tube(Rubber,at(.174,y-.032,.64),at(.174,y+.032,.64),.039,8);
    }
}
void seatedDeck(Model& m,Seating* seats,bool up){
    const double floor=up?greenUpper:greenLower;
    const double ceiling=up?4.102:2.205;
    const double span=2*(half-openingStart);
    m.box(Carpet,{-half,0,floor-.039},{span,up?3.196:2.996,.078});
    // The upper lights flank a recessed return duct. A lower suspended
    // ceiling carries a line of contact readers beside each aisle light.
    m.box(Linen,{-half,0,ceiling+.017},{span,.998,.034});
    for(int k:{-1,1}){
        m.box(CabSlate,{-half,k*.911,floor+.003},{span,1.18,.006});
        m.box(up?Blue:Yellow,{-half,k*.303,floor+.004},{span,.024,.006});
        const double light=ceiling-.052;
        m.box(Silver,{-half,k*.54,light},{span,.232,.095});
        m.box(Light,{-half,k*.54,light-.048},{span-.064,.183,.052});
        double roof=ceiling-(up?.111:.028);
        m.box(Shell,{-half,k*(up?.981:1.11),roof},{span,up?.734:.989,.087});
        if(up)m.beam(Shell,{-half,.998*k,roof-.035},{-half,1.436*k,roof-.251},span,.069);
        m.box(Alloy,{-half,.728*k,roof-.051},{span-.018,.039,.023});
        for(int r=-4;r<=4;r++){
            // Two downstairs seats give way to the wider stair landing.
            double x=-half+r*pitch;
            bool missing=!up && r==-4 && k==1;
            if(missing){
                m.box(Shell,{x,k*.978,floor+.366},{.886,1.091,.72});
                m.box(Plaster,{x,k*.997,floor+.739},{.915,1.202,.039});
            }else pairOfSeats(m,seats,x,k,floor,1);
            if(!missing){
                m.box(Zinc,{x,k*.957,roof-.046},{.294,.351,.049});
                for(int t:{-1,1}){
                    m.box(CabGreen,{x,k*(.974+t*.085),roof-.075},{.136,.113,.026});
                    m.box((r+k+t)%3?RedLight:Display,{x+.106,k*(.974+t*.085),roof-.075},{.023,.041,.027});
                }
            }
            if(r<4)m.box(Alloy,{x+.485,k*.54,light-.01},{.026,.236,.156});
        }
        if(up)m.box(Linen,{-half,k*1.549,floor+.279},{span,.061,.549});
        else m.box(Iron,{-half,k*1.486,floor+.18},{span,.03,.359});
        m.box(Silver,{-half,k*1.508,floor+.485},{span,.03,.037});
    }
}
void endSaloon(Model& m,int d,bool room,Seating* seats){
    auto at=[&](double u,double y,double z){return V{-half+d*(half-u),d*y,z};};
    for(int k:{-1,1}){
        double edge=room?1.174:.116;
        int count=room?2:3;
        for(int i=0;i<count;i++)pairOfSeats(m,seats,at(edge+.521+i*.958,0,0).x,k,1.27,d);
        if(room){
            m.box(Shell,at(.613,k*1.042,2.349),{.991,1.051,2.141});
            m.box(Alloy,at(.712,k*.512,2.278),{.612,.034,1.911});
            m.box(Linen,at(.711,k*.49,2.29),{.588,.022,1.872});
            m.box(Seal,at(.924,k*.47,2.084),{.047,.03,.144});
        }
        m.box(Plaster,at(1.782,k*1.267,3.204),{3.069,.601,.084});
        m.tube(Silver,at(.247,k*.962,3.256),at(3.263,k*.962,3.256),.017,9);
    }
}
}
void greenCoach(Model& m,const Spec& s,int car,Doors* doors,Seating* seats){
    shells(m,s);
    for(int k:{-1,1})Wall{m,k,true}.central(car);
    for(int d:{-1,1}){
        for(int k:{-1,1})vestibuleWall(m,car,d,k,doors);
        landing(m,d);
        endSaloon(m,d,d==(car==3?-1:1),seats);
    }
    for(bool up:{true,false})seatedDeck(m,seats,up);
}
}
