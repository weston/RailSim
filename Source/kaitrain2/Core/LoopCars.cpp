#include "CarGlass.h"
#include "NumberPlate.h"

namespace rail {
namespace {
constexpr double half=.65;
// The double doors slide behind orange pocket panels. The high-contrast
// yellow edges travel with the leaves. Keep their backs clear of the trim.
void waist(Model& m,double x,int k,double width,bool door=false){
    const double y=k*(door?1.641:1.65);
    auto run=[&](Surface a,double bottom,double top){
        m.quad(a,{x-width*.5,y,bottom},{x+width*.5,y,bottom},
                 {x+width*.5,y,top},{x-width*.5,y,top});
    };
    run(Body,1.27,1.522);
    run(Alloy,1.522,1.599);
    run(Paint,1.599,1.638);
    run(Seal,1.638,1.72);
    if(!door){
        run(Body,1.72,1.772);
        m.box(Alloy,{x,y-k*.016,1.741},{width,.044,.018});
        m.box(Body,{x,y-k*.012,3.225},{width,.024,.45});
        m.box(Plaster,{x,k*1.493,1.692},{width,.026,.846});
        m.box(Silver,{x,k*1.49,1.306},{width,.047,.061});
    }
}
void leaf(Model& m,double center,int j,int k){
    const double x=-center+j*half*.5,y=k*1.641;
    waist(m,x,k,half,true);
    glass::window(m,x,y,.45,2.409,.984,half,Seal,.689,.243);
    m.box(Seal,{x,y-.006*k,3.123},{half,.012,.05});
    m.box(Shell,{x,k*1.598,1.563},{half,.014,.547});
    m.box(Shell,{x,k*1.598,3.031},{half,.014,.185});
    for(int i:{-1,1})m.box(Silver,{x+i*(half*.5-.03),k*1.605,2.476},{.035,.04,1.352});
    m.box(Yellow,{-center+j*.054,y-.018*k,2.207},{.073,.067,1.872});
    m.box(Rubber,{-center+j*.009,y-.018*k,2.207},{.016,.058,1.875});
    for(auto mat:{Iron,Silver})
        m.box(mat,{-center+j*.137,y+.006*k,1.425},{mat==Iron?.04:.026,mat==Iron?.015:.017,.089});
    // A little no-leaning marker low on each pane.
    V sign{x+j*.142,k*1.624,2.01};
    m.tube(Carmine,sign-V{0,.002,0},sign+V{0,.002,0},.045,12);
    m.tube(Shell,sign-V{0,.003,0},sign+V{0,.003,0},.034,12);
    m.beam(Carmine,sign-V{.031,0,.031},sign+V{.031,0,.031},.009,.01);
}
void entrance(Model& m,const Spec& s,Car role,int car,int gate,int k,double center,Doors* doors){
    const bool slides=doors && k==(role==Car::Tail?-1:1);
    const bool rose=loopCarFour(s,car);
    for(int j:{-1,1}){
        const int group=j==(role==Car::Tail?-1:1)?1:0;
        leaf(slides?(*doors)[group]:m,center,j,k);
        const double x=-center+j*(half+.021);
        m.box(Silver,{x,k*1.646,2.207},{.041,.039,1.934});
        m.box(Shell,{x,k*1.487,2.211},{.051,.041,1.881});
        V mount{x,k*1.398,1.794};
        m.tube(Yellow,mount,mount+V{0,0,.86},.019,8);
        for(double z:{1.794,2.654})m.tube(Silver,{x,k*1.405,z},{x,k*1.506,z},.017,8);
    }
    const double x=-center;
    m.box(Yellow,{x,k*1.397,1.276},{1.331,.438,.011});
    m.box(Silver,{x,k*1.612,1.245},{1.383,.134,.042});
    for(int i=0;i<4;i++)m.box(Alloy,{x,k*(1.416+.037*i),1.283},{1.323,.011,.003});
    m.box(Body,{x,k*1.644,3.299},{1.301,.012,.302});
    m.box(Silver,{x,k*1.636,3.163},{1.364,.071,.034});
    // Nineteen little gate markers run from pink through orange to yellow.
    for(int i=-9;i<=9;i++){
        Surface warm=std::abs(i)<2?Yellow:Paint;
        double px=x+i*.066;
        m.box(warm,{px,k*1.656,3.301},{.04,.009,.179});
        if(warm!=Yellow)m.box(rose?Carmine:RedFabric,{px,k*1.663,3.345},{.04,.008,.091});
    }
    m.box(rose?Plaster:Shell,{x,k*1.402,3.218},{1.499,.246,.355});
    m.box(rose?Carmine:Silver,{x,k*1.276,3.081},{1.499,.033,.031});
    for(int j:{-1,1}){
        V u{x+.263*j,k*1.192,3.236};
        m.box(Seal,u,{.523,.057,.298});
        m.box(CabBlue,u-V{0,k*.027,0},{.498,.006,.264});
        m.box(Console,u+V{0,k*.049,0},{.518,.082,.283});
    }
    if(!gate && role!=Car::Coach){
        const double mid=x+1.126;
        m.box(Seal,{mid,k*1.656,2.391},{.821,.012,.918});
        for(int j=0;j<18;j++){
            auto mark=[&](double a,double r){return V{mid+k*std::cos(a)*r,k*1.666,2.392+std::sin(a)*r};};
            double a=pi*j/9,b=a+.205;
            m.quad(j%2?Paint:Carmine,mark(a,.313),mark(a,.369),mark(b,.369),mark(b,.313));
        }
        V out{0.,double(k),0.};
        numberPlate(m,{mid,k*1.668,2.441},out,{-double(k),0,0},"OSAKA",.072,Shell,Seal,false);
        numberPlate(m,{mid,k*1.668,2.329},out,{-double(k),0,0},"LOOP",.072,Shell,Seal,false);
    }
}
// Rounded orange rings on narrow green webbing. A single closed
// extrusion around the bore avoids internal faces on adjacent segments.
void grip(Model& m,double x,int k,bool priority){
    const double y=k*.789;
    const double low=priority?2.725:2.813;
    m.box(priority?Yellow:Pine,{x,y,(low+3.17)*.5},{.033,.014,3.025-low});
    for(double z:{low+.113,3.065})m.box(Alloy,{x,y,z},{.042,.021,.014});
    auto p=[&](int i,double scale,double off){
        const double a=pi*i/6;
        return V{x+scale*std::sin(a),y+off,low+1.199*scale*std::cos(a)};
    };
    const Surface finish=priority?Rubber:Yellow;
    for(int i=0;i<12;i++){
        auto u=p(i,.068,-.009),v=p(i+1,.068,-.009),q=p(i+1,.051,-.009),r=p(i,.051,-.009);
        V d{0,.018,0};
        m.quad(finish,u,v,q,r);m.quad(finish,r+d,q+d,v+d,u+d);
        m.quad(finish,u,u+d,v+d,v);m.quad(finish,r,q,q+d,r+d);
    }
}
void stanchion(Model& m,double x,int k,bool end){
    V last{x,k*(end?1.246:1.052),1.829};
    for(int j=0;j<=12;j++){
        const double a=j*pi/24.;
        const V p{x,k*(.929-.073*std::sin(a)),1.923+.114*(1.-std::cos(a))};
        if(j==0 || j==12 || j%4==0){
            m.tube(Silver,last,p,.021,8);
            last=p;
        }
    }
    const double y=.856;
    m.tube(end?Yellow:Silver,last,{x,k*y,2.782},.023,9);
    last={x,k*y,2.782};
    for(int i=1;i<=5;i++){
        const double a=i*pi/10;
        V p{x,k*(y+.292*(1.-std::cos(a))),2.782+.272*std::sin(a)};
        m.tube(end?Yellow:Silver,last,p,.022,8);
        last=p;
    }
    m.tube(Silver,last,{x,k*1.473,3.054},.021,8);
}
// Long sculpted benches run between the dividers. A continuous cover
// stretches over the pads but drops into the seams every 46 cm.
void bench(Model& m,double x,double pitch,int count,int k,bool priority,Seating* seats){
    const double w=pitch*count;
    const Surface textile=priority?Pine:Fabric;
    m.box(Console,{x,k*1.326,1.496},{w,.385,.282});
    m.box(Iron,{x,k*1.243,1.628},{w,.591,.064});
    for(int i=0;i<count;i++){
        double mid=x+pitch*(i+.5)-w*.5;
        if(seats)seats->push_back({{mid,k*1.219,1.761},-k*pi*.5});
        constexpr double outline[][2]={
            {.94,1.616},{.916,1.646},{.918,1.716},{.956,1.756},{1.046,1.768},
            {1.294,1.735},{1.362,1.752},{1.361,1.829},{1.429,2.112},
            {1.451,2.172},{1.493,2.187},{1.568,2.174},{1.566,1.62}};
        for(int j=0;j<12;j++){
            auto v=[&](int a,double t,double d){
                const double y=outline[a][0],z=outline[a][1];
                return V{mid+t*pitch,k*(y+(1.31-y)*d*.066),z+(1.894-z)*d*.088};
            };
            for(int n:{-1,1}){
                m.quad(textile,v(j,.5*n,1.),v(j+1,.5*n,1.),v(j+1,.431*n,0.),v(j,.431*n,0.));
            }
            m.quad(textile,v(j,-.431,0.),v(j,.431,0.),v(j+1,.431,0.),v(j+1,-.431,0.));
        }
        grip(m,mid,k,priority);
    }
    for(int j:{-1,1}){
        // Rounded end panels are angled out towards the doorway.
        const double edge=x+j*(.5*w+.029);
        auto p=[&](double u,double z,double d){return V{edge+j*(d+(u-.936)*.164),k*u,z};};
        const double sides[][2]={{1.513,1.593},{.951,1.593},{.914,1.621},{.901,1.746},
                                 {.974,1.972},{1.098,2.193},{1.226,2.331},{1.368,2.395},
                                 {1.511,2.402},{1.513,1.593}};
        for(int i=0;i<9;i++){
            auto at=[&](int a,double d){return p(sides[a][0],sides[a][1],d);};
            m.quad(Console,at(i,-.024),at(i+1,-.024),at(i+1,.024),at(i,.024));
            for(double d:{-.024,.024})m.triangle(d<0?Iron:Shell,at(i,d),at(i+1,d),p(1.241,1.914,d));
        }
        stanchion(m,edge,k,true);
        if(count==10)stanchion(m,x+j*2*pitch,k,false);
        else if(count==8 && j>0)stanchion(m,x,k,false);
    }
}
void bay(Model& m,Car role,int k,int gap,double a,double b,Seating* seats){
    const bool end=gap==0 || gap==3;
    const bool wheelchair=gap==3 && k>0;
    const double span=b-a,x=-(a+b)*.5;
    // Rack with a glass base, handrail and anti-slip strips.
    m.box(Shell,{x,k*1.45,3.23},{span,.217,.322});
    for(int i=0;i<5;i++)m.box(Silver,{x,k*(1.141+.077*i),3.055},{span,.026,.017});
    m.box(Iron,{x,k*1.103,3.06},{span,.038,.047});
    m.tube(Silver,{x-.5*span,k*.789,3.101},{x+.5*span,k*.789,3.101},.023,9);
    if(wheelchair){
        m.box(CabGreen,{x,k*1.169,1.276},{span-.08,.788,.009});
        for(double z:{1.865,2.053})
            m.tube(Silver,{x-.78,k*1.365,z},{x+.78,k*1.365,z},.023,9);
        for(int j:{-1,1}){
            m.tube(Yellow,{x+.78*j,k*1.365,1.823},{x+.78*j,k*1.365,2.101},.021,8);
            for(double z:{1.865,2.053})m.tube(Alloy,{x+.78*j,k*1.365,z},{x+.78*j,k*1.49,z},.019,7);
        }
        return;
    }
    const int count=end?3:role==Car::Tail?8:10;
    const bool priority=gap==3;
    bench(m,x,std::min(.46,(span-.29)/count),count,k,priority,seats);
}
void flankingPanel(Model& m,Surface color,int k,double a,double b){
    const double x=-(a+b)*.5;
    m.box(Body,{x,k*1.635,2.386},{b-a,.03,1.228});
    m.box(color,{x,k*1.655,2.383},{b-a-.05,.012,1.042});
    m.box(Shell,{x,k*1.498,2.568},{b-a,.037,1.164});
    if(color==Carmine){
        V p{x,k*1.666,2.662};
        numberPlate(m,p,{0.,double(k),0.},{-double(k),0,0},"4",.099,Shell,Carmine,false);
    }
}
void glazing(Model& m,int k,double a,double b,bool end){
    auto pane=[&](double p,double q){
        // Window and opposite liner share their sill and all four radii.
        double x=-(p+q)*.5,w=q-p-.147;
        glass::window(m,x,k*1.65,w,2.386,1.015,q-p,Body,.614,.156);
        glass::window(m,x,k*1.524,w,2.386,1.015,q-p,Shell,.614,.156,true);
        for(double z:{1.868,2.902})m.box(Alloy,{x,k*1.577,z},{w,.089,.02});
        for(int j:{-1,1})m.box(Alloy,{x+j*(w*.5+.017),k*1.577,2.386},{.018,.09,.958});
    };
    if(end)pane(a,b);
    else{
        // Fixed picture window flanked by two narrow panes.
        const double inset=(b-a)*.227;
        pane(a,a+inset);pane(a+inset,b-inset);pane(b-inset,b);
    }
}
}
void loopWall(Model& m,const Spec& s,Car role,int car,int k,Seating* seats,Doors* doors){
    const bool cab=role!=Car::Coach;
    const double length=s.length(cab?0:1),start=cab?s.nose():0.;
    const Surface flank=loopCarFour(s,car)?Carmine:Paint;
    double a=start;
    for(int gap=0;gap<=3;gap++){
        const double center=gap<3?localEntry(s,role,gap):length+half,b=center-half;
        waist(m,-(a+b)*.5,k,b-a);
        if(!gap && cab)flankingPanel(m,Body,k,a,b);
        else{
            const double in=a+(gap==0?.114:.76),out=b-(gap==3?.114:.76);
            flankingPanel(m,gap?flank:Body,k,a,in);
            glazing(m,k,in,out,gap==0 || gap==3);
            flankingPanel(m,gap==3?Body:flank,k,out,b);
            bay(m,role,k,gap,a,b,seats);
        }
        if(gap<3)entrance(m,s,role,car,gap,k,center,doors);
        a=center+half;
    }
    const double span=length-start,x=-start-span*.5;
    m.box(loopCarFour(s,car)?DeckLamp:StripLamp,{x,k*.962,3.368},{span,.121,.028});
    m.box(Shell,{x,k*1.132,3.372},{span,.194,.079});
    m.box(Enamel,{x,k*1.657,3.414},{span,.022,.023});
}
}
