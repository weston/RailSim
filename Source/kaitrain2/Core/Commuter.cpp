#include "CabDetail.h"
#include "NumberPlate.h"
#include <algorithm>

namespace rail {
namespace {
// Faceted steel stampings with a closed return at the back. The front
// face sits in the YZ plane, raked further aft toward the shoulders.
template<size_t N>
void plate(Model& m,Surface surface,const V (&p)[N],double depth){
    V d{-depth,0,0};
    for(size_t i=0;i<N;i++){
        size_t j=(i+1)%N;
        m.quad(surface,p[i],p[i]+d,p[j]+d,p[j]);
        if(i>0 && j>0){
            m.triangle(surface,p[0],p[i],p[j]);
            m.triangle(surface,p[0]+d,p[j]+d,p[i]+d);
        }
    }
}
void fastener(Model& m,V p,double radius=.013) {
    m.tube(Iron,p-V{.003,0,0},p+V{.005,0,0},radius*1.33,8);
    m.tube(Alloy,p+V{.004,0,0},p+V{.013,0,0},radius,6);
}
}

// Centre coupler with a cast socket, guide horn, air connectors and draft
// gear. Keep the open spaces between the snow guard and coupler see-through.
void drawgear(Model& m,const Spec& s) {
    const bool emu=s.suburban();
    const bool heavy=s.locomotive();
    m.box(Shadow,{-.507,0,.801},{.392,1.72,.396});
    m.box(Iron,{-.179,0,.767},{.735,.286,.208});
    m.tube(Alloy,{-.234,0,.755},{.129,0,.755},.136,12);
    for(double x:{-.22,-.128,.025})m.tube(Iron,{x,0,.755},{x+.021,0,.755},.154,12);
    m.box(Rubber,{-.107,0,.571},{.132,.433,.06});
    for(int k:{-1,1}){
        const double side=k;
        m.box(Iron,{-.092,.233*side,.747},{.073,.054,.418});
        m.box(Alloy,{-.074,.244*side,.584},{.111,.07,.069});
        m.box(Shadow,{-.367,.719*side,.73},{.374,.305,.46});
        m.box(Iron,{-.177,.679*side,.798},{.06,.217,.244});
        m.tube(Shadow,{-.148,.686*side,.787},{-.106,.686*side,.787},.075,12);
        m.tube(Alloy,{-.11,.686*side,.787},{-.092,.686*side,.787},.068,12);
        m.tube(Rubber,{-.091,.686*side,.787},{-.078,.686*side,.787},.052,12);
        // A flexible jumper loop falls back under the cross member.
        auto hose=[&](int i){
            double t=i/11.;
            return V{-.09+.19*std::sin(pi*t)-.21*t,side*(.682-.282*t),.787-.356*std::sin(pi*t)-.097*t};
        };
        for(int i=0;i<11;i++)m.tube(Rubber,hose(i),hose(i+1),.023,6);
        for(int i:{1,8})m.tube(Alloy,hose(i),hose(i+1),.029,7);
        m.tube(Iron,{-.083,side*.532,.935},{-.04,side*.532,.71},.025,7);
    }
    const V casting[]={{.285,-.231,.882},{.285,-.177,.924},{.285,.124,.924},
        {.285,.225,.853},{.285,.225,.665},{.285,.171,.619},{.285,-.204,.619},{.285,-.231,.654}};
    plate(m,Iron,casting,.171);
    if(heavy){
        const V jaw[]={{.466,.09,.895},{.439,.165,.858},{.426,.16,.654},{.456,.066,.631},
            {.469,-.106,.652},{.467,-.153,.748},{.459,-.119,.887}};
        plate(m,Alloy,jaw,.169);
        m.box(Shadow,{.467,.049,.777},{.032,.19,.126});
        m.tube(Iron,{.359,-.135,.593},{.359,-.135,.953},.043,10);
    }else{
        m.box(Alloy,{.294,0,.766},{.026,.383,.252});
        for(int k:{-1,1}){
            V p{.308,.115*k,.775};
            m.tube(Iron,p,p+V{.024,0,0},.072,12);
            m.tube(Shadow,p+V{.024,0,0},p+V{.028,0,0},.054,12);
            fastener(m,{.293,.172*k,.88},.016);
            fastener(m,{.293,.177*k,.643});
        }
        const V tongue[]={{.453,-.057,.803},{.453,-.022,.846},{.453,.038,.807},
            {.453,.038,.719},{.453,-.013,.684},{.453,-.057,.718}};
        plate(m,Iron,tongue,.154);
        m.box(Shadow,{.263,0,.562},{.294,.353,.096});
        m.box(Alloy,{.419,0,.568},{.025,.337,.077});
        for(int i=-3;i<=3;i++)
            m.tube(Iron,{.425,.041*i,.568},{.44,.041*i,.568},.014,7);
    }
    if(!emu || s.osakaLoop())return;
    if(s.series==Series::E235)m.box(Rubber,{.012,0,.347},{.088,1.09,.178});
    // A shallow, bolted step directly under the coupling housing.
    m.box(Shadow,{-.142,0,.325},{.298,1.583,.115});
    m.box(Iron,{.016,0,.322},{.057,1.605,.127});
    for(double y:{-.642,-.26,.26,.642})fastener(m,{.043,y,.32});
    for(int k:{-1,1}){
        double side=k;
        m.beam(Iron,{-.429,side*.946,.961},{-.221,side*.89,.372},.157,.115);
        if(s.bodySeries()==Series::E233){
            const V guard[]={{.085,side*.447,.735},{.049,side*.889,.756},
                {-.029,side*1.46,.708},{-.214,side*1.603,.643},{-.219,side*1.59,.402},
                {-.038,side*1.492,.32},{.038,side*.833,.278}};
            plate(m,Shell,guard,.236);
            if(s.series==Series::Chuo){
                // T1's asymmetric access slots and the rolled edge below
                // the two wings of the obstacle deflector.
                if(side<0)for(double z:{.558,.632}){
                    m.beam(Seal,{.045,side*1.036,z},{.009,side*1.331,z},.014,.038);
                    m.beam(Alloy,{.047,side*1.035,z-.019},{.013,side*1.334,z-.019},.013,.009);
                }
                m.beam(Silver,{.092,side*.458,.733},{.044,side*.837,.281},.033,.024);
                m.beam(Plaster,{-.041,side*1.478,.313},{.042,side*.836,.272},.18,.026);
            }else for(int i=0;i<2;i++){
                double z=.577+.076*i;
                m.beam(Iron,{.005,side*1.261,z},{-.017,side*1.424,z},.021,.029);
            }
            fastener(m,{.065,side*.655,.69});
            m.beam(Zinc,{-.042,side*1.489,.324},{.04,side*.833,.279},.024,.026);
        }else{
            const V guard[]={{.009,side*.481,.628},{-.009,side*1.362,.627},
                {-.17,side*1.549,.611},{-.189,side*1.537,.349},{-.031,side*1.35,.285},
                {.033,side*.719,.281},{.038,side*.368,.435}};
            plate(m,Iron,guard,.251);
            m.beam(Seal,{.051,side*.371,.399},{.012,side*1.329,.382},.032,.171);
        }
    }
}

namespace {
double blend(double v){v=std::clamp(v,0.,1.);return v*v*(3-2*v);}
struct Mask {
    bool loop;
    double rake(double z)const{
        return (loop?.054:.268)*blend((z-1.64)/2.214)+.047*blend((1.34-z)/.397);
    }
    V point(double y,double z,double height=0.)const{
        double edge=loop?1.484:1.383;
        double radius=1.65-edge;
        double t=std::max(0.,(std::abs(y)-edge)/radius);
        double corner=radius*(1.-std::sqrt(std::max(0.,1.-t*t)));
        double bow=(loop?.014:.039)*y*y;
        double lip=loop?.046*blend((1.535-std::abs(y))/.115)*blend((z-1.065)/.30):0.;
        return V{-corner-bow-rake(z)-lip+height,y,z};
    }
    V normal(double y,double z)const{
        if(std::abs(y)>1.64999)return {0.,y>0?1.:-1.,0.};
        return (point(y+.00001,z)-point(y-.00001,z)).cross(point(y,z+.001)-point(y,z-.001)).unit();
    }
    double crown(double y)const{
        return 3.45+.36*std::sqrt(std::max(0.,1.-std::pow(y/1.65,6)));
    }
    void strip(Model& m,Surface s,double a,double b,double base,double top,double depth)const {
        m.smooth(s,point(a,base,depth),point(b,base,depth),point(b,top,depth),point(a,top,depth),
                 normal(a,base),normal(b,base),normal(b,top),normal(a,top));
    }
};

void lamps(Model& m,const Mask& mask,int side,bool rear,bool rapid){
    double y=side*(mask.loop?1.057:1.095),z=mask.loop?3.514:3.536;
    const int count=mask.loop || rapid?1:2;
    for(int i=0;i<count;i++){
        double mid=y+(i-.5*(count-1))*side*.182;
        double width=mask.loop?.161:rapid?.145:.136, height=mask.loop?.138:rapid?.146:.167;
        m.lamps.push_back({mask.point(mid,z,.018),width*.47,mask.normal(mid,z)});
        auto ring=[&](int j,double scale,double depth){
            double t=j*pi/12;
            auto sidewall=[&](double a){return std::copysign(std::pow(std::abs(a),mask.loop?.38:rapid?1.:.76),a);};
            return mask.point(mid+sidewall(std::cos(t))*scale*width*.5,
                    z+sidewall(std::sin(t))*scale*height*.5,depth);
        };
        for(int j=0;j<24;j++){
            auto border=[&](Surface s,double outer,double a,double inner,double b){
                m.quad(s,ring(j,inner,b),ring(j,outer,a),ring(j+1,outer,a),ring(j+1,inner,b));
            };
            border(Rubber,1.29,-.003,1.16,.023);
            border(Alloy,1.16,.023,1.03,.024);
            border(Iron,1.03,.024,.94,.013);
            m.triangle(rear?RedLight:Light,ring(j,0.,.018),ring(j,.94,.013),ring(j+1,.94,.013));
        }
        if(rapid){
            m.beam(Alloy,mask.point(mid-.069,z,.023),mask.point(mid+.069,z,.023),.008,.006);
            m.beam(Alloy,mask.point(mid,z-.069,.023),mask.point(mid,z+.069,.023),.008,.006);
            // Recessed side reflector beside the round insert.
            double at=mid+side*.131;
            mask.strip(m,Iron,at-.024,at+.024,z-.072,z+.072,.008);
            for(int r=-2;r<=2;r++)
                mask.strip(m,rear?Carmine:Seal,at-.016,at+.016,z+.025*r-.009,z+.025*r+.009,.012);
        }else if(mask.loop){
            for(int row:{-1,0,1})
                m.beam(Silver,mask.point(mid-.076,z+row*.037,.024),mask.point(mid+.076,z+row*.037,.024),.008,.008);
            m.beam(Silver,mask.point(mid,z-.071,.024),mask.point(mid,z+.071,.024),.006,.007);
        }
    }
}

// Recessed green perimeter on the E235 and broad white cheek on the E233.
// A continuous rolled rim at the two corners closes the mask into the cab.
void surround(Model& m,const Mask& mask,int side){
    const bool loop=mask.loop;
    const double bend=loop?.247:.147, edge=loop?1.484:1.383, bottom=loop?1.219:1.136;
    const double top=loop?3.746:3.755;
    auto band=[&](int n,double h,double x){
        double radius=bend+h,y=edge+h,z;
        if(n==0){ y=0;z=bottom-h; }
        else if(n<=10){ double a=(n-1)*pi/18; y=edge-bend+radius*std::sin(a);z=bottom+bend-radius*std::cos(a); }
        else if(n<20)z=bottom+bend+(top-bottom-2*bend)*(n-10)/10;
        else if(n<=29){ double a=(n-20)*pi/18;y=edge-bend+radius*std::cos(a);z=top-bend+radius*std::sin(a); }
        else{ y=0;z=top+h; }
        return mask.point(side*y,z,x);
    };
    for(int n=loop?0:10;n<(loop?30:29);n++){
        auto trim=[&](Surface s,double from,double x,double to,double u){
            m.quad(s,band(n,from,x),band(n+1,from,x),band(n+1,to,u),band(n,to,u));
        };
        if(loop){
            trim(Paint,-.043,-.003,-.018,.042);
            trim(Paint,-.018,.042,.019,.054);
            trim(Paint,.019,.054,.052,.002);
        }else{
            trim(Rubber,-.023,.007,0,.018);
            trim(Shell,0,.018,.034,.041);
            trim(Shell,.034,.041,.096,-.005);
        }
    }
}

}

V suburbanPoint(Series id,double y,double z,double depth){
    return Mask{id==Series::E235}.point(y,z,depth);
}
void crewDoor(Model& m,const Spec& spec,int side,V(*edgeAt)(Series,double,double,double)){
    const double length=spec.nose();
    const auto id=spec.bodySeries();
    const bool steel=id==Series::JR205;
    const bool painted=id==Series::JNR103 || id==Series::JNR201 || id==Series::Ginza || id==Series::KiHa40;
    auto point=[&](double y,double z){return edgeAt(id,y,z,0.);};
    // Short fixed side light, pillar, recessed crew door and quarter light.
    const double y=1.65*side;
    const double a=-length+(spec.jnrLocal()?.595:spec.ginzaSet()?.336:.08),b=a+.86,c=b+.086;
    auto band=[&](double bottom,double top,Surface mat,Surface corner){
        const V p=point(y,bottom),q=point(y,top);
        auto plane=[&](Surface s,double x1,double x2){m.quad(s,{x1,y,bottom},{x2,y,bottom},{x2,y,top},{x1,y,top});};
        plane(mat,-length,a);
        bool glass=bottom>=2.185&&top<=3.205;
        plane(glass?Seal:mat,a,a+.116);
        plane(glass?Glazing:mat,a+.116,b-.116);
        plane(glass?Seal:mat,b-.116,b);
        plane(mat,b,c);
        m.quad(glass?Glazing:mat,{c,y,bottom},p-V{.104,0,0},q-V{.104,0,0},{c,y,top});
        m.quad(corner,p-V{.104,0,0},p,q,q-V{.104,0,0});
    };
    const double z[]={.938,1.28,1.38,1.54,1.566,1.599,1.775,1.84,1.95,2.038,2.105,2.185,3.205,3.263,3.45};
    for(int i=0;i<14;i++){
        const double low=z[i];
        Surface mat=painted?Paint:low<1.28?Alloy:Body;
        if(id==Series::E233 && low>=1.38 && low<1.775)mat=low<1.566?Stripe:Paint;
        if(steel && low>=1.54 && low<1.84)mat=low<1.599 && !spec.yate25()?Stripe:Paint;
        if(id==Series::Ginza && low==1.95 && !spec.ginzaRetro())mat=Stripe;
        if(!spec.jnrLocal() && !spec.ginzaSet() && (low==2.105||low==3.205))mat=Seal;
        Surface corner=id==Series::E235?Paint:id==Series::E233?Shell:
            id==Series::Osaka && low>=2.105 && low<3.263?Seal:mat;
        if(spec.series==Series::Chuo && low>=1.38 && low<1.775)corner=Paint;
        band(low,z[i+1],mat,corner);
    }
    double out=y+side*.012;
    for(double x:{a,b}){
        m.box(Seal,{x,out,2.299},{.022,.021,2.058});
        m.box(Silver,{x-.012,out+side*.008,2.3},{.011,.022,2.029});
        m.box(Iron,{x,out,1.16},{.061,.135,.211});
    }
    for(double z:{1.28,3.323})m.box(Seal,{a+.43,out,z},{.877,.022,.018});
    m.box(Rubber,{a+.133,out,1.882},{.129,.031,.213});
    m.box(Alloy,{a+.133,out+side*.022,1.882},{.079,.016,.177});
    m.tube(Silver,{a+.117,out+side*.04,1.804},{a+.117,out+side*.04,1.966},.014,8);
    for(double z:{1.49,2.074,3.084})m.box(Alloy,{b,out+side*.017,z},{.033,.035,.101});
    m.box(Iron,{a+.43,y+side*.022,1.061},{.947,.142,.068});
    m.box(Alloy,{a+.43,y+side*.007,1.19},{.923,.102,.039});
    m.box(Rubber,{a+.473,out,3.408},{1.097,.045,.027});
    m.box(Silver,{a+.473,out,3.438},{1.114,.07,.021});
    m.box(Seal,{c,y,2.692},{.057,.06,1.168});
    m.box(Alloy,{c+.017,out+side*.018,2.69},{.019,.029,1.149});
    for(double z:{2.136,3.242}){
        const V edge=point(y,z)-V{.117,0,0};
        m.beam(Rubber,{c,out,z},{edge.x,out,z},.021,.027);
    }
}

namespace {
// The Yamanote fascia fades from green to black in a printed dot pattern.
// Use a single layer of quads in the paint and seal batches, each tile
// following the curvature of the mask, including the darker lower row.
void screenPrint(Model& m,const Mask& mask){
    constexpr double pitch=.064;
    for(int row=0;row<12;row++)for(int column=-21;column<=21;column++){
        const double half=.0357-.00289*row;
        const double z=1.51+row*.037,y=(column+(row%2)*.5)*pitch;
        auto dot=[&](double dy,double dz){return mask.point(y+dy*half,z+dz*half,.004);};
        m.quad(Paint,dot(0,-1),dot(1,0),dot(0,1),dot(-1,0));
    }
}
}

void commuterFront(Model& m,const Spec& s,bool rear){
    const bool loop=s.series==Series::E235;
    const Mask mask{loop};
    const double length=s.nose();
    const double levels[]={.938,1.078,1.209,1.28,1.38,1.492,1.566,1.775,1.938,
                           2.072,2.121,2.46,2.897,3.319,3.365,3.45};
    const double edge=loop?1.484:1.383;
    auto lateral=[&](int i){
        return i<=28?edge*i/28:edge+(1.65-edge)*std::sin(pi*(i-28)/20.);
    };
    for(int side:{-1,1}){
        for(int i=0;i<38;i++){
            double a=lateral(i)*side,b=lateral(i+1)*side;
            // Keep face winding in step with the outward normal on both
            // halves. The renderer flips normals on back-facing triangles.
            if(a>b)std::swap(a,b);
            const bool cheek=i>=28;
            for(int j=0;j<15;j++){
                double base=levels[j],top=levels[j+1];
                Surface skin;
                if(cheek)skin=loop?Paint:base<1.28?Alloy:Shell;
                else if(base>=2.121 && top<=3.319)skin=Glazing;
                else if(loop)skin=base<1.492?Paint:Seal;
                else skin=base<1.28?Alloy:base<1.38?Iron:base<1.566?Stripe:base<1.775?Paint:Seal;
                if(s.series==Series::Chuo && base>=1.38 && top<=1.775)skin=cheek?Paint:Shell;
                mask.strip(m,skin,a,b,base,top,0.);
            }
            for(double z:{2.088,3.339})if(!cheek)mask.strip(m,Rubber,a,b,z,z+.012,.009);
            // The lip below the windscreen wraps smoothly into the shoulders.
            if(!cheek){
                double z=loop?1.301:1.135;
                m.quad(loop?Paint:Silver,mask.point(a,z,.004),mask.point(b,z,.004),
                       mask.point(b,z+.027,.061),mask.point(a,z+.027,.061));
                m.quad(loop?Paint:Alloy,mask.point(a,z+.027,.061),mask.point(b,z+.027,.061),
                       mask.point(b,z+.053,.003),mask.point(a,z+.053,.003));
                mask.strip(m,loop?Iron:Zinc,a,b,z-.014,z,.005);
            }
            double za=mask.crown(a),zb=mask.crown(b);
            V u=mask.point(a,za),v=mask.point(b,zb);
            m.smooth(cheek?(loop?Paint:Shell):Seal,mask.point(a,3.45),mask.point(b,3.45),v,u,
                     mask.normal(a,3.45),mask.normal(b,3.45),mask.normal(b,zb),mask.normal(a,za));
            auto roof=[](double y,double z){return V{0.,(1.08/1.65)*std::pow(y/1.65,5),(z-3.45)/.36}.unit();};
            m.smooth(Body,u,v,{-length,b,zb},{-length,a,za},roof(a,za),roof(b,zb),roof(b,zb),roof(a,za));
            m.quad(Iron,mask.point(b,.938),mask.point(a,.938),{-length,a,.938},{-length,b,.938});
        }
        surround(m,mask,side);
        lamps(m,mask,side,rear,s.series==Series::Chuo);
        crewDoor(m,s,side,suburbanPoint);
        if(!loop)for(double y:{.454,.722,1.235})fastener(m,mask.point(side*y,1.034,.002));
        V p{-length+.351,side*1.223,3.757};
        m.box(Rubber,p,{.21,.136,.058});
        m.tube(Alloy,p,p+V{0,0,.108},.042,10);
        m.tube(Iron,p+V{0,0,.108},p+V{0,0,.281},.027,10);
    }
    if(loop)screenPrint(m,mask);
    if(yamanote(s)){
        const auto normal=mask.normal(-1.356,1.978);
        numberPlate(m,mask.point(-1.356,1.978,.008),normal,{-normal.y,normal.x,0},
                    "47",.064,Shell,Seal,false);
    }
    if(shonan(s) || s.series==Series::Chuo){
        const auto normal=mask.normal(.985,1.987);
        numberPlate(m,mask.point(.985,1.987,.017),normal,{-normal.y,normal.x,0},
                    s.series==Series::Chuo?"T1":"E-01",.074,Shell,Seal,false);
    }
    drawgear(m,s);
    double x=loop?-.093:-.247;
    m.box(Rubber,{x-.009,0,3.543},{.069,1.651,.302});
    destination(m,loop?"YAMANOTE":s.series==Series::E233?"SHONAN":"CHUO",x,3.543,.031);
}
}
