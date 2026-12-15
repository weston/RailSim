#include "Kokuden.h"

namespace rail::kokuden {
namespace {
void grip(Model& m,V c,Surface resin){
    // Flatten the back of the nylon strap against the loop at the top.
    m.box(Linen,c+V{0.,.0,.224},{.038,.015,.301});
    m.box(Alloy,c+V{0.,0.,.117},{.049,.023,.019});
    auto at=[&](int i,double radius,double out){
        return c+V{radius*std::cos(i*pi/7.),out,radius*std::sin(i*pi/7.)};
    };
    for(int i=0;i<14;i++){
        for(double y:{-.011,.011})
            m.quad(resin,at(i,.076,y),at(i+1,.076,y),at(i+1,.057,y),at(i,.057,y));
        for(double r:{.057,.076})
            m.quad(resin,at(i,r,-.011),at(i+1,r,-.011),at(i+1,r,.011),at(i,r,.011));
    }
}

void rack(Model& m,double a,double b,int k,int n,Surface resin){
    double mid=-.5*(a+b),width=b-a;
    for(double y:{.907,1.437})
        m.tube(Silver,{-a,k*y,3.049},{-b,k*y,3.049},.023,9);
    // The net shelf and the return bend over each armrest.
    for(int i=0;i<7;i++)
        m.box(Alloy,{mid,k*(.961+.068*i),3.037},{width,.014,.009});
    for(int i=0,count=int(width/.081);i<count;i++){
        V c{-a-(i+.5)*width/count,1.169*k,3.045};
        m.box(Silver,c,{.009,.523,.012});
    }
    for(double d:{a,b}){
        for(double y:{.967,1.406})
            m.tube(Alloy,{-d,k*y,3.021},{-d,k*(y+.041),3.483},.019,8);
        m.tube(Silver,{-d,.754*k,3.124},{-d,k*1.468,3.021},.023,8);
    }
    V lead{.047-a,k*.748,3.131},tail{-.047-b,k*.748,3.131};
    m.tube(Silver,lead,tail,.022,10);
    for(auto p:{lead,tail})m.tube(Alloy,p,p+V{0.,k*.105,.394},.018,7);
    for(int j=0;j<n;j++)grip(m,{-a-(j+.5)*width/n,k*.748,2.771},resin);
}

// A padded three-piece bench and pressed metal heater cover replaced
// the open pipe armrests. Split the fabric roll at the middle seat.
void modernSeat(Model& m,double x,double width,int k,bool middle,bool silver){
    auto cushion=[&](Surface cloth,Surface back,double center,double span){
        m.box(cloth,{center,k*1.164,1.677},{span-.004,.638,.064});
        upholster(m,cloth,{center,k*1.132,1.718},{span*.5-.004,.359,.073},{.024,.082,.057});
        upholster(m,back,{center,k*1.391,2.003},{span*.5-.004,.111,.279},{.038,.064,.076});
        m.box(cloth,{center,k*1.277,1.82},{span-.007,.025,.026});
    };
    if(middle){
        for(int j=-1;j<=1;j++){
            Surface tone=j?CocoaWeave:GoldWeave;
            cushion(tone,tone,x+j*width*2/7.,width*(j?3:1)/7.);
        }
    }else cushion(silver?IndigoWeave:CocoaWeave,silver?SafflowerWeave:CocoaWeave,x,width);
    m.box(Silver,{x,k*.773,1.664},{width,.019,.024});
    for(double d:{x-width*.5,x+width*.5}){
        V arm{d,k*1.11,1.866};
        m.box(Silver,arm,{.057,.715,.396});
        for(int j:{-1,1})
            m.box(Shell,arm+V{j*.027,.006*k,0.},{.018,.679,.368});
        V bottom{d,k*.792,1.649},turn{d,k*.843,2.049};
        m.tube(Silver,bottom,{d,k*.792,1.996},.041,10);
        for(int j=0;j<5;j++){
            auto curve=[&](int n){
                double a=.1*n*pi;
                return turn+V{0.,-.051*k*std::cos(a),.053*(std::sin(a)-1.)};
            };
            m.tube(Silver,curve(j),curve(j+1),.041,9);
        }
        m.tube(Silver,turn,{d,k*1.486,turn.z},.041,9);
        m.tube(Silver,{d,k*.908,turn.z},{d,k*.908,3.052},.025,10);
        m.tube(Alloy,{d,k*.908,turn.z},{d,k*.908,turn.z+.034},.039,9);
    }
}

void handrail(Model& m,double x,int k){
    V front{x,k*.747,1.677},bend{x,k*.882,1.978};
    m.tube(Silver,front,{x,k*.747,1.858},.023,8);
    for(int i=0;i<5;i++){
        auto p=[&](int j){
            double a=pi*j*.1;
            return V{x,k*(.882-.135*std::cos(a)),1.858+.12*std::sin(a)};
        };
        m.tube(Silver,p(i),p(i+1),.023,8);
    }
    m.tube(Silver,bend,{x,k*1.437,1.978},.024,9);
    m.tube(Alloy,{x,k*1.132,1.673},{x,k*1.132,1.969},.016,8);
    m.tube(Silver,front,{x,k*1.414,1.677},.024,8);
    // Narrow curved stanchions support the luggage shelf.
    m.tube(Silver,{x,k*1.446,1.673},{x,k*1.446,2.991},.022,9);
    m.tube(Silver,{x,k*1.446,2.991},{x,k*1.328,3.037},.022,9);
    m.tube(Silver,{x,k*1.328,3.037},{x,k*.919,3.037},.022,9);
    for(double z:{1.68,2.968})m.tube(Alloy,{x,k*1.423,z},{x,k*1.501,z},.037,9);
}
}

// SaHa 204. The pan drops vertically against the lower side, so
// standing passengers can lean against the fixed padded back.
Model cushion(){
    Model m;
    for(int j=-1;j<=1;j++){
        const auto mat=j?CocoaWeave:GoldWeave;
        upholster(m,mat,{j*.45,-.226,.009},{.224,.222,.062},{.029,.065,.049});
        m.box(mat,{j*.45,-.284,-.021},{.448,.237,.058});
    }
    m.box(Body,{0,-.194,-.047},{1.347,.357,.042});
    for(int k:{-1,1}){
        m.box(Alloy,{k*.609,-.173,-.074},{.057,.333,.029});
        m.box(Stripe,{k*.574,-.365,-.061},{.129,.067,.023});
        m.tube(Silver,{k*.589,0,0},{k*.698,0,0},.049,12);
    }
    m.box(CocoaWeave,{0.,-.412,-.019},{1.34,.043,.042});
    m.box(Stripe,{0.,-.361,-.071},{.294,.058,.019});
    m.box(Iron,{0.,-.357,-.081},{.234,.027,.011});
    return m;
}

void tipUp(Model& m,int k,double d,Seating* seats){
    auto at=[&](double x,double y,double z){return V{-d+x,k*y,z};};
    m.box(Body,at(0,1.462,1.604),{1.439,.093,.702});
    m.box(Iron,at(0,1.409,1.473),{1.341,.016,.191});
    for(int i=-4;i<=4;i++)m.box(Alloy,at(0,1.395,1.477+i*.022),{1.339,.022,.012});
    for(int j=-1;j<=1;j++){
        Surface tone=j?CocoaWeave:GoldWeave;
        upholster(m,tone,at(j*.45,1.361,1.944),{.224,.119,.142},{.028,.058,.079});
        // Contrasting dashes sewn into each of the three back pads.
        for(int i=-3;i<=3;i++)for(int n=-1;n<=1;n++)
            m.box(Linen,at(j*.45+.037*i,1.24,1.95+.026*n),{.013,.009,.012});
        if(seats)seats->push_back({at(j*.45,1.124,1.761),-k*pi*.5});
    }
    for(int n:{-1,1}){
        double x=.718*n;
        m.box(Seal,at(x,1.329,1.694),{.081,.274,.858});
        m.box(Alloy,at(x,1.184,1.694),{.087,.026,.849});
        m.box(Shell,at(x,1.291,2.132),{.078,.231,.022});
        m.tube(CabGreen,at(x,1.242,2.141),at(x,1.242,2.154),.023,10);
        m.box(Body,at(x,1.324,1.876),{.079,.326,.119});
        upholster(m,CocoaWeave,at(x,1.152,1.92),{.048,.249,.052},{.024,.074,.034});
        m.tube(Silver,at(x,1.224,2.111),at(x,1.224,3.105),.023,9);
    }
}

void standingRoom(Model& m,const Spec& s,int car,bool separate){
    const int gaps=localEntries(s,car)-1;
    Model pan;
    if(!separate)pan=cushion();
    for(int i=0;i<gaps;i++){
        double x=-.5*(localEntry(s,Car::Coach,i,car)+localEntry(s,Car::Coach,i+1,car));
        if(!separate)for(double k:{-1.,1.})
            m.mount(pan,{{x,k*hinge,benchHeight},{k,0,0},{0,k,0}});
        // Padded floor-to-ceiling posts and their ceiling clamps.
        m.tube(Silver,{x,0,floor},{x,0,3.389},.023,10);
        m.tube(Seal,{x,0,1.534},{x,0,3.082},.041,12);
        m.tube(Stripe,{x,0,floor},{x,0,floor+.031},.074,10);
        m.tube(Alloy,{x,0,3.165},{x,0,3.206},.043,9);
    }
    // Three rows of triangular handles, 60 + 30 + 60. Extrude each
    // side of the loop as a thin ribbon to keep the whole car light.
    for(int k=-1;k<=1;k++){
        int n=k?60:30;
        double y=.66*k,z=k?3.142:3.197;
        m.tube(Silver,{-.231,y,z},{.231-s.length(car),y,z},.018,10);
        for(int i=0;i<6;i++){
            double x=-localEntry(s,Car::Coach,i,car);
            m.tube(Silver,{x,y,z},{x,y+(k?.148*k:0.),3.421},.018,8);
            if(k)m.beam(Stripe,{x,y,z},{x,1.414*k,3.213},.044,.027);
        }
        for(int j=0;j<n;j++){
            V c{-.35-(j+.5)*(s.length(car)-.7)/n,y,z-.332};
            m.box(Linen,c+V{0,0,.198},{.035,.01,.279});
            m.box(Alloy,c+V{0,0,.121},{.044,.023,.028});
            auto at=[&](int i,double r,double out){
                constexpr double u[]={-.089,.089,.101,.012,-.012,-.101};
                constexpr double v[]={-.068,-.068,-.052,.079,.079,-.052};
                return c+V{u[i%6]*r,out,v[i%6]*r};
            };
            for(int i=0;i<6;i++){
                for(double a:{-.011,.011})
                    m.quad(Linen,at(i,1.,a),at(i+1,1.,a),at(i+1,.73,a),at(i,.73,a));
                for(double b:{1.,.73})
                    m.quad(Linen,at(i,b,-.011),at(i+1,b,-.011),at(i+1,b,.011),at(i,b,.011));
            }
        }
    }
}

void bay(Model& m,const Spec& s,int car,int gap,int k,double a,double b,Seating* seats){
    // Three places at a gangway end, seven on a full-width bench.
    const bool end=!gap || gap==4;
    const int n=end?3:7;
    a+=!gap?.156:.193;
    b-=gap==4?.156:.193;
    const double width=b-a,x=-.5*(a+b),half=.5*width;
    const bool silver=end && k==(s.t101() || s.yate25()?(!gap?1:-1):car%2?1:-1);
    const auto fabric=silver?IndigoWeave:RiverWeave;
    m.box(Body,{x,k*1.187,1.477},{width-.024,.571,.464});
    m.box(Alloy,{x,k*.881,1.444},{width-.042,.041,.381});
    m.box(Iron,{x,k*.855,1.441},{width-.112,.021,.252});
    for(int i=-3;i<=3;i++)m.box(Body,{x,k*.842,1.443+i*.034},{width-.136,.029,.021});
    for(int j=0;j<=n;j++)m.box(Alloy,{-.061-a-(width-.122)*j/n,k*.831,1.44},{.038,.032,.287});
    if(s.t101() || s.yate25())modernSeat(m,x,width,k,!end,silver);
    else{
        // The older seats use one continuous fabric roll with piping at
        // the lower edge. Keep the individual seating positions on the roll.
        m.box(fabric,{x,k*1.121,1.671},{width-.014,.711,.069});
        upholster(m,fabric,{x,k*1.128,1.718},{half-.005,.369,.072},{.039,.093,.061});
        upholster(m,fabric,{x,k*1.389,1.982},{half-.014,.107,.281},{.064,.056,.109});
        m.box(fabric,{x,k*1.268,1.816},{width-.101,.035,.024});
        m.box(Silver,{x,k*.752,1.655},{width,.036,.037});
        handrail(m,-a,k);
        handrail(m,-b,k);
    }
    if(seats)for(int j=0;j<n;j++)seats->push_back({{-a-width*(j+.5)/n,k*1.12,1.761},-k*pi*.5});
    rack(m,a,b,k,n,silver?Linen:s.yate70()?Enamel:Linen);
    if(silver){
        m.box(IndigoWeave,{x,1.434*k,2.853},{.519,.014,.147});
        for(int n=-1;n<=1;n++){
            V centre{x+.141*n,1.422*k,2.867};
            m.tube(Linen,centre,centre+V{0,.012*k,0},.022,8);
            m.box(Linen,centre-V{0,0,.042},{.057,.014,.036});
        }
    }
}
}
