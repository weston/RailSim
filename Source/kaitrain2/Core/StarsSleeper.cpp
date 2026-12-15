#include "SevenStars.h"
#include "NumberPlate.h"

namespace rail::stars {
// Each upholstered back pivots on the long edge just above the seat.
// The bed linen, pillow and runner travel with it. The fold-out in 301
// uses the same geometry detached in the showroom.
Model bedding(int dir,bool join){
    Model m;
    const double half=join?.518:.441;
    const V center{dir*half,0.,0.};
    m.box(CherryWood,center-V{0.,0.,.048},{2.*half,2.123,.097});
    upholster(m,PlumWeave,center-V{0.,0.,.117},{half-.029,1.023,.033},{.061,.113,.022},false);
    for(int j=-3;j<=3;j++){
        V v=center+V{0.,j*.271,-.151};
        m.tube(Stripe,v,v+V{0,0,-.009},.014,6);
    }
    upholster(m,Linen,center+V{0.,0.,.061},{half-.008,1.047,.076},{.049,.074,.032},false);
    upholster(m,Linen,center+V{0.,.157,.143},{half-.012,.874,.047},{.045,.044,.033},false);
    upholster(m,Linen,center+V{.008,-.777,.186},{.339,.233,.07},{.119,.098,.048});
    m.box(GoldWeave,center+V{0.,.621,.191},{2.*half-.033,.378,.021});
    for(int k:{-1,1}){
        m.box(CherryWood,center+V{0.,.621+k*.169,.202},{2.*half-.028,.019,.006});
        m.box(GoldWeave,center+V{k*(half-.018),.62,.144},{.021,.378,.114});
        V a{0.,k*.728,0.};
        m.tube(Bronze,a+V{0.,-.142,0.},a+V{0.,.142,0.},.029,9);
    }
    return m;
}

namespace {
// Small marquetry landscapes in the suites. Layering the veneer lets
// the burnished sun catch the light separately from the mountain ridges.
void marquetry(Model& m,Plan p,int j){
    const double dir=p.bathFirst(j)?-1.:1.;
    V c{-p.partition(j)+.055*dir,p.roomSide()*.377,2.728};
    m.box(CamphorWood,c,{.032,1.369,.682});
    m.box(Bronze,c+V{.024*dir,0.,0.},{.027,1.303,.629});
    m.box(Linen,c+V{.039*dir,0.,0.},{.014,1.261,.591});
    auto pt=[&](double u,double v,double lift=0.){return c+V{dir*(.048+lift),u*dir,v};};
    const double x=(j?.261:-.256);
    for(int n=0;n<32;n++){
        auto sun=[&](int i){return pt(x+.1*std::sin(pi*i/16.),.097+.1*std::cos(pi*i/16.),.003);};
        m.triangle(Stripe,pt(x,.097,.003),sun(n),sun(n+1));
    }
    for(int i=0;i<3;i++){
        const double angle=p.car*.723+2.105*j+.816*i;
        auto peak=[&](int n,bool base=false){
            const double x=(n-14)/24.;
            const double z=-.089*i+.042+.081*std::sin(12.*x+angle)+.017*std::cos(34.*x+angle*9.);
            return pt(x,base?-.258:std::max(-.253,z),.007+i*.004);
        };
        for(int n=0;n<28;n++)m.quad(i==0?CamphorWood:i==1?RiverWeave:IndigoWeave,
            peak(n),peak(n+1),peak(n+1,true),peak(n,true));
    }
}
void cabin(Model& m,Plan p,int j,Seating* seats,bool separate){
    double d=p.bed(j),k=p.roomSide(),side=k*bedSide;
    const bool joined=p.car==4 && j==1;
    for(int dir:{-1,1}){
        V hinge{-d-dir*hingeHalf,side,mattressHeight};
        m.box(CherryWood,hinge+V{dir*.333,0.,-.332},{.605,2.106,.319});
        for(int h:{-1,1}){
            V front=hinge+V{dir*.645,.548*h,-.314};
            m.box(CamphorWood,front,{.031,.969,.231});
            m.box(Bronze,front+V{dir*.033,0.,.055},{.042,.116,.019});
        }
        upholster(m,PlumWeave,hinge+V{.33*dir,0.,-.223},{.315,1.058,.066},{.075,.061,.044},false);
        if(seats)seats->push_back({hinge+V{dir*.447,0.,.141},-k*pi*.5});
        if(!separate || p.car!=3){
            Frame f{hinge,{-k,0.,0.},{0.,-k,0.},{0.,0.,1.}};
            m.mount(bedding(k<0?dir:-dir,joined),f);
        }
    }
    // Folding shutter at the head of the beds, with a reading lamp
    // on either side. Alternate the view from one carriage to the next.
    for(int n:{-1,1}){
        V a{-d+n*1.063,k*1.36,floor+.53};
        m.box(CamphorWood,a,{.231,.348,.043});
        light(m,a+V{0,0,.019},.066);
        // Leave the folded sofa backs clear on the accessible twin.
        V trim{-d+n*.763,k*1.484,2.483};
        m.box(CherryWood,trim,{.136,.196,1.252});
        m.box(CamphorWood,trim+V{0.,-.102*k,.026},{.048,.019,1.167});
        for(int t:{-1,1})m.box(Bronze,trim+V{0.,-.071*k,.541*t},{.159,.104,.029});
        V bracket=trim+V{0.,-.099*k,.262};
        m.tube(Bronze,bracket,bracket+V{0.,-.145*k,0.},.036,8);
        bracket.y-=.142*k;
        m.tube(Bronze,bracket,bracket+V{0.,0.,.066},.064,10);
        m.tube(DeckLamp,bracket+V{0.,0.,.064},bracket+V{0.,0.,.184},.052,12);
        m.tube(Stripe,bracket+V{0.,0.,.183},bracket+V{0.,0.,.199},.06,10);
    }
    marquetry(m,p,j);
    double x=-p.lounge(j);
    if(p.deluxe()){
        if(j==1){
            // The picture window is a metre beyond the little circular
            // table. Low furniture keeps the full-width view open.
            chair(m,{-18.968,-.891,1.655},pi*.303,PlumWeave);
            chair(m,{-18.969,.891,1.655},-pi*.303,PlumWeave);
            V c{-19.146,0.,floor+.653};
            m.tube(Bronze,c-V{0.,0.,.655},c,.068,14);
            m.tube(CherryWood,c-V{0.,0.,.07},c,.363,26);
            ceramic(m,c+V{0.,.166,0.});
            ceramic(m,c-V{0.,.166,0.});
            for(int k:{-1,1}){
                V beam{-17.712,k*.518,3.453};
                m.box(CherryWood,beam,{4.71,.068,.089});
                m.box(CamphorWood,beam-V{0,0,.051},{4.69,.024,.013});
                for(int j=-1;j<=1;j++){
                    V base=beam+V{j*1.385,0.,-.047};
                    m.tube(Bronze,base,base-V{0.,0.,.049},.105,12);
                    m.tube(DeckLamp,base-V{0.,0.,.047},base-V{0.,0.,.123},.082,12);
                    m.tube(Stripe,base-V{0.,0.,.12},base-V{0.,0.,.14},.059,12);
                }
            }
            chair(m,{-16.695,.981,1.655},-pi*.628,CharcoalWeave);
            chair(m,{-16.612,-.981,1.655},pi*.639,CharcoalWeave);
        }else{
            for(int n:{-1,1})chair(m,{x+n*.777,-.768,1.655},n==1?pi:0,CharcoalWeave);
            V c{x,-.869,1.843};
            m.tube(Bronze,c-V{0,0,.648},c,.076);
            m.tube(CamphorWood,c-V{0,0,.085},c,.363,20);
            light(m,c);
        }
    }else{
        const double side=k*1.234;
        V c{x,side,floor+.698};
        m.box(CherryWood,c-V{0.,0.,.097},{1.293,.524,.196});
        m.box(CamphorWood,c,{1.318,.617,.046});
        for(int n:{-1,1})m.box(CherryWood,c+V{n*.568,0.,-.432},{.053,.542,.531});
        ceramic(m,c+V{-.232,0.,.023});
        light(m,c+V{.447,0.,.022});
        chair(m,c+V{0.,-.624*k,-.239},k*pi*.5,GoldWeave);
    }
}
void wash(Model& m,double d,int k){
    V c{-d,k*1.145,floor+.815};
    m.box(CherryWood,c-V{0.,0.,.436},{1.306,.698,.799});
    m.box(CamphorWood,c,{1.392,.737,.081});
    ceramic(m,c+V{0.,-.033*k,.038},.224,Enamel);
    V tap=c+V{.304,k*.16,.025};
    m.tube(Bronze,tap,tap+V{0.,0.,.394},.031,10);
    m.tube(Stripe,tap+V{0.,0.,.379},tap+V{-.175,-.167*k,.371},.019,10);
    m.box(Bronze,c+V{0.,k*.303,.817},{.93,.086,.942});
    m.box(Alloy,c+V{0.,k*.253,.821},{.846,.035,.87});
    for(int j:{-1,1}){
        V a=c+V{j*.576,.247*k,.77};
        m.tube(DeckLamp,a-V{0,0,.192},a+V{0.,0.,.192},.043,11);
        m.tube(Bronze,a-V{0,0,.236},a-V{0,0,.189},.052,11);
    }
}
}
void bedrooms(Model& m,Plan p,Seating* seats,bool separate){
    const int k=p.roomSide();
    double start=p.suiteStart(0),end=p.suiteEnd(p.suites()-1);
    double wall=p.deluxe()?10.391:end;
    V corridor{-.5*(wall+start),-1.19*k,floor+.018};
    m.box(PlumWeave,corridor,{wall-start,.618,.032});
    for(int j=0;j<p.suites();j++){
        const double a=p.suiteStart(j),b=p.suiteEnd(j);
        divider(m,a,-k);
        if(!p.deluxe() || j==0){
            const double enter=p.bathFirst(j)?b-1.256:a+1.256;
            V c{-enter,-.812*k,2.229};
            if(p.car==3){
                // Show the accessible twin from the corridor with the
                // sliding panels gathered on either side of the opening.
                const double near=p.bed(0)-1.251,far=p.bed(0)+1.251;
                for(auto [u,v]:{std::pair{a,near},std::pair{far,b}})
                    m.box(CherryWood,{-(u+v)*.5,.807,2.363},{v-u,.083,2.36});
                m.box(CamphorWood,{-p.bed(0),.807,3.309},{far-near,.105,.367});
                for(double x:{near,far})m.box(Bronze,{-x,.807,2.185},{.041,.131,1.978});
            }else m.box(CherryWood,{-(a+b)*.5,-.807*k,2.363},{b-a,.083,2.36});
            m.box(CamphorWood,c,{1.013,.141,2.091});
            m.box(CherryWood,c,{.916,.162,2.028});
            m.box(Bronze,c+V{.329,-.097*k,-.157},{.043,.091,.326});
            for(int n:{-1,1}){
                m.box(CamphorWood,c+V{n*.386,-.088*k,.021},{.034,.024,1.763});
                m.box(CamphorWood,c+V{0.,-.088*k,.862*n+.021},{.772,.024,.038});
                m.box(CamphorWood,c+V{n*.479,-.078*k,1.114},{.049,.081,.185});
                m.box(Stripe,c+V{0.,-.089*k,.112*n+.429},{.736,.026,.01});
            }
            std::string number=std::to_string(100*p.car+(p.deluxe()?2-j:j+1+p.locker()));
            numberPlate(m,c+V{0.,-.083*k,.45},{0.,-double(k),0.},{double(k),0.,0.},number,.08,Stripe,CherryWood);
        }
        double partition=p.partition(j);
        divider(m,partition,-k);
        wash(m,partition+(p.bathFirst(j)?-.752:.752),k);
        cabin(m,p,j,seats,separate);
    }
    if(!p.deluxe())divider(m,end,-k);
    for(double d=start+.551;d<wall-.1;d+=2.373){
        V centre{-d,k*-1.059,ceiling-.031};
        m.tube(Bronze,centre,centre-V{0.,0.,.036},.105,10);
        m.tube(DeckLamp,centre-V{0.,0.,.035},centre-V{0.,0.,.082},.089,10);
    }
    if(p.locker()){
        m.box(CherryWood,{-4.078,k*.386,1.741},{4.063,2.204,1.046});
        for(int j=0;j<4;j++){
            m.box(CamphorWood,{-2.646-j*.927,k*.371,2.298},{.895,2.123,.042});
            ceramic(m,{-2.603-j*.927,k*.381,2.327},.091,Enamel);
        }
    }
}
}
