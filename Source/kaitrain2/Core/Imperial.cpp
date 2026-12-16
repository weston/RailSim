#include "Swallow.h"
#include "NumberPlate.h"

// Period-inspired interiors for the No. 1 excursion. Sizes are in
// metres above rail level. The outer coaches are service vehicles,
// including the generator room, galley and guard compartments.
namespace rail::imperial {
namespace {
using swallow::up;
using swallow::span;
constexpr V east{1,0,0},port{0,1,0};

void oval(Model& m,Surface id,V c,double a,double b,double height,int n=36){
    auto at=[&](int j){
        double t=j*(2*pi/n);
        return c+V{a*std::cos(t),b*std::sin(t),0};
    };
    V h=up*height;
    for(int j=0;j<n;j++){
        V p=at(j),q=at(j+1);
        m.quad(id,p,q,q+h,p+h);
        m.triangle(id,c+h,p+h,q+h);
        m.triangle(id,c,q,p);
    }
}
void inlay(Model& m,Surface id,V center,double a,double b,double width){
    auto at=[&](int j,double e){
        double t=j*pi/24.;
        return center+V{(a-e)*std::cos(t),(b-e)*std::sin(t),0};
    };
    for(int j=0;j<48;j++)
        m.quad(id,at(j,0),at(j+1,0),at(j+1,width),at(j,width));
}
void table(Model& m,double d,double a,double b){
    V c{-d,0,1.209};
    oval(m,Shadow,c,a*.89,b*.87,.007);
    for(int k:{-1,1}){
        V f=c+port*(k*b*.56);
        oval(m,Bronze,f+up*.006,a*.53,b*.238,.038);
        m.tube(CherryWood,f+up*.041,f+up*.604,.079,14);
        m.tube(Stripe,f+up*.096,f+up*.122,.084,14);
        for(int j:{-1,1}){
            m.beam(PersimmonWood,f+up*.339,f+up*.591+east*(j*a*.7),.054,.059);
            m.tube(Bronze,f+up*.531,f+up*.578,.087,14);
        }
    }
    oval(m,PersimmonWood,c+up*.567,a*.95,b*.95,.037);
    oval(m,Stripe,c+up*.597,a,b,.017,54);
    oval(m,CherryWood,c+up*.612,a+.002,b+.002,.025,54);
    inlay(m,Bronze,c+up*.638,a-.021,b-.022,.008);
    inlay(m,Stripe,c+up*.638,a-.04,b-.041,.003);
}

void swivel(Model& m,Seating* seats,double d,double y,Surface fabric,int dir=1){
    auto p=[&](double x,double u,double z){return V{-d+dir*x,y+u,z};};
    V root=p(0,0,1.211);
    m.tube(Shadow,root,root+up*.006,.298,14);
    m.tube(Bronze,root+up*.006,root+up*.052,.239,12);
    m.tube(CherryWood,root+up*.05,root+up*.312,.133,12);
    m.tube(Bronze,root+up*.205,root+up*.223,.144,12);
    m.box(CherryWood,p(0,0,1.515),{.502,.51,.104});
    upholster(m,fabric,p(.035,0,1.607),{.249,.276,.097},{.046,.052,.055},false);
    m.beam(CherryWood,p(-.19,0,1.588),p(-.341,0,2.388),.592,.082);
    for(int i=0;i<3;i++){
        V center=p(-.154-i*.047,0,1.769+.244*i);
        upholster(m,fabric,center,{.105,.274,.143},{.053,.076,.054},false);
        for(double u:{-.13,.13}){
            V pin=center+V{.102*dir,u,0};
            m.tube(GoldWeave,pin,pin+east*(.012*dir),.012,6);
        }
    }
    for(int k:{-1,1}){
        m.box(PersimmonWood,p(0,k*.287,1.706),{.327,.076,.309});
        m.box(Bronze,p(.166,k*.288,1.724),{.017,.051,.231});
        m.box(CherryWood,p(-.014,k*.288,1.864),{.494,.101,.093});
        upholster(m,fabric,p(.023,k*.288,1.921),{.216,.049,.041},{.024,.018,.017},false);
    }
    upholster(m,Linen,p(-.235,0,2.363),{.097,.195,.115},{.057,.026,.022},false);
    if(seats)seats->push_back({p(.024,0,1.702),dir==1?0.:pi});
}

void booth(Model& m,Seating* seats,double d,bool four){
    for(int k:{-1,1}){
        int n=four || k<0?2:1;
        double w=n*.434+.02;
        V c{-d,k*(1.21-.5*w),1.603};
        for(int j:{-1,1}){
            V p=c+east*(.483*j);
            m.box(CherryWood,p-up*.203,{.481,w,.385});
            m.box(PersimmonWood,p+V{.248*j,0,.239},{.086,w,.812});
            m.box(Bronze,p+V{.248*j,0,.645},{.088,w+.012,.022});
            upholster(m,IndigoWeave,p,{.25,.5*w,.089},{.042,.045,.06},false);
            upholster(m,IndigoWeave,p+V{.167*j,0,.323},{.091,.5*w,.318},{.067,.066,.069},false);
            m.box(Linen,p+V{.158*j,0,.568},{.176,w*.89,.141});
            if(seats)for(int l=0;l<n;l++)
                seats->push_back({p+V{-.045*j,(l-(n-1)*.5)*.426,.089},j==1?pi:0.});
        }
        m.box(Timber,{-d,1.031*k,1.941},{.368,.412,.052});
        m.box(Bronze,{-d,.822*k,1.934},{.371,.016,.058});
        m.beam(CherryWood,{-d,1.183*k,1.549},{-d,.909*k,1.916},.037,.051);
    }
}

void partition(Model& m,double d,Surface paint=CamphorWood,bool silk=false){
    for(int k:{-1,1}){
        V p{-d,k*.831,2.213};
        m.box(paint,p,{.102,.896,2.035});
        m.box(CherryWood,{-d,k*.39,2.223},{.143,.077,2.06});
        for(double z:{1.334,2.912})m.box(PersimmonWood,{-d,k*.836,z},{.132,.844,.053});
        for(double y:{.474,1.194})m.box(Bronze,{-d,k*y,2.128},{.118,.019,1.564});
        if(silk)m.box(SandWeave,p-up*.105,{.111,.634,1.402});
    }
    m.box(CherryWood,{-d,0,3.156},{.15,2.552,.189});
    m.box(paint,{-d,0,3.388},{.086,2.489,.391});
    m.box(paint,{-d,0,3.604},{.086,1.506,.111});
}

void overhead(Model& m,bool main){
    for(int k:{-1,1}){
        double y=1.214*k;
        m.box(CherryWood,{-9.75,y,1.283},{19.211,.125,.149});
        m.box(Bronze,{-9.75,y,1.355},{19.212,.136,.026});
        m.box(PersimmonWood,{-9.75,y,3.197},{19.235,.124,.098});
        m.box(Stripe,{-9.75,y,3.139},{19.24,.121,.019});
        m.box(CherryWood,{-9.75,1.032*k,3.369},{19.23,.123,.128});
        if(!main){
            for(int j=0;j<6;j++)m.tube(Bronze,{-.252,k*(.982+j*.051),3.076},{-19.25,k*(.982+j*.051),3.076},.011,7);
            for(int j=0;j<12;j++){
                double d=1.689+1.455*j;
                m.beam(CherryWood,{-d,y,3.068},{-d,.917*k,3.068},.049,.056);
                m.beam(Bronze,{-d,y,3.307},{-d,.9*k,3.059},.031,.038);
            }
        }
    }
    for(int j=0;j<10;j++){
        V c{-1.245-1.866*j,0,3.43};
        if(main && c.x<-5.29 && c.x>-11.48)continue;
        m.tube(CherryWood,c+up*.103,c+up*.238,.153,12);
        m.tube(Bronze,c+up*.068,c+up*.105,.244,20);
        m.tube(Light,c,c+up*.067,.204,20);
        m.tube(Bronze,c-up*.021,c,.132,14);
    }
}

void settee(Model& m,Seating* seats,int dir){
    V origin{-8.33-dir*1.142,0,0};
    auto p=[&](double x,double y,double z){return origin+V{dir*x,y,z};};
    m.box(Shadow,p(0,0,1.212),{.834,1.65,.012});
    m.box(CherryWood,p(0,0,1.419),{.692,1.604,.252});
    m.box(Bronze,p(0,0,1.376),{.702,1.626,.032});
    m.beam(PersimmonWood,p(-.305,0,1.461),p(-.51,0,2.343),1.564,.098);
    for(int k:{-1,1}){
        double y=k*.325;
        for(int j:{-1,1}){
            V foot=p(.262*j,.691*k,1.216);
            m.tube(Bronze,foot,foot+up*.143,.046,10);
            m.tube(CherryWood,foot+up*.043,foot+up*.147,.053,10);
        }
        upholster(m,RiverWeave,p(.032,y,1.576),{.356,.322,.11},{.078,.067,.059});
        upholster(m,RiverWeave,p(-.243,y,1.959),{.142,.328,.396},{.109,.088,.093});
        for(double z:{1.832,2.045,2.252})for(double f:{-.158,.158}){
            V pin=p(-.106,y+f,z);
            m.tube(GoldWeave,pin,pin+east*(.014*dir),.017,8);
        }
        if(seats)seats->push_back({p(.056,y,1.687),dir==1?0.:pi});
        y=k*.735;
        m.box(CherryWood,p(0,y,1.678),{.673,.129,.416});
        upholster(m,RiverWeave,p(-.035,y,1.769),{.439,.104,.208},{.093,.052,.091});
        V c=p(.27,y,1.625);
        m.tube(PersimmonWood,c,c+up*.278,.083,14);
        m.tube(Stripe,c+up*.226,c+up*.242,.092,14);
        upholster(m,RiverWeave,p(-.022,y,1.931),{.463,.116,.097},{.096,.08,.051});
    }
    m.tube(CherryWood,p(-.441,-.833,2.356),p(-.441,.833,2.356),.064,16);
    m.tube(Stripe,p(-.42,-.834,2.42),p(-.42,.834,2.42),.011,12);
}
void rooms(Model& m,Seating* seats,bool shop){
    for(double d:{1.539,5.48,11.18,15.894,17.469})partition(m,d,CherryWood,true);
    for(int k:{-1,1}){
        for(int j:{-1,1})swivel(m,seats,3.497+.91*j,k*.451,PlumWeave,j);
        swivel(m,seats,13.55,k*.817,GoldWeave,-1);
        settee(m,seats,k);
        for(double z:{1.261,3.131})m.box(Stripe,{-8.33,1.127*k,z},{5.589,.034,.031});
        m.box(CherryWood,{-8.33,.954*k,3.27},{5.664,.353,.139});
        for(int j=0;j<5;j++)m.box(Bronze,{-8.33,k*(.853+.037*j),3.19},{5.663,.019,.023});
    }
    table(m,3.497,.369,.585);
    m.box(SandWeave,{-8.33,0,3.339},{5.683,2.357,.135});
    for(int j=0;j<8;j++){
        V p{-5.88-j*.7,0,3.234};
        m.box(Bronze,p,{.699,1.651,.074});
        m.box(Light,p-up*.035,{.672,1.579,.046});
        for(int k:{-1,1})m.box(Linen,p+V{.325*k,0,-.065},{.012,1.602,.021});
    }
    oval(m,IndigoWeave,{-8.33,0,1.209},2.491,1.08,.016,48);
    for(double b:{.875,.932,1.029})inlay(m,GoldWeave,{-8.33,0,1.227},b*2.322,b,.023);
    for(int k:{-1,1}){
        V c{-8.33,k*.767,1.229};
        for(int i=0;i<12;i++){
            auto v=[&](double t){return V{.291*std::cos(t),.089*std::sin(t),0};};
            m.triangle(GoldWeave,c,c+v(pi*(i-.315)/6.),c+v(pi*(i+.315)/6.));
        }
    }
    table(m,8.33,.453,.619);
    if(!shop){
        V p{-8.33,0,1.848};
        oval(m,PersimmonWood,p,.318,.434,.019,32);
        for(int i:{-1,0,1}){
            V c=p+V{.119*std::abs(i)-.08,i*.232,.021};
            m.tube(Linen,c,c+up*(i?.076:.14),i?.05:.088,16);
            if(!i){
                m.tube(Stripe,c+up*.14,c+up*.159,.049,12);
                m.tube(Linen,c+up*.156,c+up*.181,.019,12);
            }
        }
    }
    // A small tube television with a convex screen and a radio dial.
    V c{-10.804,.793,1.98};
    m.box(PersimmonWood,c-up*.113,{.517,.785,1.294});
    m.box(CherryWood,c+V{.241,0,.11},{.062,.748,.618});
    upholster(m,Seal,c+V{.268,-.042,.107},{.049,.288,.216},{.034,.073,.066});
    upholster(m,CabMist,c+V{.291,-.042,.107},{.046,.251,.183},{.036,.069,.067});
    for(double z:{.014,.199}){
        V dial=c+V{.258,.297,z};
        m.tube(Bronze,dial,dial+east*.064,.044,12);
    }
    for(int j=0;j<8;j++)m.box(Bronze,c+V{.259,0,-.318-.036*j},{.038,.669,.009});
    m.box(PersimmonWood,{-14.621,0,1.972},{.71,2.391,.078});
    for(int k:{-1,1}){
        V book{-14.577,k*.706,2.017};
        m.box(IndigoWeave,book,{.324,.471,.014});
        for(int j:{-1,1}){
            V page=book+V{0,j*.111,.016};
            m.box(Linen,page,{.303,.216,.022});
            for(int i=0;i<12;i++){
                const double wide=.133+.012*((3*i+5)%4);
                m.box(i?CabSlate:PlumWeave,page+V{.123-.022*i,.083-.5*wide,.0117},{i?.003:.009,wide,.001});
            }
        }
        V pen=book+V{.079,-k*.294,.004};
        m.tube(CabBlue,pen,pen-east*.15,.011,8);
        m.tube(Bronze,pen-east*.056,pen-east*.067,.012,8);
        m.tube(Stripe,pen-east*.131,pen-east*.153,.012,8);
        m.box(CherryWood,{-14.611,k*.998,1.591},{.647,.406,.769});
        for(int j=0;j<4;j++){
            V b{-14.276,k*.994,1.324+j*.176};
            m.box(Timber,b,{.047,.334,.151});
            m.box(Bronze,b+east*.033,{.046,.116,.039});
        }
    }
    // The shaded brass lamp stands between the two writing pads.
    V foot{-14.714,0,2.014};
    m.tube(Bronze,foot,foot+up*.029,.129,24);
    m.tube(CherryWood,foot+up*.029,foot+up*.05,.083,19);
    m.tube(Stripe,foot+up*.051,foot+up*.493,.024,12);
    m.tube(Bronze,foot+up*.195,foot+up*.259,.044,12);
    m.tube(Light,foot+up*.354,foot+up*.47,.086,14);
    for(int j=0;j<24;j++){
        auto shade=[&](int i,bool top){
            double a=pi*i/12.;
            double r=(top?.116:.191)-(i%2)*.008;
            return foot+V{r*std::cos(a),r*std::sin(a),top?.548:.356};
        };
        m.quad(j%2?SandWeave:Linen,shade(j,false),shade(j+1,false),shade(j+1,true),shade(j,true));
        for(bool top:{false,true})m.beam(Bronze,shade(j,top),shade(j+1,top),.012,.011);
    }
}
void counter(Model& m,double d,int k){
    V c{-d,k*.904,1.653};
    m.box(PersimmonWood,c,{2.117,.627,.899});
    m.box(CherryWood,c+up*.435,{2.18,.691,.086});
    m.box(Stripe,c+up*.411,{2.192,.701,.013});
    for(int j=-2;j<=2;j++){
        V p=c+V{j*.409,-k*.309,0};
        m.box(CherryWood,p,{.38,.056,.752});
        m.box(Bronze,p+V{0,-k*.043,.273},{.159,.036,.026});
    }
    for(int j:{-1,0,1}){
        V p=c+V{.557*j,0,.479};
        m.tube(CabMist,p,p+up*.031,.157,20);
        m.tube(Linen,p+up*.034,p+up*.049,.133,20);
        m.tube(Linen,p+up*.05,p+up*.144,.079,16);
        m.tube(Bronze,p+up*.128,p+up*.139,.081,16);
        m.tube(CocoaWeave,p+up*.143,p+up*.147,.064,15);
    }
}
void diesel(Model& m,double d){
    V c{-d,-.233,1.404};
    m.box(Iron,c,{2.688,1.476,.364});
    m.box(CabGreen,c+up*.44,{1.884,.686,.586});
    V rotor=c+east*1.018+up*.459;
    m.tube(CabSlate,rotor-east*.139,rotor+east*.324,.508,24);
    m.tube(Iron,rotor+east*.302,rotor+east*.363,.426,24);
    m.tube(CabGreen,rotor+east*.361,rotor+east*.403,.364,24);
    for(int i=0;i<16;i++){
        V b=rotor+V{.356,.391*std::cos(i*pi/8),.391*std::sin(i*pi/8)};
        m.tube(Alloy,b,b+east*.03,.017,7);
    }
    for(int k:{-1,1}){
        for(int j=0;j<6;j++){
            V base=c+V{.273*j-.756,.157*k,.551},head=base+V{0,.251*k,.41};
            m.beam(CabGreen,base,head,.227,.301);
            m.box(CabGreen,head,{.248,.286,.136});
            m.box(Iron,head+up*.081,{.247,.263,.068});
            m.tube(Copper,head,head+V{0,k*.208,-.186},.036,8);
            V pipe=base+V{0,k*.392,-.129};
            m.tube(Iron,pipe,pipe+up*.276,.068,9);
            V cap=head+up*.127;
            // Individual fuel rails, banjo fittings and rocker cover screws.
            m.tube(Alloy,pipe+up*.209,cap,.014,7);
            m.tube(Copper,cap,cap+V{.087,0,.056},.015,7);
            m.tube(Alloy,cap+V{.087,0,.056},cap+V{.086,-k*.324,.056},.014,7);
            m.tube(Bronze,cap+V{.086,-k*.324,.079},base+V{.086,-k*.072,.206},.025,7);
            for(int r:{-1,1}){
                V p=cap+V{.082*r,k*.103,-.034};
                m.tube(Alloy,p,p+up*.049,.015,6);
            }
            m.tube(Bronze,pipe+up*.182,pipe+up*.213,.078,12);
            m.tube(CabSlate,pipe+up*.073,pipe+up*.099,.076,12);
        }
        V p=c+V{0,.616*k,.617};
        m.tube(Iron,p-east*1.033,p+east*.796,.079,12);
        m.tube(Bronze,p-east*1.021,p-east*.962,.109,12);
        m.tube(Copper,p-east*.972+up*.227,p+east*.772+up*.227,.033,9);
    }
    for(int j=0;j<3;j++){
        V p=c+V{-.582+.456*j,.407,.711};
        m.box(CabGreen,p,{.413,.264,.542});
        m.box(Iron,p+port*.142,{.392,.032,.492});
        m.box(CabSlate,p+port*.164,{.344,.031,.426});
        V a=p+up*.084+port*.171;
        m.tube(Bronze,a,a+port*.044,.114,16);
        m.tube(Linen,a+port*.044,a+port*.052,.098,20);
        a=a+port*.063;
        for(int l=-5;l<=5;l++){
            double b=l*.414;
            V v{std::sin(b),0,std::cos(b)};
            m.beam(Iron,a+v*.072,a+v*.092,.007,.006);
        }
        m.beam(Carmine,a,a+V{.066*j-.062,0,.051},.012,.008);
        m.tube(Seal,a,a+port*.01,.015,7);
        for(int l=-1;l<=1;l++){
            V knob=p+V{.092*l,.176,-.118};
            m.tube(Iron,knob,knob+port*.059,.034,10);
            m.tube(l==j-1?Carmine:CabGreen,knob+port*.06,knob+port*.072,.028,10);
        }
    }
    m.tube(Iron,c+up*.819,c+up*2.396,.131,16);
    for(double z:{.993,1.298,1.931})m.tube(CabSlate,c+up*z,c+up*(z+.075),.166,16);
}
void guard(Model& m,double d){
    V c{-d,-.846,1.946};
    m.box(Timber,c,{.968,.754,.044});
    m.box(CherryWood,c-up*.391,{.801,.673,.73});
    m.box(Linen,c+up*.039,{.354,.471,.03});
    for(int j=0;j<9;j++)m.box(CabBlue,c+V{.132-.033*j,0,.056},{.007,.32-.018*(j%5),.005});
    for(int j=0;j<3;j++){
        V p=c+V{-.372,-.152+j*.106,.033};
        m.box(j==1?CabBlue:PlumWeave,p+up*.224,{.236,.093,.439});
        m.box(Linen,p+V{.121,0,.36},{.02,.076,.092});
    }
}
}

void interior(Model& m,int car,Seating* seats,bool shop){
    m.box(Carpet,{-span*.5,0,1.201},{19.221,2.455,.011});
    overhead(m,car==3);
    if(car==3){
        rooms(m,seats,shop);
    }else if(car==1){
        for(double d:{1.282,2.512,6.412,9.228,11.658,14.194,18.875})partition(m,d);
        for(double d:{3.458,5.252,15.343,17.548})booth(m,seats,d,d<10.);
        guard(m,1.93);
        counter(m,12.884,1);
    }else if(car==2 || car==4){
        bool dining=car==2;
        partition(m,1.236);
        if(dining)partition(m,2.735);
        for(int i=0;i<(dining?13:8);i++)for(int k:{-1,1}){
            if(dining && i==8 && k==1){
                m.box(CherryWood,{-10.816,.926,2.241},{.62,.635,2.088});
                for(int j=0;j<7;j++)m.box(Bronze,{-10.816,.608,2.791+.046*j},{.553,.044,.029});
            }else swivel(m,seats,(dining?3.362:1.936)+i*.932,k*.771,dining?PlumWeave:RiverWeave);
        }
        if(dining){
            partition(m,15.369);
            counter(m,17.232,-1);
        }else{
            partition(m,9.249);
            partition(m,10.673);
            for(int j=0;j<5;j++)booth(m,seats,11.632+1.679*j,false);
        }
    }else{
        for(double d:{3.927,6.148,9.431,16.29,18.172})partition(m,d);
        counter(m,2.266,-1);
        guard(m,17.341);
        for(double d:{10.934,14.155})diesel(m,d);
    }
}
}
