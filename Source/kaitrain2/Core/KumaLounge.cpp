#include "Hito.h"
#include "NumberPlate.h"
#include "CoachWindow.h"

namespace rail::hito {
namespace {
void partition(Model& m,Plan p,double d,int k){
    V n{k*1.,0,0},r{0,k*1.,0};
    auto at=[&](double y,double z,double u=0.){return V{-d+k*u,y,z};};
    const Surface wood=p.wood();
    for(int side:{-1,1}){
        double y=.879*side;
        m.box(wood,at(y,2.319),{.109,.891,2.193});
        m.box(PersimmonWood,at(y,2.257,.056),{.033,.701,1.808});
        m.box(wood,at(y,1.702,.077),{.044,.667,.639});
        m.box(CamphorWood,at(y,2.531,.078),{.032,.643,.89});
        V c=at(y,2.53,.111);
        m.box(BoilerBlack,c,{.032,.561,.801});
        // Brass relief of the front of the engine on the timber bulkhead.
        m.tube(Stripe,c+n*.011,c+n*.028,.197,24);
        m.tube(Iron,c+n*.028,c+n*.039,.175,24);
        m.box(Stripe,c-up*.218+n*.025,{.028,.424,.037});
        for(double v:{-.143,.143})
            m.tube(Stripe,c-up*.266+r*v+n*.03,c-up*.266+r*v+n*.05,.054,10);
        numberPlate(m,c+n*.048,n,r,"58654",.047,Stripe,Body);
        m.tube(Stripe,c+n*.019+up*.231,c+n*.056+up*.231,.058,14);
        m.tube(Bronze,at(.401*side,1.852,.037),at(.401*side,2.357,.037),.022);
        m.box(wood,at(.426*side,2.26),{.134,.097,2.111});
    }
    m.box(wood,at(0,3.235),{.136,1.136,.342});
    m.box(PersimmonWood,at(0,3.51),{.142,1.113,.239});
    numberPlate(m,at(0,3.218,.092),n,r,"SL HITOYOSHI",.066,Stripe,wood,false);
    m.box(wood,at(0,1.237),{.159,.927,.038});
}

void armchair(Model& m,double d,int k){
    V c{-d,k*.912,1.642};
    V a{1,0,0},b{0,double(k),0};
    for(double v:{-.253,.253})for(double u:{-.196,.196}){
        V o=c+a*v+b*u;
        m.beam(PersimmonWood,o-up*.031,o-up*.417+b*(u*.351),.061,.058);
    }
    m.box(PersimmonWood,c-up*.064,{.576,.536,.094});
    upholster(m,PlumWeave,c,{.286,.278,.071},{.062,.067,.043},false);
    m.box(PersimmonWood,c+b*.266+up*.27,{.59,.069,.726});
    upholster(m,PlumWeave,c+b*.187+up*.334,{.269,.091,.279},{.063,.051,.061},false);
    for(double v:{-.292,.292}){
        V o=c+a*v+up*.242;
        m.beam(PersimmonWood,o-b*.252,o-b*.252-up*.351,.044,.046);
        upholster(m,PersimmonWood,o,{.029,.364,.037},{.017,.03,.019},false);
    }
}
void child(Model& m,V c,Surface wood){
    // Two low seats look straight down the line through the bottom pane.
    for(double u:{-.111,.111})for(double v:{-.108,.108})
        m.beam(wood,c+V{u,v,0},c+V{u*1.288,v*1.288,-.257},.028,.028);
    m.box(wood,c-up*.017,{.27,.268,.052});
    m.box(wood,c+V{.109,0,.092},{.043,.208,.231});
    m.box(Bronze,c+V{.138,0,.147},{.017,.04,.04});
}
void bench(Model& m,Plan p,int k,double start,double end,int count){
    auto at=[&](double u,double y,double z){return V{std::lerp(-start,-end,u),k*y,z};};
    double span=end-start;
    Surface wood=p.wood();
    m.box(wood,at(.5,.912,1.536),{span,.557,.122});
    for(double t:{.04,.5,.96}){
        for(double y:{.677,1.103})
            m.box(wood,at(t,y,1.365),{.092,.094,.289});
    }
    int slats=int(span/.094);
    auto top=[&](double t){return p.rear()?1.914+.082*std::cos(t*9.425):2.102+.058*std::cos(t*6.283);};
    for(int i=0;i<slats;i++){
        double t=(i+.5)/slats;
        m.beam(wood,at(t,1.089,1.529),at(t,1.17,top(t)),.054,.065);
        m.beam(wood,at(t-.5/slats,1.168,top(t-.5/slats)),at(t+.5/slats,1.168,top(t+.5/slats)),.072,.076);
    }
    constexpr Surface pillows[]={SafflowerWeave,PlumWeave,RedFabric,GoldWeave,PlumWeave,LilacWeave,CharcoalWeave,IndigoWeave};
    constexpr Surface sky[]={IndigoWeave,CabBlue,RiverWeave,LilacWeave,CharcoalWeave};
    for(int i=0;i<count;i++){
        Surface c=p.rear()?RiverWeave:k<0?sky[i]:pillows[i];
        upholster(m,c,at((i+.5)/count,.86,1.65),{span/(2.*count)-.002,.253,.063},{.034,.042,.037},false);
    }
    for(double u:{.013,.987}) {
        m.tube(Bronze,at(u,.628,1.467),at(u,.628,1.797),.022,9);
        upholster(m,wood,at(u,.856,1.807),{.041,.312,.038},{.026,.036,.023},false);
    }
}
}
void lounge(Model& m,Plan p){
    double end=p.endWindow(),d=p.parlor();
    int k=p.leading()?1:-1;
    const auto wood=p.wood();
    auto at=[&](double x,double y,double z){return V{-end-x*k,y,z};};
    V n{-double(k),0,0},r{0,-double(k),0};
    partition(m,p,d,k);
    m.box(wood,at(.073,0,3.273),{.141,2.65,.239});
    m.box(wood,at(.093,0,3.444),{.144,2.272,.183});
    for(int j:{-1,1}){
        for(double y:{.421,1.232}){
            m.box(wood,at(.078,j*y,2.238),{.113,.085,2.017});
            m.box(Bronze,at(.139,j*y,2.211),{.014,.041,1.783});
        }
        m.tube(Bronze,at(.137,.019*j,1.651),at(.137,1.243*j,1.651),.012,7);
        m.box(wood,at(.1,.658*j,1.284),{.126,1.31,.163});
        m.box(wood,at(.097,.663*j,2.044),{.127,1.288,.087});
        m.beam(BoilerBlack,at(.187,0,3.378),at(.187,j*.849,3.33),.027,.051);
    }
    V c=at(.177,0,3.414);
    m.tube(Iron,c,c+n*.046,.146,24);
    numberPlate(m,c+n*.055,n,r,"86",.108,Stripe,Iron,false);
    numberPlate(m,at(.147,0,3.248),n,r,"STEAM LOCOMOTIVE HITOYOSHI",.05,
                p.rear()?Stripe:PersimmonWood,wood,false);
    for(double x:{1.077,2.911}){
        V o=at(x,0,3.526);
        m.tube(Bronze,o,o+up*.147,.104,14);
        m.tube(StripLamp,o-up*.029,o,.078,16);
    }
    if(p.rear()){
        for(int i=0;i<11;i++)for(int j=-3;j<=3;j++)
            m.box((i+j)%2?PersimmonWood:CamphorWood,at(.225+i*.342,j*.364,1.227),{.342,.363,.009});
        bench(m,p,1,16.232,18.824,3);
        for(double x:{17.935,18.739})armchair(m,x,-1);
        upholster(m,GoldWeave,{-16.374,-.962,1.633},{.575,.287,.089},{.082,.064,.065},false);
        m.box(PersimmonWood,{-16.374,-.951,1.394},{1.085,.483,.325});
        for(double y:{-.25,.25})child(m,at(.354,y,1.499),Carmine);
    }else{
        for(int j=-5;j<=5;j++){
            m.box(j%2?CherryWood:CamphorWood,at(1.929,j*.235,1.228),{3.521,.232,.009});
        }
        m.box(CocoaWeave,at(1.896,0,1.24),{3.527,1.014,.013});
        bench(m,p,1,.728,3.588,8);
        bench(m,p,-1,.648,2.494,5);
        m.box(wood,at(3.162,-.962,1.73),{.838,.466,1.014});
        m.box(CherryWood,at(3.162,-.918,2.249),{.906,.608,.058});
        m.box(PlumWeave,at(3.144,-.857,2.289),{.472,.295,.026});
        for(double y:{-.248,.248}){
            V a=at(.283,y,1.407);
            m.box(wood,a,{.173,.162,.351});
            m.box(CamphorWood,a+up*.185,{.261,.221,.039});
        }
    }
}

void shop(Model& m,Plan p){
    // The bar curves away from the aisle past the last table for four.
    auto edge=[](double d){return -.359+.526*std::clamp((d-15.43)/1.51,0.,1.);};
    for(int i=0;i<14;i++){
        double d=14.353+i*.331;
        double a=edge(d),b=edge(d+.331);
        double y=(a+b)*.5,span=y+1.249;
        double x=-d-.165;
        m.box(PersimmonWood,{x,y-span*.5,1.65},{.335,span,.847});
        auto q=[&](double delta,double z,double offset=0.){return V{-d-delta,edge(d+delta)+offset,z};};
        for(double z:{1.341,2.045,2.134})m.beam(Bronze,q(0,z,.043),q(.331,z,.043),.02,.029);
        m.quad(p.wood(),q(0,1.34,.028),q(.331,1.34,.028),q(.331,2.09,.028),q(0,2.09,.028));
        m.quad(CamphorWood,q(0,2.154,.038),q(.331,2.154,.038),{-d-.331,-1.243,2.154},{-d,-1.243,2.154});
        m.beam(CherryWood,q(0,2.101,.021),q(.331,2.101,.021),.061,.111);
        m.tube(Bronze,q(0,2.129,.161),q(.331,2.129,.161),.024,9);
        if(i%3==0)m.tube(Bronze,q(0,2.129,.046),q(0,2.129,.168),.018,9);
        if(i==0 || i==13)m.box(p.wood(),{x,y-span*.5,2.685},{.117,span,1.294});
    }
    m.box(p.wood(),{-16.713,-.84,3.128},{4.555,.824,.389});
    numberPlate(m,{-16.635,-.397,3.15},{0,1,0},{-1,0,0},"86 BUFFET",.154,Stripe,p.wood(),false);
    constexpr char title[]="BUFFET";
    for(int i=0;i<6;i++){
        double x=-15.353-i*.528;
        m.box(PersimmonWood,{x,-.453,2.789},{.521,.027,.344});
        numberPlate(m,{x,-.425,2.798},{0,1,0},{-1,0,0},std::string_view(title+i,1),.162,Linen,Body,false);
    }
    m.box(Body,{-16.64,-1.206,2.602},{4.102,.16,.917});
    m.box(CherryWood,{-16.662,-1.047,2.491},{3.751,.36,.077});
    for(int i=0;i<10;i++){
        V c{-15.428-i*.196,-.96,2.532};
        m.tube(i%2?Linen:CherryWood,c,c+up*.119,.062,11);
        m.tube(CocoaWeave,c+up*.12,c+up*.122,.049,12);
    }
    for(int j=0;j<4;j++){
        V a{-17.98+j*.351,-.14,2.201};
        m.box(Carmine,a,{.311,.224,.089});
        m.box(CamphorWood,a+up*.047,{.316,.228,.018});
        m.box(Linen,a+up*.065,{.094,.229,.018});
    }
    m.box(Alloy,{-15.12,-.744,2.371},{.334,.342,.433});
    m.box(Iron,{-15.12,-.561,2.349},{.312,.093,.228});
    m.box(CabSlate,{-15.12,-.517,2.255},{.324,.221,.049});
    for(int k:{-1,1}){
        V c{-15.12+k*.074,-.498,2.472};
        m.tube(BoilerBlack,c,c+V{0,.081,0},.046,11);
        m.tube(Bronze,c,c-up*.102,.021,9);
    }
    // Passenger-side writing desk and shelf. The showroom provides
    // the date card and stamp above this surface at 2.118 m.
    m.box(p.wood(),{-17.315,1.026,1.584},{2.551,.428,.746});
    for(double x:{-16.537,-17.31,-18.081}){
        m.box(PersimmonWood,{x,.784,1.653},{.732,.064,.599});
        m.tube(Bronze,{x,.749,1.853},{x,.708,1.853},.027,9);
    }
    m.box(p.wood(),{-17.315,1.02,2.016},{2.596,.469,.129});
    upholster(m,CamphorWood,{-17.315,.957,2.079},{1.298,.324,.039},{.09,.054,.021},false);
    m.box(p.wood(),{-17.984,1.211,2.543},{1.458,.121,.843});
    m.box(PersimmonWood,{-18.377,1.023,2.362},{.327,.283,.456});
    for(int i=0;i<4;i++){
        V a{-18.037,1.009,2.133+i*.048};
        m.box(i%2?Linen:CherryWood,a,{.199,.276,.041});
    }
    for(int j=0;j<11;j++){
        m.box(j%2?p.wood():PersimmonWood,{-15.936-j*.311,0,1.229},{.304,2.576,.012});
    }
}
}
