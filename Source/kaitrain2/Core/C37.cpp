#include "Supreme.h"
#include "NumberPlate.h"

namespace rail {
namespace {
constexpr V up{0,0,1};
// The centre of an upholstered section rises and its upper corners
// retreat. Keep flat seams at the wrap onto the seat's rear table.
void cushions(Model& m,bool green){
    const Surface cloth=green?CocoaWeave:IndigoWeave;
    constexpr double z[]={-.042,.043,.151,.266,.356,.504,.644,.718,.756,.772};
    constexpr double x[]={-.142,-.121,-.119,-.121,-.139,-.177,-.202,-.218,-.226,-.229};
    constexpr double radius[]={.048,.077,.112,.082,.076,.073,.071,.069,.041,.007};
    constexpr double breadth[]={.938,.976,.988,.988,.973,.974,1.,.965,.912,.833};
    constexpr int sides=24;
    auto point=[&](int j,int i){
        const double t=i*2.*pi/sides;
        auto rounded=[](double v){return std::copysign(std::pow(std::abs(v),.413),v);};
        double u=rounded(std::cos(t)),v=rounded(std::sin(t));
        double wrap=green?.041*std::pow(v,6):.015*v*v;
        return V{x[j]+u*radius[j]+wrap,v*breadth[j]*(green?.268:.229),z[j]+(green?.051:0.)};
    };
    auto norm=[&](int j,int i){
        V tangent=point(j,i+1)-point(j,i-1);
        return tangent.cross(point(std::min(9,j+1),i)-point(std::max(0,j-1),i)).unit();
    };
    for(int i=0;i<sides;i++){
        for(int j=0;j<9;j++){
            m.smooth(cloth,point(j,i),point(j,i+1),point(j+1,i+1),point(j+1,i),
                     norm(j,i),norm(j,i+1),norm(j+1,i+1),norm(j+1,i));
        }
        m.triangle(cloth,point(0,i+1),point(0,i),{-.12,0,z[0]});
        m.triangle(cloth,point(9,i),point(9,i+1),{-.226,0,z[9]+(green?.051:0.)});
    }
    // Antimacassar hanging loosely over the head roll. Three slight
    // folds keep its edge from reading as a second, flat headrest.
    constexpr double dx[]={-.269,-.293,-.306,-.281,-.22,-.162,-.136,-.109,-.088};
    constexpr double dz[]={.548,.669,.712,.777,.789,.766,.703,.603,.526};
    auto cover=[&](int i,int j){
        double y=i/6.;
        double crease=.0028*std::sin(y*13.)+.001*std::cos(y*17.);
        return V{dx[j]+crease, y*(green?.139:.113),dz[j]+(green?.051:0.)+.009*y*y};
    };
    for(int i=-6;i<6;i++)
        for(int j=0;j<8;j++)m.quad(IvoryWeave,cover(i,j),cover(i,j+1),cover(i+1,j+1),cover(i+1,j));
}
void tray(Model& m,bool green){
    // Stowed tray follows the rake of the seat. The pocket beneath
    // has a dark elastic binding, with one folded information card.
    const double w=green?.215:.179;
    auto at=[&](double y,double z,double stand=.0){
        return V{-.173-z*.215-stand,y,z};
    };
    auto panel=[&](Surface surface,double width,double height,double z,double stand){
        m.quad(surface,at(width,z-height,stand),at(-width,z-height,stand),
               at(-width,z+height,stand),at(width,z+height,stand));
    };
    panel(Seal,w+.01,.144,.419,.039);
    panel(green?Timber:Console,w,.137,.419,.042);
    for(int k:{-1,1}){
        m.beam(Alloy,at(k*w,.081,.049),at(k*w,.283,.048),.017,.015);
        V c=at(k*w,.277,.054);
        m.tube(Silver,c,c+V{-.011,0,0},.011,7);
    }
    m.box(CabMist,at(0,.565,.052),{.026,.053,.026});
    if(green){
        panel(Carmine,.139,.059,.217,.055);
        panel(Linen,.107,.053,.224,.057);
        m.box(Body,at(0,.123,.071),{.029,.366,.171});
        for(int k=-3;k<=3;k++)
            m.box(Seal,at(k*.046,.124,.088),{.009,.006,.165});
        m.box(Iron,at(0,.203,.093),{.013,.384,.024});
    }else {
        m.box(Iron,at(0,.148,.082),{.028,.356,.129});
        for(int i=0;i<4;i++)m.box(Console,at(0,.107+i*.027,.098),{.012,.362,.011});
    }
    m.box(Plaster,at(0,.503,.049),{.007,2*w-.06,.031});
    m.box(CabMist,at(0,.429,.048),{.007,2*w-.127,.068});
    for(int i=0;i<5;i++)
        m.box(Plaster,at((i-2)*.031,.429,.052),{.006,.023,.031});
    m.box(Linen,at(0,.331,.049),{.007,.119,.013});
}

void readingLamp(Model& m,V top,int k){
    for(int j=0;j<3;j++){
        V c=top+V{.083*j,k*.126,0};
        m.box(Timber,c,{.072,.278,.04});
        m.tube(Bronze,c-up*.024,c-up*.007,.057,10);
        m.tube(StripLamp,c-up*.027,c-up*.023,.044,10);
    }
}
}

ComfortSeat seat700(bool green){
    ComfortSeat seat;
    auto& [base,pan,back]=seat;
    const Surface cloth=green?CocoaWeave:IndigoWeave;
    const double w=green?.26:.227;
    cushions(back,green);
    tray(back,green);
    upholster(pan,cloth,{.082,0,-.027},{.232,w,.073},{.048,.034,.039},false);
    upholster(base,green?Timber:Console,{.052,0,-.094},{.271,w+.01,.035},{.041,.019,.023},false);
    for(int k:{-1,1}){
        const double y=k*(green?.289:.236);
        V b{-.024,y,.089};
        base.beam(green?Timber:Console,b+V{-.165,0,-.166},b+V{-.077,0,.077},green?.038:.028,.113);
        const auto finish=green?Timber:Console;
        if(green){
            base.box(Timber,{.067,y,.006},{.495,.038,.251});
            base.box(CabSlate,{.12,y,.157},{.406,.053,.051});
            base.box(Bronze,{.292,y,.148},{.112,.057,.072});
            base.box(Seal,{.313,y,.186},{.048,.041,.007});
            for(double dx:{-.013,.013})
                base.tube(Silver,{.313+dx,y,.191},{.313+dx,y,.198},.008,6);
        }else{
            base.beam(finish,b+V{-.109,0,.062},b+V{.227,0,.071},.037,.048);
            base.box(Alloy,{.187,y,.107},{.037,.028,.033});
        }
        upholster(base,green?CocoaWeave:Console,{green?.082:.055,y,.178},
                   {green?.16:.172,green?.029:.018,.022},{.016,.009,.013},false);
        base.tube(Iron,{-.143,y,.019},{-.143,y+k*.014,.019},.036,9);
    }
    return seat;
}

void interior700(Model& m,const RowPlan& p,int car){
    // Individual louvres above each window. C sets have continuous
    // lighting over the blue seats and warm downlights in 8–10.
    double x=-p.start-p.rows*p.pitch*.5;
    for(int k:{-1,1}){
        if(p.green){
            m.box(Timber,{x,k*.934,3.346},{p.rows*p.pitch,.338,.036});
            m.box(Light,{x,k*.737,3.333},{p.rows*p.pitch,.051,.012});
        }else{
            m.box(Plaster,{x,k*1.142,3.266},{p.rows*p.pitch,.363,.094});
            m.box(Light,{x,k*.793,3.324},{p.rows*p.pitch,.193,.042});
        }
        for(int j=0;j<p.rows;j++){
            double d=-p.start-(.5+j)*p.pitch;
            V vent{d,k*1.323,3.082};
            m.box(CabMist,vent,{.221,.318,.054});
            for(int i=-2;i<=2;i++)
                m.box(Iron,vent+V{.036*i,0,-.029},{.016,.241,.006});
            if(p.green)readingLamp(m,{d-.083,.821*k,3.314},k);
        }
    }
    // Wide service cupboard next to the two reduced rows in car 11.
    if(car==10){
        for(int j=0;j<2;j++){
            double d=-p.back()+(j+.5)*p.pitch;
            V c{d,-.248,1.288};
            m.box(Blue,c,{.266,.277,.005});
            m.tube(Linen,c+up*.001,c+up*.006,.077,16);
            m.tube(Blue,c+up*.006,c+up*.009,.062,16);
            m.tube(Linen,c+V{-.069,-.081,.003},c+V{-.069,-.081,.008},.026,12);
        }
    }
}

// Model the last of the public telephone booths, in the room between
// car 15's last row and the Tokyo-end door. The handset and keys are
// separate moving pieces on the inspection stand.
Model booth700(){
    Model m;
    constexpr double c=21.099;
    auto at=[](double across,double back,double h){return V{-c-across,-back,h};};
    const V n{0,1,0},r{-1,0,0};
    m.box(Plaster,at(0,1.479,2.36),{1.562,.058,2.144});
    m.box(Carpet,at(0,.887,1.294),{1.567,1.182,.019});
    m.box(Plaster,at(0,.86,3.409),{1.649,1.17,.054});
    for(int k:{-1,1}){
        double edge=.779*k;
        m.box(Plaster,at(edge,.927,2.357),{.066,1.101,2.156});
        m.box(Alloy,at(edge,.355,2.36),{.071,.059,2.161});
        m.box(Seal,at(edge,.311,2.357),{.079,.031,2.14});
        m.box(Iron,at(edge-k*.049,.915,1.382),{.032,1.059,.168});
        m.tube(Alloy,at(edge-.054*k,.434,2.018),at(edge-.054*k,1.458,2.018),.027,12);
    }
    m.box(Alloy,at(0,1.435,1.388),{1.522,.021,.201});
    m.tube(Silver,at(-.746,1.412,2.016),at(.746,1.412,2.016),.025,12);
    m.box(Light,at(0,.926,3.367),{.633,.211,.029});
    // Shelves over two wall brackets. The left side holds the card
    // dispenser with its coin slot, card drawer and return lever.
    for(double x:{-.523,.243}){
        const double w=x<0?.398:.664;
        m.box(Alloy,at(x,1.212,2.024),{w,.454,.041});
        m.box(Seal,at(x,1.212,2.051),{w-.031,.422,.011});
        for(int i:{-1,1}){
            V p=at(x+w*.391*i,1.415,1.766);
            m.beam(CabSlate,p,p+V{0,.34,.248},.041,.019);
        }
    }
    V kiosk=at(-.541,1.315,2.416);
    upholster(m,CabTurquoise,kiosk,{.173,.136,.358},{.025,.022,.031},false);
    m.box(Plaster,kiosk+n*.137,{.303,.019,.523});
    for(double z:{-.168,.042}){
        V o=kiosk+n*.154+up*z;
        m.box(Alloy,o,{.256,.019,.059});
        m.box(Seal,o+n*.014,{.229,.019,.031});
    }
    m.box(Carmine,kiosk+n*.171+up*.037,{.189,.008,.006});
    numberPlate(m,kiosk+n*.151+up*.169,n,r,"CARD",.039,CabBlue,Linen);
    // The steel service counter and cradle surround the green unit.
    constexpr double center=.221;
    V unit=at(center,1.269,2.381);
    upholster(m,CabTurquoise,unit,{.264,.183,.328},{.045,.044,.052},false);
    m.box(Seal,at(center,1.092,2.363),{.491,.042,.578});
    m.box(CabMist,at(center,1.069,2.363),{.483,.016,.564});
    m.box(Plaster,at(center,1.053,2.363),{.476,.021,.553});
    // Fluorescent indicator and telephone card slot. Leave space
    // for the active digits under the glass and the twelve buttons.
    m.box(Iron,at(.297,1.032,2.565),{.273,.027,.102});
    m.box(Seal,at(.297,1.016,2.565),{.26,.009,.092});
    m.box(Iron,at(.297,1.029,2.477),{.217,.022,.023});
    m.box(Seal,at(.297,1.015,2.477),{.182,.012,.011});
    m.box(Carmine,at(.297,1.008,2.476),{.168,.004,.003});
    m.box(CabMist,at(.295,1.027,2.248),{.268,.029,.366});
    for(double h:{2.221,2.557}){
        V anchor=at(.057,1.027,h);
        m.box(Console,anchor,{.106,.084,.092});
        for(int k:{-1,1})m.box(Iron,anchor+V{k*.052,.047,0},{.021,.114,.064});
    }
    // Printed diagram and service indicator above the phone.
    m.box(Alloy,at(-.287,1.431,3.012),{.797,.044,.398});
    m.box(Plaster,at(-.287,1.403,3.012),{.753,.019,.361});
    numberPlate(m,at(-.291,1.392,3.124),n,r,"TOKAIDO",.042,CabBlue,Linen,false);
    m.box(Blue,at(-.298,1.388,3.036),{.632,.006,.013});
    for(int i=0;i<9;i++){
        V center=at(-.587+i*.073,1.382,3.036);
        m.tube(CabBlue,center,center+n*.006,.017,8);
        m.tube(Linen,center+n*.006,center+n*.009,.012,8);
        m.box(CabSlate,center-up*.043,{.032,.013,.011});
    }
    m.box(Plaster,at(.417,1.343,3.018),{.498,.219,.317});
    numberPlate(m,at(.417,1.228,3.029),n,r,"NOZOMI",.053,CabTurquoise,Seal);
    return m;
}
}
