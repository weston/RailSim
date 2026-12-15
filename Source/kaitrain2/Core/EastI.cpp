#include "EastI.h"
#include "CarGlass.h"
#include "NumberPlate.h"
#include <string>

namespace rail::easti {
namespace {
// Glazing is arranged around the instruments, not on a passenger pitch.
// Work in metres from the leading edge, ahead of the rear cab reversal.
struct Bay { double at,wide=.625; };
using Windows=std::vector<Bay>;
Windows lights(int car,int side){
    switch(car){
        case 0:return side==1?Windows{{9.342,.392},{12.321,.51},{14.32},{15.33},{16.34},{17.35},{18.36},{20.65,.36}}:
                              Windows{{10.32},{12.42},{13.43},{14.44},{17.61,.434},{20.62,.36}};
        case 1:return side==1?Windows{{6.421},{7.431},{8.441},{16.55,.371}}:
                              Windows{{2.385,.346},{8.38},{9.39},{10.4},{11.41},{15.53,.386}};
        case 2:return side==1?Windows{{2.673},{6.74},{7.75},{8.76},{9.77},{10.78},{14.63},{15.64},{16.65}}:
                              Windows{{2.673},{5.73},{6.74},{7.75},{8.76},{9.77},{10.78},{14.63},{15.64},{16.65}};
        case 3:return side==1?Windows{{10.831,.411},{16.898,.433}}:
                              Windows{{4.35},{5.36},{6.37},{12.54},{13.55},{14.56}};
        case 4:return side==1?Windows{{6.344},{8.364},{10.384},{12.404},{14.424},{16.444}}:
                              Windows{{4.324},{6.344},{8.364},{10.384},{12.404},{14.424},{16.444}};
        default:return side==1?Windows{{13.397,.42}}:
                                Windows{{9.367,.41},{14.407,.542},{15.417,.542},{18.426,.466}};
    }
}

void grille(Model& m,double x,int k,double z,double w=.416){
    m.box(Silver,{x,k*1.657,z},{w+.041,.017,.304});
    m.box(Rubber,{x,k*1.669,z},{w,.011,.274});
    for(int j=-4;j<=4;j++)
        m.box(Alloy,{x,k*1.677,z+j*.03},{w,.021,.017});
}
void wall(Model& m,double a,double b,int k,bool cab,bool glazing=false,double width=0.){
    const double x=-(a+b)*.5,d=b-a,band=cab?0.:.368;
    auto metal=[&](double z,double h,Surface colour){
        m.box(colour,{x,k*1.621,z+h*.5},{d,.058,h});
    };
    metal(1.27,.276,Body);
    if(band)metal(1.546,band,Paint);
    metal(1.546+band,.444-band,Body);
    if(glazing){
        glass::window(m,x,k*1.65,width,2.548,.737,d,Body,.558,.463);
        glass::window(m,x,k*1.591,width,2.548,.737,d,Plaster,.558,.463,true);
    }else metal(1.99,1.116,Body);
    metal(3.106,.214,Body);
}
void door(Model& shell,Model& leaf,double x,double span,int k,int car){
    const double p=span*.5;
    const bool end=car==0 || car==5;
    const bool access=car==0 || car==2;
    for(int sign:{-1,1}){
        const double jamb=x+sign*p;
        shell.box(Seal,{jamb,k*1.603,2.29},{.042,.103,2.04});
        shell.box(Alloy,{jamb,k*1.653,2.29},{.018,.021,2.043});
    }
    shell.box(Silver,{x,k*1.648,3.311},{span,.035,.018});
    shell.box(Iron,{x,k*1.566,1.251},{span+.055,.182,.038});
    shell.box(Yellow,{x,k*1.592,1.273},{span-.049,.072,.009});
    wall(leaf,-x-p+.017,-x+p-.017,k,end&&car==0,true,access?.263:.382);
    if(access){
        leaf.box(Iron,{x+.23,k*1.659,2.029},{.098,.027,.117});
        leaf.box(Alloy,{x+.176,k*1.683,2.053},{.182,.031,.039});
        for(int j:{-1,0,1})leaf.box(Silver,{x-p+.035,k*1.668,2.327+j*.79},{.061,.036,.112});
    }
    if(!access){
        const double panel=car==5?x+.674:x-.657;
        shell.box(Seal,{panel,k*1.668,3.169},{.102,.016,.086});
        shell.box(Carmine,{panel,k*1.68,3.169},{.065,.02,.044});
    }
}
void badge(Model& m,int k,double x){
    // A small italic fleet inscription, set in the broad white panel.
    const V right{-double(k),0,0},normal{0,double(k),0};
    V p{x,1.657*k,2.458};
    Model tag;
    numberPlate(tag,{0,0,0},{0,1,0},{-1,0,0},"EAST",.269,CabBlue,Body,false);
    const V mark{-.672,0,-.009};
    tag.box(Paint,mark,{.071,.015,.246});
    tag.tube(Paint,mark+V{0,0,.189},mark+V{0,.018,.189},.058,16);
    m.mount(tag,{p,right*-1.,normal,{-.236*k,0,1}});
}
void flank(Model& wallModel,const Spec& s,int car,int k,Doors* doors){
    const bool lead=!car,rear=car==5,cab=lead || rear;
    const double L=cab?s.nose():0.,length=s.length(car);
    const auto gate=entryCenter(s,lead?Car::Lead:rear?Car::Tail:Car::Coach,0,car);
    const double opening=car==2?1.248:lead?.775:.833;
    const double at=rear?length+gate:-gate;
    const double stripe=lead?L+2.431:rear?L+2.58:0.;
    auto apertures=lights(car,k);
    apertures.push_back({at,-1.});
    std::sort(apertures.begin(),apertures.end(),[](auto l,auto r){return l.at<r.at;});
    double cursor=L;
    auto fill=[&](double a,double b){
        if(a<stripe && b>stripe)wall(wallModel,a,stripe,k,true);
        a=b>stripe?std::max(a,stripe):a;
        if(b-a>.001)wall(wallModel,a,b,k,b<=stripe);
    };
    for(auto hole:apertures){
        const double w=hole.wide<0?opening:hole.wide+.234;
        const double a=hole.at-w*.5,b=hole.at+w*.5;
        fill(cursor,a);
        if(hole.wide<0.){
            Model& leaf=doors && k==(rear?-1:1)?(*doors)[0]:wallModel;
            door(wallModel,leaf,-hole.at,w,k,car);
        }else wall(wallModel,a,b,k,false,true,hole.wide);
        cursor=b;
    }
    fill(cursor,length);
    if(rear){
        const double x=-L-.52;
        wallModel.box(Seal,{x,1.655*k,2.582},{.295,.009,.669});
        wallModel.box(CabBlue,{x,1.664*k,2.582},{.258,.014,.619});
        for(int j:{-1,1})wallModel.box(Alloy,{x+.347*j,1.657*k,2.271},{.012,.011,1.97});
        wallModel.box(Silver,{x,1.658*k,3.256},{.695,.014,.016});
    }
    if(cab){
        // The three skewed blocks become one solid band past the cab.
        for(int j=0;j<3;j++){
            double x=-stripe+1.413-.489*j;
            auto v=[&](double t,double u){return V{x-.369*t-.131*u,1.655*k,1.546+.368*u};};
            wallModel.quad(Paint,v(0,0),v(1,0),v(1,1),v(0,1));
        }
        badge(wallModel,k,-L-1.928);
    }
    if(car==1){grille(wallModel,-4.32,k,2.632);grille(wallModel,-12.51,k,2.597);}
    if(car==2 || car==3)grille(wallModel,-3.527,k,2.581,.311);
    if(car==0 || car==5)grille(wallModel,-19.643,k,2.606,.31);
    const V normal{0,double(k),0},right{-double(k),0,0};
    numberPlate(wallModel,{-length+3.217,k*1.654,1.398},normal,right,"E926-"+std::to_string(car+1),.086,Iron,Body,false);
    if(!cab)numberPlate(wallModel,{-.401,k*1.655,1.996},normal,right,"S51",.069,Iron,Body,false);
}

void swivel(Model& m,double x,int side,Seating* seats){
    const double y=side*.788;
    if(seats)seats->push_back({{x,y,1.791},0});
    m.tube(Iron,{x,y,1.27},{x,y,1.671},.051,12);
    m.tube(CabSlate,{x,y,1.27},{x,y,1.303},.213,14);
    m.box(Seal,{x,y,1.679},{.447,.542,.052});
    upholster(m,Fabric,{x+.021,y,1.727},{.246,.267,.056},{.05,.047,.047},false);
    upholster(m,CabGreen,{x-.259,y,2.038},{.062,.243,.323},{.051,.085,.087},false);
    upholster(m,Fabric,{x-.219,y,2.062},{.049,.251,.283},{.036,.069,.084},false);
    for(int k:{-1,1}){
        m.box(Iron,{x-.076,y+k*.284,1.79},{.062,.037,.272});
        m.box(CabSlate,{x,y+k*.284,1.933},{.319,.063,.039});
    }
}
void rack(Model& m,double x,int side,bool lcd=false){
    const double y=side*1.156;
    m.box(CabMist,{x,y,2.29},{.894,.697,1.961});
    m.box(Alloy,{x,side*.802,2.29},{.842,.03,1.856});
    const double front=side*.781;
    for(int j=0;j<5;j++){
        const double z=1.613+j*.346;
        m.box(j==2?CabSlate:Linen,{x,front,z},{.817,.027,.317});
        m.box(Iron,{x-.342,front-side*.024,z},{.035,.031,.207});
        m.box(CabGreen,{x+.321,front-side*.016,z+.067},{.052,.016,.035});
        if(j==2 || j==4){
            for(int i=0;i<9;i++)
                m.box(Iron,{x-.224+.049*i,front-side*.016,z},{.026,.015,.154});
        }
    }
    if(!lcd)return;
    m.box(Seal,{x,front-side*.029,2.493},{.63,.069,.41});
    m.box(CabBlue,{x,front-side*.068,2.493},{.604,.015,.372});
    for(int t=0;t<6;t++)
        m.box(CabTurquoise,{x-.112+.015*t,front-side*.077,2.386+t*.042},{.271+.042*t,.009,.014});
}

void monitors(Model& m,int car,double x){
    // The central set in car 3 faces the crew table. At the stand a live
    // monitor lies over this panel. All the fittings also ride in the train.
    m.box(CabMist,{x+.06,0,2.28},{.13,2.937,2.018});
    m.box(Iron,{x-.011,0,2.636},{.042,2.276,1.244});
    m.box(Rubber,{x-.036,0,2.636},{.033,2.177,1.128});
    m.box(CabBlue,{x-.055,0,2.636},{.022,2.14,1.094});
    for(int i=0;i<3;i++){
        const double z=2.30+.326*i;
        m.box(CabSlate,{x-.07,0,z},{.009,2.,.019});
        for(int j=0;j<31;j++){
            auto wave=[&](int t){return V{x-.081,.994-.064*t,z+.068*std::sin(.937*t+3*i+car)+.031*std::sin(.15*t*t)};};
            m.tube(i==0?Yellow:i==1?Light:CabTurquoise,wave(j),wave(j+1),.006,4);
        }
    }
    m.box(Oak,{x-.381,0,1.99},{.761,2.681,.044});
    m.box(Silver,{x-.76,0,1.985},{.017,2.676,.034});
    for(int k:{-1,1}){
        m.box(Alloy,{x-.326,k*1.07,1.619},{.631,.077,.705});
        for(int j=0;j<9;j++){
            m.box(Silver,{x-.086,k*1.23,2.236+j*.101},{.05,.161,.068});
            m.box(j==car?Carmine:Seal,{x-.107,k*1.239,2.236+j*.101},{.031,.071,.048});
        }
        m.box(CabSlate,{x-.352,k*.84,2.028},{.281,.513,.049});
        for(int j=0;j<4;j++)for(int a=0;a<8;a++)
            m.box(a==7?CabTurquoise:Alloy,{x-.442+.055*j,k*(.647+.054*a),2.055},{.044,.046,.008});
    }
    m.box(CabMist,{x-.361,0,2.071},{.359,.946,.114});
    for(int i=-1;i<=1;i++){
        const double y=.311*i;
        m.box(Seal,{x-.361,y,2.127},{.232,.263,.017});
        m.box(i<0?CabTurquoise:i==0?Yellow:Paint,{x-.369,y,2.142},{.157,.19,.022});
    }
}
void bench(Model& m,double x){
    m.box(Oak,{x,0,2.04},{.762,2.584,.052});
    m.box(Timber,{x-.378,0,2.037},{.014,2.589,.035});
    for(int k:{-1,1})m.box(CabMist,{x,k*.971,1.636},{.474,.086,.751});
}
}
void laboratory(Model& m,const Spec& s,int car,int k,Seating* seats,Doors* doors){
    flank(m,s,car,k,doors);
    // Vary the equipment banks, working desks and crew rest tables by duty.
    constexpr double deck[]={12.768,5.65,4.35,8.33,5.29,12.608};
    constexpr int rows[]={3,4,6,2,6,2};
    const double d=deck[car];
    if(k==1){
        if(car==4)bench(m,-d-.595);
        else monitors(m,car,-d);
    }
    for(int j=0;j<rows[car];j++){
        const double x=-d-j*1.057-1.284;
        swivel(m,x,k,seats);
    }
    if(k==1){
        if(car==1 || car==3 || car==5)bench(m,-15.531);
        if(car==2){
            bench(m,-14.842);
            for(int j=0;j<2;j++)m.box(CabGreen,{-15.751,j*2.557-1.279,1.597},{1.35,.506,.634});
        }
        if(car==0)bench(m,-18.608);
    }
    if(car==0 || car==5){
        rack(m,-9.948,k);
        rack(m,-11.201,k,true);
        rack(m,-20.032,k);
    }else{
        rack(m,-1.284,k);
        rack(m,-2.397,k,true);
        if(car==1 || car==3 || car==4)for(int i=0;i<2;i++)rack(m,-12.836-.924*i,k,i==1);
        if(car==3){rack(m,-4.072,k);rack(m,-5.144,k);}
        if(car==2)rack(m,-17.938,k);
    }
}

// The two two-axle TR8012 trucks have a rigid measuring frame in place
// of traction motors. The 820 mm wheels leave room for the optical heads.
void measuringTruck(Model& m,double x){
    for(int k:{-1,1}){
        m.box(CabSlate,{x,k*.527,.213},{3.821,.104,.124});
        m.tube(Alloy,{x-1.686,k*.404,.274},{x+1.686,k*.404,.274},.033,9);
        for(int j:{-1,1}){
            V bearing{x+j*.783,k*.506,.617};
            m.beam(Iron,bearing,{x+j*1.608,k*.519,.273},.085,.079);
            m.tube(Silver,{x+.114*j,k*1.171,.585},{x+j*1.018,k*1.169,.747},.048,10);
            m.tube(Seal,{x+.331*j,k*1.17,.624},{x+j*.981,k*1.17,.74},.062,10);
        }
        for(int j:{-1,0,1}){
            const double u=x+1.789*j;
            m.box(Alloy,{u,k*.609,.231},{.312,.369,.237});
            m.box(CabSlate,{u,k*.687,.154},{.301,.239,.145});
            m.tube(Seal,{u,k*.689,.123},{u,k*.689,.071},.115,16);
            m.tube(CabTurquoise,{u,k*.689,.076},{u,k*.689,.068},.069,16);
            m.tube(Silver,{u,k*.735,.243},{u,k*.907,.243},.054,9);
            m.box(Yellow,{u,k*.789,.328},{.296,.018,.034});
        }
    }
    for(int j:{-1,1})m.box(Iron,{x+1.862*j,0,.303},{.066,1.472,.098});
}

// Fair the crew's sight lines into low rounded casings. Each projector
// has a clean annular rim and a smoked or frosted protection pane.
namespace {
void housing(Model& m,double x,double length,double h,double width,Surface finish){
    auto p=[&](int i,int j){
        const double t=i/14.,a=j*pi/12.;
        const double rise=std::sqrt(std::max(.0001,1.-std::pow(2*t-1.,8)));
        auto flat=[](double r){return std::copysign(std::pow(std::abs(r),.464),r);};
        return V{x+length*(t-.5),rise*width*.5*flat(std::cos(a)),3.783+h*rise*flat(std::sin(a))};
    };
    for(int i=0;i<14;i++)for(int j=0;j<12;j++)
        m.quad(finish,p(i,j),p(i+1,j),p(i+1,j+1),p(i,j+1));
}
void pod(Model& m,V centre,V direction,Surface lens){
    m.box(Body,centre,{.274,.273,.243});
    for(int k:{-1,1})m.box(Alloy,centre+V{0,k*.14,-.078},{.103,.022,.188});
    m.tube(Iron,centre,centre+direction*.18,.114,16);
    m.tube(Silver,centre+direction*.178,centre+direction*.192,.102,16);
    m.tube(lens,centre+direction*.188,centre+direction*.194,.082,16);
}
}
void roof(Model& m,const Spec& s,int car){
    const double length=s.length(car);
    const bool cab=!car || car==5;
    const double start=cab?s.nose()+.193:.241;
    for(int k:{-1,1}){
        m.tube(Alloy,{-start,k*1.264,3.732},{-length+.191,k*1.264,3.732},.038,8);
        for(double pos=start+.163;pos<length-.38;pos+=2.048)
            m.box(Body,{-pos,k*1.261,3.681},{.11,.116,.146});
    }
    if(cab){
        housing(m,-8.733,2.034,.214,1.442,Body);
        for(int k:{-1,0,1})
            pod(m,{-8.838,k*.441,4.032},{.441,0,.897},k?Seal:CabBlue);
        housing(m,-10.94,.446,.205,.228,Body);
        m.tube(Silver,{-10.94,0,3.97},{-10.94,0,4.234},.044);
        housing(m,-16.963,1.21,.318,.659,Body);
    }
    if(car==0 || car==1 || car==2 || car==4){
        const double middle=car==0?-19.425:car==1?-14.21:car==4?-13.52:-8.887;
        housing(m,middle,1.845,.233,.81,Body);
        for(int i:{-1,1}){
            V p{middle+i*.688,0,4.018};
            m.tube(Body,p,p+V{0,0,.14},.074);
            m.tube(Iron,p+V{0,0,.14},p+V{0,0,.317},.024);
            m.tube(Alloy,p+V{0,0,.317},p+V{-.042,0,.353},.027);
        }
    }
    if(car==3){
        housing(m,-12.28,2.319,.438,1.179,Body);
        m.box(Seal,{-11.664,0,4.158},{.104,.754,.153});
        for(int k:{-1,1}){
            pod(m,{-10.921,.825*k,4.016},{.854,0,.52},Light);
            pod(m,{-5.331,.825*k,4.016},{-.854,0,.52},Light);
            pod(m,{-6.064,.912*k,4.037},{-.866,-.421*k,.269},CabBlue);
            m.tube(Seal,{-10.921,.837*k,3.827},{-5.331,.837*k,3.827},.027,9);
        }
    }
    if(car%2==1){
        const double base=shoe(car);
        for(int k:{-1,1}){
            for(int j:{0,1,2,3}){
                const double x=base+.647*j-1.068;
                m.box(Body,{x,k*.988,3.918},{.653,.117,.277});
                m.box(Silver,{x,k*.991,4.068},{.654,.131,.033});
            }
            m.tube(Alloy,{base-1.44,k*.982,3.883},{base-.967,k*.983,4.063},.047);
            m.tube(Alloy,{base+1.28,k*.982,3.873},{base+.872,k*.983,4.061},.047);
        }
    }
    const double vent=cab?-13.49:car==4?-7.661:-16.966;
    housing(m,vent,2.93,.154,1.327,Body);
    for(int i=0;i<21;i++)
        m.box(Alloy,{vent-.816+.0816*i,0,3.931},{.052,1.013,.018});
}
void instrument(Model& m,double x){
    // Data cable clipped to the rising lower tube and both head guides.
    const V pivot{x+.51,.087,4.193};
    const double rise=(5.288-.116-pivot.z)/3.587;
    const V line{-std::sqrt(1.-rise*rise),0,rise};
    const V elbow=pivot+line*2.039;
    m.tube(Copper,pivot,elbow,.017,8);
    for(int i=1;i<6;i++){
        const V a=pivot+line*(i*.33);
        m.tube(Seal,a+V{0,-.087,0},a+V{0,.018,0},.046,9);
    }
    for(int k:{-1,1}){
        const V guide=elbow+V{0,k*.203-.087,0},top=guide+V{-line.x*1.548,k*.239,1.548*rise};
        m.tube(Copper,guide,top,.014,8);
        m.box(Alloy,top,{.177,.104,.078});
        m.box(CabBlue,top+V{0,0,.041},{.103,.077,.023});
    }
}
}
