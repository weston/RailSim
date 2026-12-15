#include "Spacia.h"
#include "NumberPlate.h"

namespace rail::spx {
namespace {
// A single upholstered module can be a lounge chair or one of three
// cushions on the settee. All the furniture has real seating anchors.
void sofa(Model& m,Seating* seats,V p,double direction,int count,Surface cloth,bool pillow=false){
    const double step=count==1?.56:.491,w=count*step+.153;
    Model q;
    m.box(Body,p+V{0,0,-.374},{.328,.429,.094});
    upholster(q,cloth,{-.231,0,.149},{.089,.5*w,.382},{.047,.063,.073});
    q.box(cloth,{.024,0,-.192},{.494,w,.091});
    for(int j=0;j<count;j++){
        const double y=(j-.5*(count-1))*step;
        upholster(q,cloth,{.031,y,-.065},{.258,step*.5-.004,.088},{.049,.039,.053},false);
        if(seats)seats->push_back({p+V{-std::sin(direction)*y,std::cos(direction)*y,0.},direction});
    }
    if(pillow){
        Model pad;
        upholster(pad,Linen,{0,0,0},{.065,.199,.197},{.042,.048,.072});
        const double a=.207;
        q.mount(pad,{{-.045,.5*w-.314,.224},{std::cos(a),0.,std::sin(a)},{0,1,0},{-std::sin(a),0.,std::cos(a)}});
    }
    for(int k:{-1,1}){
        double y=k*(.5*w-.049);
        upholster(q,cloth,{.011,y,.052},{.276,.054,.206},{.053,.041,.05},false);
        for(int j:{-1,1})
            q.beam(Body,{j*.173,y*.949,-.209},{j*.213,y,-.421},.044,.037);
    }
    m.mount(q,{p,{std::cos(direction),std::sin(direction),0},{-std::sin(direction),std::cos(direction),0}});
}
void lamp(Model& m,double d,int k){
    const V center{-d,k*1.388,2.726};
    m.box(Alloy,center+V{0,.081*k,0},{.087,.128,.068});
    m.box(Bronze,center,{.141,.145,.339});
    for(int s:{-1,1}){
        m.box(DeckLamp,center+V{0,.074*s,0},{.132,.011,.316});
        m.box(DeckLamp,center+V{.072*s,0,0},{.011,.14,.316});
    }
    // Brass lattice, in the same six-sided rhythm as the windows.
    for(int j=-2;j<=2;j++){
        V c=center+V{0,-k*.084,j*.056};
        for(int s:{-1,1}){
            m.beam(Bronze,c-V{.069,0,.029*s},c+V{.069,0,.029*s},.005,.004);
            m.beam(Bronze,c+V{.082*s,0,-.02},c+V{.082*s,k*.116,.027},.004,.006);
        }
    }
}
void shelf(Model& m,double d,double y,double xw,double yw){
    const V p{-d,y,1.697};
    m.box(Body,p,{xw,yw,.063});
    m.box(Stripe,p+V{0,0,.034},{xw-.013,yw-.013,.012});
    for(int s:{-1,1})for(int k:{-1,1}){
        const V a=p+V{(xw*.5-.049)*s,(yw*.5-.061)*k,-.037};
        m.box(Body,a-V{0,0,.261},{.052,.056,.526});
        const bool pair=xw<.36 && yw>1.1;
        if(pair?s==1:(xw<.502 && k==1))continue;
        V cup=a+V{pair?xw*.5-.049:-.036*s,-.046*k,.074};
        m.tube(Zinc,cup,cup+V{0,0,.008},.053,10);
        m.tube(Seal,cup+V{0,0,.008},cup+V{0,0,.01},.044,10);
    }
}
void lounge(Model& m,Seating* seats){
    m.box(PlumWeave,{-11.184,0,1.131},{13.369,3.12,.012});
    for(int k:{-1,1})sofa(m,seats,{-5.019,1.071*k,1.56},0,1,RiverWeave);
    for(int j=0;j<3;j++){
        const double d=7.046+2.584*j;
        for(int s:{-1,1}){
            sofa(m,seats,{-d+.717*s,-1.129,1.56},s<0?.117:pi-.117,1,RiverWeave,s<0);
            sofa(m,seats,{-d+.717*s,.881,1.56},s<0?0:pi,2,RiverWeave,s>0);
        }
        shelf(m,d,-1.135,.411,.757);
        shelf(m,d,.872,.439,1.021);
    }
    // Café counter behind the last pair, with an open service hatch.
    m.box(Stripe,{-15.638,1.338,2.143},{3.858,.411,2.077});
    m.box(CocoaWeave,{-15.516,.097,1.634},{3.416,.719,1.019});
    m.box(Bronze,{-15.544,-.249,1.669},{3.489,.043,.862});
    m.box(Body,{-15.516,.124,2.167},{3.515,.944,.071});
    m.box(Bronze,{-15.516,-.345,2.155},{3.511,.011,.018});
    m.box(DeckLamp,{-15.516,-.314,2.129},{3.431,.023,.012});
    m.box(Stripe,{-14.077,.772,1.639},{.553,1.476,1.024});
    m.box(Body,{-14.072,.821,2.162},{.676,1.404,.077});
    for(int j=0;j<21;j++){
        double x=-13.911-.163*j;
        m.box(Stripe,{x,-.278,1.656},{.018,.033,.793});
    }
    m.box(CocoaWeave,{-15.473,1.071,2.367},{3.489,.274,.059});
    m.box(DeckLamp,{-15.473,.954,2.331},{3.28,.02,.014});
    for(int j=0;j<11;j++){
        const V p{-14.294-.229*j,1.041,2.409};
        m.tube(j%2?CabGreen:Bronze,p,p+V{0,0,.181},.057,9);
        m.tube(Zinc,p+V{0,0,.18},p+V{0,0,.256},.029,8);
        m.tube(Linen,p+V{0,0,.043},p+V{0,0,.128},.058,9);
    }
    // Twin taps, ribbed drip tray, café board and porcelain service.
    m.box(Body,{-15.098,.072,2.264},{.592,.297,.123});
    m.box(Zinc,{-15.098,-.159,2.212},{.591,.178,.019});
    for(int j=-10;j<=10;j++)m.box(Seal,{-15.098+j*.027,-.159,2.223},{.008,.15,.007});
    m.box(Bronze,{-15.802,1.005,2.918},{2.039,.113,.389});
    m.box(Body,{-15.802,.939,2.918},{2.008,.035,.359});
    numberPlate(m,{-15.802,.913,2.922},{0,-1,0},{1,0,0},"NIKKO CAFE",.128,DeckLamp,Body,false);
    for(int k:{-1,1}){
        V a{-15.098+.153*k,.073,2.325};
        m.tube(Bronze,a,a+V{0.,0.,.287},.036);
        m.tube(Silver,a+V{0.,-.193,.281},a+V{0.,.132,.281},.045);
        m.tube(Bronze,a+V{0.,-.193,.281},a+V{0.,-.216,.281},.047);
        m.tube(Seal,a+V{0.,-.173,.281},a+V{0.,-.173,.198},.02);
        m.tube(Body,a+V{0.,0.,.315},a+V{0.,-.077,.468},.024);
        m.tube(Bronze,a+V{0.,-.073,.464},a+V{0.,-.079,.482},.029);
        V cup{-15.098+.153*k,-.104,2.228};
        m.tube(Enamel,cup,cup+V{0,0,.107},.056,16);
        m.tube(Oak,cup+V{0,0,.107},cup+V{0,0,.109},.049,14);
        V prev=cup+V{.043*k,0,.09};
        for(int i=1;i<=7;i++){
            const double t=i*pi/7.;
            V next=cup+V{k*(.043+.052*std::sin(t)),0,.059+.031*std::cos(t)};
            m.tube(Enamel,prev,next,.009,6);prev=next;
        }
    }
    for(int i=0;i<5;i++){
        V q{-15.997-i*.155,-.074,2.205};
        m.tube(Enamel,q,q+V{0,0,.107},.054,12);
        m.tube(Oak,q+V{0,0,.107},q+V{0,0,.109},.045,12);
    }
    numberPlate(m,{-13.721,.514,1.738},{1,0,0},{0,1,0},"NIKKO CAFE",.106,DeckLamp,Body,false);
}
void suite(Model& m,Seating* seats){
    m.box(SandWeave,{-6.623,0,1.131},{4.222,3.104,.013});
    sofa(m,seats,{-6.547,1.057,1.56},-pi*.5,3,IvoryWeave,true);
    for(int k:{-1,1}){
        sofa(m,seats,{-5.166,k*.543-.207,1.56},pi+k*.281,1,IvoryWeave);
        sofa(m,seats,{-7.985,k*.638-.289,1.56},-k*.436,1,IvoryWeave,true);
        V a{-6.56+k*1.606,1.324,1.169};
        m.tube(Bronze,a,a+V{0,0,.562},.167,14);
        m.tube(DeckLamp,a+V{0,0,.567},a+V{0,0,1.416},.108,12);
        for(int s:{-1,1}){
            V u=a+V{.111*s,0,.537};
            m.tube(Bronze,u,u+V{0,0,.888},.014,6);
        }
        m.tube(Bronze,a+V{0,0,1.413},a+V{0,0,1.436},.131,14);
    }
    shelf(m,6.548,.321,1.256,.32);
    shelf(m,6.548,-.028,1.256,.32);
    shelf(m,6.511,-.626,.318,.844);
    m.box(CocoaWeave,{-6.38,-1.46,1.283},{3.412,.149,.271});
    for(int j=0;j<=4;j++){
        const double x=-8.664-j*2.396;
        m.box(SafflowerWeave,{x,.441,2.199},{.096,2.239,2.149});
        m.box(Stripe,{x,-.699,2.231},{.136,.087,2.248});
        if(j==4)break;
        V q{x-1.198,-.696,2.177};
        m.box(CocoaWeave,q,{2.352,.069,2.134});
        m.box(Stripe,q-V{0,.058,0},{.94,.055,2.071});
        m.box(Bronze,q+V{.36,-.088,0},{.026,.039,.379});
        numberPlate(m,q+V{.716,-.056,.717},{0,-1,0},{1,0,0},std::to_string(j+2),.142,DeckLamp,Body,false);
        for(int k:{-1,1}){
            sofa(m,seats,{q.x+.819*k,.417,1.56},k==1?pi:0.,2,SandWeave,k==1);
            V s{q.x+.843*k,1.332,2.188};
            m.box(Bronze,s+V{0,0,-.258},{.322,.199,.083});
            m.tube(Bronze,s-V{0,0,.263},s+V{0,0,.212},.018,7);
            m.box(Bronze,s+V{0,0,.232},{.443,.132,.083});
            m.box(DeckLamp,s+V{0,0,.181},{.396,.101,.029});
            m.box(IvoryWeave,s-V{0,.056,.493},{.614,.364,.486});
        }
        for(int k:{-1,1}){
            shelf(m,-q.x-.176*k,.411,.334,1.181);
            V a{q.x+.718*k,1.473,2.421};
            for(int j=-2;j<=2;j++){
                V b=a+V{.024*j,.018*(j%2),0};
                for(int n:{-1,1})m.beam(CocoaWeave,b,b+V{k*.213+.028*j,0.,n*.526},.031,.033);
            }
            m.box(Bronze,a+V{0,-.031,0},{.159,.031,.023});
        }
        m.box(PlumWeave,{q.x,.421,1.131},{2.287,2.14,.013});
    }
    m.box(Body,{-8.621,-1.103,2.172},{.076,.847,2.11});
    m.box(CabMist,{-8.569,-1.103,2.303},{.042,.678,1.418});
}
}
void privateCars(Model& m,Plan p,Seating* seats,bool showroom){
    if(p.lounge())lounge(m,seats);
    else suite(m,seats);
    double end=p.lounge()?17.613:18.244;
    m.box(Body,{-end,0.,3.082},{.089,3.13,.465});
    if(p.lounge()){
        m.box(Stripe,{-end,0.,2.044},{.087,3.134,1.914});
        m.box(CabMist,{-end-.048,-.844,2.193},{.027,.734,1.682});
    }
    for(int k:{-1,1}){
        const int total=p.suite()?3:7;
        for(int j=0;j<total;j++){
            const double d=p.window(j)-.653;
            V a{-d,k*1.514,2.432};
            m.box(CocoaWeave,a,{.108,.067,1.193});
            m.box(Bronze,a,{.034,.077,1.224});
            lamp(m,d,k);
        }
        double x=p.lounge()?-11.054:-6.511;
        m.box(Stripe,{x,k*1.453,3.068},{p.lounge()?13.09:4.021,.176,.242});
        m.box(DeckLamp,{x,k*1.104,3.173},{p.lounge()?13.09:4.021,.096,.031});
    }
    // The digital skylight lives in the vestibule above the doors.
    // It sits flush under the headliner and faces down the centre aisle.
    const double d=p.lounge()?18.544:18.796;
    m.box(Body,{-d,0.,3.252},{1.124,.728,.099});
    m.box(Bronze,{-d,0.,3.199},{1.011,.681,.021});
    if(!showroom)m.box(DeckLamp,{-d,0.,3.174},{.942,.625,.031});
    for(int k:{-1,1}){
        const V a{-d,k*.453,3.205};
        m.box(DeckLamp,a,{1.425,.05,.04});
        m.box(Stripe,{-20.482,k*1.014,2.218},{1.003,.766,2.136});
        for(int j=0;j<3;j++)m.box(Bronze,{-20.047,k*1.021,1.637+j*.486},{.42,.788,.041});
    }
}
}
