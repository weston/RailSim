#include "SevenStars.h"
#include "CoachPanes.h"
#include "NumberPlate.h"

namespace rail::stars {
namespace {
// Extrude the whole crown, including the air conditioner covers, from
// the same half ellipse. Lift the fins just clear of the curved cover.
V rib(double d,double t,double lift=0.){
    return {-d,(1.65+lift)*std::sin(t),spring+(crown-spring+lift)*std::cos(t)};
}
V up(double t){return V{0.,(crown-spring)*std::sin(t),1.65*std::cos(t)}.unit();}
void cover(Model& m,Surface mat,double a,double b,double first,double last,int count,double lift){
    for(int i=0;i<count;i++){
        double l=std::lerp(first,last,double(i)/count),r=std::lerp(first,last,double(i+1)/count);
        m.smooth(mat,rib(a,l,lift),rib(a,r,lift),rib(b,r,lift),rib(b,l,lift),up(l),up(r),up(r),up(l));
    }
}
void crownEnd(Model& m,double d){
    for(int j=-12;j<12;j++){
        V a=rib(d,pi*j/24.),b=rib(d,pi*(j+1)/24.);
        m.triangle(Paint,{-d,0,spring-.041},a,b);
    }
    m.box(Body,{.026-d,0,spring-.061},{.067,3.233,.127});
}
void endWindow(Model& m,bool last){
    const double d=last?20.25:0.,x=-d,k=last?-1.:1.;
    auto at=[&](double lift,double y,double z){return V{x+k*lift,y,z};};
    auto panel=[&](Surface mat,double y,double z,double w,double h,double depth=.104,double out=-.054){
        m.box(mat,at(out,y,z),{depth,w,h});
    };
    crownEnd(m,d);
    // A picture frame enclosing one uninterrupted pane in suite 701.
    panel(Paint,0,1.261,3.299,.524);
    panel(Paint,0,3.304,3.299,.245);
    for(int j:{-1,1}){
        panel(Paint,j*1.511,2.353,.278,1.67);
        panel(CherryWood,j*1.441,2.314,.248,1.965,.058,-.135);
        panel(Seal,j*1.344,2.358,.083,1.701,.108,-.042);
        panel(Stripe,j*1.391,2.353,.017,1.765,.035,.018);
        panel(CamphorWood,j*1.302,2.353,.051,1.801,.04,-.161);
        const double z=j==1?3.158:1.541;
        panel(Seal,0,z,2.693,.067,.092,-.036);
        panel(Stripe,0,z+.069*j,2.799,.018,.031,.017);
        panel(CherryWood,0,z-.016*j,2.635,.084,.059,-.146);
        for(int n=0;n<6;n++){
            V a=at(.023,j*1.522,1.586+.259*n);
            m.tube(Body,a-V{.028*k,0.,0.},a,.038,9);
            m.tube(Alloy,a,a+V{.008*k,0.,0.},.019,7);
        }
        m.tube(Iron,at(.091,j*1.537,1.224),at(.091,j*1.537,1.999),.028,9);
        for(double h:{1.226,1.996})m.tube(Iron,at(0,j*1.537,h),at(.095,j*1.537,h),.026,9);
        for(int n=0;n<3;n++){
            double y=(.821+.182*n)*j;
            V p=at(.071,y,1.294);
            const double r=n==2?.071:.048;
            m.tube(Body,at(-.02,y,p.z),p,r+.023,16);
            m.tube(Iron,p,p+V{.017*k,0,0},r+.012,16);
            p.x+=.026*k;
            bool lit=last && n<2;
            m.tube(lit?RedLight:n==2?Silver:Carmine,p-V{.011*k,0,0},p,r,16);
            if(lit)m.lamps.push_back({p,r,{k,0.,0.}});
        }
    }
    m.quad(Glazing,at(-.055,-1.331,1.551),at(-.055,1.331,1.551),at(-.055,1.331,3.161),at(-.055,-1.331,3.161));
    compass(m,at(.017,0,1.251),{k,0.,0.},.157);
    for(int j=-3;j<=3;j++){
        V a=at(.016,.109*j,3.756);
        m.tube(Stripe,a,a+V{k*.012,0,0},.019,6);
    }
    numberPlate(m,at(.042,0,3.572),{k,0.,0.},{0.,k,0.},"SEVEN STARS IN KYUSHU",.081,Stripe,Paint,false);
    V lamp=at(.022,0.,3.947);
    m.tube(Body,lamp-V{.051*k,0.,0.},lamp+V{.116*k,0.,0.},.111,18);
    m.tube(Iron,lamp+V{.105*k,0.,0.},lamp+V{.124*k,0.,0.},.09,18);
    m.tube(Silver,lamp+V{.122*k,0.,0.},lamp+V{.131*k,0.,0.},.061,18);
    // A folded skirt, with the corners chamfered clear of the steps.
    // Keep the recess in the centre dark behind the coupling.
    panel(Body,0.,.648,2.301,.614,.161,-.146);
    panel(Iron,0.,.972,3.239,.116,.234,-.119);
    panel(Seal,0.,.832,.562,.382,.161,-.043);
    panel(Iron,0.,.837,.367,.275,.262,.042);
    panel(Alloy,-.046,.874,.204,.224,.063,.183);
    for(int j:{-1,1}){
        V a=at(-.065,j*1.142,.341),b=at(-.069,j*1.143,.939),
          c=at(-.24,j*1.524,.939),e=at(-.216,j*1.344,.484);
        m.quad(Body,a,b,c,e);
        m.beam(Body,a,e,.059,.059);
        m.beam(Body,e,c,.057,.068);
        panel(Iron,1.301*j,.714,.368,.04,.341,-.528);
        panel(Iron,1.247*j,.431,.302,.04,.309,-.504);
        panel(Silver,1.472*j,.714,.039,.036,.354,-.528);
        panel(Silver,1.394*j,.431,.029,.035,.316,-.504);
        panel(Body,1.242*j,.681,.044,.535,.044,-.661);
        panel(Body,1.185*j,.681,.044,.535,.044,-.368);
        auto pipe=[&](int i){return at(.066+.108*std::sin(i*pi/12.),j*(.834-.65*i/12.),.834-.483*std::sin(i*pi/12.)-.092*i/12.);};
        for(int i=0;i<12;i++)m.tube(Rubber,pipe(i),pipe(i+1),.027,7);
        m.tube(Silver,at(-.104,.834*j,.834),pipe(0),.072);
    }
}
void gangway(Model& m,double d,int k){
    const double x=-d;
    crownEnd(m,d);
    m.box(Paint,{x-.047*k,0,2.218},{.091,3.297,2.424});
    m.box(CherryWood,{x-.117*k,0.,2.315},{.059,3.125,2.315});
    m.box(CamphorWood,{x-.156*k,0.,2.234},{.068,1.111,2.107});
    m.box(CherryWood,{x-.203*k,0.,2.229},{.069,.993,2.074});
    m.box(Body,{x-.246*k,0.,2.519},{.021,.734,.987});
    m.box(Stripe,{x-.26*k,.365,2.112},{.037,.035,.341});
    for(int side:{-1,1})for(int j=0;j<6;j++){
        double a=x+(.024+.041*j)*k;
        m.box(Rubber,{a,side*.712,2.271},{.036,.121,2.339});
        m.box(Rubber,{a,side*.351,3.367},{.036,.747,.141});
    }
    m.box(Iron,{x+k*.132,0.,1.098},{.264,1.591,.153});
    m.box(Iron,{x+k*.139,0.,.837},{.311,.26,.223});
    for(int i=0;i<4;i++){
        const double y=(i-1.5)*.198;
        m.tube(Rubber,{x,y,.764},{x+k*.262,y,.444},.034,8);
    }
}
void border(Model& m,double d,int k,double width,double low,double high,double y,bool door){
    double x=-d,w=width*.5;
    for(int j:{-1,1}){
        m.box(door?Stripe:CamphorWood,{x+j*(w+.017),y,(low+high)*.5},{.034,.051,high-low+.074});
        m.box(door?Stripe:CamphorWood,{x,y,j<0?low-.018:high+.018},{width+.019,.045,.036});
        if(door)continue;
        V rail{x+j*(w-.043),y-.039*k,(low+high)*.5};
        for(int t=0;t<3;t++){
            V v=rail+V{-j*.049*t,k*(t%2)*.019,0};
            m.box(t%2?GoldWeave:Linen,v,{.064,.046,high-low-.017});
        }
    }
    if(!door)m.box(CherryWood,{x,y-.037*k,low-.044},{width+.172,.136,.051});
}
void door(Model& m,double d,int k){
    const double x=-d,y=k*1.637;
    m.box(Paint,{x,y,1.625},{.881,.077,.841});
    m.box(Body,{x,y,3.173},{.881,.077,.158});
    m.box(CherryWood,{x,y-.056*k,1.635},{.874,.035,.872});
    m.box(Stripe,{x,y+.043*k,1.39},{.882,.017,.018});
    for(int j:{-1,1}){
        m.box(Paint,{x+j*.345,y,2.569},{.197,.08,1.083});
        m.box(Seal,{x+j*.427,y+.047*k,2.231},{.018,.015,1.974});
    }
    m.box(Glazing,{x,y,2.57},{.507,.008,1.064});
    border(m,d,k,.514,2.056,3.082,y+.037*k,true);
    m.box(Stripe,{x+.306,y-.064*k,2.111},{.031,.061,.283});
    m.box(Silver,{x+.303,y+.067*k,2.088},{.029,.046,.241});
    m.box(Body,{x,y+.037*k,1.827},{.572,.036,.291});
    compass(m,{x,y+.068*k,1.834},{0.,double(k),0.},.103);
}

// Walnut panels have clipped corners around the inlaid rosettes. Fit
// them into the gaps left by the asymmetric window layouts on each wall.
void inlay(Model& m,double d,double space,int k,bool lounge){
    const double w=std::min(.456,.5*space-.089);
    if(w<.164)return;
    auto pt=[&](double x,double z,double lift=0.){return V{x-d,k*(1.516-lift),2.481+z};};
    for(int j:{-1,1}){
        m.box(CherryWood,pt(j*w,.0),{.063,.086,1.359});
        m.box(CamphorWood,pt(j*w,.0,.044),{.027,.017,1.311});
        m.box(CherryWood,pt(0.,j*.596),{w*2.,.084,.053});
        m.box(Bronze,pt(0.,j*.596,.041),{w*2.,.009,.009});
    }
    if(!lounge || w<.215)return;
    const double sx=w*.792,sz=.376;
    auto corner=[&](int j,double size,double lift){
        const double angle=(int(j/2)+.5)*pi*.5+(j%2?.202:-.202);
        return pt(std::cos(angle)*sx*size,std::sin(angle)*sz*size,lift);
    };
    for(int j=0;j<8;j++){
        m.quad(CamphorWood,corner(j,1.,.044),corner(j+1,1.,.044),
            corner(j+1,.924,.057),corner(j,.924,.057));
        m.triangle(CherryWood,pt(0,0,.039),corner(j,.924,.057),corner(j+1,.924,.057));
    }
    compass(m,pt(0,.003,.062),{0.,-double(k),0.},std::min(w*.449,.143));
}

// Position the centre rosette in the largest blank bay between windows.
// Room doors open onto alternating sides of the train.
struct Pane {double d,w,h;};
void wall(Model& m,const Spec& s,Plan p,int k,Doors* parts){
    double L=p.end(),d=-entryCenter(s,roleOf(s,p.car),0,p.car);
    constexpr double half=.448;
    m.box(Body,{-L*.5,k*1.574,1.103},{L,.148,.182});
    m.box(Stripe,{-L*.5,k*1.651,1.159},{L,.017,.016});
    for(int j:{-1,1}){
        m.box(Body,{-d+j*(half+.016),k*1.611,2.232},{.032,.137,2.113});
        m.box(Stripe,{-d+j*(half+.016),k*1.686,2.232},{.012,.013,2.103});
        m.box(Silver,{-d,k*(1.531+.073*j),1.181},{.921,.08,.035});
    }
    m.box(Paint,{-d,k*1.611,(spring+3.245)*.5},{2.*half,.089,spring-3.245});
    m.box(Seal,{-d,k*1.65,3.252},{.928,.112,.054});
    door(parts && k==1?(*parts)[0]:m,d,k);
    std::vector<Pane> bays;
    auto window=[&](double x,double width=1.129,double h=1.072){bays.push_back({x,width,h});};
    if(p.car==1){
        for(int j=0;j<4;j++)window(2.827+2.269*j);
        window(13.069,.421,.432);
        window(17.167,.822,.801);
    }else if(p.car==2){
        for(int j=0;j<4;j++)window(5.337+1.991*j);
        window(14.042,.994);
        window(15.648,.527);
    }else{
        bool inner=k==p.roomSide();
        if(p.locker()){
            window(2.589,.811,.974);
            if(!inner)window(4.567,.866,.974);
        }
        for(int j=0;j<p.suites();j++){
            const double bed=p.bed(j),lounge=p.lounge(j);
            if(inner){
                window(bed,1.211);
                window(lounge,1.355);
            }else{
                window(bed-.419,.614);
                window(bed+.419,.614);
                if(p.deluxe() || p.car==3)window(lounge,.881);
            }
        }
        if(p.car==3){
            window(10.776,.878,1.013);
            window(14.952,.824,1.013);
            if(k>0)window(16.611,.824,1.013);
        }
        if(p.deluxe())window(19.272,.883);
    }
    std::sort(bays.begin(),bays.end(),[](auto a,auto b){return a.d<b.d;});
    double width=0.,crest=0.;
    for(auto [a,b]:{std::pair{0.,d-half},{d+half,L}}){
        panes::Field region;
        double last=a+.272;
        auto gap=[&](double end){
            if(end-last>width){width=end-last;crest=(last+end)*.5;}
            const double x=.5*(last+end);
            if(p.saloon() || (p.deluxe() && x>15.78))
                inlay(m,x,end-last,k,p.car==1 || x<12.241 || p.deluxe());
        };
        for(auto pane:bays)if(pane.d>a && pane.d<b){
            const double low=2.449-pane.h*.5,high=2.449+pane.h*.5;
            region.light(pane.d,2.449,pane.w,pane.h,.047);
            border(m,pane.d,k,pane.w,low,high,k*1.534,false);
            gap(pane.d-pane.w*.5);
            last=pane.d+pane.w*.5;
            for(int n:{-1,1}){
                m.box(Body,{-pane.d+n*(pane.w*.5+.026),k*1.658,2.449},{.049,.027,pane.h+.091});
                m.box(Body,{-pane.d,k*1.658,2.449+n*(pane.h*.5+.026)},{pane.w+.042,.026,.038});
            }
        }
        gap(b-.272);
        region.build(m,k,Paint,CherryWood,[](double){return 1.65;},a,b,floor,spring,{});
        m.box(Stripe,{-(a+b)*.5,k*1.661,1.39},{b-a,.021,.018});
        m.box(CamphorWood,{-(a+b)*.5,k*1.545,1.891},{b-a,.046,.057});
        m.box(Bronze,{-(a+b)*.5,k*1.509,1.854},{b-a,.062,.014});
        m.box(CherryWood,{-(a+b)*.5,k*1.498,3.117},{b-a,.132,.055});
        m.box(CamphorWood,{-(a+b)*.5,k*1.444,3.091},{b-a,.062,.023});
        m.box(CherryWood,{-(a+b)*.5,k*1.543,1.341},{b-a,.05,.279});
    }
    double r=std::min(.362,width*.295);
    V n{0.,double(k),0.},right{-double(k),0.,0.};
    compass(m,{-crest,k*1.666,2.486},n,r);
    numberPlate(m,{-crest,k*1.655,1.902},n,right,"SEVEN STARS",std::min(.108,width*.069),Stripe,Paint,false);
    numberPlate(m,{-(p.deluxe()?.291:d<10?L-.433:.433),k*1.658,2.724},n,right,std::to_string(p.car),.275,Stripe,Paint,false);
    for(int i=0;i<14;i++){
        double x=-(i<7?1.841+.288*i:L-1.841-.288*(i-7));
        V base{x,k*1.663,3.292};
        m.quad(Stripe,base+V{0,0,.056},base+V{.024,0,0},base-V{0,0,.056},base-V{.024,0,0});
    }
}
void chassis(Model& m,Plan p){
    double L=p.end();
    m.box(Iron,{-L*.5,0.,1.092},{L-.068,3.173,.174});
    for(int k:{-1,1}){
        m.box(Body,{-L*.5,k*1.467,.965},{L-.135,.093,.096});
        m.box(Iron,{-L*.5,k*1.195,.947},{L-.447,.127,.046});
    }
    for(int j=0;j<5;j++){
        double d=5.881+2.052*j;
        m.box(Iron,{-d,0.,.706},{1.93,2.51,.561});
        for(int k:{-1,1}){
            const V c{-d,1.26*k,.729};
            m.box(Body,c,{1.884,.072,.511});
            m.box(Iron,c+V{0,k*.041,0.},{1.816,.025,.467});
            if(p.saloon() || j==4 || j==1){
                for(int i=-3;i<=3;i++)
                    m.box(Alloy,c+V{0,k*.064,i*.054},{1.682,.025,.014});
                m.box(Iron,c+V{0,k*.078,0.},{.04,.015,.425});
            }else for(int n:{-1,1}){
                m.box(Seal,c+V{n*.661,k*.067,0.},{.181,.014,.088});
                m.box(Alloy,c+V{n*.661,k*.081,0.},{.107,.029,.018});
            }
        }
    }
}
}

void roof(Model& m,Plan p){
    const int n=p.saloon()?2:5;
    for(int i=0;i<n;i++){
        double d=p.saloon()?5.772+8.435*i:1.997+3.991*i,half=p.saloon()?2.326:1.169;
        cover(m,Seal,d-half,d+half,-1.164,1.164,24,.009);
        cover(m,Body,d-half+.024,d+half-.024,-1.155,1.155,24,.022);
        for(int k:{-1,1}){
            const double a=k*.619;
            cover(m,Iron,d-half+.218,d+half-.218,a-.358,a+.358,10,.03);
            for(int j=-4;j<=4;j++){
                double t=a+j*.078;
                m.box(Seal,rib(d,t,.045),{2.*half-.517,.029,.014});
            }
        }
        double s=d-half*.42;
        cover(m,Seal,s-.138,s+.138,-1.156,1.156,24,.054);
        for(double d0:{d-half*.889,d+half*.889})cover(m,Paint,d0-.023,d0+.023,-1.168,1.168,24,.033);
    }
}
void coach(Model& m,const Spec& s,Plan p,Doors* doors,Seating* seats,bool separate){
    const double l=p.end();
    for(int k:{-1,1})wall(m,s,p,k,doors);
    cover(m,Paint,0,l,-pi*.5,pi*.5,36,0.);
    chassis(m,p);
    if(p.car==1 || p.deluxe())endWindow(m,p.deluxe());
    if(p.car>1)gangway(m,0.,1);
    if(!p.deluxe())gangway(m,l,-1);
    roof(m,p);
    rooms(m,p,seats,separate);
}
}
