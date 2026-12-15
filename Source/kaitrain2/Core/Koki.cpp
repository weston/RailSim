#include "Koki.h"
#include "Parcels.h"
#include "NumberPlate.h"

namespace rail::koki {
namespace {
// Headstocks, corner steps and a yellow handwheel on the brake platform.
// Two retroreflectors clip to the handrail only at the end of the train.
void brakeStand(Model& m,bool tail){
    for(int k:{-1,1}){
        auto p=[&](double d,double y,double z){return V{-d,y*k,z};};
        V a=p(19.543,1.177,1.883);
        m.tube(Zinc,p(19.543,1.177,.764),a,.023,8);
        V b=a;
        for(int i=1;i<=6;i++){
            double v=pi*i/12;
            V c=p(19.543,1.077+.1*std::cos(v),1.883+.1*std::sin(v));
            m.tube(Yellow,b,c,.024,7);
            b=c;
        }
        m.tube(Yellow,b,p(19.543,0.,1.983),.024,8);
        m.tube(Yellow,p(19.543,1.177,1.268),a,.024,8);
        for(double y:{.303,.863}){
            m.tube(Zinc,p(19.543,y,.984),p(19.543,y,1.988),.022,7);
            m.box(Yellow,p(19.543,y,1.624),{.052,.05,.571});
        }
        for(double d:{19.112,19.543})m.tube(Zinc,p(d,1.169,.309),p(d,1.169,.948),.021,7);
        for(double z:{.336,.593,.968}){
            m.box(Zinc,p(19.316,1.208,z),{.551,.198,.042});
            m.box(Yellow,p(19.316,1.31,z),{.551,.012,.033});
            for(int n=-3;n<=3;n++)m.box(Iron,p(19.316+n*.065,1.215,z+.022),{.015,.125,.005});
        }
        if(tail){
            m.box(Iron,p(19.582,.881,1.348),{.075,.087,.649});
            m.box(Silver,p(19.629,.881,1.433),{.034,.109,.044});
            m.tube(Seal,p(19.602,.881,1.196),p(19.698,.881,1.196),.218,23);
            m.tube(Silver,p(19.688,.881,1.196),p(19.713,.881,1.196),.207,23);
            m.tube(Beacon,p(19.711,.881,1.196),p(19.725,.881,1.196),.189,23);
        }
    }
    m.box(Iron,{-19.511,-.489,1.489},{.165,.199,.278});
    m.box(Zinc,{-19.428,-.489,1.498},{.057,.174,.188});
    m.tube(Iron,{-19.531,-.489,1.491},{-19.298,-.489,1.491},.036,8);
    auto rim=[](double a){return V{-19.346,-.489+.224*std::cos(a),1.491+.224*std::sin(a)};};
    for(int i=0;i<25;i++){
        V b=rim(2*pi*i/25.);
        m.tube(Yellow,b,rim(2*pi*(i+1)/25.),.016,7);
        if(i%5==0)m.tube(Yellow,b,{-19.346,-.489,1.491},.013,6);
    }
    m.tube(Yellow,rim(0),rim(0)+V{.091,0,0},.021,8);
    m.tube(CabSlate,{-19.424,-.511,.493},{-19.425,-.511,1.38},.023,7);
    m.box(Silver,{-19.271,0,.962},{.637,2.339,.069});
    for(int i=0;i<8;i++)m.box(Iron,{-19.014-.059*i,0,.998},{.019,2.27,.004});
}
void sill(Model& m,int k,bool pair){
    auto p=[&](double d,double z,double y=1.156){return V{-d,k*y,z};};
    // The shallow end above each bogie tapers down to a deep I beam.
    const double d[]={0,4.353,6.979,12.621,15.247,body};
    const double h[]={.834,.834,.349,.349,.834,.834};
    for(int i=0;i<5;i++){
        auto a=p(d[i],h[i]),b=p(d[i+1],h[i+1]);
        for(double y:{1.141,1.161}){
            m.quad(Alloy,p(d[i],h[i],y),p(d[i+1],h[i+1],y),p(d[i+1],.958,y),p(d[i],.958,y));
        }
        m.beam(CabSlate,a,b,.112,.044);
    }
    m.box(Zinc,p(9.8,.954),{body,.163,.061});
    m.box(Zinc,p(9.8,.991),{body,.111,.018});
    for(double end:{0.,body}){
        double sign=end?-1.:1.;
        m.box(Iron,p(end+.158*sign,.823,.853),{.296,.689,.278});
        for(double y:{.367,.788,1.073})
            m.tube(Alloy,p(end+.087*sign,.815,y),p(end-.009*sign,.815,y),.027,6);
        m.tube(Iron,p(end+.073*sign,.718,.724),p(end-.117*sign,.718,.724),.051,7);
        m.tube(Rubber,p(end-.117*sign,.718,.724),p(end-.223*sign,.407,.623),.029,7);
        m.tube(Rubber,p(end-.223*sign,.407,.623),p(end-.336*sign,.352,.517),.029,7);
    }
    for(double a:{3.567,5.369,7.236,12.091,14.982})
        m.box(Iron,p(a,.896),{.113,.103,.128});
    m.box(Shell,p(9.104,.589,1.169),{.286,.018,.113});
    m.box(CabSlate,p(9.124,.574,1.181),{.197,.011,.073});
    for(double x:{8.912,11.251})m.box(Zinc,p(x,.684,1.175),{.025,.036,.377});
    m.box(Iron,p(10.006,.534,1.167),{.417,.023,.146});
    m.box(Shadow,p(10.006,.534,1.181),{.361,.02,.121});
    m.box(Iron,p(11.081,.542,1.183),{.207,.036,.168});
    m.box(CabSlate,p(11.081,.542,1.202),{.167,.006,.135});
    for(int i=0;i<(pair?2:5);i++){
        for(double j:{-1.,1.}){
            const double x=pair?longBay(i)+j*(parcel::half-.166):bay(i)+j*(boxLength*.5-.166);
            m.box(CabSlate,p(x,.927,1.193),{.144,.118,.128});
            m.box(Silver,p(x,.935,1.259),{.068,.017,.066});
            m.box(Yellow,p(x,1.025,1.253),{.118,.039,.097});
        }
    }
    // Brake pipe and crossbearers are visible when the box is off.
    for(double y:{.421,.587})m.tube(Iron,p(.567,.7,y),p(body-.521,.7,y),.032,7);
    for(int j=1;j<=4;j++)m.box(Zinc,p(.071+3.776*j,.882,.761),{.137,.777,.229});
    m.box(CabSlate,p(9.8,.784,.278),{body-.092,.053,.368});
    m.box(Zinc,p(9.8,.956,.274),{body-.068,.154,.073});
    for(double x:{4.933,6.906,12.847,14.984})m.box(Iron,p(x,.734,.77),{.082,.964,.305});
}
}

Model number(int car){
    Model m;
    auto str="107-"+std::to_string(28+(car+3)*car*3);
    for(int k:{-1,1}){
        numberPlate(m,{-10.422,k*1.172,.751},{0,double(k),0},{-double(k),0,0},str,.115,Shell,Alloy,false);
        for(int i=0;i<4;i++)m.box(Shell,{-10.62,k*1.175,.469+.039*i},{.203+.034*(i%2),.015,.015});
    }
    return m;
}

Model wagon(const Spec& s,int car,bool empty,Model* trucks){
    Model m;
    const bool tail=car==s.cars-1;
    brakeStand(m,tail);
    for(int k:{-1,1})sill(m,k,s.kintaro());
    for(double x:{2.7,16.9}){
        freightTruck(trucks?*trucks:m,-x);
        m.box(Iron,{-x,0,.892},{.618,2.205,.177});
    }
    for(double x:{6.731,12.813}){
        m.tube(CabSlate,{-x,-.989,.682},{-x,.989,.682},.176,16);
        for(double y:{-.937,-.616,.609,.929})m.tube(Iron,{-x,y,.682},{-x,y+.031,.682},.193,13);
    }
    for(double d:{0.,body}){
        const double k=d?-1.:1.;
        m.box(CabSlate,{-d-k*.088,0,.819},{.174,2.319,.334});
        m.box(Iron,{-d+k*.062,0,.817},{.51,.249,.184});
        m.box(Iron,{-d+k*.306,0,.821},{.189,.343,.255});
        m.tube(CabSlate,{-d+k*.298,0,.804},{-d+k*.298,0,.966},.073,8);
        m.box(Seal,{-d+k*.388,.043*k,.809},{.024,.177,.106});
    }
    if(!empty){
        m.mount(number(car),{});
        if(s.kintaro()){
            auto unit=parcel::container(true);
            for(int j:{0,1})m.mount(unit,{{-longBay(j),0,deck}});
        }else for(int j=0;j<5;j++)m.mount(dryBox(color(car,j)),{{-bay(j),0,deck}});
    }
    return m;
}
}
