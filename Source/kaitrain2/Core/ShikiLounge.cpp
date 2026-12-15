#include "ShikiProfile.h"

namespace rail::shiki {
namespace {
void chair(Model& m,V c,double yaw,Surface cloth){
    Model seat;
    for(int i:{-1,1})for(int j:{-1,1}){
        V leg{.187*i,.193*j,-.065};
        seat.beam(CherryWood,leg,{leg.x*1.26,leg.y*1.23,-.47},.034,.034);
    }
    upholster(seat,cloth,{0,0,-.068},{.267,.294,.083},{.072,.067,.043},false);
    for(int j=-4;j<4;j++){
        auto at=[](int n,double high){
            return V{-(.297+.059*high)*std::cos(n*.255),.344*std::sin(n*.255),.088+high*.316};
        };
        seat.quad(cloth,at(j,0),at(j+1,0),at(j+1,1),at(j,1));
        seat.beam(CamphorWood,at(j,1),at(j+1,1),.031,.037);
        if(j%2==0)seat.beam(CherryWood,at(j,0),at(j,0)-V{0,0,.209},.018,.023);
    }
    m.mount(seat,{c,{std::cos(yaw),std::sin(yaw),0},{-std::sin(yaw),std::cos(yaw),0}});
}
void table(Model& m,V c,bool round,bool linen){
    const Surface mat=linen?Linen:CamphorWood;
    m.tube(Bronze,c-V{0,0,.723},c-V{0,0,.062},.058,9);
    m.tube(CherryWood,c-V{0,0,.735},c-V{0,0,.697},.233,10);
    if(round){
        m.tube(Stripe,c-V{0,0,.088},c-V{0,0,.024},.494,20);
        m.tube(mat,c-V{0,0,.027},c,.503,20);
    }else{
        m.box(CherryWood,c-V{0,0,.041},{.658,.781,.071});
        m.box(mat,c-V{0,0,.011},{.684,.799,.023});
    }
}
void lamp(Model& m,V c){
    m.tube(Bronze,c,c+V{0,0,.012},.071,11);
    m.tube(Stripe,c,c+V{0,0,.174},.012,8);
    m.tube(DeckLamp,c+V{0,0,.131},c+V{0,0,.289},.083,13);
    for(double h:{.129,.224,.285})
        m.tube(Bronze,c+V{0,0,h},c+V{0,0,h+.007},.086,13);
    for(int i=0;i<8;i++){
        V q=c+V{.082*std::cos(i*pi*.25),.082*std::sin(i*pi*.25),.13};
        m.tube(CherryWood,q,q+V{0,0,.157},.004,4);
    }
}
// A pressed glass, lacquered chopsticks and a small seasonal sweet.
// Turn the place settings in towards the table from both sides.
void dessert(Model& m,V plate,int n,int season){
    auto at=[&](double x,double y,double z){return plate+V{n*x,n*y,z};};
    m.tube(Enamel,at(0,0,0),at(0,0,.016),.128,22);
    m.tube(Bronze,at(0,0,.016),at(0,0,.018),.126,22);
    m.tube(Linen,at(0,0,.018),at(0,0,.021),.118,22);
    for(int i=0;i<12;i++){
        double angle=pi*i/6.;
        auto p=[&](double u,double t){return at(u*std::sin(t),u*std::cos(t),.0214);};
        m.triangle(CabBlue,p(.076,angle),p(.111,angle+.099),p(.105,angle-.076));
    }
    m.tube(CherryWood,at(0,0,.021),at(0,0,.04),.058,12);
    m.tube(season%2?SandWeave:MossFabric,at(0,0,.04),at(0,0,.059),.055,12);
    for(int j=-1;j<=1;j++){
        V a=at(.019*j,.015*(j%2),.057);
        m.tube(j?Carmine:Linen,a,a+V{.009,.003,.028},.012,7);
    }
    for(int k:{-1,1})
        m.tube(CherryWood,at(-.086,k*.009,.006)-V{0,n*.167,0},
            at(.123,.007*k,.018)-V{0,n*.167,0},.004,6);
    m.box(CabSlate,at(.073,-.167,.007),{.018,.046,.014});
    const V tumbler=at(-.071,.208,.001);
    m.tube(Glazing,tumbler,tumbler+V{0,0,.123},.038,12);
    m.tube(CabBlue,tumbler,tumbler+V{0,0,.014},.038,12);
    m.tube(Enamel,tumbler+V{0,0,.122},tumbler+V{0,0,.125},.037,13);
    m.tube(CabTurquoise,tumbler+V{0,0,.124},tumbler+V{0,0,.126},.033,11);
}
void upright(Model& m,bool separate){
    V key{-keyboard,center,keyHeight};
    m.box(Body,key+V{-.266,0,-.195},{.298,1.563,1.059});
    m.box(Body,key+V{-.262,0,.335},{.315,1.591,.024});
    m.box(Iron,key+V{-.012,0,-.061},{.226,1.522,.071});
    m.box(Seal,key+V{-.013,0,-.029},{.197,1.488,.011});
    m.box(Carmine,key+V{-.082,0,.022},{.011,1.402,.019});
    m.box(Body,key+V{-.112,0,.081},{.067,1.424,.112});
    m.box(Bronze,key+V{-.076,0,.041},{.009,1.404,.006});
    m.box(CherryWood,key+V{-.073,0,.157},{.082,.641,.023});
    m.box(Bronze,key+V{-.068,0,.09},{.015,.16,.018});
    for(int n:{-1,1}){
        V cheek=key+V{0,.736*n,0};
        m.box(Body,cheek+V{-.02,0,-.021},{.259,.065,.131});
        m.box(Body,cheek+V{-.008,0,-.398},{.063,.072,.633});
        m.tube(Bronze,cheek-V{.008,0,.727},cheek-V{.008,0,.679},.054,10);
        // Two pages of staff paper seated on the music rack.
        V page=key+V{-.048,n*.102,.247};
        m.box(Linen,page,{.009,.198,.186});
        for(int i:{-1,1})for(int j=-2;j<=2;j++){
            V staff=page+V{.006,0,.046*i+.006*j};
            m.box(CherryWood,staff,{.002,.169,.0011});
            auto note=staff+V{.003,.032*j*i,0};
            m.box(Seal,note,{.003,.009,.006});
            m.box(Iron,note+V{.001,.004,.01},{.002,.001,.021});
        }
    }
    for(int i=-1;i<=1;i++)
        m.box(Bronze,key+V{-.063,i*.074,-.654},{.153,.043,.026});
    m.box(Body,key+V{.439,0,-.512},{.341,.741,.365});
    upholster(m,Body,key+V{.439,0,-.324},{.196,.406,.057},{.033,.041,.036},false);
    // In the viewer keys are instanced and move independently.
    if(separate)return;
    for(int i=0;i<52;i++){
        V v=key+V{0,(i-26.5)*pitch,0};
        m.box(Enamel,v-V{0,0,.012},{.15,pitch-.0016,.024});
        if(i%7!=1 && i%7!=4 && i!=51)
            m.box(Seal,v+V{-.029,pitch*.5,.008},{.092,.014,.016});
    }
}
void trunk(Model& m,double d,int k){
    V foot{-d,k*1.412,deck};
    auto stem=[&](int n,double t,double w){
        double rise=2.552-(n==0?.104:.023);
        const double phi=t*pi*.493;
        return foot+V{1.146*n*std::pow(t,2.42),-k*(1.128+n*.072)*(1-std::cos(phi))+w*k,rise*std::sin(phi)};
    };
    for(int n=-1;n<=1;n++){
        for(int j=0;j<14;j++){
            double a=j/14.,b=(j+1)/14.,size=.116-.044*b;
            if(!j && n)continue;
            for(double w:{-.018,.048})m.beam(n>0?Oak:CamphorWood,stem(n,a,w),stem(n,b,w),size,.077);
            if(j>2 && n==0)m.beam(DeckLamp,stem(n,a,-.071),stem(n,b,-.071),.019,.011);
        }
    }
}
void niche(Model& m){
    m.box(CherryWood,{-16.995,-.682,2.442},{.368,1.671,2.646});
    for(int i=-1;i<=1;i++){
        double y=-.699+i*.493;
        m.box(CocoaWeave,{-16.803,y,2.563},{.037,.423,1.267});
        for(int j=0;j<3;j++){
            V v{-16.725,y,1.94+.358*j};
            m.box(CamphorWood,v,{.247,.493,.032});
            for(int k=-1;k<=1;k++){
                V cup=v+V{0,.132*k,.02};
                Surface mat=(j+k+i)%3?Enamel:CabTurquoise;
                m.tube(mat,cup,cup+V{0,0,.171},.047,9);
                m.tube(mat,cup+V{0,0,.166},cup+V{0,0,.231},.026,8);
                m.tube(Bronze,cup+V{0,0,.179},cup+V{0,0,.196},.034,8);
            }
        }
        m.box(DeckLamp,{-16.66,y,3.179},{.036,.439,.031});
    }
    m.box(CamphorWood,{-15.02,-.324,1.638},{.754,2.069,.986});
    m.box(CherryWood,{-14.959,-.344,2.13},{.953,2.211,.066});
    V hearth{-8.424,-1.234,1.562};
    m.box(CamphorWood,hearth,{1.163,.526,1.926});
    m.box(Body,hearth+V{0,.252,.163},{.984,.071,.543});
    for(int n=-3;n<=3;n++){
        V c=hearth+V{.119*n,.311,-.027};
        m.tube(CherryWood,c-V{.141,0,0},c+V{.107,.022,.039},.037,6);
        for(int j:{-1,1}){
            auto tip=c+V{j*.047,-.014,.172+.119*std::cos(n*5.+j)};
            m.triangle(n%2==0?DeckLamp:Safflower,c,c+V{.101*j,0,0},tip);
        }
    }
    m.box(CherryWood,hearth+V{0,.124,.969},{1.249,.747,.062});
    lamp(m,hearth+V{0,.193,1.002});
}
}
void lounge(Model& m,bool separate){
    m.box(CamphorWood,{-10.4,0,deck-.064},{20.775,3.069,.128});
    m.box(Linen,{-10.4,0,3.791},{20.773,2.158,.068});
    m.box(Oak,{-10.4,0,3.729},{20.661,.311,.102});
    for(int j=-3;j<=3;j++)
        m.box(CherryWood,{-10.4,.034*j,3.674},{20.647,.014,.021});
    for(int i=0;i<9;i++)
        m.tube(DeckLamp,{-1.89-2.057*i,0,3.638},{-1.89-2.057*i,0,3.69},.067,12);
    for(int j=0;j<5;j++)for(int k:{-1,1})
        trunk(m,3.014+j*3.346+(k<0?.476:0.),k);
    niche(m);
    upright(m,separate);
    for(int j=0;j<3;j++){
        V c{-3.757-1.178*j,-.636,deck};
        table(m,c+V{0,0,.735},false,false);
        // A runner, menu and folded napkin under a Japanese tea cup.
        V top=c+V{0,0,.741};
        m.box(RiverWeave,top,{.216,.778,.005});
        m.box(CocoaWeave,top+V{-.173,-.116,.001},{.163,.234,.008});
        m.box(IvoryWeave,top+V{-.173,-.116,.008},{.138,.206,.003});
        for(int n=-4;n<=4;n++)
            m.box(n==3?Stripe:CherryWood,top+V{-.17,-.114+.019*n,.011},{.092,.002,.002});
        V cup=top+V{.168,-.184,0};
        m.tube(CamphorWood,cup,cup+V{0,0,.012},.079,14);
        m.tube(Enamel,cup+V{0,0,.012},cup+V{0,0,.107},.047,14);
        m.tube(MossFabric,cup+V{0,0,.107},cup+V{0,0,.109},.041,14);
        chair(m,c+V{0,.789,.47},-pi*.5,CamphorWood);
        upholster(m,RiverWeave,c+V{0,-.471,.377},{.585,.329,.091},{.069,.061,.032},false);
        upholster(m,RiverWeave,c+V{0,-.676,.613},{.585,.101,.36},{.042,.043,.089},false);
    }
    // Pairs of inlaid tables flanking the central fireplace.
    for(int i:{-1,1})for(int j:{-1,1}){
        V c{-8.419+1.263*i,-.591+j*.396,deck};
        m.box(CocoaWeave,c+V{0,0,.221},{.641,.649,.432});
        upholster(m,IvoryWeave,c+V{0,0,.398},{.376,.374,.088},{.067,.044,.034},false);
        upholster(m,IvoryWeave,c+V{.272*i,0,.739},{.122,.381,.401},{.03,.097,.076},false);
        upholster(m,Carmine,c+V{.114*i,j*.097,.669},{.087,.232,.166},{.065,.068,.049},false);
    }
    for(int j:{-1,1}){
        V c{-8.42+j*.394,-.32,deck+.663};
        m.box(Bronze,c-V{0,0,.307},{.324,.291,.603});
        m.box(CamphorWood,c,{.763,.608,.068});
    }
    for(int j=0;j<2;j++){
        V c{-10.989-j*1.454,.503,deck};
        table(m,c+V{0,0,.735},false,false);
        for(int k:{-1,1})chair(m,c+V{.55*k,.194,.47},k>0?pi:0.,RiverWeave);
    }
    for(int k:{-1,1}){
        V c{-17.945+.523*k,.576,deck};
        chair(m,c+V{0,0,.47},k>0?pi:0.,RiverWeave);
    }
    table(m,{-17.945,.747,deck+.723},false,false);
}
void dining(Model& m){
    m.box(CherryWood,{-10.4,0,1.056},{20.779,3.062,.145});
    m.box(SandWeave,{-6.046,0,deck+.006},{11.954,2.956,.02});
    m.box(CherryWood,{-10.4,0,3.798},{20.764,2.195,.102});
    m.box(CamphorWood,{-10.4,0,3.737},{20.663,.378,.077});
    for(int i=0;i<3;i++){
        V v{-2.241-i*3.271,0,3.631};
        m.tube(Bronze,v,v+V{0,0,.143},.36,24);
        m.tube(DeckLamp,v-V{0,0,.057},v,.304,25);
        for(int n=0;n<25;n++){
            V c=v+V{.322*std::sin(2*pi*n/25.),.322*std::cos(2*pi*n/25.),0};
            m.tube(n%2?Enamel:DeckLamp,c,c-V{0,0,.149+.053*(n%4)},.037,7);
        }
    }
    for(int i=0;i<6;i++){
        const double x=-.208-i*2.249;
        for(int k:{-1,1})for(int j=0;j<8;j++){
            auto q=[&](int t,double u){return V{x,1.448*k*std::cos(.19635*t),2.979+u+.722*std::sin(.19635*t)};};
            m.beam(CamphorWood,q(j,0),q(j+1,0),.083,.077);
            m.beam(DeckLamp,q(j,-.04),q(j+1,-.04),.041,.019);
        }
    }
    for(int k:{-1,1})for(int j=0;j<(k<0?5:4);j++){
        V c{k<0?-1.255-j*2.241:-2.297-j*2.54,k*.986,deck+.741};
        table(m,c,k<0,true);
        lamp(m,c+V{0,k*.291,0});
        for(int n:{-1,1}){
            chair(m,c+V{n*.651,-.119*k,-.262},(n>0?pi:0.)+n*k*.192,MossFabric);
            V plate=c+V{n*.189,-k*.087,.002};
            dessert(m,plate,n,j);
        }
    }
    // Galley on the room side. The windows and the lit corridor
    // continue behind the wall to the service hatch.
    m.box(CherryWood,{-15.29,.461,2.387},{6.734,.108,2.507});
    m.box(CamphorWood,{-11.93,-.516,2.397},{.123,2.008,2.536});
    m.box(Alloy,{-15.,-1.144,1.51},{5.921,.717,.743});
    m.box(Silver,{-15.,-1.15,1.911},{5.831,.796,.073});
    m.box(DeckLamp,{-15.33,.899,3.519},{6.777,.086,.036});
}
}
