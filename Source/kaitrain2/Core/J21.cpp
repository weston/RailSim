#include "Supreme.h"

namespace rail {
namespace {
// The early seats had a cinched waist and a flat, high top. The thick
// corners of the back curve forwards around the white cloth.
void jBack(Model& m,bool green,Surface cloth){
    constexpr double z[]={-.063,.023,.174,.278,.344,.402,.573,.681,.728,.751};
    constexpr double x[]={-.159,-.133,-.118,-.124,-.157,-.171,-.197,-.209,-.217,-.216};
    constexpr double bulge[]={.051,.067,.097,.069,.061,.072,.068,.062,.043,.015};
    constexpr double half[]={.195,.214,.222,.221,.214,.216,.228,.239,.238,.208};
    int sides=24;
    auto at=[&](int i,int j){
        double t=i*(2.*pi/sides);
        auto squash=[](double u){return std::copysign(std::pow(std::abs(u),.421),u);};
        const double f=squash(std::cos(t)),s=squash(std::sin(t));
        double r=(.035+.042*green)*std::pow(s,6);
        return V{x[j]+f*bulge[j]+r,s*(half[j]+.043*green),z[j]*(green?1.052:1.)};
    };
    auto norm=[&](int i,int j){
        return (at(i+1,j)-at(i-1,j)).cross(at(i,std::min(9,j+1))-at(i,std::max(0,j-1))).unit();
    };
    for(int i=0;i<sides;i++){
        for(int j=0;j<9;j++)
            m.smooth(cloth,at(i,j),at(i+1,j),at(i+1,j+1),at(i,j+1),
                     norm(i,j),norm(i+1,j),norm(i+1,j+1),norm(i,j+1));
        m.triangle(cloth,at(i+1,0),at(i,0),{-.159,0,z[0]});
        m.triangle(cloth,at(i,9),at(i+1,9),{-.216,0,at(0,9).z});
    }
    constexpr double dx[]={-.266,-.286,-.262,-.202,-.156,-.117,-.096};
    constexpr double dz[]={.539,.693,.756,.767,.747,.658,.481};
    auto drape=[&](int i,int j){
        double t=i/7.;
        double crease=.005*std::sin(6*t+j*.37)+.003*std::sin(18*t-j*.09);
        return V{dx[j]+crease+.011*t*t,(green?.164:.147)*t,
                 dz[j]*(green?1.052:1.)+(j==6?.024:.003)*t*t};
    };
    for(int i=-7;i<7;i++){
        for(int j=0;j<6;j++)m.quad(IvoryWeave,drape(i,j),drape(i,j+1),drape(i+1,j+1),drape(i+1,j));
        m.beam(Linen,drape(i,6),drape(i+1,6),.004,.003);
    }
}

void jTray(Model& m,bool green){
    // Quarter-turn latch, recessed tray and the spring pocket below it.
    auto surface=[](double y,double z,double extra=0.){
        return V{-.24-.109*z-extra,y,z};
    };
    const double width=green?.222:.194;
    auto panel=[&](Surface mat,double w,double low,double high,double d){
        m.quad(mat,surface(w,low,d),surface(-w,low,d),surface(-w,high,d),surface(w,high,d));
    };
    panel(Console,width,.234,.546,0.);
    panel(green?Timber:CabMist,width-.012,.244,.538,.003);
    panel(Plaster,width-.031,.273,.513,.005);
    panel(CabMist,width-.043,.36,.463,.007);
    for(int k=-2;k<=2;k++)
        m.box(Linen,surface(.051*k,.427,.009),{.005,.042,.028});
    m.box(Console,surface(0,.548,.011),{.023,.063,.048});
    m.box(Alloy,surface(0,.537,.029),{.018,.026,.044});
    for(double k:{-1.,1.}){
        auto a=surface(k*width,.241,.012);
        m.tube(Alloy,surface(k*width,.043,-.024),a,.009,6);
        m.tube(Iron,a,a-V{.015,0,0},.015,8);
    }
    m.box(CabMist,surface(0,.109,.002),{.031,.358,.136});
    if(green)m.box(Carmine,surface(-.029,.161,.009),{.013,.204,.104});
    for(int i=-4;i<=4;i++)
        m.beam(Console,surface(i*.041,.036),surface(i*.041,.162,.031),.008,.008);
    m.box(Console,surface(0,.163,.028),{.019,.371,.023});
}
}

ComfortSeat seat300(bool green){
    ComfortSeat parts;
    auto& [base,seat,back]=parts;
    const Surface cloth=green?GoldWeave:CocoaWeave;
    jBack(back,green,cloth);
    jTray(back,green);
    double y=green?.288:.231;
    upholster(seat,cloth,{.059,0,-.043},{.251,y-.003,.068},{.036,.049,.034},false);
    base.box(CabMist,{.064,0,-.123},{.439,2*y,.042});
    for(int side:{-1,1}){
        V c{0,side*y,.152};
        auto trim=green?Timber:Plaster;
        base.beam(trim,c+V{-.154,0,-.24},c+V{-.072,0,.012},.037,.091);
        base.beam(trim,c+V{-.122,0,-.022},c+V{.255,0,.021},.036,.059);
        base.beam(trim,c+V{-.139,0,-.211},c+V{.178,0,-.206},.031,.039);
        base.beam(green?GoldWeave:Console,c+V{-.124,0,.019},c+V{.275,0,.061},green?.058:.045,.023);
        base.box(Alloy,c+V{.256,0,.031},{.059,.047,.054});
        base.box(CabMist,c+V{.291,0,.029},{.017,.037,.041});
        if(green){
            base.box(Timber,c+V{.034,0,-.104},{.391,.039,.251});
            for(double dx:{.161,.19})base.tube(Silver,c+V{dx,0,.065},c+V{dx,0,.073},.012,8);
        }
    }
    return parts;
}

Model fixed300Seat(bool green){
    Model m;
    for(const auto& part:seat300(green))m.mount(part,{});
    return m;
}

void trim300(Model& m,const RowPlan& p,int car){
    double span=p.pitch*p.rows,x=-p.start-span*.5;
    for(int k:{-1,1}){
        m.box(Plaster,{x,k*.854,3.319},{span,.441,.074});
        m.box(p.green?CabMist:Silver,{x,k*.615,3.311},{span,.042,.042});
        m.box(Light,{x,k*.826,3.279},{span,p.green?.168:.381,.022});
        for(int i=0;i<p.rows;i++){
            double a=-p.start-(i+.5)*p.pitch;
            V window{a,k*1.358,3.08};
            m.box(Plaster,window,{.323,.247,.059});
            for(double d:{-.073,.073}){
                V o=window+V{d,0,-.035};
                m.tube(Console,o,o+V{0,0,.009},.052,12);
                m.tube(Alloy,o-V{0,0,.004},o,.036,9);
                m.box(Iron,o-V{0,0,.006},{.017,.059,.008});
            }
            if(i>0)m.box(CabMist,{a+.5*p.pitch,k*.826,3.267},{.008,.358,.006});
        }
    }
    if(car==10)for(int i=0;i<2;i++){
        V c{-p.back()+(i+.5)*p.pitch,-.247,1.288};
        m.box(Blue,c,{.284,.284,.01});
        m.tube(Linen,c,c+V{0,0,.007},.072,16);
        m.tube(Blue,c+V{0,0,.007},c+V{0,0,.009},.056,16);
        m.box(Linen,c+V{.068,-.038,.011},{.084,.021,.006});
    }
}

// The car 7 counter sits beyond the fifteenth row. Build the detailed
// shelves only on demand in the viewer, outside the seat draw calls.
Model kiosk300(){
    Model m;
    auto at=[](double across,double back,double z){return V{-20.713-across,-back,z};};
    constexpr V up{0,0,1},front{0,1,0};
    m.box(CabMist,at(0,0,1.281),{3.114,3.094,.022});
    m.box(Plaster,at(0,0,3.392),{3.114,3.094,.034});
    m.box(Oak,at(0,1.483,2.345),{3.116,.124,2.135});
    for(int k:{-1,1}){
        m.box(Oak,at(k*1.481,.603,2.339),{.134,1.669,2.11});
        m.box(Plaster,at(k*1.218,-.696,3.364),{.405,.356,.026});
        m.tube(Silver,at(k*1.218,-.696,3.34),at(k*1.218,-.696,3.364),.108,18);
        m.tube(Light,at(k*1.218,-.696,3.333),at(k*1.218,-.696,3.34),.081,18);
    }
    for(int j=-1;j<=1;j++){
        auto socket=at(.697*j,.024,3.328);
        m.tube(Bronze,socket,socket+up*.063,.081,20);
        m.tube(Light,socket-up*.207,socket,.054,22);
        m.tube(Copper,socket-up*.219,socket-up*.207,.058,18);
    }
    // Four rows of lockable cupboards with inset handles.
    m.box(Timber,at(-.333,1.349,2.342),{2.039,.144,2.053});
    for(int i=0;i<5;i++)for(int j=0;j<4;j++){
        V c=at(-1.141+.403*i,1.263,1.587+.501*j);
        upholster(m,Oak,c,{.196,.028,.242},{.014,.011,.014},false);
        m.tube(Bronze,c+front*.026,c+front*.051,.064,20);
        m.tube(Console,c+front*.051,c+front*.054,.051,20);
        m.box(Silver,c+front*.058,{.095,.016,.017});
        m.box(Seal,c+front*.067,{.004,.005,.012});
    }
    auto sweets=[&](V row,int n,Surface paper){
        for(int i=0;i<n;i++){
            V b=row+V{0,0,.034+i*.065};
            m.box(paper,b,{.244,.159,.062});
            m.box(Linen,b,{.112,.164,.064});
            m.box(paper,b+front*.084,{.094,.004,.018});
            m.box(Bronze,b+up*.017,{.247,.166,.004});
        }
    };
    // The end case with warm-lit confectionery boxes.
    m.box(Timber,at(1.015,1.27,2.256),{.658,.251,1.787});
    for(int i=0;i<4;i++){
        auto shelf=at(1.015,1.017,1.508+.389*i);
        m.box(CabMist,shelf,{.664,.327,.034});
        m.box(Light,shelf+up*.359,{.631,.113,.016});
        sweets(shelf+V{.151,0,.015},4-i%2,i%2?Carmine:Stripe);
        sweets(shelf+V{-.151,0,.015},2+i%3,i%2?IvoryWeave:CabGreen);
    }
    V worktop=at(0,.06,2.276);
    m.box(Alloy,worktop,{2.781,.64,.086});
    m.box(CabSlate,worktop+front*.019+up*.036,{2.815,.656,.039});
    m.box(Seal,at(0,.042,1.731),{2.756,.615,.901});
    for(double h:{1.508,1.77,2.032}){
        auto edge=at(0,-.26,h);
        m.box(Silver,edge,{2.677,.084,.044});
        m.box(StripLamp,edge-up*.019,{2.649,.086,.009});
        for(int i=0;i<22;i++){
            auto v=edge+V{-1.191+i*.113,.006,.035};
            if(h<2.){
                m.tube(h>1.7?CabGreen:CabBlue,v,v+up*.145,.041,12);
                m.tube(h>1.7?Linen:Carmine,v+up*.059,v+up*.099,.043,12);
                m.tube(Silver,v+up*.145,v+up*.163,.033,8);
                m.tube(Plaster,v+up*.163,v+up*.193,.023,8);
            }else{
                auto c=v+up*.076;
                m.box(i<9?Carmine:i<17?CabMist:CabGreen,c,{.099,.068,.152});
                m.box(Linen,c+front*.035,{.071,.004,.094});
                m.box(i<9?Carmine:CabGreen,c+front*.039,{.052,.007,.019});
            }
        }
    }
    for(int i=-1;i<=1;i++)m.box(Alloy,at(i*1.334,-.29,1.801),{.035,.066,.901});
    for(int k:{-1,1}){
        sweets(at(k*1.147,.083,2.332),k<0?3:2,k<0?Carmine:Stripe);
        sweets(at(k*.879,.116,2.332),1,Oak);
    }
    return m;
}
}
