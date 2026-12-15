#include "Engines.h"
#include "NumberPlate.h"
#include "CabDetail.h"
#include <tuple>

namespace rail {
namespace {
// The end vestibule and one door bay are available for a lounge. Glazing
// is real recess geometry so light reaches the furniture from both sides.
constexpr double endBay=2.6+2.23;
void roofEnd(Model& m,const Spec& s,Surface finish){
    for(int i=0;i<48;i++){
        auto a=coachRim(0,s.roof(),i,true),b=coachRim(0,s.roof(),i+1,true);
        V c{0,b.y,s.roof()-.38},d{0,a.y,s.roof()-.38};
        m.quad(finish,a,b,c,d);
    }
    m.box(s.steam()?Oak:Linen,{-1.344,0,s.roof()-.382},{2.52,2.89,.064});
}
void sideBay(Model& m,double k,double start,double end,double width,double sill,double top,Surface finish){
    double y=k*1.624,length=end-start,x=-start-length*.5,half=width*.5;
    m.box(finish,{x,y,(1.27+sill)*.5},{length,.052,sill-1.27});
    m.box(finish,{x,y,(top+3.32)*.5},{length,.052,3.32-top});
    for(double d:{-1.,1.}){
        double rest=(length-width)*.5;
        m.box(finish,{x+d*(half+rest*.5),y,(sill+top)*.5},{rest,.052,top-sill});
        m.box(Seal,{x+d*half,y,(sill+top)*.5},{.058,.061,top-sill});
        m.box(Stripe,{x+d*(half+.036),y+k*.025,(sill+top)*.5},{.013,.023,top-sill+.071});
    }
    for(double z:{sill,top}){
        m.box(Seal,{x,y,z},{width+.067,.061,.051});
        m.box(Stripe,{x,y+k*.024,z+(z==top?.031:-.031)},{width+.087,.021,.012});
    }
    m.quad(Glazing,{x-half,y,sill},{x+half,y,sill},{x+half,y,top},{x-half,y,top});
    // Gathered curtains with a narrow brass tie halfway up the wall.
    for(double d:{-1.,1.}){
        for(int i=0;i<5;i++){
            double dx=d*(half-.026*i);
            V tie{x+dx*.94,k*1.513,sill+.39};
            m.beam(i%2?Linen:Fabric,tie,{x+dx,k*1.52,sill-.14},.041,.039);
            m.beam(i%2?Linen:Fabric,tie,{x+dx*1.07,k*1.52,top+.098},.041,.045);
        }
        m.box(Stripe,{x+d*(half-.047)*.94,k*1.512,sill+.39},{.182,.079,.048});
    }
}
void marker(Model& m,V p,double size){
    m.lamps.push_back({p+V{.034,0,0},size*.629});
    for(auto [material,offset,radius]:{std::tuple{Iron,.008,1.21},std::tuple{Alloy,.018,1.03},
                                     std::tuple{Carmine,.027,.88},std::tuple{RedLight,.034,.629}})
        m.tube(material,p-V{.026,0,0},p+V{offset,0,0},size*radius,14);
}
void heritageDeck(Model& m,const Spec& s){
    roofEnd(m,s,Body);
    // Open balcony, timber planks and sliding vestibule doors.
    constexpr double reach=1.784;
    m.box(Body,{-.061,0,1.077},{.133,3.284,.39});
    m.box(Body,{-.075,0,3.345},{.15,3.281,.204});
    m.box(Stripe,{-.004,0,3.284},{.026,3.277,.016});
    for(double x:{-.512,-1.307,-1.772})m.box(Timber,{x,0,3.367},{.082,2.742,.083});
    for(double k:{-1.,1.})for(int j=0;j<6;j++)
        m.box(Body,{.014,k*(.563+j*.095),1.183},{.018,.036,.033});
    for(int j=0;j<15;j++)
        m.box(Timber,{-(j+.5)*reach/15,0,1.247},{reach/15-.006,3.277,.046});
    m.box(Oak,{-(reach+2.6)*.5,0,1.223},{2.61-reach,3.273,.093});
    m.box(Body,{-reach,0,3.233},{.107,3.251,.209});
    m.box(Body,{-reach,0,1.62},{.11,3.25,.709});
    for(double k:{-1.,1.}){
        sideBay(m,k,reach,endBay,2.506,2.02,3.088,Body);
        for(double y:{.431,1.185}){
            double half=y<.5?.403:.288;
            m.quad(Glazing,{-reach,k*(y-half),1.932},{-reach,k*(y+half),1.932},
                           {-reach,k*(y+half),3.159},{-reach,k*(y-half),3.159});
            for(double dz:{1.976,3.131})m.box(Stripe,{-reach+.022,k*y,dz},{.089,half*2,.024});
        }
        for(double d:{.028,.868,1.541}){
            m.box(Body,{-reach,k*d,2.284},{.119,d>1?.173:.075,2.093});
            m.box(Stripe,{-reach+.067,k*d,2.301},{.017,.019,1.993});
        }
        m.box(Body,{-reach+.059,k*.44,1.597},{.034,.732,.574});
        m.box(Oak,{-reach+.082,k*.44,1.597},{.017,.638,.494});
        V handle{-reach+.098,k*.136,1.911};
        m.tube(Stripe,handle,handle+V{0,0,.264},.019);
        // The tall corner posts support the canopy. Thinner uprights
        // repeat around the side returns of the safety rail.
        for(double x:{-.098,-.931,-reach}){
            m.tube(Body,{x,k*1.552,1.26},{x,k*1.552,x>-.12?3.391:2.512},.035,8);
            m.tube(Stripe,{x,k*1.552,1.213},{x,k*1.552,1.339},.056,9);
        }
        for(double y:{.491,1.004})
            m.tube(Body,{-.098,k*y,1.21},{-.098,k*y,2.521},.026,8);
        for(int n=0;n<6;n++){
            double z=1.406+.222*n;
            auto mat=n==5?Stripe:Body;
            m.tube(mat,{-.094,0,z},{-.094,k*1.548,z},n==5?.033:.018,8);
            m.tube(mat,{-.094,k*1.549,z},{-reach,k*1.549,z},n==5?.033:.018,8);
        }
        m.box(Stripe,{-(reach+endBay)*.5,k*1.658,1.998},{endBay-reach,.019,.033});
        m.box(Body,{-.933,k*1.463,3.301},{1.817,.318,.192});
        m.beam(Body,{-.098,k*1.551,2.938},{-.398,k*1.551,3.239},.068,.067);
        m.beam(Body,{-.098,k*1.551,2.916},{-.098,k*1.226,3.257},.062,.059);
        m.tube(Stripe,{-1.023,.66*k,3.302},{-1.023,.66*k,3.422},.126,16);
        m.tube(Light,{-1.023,.66*k,3.251},{-1.023,.66*k,3.318},.089,14);
        marker(m,{.007,1.216*k,1.113},.091);
        // Inward-facing lounge seats and timber surrounds.
        m.box(Oak,{-3.39,k*1.142,1.493},{2.197,.782,.436});
        m.box(Fabric,{-3.39,k*1.115,1.716},{2.196,.706,.141});
        m.box(Fabric,{-3.39,k*1.461,1.946},{2.194,.177,.644});
        for(double x:{-2.689,-3.391,-4.098})
            m.box(Linen,{x,k*1.356,2.161},{.511,.041,.196});
    }
    // Coloured excursion drum with the number of the engine on this run.
    V disk{-.077,0,1.823};
    m.tube(Iron,disk,disk+V{.089,0,0},.428,48);
    m.tube(Stripe,disk+V{.088,0,0},disk+V{.103,0,0},.409,48);
    m.tube(Body,disk+V{.101,0,0},disk+V{.114,0,0},.387,48);
    numberPlate(m,disk+V{.12,0,0},{1,0,0},{0,1,0},s.type().code,.151,Linen,Seal,false);
    for(double dz:{-.161,.161}){
        m.box(Stripe,disk+V{.12,0,dz},{.012,.498,.018});
        m.box(Stripe,disk+V{.12,0,dz*1.27},{.012,.316,.011});
    }
}

// Panoramic end of the Kyushu sleeper. Four concentric rings step back
// from the polished body to a single uninterrupted sheet of glass.
void suite(Model& m,const Spec& s){
    roofEnd(m,s,Paint);
    auto point=[](int j,double x,double pad){
        double angle=j*pi/32.;
        auto corner=[](double t){return std::copysign(std::pow(std::abs(t),.166),t);};
        return V{x,(1.301+pad)*corner(std::cos(angle)),2.377+(.789+pad)*corner(std::sin(angle))};
    };
    auto edge=[](int j){
        double angle=j*pi/32.,y=std::cos(angle),z=std::sin(angle);
        double f=1./std::max(std::abs(y),std::abs(z));
        return V{0,1.649*y*f,2.169+1.281*z*f};
    };
    for(int i=0;i<64;i++){
        auto rim=[&](Surface mat,double x,double a,double u,double b){
            m.quad(mat,point(i,x,a),point(i+1,x,a),point(i+1,u,b),point(i,u,b));
        };
        m.quad(Paint,edge(i),edge(i+1),point(i+1,0,.097),point(i,0,.097));
        rim(Stripe,0,.097,.009,.082);
        rim(Body,.009,.082,-.009,.052);
        rim(Seal,-.009,.052,-.073,0.);
        m.triangle(Glazing,{-.073,0,2.377},point(i,-.073,0.),point(i+1,-.073,0.));
    }
    numberPlate(m,{.004,0,3.415},{1,0,0},{0,1,0},"SEVEN STARS",.118,Stripe,Body,false);
    m.tube(Body,{0,0,3.657},{.05,0,3.657},.097,20);
    m.tube(Seal,{.039,0,3.657},{.064,0,3.657},.068,20);
    m.box(Iron,{-.512,0,.826},{.937,3.074,.296});
    // Low lounge pieces, wood panelling and table lamps can be seen
    // through the end window and the adjacent two unequal side windows.
    m.box(Carpet,{-1.299,0,1.217},{2.613,3.156,.106});
    m.box(Oak,{-4.688,0,2.345},{.096,3.236,2.182});
    m.box(Body,{-4.612,0,2.274},{.076,1.013,2.011});
    m.box(Stripe,{-4.548,0,2.242},{.013,.871,1.781});
    m.box(Oak,{-4.532,0,2.242},{.022,.802,1.729});
    for(double k:{-1.,1.}){
        sideBay(m,k,0,2.225,1.141,2.054,3.031,Paint);
        sideBay(m,k,2.225,endBay,1.697,2.054,3.031,Paint);
        m.box(Oak,{-2.349,k*1.474,1.696},{4.623,.199,.851});
        m.box(Stripe,{-endBay*.5,k*1.657,1.391},{endBay,.017,.019});
        for(int i=0;i<7;i++){
            double z=1.672+.22*i;
            m.tube(Seal,{-.018,1.519*k,z},{.021,1.519*k,z},.054,12);
            m.tube(RedLight,{.018,1.519*k,z},{.027,1.519*k,z},.022,10);
        }
        for(double d:{.718,.905})marker(m,{0,d*k,1.311},.058);
        m.tube(Iron,{-.02,1.073*k,1.302},{.029,1.073*k,1.302},.08,15);
        m.tube(Seal,{.028,1.073*k,1.302},{.036,1.073*k,1.302},.057,14);
        m.box(Oak,{-.957,k*1.152,1.441},{1.207,.617,.389});
        m.box(Stripe,{-.957,k*1.152,1.655},{1.229,.647,.042});
        V root{-.963,k*1.142,1.669};
        m.tube(Stripe,root,root+V{0,0,.058},.122);
        m.tube(Stripe,root,root+V{0,0,.414},.029);
        m.tube(Light,root+V{0,0,.371},root+V{0,0,.604},.157,16);
        m.tube(Stripe,root+V{0,0,.594},root+V{0,0,.61},.162,16);
        m.box(Fabric,{-2.564,.935*k,1.669},{.772,.733,.273});
        m.box(Fabric,{-2.925,.935*k,1.921},{.178,.772,.851});
        m.box(Linen,{-2.797,.935*k,2.269},{.082,.494,.221});
        for(double v:{-.361,.361})m.box(Oak,{-2.579,.935*k+v,1.856},{.72,.074,.361});
    }
    m.tube(Stripe,{.001,0,1.273},{.014,0,1.273},.152,32);
    m.tube(Body,{.009,0,1.273},{.022,0,1.273},.133,32);
    auto tip=[](int j){
        double a=j*pi/7.,r=j%2?.056:.119;
        return V{.025,r*std::sin(a),1.273+r*std::cos(a)};
    };
    for(int i=0;i<14;i++)m.triangle(Stripe,{.025,0,1.273},tip(i+1),tip(i));
}
}
void observationEnd(Model& m,const Spec& s){
    if(s.steam())heritageDeck(m,s);
    else suite(m,s);
    drawgear(m,s);
}
}
