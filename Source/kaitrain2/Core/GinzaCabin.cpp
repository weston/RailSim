#include "Ginza.h"

namespace rail::ginza {
namespace {
// A bowed stanchion runs to the floor of the parcel shelf, leaving
// a hand's width clear of the leading edge of each sprung cushion.
void rail(Model& m,double x,int k,Surface metal){
    auto at=[&](double t){
        double f=t*pi;
        return V{x,k*(.775-.122*std::sin(f)+.048*t),1.472+1.657*t};
    };
    for(int i=0;i<12;i++)m.tube(metal,at(i/12.),at((i+1)/12.),.023,9);
    m.tube(metal,at(0.),{x,.913*k,1.504},.025,9);
    m.tube(metal,at(1.),{x,.942*k,3.133},.026,9);
    m.tube(metal,{x,.798*k,3.129},{x,.845*k,3.129},.04,9);
}

void divider(Model& m,double x,int k,Surface panel,Surface moulding){
    // A crescent of glazing in a raised panel. Sample the lower and
    // upper sheets separately so the recess stays completely open.
    auto p=[&](double depth,int n,double h){
        double y=.754+.704*n/18.;
        return V{x+depth,k*y,h};
    };
    auto top=[](int n){return 2.452+.059*std::sin(n*pi/36.);};
    auto toe=[](int n){return 1.436-.063*n/18.;};
    auto edge=[](int n,int side){
        double t=n/14.;
        return 2.042+side*.318*std::sqrt(1.-t*t);
    };
    for(int i=0;i<18;i++){
        for(double d:{-.019,.019}){
            if(i>=14){
                m.quad(panel,p(d,i,top(i)),p(d,i+1,top(i+1)),p(d,i+1,toe(i+1)),p(d,i,toe(i)));
            }else for(int s:{-1,1}){
                auto outside=s==1?top:toe;
                m.quad(panel,p(d,i,outside(i)),p(d,i+1,outside(i+1)),
                       p(d,i+1,edge(i+1,s)),p(d,i,edge(i,s)));
            }
        }
        if(i<14){
            for(int s:{-1,1}){
                double a=edge(i,s),b=edge(i+1,s);
                m.quad(moulding,p(-.019,i,a),p(.019,i,a),p(.019,i+1,b),p(-.019,i+1,b));
                m.tube(moulding,p(0,i,a),p(0,i+1,b),.018,8);
            }
            V a=p(0,i,edge(i,1)),b=p(0,i,edge(i,-1)),c=p(0,i+1,edge(i+1,-1));
            if(i==13)m.triangle(Glazing,a,b,c);
            else m.quad(Glazing,a,b,c,p(0,i+1,edge(i+1,1)));
        }
        m.tube(moulding,p(0,i,top(i)),p(0,i+1,top(i+1)),.023,7);
        m.quad(moulding,p(-.019,i,toe(i)),p(.019,i,toe(i)),p(.019,i+1,toe(i+1)),p(-.019,i+1,toe(i+1)));
    }
    m.tube(moulding,p(0,0,toe(0)),p(0,0,top(0)),.023,9);
    m.tube(moulding,p(0,18,toe(18)),p(0,18,top(18)),.023,9);
}

}
void handle(Model& m,V center,Surface grip,bool ring){
    m.box(Linen,center+V{0.,0.,.192},{.028,.012,.269});
    m.box(Alloy,center+V{0.,0.,.106},{.039,.017,.022});
    int steps=ring?18:6;
    auto pt=[&](int i,double r,double offset){
        constexpr double points[][2]={{-.069,-.054},{.069,-.054},{.083,-.036},{.014,.075},{-.014,.075},{-.083,-.036}};
        double a=2*pi*i/steps;
        return center+V{r*(ring?.072*std::cos(a):points[i%6][0]),offset,
                        r*(ring?.072*std::sin(a):points[i%6][1])};
    };
    for(int i=0;i<steps;i++){
        for(double y:{-.011,.011})
            m.quad(grip,pt(i,.718,y),pt(i+1,.718,y),pt(i+1,1.,y),pt(i,1.,y));
        for(double r:{.718,1.})
            m.quad(grip,pt(i,r,.011),pt(i+1,r,.011),pt(i+1,r,-.011),pt(i,r,-.011));
    }
}

namespace {
void railTop(Model& m,const Spec& s,double x,int k,double w,int places,bool priority){
    const bool heritage=s.ginzaRetro();
    const Surface trim=heritage?Bronze:Silver;
    Surface handleTone=priority?Yellow:Linen;
    for(double u:{.901,1.425})
        m.tube(trim,{x-w*.5,k*u,3.13},{x+w*.5,k*u,3.13},.026,10);
    m.box(Glazing,{x,k*1.168,3.131},{w,.508,.014});
    for(double n:{-.5,0.,.5}){
        V bracket{x+n*w,k*1.429,3.131};
        m.tube(trim,bracket,bracket-V{0.,k*.698,.016},.022,9);
        m.tube(trim,{bracket.x,k*.731,3.116},{bracket.x,k*.876,3.371},.02,9);
        m.tube(trim,bracket,bracket+V{0,.014*k,.157},.023,9);
    }
    for(double h:{0.,.041})
        m.tube(trim,{x-w*.5,k*(.733+h),3.113},{x+w*.5,k*(.733+h),3.113},h?.007:.019,9);
    for(int i=0;i<places;i++){
        double u=(i+.5)/places-.5;
        handle(m,{x+u*w,k*.733,2.804},handleTone,heritage && i%2);
    }
}
}

void bench(Model& m,const Spec& s,Car role,int gap,int k,double a,double b,Seating* seats){
    const bool prioritySeat=priority(role,gap,k),heritage=s.ginzaRetro();
    const int n=gap==0 || gap==3?4:6;
    const double step=.46,width=step*n,x=-.5*(a+b);
    const auto metal=heritage?Bronze:Silver,mould=heritage?PersimmonWood:Alloy;
    if(openBay(s,role,gap,k)){
        for(double z:{2.051,2.234}){
            m.tube(metal,{.225-b,1.331*k,z},{-.232-a,1.331*k,z},.023,10);
            for(double d:{a+.232,b-.225})
                m.tube(metal,{-d,1.331*k,z},{-d,1.511*k,z},.023,9);
        }
        m.box(heritage?CherryWood:Plaster,{x,k*1.464,1.634},{width,.063,.707});
        V base{x,k*1.423,1.691};
        m.box(CabBlue,base,{.28,.032,.286});
        m.tube(Linen,base+V{-.052,0.,.073},base+V{-.052,-k*.028,.073},.033,10);
        m.tube(Linen,base+V{-.05,0.,-.048},base+V{-.05,-k*.026,-.048},.071,18);
        m.tube(CabBlue,base+V{-.05,-k*.026,-.048},base+V{-.05,-k*.031,-.048},.056,18);
        m.beam(Linen,base+V{-.017,-k*.032,.022},base+V{.079,-k*.032,-.016},.022,.024);
        railTop(m,s,x,k,width,4,true);
        return;
    }
    // A cantilevered pan leaves the floor continuous into the footwell.
    m.box(mould,{x,1.291*k,1.601},{width,.293,.174});
    m.box(Seal,{x,1.216*k,1.587},{width-.077,.285,.108});
    for(int i=-1;i<=1;i++)m.box(Body,{x,1.071*k,1.581+.027*i},{width-.091,.027,.014});
    for(double u:{-.406,.406})m.beam(metal,{x+width*u,1.388*k,1.427},{x+width*u,.826*k,1.657},.055,.096);
    const Surface cloth=prioritySeat?SafflowerWeave:heritage?RiverWeave:GoldWeave;
    m.box(cloth,{x,1.126*k,1.661},{width,.656,.073});
    for(int i=0;i<n;i++){
        double y=x+step*(i+.5-.5*n);
        upholster(m,cloth,{y,1.123*k,1.719},{.229,.355,.067},{.044,.089,.06},false);
        upholster(m,cloth,{y,1.377*k,1.978},{.229,.103,.257},{.047,.062,.076},false);
        m.box(cloth,{y,1.279*k,1.792},{.408,.034,.048});
        if(seats)seats->push_back({{y,k*1.123,1.765},-k*pi*.5});
    }
    for(int n:{-1,1}){
        double d=x+n*(width*.5+.022);
        divider(m,d,k,heritage?CamphorWood:CabMist,mould);
        rail(m,d-n*.029,k,prioritySeat?Yellow:metal);
    }
    if(n==6)rail(m,x,k,metal);
    railTop(m,s,x,k,width+.062,n,prioritySeat);
    if(prioritySeat){
        V c{x,1.436*k,2.806};
        m.box(Linen,c,{.65,.038,.258});
        m.box(CabBlue,c+V{0,-k*.021,.064},{.626,.014,.104});
        for(int i=-2;i<=2;i++){
            V p=c+V{.108*i,-k*.021,-.027};
            m.tube(Carmine,p,p-V{0,k*.016,0},.027,9);
            m.box(CabBlue,p-V{0.,k*.007,.052},{.074,.019,.043});
        }
    }
}

void cabin(Model& m,const Spec& s,Car role){
    const bool cab=role!=Car::Coach,heritage=s.ginzaRetro();
    const Surface trim=heritage?PersimmonWood:Alloy,metal=heritage?Bronze:Silver;
    const Surface panel=heritage?CamphorWood:CabMist;
    double a=cab?s.nose():0.,b=s.length(cab?0:1),x=-.5*(a+b);
    m.box(Linen,{x,0.,top+.083},{b-a-.051,3.018,.166});
    m.box(Body,{x,0.,3.469},{b-a-.156,.524,.032});
    int n=9;
    for(int j=0;j<n;j++){
        double pitch=(b-a-.216)/n;
        V c{-.108-a-(j+.5)*pitch,0.,3.446};
        m.box(Seal,c,{pitch-.161,.389,.023});
        for(int i=-4;i<=4;i++)m.box(Alloy,c+V{0,i*.042,-.013},{pitch-.158,.027,.031});
        for(double u:{-.288,.288})m.box(Linen,c+V{u,0.,-.018},{.022,.394,.026});
    }
    for(int k:{-1,1}){
        m.box(Shell,{x,1.389*k,3.367},{b-a-.124,.251,.224});
        m.beam(Linen,{x,k*1.165,3.52},{x,k*1.369,3.255},b-a-.196,.116);
        m.box(trim,{x,1.203*k,3.336},{b-a-.198,.098,.058});
        m.box(StripLamp,{x,k*.958,3.444},{b-a-.274,.263,.066});
        for(int j=0;j<=8;j++)
            m.box(Body,{-.141-a-(b-a-.282)*j/8,k*.957,3.428},{.03,.271,.083});
        // Changing group colours break up the suspended strips.
        if(!heritage && k>0)for(int i=0;i<3;i++){
            V c{-a-(i+.5)*(b-a)/3.,0.,3.221};
            m.box(Body,c+V{0,0,.213},{.043,1.301,.039});
            m.box(Linen,c,{.023,1.088,.356});
            for(double dir:{-.015,.015}){
                V p=c+V{dir,0,0};
                m.box(i==1?CabGreen:CabBlue,p-V{0,.181,.046},{.008,.689,.247});
                m.box(i==1?Carmine:Yellow,p+V{0,.319,.011},{.009,.363,.238});
            }
        }
        // Interior gangway surrounds. Cab end partitions can be seen
        // from the first and last rows of seating.
        bool wall=k<0 && cab;
        double d=k<0?-a-.106:.114-b;
        if(wall){
            m.box(panel,{d,0.,1.681},{.073,2.974,.883});
            m.box(panel,{d,0.,3.284},{.073,2.974,.383});
            for(double y:{-.492,.492,-1.44,1.44}){
                m.box(panel,{d,y,2.609},{.082,.131,1.023});
                m.box(trim,{d-.042,y,2.584},{.034,.042,1.032});
            }
            for(double y:{-.956,0.,.956}){
                m.box(Glazing,{d,y,2.593},{.017,.86,1.013});
                m.box(trim,{d-.039,y,2.131},{.038,.876,.046});
                if(y)m.tube(metal,{d-.07,y-.423,2.373},{d-.07,y+.423,2.373},.015,9);
            }
            for(double y:{-.422,.422})m.box(trim,{d-.039,y,2.188},{.039,.046,1.872});
        }else{
            m.box(panel,{d,0.,3.374},{.071,2.972,.238});
            for(int u:{-1,1}){
                m.box(panel,{d,.981*u,2.256},{.071,1.014,2.031});
                m.box(trim,{d,.485*u,2.256},{.094,.057,2.059});
                if(heritage){
                    for(double v:{.582,1.377})m.box(trim,{d+k*.038,v*u,2.225},{.019,.017,1.827});
                    for(double z:{1.314,2.214,3.14})m.box(trim,{d+k*.038,.98*u,z},{.019,.795,.018});
                }
                m.tube(metal,{d+k*.069,.63*u,1.53},{d+k*.069,.63*u,2.427},.021,10);
            }
        }
    }
}
}
