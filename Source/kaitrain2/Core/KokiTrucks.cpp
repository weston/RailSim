#include "Koki.h"

namespace rail::koki {
namespace {
// The side frames are built in finished (rail) coordinates so that
// brake shoes and axle boxes still line up after sizing the carbody.
void hub(Model& m,V a,int k,double radius,Surface cap){
    const V y{0,double(k),0};
    m.tube(Iron,a-y*.123,a,radius,14);
    m.tube(cap,a,a+y*.027,radius*.866,13);
    m.tube(CabSlate,a+y*.024,a+y*.044,radius*.408,10);
    for(int i=0;i<5;i++){
        V p=a+V{std::cos(i*2*pi/5.)*.65*radius,.026*k,std::sin(i*2*pi/5.)*.65*radius};
        m.tube(Silver,p,p+y*.019,.012,5);
    }
}
}

// FT3A. Each pressed side dips below the bolster and wraps back up
// around the small axle boxes. Leave daylight above both journals.
void freightTruck(Model& m,double x){
    m.box(Iron,{x,0,.489},{.458,2.083,.296});
    m.tube(Iron,{x,0,.427},{x,0,.838},.197,12);
    for(int k:{-1,1}){
        auto p=[&](double dx,double y,double z){return V{x+dx,k*y,z};};
        m.box(CabSlate,p(0,1.015,.267),{1.159,.148,.216});
        for(int j:{-1,1}){
            double a=j*1.05;
            constexpr double d[]={.374,.486,.612,.68,.761,.815,.948,1.171,1.277,1.341,1.404};
            constexpr double lo[]={.165,.175,.197,.239,.531,.594,.646,.646,.591,.502,.309};
            constexpr double hi[]={.383,.409,.521,.672,.746,.761,.774,.762,.736,.684,.548};
            for(int i=0;i<10;i++){
                auto f=[&](int n,double y,bool top){return p(j*d[n],y,top?hi[n]:lo[n]);};
                for(double y:{.955,1.102})m.quad(Alloy,f(i,y,false),f(i+1,y,false),f(i+1,y,true),f(i,y,true));
                for(bool top:{false,true})m.quad(CabSlate,f(i,.955,top),f(i,1.102,top),f(i+1,1.102,top),f(i+1,.955,top));
                m.beam(Zinc,f(i,1.099,true),f(i+1,1.099,true),.026,.027);
            }
            m.box(Alloy,p(1.349*j,1.032,.41),{.114,.141,.361});
            m.box(CabSlate,p(a,1.018,.406),{.287,.219,.237});
            m.box(Iron,p(a,1.028,.539),{.249,.208,.086});
            hub(m,p(a,1.138,.405),k,.112,Zinc);
            for(int sign:{-1,1}){
                for(int b=0;b<4;b++){
                    auto spring=[&](double z){return p(a+sign*(.139+.021*b+.168*(.445-z)),1.061,z);};
                    m.beam(b%2?Alloy:Rubber,spring(.317),spring(.573),.131,.019);
                }
            }
            m.box(CabSlate,p(a,1.093,.267),{.594,.069,.037});
            m.box(Iron,p(j*.609,.757,.327),{.066,.111,.218});
            m.box(CabSlate,p(1.372*j,.681,.621),{.147,.29,.109});
        }
        for(int j=0;j<5;j++){
            double z=.373+j*.055;
            m.tube(j%2?CabSlate:Iron,p(.024,1.012,z),p(.024,1.012,z+.039),.149,11);
        }
        m.tube(Alloy,p(.024,1.014,.649),p(.024,1.014,.758),.191,12);
        m.box(Alloy,p(0,1.129,.605),{.166,.127,.287});
        m.box(CabSlate,p(0,1.069,.773),{.411,.213,.116});
        m.tube(Iron,p(.011,1.141,.499),p(.63*k,1.172,.499),.021,8);
        m.tube(Zinc,p(.169*k,1.149,.499),p(.539*k,1.164,.499),.031,9);
        for(double a:{0.,.615}){
            m.tube(Alloy,p(k*a,1.077,.497),p(k*a,1.193,.497),.068,10);
            m.tube(Iron,p(k*a,1.186,.497),p(k*a,1.214,.497),.031,7);
        }
        m.tube(Iron,p(.625*k,1.146,.561),p(.625*k,1.146,.803),.019,7);
        m.box(Yellow,p(.662*k,1.19,.764),{.126,.025,.028});
    }
}

// FD7E end bogies have a step on the outer face. The sliding FD8
// in the middle has exposed brake pipes and no doorway above.
void driveTruck(Model& m,double x,bool middle){
    m.tube(Iron,{x,0,.411},{x,0,1.238},.287,16);
    m.box(Iron,{x,0,.797},{.605,1.807,.39});
    for(int j:{-1,1}){
        auto p=[&](double a,double b,double z){return V{x+a,j*b,z};};
        m.box(CabSlate,p(0,1.048,.861),{3.752,.164,.251});
        m.box(Iron,p(0,1.126,.849),{3.667,.019,.195});
        m.box(CabSlate,p(0,1.139,.86),{3.623,.015,.167});
        m.box(Iron,p(0,1.042,.708),{1.534,.127,.157});
        m.box(CabSlate,p(0,1.022,.918),{.484,.328,.236});
        for(double z:{1.136,1.193,1.253})
            m.tube(Rubber,p(0,.989,z-.041),p(0,.989,z+.038),.319,16);
        m.tube(Iron,p(0,.989,1.269),p(0,.989,1.33),.337,15);
        m.tube(Zinc,p(0,.989,1.019),p(0,.989,1.108),.231,15);
        m.tube(Zinc,p(-.741,1.226,.669),p(.083,1.21,.669),.031,9);
        m.tube(CabSlate,p(-.656,1.226,.669),p(-.283,1.217,.669),.055,10);
        m.tube(Alloy,p(-.318,1.217,.669),p(.009,1.211,.669),.05,9);
        m.box(CabSlate,p(-.731,1.223,.92),{.115,.13,.649});
        m.box(Iron,p(-.731,1.211,1.173),{.186,.165,.146});
        for(double a:{-.716,.09})m.tube(Iron,p(a,1.159,.669),p(a,1.308,.669),.069,10);
        for(int k:{-1,1}){
            double d=k*1.25;
            m.box(Iron,p(d,1.05,.573),{.287,.219,.295});
            hub(m,p(d,1.166,.56),j,.156,CabSlate);
            m.beam(CabSlate,p(d,1.044,.538),p(.68*k,1.042,.58),.121,.101);
            m.box(CabSlate,p(.716*k,1.039,.635),{.163,.136,.169});
            m.tube(Iron,p(.71*k,1.048,.577),p(.71*k,1.176,.577),.073,9);
            m.tube(Zinc,p(1.49*k,1.153,.511),p(1.49*k,1.153,.878),.025,10);
            m.tube(Iron,p(1.49*k,1.153,.565),p(1.49*k,1.153,.772),.049,10);
            m.box(CabSlate,p(1.49*k,1.136,.863),{.139,.117,.114});
            for(double a:{.491,.904,1.169,1.761})
                m.tube(Zinc,p(k*a,1.122,.87),p(k*a,1.181,.87),.018,6);
            m.box(CabSlate,p(1.875*k,.587,.81),{.143,1.164,.231});
            m.tube(Iron,p(1.854*k,1.152,.69),p(1.854*k,1.152,.943),.081,9);
            m.box(Iron,p(1.841*k,.784,.537),{.095,.152,.247});
            m.box(CabSlate,p(1.864*k,.817,.613),{.143,.224,.074});
        }
        // One traction motor per axle. The reduction casing lies just
        // inside the wheel and alternates sides across the bogie.
        double a=.559*j;
        m.tube(Iron,p(a,.59,.53),p(a,-.579,.53),.246,15);
        m.tube(Zinc,p(a,-.28,.53),p(a,-.235,.53),.259,13);
        m.box(CabSlate,p(a+j*.294,.514,.564),{.811,.166,.373});
        if(!middle){
            m.tube(CabSlate,p(.65,1.239,1.053),p(.65,1.239,1.318),.043,9);
            m.tube(Iron,p(.65,1.239,.928),p(.65,1.239,1.074),.058,10);
            m.tube(Iron,p(.65,1.239,.748),p(.65,1.239,.913),.049,10);
            m.box(CabSlate,p(.65,1.191,.812),{.183,.182,.097});
        }else{
            for(int n=0;n<4;n++)m.tube(Iron,p(.239+n*.056,1.139,.777),p(.239+n*.056,1.139,.987),.024,6);
            m.tube(Iron,p(.32,1.19,1.073),p(1.551,1.19,1.029),.021,7);
            m.tube(Iron,p(.32,1.19,1.073),p(.236,1.19,.921),.021,7);
        }
    }
}
}
