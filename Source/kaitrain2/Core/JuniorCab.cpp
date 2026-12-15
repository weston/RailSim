#include "NumberPlate.h"

namespace rail {
namespace {
// Construct in the same local coordinates as the full-size cab. This
// compartment faces backwards on the finished train. Place the eye and
// the moving pieces using the same transform as the static furniture.
constexpr double centre=.793;
constexpr double shelf=.648;
constexpr double panel=-.278;
constexpr double digits=.144,reading=.906;
constexpr double radius=.113;
constexpr double leverage=.084;
constexpr double gripY[]={-.096,.372};
constexpr V face{-1,0,0},right{0,-1,0};

V mounting(const Spec& s){return {-s.nose()+.624,centre,1.27};}
V tailPoint(const Spec& s,V local){
    const V p=mounting(s)+local;
    return {-s.length()-p.x,-p.y*s.halfWidth()/1.65,p.z};
}

void bench(Model& m){
    m.box(Alloy,{-1.184,0,.126},{.357,.787,.252});
    m.box(Iron,{-1.184,0,.027},{.372,.804,.054});
    m.box(Console,{-1.184,0,.267},{.471,1.022,.051});
    upholster(m,LilacWeave,{-1.164,0,.338},{.241,.511,.066},{.035,.035,.036});
    upholster(m,LilacWeave,{-1.387,0,.547},{.058,.498,.259},{.034,.055,.038});
    for(int side:{-1,1}){
        upholster(m,LilacWeave,{-1.18,side*.535,.375},{.251,.037,.236},{.038,.023,.036});
        m.box(Iron,{-1.18,side*.535,.132},{.459,.052,.017});
    }
}

// The cab can be seen through the upper part of the screen. Fold the
// lining in at the corners so it sits inside the taper of the nose.
void enclosure(Model& m,const Spec& s){
    const double wall=mounting(s).x,under=1.11+s.deskAdvance(true);
    m.box(Carpet,{-s.nose()+under*.5,0,1.22},{under,2.71,.10});
    m.box(Carpet,{wall-.812,0,1.229},{1.641,3.042,.082});
    m.box(CabSlate,{wall,0,1.805},{.067,2.94,1.07});
    m.box(Iron,{wall-.046,0,1.349},{.037,2.927,.158});
    m.box(Seal,{wall,0,2.358},{.092,2.942,.039});
    m.box(Plaster,{wall,0,3.275},{.072,2.856,.301});
    m.box(Seal,{wall,0,3.127},{.082,2.83,.055});
    m.box(Linen,{wall-.745,0,3.393},{1.565,2.852,.066});
    m.box(Alloy,{wall-.046,0,3.245},{.028,1.282,.154});
    numberPlate(m,{wall-.064,0,3.245},face,right,"KODAMA  500",.088,Light,Console,true);
    for(double k:{-1.,1.}){
        m.box(Seal,{wall,k*1.371,2.74},{.082,.165,.77});
        m.box(Plaster,{wall-.059,k*1.388,2.74},{.064,.124,.77});
        m.box(Seal,{wall,k*.499,2.742},{.073,.035,.75});
        m.box(Plaster,{wall-.739,k*1.478,2.332},{1.514,.054,2.124});
        m.box(Linen,{wall-.747,k*.877,3.319},{1.534,.355,.094});
        m.box(Light,{wall-.747,k*.884,3.264},{1.532,.121,.021});
        // Cover the transition from the full-width cabin to the narrower recess.
        m.box(Plaster,{wall-1.492,k*1.524,2.247},{.082,.144,1.945});
        m.box(Seal,{wall-.764,k*1.441,1.372},{1.505,.047,.201});
        m.box(Alloy,{wall-.764,k*1.459,2.328},{1.507,.054,.041});
        m.tube(Alloy,{wall-.142,k*1.354,1.502},{wall-.142,k*1.354,2.347},.02,12);
        for(double z:{1.502,2.347})
            m.tube(Silver,{wall-.142,k*1.354,z},{wall-.041,k*1.354,z},.021,12);
    }
    // Brushed access panels and the service number on the right of the desk.
    for(int i=0;i<2;i++){
        const double y=-.285-.619*i;
        m.box(Console,{wall-.037,y,1.861},{.024,.604,.797});
        m.box(Roof,{wall-.052,y,1.861},{.019,.581,.779});
        m.box(Seal,{wall-.066,y-.212,1.872},{.018,.055,.182});
        m.box(Silver,{wall-.082,y-.212,1.872},{.028,.025,.173});
        for(int j=0;j<5;++j)m.box(Iron,{wall-.064,y,1.547+.031*j},{.017,.349,.017});
    }
    numberPlate(m,{wall-.067,-.276,2.136},face,right,"522-7009",.037,Shell,Console);
}

void shell(Model& m){
    for(double k:{-1.,1.}){
        m.box(Plaster,{-.215,k*.578,.311},{.36,.033,.622});
        m.box(CabMist,{-.449,k*.578,.586},{.112,.029,.109});
        m.box(Alloy,{-.396,k*.578,.276},{.021,.034,.512});
    }
    m.box(Roof,{-.083,0,.292},{.056,1.148,.579});
    m.box(Console,{-.115,0,.064},{.028,1.142,.125});
    m.box(Iron,{-.285,0,.545},{.442,1.133,.042});
    upholster(m,CabSlate,{-.305,0,.591},{.239,.56,.058},{.052,.018,.052});
    m.box(CabMist,{-.281,0,.652},{.397,1.117,.012});
    for(int j=0;j<2;j++){
        double y=gripY[j];
        m.box(Silver,{-.427,y,.661},{.154,.116,.006});
        m.box(Seal,{-.428,y,.666},{.132,.024,.007});
        for(int a:{-1,1})for(int b:{-1,1})
            m.tube(Iron,{-.427+.061*a,y+.044*b,.663},{-.427+.061*a,y+.044*b,.667},.004,7);
    }
    m.tube(Silver,{-.419,-.407,shelf},{-.419,-.407,.747},.012,12);
    upholster(m,Rubber,{-.419,-.407,.758},{.029,.029,.031},{.027,.027,.026});
}

// The casing is open in the middle to let the illuminated number
// wheels sit almost flush with the smoked faceplate.
void frame(Model& m){
    m.box(Roof,{-.048,0,.866},{.034,.934,.426});
    auto patch=[&](Surface material,double y0,double y1,double z0,double z1,double depth){
        m.box(material,{panel+depth*.5,(y0+y1)*.5,(z0+z1)*.5},{depth,y1-y0,z1-z0});
    };
    patch(Console,-.447,.447,.656,reading-.031,.216);
    patch(Console,-.447,.447,reading+.031,1.098,.216);
    patch(Console,-.447,digits-.093,reading-.031,reading+.031,.216);
    patch(Console,digits+.093,.447,reading-.031,reading+.031,.216);
    // Quarter-round end returns with a narrow metal edge.
    for(double k:{-1.,1.}){
        patch(Console,k<0?-.557:.447,k<0?-.447:.557,.656,.988,.216);
        auto edge=[&](double a,double x){return V{x,k*(.447+.11*std::sin(a)),.988+.11*std::cos(a)};};
        for(int n=0;n<16;n++){
            double a=n*pi/32.,b=(n+1)*pi/32.;
            m.triangle(Console,{panel,k*.447,.988},edge(a,panel),edge(b,panel));
            m.quad(Roof,edge(a,panel),edge(b,panel),edge(b,-.062),edge(a,-.062));
            m.tube(Alloy,edge(a,panel),edge(b,panel),.005,6);
        }
        m.tube(Alloy,{panel,k*.557,.651},{panel,k*.557,.988},.005,8);
    }
    m.tube(Alloy,{panel,-.448,1.098},{panel,.448,1.098},.005,8);
}

void controls(Model& m){
    auto stud=[&](double y,double z,double r,Surface surface){
        V p{panel,y,z};
        m.tube(Alloy,p,p+face*.009,r+.004,16);
        m.tube(surface,p+face*.009,p+face*.016,r,16);
    };
    for(double y:{.35,.449}){
        stud(y,.825,.032,Shell);
        V p{panel-.018,y,.825};
        for(int n=-5;n<=5;n++){
            V v{0,std::sin(.381*n),std::cos(.381*n)};
            m.tube(Iron,p+v*.023,p+v*.029,.0018,5);
        }
        m.tube(Seal,p,p+V{0,y>.4?.013:-.008,.021},.002,6);
    }
    stud(.403,.993,.036,Yellow);
    for(double y:{.044,.147,.25})stud(y,.727,.014,Light);
    for(double y:{-.408,-.476})stud(y,.761,.023,Blue);
    stud(-.434,.892,.029,Shell);

    auto label=[&](double y,double z,std::string_view text,double height,Surface mat=Shell){
        numberPlate(m,{panel-.003,y,z},face,right,text,height,mat,Console,false);
    };
    m.box(Seal,{panel-.002,-.212,.908},{.006,.295,.227});
    for(int i=0;i<3;++i){
        double y=-.117-.094*i;
        m.box(Alloy,{panel-.006,y,.948},{.008,.084,.055});
        m.box(Linen,{panel-.011,y,.948},{.004,.076,.046});
        constexpr const char* signs[]={"V9","500","8"};
        numberPlate(m,{panel-.006,y,.948},face,right,signs[i],.019,Console,Linen,false);
    }
    label(-.211,.992,"KODAMA",.019);
    label(-.212,.891,"HAKATA",.022,Light);
    m.box(Silver,{panel-.005,-.212,.842},{.009,.247,.005});
    for(int j=0;j<8;j++)stud(-.102-.031*j,.842,.005,j==0?Display:Shell);
    // The central display echoes the rising line of miniature lamps.
    for(int i=0;i<11;i++){
        const auto y=digits+.127-.025*i;
        const auto z=.962+.06*std::min(i/6.,1.);
        stud(y,z,.005,Iron);
    }
    label(digits,.815,"KM/H",.025);
    for(double k:{-1.,1.}){
        for(double a:{-1.,1.})stud(digits+.115*k,reading+.068*a,.003,Alloy);
        m.box(Seal,{panel-.001,digits,reading+k*.034},{.009,.193,.006});
        m.box(Seal,{panel-.001,digits+k*.093,reading},{.009,.006,.071});
    }
    label(-.439,.824,"POWER",.019);
    label(.403,.901,"BRAKE",.019);
}

// Rotate a ten-sided drum behind a mask. Each facet carries one
// illuminated numeral, so any speed is just three small rigid poses.
Model drum(){
    Model m;
    for(int digit=0;digit<10;digit++){
        double a=digit*pi/5.;
        Frame axis{{0,0,0},{std::cos(a),0,-std::sin(a)},{0,1,0},{std::sin(a),0,std::cos(a)}};
        Model side;
        const V at{-radius,0,0};
        const double h=radius*std::tan(pi/10.);
        side.quad(Rubber,at+V{0,.03,-h},at+V{0,-.03,-h},at+V{0,-.03,h},at+V{0,.03,h});
        numberPlate(side,at+V{.005,0,0},face,right,std::to_string(digit),.048,RedLight,Seal,false);
        m.mount(side,axis);
    }
    return m;
}
Frame localPose(const Spec& s,int j,double kmh){
    const double v=std::clamp(kmh,0.,double(s.speedKmh));
    if(j==5){
        const double step=std::round(v/30.);
        return {{panel-.018,digits+.127-.025*step,.962+.01*std::min(6.,step)}};
    }
    V p;
    double angle;
    if(j<2){
        double fraction=2.*v/s.speedKmh-1.;
        angle=.405*(j?std::max(0.,-fraction):-std::max(0.,fraction));
        p={-.429,gripY[j],shelf-leverage};
    }else{
        const int value=int(std::round(v))/(j==2?100:j==3?10:1);
        angle=-(value%10)*pi/5.;
        p={panel+radius+.006,digits+(3-j)*.06,reading};
    }
    return {p,{std::cos(angle),0,-std::sin(angle)},{0,1,0},{std::sin(angle),0,std::cos(angle)}};
}
}

Model juniorPart(int i){
    Model m;
    if(i==5){
        m.tube(RedLight,{},face*.004,.008,14);
        return m;
    }
    if(i>=2)return drum();
    m.tube(Iron,{0,0,0},{0,0,.133},.012,12);
    m.tube(Rubber,{0,0,.127},{-.019,0,.213},.017,12);
    m.tube(Silver,{-.019,0,.195},{-.022,0,.214},.022,16);
    m.tube(Seal,{-.022,0,.214},{-.025,0,.248},.029,16);
    upholster(m,BoilerBlack,{-.023,0,.254},{.034,.076,.026},{.017,.018,.016});
    return m;
}

Frame juniorPose(const Spec& s,int i,double kmh){
    const Frame f=localPose(s,i,kmh);
    auto turn=[](V v){return V{-v.x,-v.y,v.z};};
    return {tailPoint(s,f.origin),turn(f.forward),turn(f.left),turn(f.up)};
}

V juniorEye(const Spec& s){
    return tailPoint(s,{-1.16,0,1.079});
}

void juniorCab(Model& m,const Spec& s,bool animate){
    enclosure(m,s);
    Model desk;
    shell(desk);
    frame(desk);
    controls(desk);
    bench(desk);
    if(!animate)for(int i=0;i<juniorParts;i++)desk.mount(juniorPart(i),localPose(s,i,0.));
    m.mount(desk,{mounting(s)});
}
}
