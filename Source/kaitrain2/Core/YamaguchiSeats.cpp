#include "Yamaguchi.h"
#include "NumberPlate.h"

namespace rail::yama {
namespace {
constexpr V up={0,0,1};
constexpr double lamps=3.511;

void globe(Model& m,double d,bool green){
    V p={-d,0,lamps};
    auto ring=[&](double a,double b,double r,Surface s){m.tube(s,p+up*a,p+up*b,r,16);};
    ring(.032,.211,.116,CherryWood);
    ring(.019,.051,.176,PersimmonWood);
    ring(.001,.031,.149,Bronze);
    ring(-.016,.006,.103,Seal);
    ring(-.048,-.009,.127,Bronze);
    ring(-.141,-.048,.121,StripLamp);
    ring(-.169,-.141,.094,StripLamp);
    ring(-.184,-.169,.062,StripLamp);
    if(green){
        ring(-.121,-.103,.128,Stripe);
        ring(-.034,.027,.161,Bronze);
        ring(-.041,-.035,.144,Seal);
    }
}

void parcelRack(Model& m,double from,double to,int k,bool green){
    auto p=[k](double d,double y,double h){return V{-d,y*k,h};};
    const double mid=.5*(from+to),length=to-from;
    m.box(Bronze,p(mid,.811,2.981),{length,.032,.052});
    m.box(PersimmonWood,p(mid,1.264,2.957),{length,.069,.126});
    for(int i=0;i<11;i++)m.box(Bronze,p(mid,.831+.039*i,2.994),{length,.012,.014});
    for(double d=from;d<to+.08;d+=green?greenPitch:pitch){
        m.beam(Bronze,p(d,1.267,3.201),p(d,.834,3.004),.025,.031);
        m.box(Bronze,p(d,1.056,2.986),{.021,.49,.042});
        m.box(Bronze,p(d,1.254,3.119),{.054,.047,.245});
        m.tube(Bronze,p(d,1.149,3.057),p(d+.001,1.147,3.067),.055,9);
        m.tube(Stripe,p(d,.823,2.941),p(d,.823,3.031),.026,9);
    }
}

void curtain(Model& m,double d,double width,int k){
    for(int j:{-1,1}){
        // Pleats taper into a brass tie and flare again at the hem.
        auto p=[=](int row,int i){
            double f=i/8.;
            double t=row==1?.05:row==2?.167:.195;
            double y=1.196+.029*(i%2)+(row==1?.017:0.);
            return V{-d+j*(width*.5+.069-f*t),k*y,row==0?1.995+.015*std::cos(i):row==1?2.264:2.928};
        };
        for(int i=0;i<8;i++)for(int row:{0,1})
            m.quad(SandWeave,p(row,i),p(row+1,i),p(row+1,i+1),p(row,i+1));
        m.box(Bronze,{-d+j*(width*.5+.043),1.206*k,2.263},{.099,.058,.051});
    }
}

void saloonEnds(Model& m,double d,Surface wood,double halfDoor=.404){
    m.box(wood,{-d,0,3.266},{.089,2.628,.607});
    for(int k:{-1,1}){
        double y=.5*(1.29+halfDoor),w=1.292-halfDoor;
        m.box(wood,{-d,y*k,2.103},{.067,w,1.945});
        m.box(PersimmonWood,{-d,k*halfDoor,2.088},{.094,.067,1.967});
        for(double h:{1.266,1.964,2.847})
            m.box(PersimmonWood,{-d,k*y,h},{.079,w,.046});
        for(double n:{-.279,.279})
            m.box(PersimmonWood,{-d,(y+n)*k,1.609},{.078,.036,.604});
    }
    m.box(CherryWood,{-d,0,1.536},{.043,2*halfDoor,.8});
    m.quad(Glazing,{-d,-halfDoor,1.927},{-d,halfDoor,1.927},{-d,halfDoor,3.059},{-d,-halfDoor,3.059});
    m.box(Bronze,{-d,-halfDoor+.057,2.017},{.108,.027,.223});
    m.box(PersimmonWood,{-d,0,2.974},{.091,2.578,.054});
    for(double k:{-1.,1.}){
        m.box(CherryWood,{-d+.071*k,0,3.201},{.091,.279,.285});
        m.box(StripLamp,{-d+.114*k,0,3.203},{.055,.227,.236});
        m.box(Bronze,{-d+.121*k,0,3.203},{.05,.014,.241});
    }
}

void table(Model& m,V c,double depth,double width){
    m.box(BoilerBlack,{c.x,c.y,1.513},{.073,.078,.738});
    m.box(BoilerBlack,{c.x,c.y,1.16},{.289,.258,.048});
    m.box(CabSlate,c-up*.082,{depth-.073,width-.081,.064});
    m.box(PersimmonWood,c-up*.031,{depth,width,.061});
    m.box(CamphorWood,c,{depth-.013,width-.014,.018});
    m.box(Stripe,c-up*.036,{depth+.003,width+.004,.009});
}

void boxBay(Model& m,Plan plan,int j,int k,Seating* places){
    const double x=-plan.window(j),y=.815*k;
    for(int direction:{-1,1}){
        auto p=[=](double offset,double t,double z){return V{x+direction*(offset-.85),y+k*t,z};};
        // Leave a wide central approach in the first bay entered from
        // car 5's accessible vestibule.
        const bool reduced=plan.wood() && j==5 && direction>0;
        double half=reduced?.234:.461;
        double offset=reduced?.219:0;
        V foot=p(.311,offset,1.304);
        m.box(CabSlate,foot,{.273,half*1.729,.332});
        m.box(Seal,p(.318,offset,1.457),{.475,2*half,.068});
        m.box(CherryWood,p(.026,offset,1.886),{.044,2*half+.037,1.242});
        m.box(CamphorWood,p(.029,offset,2.501),{.062,2*half+.06,.047});
        auto cushion=plan.cloth();
        upholster(m,cushion,p(.298,offset,1.532),{.244,half,.079},{.053,.024,.047},false);
        upholster(m,cushion,p(.102,offset,2.018),{.061,half-.013,.456},{.033,.031,.031},false);
        m.box(PersimmonWood,p(.077,offset-half,2.037),{.111,.034,.961});
        m.box(Bronze,p(.079,offset-half-.021,2.457),{.054,.011,.041});
        V a=p(.089,offset-half,1.838),b=p(.52,offset-half,1.838);
        m.beam(BoilerBlack,p(.447,offset-half,1.472),b,.029,.042);
        m.beam(CherryWood,a,b,.065,.052);
        m.beam(CamphorWood,a+up*.024,b+up*.024,.06,.014);
        m.tube(Bronze,b-V{.014*direction,0,0},b+V{.014*direction,0,0},.027,7);
        if(places)for(double dy:{-.236,.236}){
            if(reduced && dy<0)continue;
            places->push_back({p(.314,dy,1.611),direction>0?0.:pi});
        }
    }
    table(m,{x,k*.931,1.892},.508,.706);
    m.box(Linen,{x,1.248*k,1.727},{.172,.046,.096});
    for(int i=0;i<4;i++)m.box(Seal,{x-.056+.038*i,1.222*k,1.729},{.009,.009,.032});
    m.box(CherryWood,{x,1.247*k,2.915},{1.465,.064,.056});
    // The blinds hang under the brass parcels rack.
    for(int i=0;i<4;i++)m.box(SandWeave,{x,1.263*k,2.817+.026*i},{1.411,.02,.035});
    for(double u:{-.612,.612}){
        V p={x+u,k*1.25,2.735};
        m.box(Bronze,p,{.109,.033,.054});
        m.box(Seal,p+V{0,-k*.018,0},{.095,.012,.033});
    }
}

void premium(Model& m,double d,double y,int direction,Seating* places,bool boothSeat=false){
    auto p=[=](double x,double t,double z){return V{-d+direction*x,y+t,z};};
    m.box(BoilerBlack,p(0,0,1.332),{.258,.286,.364});
    m.box(Seal,p(0,0,1.15),{.416,.443,.035});
    m.box(PersimmonWood,p(.007,0,1.472),{.502,.538,.06});
    upholster(m,PlumWeave,p(.035,0,1.549),{.245,.24,.079},{.066,.053,.053},false);
    V low=p(-.182,0,1.583),high=p(boothSeat?-.263:-.377,0,2.539);
    V tilt=(high-low).unit(),side{0,1,0};
    V ahead=side.cross(tilt)*direction;
    m.beam(PlumWeave,low,high,.499,.154);
    upholster(m,PlumWeave,low+up*.172+ahead*.038,{.103,.241,.164},{.042,.032,.071},false);
    upholster(m,PlumWeave,high-up*.205,{.097,.251,.254},{.049,.047,.053},false);
    // A cream cloth over both faces of the wine-coloured headrest.
    upholster(m,Linen,high-up*.041,{.112,.238,.122},{.061,.055,.058},false);
    m.beam(Linen,high-ahead*.109-up*.019,high-ahead*.109-up*.203,.447,.022);
    for(double k:{-1.,1.}){
        V a=p(-.194,.249*k,1.652),b=p(.213,.249*k,1.652);
        m.beam(PersimmonWood,a,b,.054,.27);
        m.beam(CamphorWood,a+up*.12,b+up*.12,.059,.065);
        m.beam(Linen,a+up*.157,b+up*.157,.061,.032);
        m.box(Bronze,p(.162,.281*k,1.712),{.044,.016,.026});
    }
    if(places)places->push_back({p(0,0,1.622),direction>0?0.:pi});
}

void lounge(Model& m,Seating* seats){
    for(int k:{-1,1}){
        const bool single=k>0;
        const double y=(single?.896:.727)*k;
        for(int direction:{-1,1}){
            auto d=booth+direction*.851;
            if(single)premium(m,d,y,direction,seats,true);
            else for(double offset:{-.271,.271})premium(m,d,y+offset,direction,seats,true);
        }
        table(m,{-booth,y,1.92},.678,single?.667:1.008);
        curtain(m,booth,1.408,k);
        for(int row=0;row<6;row++){
            double d=greenSeat(row);
            curtain(m,d,.93,k);
            if(single)premium(m,d,.952,1,seats);
            else{
                premium(m,d,-.951,1,seats);
                if(row>0)premium(m,d,-.409,1,seats);
            }
            m.box(Stripe,{-d+.181,k*1.219,2.878},{.105,.061,.063});
        }
        parcelRack(m,5.838,13.424,k,true);
        curtain(m,14.012,.895,k);
        for(double d:{16.092,18.088})curtain(m,d,1.463,k);
        // Unreserved seats in the observation saloon. Keep the
        // centre clear to the wood-and-glass end door.
        for(int j=0;j<(single?3:4);j++){
            const double d=single?15.733+1.286*j:16.079+.684*j;
            V a={-d,.949*k,1.488};
            m.box(PersimmonWood,a-up*.133,{.625,.458,.347});
            upholster(m,PlumWeave,a+up*.066,{.346,.301,.097},{.061,.05,.066},false);
            upholster(m,PlumWeave,a+V{0,.241*k,.343},{.343,.123,.324},{.059,.054,.071},false);
            upholster(m,Linen,a+V{0,.23*k,.622},{.337,.131,.067},{.05,.043,.021},false);
            if(single || j==3)for(double v:{-.353,.353}){
                if(!single && v>0)continue;
                V side=a+V{v,0,.137};
                m.box(PlumWeave,side,{.094,.617,.364});
                upholster(m,Linen,side+V{0,0,.184},{.058,.318,.034},{.018,.024,.022},false);
            }
        }
        if(!single){
            m.box(PlumWeave,{-15.713,k*.95,1.631},{.102,.606,.352});
            m.box(Linen,{-15.713,k*.95,1.814},{.103,.608,.027});
        }
        m.box(Bronze,{-17.011,k*1.233,3.079},{3.826,.031,.048});
        m.box(PersimmonWood,{-17.083,k*.803,3.461},{4.007,.216,.073});
        for(double d:{15.668,16.555,17.444,18.333})
            m.box(StripLamp,{-d,k*.803,3.421},{.748,.15,.019});
    }
    saloonEnds(m,3.15,CherryWood);
    saloonEnds(m,partition,CherryWood);
    m.box(CherryWood,{-3.632,0,3.45},{.09,2.538,.167});
    for(double d:{booth,6.482,8.974,11.448,13.758})globe(m,d,true);
    for(double k:{-1.,1.}){
        m.box(PersimmonWood,{-9.118,.379*k,3.654},{11.81,.04,.112});
        m.box(Bronze,{-9.118,.378*k,3.596},{11.828,.036,.018});
        m.box(CherryWood,{-9.118,1.221*k,3.197},{11.828,.126,.201});
    }
    m.box(CherryWood,{-2.399,-.437,2.254},{1.473,.086,2.235});
    m.box(CherryWood,{-1.698,-.874,2.254},{.084,.862,2.242});
}

void exhibit(Model& m,bool separate){
    constexpr double x=-15.479;
    // The drive wheels sit just above two test rollers in the
    // illuminated museum case in Naha 35 4001.
    m.box(PersimmonWood,{x,.987,1.512},{2.943,.614,.771});
    m.box(CherryWood,{x,.955,1.871},{3.029,.748,.093});
    m.box(CamphorWood,{x,.937,1.927},{2.949,.679,.039});
    for(int i=0;i<3;i++){
        V p={x+(i-1)*.91,.644,1.476};
        m.box(CherryWood,p,{.859,.101,.471});
        m.box(Stripe,p+V{0,-.052,.069},{.172,.049,.026});
    }
    m.box(CherryWood,{x,.918,2.473},{3.018,.735,.074});
    m.box(StripLamp,{x,.844,2.428},{2.588,.181,.026});
    m.box(CherryWood,{x,1.219,2.176},{2.889,.072,.581});
    for(int k:{-1,1}){
        for(double y:{.608,1.215})
            m.box(Bronze,{x+1.474*k,y,2.211},{.047,.049,.518});
        m.box(BoilerBlack,{x,.924+.057*k,1.984},{2.301,.013,.012});
    }
    for(int i=0;i<29;i++)
        m.box(Timber,{x+1.108-i*.079,.924,1.962},{.027,.21,.031});
    if(!separate){
        // One silhouette on the shelf in distant road and works
        // views. The shop uses the full locomotive and running gear.
        for(int i=0;i<6;i++){
            V a={x-.07+.086*i,.841,2.036};
            m.tube(Paint,a,a+V{0,.159,0},.046,9);
        }
        m.box(BoilerBlack,{x-.37,.927,2.098},{.452,.151,.152});
        m.tube(Paint,{x-.085,.921,2.156},{x+.542,.921,2.156},.066,12);
        m.tube(Paint,{x+.453,.927,2.141},{x+.453,.927,2.224},.031,8);
    }
    m.box(CamphorWood,{x,.937,2.797},{3.043,.634,.631});
    m.box(Linen,{x,.616,2.813},{2.957,.022,.578});
    numberPlate(m,{x,.593,2.902},{0,-1,0},{1,0,0},"SL YAMAGUCHI",.108,Stripe,CabBlue);
    numberPlate(m,{x,.594,2.681},{0,-1,0},{1,0,0},"1937",.065,Body,Linen,false);
    for(int k:{-1,1}){
        V a={x+1.05*k,.583,2.811};
        m.tube(Bronze,a,a-V{0,.029,0},.199,26);
        m.tube(k>0?Yellow:MossFabric,a-V{0,.029,0},a-V{0,.047,0},.169,26);
        numberPlate(m,a-V{0,.056,0},{0,-1,0},{1,0,0},k>0?"1":"35",.091,k>0?Body:Linen,Seal,false);
    }
    // Shop counter, souvenir shelves and a small footplate simulator.
    m.box(CherryWood,{-18.287,.935,1.621},{1.811,.679,.955});
    m.box(PersimmonWood,{-18.254,.898,2.074},{1.902,.841,.096});
    for(int j=0;j<3;j++){
        double z=2.314+.26*j;
        m.box(CherryWood,{-18.262,1.086,z},{1.673,.433,.047});
        m.box(Bronze,{-18.263,.863,z+.029},{1.673,.029,.026});
        for(int i=0;i<8;i++){
            V c={-17.586-i*.191,1.088,z+.114};
            if(j==1 && i<5){
                m.tube(i%2?BoilerBlack:Linen,c-up*.091,c+up*.058,.062,14);
                m.tube(Bronze,c+up*.055,c+up*.073,.064,14);
                m.tube(Seal,c+up*.066,c+up*.071,.055,14);
                m.tube(i%2?Linen:CabBlue,c-V{0,.061,0},c-V{0,.064,0},.031,13);
            }else{
                Surface paint=j==2?MossFabric:(i+j)%3?CabBlue:Carmine;
                m.box(paint,c,{.168,.233,.169});
                m.box(Linen,c+V{0,-.109,.004},{.134,.019,.102});
                m.box(Stripe,c+V{0,0,.063},{.172,.244,.016});
                m.box(Stripe,c-V{0,0,.059},{.171,.24,.01});
                numberPlate(m,c-V{0,.12,0},{0,-1,0},{1,0,0},i%2?"C57":"SL",.028,paint,Linen,false);
            }
        }
    }
    for(double k:{-1.,1.}){
        m.box(CherryWood,{-18.242+.872*k,1.087,2.508},{.051,.477,1.026});
    }
    for(int j=0;j<2;j++){
        V c={-17.74-.409*j,.829,2.304};
        m.box(j==0?CabBlue:PersimmonWood,c,{.312,.167,.362});
        m.box(Bronze,c+up*.117,{.317,.17,.023});
        numberPlate(m,c-V{0,.086,0},{0,-1,0},{1,0,0},"STEAM",.041,Linen,Seal,false);
        numberPlate(m,c-V{0,.086,.058},{0,-1,0},{1,0,0},"1937",.027,Stripe,Seal,false);
        for(int i=0;i<10;i++){
            auto loop=[&](int r){double a=r*.314;return c+V{.078*std::cos(a),-.037,.177+.087*std::sin(a)};};
            m.tube(SandWeave,loop(i),loop(i+1),.006,7);
        }
    }
    m.box(CherryWood,{-18.696,.702,2.159},{.497,.373,.062});
    m.box(Linen,{-18.697,.716,2.191},{.462,.335,.018});
    for(int j=0;j<4;j++){
        V c={-18.552-.093*j,.711,2.259};
        m.tube(Copper,c-up*.059,c+up*.044,.033,9);
        m.tube(BoilerBlack,c+up*.019,c+up*.053,.037,10);
        m.tube(CabMist,c-up*.009,c+up*.009,.034,9);
    }
    m.box(PersimmonWood,{-12.031,.984,1.742},{1.06,.611,1.192});
    m.box(BoilerBlack,{-12.032,1.123,2.431},{1.054,.21,.822});
    m.box(Console,{-12.031,.958,2.08},{1.033,.56,.148});
    for(int j=0;j<3;j++){
        V p={-12.319+j*.296,1.002,2.57};
        m.tube(Copper,p-up*.11,p-up*.345,.019,10);
        m.tube(Bronze,p-up*.141,p-up*.166,.03,11);
        m.tube(Bronze,p,p-V{0,.023,0},.13,16);
        m.tube(Linen,p-V{0,.023,0},p-V{0,.029,0},.115,16);
        for(int i=0;i<=30;i++){
            double a=-2.314+.153*i;
            bool major=i%5==0;
            V r={std::sin(a),0,std::cos(a)};
            V origin=p-V{0,.036,0};
            m.beam(i<24?BoilerBlack:Carmine,origin+r*(major?.081:.096),origin+r*.108,.003,major?.005:.003);
        }
        double a=-.933+j*.917;
        m.beam(Paint,p-V{0,.047,0},p+V{.087*std::sin(a),-.047,.087*std::cos(a)},.006,.006);
        m.tube(Seal,p-V{0,.042,0},p-V{0,.054,0},.013,10);
        numberPlate(m,p+V{0,-.046,-.042},{0,-1,0},{1,0,0},j==0?"MR":j==1?"BP":"BC",.018,Seal,Linen,false);
        m.tube(Seal,{-12.299+j*.266,.923,2.115},{-12.299+j*.266,.923,2.158},.068,11);
        m.box(Stripe,{-12.299+j*.266,.913,2.08},{.097,.198,.119});
        m.tube(Carmine,{-12.299+j*.266,.923,2.115},{-12.299+j*.266,.923,2.185},.044,9);
    }
    m.box(BoilerBlack,{-12.019,.711,2.122},{1.004,.162,.094});
    for(int j=0;j<7;j++){
        double d=-11.708-.089*j;
        m.box(j==0?MossFabric:j==3?RedLight:Linen,{d,.717,2.171},{.069,.067,.016});
        m.box(Seal,{d,.719,2.18},{.039,.009,.004});
    }
    for(int j=0;j<17;j++){
        double a=pi*.125*j;
        V c={-11.66,.731,2.003};
        auto r=[&](double t){return V{.149*std::sin(t),.012*std::cos(t),.128*std::cos(t)};};
        m.tube(Carmine,c+r(a),c+r(a+.393),.018,7);
        if(j%4==0)m.tube(Carmine,c,c+r(a),.014,7);
    }
    m.tube(Bronze,{-11.66,.742,1.999},{-11.66,.48,2.022},.039,12);
    m.tube(Paint,{-11.66,.571,2.006},{-11.66,.512,2.012},.057,12);
    m.tube(Rubber,{-12.402,.854,1.986},{-12.402,.631,1.986},.097,13);
    m.beam(Bronze,{-12.403,.699,1.986},{-12.592,.508,2.292},.033,.029);
    m.tube(Rubber,{-12.592,.508,2.281},{-12.641,.423,2.42},.047,8);
    for(double d:{11.703,14.97,17.04,18.684})globe(m,d,true);
    numberPlate(m,{-10.875,.91,2.497},{-1,0,0},{0,-1,0},"35",.198,Stripe,CabBlue);
}

void luggage(Model& m,Plan plan,double d){
    const double width=plan.wood()?1.008:.815;
    const double y=plan.wood()?.767:.873;
    for(int k:{-1,1})m.box(CherryWood,{-d-.416*k,y,2.019},{.051,width,1.743});
    for(int i=0;i<4;i++){
        double z=1.18+i*.521;
        m.box(CherryWood,{-d,y,z},{.789,width,.049});
        m.box(Stripe,{-d,y-width*.5,z+.041},{.791,.021,.035});
        if(i==3)continue;
        V c={-d,y,z+.196};
        upholster(m,i==1?CabBlue:PlumWeave,c,{.32,.278,.157},{.051,.056,.032},false);
        m.box(Copper,c+V{0,0,.158},{.17,.044,.036});
        for(double a:{-.211,.211})m.box(Bronze,c+V{a,-.276,.03},{.045,.014,.072});
    }
}
}

void trim(Model& m,Plan plan,Seating* seats,bool separate){
    if(plan.green()){
        lounge(m,seats);
        return;
    }
    const double from=plan.start(),to=from+pitch*plan.bays();
    saloonEnds(m,to+.076,CherryWood,plan.wood()?.498:.407);
    if(!plan.wood())saloonEnds(m,from-.078,CherryWood);
    for(int k:{-1,1}){
        parcelRack(m,from,to,k,false);
        for(int j=0;j<plan.bays();j++)boxBay(m,plan,j,k,seats);
        m.box(PersimmonWood,{-(from+to)*.5,k*1.189,3.103},{to-from,.177,.071});
        m.box(Linen,{-(from+to)*.5,k*1.067,3.212},{to-from,.371,.048});
        m.box(StripLamp,{-(from+to)*.5,k*.941,3.25},{to-from,.158,.026});
    }
    for(int j=0;j<plan.bays();j++){
        globe(m,plan.window(j),false);
        for(double k:{-1.,1.})
            m.beam(Bronze,{-.162-plan.window(j),.201*k,3.649},
                   {-.162-plan.window(j),1.209*k,3.517},.029,.027);
    }
    if(plan.museum())exhibit(m,separate);
    else if(plan.wood()){
        for(double k:{-1.,1.}){
            m.box(CherryWood,{-16.274,k*.673,2.183},{3.77,.064,2.122});
            for(double d:{14.41,18.166})
                m.box(PersimmonWood,{-d,k*.974,2.176},{.081,.64,2.104});
            m.box(Stripe,{-16.741,k*.612,2.038},{.038,.054,.301});
        }
        luggage(m,plan,13.383);
        globe(m,15.889,false);
    }else{
        if(plan.no==2)luggage(m,plan,16.434);
        const double k=plan.no==2?1.:-1.;
        m.box(CherryWood,{-18.241,k*.407,2.19},{1.946,.057,2.127});
        m.box(PersimmonWood,{-19.181,k*.859,2.169},{.061,.89,2.093});
        m.box(Bronze,{-18.122,k*.355,2.124},{.038,.056,.294});
    }
}
}
