#include "Kintaro.h"
#include "NumberPlate.h"

namespace rail::taki {
namespace {
// Constant barrel with dished pressed end plates and rolled seams.
constexpr double head=4.043,lip=.358,step=2*pi/52;
void tank(Model& m){
    for(int i=0;i<52;i++){
        auto n=[](int j){return V{0,std::cos(step*j),std::sin(step*j)};};
        auto p=[&](int j,double x,double r=radius){return V{cx+x,0,cz}+n(j)*r;};
        V a=n(i),b=n(i+1);
        m.smooth(Carmine,p(i,-head),p(i+1,-head),p(i+1,head),p(i,head),a,b,b,a);
        for(int k:{-1,1}){
            auto cap=[&](int j,double t){return p(j,k*(head+lip*std::sin(t)),radius*std::cos(t));};
            auto normal=[&](int j,double t){
                return (n(j)*(lip*std::cos(t))+V{radius*k*std::sin(t),0,0}).unit();
            };
            for(int l=0;l<11;l++){
                double u=l*pi/24.,v=(l+1)*pi/24.;
                m.smooth(Carmine,cap(i,u),cap(i+1,u),cap(i+1,v),cap(i,v),
                         normal(i,u),normal(i+1,u),normal(i+1,v),normal(i,v));
            }
            m.triangle(Carmine,cap(i,11*pi/24.),cap(i+1,11*pi/24.),p(i,k*(head+lip),0.));
            for(double d:{head,2.311}){
                double x=k*d;
                m.smooth(d==head?Carmine:Bronze,p(i,x-.013),p(i+1,x-.013),p(i+1,x,1.138),p(i,x,1.138),a,b,b,a);
                m.smooth(Carmine,p(i,x+.013),p(i+1,x+.013),p(i+1,x,1.138),p(i,x,1.138),a,b,b,a);
            }
        }
    }
    for(int j=-1;j<=1;j++){
        double x=cx+j*2.713;
        m.tube(Copper,{x,0,3.052},{x,0,3.201},.386,29);
        m.tube(Carmine,{x,0,3.19},{x,0,3.217},.427,29);
        m.tube(Seal,{x,0,3.215},{x,0,3.225},.353,28);
        m.tube(Carmine,{x,0,3.223},{x,0,3.248},.408,29);
        m.tube(Bronze,{x,0,3.246},{x,0,3.26},.384,29);
        m.tube(Carmine,{x-.032,0,3.258},{x-.032,0,3.363},.034,7);
        m.tube(Copper,{x-.171,0,3.359},{x+.102,0,3.359},.017,8);
        for(int k:{-1,1}){
            m.beam(Carmine,{x-k*.339,0,3.23},{x-k*.183,0,3.339},.052,.034);
            m.beam(Carmine,{x-k*.183,0,3.339},{x,0,3.339},.051,.038);
            m.box(Copper,{x+k*.409,0,3.196},{.097,.171,.138});
            m.tube(Bronze,{x+k*.409,-.119,3.23},{x+k*.409,.119,3.23},.019,7);
            m.box(Carmine,{x,k*.414,3.249},{.28,.043,.115});
        }
        for(int n=0;n<10;n++){
            double a=pi*n*.2;
            m.box(Copper,{x+.348*std::cos(a),.348*std::sin(a),3.262},{.028,.03,.029});
        }
    }
}

void ladder(Model& m,int k){
    auto at=[&](double a,double d){return V{cx+k*(2.597+d),1.24*k*std::cos(a),cz+1.239*std::sin(a)};};
    for(double d:{-.213,.213}){
        m.tube(Carmine,at(0,d),{cx+k*(2.597+d),1.24*k,.397},.021,7);
        for(int j=0;j<12;j++)m.tube(Carmine,at(j*pi/36.,d),at((j+1)*pi/36.,d),.022,7);
        m.tube(Carmine,at(pi/3.,d),at(pi/3.,d)+V{0,-k*.091,.264},.021,7);
        for(double h:{.607,1.465})
            m.tube(Copper,{cx+k*(2.597+d),1.258*k,h},{cx+k*(2.597+d),.817*k,h},.014,7);
    }
    for(int j=0;j<6;j++){
        V p={cx+k*2.597,1.24*k,.417+j*.276};
        m.tube(Carmine,p-V{.221,0,0},p+V{.221,0,0},.018,7);
    }
    for(int j=0;j<6;j++)m.tube(Carmine,at(.04+j*.213,-.217),at(.04+j*.213,.217),.018,7);
}

void decals(Model& m,int k){
    const V n={0,double(k),0},r={-double(k),0,0};
    const V o={cx,0,cz};
    auto p=[&](double a,double b,double y=1.169){return o+r*a+V{0,0,b}+n*y;};
    // Fleet data on the barrel and a fictitious owner plate.
    m.box(Copper,p(.583,.064,1.127),{2.221,.073,.367});
    numberPlate(m,p(.583,.066),n,r,"KAI MINERAL",.169,Shell,Copper,false);
    numberPlate(m,p(-1.461,-.132,1.136),n,r,"ZINC",.091,Shell,Copper,false);
    numberPlate(m,p(-3.402,.115,1.133),n,r,"40.3T",.076,Shell,Copper,false);
    numberPlate(m,p(-3.402,-.003,1.135),n,r,"16.0T",.071,Shell,Copper,false);
    for(int i=0;i<3;i++)m.box(Shell,p(-3.412,-.108-.036*i,1.126),{.333-.031*i,.013,.011});
    const double sign=3.287;
    m.tube(Copper,p(sign,.062,1.061),p(sign,.062,1.167),.325,29);
    m.tube(Shell,p(sign,.062),p(sign,.062,1.176),.293,29);
    m.tube(Carmine,p(sign,.062,1.175),p(sign,.062,1.18),.27,29);
    for(double h:{-.101,.061,.224})m.box(Shell,p(sign,h,1.187),{.371,.012,.042});
    for(double d:{-.081,.081})m.box(Shell,p(sign+d,.06,1.189),{.039,.013,.336});
    for(double d:{-.164,.164})m.box(Shell,p(sign+d,.063,1.186),{.035,.014,.124});
    for(double x:{-2.184,.883,2.121}){
        m.box(Shell,p(x,-.297,1.096),{.081,.008,.026});
        m.box(Shell,p(x,-.337,1.084),{.03,.011,.087});
    }
}

void pipes(Model& m,int k){
    auto p=[&](double x,double y,double z){return V{cx+k*x,k*y,z};};
    m.box(Carmine,p(0,.686,3.119),{8.567,.487,.043});
    m.box(Bronze,p(0,.925,3.109),{8.551,.041,.049});
    for(int j=-5;j<=5;j++){
        double x=.834*j;
        m.beam(Copper,p(x,.791,2.733),p(x,.908,3.094),.042,.035);
        m.box(Copper,p(x,.793,3.091),{.066,.261,.033});
    }
    m.box(Copper,p(0,.979,1.505),{7.96,.165,.056});
    m.box(Carmine,p(0,1.047,1.53),{7.961,.032,.081});
    m.tube(Copper,p(-3.27,1.057,1.299),p(3.171,1.057,1.299),.042,8);
    m.tube(Carmine,p(-1.957,1.059,1.296),p(2.05,1.059,1.296),.061,9);
    for(double x:{-2.931,-1.723,-.946,.447,.742,1.889,2.856}){
        m.tube(Copper,p(x,1.057,1.298),p(x+.058,1.057,1.298),.082,9);
        m.box(Carmine,p(x,1.013,1.421),{.043,.064,.219});
    }
    m.tube(Carmine,p(.61,1.057,1.312),p(.61,1.057,.796),.062,8);
    m.tube(Copper,p(.61,1.057,.812),p(.612,.178,.81),.063,8);
    for(double x:{-2.782,-1.692,1.818,2.891}){
        m.box(Iron,p(x,1.067,1.303),{.168,.183,.154});
        m.box(Yellow,p(x+.016,1.109,1.388),{.186,.032,.024});
    }
    m.box(Copper,p(-1.738,1.071,1.052),{.59,.189,.297});
    m.box(Bronze,p(-1.791,1.183,1.058),{.355,.033,.198});
    m.box(CabSlate,p(-1.788,1.209,1.059),{.274,.022,.133});
    for(double x:{-2.043,-1.36}){
        m.box(Copper,p(x,.794,.758),{.059,.051,.602});
        m.box(Carmine,p(x,.927,.677),{.056,.029,.446});
    }
    m.box(Copper,p(-1.008,.925,.531),{2.078,.038,.053});
    for(double x:{-1.377,1.498})m.box(Carmine,p(x,.644,.493),{.134,.203,.387});
    m.tube(Copper,p(-1.448,.647,.421),p(1.479,.647,.421),.036,7);
    for(double d:{-3.467,3.467}){
        m.beam(Copper,p(d,.887,1.552),p(d,1.18,.929),.356,.091);
        m.beam(Carmine,p(d,.887,1.618),p(d,1.156,.938),.416,.044);
        m.box(Carmine,p(d,1.17,.938),{.486,.107,.057});
        for(double x:{-.158,.158})
            m.box(Copper,p(d+x,.866,1.197),{.067,.341,.505});
    }
}

void ends(Model& m,int k,bool last){
    auto p=[&](double x,double y,double z){return V{cx+k*x,k*y,z};};
    m.box(Copper,p(4.138,0,.909),{2.224,1.821,.129});
    m.box(Carmine,p(4.731,0,.976),{1.022,2.303,.044});
    m.box(Copper,p(5.177,0,.831),{.146,2.239,.259});
    m.box(Iron,p(5.352,0,.814),{.48,.224,.148});
    m.box(Iron,p(5.568,0,.812),{.16,.357,.257});
    m.tube(CabSlate,p(5.571,.052,.791),p(5.571,.052,.989),.078,8);
    m.box(Seal,p(5.639,0,.802),{.021,.192,.099});
    m.tube(Rubber,p(5.171,-.493,.832),p(5.445,-.417,.534),.027,7);
    for(int j:{-1,1}){
        m.box(Copper,p(5.018,j*1.119,.729),{.443,.041,.434});
        m.box(Carmine,p(5.034,j*1.178,.523),{.439,.128,.041});
        m.box(Shell,p(5.031,j*1.247,.534),{.432,.016,.024});
        auto bar=[&](V a,V b){m.tube(Carmine,a,b,.019,7);};
        bar(p(5.196,1.121*j,.633),p(5.196,1.121*j,1.816));
        bar(p(5.198,1.121*j,1.814),p(5.112,1.121*j,1.893));
        bar(p(5.118,1.121*j,1.893),p(4.737,1.121*j,1.893));
        bar(p(4.737,1.121*j,1.893),p(4.643,1.121*j,1.806));
        bar(p(4.648,1.121*j,1.806),p(4.648,1.121*j,.929));
        bar(p(5.219,.937*j,.907),p(5.219,.937*j,1.893));
        bar(p(5.219,.937*j,1.893),p(5.219,.846*j,1.979));
        bar(p(5.219,.846*j,1.979),p(5.219,.494*j,1.979));
        bar(p(5.219,.494*j,1.979),p(5.219,.494*j,.976));
        if(last){
            m.box(Iron,p(5.223,j*.957,1.066),{.086,.094,.392});
            m.tube(CabSlate,p(5.249,j*.957,1.204),p(5.317,j*.957,1.204),.208,22);
            m.tube(Silver,p(5.313,j*.957,1.204),p(5.331,j*.957,1.204),.201,22);
            m.tube(Beacon,p(5.33,j*.957,1.204),p(5.343,j*.957,1.204),.18,22);
        }
    }
    m.tube(Copper,p(5.161,0,.811),p(5.161,0,1.994),.051,9);
    m.tube(Iron,p(5.161,0,1.79),p(5.161,0,2.028),.033,9);
    auto rim=[&](int n){return p(5.161+.234*std::cos(n*pi/12.),.234*std::sin(n*pi/12.),2.027);};
    for(int i=0;i<24;i++){
        m.tube(Carmine,rim(i),rim(i+1),.018,7);
        if(i%6==0)m.tube(Copper,p(5.161,0,2.027),rim(i),.014,7);
    }
}

// FT21A. The shorter frame and low bolster keep the shell below
// the roofline of the locomotive, with a gap under the tank saddles.
}
void truckFrame(Model& m,double x){
    m.box(Iron,{x,0,.493},{.398,1.989,.247});
    m.tube(CabSlate,{x,0,.516},{x,0,.876},.185,13);
    for(int k:{-1,1}){
        auto p=[&](double d,double y,double h){return V{x+d,k*y,h};};
        m.box(Zinc,p(0,1.018,.245),{.937,.175,.149});
        for(int j:{-1,1}){
            constexpr double x[]={.286,.462,.619,.701,.811,.908,1.039,1.15,1.241};
            constexpr double bottom[]={.161,.178,.241,.498,.591,.619,.62,.576,.286};
            constexpr double top[]={.355,.47,.649,.711,.739,.756,.742,.695,.569};
            auto point=[&](int n,double y,bool upper){return p(j*x[n],y,upper?top[n]:bottom[n]);};
            for(int i=0;i<8;i++){
                for(double y:{.951,1.102}){
                    m.quad(Zinc,point(i,y,0),point(i+1,y,0),point(i+1,y,1),point(i,y,1));
                }
                for(bool t:{false,true})m.quad(Alloy,point(i,.951,t),point(i+1,.951,t),point(i+1,1.102,t),point(i,1.102,t));
            }
            const double d=j*.95;
            m.box(Zinc,p(j*1.22,1.021,.429),{.11,.163,.33});
            m.box(CabSlate,p(d,1.011,.405),{.286,.213,.211});
            m.tube(Iron,p(d,1.092,.405),p(d,1.145,.405),.131,12);
            m.tube(Zinc,p(d,1.137,.405),p(d,1.188,.405),.111,12);
            m.tube(CabSlate,p(d,1.181,.405),p(d,1.21,.405),.057,10);
            m.box(Iron,p(d,1.051,.569),{.319,.143,.079});
            m.box(Zinc,p(d,1.052,.592),{.286,.162,.026});
            m.beam(Alloy,p(.554*j,.967,.239),p(.636*j,.974,.729),.076,.112);
            m.box(CabSlate,p(d,1.035,.291),{.573,.099,.041});
        }
        for(int n=0;n<6;n++){
            double z=.302+.059*n;
            m.tube(Iron,p(0,1.027,z),p(0,1.027,z+.059),.139,10);
            m.tube(CabSlate,p(0,1.027,z),p(0,1.027,z+.03),.163,10);
        }
        m.box(Zinc,p(0,1.015,.701),{.537,.252,.098});
        m.tube(Alloy,p(.203*k,1.127,.254),p(.303*k,1.122,.67),.055,8);
        m.box(Zinc,p(.276*k,1.135,.671),{.14,.135,.098});
    }
}

Model number(int index){
    Model m;
    for(double k:{-1.,1.}){
        V p={cx+k*1.469,1.146*k,cz+.071};
        numberPlate(m,p,{0,k,0},{-k,0,0},"1200-"+std::to_string(index),.143,Shell,Carmine,false);
        numberPlate(m,p+V{0,-k*.024,.147},{0,k,0},{-k,0,0},"TAKI",.067,Shell,Carmine,false);
    }
    return m;
}
Model car(const Spec& s,int index,bool split,Model* trucks){
    Model m;
    tank(m);
    for(int k:{-1,1}){
        ends(m,k,k<0 && index==s.cars-1);
        pipes(m,k);
        ladder(m,k);
        decals(m,k);
        truckFrame(trucks?*trucks:m,cx+k*3.5);
        m.box(Copper,{cx,1.006*k,.978},{8.889,.114,.107});
    }
    m.tube(Carmine,{cx,0,.674},{cx,0,.99},.331,19);
    m.box(Copper,{cx,0,.677},{.579,.663,.237});
    m.tube(Iron,{cx,-.681,.538},{cx,.681,.538},.126,11);
    if(!split)m.mount(number(index),{});
    return m;
}
}
