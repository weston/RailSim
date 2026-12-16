#include "Aichi.h"
#include "NumberPlate.h"

namespace rail::aichi {
namespace {
// One crankpin serves the two connecting rods of each V. Keep the
// rods side by side and carry the offset through to the bores.
constexpr double pitch=.289,offset=.039;
constexpr double phase[]={0,2*pi/3,4*pi/3,4*pi/3,2*pi/3,0};
constexpr V shaftAxis={1,0,0};
V axis(int k){return {0,k*.5,std::sqrt(.75)};}
double location(int i){return (i-2.5)*pitch;}
V pin(int i){
    return {location(i),crank*std::cos(phase[i]),crank*std::sin(phase[i])};
}
Frame vertical(V origin,V up){return {origin,shaftAxis,up.cross(shaftAxis),up};}
}
std::array<Frame,25> cycle(double angle){
    std::array<Frame,25> pose;
    pose[0]={engine,shaftAxis,{0,std::cos(angle),std::sin(angle)},{0,-std::sin(angle),std::cos(angle)}};
    for(int i=0;i<6;i++)for(int k:{-1,1}){
        const int j=1+4*i+(k>0?2:0);
        const V p=pose[0].point(pin(i)+shaftAxis*(k*offset));
        const V centre=engine+shaftAxis*(location(i)+k*offset);
        const V d=p-centre,up=axis(k);
        const double s=up.y*d.y+up.z*d.z;
        const double h=s+std::sqrt(rod*rod-crank*crank+s*s);
        V wrist=centre+up*h;
        pose[j]=vertical(p,(wrist-p).unit());
        pose[j+1]=vertical(wrist,up);
    }
    return pose;
}

Model shaft(){
    Model m;
    for(int i=0;i<6;i++){
        V a={location(i),0,0},b=pin(i);
        V d=(b-a).unit(),normal=d.cross(shaftAxis);
        for(double k:{-1.,1.}){
            V p=a+shaftAxis*(k*.106);
            m.tube(CabSlate,p-shaftAxis*.016,p+shaftAxis*.016,.069,14);
            m.tube(Iron,p-shaftAxis*.022+d*.098,p+shaftAxis*.022+d*.098,.049,13);
            m.beam(Iron,p,p+d*.101,.054,.048);
            // Counterweight cheeks face away from the rod journal.
            for(int r=0;r<7;r++){
                auto q=[&](int j){
                    double t=(j-3.5)*.296;
                    return p+(normal*std::sin(t)-d*std::cos(t))*.119;
                };
                for(double x:{-.022,.022}){
                    V n=shaftAxis*x;
                    m.triangle(CabSlate,p+n,q(r)+n,q(r+1)+n);
                }
                m.quad(Alloy,q(r)-shaftAxis*.022,q(r+1)-shaftAxis*.022,q(r+1)+shaftAxis*.022,q(r)+shaftAxis*.022);
            }
        }
        m.tube(Zinc,a-shaftAxis*.179,a-shaftAxis*.123,.058,13);
        m.tube(Bronze,b-shaftAxis*.089,b+shaftAxis*.089,.036,14);
    }
    m.tube(CabSlate,{.798,0,0},{1.111,0,0},.059,15);
    m.tube(Iron,{-1.117,0,0},{-.828,0,0},.058,15);
    m.tube(CabSlate,{-1.126,0,0},{-1.003,0,0},.237,32);
    m.tube(Zinc,{-1.118,0,0},{-1.013,0,0},.248,32);
    for(int j=0;j<24;j++){
        double t=2*pi*j/24.;
        V p={-1.065,.243*std::cos(t),.243*std::sin(t)};
        m.box(Iron,p,{.107,.025,.025});
    }
    m.tube(Iron,{1.029,0,0},{1.091,0,0},.147,22);
    for(int k:{-1,1})m.box(Yellow,{1.063,0,k*.142},{.073,.039,.039});
    return m;
}
Model piston(){
    Model m;
    // Draw the two compression rings, scraper ring, wrist pin and
    // the skirt. All dimensions in metres in the bore frame.
    double r=bore*.5-.0007;
    m.tube(Zinc,{0,0,-.081},{0,0,.112},r,25);
    m.tube(Silver,{0,0,-.067},{0,0,.033},r+.0005,25);
    m.tube(Seal,{0,0,.044},{0,0,.061},r+.0005,25);
    for(double z:{.069,.087,.102})m.tube(CabSlate,{0,0,z},{0,0,z+.006},r+.0005,25);
    m.tube(Bronze,{0,0,.11},{0,0,.116},r-.002,25);
    m.tube(Copper,{0,0,.116},{0,0,.117},r*.646,21);
    m.tube(Seal,{-r,0,0},{r,0,0},.032,11);
    m.tube(CabSlate,{-r-.001,0,0},{r+.001,0,0},.024,11);
    m.tube(Zinc,{-r-.002,0,0},{r+.002,0,0},.018,11);
    return m;
}
Model link(){
    Model m;
    m.tube(Copper,{-.031,0,0},{.031,0,0},.064,16);
    m.tube(Bronze,{-.034,0,0},{.034,0,0},.059,16);
    m.tube(Zinc,{-.035,0,0},{.035,0,0},.037,16);
    m.box(Bronze,{0,0,rod*.5},{.052,.042,rod-.066});
    m.box(Copper,{0,0,.191},{.055,.027,.227});
    for(double k:{-1.,1.}){
        m.box(Bronze,{0,k*.025,rod*.51},{.055,.014,rod-.071});
        m.box(Bronze,{0,k*.056,.002},{.052,.027,.033});
        m.tube(CabSlate,{0,k*.055,-.024},{0,k*.055,.048},.011,7);
    }
    m.tube(Bronze,{-.029,0,rod},{.029,0,rod},.039,12);
    return m;
}

Model block(){
    Model m;
    auto point=[](double x,double y,double z){return engine+V{x,y,z};};
    // Work lights run under the edge of the hood, clear of the
    // open bank. The bar stays behind the louvres when closed.
    for(double k:{-1.,1.}){
        m.box(CabSlate,point(0,.696*k,.878),{2.539,.121,.083});
        m.box(Light,point(0,.696*k,.831),{2.342,.057,.018});
        for(int j:{-1,1})m.box(Body,point(j*1.167,.696*k,.829),{.063,.067,.025});
    }
    // Cut through the crankcase below the weights. On the upper deck
    // leave the far half of each sleeve to silhouette the rings.
    m.box(CabGreen,point(0,0,-.314),{2.139,.663,.229});
    m.box(Iron,point(0,0,-.228),{2.27,.74,.065});
    m.box(CabGreen,point(0,0,-.187),{2.156,.706,.045});
    for(double side:{-1.,1.}){
        m.box(CabSlate,point(0,.412*side,-.368),{2.588,.133,.128});
        m.box(CabGreen,point(0,.344*side,-.298),{2.061,.048,.138});
        for(int i=-4;i<=4;i++)
            m.tube(Zinc,point(.231*i,.337*side,-.296),point(.231*i,.389*side,-.296),.023,6);
        m.box(CabGreen,point(0,.34*side,.581),{1.912,.297,.089});
        m.box(CabSlate,point(0,.341*side,.537),{1.911,.287,.035});
        m.tube(CabGreen,point(-1.041,.209*side,.64),point(.945,.209*side,.64),.057,13);
        m.tube(Copper,point(-.91,.512*side,.634),point(1.129,.512*side,.634),.026,10);
        m.tube(Iron,point(-.963,.114*side,.678),point(1.047,.114*side,.678),.097,15);
        for(double x:{-1.171,.923}){
            m.box(CabGreen,point(x,.34*side,.234),{.093,.301,.42});
            m.box(CabGreen,point(x,.222*side,.478),{.114,.457,.216});
            m.box(Iron,point(x,.216*side,-.088),{.149,.179,.193});
            m.box(CabSlate,point(x,.386*side,.089),{.177,.106,.17});
            m.tube(Zinc,point(x,.438*side,.095),point(x,.456*side,.095),.047,6);
        }
    }
    for(int i=-3;i<=3;i++){
        V a=point(i*pitch,0,0);
        m.tube(CabGreen,a-V{.028,0,0},a+V{.028,0,0},.09,13);
        m.box(CabGreen,a+V{0,0,-.104},{.063,.183,.168});
        m.box(CabSlate,a+V{0,0,-.163},{.099,.427,.066});
    }
    for(int i=0;i<6;i++)for(int k:{-1,1}){
        const double x=location(i)+k*offset;
        auto top=[&](double y,double z,double dx=0.){return point(x+dx,k*y,z);};
        auto frame=vertical(point(x,0,0),axis(k));
        auto p=[&](int j,double h,double r){
            double a=k*j*pi/16.;
            return frame.point({r*std::cos(a),-r*std::sin(a),h});
        };
        for(int j=0;j<16;j++){
            // Uncut back of the bore and the brass section line.
            for(double r:{.091,.116}){
                m.quad(r<.1?CabSlate:CabGreen,p(j,.168,r),p(j+1,.168,r),p(j+1,.604,r),p(j,.604,r));
                if(r>.1)for(double h:{.197,.312,.513})m.quad(Iron,p(j,h,.119),p(j+1,h,.119),p(j+1,h+.019,.119),p(j,h+.019,.119));
            }
            for(double h:{.168,.604})m.quad(Bronze,p(j,h,.09),p(j+1,h,.09),p(j+1,h,.116),p(j,h,.116));
        }
        for(int j:{0,16}){
            m.quad(Bronze,p(j,.168,.091),p(j,.604,.091),p(j,.604,.117),p(j,.168,.117));
        }
        auto head=top(.347,.648);
        upholster(m,CabGreen,head,{.132,.148,.077},{.033,.041,.054});
        m.box(CabSlate,top(.355,.707),{.137,.176,.039});
        m.tube(CabGreen,top(.35,.718),top(.35,.757),.054,10);
        m.tube(Alloy,top(.35,.749),top(.35,.771),.049,10);
        for(double sign:{-1.,1.}){
            V a=top(.489,.684,.081*sign);
            m.tube(Body,a,a+V{0,k*.02,0},.014,6);
            m.tube(Seal,top(.359,.553,.039*sign),top(.359,.524,.039*sign),.017,7);
        }
        m.tube(Copper,top(.515,.635),top(.532,.732),.012,7);
        m.tube(Bronze,top(.532,.732),top(.382,.751),.013,7);
        m.box(CabSlate,top(.548,.647),{.103,.028,.063});
        m.tube(Iron,top(.514,.627),top(.552,.627),.026,7);
    }
    for(int k:{-1,1}){
        auto p=[&](double x,double y,double h){return point(x,k*y,h);};
        for(double d:{1.077,1.308}){
            m.tube(CabSlate,p(d,.278,-.133),p(d,.278,.019),.104,12);
            m.tube(CabBlue,p(d,.278,.011),p(d,.278,.386),.111,15);
            m.tube(Shell,p(d,.278,.225),p(d,.278,.306),.114,15);
            m.tube(Iron,p(d,.278,.382),p(d,.278,.429),.115,13);
            m.tube(Copper,p(d,.273,.426),p(d,.273,.541),.021,8);
        }
        m.tube(CabSlate,p(.831,.28,.527),p(1.338,.28,.527),.041,9);
        m.tube(Iron,p(-1.225,.471,-.013),p(-1.234,.471,.522),.085,12);
        m.tube(Zinc,p(-1.226,.471,.483),p(-1.227,.471,.548),.096,11);
        m.tube(Iron,p(-1.222,.473,.501),p(-.941,.328,.634),.079,12);
        V a=p(-1.226,.503,.303);
        m.box(CabSlate,a,{.417,.162,.236});
        numberPlate(m,p(-1.226,.591,.307),{0,double(k),0},{-double(k),0,0},"V12",.094,Shell,CabSlate,false);
    }
    return m;
}

Model fanBlades(){
    Model m;
    m.tube(Iron,{0,0,-.066},{0,0,.023},.188,17);
    m.tube(Alloy,{0,0,.016},{0,0,.041},.144,16);
    for(int i=0;i<8;i++){
        double a=i*pi/4.;
        auto at=[&](double r,double t,double z){return V{r*std::cos(a+t),r*std::sin(a+t),z};};
        for(int j=0;j<7;j++){
            auto corner=[&](double k,int n){
                double t=n/7.;
                return at(.132+.492*t,.151*t+k*(.304-.119*t),k*(.029+.019*t));
            };
            m.quad(Zinc,corner(-1,j),corner(1,j),corner(1,j+1),corner(-1,j+1));
        }
        m.tube(Seal,at(.11,0,.031),at(.11,0,.054),.019,6);
    }
    return m;
}
}
