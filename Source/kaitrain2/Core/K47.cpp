#include "Supreme.h"

namespace rail {
namespace {
// Replacement seats fitted to the renewed K sets. Twin bolsters taper
// around the separately covered centre cushion. The wide Green Car
// version has a higher head roll and soft arm rests on both sides.
void cover200(Model& m,bool green){
    constexpr double x[]={-.263,-.274,-.241,-.155,-.118,-.093,-.087};
    constexpr double z[]={.561,.711,.753,.759,.72,.619,.51};
    auto point=[&](int j,int i){
        double s=i/6.;
        const double fold=.0047*std::sin(7*s+.47*j)*std::cos(15*s+j*.16);
        return V{x[j]+.014*s*s+fold,s*(green?.146:.114),
                 z[j]+.053*green+.004*std::sin(6*s+j*.63)+.007*s*s};
    };
    for(int i=-6;i<6;i++){
        for(int j=0;j<6;j++)m.quad(IvoryWeave,point(j,i),point(j+1,i),point(j+1,i+1),point(j,i+1));
        m.beam(Linen,point(6,i),point(6,i+1),.005,.005);
    }
}
void cushion200(Model& m,Surface cloth,bool green){
    const double w=green?.272:.225,up=.053*green;
    constexpr double height[]={-.014,.105,.192,.278,.405,.524,.61,.68,.71,.738};
    constexpr double center[]={-.141,-.132,-.129,-.151,-.177,-.191,-.201,-.199,-.193,-.197};
    constexpr double depth[]={.071,.094,.102,.076,.07,.075,.064,.074,.062,.026};
    auto point=[&](int j,int i){
        const double angle=i*2*pi/32.;
        auto square=[](double t){return std::copysign(std::pow(std::abs(t),.525),t);};
        const double a=square(std::sin(angle)),b=square(std::cos(angle));
        const double width=j>7?w-.005-(j-8)*.026:j==0?w-.023:w;
        const double plump=std::exp(-195.*std::pow(std::abs(a)-.801,2));
        const double tuck=std::exp(-990.*std::pow(std::abs(a)-.636,2));
        return V{center[j]+b*depth[j]+(.041*plump-.021*tuck)*std::max(0.,b)+.012*a*a,
                 width*a,height[j]*(1.+up/.738)-.029*std::max(0.,j-8.)*a*a};
    };
    auto normal=[&](int j,int i){
        return (point(j,i+1)-point(j,i-1)).cross(point(std::min(9,j+1),i)-point(std::max(0,j-1),i)).unit();
    };
    for(int i=0;i<32;i++){
        for(int j=0;j<9;j++){
            m.smooth(cloth,point(j,i),point(j,i+1),point(j+1,i+1),point(j+1,i),
                     normal(j,i),normal(j,i+1),normal(j+1,i+1),normal(j+1,i));
        }
        m.triangle(cloth,point(0,i),{-.141,0,-.014},point(0,i+1));
        m.triangle(cloth,point(9,i),point(9,i+1),{-.197,0,.741+up});
    }
    cover200(m,green);
    // Moulded tray with a circular cup recess, two pivots and a
    // woven pocket. Keep the paper timetable visible above the net.
    const double half=green?.206:.172;
    auto at=[](double y,double z,double depth=0.){
        return V{-.231-.157*z-depth,y,z};
    };
    auto tray=[&](Surface s,double height,double y,double d){
        m.quad(s,at(y,.39-height,d),at(-y,.39-height,d),at(-y,.39+height,d),at(y,.39+height,d));
    };
    tray(Console,.147,half+.007,.0);
    tray(CabMist,.139,half,.004);
    tray(Plaster,.123,half-.015,.008);
    V pin=at(.083,.456,.009);
    m.tube(CabMist,pin,pin-V{.015,0,0},.041,16);
    m.tube(Plaster,pin-V{.015,0,0},pin-V{.016,0,0},.034,16);
    m.box(Iron,at(0,.54,.009),{.022,.043,.024});
    m.box(Console,at(0,.532,.024),{.017,.077,.034});
    for(int k:{-1,1}){
        V pivot=at(k*half,.243,.023);
        m.beam(Alloy,at(k*half,.079),pivot,.021,.013);
        m.tube(Silver,pivot,pivot+V{0,k*.015,0},.017,10);
    }
    m.box(Console,at(0,.11),{.041,.311,.145});
    m.box(Linen,at(-.042,.154,.021),{.013,.183,.101});
    m.box(Stripe,at(-.042,.19,.029),{.005,.161,.011});
    for(int i=-3;i<=3;i++)
        m.beam(Iron,at(i*.044,.047,.017),at(i*.043,.163,.037),.008,.011);
    m.box(Iron,at(0,.164,.04),{.017,.321,.022});
}
}

ComfortSeat seat200(bool green,bool sage){
    ComfortSeat parts;
    auto& [base,pan,back]=parts;
    const Surface cloth=green?IndigoWeave:sage?GoldWeave:CocoaWeave;
    const double width=green?.266:.224;
    cushion200(back,cloth,green);
    upholster(pan,cloth,{.067,0,-.042},{.225,width,.069},{.033,.044,.062},false);
    base.box(CabMist,{.064,0,-.116},{.439,2*width,.048});
    for(int k:{-1,1}){
        V c{.056,(width+.008)*k,.164};
        if(green){
            upholster(base,cloth,c-V{0,0,.144},{.244,.033,.16},{.071,.012,.046},false);
            base.box(CabMist,c,{.484,.072,.043});
            upholster(base,IndigoWeave,c+V{-.01,0,.039},{.235,.041,.028},{.046,.021,.017},false);
            base.box(Alloy,c+V{.224,0,.033},{.047,.069,.058});
            base.box(Iron,c+V{.232,0,.062},{.016,.048,.008});
            for(double y:{-.013,.013})base.box(Silver,c+V{.232,y,.068},{.01,.015,.007});
        }else{
            base.beam(CabMist,c+V{-.147,0,-.234},c+V{-.053,0,-.047},.032,.081);
            base.beam(Console,c+V{-.131,0,-.011},c+V{.171,0,.018},.041,.062);
            base.beam(Iron,c+V{-.134,0,.027},c+V{.178,0,.056},.042,.016);
            base.tube(Alloy,c+V{.157,0,.024},c+V{.189,0,.024},.021,10);
        }
    }
    return parts;
}
Model fixed200Seat(bool green,bool sage){
    Model m;
    for(auto& part:seat200(green,sage))m.mount(part,{});
    return m;
}

void trim200(Model& m,const RowPlan& p,int car){
    const double span=p.pitch*p.rows,x=-p.start-span*.5;
    m.box(Plaster,{x,0,3.325},{span,1.655,.047});
    for(int k:{-1,1}){
        // Recessed lighting and curved luggage racks. The Green Car
        // uses separate pools of warm light along the aisle.
        m.box(CabMist,{x,k*.864,3.261},{span,.389,.133});
        m.box(Plaster,{x,k*.822,3.225},{span,.274,.089});
        m.box(Silver,{x,k*.725,3.183},{span,.039,.017});
        m.box(Light,{x,k*.629,3.282},{span,.139,.022});
        m.box(Plaster,{x,k*1.277,3.126},{span,.521,.116});
        m.box(Alloy,{x,k*1.038,3.106},{span,.054,.091});
        for(int j=0;j<p.rows;j++){
            double a=-p.start-(j+.5)*p.pitch;
            if(p.green){
                m.box(Oak,{a,k*.589,3.257},{.751,.244,.052});
                m.box(StripLamp,{a,k*.589,3.218},{.654,.121,.036});
            }else{
                m.box(Plaster,{a,k*.519,3.281},{p.pitch,.059,.024});
                m.box(CabMist,{a+p.pitch*.5,k*.623,3.27},{.017,.142,.017});
            }
            V vent{a,k*1.245,3.063};
            m.box(CabMist,vent,{.22,.217,.018});
            for(int u=-2;u<=2;u++)m.box(Iron,vent+V{.033*u,0,-.011},{.012,.149,.006});
        }
    }
    if(car==6){
        V c{-p.back()-.36,-.957,1.88};
        m.box(CabMist,c,{.369,.88,1.166});
        for(double z:{-.409,.018,.434}){
            m.box(Silver,c+V{.011,0,z},{.423,.902,.043});
            m.tube(Alloy,c+V{.233,-.408,z+.092},c+V{.233,.408,z+.092},.018,9);
        }
    }
}
}
