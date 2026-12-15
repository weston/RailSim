#include "Kansai.h"
#include "NumberPlate.h"
#include "CarGlass.h"

namespace rail::kansai {
// Paired seats share an armrest at the join. The club chair has
// taller side consoles and a padded head roll instead of the antimacassar.
Model chair(bool super){
    const auto insert=super?IvoryWeave:SandWeave,side=super?GoldWeave:IvoryWeave;
    const double h=super?.746:.688,w=super?.268:.249;
    Model m,back;
    m.box(Alloy,{.037,0,-.129},{.392,2*w-.028,.06});
    upholster(m,insert,{.053,0,-.045},{.236,w-.062,.069},{.058,.048,.042},false);
    upholster(back,insert,{.009,0,.287},{.079,w-.069,.371},{.057,.039,.071});
    for(int k:{-1,1}){
        const double y=(w-.044)*k;
        upholster(m,side,{.057,y,-.044},{.233,.054,.069},{.049,.035,.034},false);
        // Raised cheek pads curl forward over the shoulders.
        upholster(back,side,{.021,y,.282},{.099,.048,h*.55},{.041,.029,.068});
        upholster(back,side,{.038,k*(w-.047),h-.094},{.135,.062,.155},{.061,.036,.074});
        const double at=k*(w+.021);
        if(super){
            upholster(m,Linen,{.054,at,-.014},{.241,.021,.16},{.061,.016,.041},false);
        }else{
            m.beam(Alloy,{-.115,at,-.127},{-.104,at,.147},.042,.032);
            m.tube(Silver,{-.112,at-.021,.114},{-.112,at+.022,.114},.052,12);
        }
        upholster(m,Linen,{.062,at,.134},{.211,.021,.037},{.041,.014,.023},false);
        m.box(CocoaWeave,{.077,at,.171},{.367,.037,.013});
    }
    upholster(back,side,{0,0,h-.045},{.096,w,.106},{.053,.052,.056});
    if(super){
        upholster(back,CocoaWeave,{.121,0,h-.04},{.057,.187,.129},{.041,.048,.072});
    }else{
        // A cloth over the curved top, sagging at the middle of the hem.
        constexpr double a[]={-.099,-.079,-.034,.059,.101,.123,.117};
        constexpr double b[]={-.071,.034,.067,.064,.035,-.026,-.151};
        auto cord=[&](int i,int j){
            const double t=j/5.;
            return V{a[i]+.004*std::sin(t*std::abs(t)*8.-i),.137*t,h+b[i]+.018*t*t-.006};
        };
        for(int i=0;i<6;i++)for(int j=-5;j<5;j++)
            back.quad(Linen,cord(i,j),cord(i+1,j),cord(i+1,j+1),cord(i,j+1));
    }
    // Drop table, route card, latch, lower pocket and two pivots.
    upholster(back,Linen,{-.09,0,.316},{.028,.204,.206},{.009,.027,.029},false);
    back.box(Body,{-.118,0,.332},{.018,.346,.203});
    for(int j=0;j<4;j++){
        double card=.279-.032*j;
        back.box(j?Linen:SandWeave,{-.129,-.039,.379-j*.025},{.009,card,.012});
    }
    back.box(Zinc,{-.102,0,.543},{.082,.027,.057});
    for(int k:{-1,1})
        back.beam(Alloy,{-.103,k*.197,.147},{-.125,k*.201,.012},.021,.014);
    back.box(CocoaWeave,{-.097,0,.015},{.035,.359,.132});
    back.box(Seal,{-.112,0,.086},{.023,.366,.014});
    const double angle=super?.191:.149;
    m.mount(back,{{-.153,0,0},{std::cos(angle),0,std::sin(angle)},{0,1,0},{-std::sin(angle),0,std::cos(angle)}});
    return m;
}

Model lid(bool super){
    Model m;
    // Local origin at the top piano hinge. Both sides use this profile,
    // with the right-hand bin turned 180 degrees about the vertical.
    constexpr double y[]={.007,.048,.122,.193,.237,.254};
    constexpr double z[]={-.006,-.054,-.147,-.251,-.348,-.403};
    const double w=super?.59:.506;
    for(int i=0;i<5;i++){
        for(int k:{0,1}){
            double d=k*.022;
            auto p=[&](double a,int b){return V{a,y[b]+d,z[b]};};
            m.quad(Linen,p(w,i),p(-w,i),p(-w,i+1),p(w,i+1));
        }
        for(double at:{w,-w}){
            V a{at,y[i],z[i]},b{at,y[i+1],z[i+1]},d{0,.022,0};
            m.quad(Timber,a,b,b+d,a+d);
        }
    }
    m.box(Linen,{0,.262,-.407},{2*w,.031,.012});
    m.quad(Console,{-.051,.202,-.285},{.051,.202,-.285},{.025,.231,-.357},{-.025,.231,-.357});
    m.box(Bronze,{0,.195,-.301},{.103,.016,.014});
    m.box(Seal,{0,.206,-.319},{.047,.021,.008});
    return m;
}

namespace {
// The same cabin baggage rests on the roller shelf or lies on its
// side in a locker. Soft radiused case, piping, straps and a paper tag.
void carryOn(Model& m,V at,int variant){
    constexpr Surface finish[]={RiverWeave,CocoaWeave,Body,PlumWeave};
    upholster(m,finish[variant%4],at,{.291,.186,.121},{.057,.051,.046},false);
    for(double x:{-.196,.196}){
        m.box(Seal,at+V{x,0,0},{.033,.383,.247});
        m.box(Bronze,at+V{x,-.194,.034},{.04,.014,.036});
    }
    for(double x:{-.071,.071})m.box(Alloy,at+V{x,-.2,.009},{.022,.049,.022});
    m.box(Seal,at+V{0,-.221,.01},{.162,.027,.029});
    m.box(Linen,at+V{.066,-.228,-.031},{.059,.012,.093});
    m.box(Safflower,at+V{.066,-.236,-.046},{.056,.009,.022});
}
void lockers(Model& m,const Layout& p,int k,bool bins){
    const double x=-(p.front()+p.back())*.5,length=p.back()-p.front();
    // Inside shadow and concealed light strip under the baggage shelf.
    m.box(CocoaWeave,{x,k*1.52,3.281},{length,.083,.426});
    m.box(Timber,{x,k*1.284,3.078},{length,.544,.057});
    m.box(Light,{x,k*1.388,3.043},{length,.086,.016});
    m.box(Bronze,{x,k*1.018,3.057},{length,.018,.024});
    m.box(Linen,{x,k*1.131,3.518},{length,.803,.058});
    m.box(Seal,{x,k*hinge,3.508},{length,.033,.042});
    const Model cover=bins?Model{}:lid(p.super());
    for(int j=0;j<=p.rows;j++){
        const double at=-p.center(j),w=p.pitch()*.5;
        m.box(CocoaWeave,{at+w,k*1.262,3.304},{.015,.511,.4});
        if(j==p.rows)break;
        const double side=k;
        if(!bins)m.mount(cover,{{at,side*hinge,hingeHeight},{side,0,0},{0,side,0}});
        int bag=j+int(k>0)*3+2*p.car;
        const int row=p.turns()?p.rows-1-j:j;
        if(row==1 || bag%4==1 || bag%4==2){
            Model caseAndTag;
            carryOn(caseAndTag,{.029,1.247,3.234},bag/2);
            m.mount(caseAndTag,{{at,0,0},{side,0,0},{0,side,0}});
        }
    }
}
void ceiling(Model& m,const Layout& p){
    const double start=-p.front(),end=-p.back(),length=start-end;
    // Shallow vault with narrow bronze ribs at each bay.
    auto v=[](double x,int i){
        return V{x,.099*i,3.713-.00289*i*i};
    };
    for(int i=-8;i<8;i++)
        m.quad(Linen,v(start,i),v(end,i),v(end,i+1),v(start,i+1));
    for(int row=0;row<=p.rows;row++){
        const double x=-p.front()-p.pitch()*row;
        if(row<p.rows)m.tube(Light,{x-.01,0,3.602},{x-p.pitch()+.01,0,3.602},.128,14);
        m.tube(Bronze,{x-.018,0,3.602},{x+.018,0,3.602},.136,14);
        for(int i=-8;i<8;i++){
            const V drop{0,0,.012};
            m.beam(Bronze,v(x,i)-drop,v(x,i+1)-drop,.023,.021);
        }
    }
    for(int k:{-1,1}){
        m.box(Timber,{(start+end)/2,k*.652,3.539},{length,.081,.031});
        m.box(Console,{(start+end)/2,k*.652,3.521},{length,.041,.009});
    }
}

// Full-height oval door and backlit car number at each saloon end.
void bulkhead(Model& m,const Layout& p,double x,double side){
    constexpr double mid=2.259,w=1.058;
    Model divider;
    // Use the same oval cut-out as the sliding gate, turned across the
    // saloon. A metal lip catches light from the baggage room beyond it.
    glass::window(divider,0,.03,.636,mid,1.629,w,CamphorWood,.99,1.);
    glass::window(divider,0,-.03,.636,mid,1.629,w,CamphorWood,.99,1.,true);
    m.mount(divider,{{x,0,0},{0,-side,0},{side,0,0}});
    m.box(CamphorWood,{x,0,3.482},{.072,w,.465});
    for(int k:{-1,1}){
        m.box(CamphorWood,{x,k*1.046,2.489},{.072,1.034,2.422});
        m.box(CherryWood,{x+side*.038,k*.531,2.264},{.021,.023,1.99});
        m.box(Linen,{x+side*.043,k*1.041,3.332},{.018,.952,.026});
    }
    for(int j=0;j<40;j++){
        auto rim=[&](int i,double d){
            double a=i*pi/20;
            return V{x+side*(.031+.469*d),(.346+d)*std::sin(a),mid+(.841+d)*std::cos(a)};
        };
        m.quad(Silver,rim(j,0),rim(j,.024),rim(j+1,.024),rim(j+1,0));
    }
    m.box(Console,{x+side*.059,0,3.301},{.064,.892,.181});
    numberPlate(m,{x+side*.096,0,3.305},{side,0,0},{0,side,0},
                std::to_string(p.car+1),.106,Light,Console,false);
    for(int k:{-1,1})
        m.box(Light,{x+side*.092,k*.288,3.304},{.015,.215,.063});
}
void baggage(Model& m,int n,double x,double side){
    const double y=side*1.134;
    for(int k:{-1,1}){
        m.box(Timber,{x+.636*k,y,1.987},{.051,.823,1.433});
        m.box(Silver,{x+.635*k,.731*side,1.986},{.036,.069,1.469});
    }
    for(double z:{1.414,2.053}){
        m.box(Alloy,{x,y,z},{1.272,.771,.044});
        for(int i=0;i<10;i++)
            m.tube(Silver,{x-.613,side*(.774+i*.079),z+.041},
                          {x+.613,side*(.774+i*.079),z+.041},.031,8);
        m.box(Seal,{x,side*.751,z-.04},{1.253,.041,.072});
        for(int i=0;i<4;i++){
            const double at=x-.456+i*.295;
            m.box(Zinc,{at,side*.725,z-.041},{.067,.053,.069});
            m.box(Linen,{at,side*.706,z-.117},{.049,.029,.097});
        }
    }
    Model bag;
    carryOn(bag,{.176,1.072,1.611},n);
    m.mount(bag,{{x,0,0},{side,0,0},{0,side,0}});
}
void drinks(Model& m,double x){
    m.box(Timber,{x,1.151,2.188},{1.117,.794,1.836});
    m.box(Alloy,{x,.747,2.178},{1.056,.031,1.787});
    m.box(Light,{x,.729,2.591},{.889,.037,.747});
    m.box(Console,{x,.709,1.604},{.724,.057,.239});
    m.box(Safflower,{x,.712,1.932},{.724,.047,.163});
    m.box(Seal,{x-.341,.701,2.112},{.242,.059,.107});
    for(int j=0;j<3;j++){
        const double z=2.257+j*.231;
        m.box(Zinc,{x,.673,z},{.877,.101,.038});
        for(int k=-4;k<=4;k++){
            const V at{x+.091*k,.674,z};
            const auto label=(k+j+4)%3;
            m.tube(label==0?Safflower:label==1?Fabric:RiverWeave,at+V{0,0,.022},at+V{0,0,.164},.036,8);
            m.tube(Silver,at+V{0,0,.164},at+V{0,0,.18},.019,7);
            m.box(Console,at+V{0,-.053,0},{.066,.009,.018});
        }
    }
}
}

void interior(Model& m,const Spec& s,const Layout& p,Seating* seats,bool separate,bool bins){
    ceiling(m,p);
    const double start=p.cab()?join:.056,end=s.length(p.car)-.056;
    for(int k:{-1,1})lockers(m,p,k,bins);
    bulkhead(m,p,-p.front(),-1.);
    bulkhead(m,p,-p.back(),1.);
    for(int k:{-1,1}){
        const double x=k>0?(p.back()+end)*.5:(p.front()+start)*.5;
        const double length=k>0?end-p.back():p.front()-start;
        m.box(Linen,{-x,0,3.385},{length,3.108,.046});
        if(!p.cab() || k>0)m.box(Light,{-x,0,3.351},{length*.793,.328,.029});
    }
    // Leave a clear passage at each plug door. Boarding is at alternate
    // ends of the train, with lockers between the saloon and vestibule.
    const bool aft=p.car%2==0 || p.turns();
    const double x=aft?-p.back()-.791:-p.front()+.791;
    baggage(m,p.car,x,-1.);
    if(p.car==2){
        drinks(m,x);
        double near=-p.center(p.rows-1);
        m.box(CharcoalWeave,{near,.908,1.282},{.929,1.146,.022});
        m.tube(Alloy,{near-.438,1.467,1.958},{near+.475,1.467,1.958},.018,9);
        for(int k:{-1,1})m.tube(Alloy,{near+.396*k,1.467,1.958},{near+.396*k,1.556,1.958},.018,9);
    }else baggage(m,p.car+1,x,1.);

    const auto furniture=separate?Model{}:chair(p.super());
    const double k=p.turns()?-1.:1.;
    for(int j=0;j<p.rows;j++)for(int col=0;col<4;col++){
        if(!p.present(j,col))continue;
        const V at{-p.center(j),p.lateral(col),1.724};
        if(seats)seats->push_back({at,p.turns()?-pi:0.});
        if(!separate)m.mount(furniture,{at,{k,0,0},{0,k,0}});
        m.box(Alloy,at+V{0,0,-.433},{.376,.283,.026});
        m.box(Console,at+V{0,0,-.302},{.214,.168,.258});
    }
}
}
