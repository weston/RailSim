#include "MizuProfile.h"
#include "NumberPlate.h"

namespace rail::mizu {
namespace {
void slab(Model& m,double a,double b,double top,Surface mat){
    m.box(Seal,{-(a+b)/2.,0.,top-.104},{b-a,3.071,.122});
    m.box(mat,{-(a+b)/2.,0.,top-.026},{b-a,3.105,.052});
}
void above(Model& m,double a,double b,Surface mat,double height=3.569){
    // Barrel vault and its shadow joint on the walnut frieze.
    const auto point=[&](double x,int i){
        double angle=i*pi/24.;
        return V{-x,1.411*std::sin(angle),3.129+(height-3.129)*std::cos(angle)};
    };
    for(int j=-12;j<12;j++)
        m.quad(mat,point(a,j),point(b,j),point(b,j+1),point(a,j+1));
    for(int k:{-1,1}){
        auto c=V{-(a+b)/2.,1.477*k,3.168};
        m.box(CherryWood,c,{b-a,.167,.094});
        m.box(Stripe,c+V{0.,-.089*k,-.031},{b-a,.012,.013});
        m.box(DeckLamp,c+V{0.,-.093*k,.054},{b-a,.04,.03});
    }
}
void divider(Model& m,double d,double door,Surface finish){
    for(int k:{-1,1}){
        const double a=door+k*.393,b=k*1.546;
        if(k*(b-a)>.003)m.box(finish,{-d,(a+b)*.5,2.231},{.085,std::abs(b-a),2.275});
        m.box(Bronze,{-d,a,2.131},{.098,.035,2.027});
        for(int n:{-1,1})m.box(CamphorWood,{-d+.046*n,a+k*.013,2.134},{.02,.039,2.061});
    }
    m.box(finish,{-d,0.,3.347},{.096,2.759,.436});
    m.box(DeckLamp,{-d,door,3.114},{.044,.632,.022});
}
// Armchairs in both observation rooms, grouped around the map cases.
// Back and arm cushions share the geometric upholstery of the seat.
void loungeSeat(Model& m,V base,double angle,Surface cloth,bool arms=true){
    Model chair;
    chair.box(Seal,{0.,0.,.175},{.503,.464,.296});
    chair.box(Bronze,{0.,0.,.061},{.523,.496,.048});
    upholster(chair,cloth,{.018,0.,.363},{.309,.298,.094},{.071,.049,.036},false);
    upholster(chair,cloth,{-.214,0.,.743},{.081,.304,.354},{.047,.064,.059},false);
    upholster(chair,cloth,{-.234,0.,1.074},{.082,.26,.089},{.043,.056,.043},false);
    chair.box(DeckLamp,{.257,0.,.179},{.011,.397,.031});
    if(arms)for(int j:{-1,1}){
        V p{.026,.303*j,.544};
        chair.box(Seal,p-V{0.,0.,.167},{.469,.055,.268});
        upholster(chair,cloth,p,{.261,.046,.076},{.048,.031,.031},false);
        chair.box(Bronze,p-V{0.,0.,.087},{.472,.075,.014});
    }
    const double u=std::cos(angle),v=std::sin(angle);
    m.mount(chair,{base,{u,v,0.},{-v,u,0.},{0.,0.,1.}});
}
void frame(Model& m,int k,double d){
    // Corrugations run up the glazing bars and over into the plenum.
    V a{-d,1.482*k,3.067};
    m.box(Seal,{-d,1.494*k,2.788},{.168,.158,.997});
    for(int i=0;i<16;i++){
        const double t=(i+1)*pi/32.;
        V b{-d,k*(.465+1.017*std::cos(t)),3.067+.794*std::sin(t)};
        m.beam(Seal,a,b,.164,.112);
        for(int j:{-1,1})m.beam(Body,a+V{.073*j,0.,0.},b+V{.073*j,0.,0.},.027,.127);
        V pad{0.,-.049*k*std::cos(t),-.05*std::sin(t)};
        for(double portion:{.231,.731}){
            V h=a+(b-a)*portion+pad;
            m.beam(Alloy,h-V{.064,0.,0.},h+V{.064,0.,0.},.029,.032);
        }
        a=b;
    }
    for(int j=0;j<11;j++)m.box(Alloy,{-d,k*1.424,2.602+j*.042},{.115,.023,.026});
}
void lookout(Model& m,Plan p){
    slab(m,4.03,5.554,floor,Carpet);
    slab(m,5.547,11.689,high,DriftIceCarpet);
    slab(m,11.689,p.end(),floor,Carpet);
    m.box(Seal,{-8.631,0.,1.447},{6.189,2.973,.685});
    m.box(Seal,{-4.914,.546,1.766},{1.281,1.996,1.26});
    m.box(Seal,{-4.405,.557,2.732},{.431,1.816,.422});
    m.box(Body,{-4.593,.557,2.436},{.091,1.816,.537});
    m.box(Glazing,{-4.439,0.,3.376},{.046,2.881,.854});
    m.box(Seal,{-4.487,0.,3.809},{.1,2.722,.166});
    m.box(Seal,{-4.412,0.,3.889},{.866,2.136,.187});
    // Open the stairwell on the side of the deck door.
    for(int i=0;i<4;i++){
        V step{-4.692-.241*i,-.902,floor+(high-floor)*(i+1)*.25};
        m.box(DriftIceCarpet,step-V{0.,0.,.104},{.242,1.014,.207});
        m.box(DeckLamp,step+V{.117,0.,-.017},{.015,.898,.022});
        V hall{-12.529+.239*i,0.,step.z};
        m.box(DriftIceCarpet,hall-V{0.,0.,.104},{.243,.981,.207});
        m.box(DeckLamp,hall-V{.12,0.,.026},{.014,.824,.037});
    }
    for(double side:{-.354,-1.483}){
        V a{-4.617,side,2.109},b{-5.636,side,2.859};
        m.tube(Seal,a,b,.039);
        m.tube(Seal,b,b-V{.336,0.,0.},.039);
        m.tube(Seal,b-V{.336,0.,0.},b-V{.336,0.,1.006},.041);
    }
    for(int k:{-1,1}){
        for(int i=0;i<5;i++)frame(m,k,5.563+i*1.509);
        for(int i=0;i<4;i++){
            double x=-p.gallery(i);
            m.box(Seal,{x,1.517*k,3.113},{1.423,.074,.131});
            m.box(Body,{x,1.47*k,3.081},{1.421,.044,.04});
        }
        m.box(CherryWood,{-8.476,1.369*k,2.482},{6.416,.307,.044});
        m.box(DeckLamp,{-8.473,1.227*k,2.425},{6.412,.026,.033});
        m.box(DeckLamp,{-8.477,.391*k,3.777},{6.888,.045,.027});
        m.box(Seal,{-8.476,.411*k,3.821},{6.942,.124,.087});
        // Six seats to each side, with separate angled chairs at the entrance.
        for(int i=0;i<4;i++){
            double x=-6.406-i*.787;
            if(k<0 && i==0)x-=.079;
            loungeSeat(m,{x,1.074*k,high},-k*pi*.5,CharcoalWeave);
        }
        for(int i:{-1,1})loungeSeat(m,{-10.436+i*.671,1.017*k,high},-k*pi*.5-k*.518*i,CharcoalWeave);
        // Pierced decorative disc surrounding the round mirror.
        m.box(Seal,{-11.706,.977*k,2.823},{.121,1.081,1.985});
        const V c{-11.636,k*.978,2.979};
        m.tube(Silver,c,c+V{.026,0.,0.},.441,28);
        m.tube(Seal,c+V{.026,0.,0.},c+V{.039,0.,0.},.242,26);
        m.tube(Alloy,c+V{.038,0.,0.},c+V{.044,0.,0.},.232,26);
        for(int n=0;n<8;n++){
            auto pt=[&](int j){double a=n*pi*.25+j*pi*.0625;return c+V{.041,.348*std::cos(a),.348*std::sin(a)};};
            m.triangle(Body,pt(0),pt(1)+(pt(1)-c)*.149,pt(2));
            m.triangle(Body,pt(0),pt(1)-(pt(1)-c)*.149,pt(2));
        }
    }
    m.box(Linen,{-8.379,0.,3.832},{7.198,.762,.085});
    m.box(Seal,{-11.7,0.,3.636},{.14,.93,.442});
    above(m,11.759,p.end(),CherryWood);
    divider(m,14.44,0.,CherryWood);
    for(int k:{-1,1}){
        V shelf{-13.533,k*1.144,1.914};
        m.box(CherryWood,shelf-V{0.,0.,.431},{1.746,.741,.836});
        m.box(Alloy,shelf,{1.792,.811,.047});
        m.box(Seal,shelf+V{0.,0.,.033},{1.775,.773,.022});
        for(int i=0;i<4;i++){
            V unit{-15.15-i*1.403,k*1.012,2.174};
            m.box(Seal,unit,{1.406,1.033,2.123});
            m.box(CherryWood,unit-V{0.,.517*k,0.},{1.374,.034,2.101});
            m.box(Bronze,unit-V{.583,.553*k,.141},{.021,.053,.158});
        }
    }
}

void readingLamp(Model& m,V base,bool shade){
    m.tube(Bronze,base,base+V{0.,0.,.027},.103,12);
    m.tube(Bronze,base,base+V{0.,0.,.273},.016,9);
    base.z+=.289;
    if(shade){
        m.tube(DeckLamp,base-V{0.,0.,.159},base+V{0.,0.,.117},.102,15);
        for(int k:{-1,1})m.tube(Bronze,base+V{0.,0.,.14*k-.018},base+V{0.,0.,.14*k-.012},.106,15);
    }else{
        m.box(DeckLamp,base-V{0.,0.,.039},{.107,.291,.024});
        upholster(m,MossFabric,base,{.087,.197,.056},{.071,.043,.046},false);
        m.tube(Stripe,base+V{0.,.201,.017},base+V{0.,.201,-.112},.005,5);
        m.tube(Bronze,base+V{0.,.201,-.115},base+V{0.,.201,-.089},.013,6);
    }
}
void headboard(Model& m,V pos,int direction,double span,Surface wood){
    m.box(wood,pos,{.072,span,2.287});
    for(int j:{-1,1}){
        const double h=span*.5-.092;
        m.box(Bronze,pos+V{direction*.041,j*h,0.},{.017,.013,2.213});
        m.box(Stripe,pos+V{direction*.041,0.,j*1.033},{.017,span-.095,.013});
    }
}
void berth(Model& m,V c,int sign,Surface cloth,Seating* seats,bool bed,bool stacked=false){
    if(seats)seats->push_back({c+V{0.,0.,.464},sign>0?0.:pi});
    if(!stacked){
        m.box(CherryWood,c+V{0.,0.,.167},{1.853,.857,.314});
        m.box(Seal,c+V{0.,0.,.269},{1.927,.869,.135});
        m.box(Stripe,c+V{0.,0.,.343},{1.936,.875,.013});
    }
    if(bed){
        upholster(m,Linen,c+V{0.,0.,.407},{.963,.436,.084},{.069,.047,.032},false);
        upholster(m,Linen,c+V{.109*sign,0.,.514},{.88,.449,.065},{.051,.041,.047},false);
        upholster(m,Linen,c+V{-.704*sign,0.,.629},{.222,.333,.083},{.097,.093,.071},false);
        upholster(m,Linen,c+V{-.49*sign,0.,.581},{.112,.445,.03},{.052,.033,.024},false);
        upholster(m,cloth,c+V{.602*sign,0.,.592},{.292,.457,.043},{.028,.04,.024},false);
        for(double j:{-.249,.249})m.box(Stripe,c+V{.602*sign+j,0.,.636},{.008,.892,.009});
    }else{
        for(int n:{-1,1})
            upholster(m,cloth,c+V{.467*n,0.,.418},{.467,.439,.109},{.065,.068,.051},false);
        upholster(m,cloth,c+V{-.821*sign,0.,.933},{.124,.431,.458},{.05,.059,.062},false);
        upholster(m,cloth,c+V{-.557*sign,0.,.692},{.13,.366,.182},{.081,.053,.069},false);
        upholster(m,Linen,c+V{-.412*sign,-.171,.687},{.082,.183,.184},{.029,.05,.071},false);
        for(int k:{-1,1})m.box(Bronze,c+V{-.695*sign,k*.373,1.134},{.011,.013,.399});
    }
}
void desk(Model& m,V pos,double dir){
    m.box(CherryWood,pos-V{0.,0.,.047},{.52,1.371,.11});
    m.box(CamphorWood,pos,{.54,1.428,.047});
    m.box(Bronze,pos+V{.27*dir,0.,-.037},{.018,1.416,.019});
    for(int k:{-1,1}){
        m.box(CherryWood,pos+V{0.,k*.643,-.367},{.513,.076,.739});
        m.box(Stripe,pos+V{.256*dir,k*.643,-.364},{.023,.019,.7});
    }
    readingLamp(m,pos+V{-.074*dir,-.445,.037},false);
    m.box(CocoaWeave,pos+V{.012*dir,.139,.029},{.437,.53,.009});
    m.box(Enamel,pos+V{.054*dir,.118,.04},{.29,.231,.009});
    m.tube(Bronze,pos+V{.091*dir,.331,.04},pos+V{-.087*dir,.337,.04},.009,8);
}
void wetRoom(Model& m,double d,double length){
    const V center{-d,-.456,floor};
    m.box(Tile,center+V{0.,0.,.019},{length,2.038,.036});
    m.box(Alloy,center+V{0.,.649,.416},{length-.094,.437,.757});
    m.tube(Enamel,center+V{0.,.63,.794},center+V{0.,.63,.859},.243,14);
    m.tube(Silver,center+V{0.,.783,.816},center+V{0.,.783,.97},.024,9);
    m.box(Linen,center+V{.013,.143,.962},{length-.016,.037,1.887});
    m.tube(Silver,center+V{0.,-.743,.141},center+V{0.,-.743,1.892},.02,7);
    m.tube(Silver,center+V{0.,-.723,1.874},center+V{0.,-.607,1.846},.071,13);
}
void corridor(Model& m,double a,double b,double gate,int number,Surface wood=CherryWood){
    for(int j:{-1,1}){
        const double d=gate+j*.369,e=j>0?b:a;
        m.box(wood,{-.5*(d+e),.64,2.272},{std::abs(e-d),.065,2.341});
        m.box(Bronze,{-d,.648,2.13},{.027,.081,2.041});
        m.box(Stripe,{-.5*(d+e),.677,1.279},{std::abs(e-d),.016,.011});
    }
    V c{-gate,.642,2.262};
    m.box(CamphorWood,c,{.704,.036,2.267});
    for(int j=-6;j<=6;j++)m.box(CherryWood,c+V{.054*j,.029,0.},{.041,.015,2.239});
    m.box(Seal,c+V{0.,.047,.309},{.409,.022,.194});
    numberPlate(m,c+V{0.,.067,.309},{0.,1.,0.},{-1.,0.,0.},std::to_string(number),.091,Stripe,Seal,false);
    m.box(Bronze,c+V{-.261,.049,-.186},{.047,.087,.196});
    m.box(DeckLamp,c+V{0.,.192,1.011},{.608,.077,.052});
}
void suiteBed(Model& m,Seating* seats,double d,int j,bool night,bool single,bool wide){
    // The two narrower rooms in 86-401 use a second fold-down berth.
    const int sign=j==2?1:-1;
    const V base{-d,-.462,floor};
    const Surface wood=single?CamphorWood:CherryWood;
    const Surface cloth=night?CocoaWeave:GoldWeave;
    const double rear=.988*sign;
    for(int k:{-1,1}){
        if(single && k==1)continue;
        V a=base+V{0.,k*.521,0.};
        if(single)a.y+=.147;
        berth(m,a,sign,cloth,seats,night);
        V lamp=a+V{-.889*sign,.036,1.682};
        m.box(wood,lamp,{.132,.354,.333});
        m.box(DeckLamp,lamp+V{.073*sign,0.,-.013},{.063,.232,.166});
        m.box(Bronze,lamp+V{.098*sign,0.,-.087},{.021,.247,.022});
        if(single){
            m.box(CherryWood,a+V{0.,0.,1.198},{2.,.896,.042});
            berth(m,a+V{0.,0.,.896},sign,CocoaWeave,seats,true,true);
            for(int n:{-1,1})m.tube(Bronze,a+V{.68*n,.46,1.224},a+V{.68*n,.46,1.627},.014,8);
            m.tube(Bronze,a+V{-.68,.46,1.598},a+V{.68,.46,1.598},.016,8);
        }
    }
    headboard(m,base+V{-rear,0.,1.144},sign,2.123,wood);
    if(!single){
        m.box(wood,base+V{-.924*sign,0.,1.085},{.116,.128,2.132});
        m.box(DeckLamp,base+V{-.863*sign,0.,1.249},{.015,.088,.764});
    }
    if(!wide)desk(m,base+V{1.899*sign,-.13,.759},-sign);
    else m.tube(Silver,base+V{1.126*sign,-.975,.898},base+V{2.429*sign,-.975,.898},.021,12);
}
void sleeping(Model& m,Plan p,Seating* seats){
    slab(m,0.,p.end(),floor,Carpet);
    above(m,0.,p.end(),p.mixed()?CamphorWood:CherryWood);
    const double start=p.mixed()?1.913:2.251,end=p.mixed()?17.267:18.038;
    divider(m,start,1.06,CherryWood);
    divider(m,end,1.06,CherryWood);
    for(int i=0;i<3;i++){
        bool single=p.mixed() && i<2;
        double a=p.mixed()?(i==0?start:i==1?6.052:10.321):(i==0?start:i==1?7.144:12.583);
        double b=p.mixed()?(i==0?6.052:i==1?10.321:end):(i==0?7.144:i==1?12.583:end);
        const double d=i==2?b-1.053:a+1.053;
        const double bath=i==2?a+.708:b-.739;
        corridor(m,a,b,d+(i==2?-1.237:1.237),100*(p.car+1)+i+1);
        suiteBed(m,seats,d,i,p.car==2 || p.car==7 || single,single,p.mixed() && i==2);
        wetRoom(m,bath,single?.948:1.373);
        V wall{-bath+(i==2?-.71:.721),-.461,2.254};
        headboard(m,wall,i==2?-1:1,2.096,CherryWood);
        if(i<2)m.box(CherryWood,{-b,-.463,2.196},{.08,2.067,2.251});
        m.box(DeckLamp,{-(a+b)*.5,-.509,3.464},{b-a-.199,.086,.024});
        m.box(CherryWood,{-p.sleeper(i),-1.443,1.872},{1.957,.198,.044});
        for(int n:{-1,1})m.box(Bronze,{-p.sleeper(i)+n*1.139,-1.519,2.523},{.04,.021,1.273});
    }
}

void privateSuite(Model& m,Seating* seats){
    slab(m,0.,4.725,floor,Carpet);
    slab(m,15.575,20.3,floor,Tile);
    auto floorPart=[&](double a,double b,double y,double w,double h,Surface mat){
        m.box(mat,{-(a+b)*.5,y,h-.036},{b-a,w,.072});
    };
    floorPart(5.97,14.33,.969,1.023,passage,Carpet);
    floorPart(4.725,5.97,-.53,2.04,floor,Carpet);
    floorPart(13.888,15.575,-.53,2.04,floor,Tile);
    floorPart(4.992,13.888,-.53,2.04,raised,CamphorWood);
    floorPart(5.97,14.33,1.006,1.031,raised,CamphorWood);
    above(m,0.,4.992,CamphorWood);
    above(m,17.863,20.3,CamphorWood);
    // The service passage is offset under the large windows. The
    // passenger living space extends across the full width above it.
    m.box(CamphorWood,{-9.444,0.,3.936},{8.894,1.814,.047});
    m.box(Linen,{-9.444,-1.089,3.677},{8.887,.421,.148});
    m.box(DeckLamp,{-9.444,-.902,3.593},{8.883,.033,.065});
    m.box(Linen,{-15.906,0.,3.729},{4.003,1.916,.052});
    m.box(CamphorWood,{-10.15,.445,1.104},{10.844,.087,1.922});
    m.box(DeckLamp,{-10.15,.501,1.969},{8.325,.047,.036});
    for(int side:{-1,1}){
        const double first=side==1?15.575:4.725;
        const double stair=side==1?15.133:3.747;
        for(int n=0;n<5;n++){
            double x=-first+side*(n+.5)*.249;
            m.box(Carpet,{x,.969,floor-(n+1)*(floor-passage)*.2-.091},{.249,.947,.182});
            x=-stair+side*(n+.5)*.249;
            m.box(CamphorWood,{x,-.01,floor+(n+1)*(raised-floor)*.2-.105},{.25,1.18,.21});
        }
    }
    divider(m,2.337,1.045,CamphorWood);
    divider(m,18.062,1.035,CamphorWood);
    m.box(CamphorWood,{-3.452,.585,2.292},{2.201,.069,2.349});
    m.box(CamphorWood,{-16.342,.642,2.239},{3.407,.056,2.246});
    for(double a:{5.144,9.281,13.709})
        for(int j:{-1,1}){
            m.box(CamphorWood,{-a,j*1.341,2.842},{.096,.397,1.774});
            m.box(Bronze,{-a,j*1.134,2.844},{.028,.027,1.731});
        }
    // Two seats can be made into extra beds opposite the private
    // dining table. Keep the visitor's balcony on the entry level.
    for(int j:{-1,1}){
        V c{-7.083+j*.853,-1.111,raised};
        if(seats)seats->push_back({c+V{0.,0.,.464},pi*.5});
        m.box(Seal,c+V{0.,0.,.238},{1.695,.736,.271});
        upholster(m,MossFabric,c+V{0.,0.,.444},{.842,.397,.123},{.091,.064,.053},false);
        upholster(m,MossFabric,c+V{0.,-.309,.838},{.856,.099,.411},{.047,.049,.058},false);
        for(int s:{-1,1})upholster(m,Linen,c+V{.417*s,-.079,.739},
            {.242,.063,.217},{.059,.034,.061},false);
        V table{-6.467,.343,raised+.671};
        m.box(CamphorWood,table-V{.487*j,0.,.347},{.082,.637,.693});
        loungeSeat(m,{-6.466+j*.487,1.04,raised},-pi*.5,SandWeave,false);
        V b{-11.527+.537*j,-.316,raised};
        if(seats)seats->push_back({b+V{0.,0.,.49},pi*.5});
        m.box(CamphorWood,b+V{0.,.012,.152},{1.06,2.214,.302});
        upholster(m,Linen,b+V{0.,0.,.451},{.533,1.10,.174},{.056,.098,.043});
        upholster(m,MossFabric,b+V{0.,.613,.619},{.536,.384,.067},{.038,.038,.049},false);
        for(double y:{-.562,-.879})
            upholster(m,Linen,b+V{0.,y,.717},{.454,.193,.121},{.092,.078,.076},false);
        m.box(CamphorWood,b+V{0.,-1.132,.905},{1.079,.114,1.72});
        for(int i=-2;i<=2;i++)m.box(Linen,b+V{.199*i,-1.071,1.244},{.187,.051,.991});
        V n{-11.527+1.529*j,-1.106,raised+.708};
        m.box(Linen,n-V{0.,0.,.375},{.818,.864,.69});
        m.box(Alloy,n,{.864,.894,.066});
        readingLamp(m,n+V{0.,0.,.041},true);
    }
    m.box(Linen,{-6.467,.343,raised+.691},{1.544,.804,.066});
    for(double d:{5.211,9.352,13.73}){
        m.box(CamphorWood,{-d,-.492,2.997},{.165,2.046,1.727});
        if(d<12){
            V picture{-d+(d<6?-.094:.094),-.472,3.158};
            m.box(Bronze,picture,{.023,1.044,.586});
            m.box(Linen,picture,{.031,.989,.531});
            for(int k:{-1,1})for(int j=-5;j<5;j++){
                auto at=[&](int u){return picture+V{.023*k,.093*u,.116*std::sin(.832*u+.34*k)};};
                m.beam(j<0?Stripe:MossFabric,at(j),at(j+1),.014,.027);
            }
        }
        m.box(DeckLamp,{-d-.071,.505,3.237},{.016,.023,.677});
        m.box(DeckLamp,{-d+.091,.505,3.237},{.016,.023,.677});
    }
    for(int j:{-1,1}){
        V place{-6.467+.431*j,.317,raised+.724};
        m.box(SandWeave,place+V{0.,0.,.005},{.451,.736,.011});
        m.tube(Bronze,place+V{0.,.068,.01},place+V{0.,.068,.023},.171,18);
        m.tube(Enamel,place+V{0.,.068,.023},place+V{0.,.068,.035},.157,18);
        m.tube(CabGreen,place+V{.141*j,-.223,.013},place+V{.141*j,-.223,.123},.061,14);
    }
    // Inset porcelain tub and the ledges below the bathroom skylight.
    V tub{-15.928,-.824,floor};
    m.box(Linen,tub+V{0.,0.,.225},{2.282,1.107,.447});
    m.box(CabTurquoise,tub+V{0.,0.,.453},{2.194,1.023,.016});
    for(int j:{-1,1}){
        m.box(Enamel,tub+V{0.,.538*j,.488},{2.313,.102,.131});
        m.box(Enamel,tub+V{1.116*j,0.,.488},{.105,1.078,.131});
        m.tube(Silver,tub+V{.705+.139*j,-.466,.518},tub+V{.705+.139*j,-.466,.61},.043,11);
        m.box(Tile,tub+V{1.426*j,.169,.229},{.507,1.616,.456});
        for(int n=0;n<3;n++)
            upholster(m,Linen,tub+V{1.433*j,-.19,.536+n*.079},{.21,.27,.042},{.04,.038,.03},false);
    }
    m.tube(Silver,tub+V{.705,-.458,.514},tub+V{.705,-.458,.807},.032);
    m.tube(Silver,tub+V{.705,-.458,.806},tub+V{.705,-.163,.806},.031);
    m.tube(Silver,tub+V{.705,-.153,.768},tub+V{.705,-.153,.824},.04);
}
void table(Model& m,V c,double breadth){
    m.box(Seal,c+V{0.,0.,.041},{.527,.509,.074});
    m.tube(Bronze,c,c+V{0.,0.,.713},.071);
    m.box(CherryWood,c+V{0.,0.,.681},{.857,breadth-.031,.043});
    m.box(Linen,c+V{0.,0.,.707},{.911,breadth,.027});
}
void place(Model& m,V c,double sign){
    // A fluted bowl, two pieces of confectionery and a tea service.
    m.tube(Bronze,c,c+V{0.,0.,.014},.147,20);
    m.tube(Enamel,c+V{0.,0.,.011},c+V{0.,0.,.024},.143,20);
    m.tube(CabGreen,c+V{0.,0.,.023},c+V{0.,0.,.026},.114,20);
    for(int j:{-1,1}){
        V p=c+V{0.,.046*j,.068};
        upholster(m,j==1?PlumWeave:SandWeave,p,{.057,.043,.041},{.043,.04,.032},false);
        m.box(Stripe,p+V{0.,0.,.041},{.034,.014,.003});
        m.tube(CherryWood,c+V{-.149,.158*sign+j*.006,.016},c+V{.097,.158*sign+j*.006,.016},.004,6);
    }
    V tea=c+V{.143*sign,-.2*sign,0.};
    m.tube(CamphorWood,tea,tea+V{0.,0.,.012},.069);
    m.tube(Enamel,tea+V{0.,0.,.011},tea+V{0.,0.,.112},.052,16);
    m.tube(MossFabric,tea+V{0.,0.,.112},tea+V{0.,0.,.114},.042,16);
}
void restaurant(Model& m,Plan p){
    slab(m,0.,10.036,floor,CocoaWeave);
    slab(m,10.036,p.end(),floor,Tile);
    above(m,0.,p.end(),Linen,3.671);
    divider(m,.523,0.,CherryWood);
    for(int k:{-1,1})for(int i=0;i<4;i++){
        double d=1.719+2.405*i;
        bool wide=k==1?i==1:i==2;
        const V c{-d,(wide?.961:1.133)*k,floor};
        table(m,c,wide?1.139:.779);
        for(int n:{-1,1}){
            for(int j=0;j<=(wide?1:0);j++){
                const double y=wide?.288*(j?1:-1):0.;
                loungeSeat(m,c+V{.741*n,y,0.},n==1?pi:0.,IndigoWeave,false);
                place(m,c+V{.246*n,y,.722},-n);
            }
        }
        readingLamp(m,c+V{0.,k*(wide?.453:.267),.727},true);
        for(int n:{-1,1}){
            V curtain{-d+1.099*n,1.449*k,2.522};
            for(int j=-1;j<=1;j++)m.tube(GoldWeave,curtain+V{j*.049,0.,-.724},
                curtain+V{j*.064,0.,.715},.048,8);
        }
        m.box(CherryWood,{-d,k*1.452,1.842},{2.377,.156,.053});
        m.box(Bronze,{-d,k*1.371,1.841},{2.381,.022,.029});
        m.box(DeckLamp,{-d,k*.457,3.601},{2.211,.086,.023});
    }
    // Open galley, serving shelf and an extraction canopy.
    for(int j=0;j<5;j++){
        const V c{-10.796-j*1.143,-.464,floor};
        m.box(Alloy,c+V{0.,0.,.432},{1.14,.764,.837});
        m.box(Silver,c+V{0.,0.,.861},{1.14,.793,.046});
        for(int i=0;i<3;i++){
            m.box(Iron,c+V{0.,.389,.24+i*.22},{1.11,.017,.197});
            m.box(Alloy,c+V{0.,.401,.245+i*.22},{1.073,.019,.164});
            m.box(Silver,c+V{0.,.431,.282+i*.22},{.365,.037,.021});
        }
        for(int k:{-1,1}){
            V plate=c+V{.272*k,0.,.887};
            m.tube(Seal,plate,plate+V{0.,0.,.023},.216,14);
            if(!(j%2)){
                m.tube(Copper,plate+V{0.,0.,.024},plate+V{0.,0.,.224},.164,16);
                m.tube(Silver,plate+V{0.,0.,.222},plate+V{0.,0.,.238},.171,16);
                m.tube(Seal,plate+V{0.,0.,.237},plate+V{0.,0.,.277},.039,9);
            }
        }
    }
    m.box(Timber,{-13.28,-.43,3.017},{6.469,1.306,.535});
    m.box(Alloy,{-13.28,-.43,2.756},{6.496,1.336,.086});
    m.box(DeckLamp,{-13.28,-.43,2.706},{6.351,.104,.025});
    m.box(CherryWood,{-12.419,.337,1.621},{4.458,.194,1.017});
    m.box(Body,{-12.419,.337,2.137},{4.489,.541,.037});
    m.box(Bronze,{-12.419,.581,2.121},{4.481,.029,.022});
    divider(m,16.66,.938,CherryWood);
}

void salon(Model& m,Plan p){
    slab(m,0.,p.end(),floor,CocoaWeave);
    above(m,0.,p.end(),Linen,3.687);
    divider(m,2.111,0.,CherryWood);
    divider(m,16.628,0.,CherryWood);
    for(int k:{-1,1}){
        m.box(Bronze,{-9.447,.496*k,3.616},{14.459,.019,.021});
        m.box(DeckLamp,{-9.447,.526*k,3.613},{14.468,.019,.016});
        for(int j=0;j<9;j++){
            V at{-2.736-1.651*j,1.395*k,1.864};
            m.box(CherryWood,at,{1.679,.216,.089});
            m.box(Stripe,at+V{0.,-.114*k,-.014},{1.687,.019,.017});
        }
    }
    for(int j=0;j<4;j++){
        double x=-4.024-1.889*j;
        V c{x,-1.325,floor};
        m.tube(Bronze,c,c+V{0.,0.,.526},.049);
        m.tube(CherryWood,c+V{0.,0.,.522},c+V{0.,0.,.558},.204,17);
        for(int k:{-1,1})loungeSeat(m,{x+k*.435,-1.019,floor},pi*.5+k*.389,CocoaWeave);
        readingLamp(m,c+V{0.,0.,.569},true);
    }
    for(int j=0;j<7;j++){
        double x=-3.66-j*.801;
        V pos{x,1.082+.175*std::cos(pi*j/3.),floor};
        m.box(Seal,pos+V{0.,0.,.201},{.817,.629,.373});
        upholster(m,MossFabric,pos+V{0.,0.,.451},{.408,.416,.109},{.069,.066,.044},false);
        upholster(m,MossFabric,pos+V{0.,.318,.837},{.409,.093,.376},{.042,.029,.05},false);
        if(j%2==0)upholster(m,GoldWeave,pos+V{.119,.124,.739},{.206,.074,.207},{.047,.044,.066},false);
    }
    // A four-stool counter. The inset shelves are backlit beyond the
    // brass rails. Rows of blue and white tea bowls are turned separately.
    m.box(CherryWood,{-12.977,1.304,2.244},{5.728,.452,2.291});
    m.box(Linen,{-13.193,1.063,2.607},{4.612,.038,1.133});
    for(int j=0;j<3;j++){
        V shelf{-13.193,.918,2.136+.329*j};
        m.box(CherryWood,shelf,{4.733,.366,.062});
        m.box(DeckLamp,shelf-V{0.,-.104,.034},{4.613,.041,.034});
        m.tube(Bronze,shelf+V{2.316,-.182,.107},shelf+V{-2.316,-.182,.107},.017,7);
        for(int i=-7;i<=7;i++){
            V q=shelf+V{i*.299,0.,.031};
            auto mat=(j+i)%3==0?Blue:(i+j)%5==0?MossFabric:Enamel;
            m.tube(mat,q,q+V{0.,0.,.159},.092,9);
            m.tube(Stripe,q+V{0.,0.,.144},q+V{0.,0.,.159},.095,9);
            m.tube(Body,q+V{0.,0.,.159},q+V{0.,0.,.164},.081,9);
        }
    }
    m.box(CherryWood,{-12.786,.051,1.612},{4.856,.518,.991});
    m.box(Bronze,{-12.786,.051,2.102},{4.957,.899,.051});
    m.box(Seal,{-12.786,.051,2.153},{4.977,.911,.073});
    m.box(DeckLamp,{-12.786,-.258,2.066},{4.848,.041,.022});
    for(int i=0;i<37;i++)m.box(CamphorWood,{-10.58-i*.124,-.224,1.598},{.046,.037,.866});
    for(int j=0;j<4;j++){
        V a{-11.337-.903*j,-.687,floor};
        m.tube(Seal,a,a+V{0.,0.,.036},.231,14);
        m.tube(Bronze,a,a+V{0.,0.,.678},.043,10);
        m.tube(MossFabric,a+V{0.,0.,.643},a+V{0.,0.,.761},.232,16);
        m.tube(Stripe,a+V{0.,0.,.684},a+V{0.,0.,.695},.235,16);
        place(m,{a.x,-.114,2.194},1.);
    }
    m.box(CherryWood,{-18.941,.993,2.226},{1.923,1.099,2.199});
    m.box(CherryWood,{-18.941,-.993,2.226},{1.923,1.099,2.199});
}
}
void interior(Model& m,Plan p,Seating* seats){
    if(p.cab())return lookout(m,p);
    if(p.suite())return privateSuite(m,seats);
    if(p.dining())return restaurant(m,p);
    if(p.lounge())return salon(m,p);
    sleeping(m,p,seats);
}
}
