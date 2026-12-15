#include "Geometry.h"
#include "NumberPlate.h"

namespace rail {
namespace {
// The top of the car sits 4.49 m above the rail. Use one consistent
// floor datum for the furniture, the handrails and the showroom view.
constexpr double floorZ=upperDeck;
constexpr double tableZ=floorZ+.682;
void chair(Model& m,double x,double y,int dir){
    for(int dx:{-1,1})for(int dy:{-1,1}){
        V leg{x+dx*.181,y+dy*.179,floorZ};
        m.beam(Timber,leg,{x+dx*.139,y+dy*.15,floorZ+.32},.032,.032);
        m.box(Bronze,leg+V{0,0,.023},{.034,.038,.046});
    }
    m.box(Timber,{x,y,floorZ+.283},{.391,.438,.05});
    m.box(Carmine,{x,y,floorZ+.343},{.394,.426,.09});
    // A bowed, tapering upholstered back. The welt is continuous over
    // the crown and down both sides of the seat.
    constexpr double across[]={-1.,-.95,-.84,-.47,0.,.47,.84,.95,1.};
    constexpr double rise[]={0.,.86,.959,.981,1.};
    auto point=[&](int i,int j,int side){
        double u=across[i],v=rise[j],corner=std::max(0.,std::abs(u)-.84);
        const double roll=.026*u*u-.015*(1.-u*u)*std::sin(v*pi);
        const double thickness=.027+.008*(1.-u*u)-.005*corner/.16;
        return V{x+dir*(-.162-.103*v+roll)+side*thickness,
                 y+u*(.179+v*.041-.013*std::max(0.,v-.959)/.041),
                 floorZ+.307+.673*v-.11*corner*v};
    };
    for(int i=0;i<8;i++){
        for(int j=0;j<4;j++)for(int k:{-1,1}){
            auto surface=i==0 || i==7 || j==3?Bronze:Carmine;
            if(k<0)m.quad(surface,point(i,j+1,k),point(i+1,j+1,k),point(i+1,j,k),point(i,j,k));
            else m.quad(surface,point(i,j,k),point(i+1,j,k),point(i+1,j+1,k),point(i,j+1,k));
        }
        for(int j:{0,4})m.quad(j?Bronze:Timber,point(i,j,1),point(i+1,j,1),
                                point(i+1,j,-1),point(i,j,-1));
    }
    for(int i:{0,8})for(int j=0;j<4;j++)
        m.quad(Timber,point(i,j,1),point(i,j+1,1),point(i,j+1,-1),point(i,j,-1));
}
// A band of a thrown vessel. Keep the slope through the gilded rim
// and give the upright sides a continuous highlight.
void band(Model& m,Surface mat,V o,double r,double z,double radius,double height,int n){
    auto at=[](double angle){return V{std::cos(angle),std::sin(angle),0.};};
    for(int i=0;i<n;i++){
        V a=at(2*pi*i/n),b=at(2*pi*(i+1)/n);
        V u=(a*(height-z)+V{0,0,r-radius}).unit();
        V v=(b*(height-z)+V{0,0,r-radius}).unit();
        m.smooth(mat,o+a*r+V{0,0,z},o+b*r+V{0,0,z},
                 o+b*radius+V{0,0,height},o+a*radius+V{0,0,height},u,v,v,u);
    }
}
void setting(Model& m,double x,double y,int k){
    V plate{x+k*.207,y,tableZ+.01};
    m.tube(Shell,plate,plate+V{0,0,.009},.093,20);
    band(m,Shell,plate,.091,.009,.125,.023,24);
    band(m,Bronze,plate,.125,.023,.13,.024,24);
    band(m,Shell,plate,.13,.024,.135,.022,24);
    band(m,Shell,plate,.135,.022,.092,.003,24);
    // Folded napkin, ring, fork, knife, then coffee on the right.
    m.box(Linen,plate+V{0,0,.021},{.159,.077,.022});
    m.tube(Carmine,plate+V{-.01*k,0,.031},plate+V{-.036*k,0,.031},.039,12);
    m.tube(Bronze,plate+V{-.036*k,0,.031},plate+V{-.04*k,0,.031},.04,12);
    for(int side:{-1,1}){
        V p=plate+V{0,side*k*.155,.004};
        m.box(Silver,p+V{.047*k,0,0},{.103,.017,.007});
        if(side<0)m.box(Silver,p-V{.055*k,0,0},{.116,.021,.005});
        else{
            m.box(Silver,p-V{.03*k,0,0},{.068,.012,.005});
            m.box(Silver,p-V{.066*k,0,0},{.015,.024,.005});
            for(int i=0;i<4;i++)
                m.box(Silver,p+V{-.087*k,.007*(i-1.5),.001},{.031,.003,.005});
        }
    }
    auto cup=plate+V{-.153*k,.146*k,0};
    m.tube(Shell,cup,cup+V{0,0,.006},.061,16);
    band(m,Shell,cup,.028,.006,.042,.081,16);
    band(m,Bronze,cup,.042,.081,.038,.081,16);
    band(m,Shell,cup,.038,.081,.036,.068,16);
    m.tube(Timber,cup+V{0,0,.066},cup+V{0,0,.068},.037,16);
    auto handle=[&](int i){
        double a=pi*i/6.;
        return cup+V{0,k*(.032+.029*std::sin(a)),.045+.024*std::cos(a)};
    };
    for(int i=0;i<6;i++)m.beam(Shell,handle(i),handle(i+1),.01,.011);
}
void table(Model& m,double x,int side,bool half){
    const double w=half?.577:1.023;
    const double mid=side*(.447+.5*w);
    m.box(Timber,{x,mid,floorZ+.351},{.312,.433,.67});
    m.box(Oak,{x,mid,tableZ-.042},{.778,w,.067});
    m.box(Linen,{x,mid,tableZ-.001},{.797,w+.037,.019});
    // Match the folds at all four corners, with the greatest drop at
    // the points of the cloth. Leave room for knees under the table.
    for(int a:{-1,1}){
        for(bool end:{false,true})for(int j=0;j<20;j++){
            auto p=[&](int i,double drape){
                double u=(i-10.)/10.,fold=std::sin(u*4*pi)*.016;
                double dx=.3985+drape*(.037+(end?fold:0.));
                double dy=w*.5+.0185+drape*(.067+(end?0.:fold));
                double drop=(end?.174:.234)+u*u*(end?.137:.077);
                return V{x+(end?a:u)*dx,mid+(end?u:a)*dy,tableZ+.0085-drape*drop};
            };
            m.quad(Linen,p(j,0),p(j+1,0),p(j+1,1),p(j,1));
        }
        for(int j=0;j<(half?1:2);j++){
            double y=side*(.73+.481*j);
            chair(m,x+.599*a,y,-a);
            setting(m,x,y,a);
        }
    }
    V vase{x,mid,tableZ+.0085};
    m.tube(Bronze,vase,vase+V{0,0,.013},.038,12);
    band(m,Shell,vase,.032,.013,.025,.084,14);
    band(m,Bronze,vase,.025,.084,.031,.098,14);
    for(int i=0;i<3;i++){
        const double a=2*pi*i/3;
        V p=vase+V{.033*std::cos(a),.033*std::sin(a),.188+.023*i};
        m.tube(CabGreen,vase+V{0,0,.076},p,.0035,5);
        const V leaf{.052*std::cos(a),.052*std::sin(a),.021};
        const V normal{-.013*std::sin(a),.013*std::cos(a),0};
        const V stem=(vase+p)*.5+V{0,0,.021};
        m.quad(CabGreen,stem,stem+leaf*.55+normal,stem+leaf,stem+leaf*.55-normal);
        for(int n=0;n<5;n++){
            V q=p+V{.019*std::cos(2*pi*n/5),.019*std::sin(2*pi*n/5),.023};
            m.tube(i==1?Shell:Carmine,p,q,.012,5);
        }
        m.tube(Bronze,p,p+V{0,0,.027},.008,6);
    }
}
void restaurant(Model& m,double length){
    // Ten four-tops and two two-tops. The dining chairs aren't reserved
    // seats and are deliberately absent from the ticket manifest.
    for(int k:{-1,1})for(int i=0;i<6;i++)
        table(m,-5.386-2.665*i,k,k<0 && i<2);
    // A raised service counter and a pair of shaded brass reading lamps.
    m.box(Timber,{-6.642,-1.36,floorZ+.371},{5.193,.449,.738});
    m.box(Bronze,{-6.642,-1.36,floorZ+.74},{5.251,.475,.034});
    m.box(Oak,{-6.642,-1.36,floorZ+.769},{5.285,.469,.037});
    for(int j=0;j<6;j++){
        const double x=-4.502-.856*j;
        m.box(Plaster,{x,-1.122,floorZ+.371},{.837,.025,.645});
        m.box(Bronze,{x,-1.104,floorZ+.644},{.172,.016,.021});
    }
    m.tube(Bronze,{-9.209,-1.135,3.404},{-4.075,-1.135,3.404},.013,10);
    for(double x:{-9.206,-6.642,-4.079})m.tube(Bronze,{x,-1.135,3.32},{x,-1.135,3.404},.013,10);
    for(double x:{-4.58,-8.68}){
        V p{x,-1.237,floorZ+.793};
        m.tube(Bronze,p,p+V{0,0,.023},.094,14);
        m.tube(Bronze,p,p+V{0,0,.358},.019,10);
        m.tube(Light,p+V{0,0,.319},p+V{0,0,.51},.067,10);
        for(double z:{.312,.506})m.tube(Bronze,p+V{0,0,z},p+V{0,0,z+.019},.093,12);
    }
    // The central insert of the stair partition carries a marquetry
    // flower motif, with a small enamel car number at each end.
    for(int k:{-1,1}){
        double x=k==1?-length+deckEnd:-deckEnd;
        m.box(Timber,{x+.02*k,0,3.262},{.022,.69,1.425});
        m.box(Plaster,{x+.035*k,0,3.214},{.014,.621,1.234});
        V base{x+.053*k,0,2.806};
        for(int j=0;j<7;j++){
            V p=base+V{0,(j%2?-.162:.156)*std::sin(.375*j+.651),.23+j*.088};
            m.beam(CabGreen,base,p,.011,.011);
            for(int n=0;n<5;n++){
                V a=p+V{.006*k,.049*std::cos(n*2*pi/5),.049*std::sin(n*2*pi/5)};
                m.tube(j%3?Carmine:Bronze,a,a+V{.012*k,0,0},.031,6);
            }
        }
        numberPlate(m,{x+.044*k,0,3.903},{double(k),0,0},{0,double(k),0},"8",.084,Light,Timber);
        for(double edge:{.284,.317})m.box(Bronze,{-length*.5,edge*k,floorZ+.0035},
                                         {length-2*deckEnd,.014,.006});
    }
    // Below the restaurant, access to the galley is on the aisle side.
    for(int i=0;i<7;i++){
        double x=-5.214-2.355*i;
        m.box(Plaster,{x,-.67,1.278},{2.34,1.514,.715});
        m.box(Silver,{x,-.67,1.655},{2.351,1.55,.046});
        m.box(Timber,{x,-1.18,2.121},{2.33,.63,.484});
        for(double dx:{-.55,.55}){
            m.box(Alloy,{x+dx,.099,1.283},{1.046,.022,.627});
            m.box(Iron,{x+dx,.119,1.514},{.267,.024,.025});
        }
    }
}
void seats(Model& m,Seating* places,double length,int count){
    for(int k:{-1,1})for(bool green:{false,true}){
        double level=green?upperDeck:lowerDeck;
        double pitch=green?1.374:1.166;
        const Surface cloth=green?Fabric:CabBlue;
        for(int i=0;i<count;i++){
            double x=-length*.5+(i-(count-1)*.5)*pitch;
            for(double offset:{.699,1.264}){
                double y=k*offset;
                m.box(Console,{x,y,level+.142},{.412,.391,.271});
                m.box(cloth,{x,y,level+.337},{.503,.523,.17});
                m.beam(cloth,{x-.231,y,level+.332},{x-.332,y,level+.999},.52,.145);
                m.tube(cloth,{x-.331,y-.254,level+.986},{x-.331,y+.254,level+.986},.076,12);
                m.beam(Linen,{x-.222,y,level+.829},{x-.253,y,level+1.001},.369,.02);
                m.tube(Linen,{x-.33,y-.184,level+.991},{x-.33,y+.184,level+.991},.08,12);
                if(green){
                    V p{x-.405,y,level+.804};
                    m.box(Console,p,{.039,.198,.151});
                    m.box(Blue,p-V{.02,0,0},{.01,.165,.114});
                    m.beam(Plaster,{x-.344,y,level+.476},{x-.383,y,level+.706},.399,.026);
                    m.box(Timber,{x-.399,y,level+.664},{.021,.112,.021});
                }
                if(places)places->push_back({{x,y,level+.422},0});
            }
            for(double y:{.446,.981,1.521})m.box(Timber,{x,y*k,level+.536},{.548,.048,.068});
        }
    }
}
}

void hikariInterior(Model& m,const Spec& spec,int car,Seating* places){
    if(diningCar(spec,car))restaurant(m,spec.length());
    else seats(m,places,spec.length(),hikariRows(car));
    for(int k:{-1,1}){
        m.box(Plaster,{-spec.length()*.5,k*.98,4.064},{spec.length()-2*deckEnd,.337,.054});
        m.box(Light,{-spec.length()*.5,k*.98,4.028},{spec.length()-2*deckEnd,.177,.015});
        for(double y:{.866,1.097})
            m.tube(Bronze,{-deckEnd,k*y,4.036},{-spec.length()+deckEnd,k*y,4.036},.015,8);
        m.box(Timber,{-spec.length()*.5,k*1.457,3.989},{spec.length()-2*deckEnd,.151,.085});
        m.box(Bronze,{-spec.length()*.5,k*1.379,3.983},{spec.length()-2*deckEnd,.007,.012});
    }
    for(int j=1;j<12;j++)
        m.box(Plaster,{-deckEnd-(spec.length()-2*deckEnd)*j/12.,0,4.093},{.015,1.732,.02});
}
}
