#include "ShikiProfile.h"
#include "NumberPlate.h"

namespace rail::shiki {
namespace {
void floor(Model& m,double a,double b,double z,Surface mat=CherryWood){
    m.box(Iron,{-(a+b)*.5,0,z-.117},{b-a,3.079,.162});
    m.box(mat,{-(a+b)*.5,0,z-.018},{b-a,3.114,.036});
}
void lamp(Model& m,V c,Surface metal){
    m.box(metal,c,{.194,.175,.338});
    m.box(DeckLamp,c,{.199,.18,.31});
    for(int i:{-1,1})for(int j:{-1,1}){
        auto v=c+V{.097*i,.087*j,0};
        m.box(metal,v,{.011,.013,.333});
        m.box(metal,v+V{0,-.083*j,.074*i},{.011,.18,.008});
    }
}
// Split drawer faces, two vessels and a slender spray on a sideboard.
void sideboard(Model& m,V c){
    m.box(CherryWood,c,{.366,1.456,.346});
    m.box(CamphorWood,c+V{0,0,.186},{.397,1.49,.045});
    for(int n=-16;n<=16;n++)
        m.box(CamphorWood,c+V{-.186,n*.041,0},{.021,.012,.287});
    for(int n:{-1,1}){
        V pot=c+V{0,n*.357,.206};
        for(int i=0;i<6;i++){
            double z=i*.036;
            m.tube(n>0?CabSlate:Enamel,pot+V{0,0,z},pot+V{0,0,z+.037},.072+.018*std::sin(.98*i),14);
        }
        m.tube(Bronze,pot+V{0,0,.217},pot+V{0,0,.224},.057,12);
        if(n>0)continue;
        for(int i=-2;i<=2;i++){
            V stem=pot+V{.048*std::cos(i),.084*i,.575-.057*std::abs(i)};
            m.tube(MossFabric,pot+V{0,0,.217},stem,.005,5);
            for(int j=0;j<5;j++){
                double a=2*pi*j/5.;
                V tip=stem+V{.013,.046*std::sin(a),.046*std::cos(a)};
                m.tube(i%2?Carmine:Linen,stem,tip,.018,6);
            }
        }
    }
}
void watch(Model& m,Plan p){
    constexpr double floorZ=1.641,end=8.698;
    floor(m,driver,end,floorZ,MossFabric);
    floor(m,end,p.end(),deck);
    m.box(Linen,{-6.718,0,3.821},{6.945,2.064,.077});
    for(int k:{-1,1}){
        m.box(Linen,{-5.94,k*1.467,1.826},{5.411,.169,.404});
        m.box(Silver,{-3.431,k*.991,2.754},{.085,.057,1.986});
        m.box(Glazing,{-3.438,k*1.257,2.786},{.016,.467,1.951});
    }
    m.box(Glazing,{-3.438,0,2.707},{.017,1.976,2.069});
    m.box(Seal,{-3.446,0,1.756},{.041,2.954,.167});
    m.box(Silver,{-3.445,-.514,2.662},{.042,.019,2.059});
    m.box(Alloy,{-3.394,0,3.734},{.179,2.296,.073});
    m.box(DeckLamp,{-6.404,0,3.767},{3.542,.021,.024});
    for(int j=0;j<4;j++){
        // Independent ivory tubs facing an angled continuous divan.
        Model seat;
        upholster(seat,IvoryWeave,{0,0,-.123},{.342,.391,.141},{.109,.142,.067});
        seat.tube(Alloy,{0,0,-.44},{0,0,-.199},.185,16);
        for(int i=0;i<24;i++){
            auto at=[](double u,double t,double wrap){
                double r=.356+.097*t+wrap;
                return V{-.973*r*std::cos(u),r*std::sin(u),-.211+t*(.653+.11*std::cos(u))};
            };
            const double a=(i-12)*.138,b=a+.138;
            V corners[]={at(a,0,-.029),at(a,1,-.055),at(a,1,.044),at(a,0,.043)};
            V next[]={at(b,0,-.029),at(b,1,-.055),at(b,1,.044),at(b,0,.043)};
            for(int t=0;t<4;t++)seat.quad(IvoryWeave,corners[t],next[t],next[(t+1)%4],corners[(t+1)%4]);
            seat.tube(Linen,corners[1],next[1],.012,6);
            if(i==0)seat.quad(IvoryWeave,corners[0],corners[1],corners[2],corners[3]);
            if(i==23)seat.quad(IvoryWeave,next[3],next[2],next[1],next[0]);
        }
        double a=j==1?-.775:j==2?-2.167:-1.394;
        m.mount(seat,{{-4.24-1.114*j,.989,floorZ+.448},{std::cos(a),std::sin(a),0},{-std::sin(a),std::cos(a),0}});
        if(!(j%2)){
            V v{-4.807-1.114*j,.595,floorZ+.63};
            m.tube(Silver,v-V{0,0,.619},v,.024,9);
            m.tube(CherryWood,v,v+V{0,0,.023},.154,20);
        }
        V base{-4.371-j*.996,j==0 || j==3?-1.061:-.934,floorZ};
        m.box(Oak,base+V{0,0,.19},{.947,.463,.366});
        upholster(m,IvoryWeave,base+V{0,0,.357},{.501,.386,.105},{.102,.133,.068});
        upholster(m,Linen,base+V{0,-.272,.608},{.506,.126,.308},{.193,.101,.105});
    }
    m.box(Linen,{-end,-.558,2.58},{.17,1.976,2.411});
    for(int i=0;i<4;i++){
        double d=end+.136+i*.292;
        m.box(CamphorWood,{-d,1.024,floorZ-.214-i*.128},{.299,.962,.161});
        m.box(DeckLamp,{-d+.145,1.024,floorZ-.163-i*.128},{.014,.838,.021});
    }
    // Soundproofed passage around the two end generators.
    m.box(Console,{-11.478,-.514,2.342},{5.442,1.927,2.448});
    m.box(CherryWood,{-11.456,.488,2.445},{5.466,.069,2.61});
    m.box(Linen,{-17.076,-.319,2.414},{5.485,2.259,2.574});
    m.box(CamphorWood,{-17.076,.85,2.393},{5.482,.101,2.452});
    m.box(DeckLamp,{-14.722,1.084,3.312},{9.887,.097,.047});
}

void cabinWall(Model& m,V c,double span,double height,int sign,int seed){
    // Panels break up around inset paper lights and a narrow patterned
    // grille. Keep the highlights clear of the pillow at bed height.
    m.box(CherryWood,c,{.059,span,height});
    const double w=(span-.248)*.25,h=(height-.047)*.25;
    for(int u=0;u<4;u++)for(int j=0;j<4;j++){
        V d=c+V{sign*.039,(u-1.5)*w+(u>1?.098:-.098),h*(j-1.5)};
        int choice=(j*13+u*11+seed)%16;
        Surface mat=choice==1 || choice==8?DeckLamp:choice==4?Carmine:choice==14?CocoaWeave:
            (choice%3)?CherryWood:CamphorWood;
        m.box(mat,d,{.027+.004*(choice%3),w-.014,h-.013});
    }
    m.box(Linen,c+V{sign*.043,0,0},{.038,.195,height-.063});
    for(int j=-4;j<=4;j++)
        m.box(CamphorWood,c+V{sign*.064,.02*j,0},{.009,.007,height-.063});
    for(int i=-12;i<=12;i++)m.box(CherryWood,c+V{sign*.067,0,i*(height-.12)/25.},{.01,.202,.008});
}
void gallery(Model& m,double middle,int pair){
    const double h=pair?1.172:1.233;
    V v{-middle,.658,2.339};
    m.box(CamphorWood,v,{.973,.112,2*h});
    m.box(Linen,v+V{0,.056,.173},{.774,.029,1.655});
    for(int j=-7;j<=7;j++){
        m.box(CherryWood,v+V{j*.049,.073,.173},{.012,.012,1.642});
        m.box(CamphorWood,v+V{0,.075,j*.105+.173},{.778,.009,.015});
    }
    m.box(Bronze,v+V{-.406,.092,-.024},{.022,.026,.415});
    lamp(m,v+V{.646,.123,.451},Stripe);
    numberPlate(m,v+V{.647,.077,.147},{0,1,0},{-1,0,0},std::to_string(pair),.121,Linen,CherryWood,false);
}
void twin(Model& m,double d,double z,int sign,Seating* seats,bool night,bool wide=false){
    for(int j=0;j<2;j++){
        const double y=j==0?-1.024:.041;
        V base{-d,y,z};
        m.box(CherryWood,base+V{0,0,.189},{1.979,.794,.369});
        if(seats)seats->push_back({base+V{0,0,.474},sign>0?0.:pi});
        if(night){
            upholster(m,Linen,base+V{0,0,.387},{.997,.441,.108},{.058,.065,.064},false);
            upholster(m,IvoryWeave,base+V{.226*sign,0,.492},{.781,.448,.076},{.094,.07,.044},false);
            upholster(m,Linen,base+V{-.754*sign,0,.529},{.206,.354,.066},{.148,.199,.061});
            // Small folded lip on the sheet, with a shadowed seam.
            upholster(m,Linen,base+V{-.477*sign,0,.568},{.087,.437,.022},{.025,.043,.016},false);
            m.box(SandWeave,base+V{-.396*sign,0,.578},{.015,.846,.009});
            m.box(SandWeave,base+V{.714*sign,0,.567},{.338,.838,.011});
            for(int k:{-1,1})
                m.box(Bronze,base+V{(.712+.124*k)*sign,0,.576},{.006,.835,.008});
        }else{
            for(int t:{-1,1})upholster(m,IvoryWeave,base+V{t*.484,0,.368},
                {.491,.445,.114},{.081,.063,.047},false);
            upholster(m,CocoaWeave,base+V{-.876*sign,0,.842},{.107,.449,.406},{.052,.055,.079},false);
            upholster(m,wide?SandWeave:IvoryWeave,base+V{-.716*sign,(j?.109:-.109),.676},
                {.08,.262,.228},{.042,.079,.052},false);
        }
    }
    V table{-d-sign*.782,-.483,z+.419};
    m.box(CamphorWood,table,{.456,.214,.832});
    m.box(Bronze,table+V{0,0,.419},{.491,.239,.025});
    for(int j=0;j<3;j++){
        V drawer=table+V{.235*sign,0,.239-.254*j};
        m.box(CherryWood,drawer,{.018,.188,.227});
        m.box(Bronze,drawer+V{.014*sign,0,.043},{.022,.103,.018});
    }
    m.tube(Stripe,table+V{0,0,.432},table+V{0,0,.595},.019,8);
    m.tube(DeckLamp,table+V{0,0,.529},table+V{0,0,.693},.072,14);
    m.tube(CherryWood,table+V{0,0,.694},table+V{0,0,.708},.077,14);
}
void wetRoom(Model& m,double d,double z,bool bath){
    const double span=bath?1.846:1.264;
    V c{-d,-.518,z};
    for(int i:{-1,1}){
        m.box(CamphorWood,c+V{i*span*.5,0,1.071},{.068,2.076,2.306});
        m.box(DeckLamp,c+V{i*(span*.5-.038),0,1.433},{.013,1.846,.026});
    }
    m.box(CherryWood,c+V{0,.348,1.073},{span,.051,2.153});
    if(bath){
        m.box(Oak,c+V{0,-.329,.147},{1.657,.752,.25});
        for(int i:{-1,1}){
            m.box(Oak,c+V{0.,-.329+.367*i,.31},{1.704,.084,.597});
            m.box(CamphorWood,c+V{.822*i,-.326,.29},{.09,.744,.63});
            m.box(Bronze,c+V{0.,-.329+.413*i,.41},{1.705,.009,.036});
        }
        m.box(CabTurquoise,c+V{0,-.339,.474},{1.544,.65,.023});
        m.tube(Silver,c+V{.667,.013,.562},c+V{.667,.013,.811},.026,9);
        m.tube(Silver,c+V{.667,.013,.793},c+V{.667,-.228,.793},.023,9);
    }else{
        m.tube(Silver,c+V{-.511,-.477,.052},c+V{-.511,-.477,1.889},.021,7);
        m.tube(Enamel,c+V{-.505,-.491,1.843},c+V{-.361,-.491,1.824},.071,9);
    }
    m.box(CamphorWood,c+V{0,.845,.403},{span-.071,.389,.783});
    m.tube(Linen,c+V{0,.818,.789},c+V{0,.818,.901},.206,13);
    m.tube(Silver,c+V{.131,.948,.791},c+V{.131,.948,.993},.02,8);
}
void sleeper(Model& m,Plan p,Seating* seats){
    floor(m,0,p.end(),deck,Carpet);
    m.box(CherryWood,{-10.398,0,3.614},{20.717,2.646,.08});
    m.box(CherryWood,{-10.42,1.097,deck+.017},{16.102,.912,.034});
    m.box(DeckLamp,{-10.374,1.074,3.556},{16.124,.035,.021});
    m.box(CherryWood,{-10.4,.606,2.358},{14.993,.062,2.447});
    for(int j=0;j<=3;j++)
        m.box(CherryWood,{-p.suiteStart(j),-.489,2.358},{.087,2.167,2.481});
    for(int j=0;j<3;j++){
        const double bay=p.bed(j);
        const int sign=j==2?-1:1;
        gallery(m,bay-2.137*sign,p.car*3-2+j);
        wetRoom(m,p.bath(j),deck,false);
        twin(m,bay,deck,sign,seats,j==1);
        cabinWall(m,{-bay-sign*1.141,-.492,2.364},2.112,2.355,sign,p.car*4+j);
        double d=bay-sign*1.347;
        m.box(DeckLamp,{-d,-.53,3.564},{3.323,.088,.031});
        m.box(CamphorWood,{-d,-1.434,1.782},{3.429,.267,.083});
        m.box(Bronze,{-d,-1.304,1.757},{3.457,.021,.035});
        for(int u:{-1,1}){
            m.box(CherryWood,{-bay+u*.721,-1.514,2.453},{.067,.073,1.216});
            m.box(CamphorWood,{-bay,-1.511,2.515+.601*u},{1.486,.079,.059});
        }
        if(p.car==3 && j==2){
            // Leave a wide, flat area for the accessible suite.
            m.tube(Silver,{-d,-1.271,1.93},{-d-.74,-1.271,1.93},.02,10);
        }else{
            V base{-d-.223*sign,-1.192,deck+.022};
            m.tube(Iron,base,base+V{0,0,.582},.035,9);
            m.tube(CherryWood,base+V{0,0,.58},base+V{0,0,.614},.289,19);
            m.tube(Bronze,base+V{0,0,.596},base+V{0,0,.607},.293,19);
        }
    }
    for(int k:{-1,1}){
        double x=k>0?-2.521:-18.287;
        m.box(CherryWood,{x,-.835,2.297},{.627,1.343,2.268});
        m.box(CamphorWood,{x,.009,2.297},{.631,.347,2.257});
    }
}
void tatami(Model& m){
    // Split level suite. The sunken table sits between two raised
    // panels of woven matting, above the pillows of the lower bedroom.
    m.box(CherryWood,{-12.534,-.419,2.089},{4.409,2.214,.146});
    for(int j=0;j<5;j++)for(int k:{-1,1}){
        V v{-10.813-j*.842,-.404+k*.521,2.205};
        m.box(SandWeave,v,{.816,1.017,.089});
        m.box(MossFabric,v+V{-.4,0,.042},{.021,1.018,.009});
    }
    V c{-12.541,-.791,2.247};
    sideboard(m,{-10.728,-.478,2.427});
    for(int j=0;j<7;j++){
        V rib{-10.951-j*.551,.469,3.015};
        m.box(CamphorWood,rib,{.013,.021,1.542});
        m.box(Bronze,rib-V{.019,.013,0},{.008,.023,1.546});
    }
    for(int k:{-1,1}){
        m.box(CamphorWood,{-12.574,-1.479,3.208+k*.462},{2.804,.103,.069});
        m.box(CherryWood,{-12.577+1.402*k,-1.449,3.208},{.093,.128,.947});
    }
    m.box(CherryWood,c+V{0,0,.157},{.592,.507,.31});
    m.box(CocoaWeave,c+V{0,0,.332},{1.381,.942,.065});
    for(int i:{-1,1}){
        V chair=c+V{i*.91,0,0};
        upholster(m,MossFabric,chair+V{0,0,.071},{.276,.315,.081},{.039,.076,.067});
        upholster(m,Linen,chair+V{i*.263,0,.194},{.047,.325,.221},{.042,.098,.086},false);
        m.tube(CherryWood,chair+V{i*.298,0,.052},chair+V{i*.349,0,.267},.038,8);
        V tea=c+V{.404*i,.203*i,.372};
        m.tube(CabSlate,tea,tea+V{0,0,.014},.079,12);
        m.tube(CabTurquoise,tea+V{0,0,.013},tea+V{0,0,.101},.049,13);
        m.tube(CherryWood,tea+V{0,0,.099},tea+V{0,0,.103},.043,13);
    }
    for(int j=0;j<6;j++){
        auto v=V{-14.943-j*.213,.13,2.121-j*.182};
        m.box(CamphorWood,v,{.229,.75,.184});
        m.box(DeckLamp,v+V{-.118,0,.044},{.012,.686,.019});
    }
}
void deluxe(Model& m,Plan p,Seating* seats){
    floor(m,0.,5.085,deck);
    floor(m,5.085,15.723,low,Carpet);
    floor(m,15.723,p.end(),deck);
    m.box(CherryWood,{-10.4,.552,2.232},{16.606,.096,3.201});
    m.box(CherryWood,{-10.4,1.053,1.052},{16.598,.976,.146});
    m.box(CherryWood,{-10.389,0.,3.816},{19.814,2.038,.102});
    m.box(DeckLamp,{-10.43,1.141,3.547},{16.541,.064,.048});
    for(int k:{-1,1}){
        gallery(m,10.4+k*5.051,16+(k>0));
        wetRoom(m,10.4+7.126*k,deck,true);
        for(int i=0;i<4;i++){
            V c{-10.4+k*(5.233-.242*i),-.155,1.037-.131*i};
            m.box(CamphorWood,c,{.249,1.068,.15});
        }
    }
    cabinWall(m,{-10.311,-.501,2.211},2.011,3.141,1,6);
    cabinWall(m,{-10.444,-.501,1.318},2.011,1.37,-1,9);
    cabinWall(m,{-10.444,-.501,2.95},2.011,1.631,-1,8);
    twin(m,9.141,low,1,seats,false,true);
    twin(m,11.598,low,-1,seats,true);
    for(int i=0;i<3;i++){
        const double x=-10.851-.799*i;
        m.box(CherryWood,{x,-1.492,1.628},{.671,.104,.052});
        m.box(CamphorWood,{x,-1.381,1.571},{.605,.074,.075});
    }
    m.box(DeckLamp,{-12.492,-.454,1.981},{3.989,.066,.022});
    m.box(DeckLamp,{-12.492,-.486,3.737},{3.854,.059,.037});
    m.box(DeckLamp,{-8.014,-.496,3.73},{4.419,.068,.024});
    for(int j=0;j<6;j++){
        double d=7.843+std::cos(j*pi/3.)*.233;
        V v{-d,-.493+std::sin(j*pi/3.)*.233,3.084-.183*std::cos(j*pi/2.)};
        m.tube(Stripe,v+V{0,0,.031},{v.x,v.y,3.739},.007,6);
        m.tube(DeckLamp,v-V{0,0,.119},v+V{0,0,.058},.067,9);
        m.tube(Bronze,v+V{0,0,.058},v+V{0,0,.071},.068,9);
    }
    m.box(CamphorWood,{-7.442,-1.394,1.523},{4.136,.278,.079});
    m.box(CherryWood,{-5.884,-1.042,1.106},{.635,.987,1.012});
    lamp(m,{-5.864,-.932,1.792},Bronze);
    tatami(m);
}
}
void interior(Model& m,Plan p,Seating* seats,bool separate){
    if(p.cab())return watch(m,p);
    if(p.suite())return sleeper(m,p,seats);
    if(p.deluxe())return deluxe(m,p,seats);
    if(p.dining())return dining(m);
    lounge(m,separate);
}
}
