#include "Ginga.h"
#include "NumberPlate.h"
#include <cstdint>

namespace rail::ginga {
namespace {
// Flat enamel inlays, in metres along the side. A stroke follows a
// cubic curve and narrows independently at each end.
struct Gold {
    Model& m;
    V origin,right;
    Surface ink=Stripe;
    V p(double x,double y)const{return origin+right*x+up*y;}
    void stroke(double a,double b,double c,double d,double e,double f,
                double g,double h,double width=.022,double end=.013)const{
        const V pt=p(a,b),u=p(c,d),v=p(e,f),tail=p(g,h);
        auto edge=[&](int i,double k){
            double t=i/14.,q=1.-t;
            V o=pt*(q*q*q)+u*(3*q*q*t)+v*(3*q*t*t)+tail*(t*t*t);
            V delta=((u-pt)*(q*q)+(v-u)*(2*q*t)+(tail-v)*(t*t)).unit();
            return o+right.cross(up).cross(delta)*(k*std::lerp(width,end,t));
        };
        for(int j=0;j<14;j++)m.quad(ink,edge(j,1),edge(j,-1),edge(j+1,-1),edge(j+1,1));
    }
    void star(double x,double y,double r)const{
        V a=p(x,y);
        for(int k:{-1,1}){
            m.triangle(ink,a+right*(k*r),a+up*(r*.228),a-up*(r*.228));
            m.triangle(ink,a+up*(k*r*1.24),a+right*(r*.213),a-right*(r*.213));
        }
    }
    void scorpion()const{
        for(int k:{-1,1}){
            stroke(-.77,.15,-.841,.18,-1.03,.19+k*.25,-1.18,.14+k*.573,.054,.032);
            stroke(-1.18,.14+k*.573,-1.23,.14+k*.676,-1.209,.12+k*.781,-1.456,.169+k*.739,.039,.009);
            stroke(-1.182,.14+k*.58,-1.3,.17+k*.684,-1.41,.03+k*.615,-1.463,.127+k*.666,.046,.004);
            for(int i=0;i<4;i++){
                double x=i*.233-.583;
                stroke(x,.194+x*.064,x+.132,.22+k*.297,x-.021,.198+k*.495,x-.231,.161+k*.537,.032,.006);
            }
        }
        stroke(-.835,.143,-.542,.32,-.012,.349,.583,.147,.079,.068);
        stroke(-.835,.139,-.494,-.066,.089,-.053,.575,.146,.062,.046);
        stroke(.507,.121,1.164,-.074,1.471,-.791,.835,-.762,.072,.054);
        stroke(.835,-.762,.489,-.719,.447,-.376,.711,-.422,.057,.038);
        m.triangle(ink,p(.679,-.46),p(.759,-.331),p(.945,-.483));
        for(int i=0;i<6;i++)star(.705+i*.079,.067-i*.087,.039);
    }
    void archer()const{
        stroke(-.546,.826,.836,.468,.725,-.056,.268,-.821,.038,.043);
        stroke(-.558,.807,-.521,.237,-.493,.107,-.431,-.241,.016,.016);
        stroke(-.443,-.232,-.198,-.514,.069,-.585,.27,-.821,.016,.016);
        stroke(-.566,-.314,-.065,-.021,.178,.099,.828,.507,.026,.026);
        m.triangle(ink,p(.695,.501),p(.986,.59),p(.787,.351));
        for(int k=0;k<4;k++){
            double x=-.52+.081*k,y=-.299+.05*k;
            m.triangle(ink,p(x,y),p(x-.059,y+.143),p(x+.08,y+.043));
            m.triangle(ink,p(x,y),p(x-.002,y-.173),p(x+.08,y+.043));
        }
        star(-.686,.282,.086);star(.676,-.489,.07);
    }
    void eagle()const{
        for(double k:{1.,-1.}){
            stroke(0,.108,.204*k,.249,.323*k,.829,.997*k,.761,.063,.018);
            for(int i=0;i<5;i++){
                double y=.655-i*.111;
                stroke(.266*k,y-.312,.553*k,y+.068,.819*k,y-.041,(1.176-i*.091)*k,y-.11,.043,.008);
            }
            stroke(k*.167,.113,k*.123,-.334,k*.034,-.316,k*.35,-.761,.043,.009);
            stroke(k*.33,-.754,k*.20,-.59,k*.144,-.746,0,-.63,.014,.031);
        }
        stroke(0,.083,.104,.427,.034,.541,.254,.393,.115,.015);
        star(-.681,-.405,.084);star(.67,-.57,.115);
    }
    void swan()const{
        // An S-shaped neck and five individual wing feathers.
        stroke(-1.374,.312,-1.234,.876,-.879,.644,-.928,.347,.086,.036);
        stroke(-.928,.382,-1.074,-.208,-.709,-.358,-.436,-.481,.038,.049);
        stroke(-.428,-.481,.331,-.823,.99,-.116,1.428,-.155,.061,.011);
        stroke(-1.391,.27,-1.31,.353,-1.258,.332,-1.206,.493,.014,.053);
        m.triangle(ink,p(-1.387,.303),p(-1.288,.33),p(-1.639,.203));
        for(int j=0;j<6;j++){
            double y=.934-j*.151;
            stroke(-.644+j*.118,-.226-j*.034,-.339+j*.226,.417-j*.104,.322+j*.109,.566-j*.13,1.176+j*.059,y,.044,.008);
        }
    }
};

void cluster(Model& m,V origin,V right,Plan plan){
    Gold g{m,origin,right};
    if(plan.stars())g.scorpion();
    else if(plan.library())g.archer();
    else if(plan.shop())g.swan();
    else g.eagle();
}
}
void mark(Model& m,double h){
    const V n{1,0,0},r{0,1,0},c{-.451,0,h};
    m.tube(Iron,c-n*.452,c-n*.075,.097,12);
    m.tube(BoilerBlack,c-n*.098,c-n*.012,.407,48);
    m.tube(Stripe,c-n*.037,c,.398,48);
    m.tube(CabBlue,c,c+n*.013,.377,48);
    const V face=c+n*.019;
    Gold g{m,face,r};
    g.stroke(-.342,-.087,-.223,-.228,.154,-.217,.337,-.069,.009,.004);
    g.stroke(-.32,-.129,-.193,-.243,.141,-.257,.293,-.148,.004,.009);
    g.star(.173,.205,.066);
    g.star(-.204,.168,.033);
    g.star(-.084,.242,.022);
    g.star(-.102,-.244,.037);
    numberPlate(m,face+r*(-.034)+up*.15,n,r,"SL",.084,Stripe,CabBlue,false);
    numberPlate(m,face-up*.025,n,r,"GINGA",.127,Linen,CabBlue,false);
}

void sideArt(Model& m,Plan plan,int k){
    V n{0,double(k),0},r{-double(k),0,0};
    auto p=[&](double d,double z,double h=.009){return V{-d,k*(width+h),z};};
    double d=plan.stars()?6.451:plan.shop()?13.773:1.861;
    cluster(m,p(d,2.144,.014),r,plan);
    if(plan.motor()){
        double stamp=plan.stars()?3.539:16.01;
        Gold crest{m,p(stamp,2.462,.017),r};
        auto pos=[&](double x,double y){return crest.p(x,y);};
        for(double j:{-1.,1.}){
            m.quad(Stripe,pos(j*.405,.356),pos(j*.405,-.363),pos(j*.388,-.363),pos(j*.388,.356));
            m.quad(Stripe,pos(-.405,j*.363),pos(.405,j*.363),pos(.405,j*.346),pos(-.405,j*.346));
        }
        numberPlate(m,pos(0,.151),n,r,"SL",.131,Stripe,plan.lacquer(),false);
        numberPlate(m,pos(0,-.118),n,r,"GINGA",.127,Stripe,plan.lacquer(),false);
        crest.star(.212,.194,.051);
        crest.star(-.231,.167,.037);
    }
    // Interlocking waves of stardust. Scatter is stable across visits,
    // and the clear zones follow each vehicle's different door pattern.
    std::uint32_t state=15051924u+plan.car*53u;
    auto rnd=[&](){
        state=state*1664525u+1013904223u;
        return (state>>8)*(1./16777216.);
    };
    for(int i=0;i<583;i++){
        double x=(plan.stars()?3.031:plan.shop()?1.291:3.131)+rnd()*(plan.stars()?14.031:plan.shop()?15.334:13.779);
        double z=1.586+.276*std::cos(.93*x+plan.car*2.18)+.77*(rnd()-.5);
        if(i%3==0)z=3.174+.104*std::cos(1.966*x)+(rnd()-.5)*.233;
        if(z<1.108 || (z>1.972 && z<3.) || std::abs(x-d)<(plan.motor()?1.711:1.35))continue;
        if(std::abs(x-(plan.shop()?6.423:11.333))<.611 && std::abs(z-1.356)<.139)continue;
        Gold gold{m,p(x,z),r};
        double size=.007+.022*rnd();
        if(i%17==0)gold.star(0,0,size+.035);
        else m.quad(Stripe,gold.p(-size,0),gold.p(0,size),gold.p(size,0),gold.p(0,-size));
    }
    for(int j=0;j<6;j++){
        double x=4.11+j*.89;
        if(plan.stars())x+=5.232;
        Gold g{m,p(x,1.645+.044*std::sin(j),.017),r};
        for(double t:{-1.,1.})g.stroke(0.,0.,.05*t,.128,.168*t,.15,.287*t,.118,.031,.006);
    }
}
}
