#include "Gunma.h"
#include "Janney.h"
#include "Bogie.h"
#include "NumberPlate.h"

namespace rail {
namespace {
constexpr double lintel=3.191, bottom=1.034, sill=1.974, header=3.051, waist=1.814;
constexpr double seal=.036, recess=.057;
constexpr V up{0,0,1};

// Panel centre on the outside skin. Positive depth is outboard.
// The aperture has a radiused pressing, a gasket and a real opening
// through the coach lining. The same pressing fits either handed side.
struct Face {
    V center,normal;
    V p(double x,double z,double out=0.)const{
        return center+up.cross(normal)*x+up*z+normal*out;
    }
    void strip(Model& m,Surface surface,double a,double b,double lo,double hi,double out=0.)const{
        if(b-a>.0001 && hi-lo>.0001)m.quad(surface,p(a,lo,out),p(b,lo,out),p(b,hi,out),p(a,hi,out));
    }
    void opening(Model& m,double w,double h,double corner,double edge,Surface trim,
                 Surface skin=Body,Surface liner=Linen,double depth=recess)const{
        // Join the straight parts of the reveal to four quarter circles.
        // Split the small patches between the rounded corners and the
        // surrounding rectangular sheet. No glass behind these patches.
        auto section=[&](V a,V b,V u,V v){
            m.quad(trim,a,b,v+normal*.014,u+normal*.014);
            m.quad(Seal,u+normal*.014,v+normal*.014,v-normal*depth,u-normal*depth);
            m.quad(trim,a-normal*depth,b-normal*depth,v-normal*depth,u-normal*depth);
        };
        V prev{},last{};
        for(int i=0;i<=4;i++){
            const int k=i%4;
            const double dx=k==0 || k==3?1.:-1.,dz=k<2?1.:-1.;
            const V outer=p((w-corner)*dx,(h-corner)*dz);
            const V point=p(w*dx,h*dz);
            for(int j=0;j<=5;j++){
                double a=(k+j*.2)*pi*.5;
                V delta=up.cross(normal)*std::cos(a)+up*std::sin(a);
                V r=outer+delta*corner,t=outer+delta*(corner-edge);
                if(j){
                    m.triangle(skin,point,r,prev);
                    m.triangle(liner,point-normal*depth,prev-normal*depth,r-normal*depth);
                }
                if(i || j)section(prev,r,last,t);
                if(i==4)return;
                prev=r;last=t;
            }
        }
    }
    void plain(Model& m,double w,double h,double r,Surface liner=Linen,double depth=recess,
               Surface skin=Body)const{
        const double rim=std::min(.031,r*.48);
        opening(m,w,h,r,rim,Seal,skin,liner,depth);
        strip(m,Glazing,-w+rim,w-rim,-h+rim,h-rim,-depth*.51);
    }
};
Face wall(double d,double k,double z,double w){return {{-d,k*w,z},{0,k,0}};}

// The horizontal sash is behind the fixed pane. It can lift in its
// channel without drawing the lower glass through the upper glass.
void window(Model& m,Model* sash,double d,double k,double w){
    const double h=(header-sill)*.5,mid=(sill+header)*.5;
    const auto a=wall(d,k,mid,w);
    a.opening(m,.608,h,.051,seal,Silver);
    a.strip(m,Glazing,-.572,.572,-.006,h-seal,-.009);
    m.box(Alloy,a.p(0,.015,-.006),{1.153,.025,.031});
    for(double s:{-1.,1.}){
        m.box(Iron,a.p(.562*s,0.,-.018),{.011,.022,2*h-.059});
        m.box(Silver,a.p(.553*s,0.,-.031),{.009,.028,2*h-.064});
        V hook=a.p(s*.686,h-.124,-.071);
        m.tube(Alloy,hook,hook+a.normal*(-.051),.011,6);
        m.tube(Silver,hook-a.normal*.051,hook-a.normal*.052+up*.042,.01,6);
    }
    Model& lower=sash?*sash:m;
    a.strip(lower,Glazing,-.551,.551,-h+seal,-.004,-.038);
    for(double x:{-.546,.546})lower.box(Alloy,a.p(x,-h*.465,-.044),{.017,.024,h-.042});
    for(double z:{-h+.048,-.002})lower.box(Silver,a.p(0.,z,-.044),{1.11,.033,.027});
    for(double x:{-.498,.498}){
        lower.box(Iron,a.p(x,-h+.071,-.064),{.074,.029,.043});
        lower.box(Silver,a.p(x,-h+.087,-.089),{.061,.052,.016});
    }
}

void fold(Model& m,double d,double w,int k,double hinge){
    const double edge=TakasakiPlan::leaf*.5-.006;
    const double z=2.533,r=.14,h=.469;
    const auto panel=wall(d,k,z,w-recess+.024);
    const double dep=.046;
    for(double t:{0.,-dep}){
        const Surface finish=t==0.?Body:Linen;
        panel.strip(m,finish,-edge,edge,bottom-z,-h,t);
        panel.strip(m,finish,-edge,edge,h,lintel-z,t);
        panel.strip(m,finish,-edge,-r,-h,h,t);
        panel.strip(m,finish,r,edge,-h,h,t);
    }
    panel.plain(m,r,h,.118,Linen,dep);
    for(double x:{-edge,edge})
        m.box(Seal,panel.p(x,2.111-z,-dep*.5),{.012,dep+.004,lintel-bottom});
    m.box(Alloy,panel.p(0,bottom+.019-z,-dep*.5),{edge*1.96,dep,.034});
    V grab=panel.p(k*hinge*.108,-.57,.014);
    m.box(Seal,grab,{.049,.022,.118});
    m.tube(Silver,grab-up*.046+panel.normal*.009,grab+up*.046+panel.normal*.009,.011,8);
}

void gate(Model& m,FoldingDoors* folds,const TakasakiPlan& plan,double w,int k,int i){
    const double d=plan.gate(i),r=plan.leaf;
    const double hand=i?-1.:1.;
    for(int j=0;j<2;j++){
        const double shift=(j?.5:-.5)*hand*r;
        Model& part=k>0 && folds?(*folds)[i*2+j]:m;
        fold(part,d+shift,w,k,hand*(j?-1.:1.));
        for(double z:{1.36,2.015,2.973}){
            V pivot{-d+hand*(j?0:r),k*(w-recess),z};
            part.tube(Iron,pivot-up*.048,pivot+up*.048,.014,8);
        }
    }
    for(double x:{d-r-.012,d+r+.012}){
        m.box(Seal,{-x,k*(w-.041),2.111},{.024,.078,lintel-bottom});
        m.tube(Iron,{-x,k*(w+.025),2.242},{-x,k*(w+.025),2.996},.017,9);
        for(double z:{2.248,2.99})m.tube(Alloy,{-x,k*(w-.009),z},{-x,k*(w+.025),z},.018,8);
    }
    m.box(Iron,{-d,k*(w-.037),lintel},{r*2,.078,.023});
    m.box(Body,{-d,k*(w-.032),3.267},{r*2,.064,.133});
    m.box(Seal,{-d,k*(w-.176),1.134},{r*2,.257,.211});
    for(int j=0;j<2;j++){
        V edge{-d,k*(w-.099-.104*j),1.017+.105*j};
        m.box(Alloy,edge,{r*2,.245,.031});
        for(int t=0;t<4;t++)
            m.box(Iron,edge+V{0,k*(.066-.025*t),.018},{r*2,.009,.007});
    }
}

constexpr double eave=3.3335,corner=.144;
void side(Model& m,const Spec& s,const TakasakiPlan& plan,int k,FoldingDoors* parts,Model* sash){
    const double w=s.halfWidth(),length=plan.length;
    // The two cream stripes follow the tumblehome. Break them at the
    // inset blue doors, including the door beside the guard's window.
    auto skin=[&](double a,double b,double low,double high,Surface mat=Body,double y=0.){
        if(b-a<.0001 || high-low<.0001)return;
        auto face=wall(.5*(a+b),k,0.,w+y);
        face.strip(m,mat,-(b-a)*.5,(b-a)*.5,low,high);
        face.strip(m,Linen,-(b-a)*.5,(b-a)*.5,low,high,-recess-y);
    };
    auto skirt=[&](double a,double b){
        if(b<=a)return;
        const double da=k>0?a:b,db=k>0?b:a;
        auto p=[&](double d,double height,double inset){return V{-d,k*(w-inset),height};};
        auto roll=[&](Surface mat,double low,double high,double ta,double tb){
            m.quad(mat,p(da,low,ta),p(db,low,ta),p(db,high,tb),p(da,high,tb));
        };
        roll(Iron,.988,1.029,.132,.08);
        roll(Body,1.029,1.111,.08,.065);
        roll(Shell,1.111,1.171,.065,.054);
        roll(Body,1.171,1.587,.054,0);
        roll(Body,1.587,waist-.04,0,0);
        roll(Shell,waist-.04,waist+.04,0,0);
        roll(Body,waist+.04,sill,0,0);
        m.box(Linen,{-(a+b)*.5,k*(w-.104),1.612},{b-a,.077,.724});
        m.box(Alloy,{-(a+b)*.5,k*(w-.117),1.331},{b-a,.063,.137});
        m.box(Alloy,{-(a+b)*.5,k*(w-.096),sill-.048},{b-a,.069,.028});
        skin(a,b,header,eave);
    };
    auto end=[&](int i,double a,double b){
        skirt(a,b);
        const bool wash=plan.reverse==(i==0);
        if(!wash && !plan.generator){
            skin(a,b,sill,header);
            return;
        }
        double d=(a+b)*.5,r=wash?.307:.349,h=wash?.126:.431;
        const double z=wash?2.668:2.518;
        skin(a,d-r,sill,header);
        skin(d+r,b,sill,header);
        skin(d-r,d+r,sill,z-h);
        skin(d-r,d+r,z+h,header);
        auto face=wall(d,k,z,w);
        face.plain(m,r,h,.085);
        if(wash){
            m.box(Alloy,face.p(0,0,-.011),{.019,.023,.229});
            m.box(CabMist,face.p(0,0,-.071),{r*1.98,.014,h*2});
            V box=face.p(0,.331,.012);
            m.box(Iron,box,{.647,.031,.201});
            m.box(Plaster,box+face.normal*.016,{.606,.011,.147});
            numberPlate(m,box+face.normal*.018,face.normal,{-double(k),0,0},"SL GUNMA",.063,Blue,Plaster,false);
        }
    };
    double a=plan.gate(0)+plan.leaf,b=plan.gate(1)-plan.leaf;
    end(0,corner,a-2*plan.leaf);
    end(1,b+2*plan.leaf,length-corner);
    for(int j:{0,1})gate(m,parts,plan,w,k,j);
    skirt(a,b);
    for(int i=0;i<plan.bays;i++){
        const double d=plan.window(i);
        skin(a,d-.608,sill,header);
        window(m,sash,d,k,w);
        a=d+.608;
    }
    skin(a,b,sill,header);
    if(plan.generator){
        const auto intake=wall(plan.window(plan.reverse?6:3),k,1.533,w);
        m.box(Iron,intake.center,{.739,.025,.264});
        for(int i=0;i<7;i++)m.box(Blue,intake.p(0,-.108+i*.036,.024),{.724,.018,.022});
        m.box(Alloy,intake.p(0,0,.033),{.016,.021,.251});
    }
}

void cornerSkin(Model& m,V end,double k,double w){
    // Run both cream stripes continuously around each corner. The
    // waist has a constant section. The lower radius tightens into
    // the sill until the blue skin meets the bottom of the solebar.
    const double sign=end.x==0.?1.:-1.;
    auto point=[&](double a,double h,double inset){
        double r=corner-inset;
        V p{end.x+sign*corner*(std::cos(a)-1.),k*(w+r*std::sin(a)),h};
        V radial{sign*r*std::cos(a),k*corner*std::sin(a),0.};
        return std::pair{p,radial.unit()};
    };
    auto band=[&](Surface finish,double a,double b,double low=0.,double high=0.){
        for(int i=0;i<8;i++){
            double t=i*pi/16.,u=(i+1)*pi/16.;
            if(k*sign<0.)std::swap(t,u);
            auto [p,np]=point(t,a,low);
            auto [q,nq]=point(u,a,low);
            auto [r,nr]=point(u,b,high);
            auto [v,nv]=point(t,b,high);
            m.smooth(finish,p,q,r,v,np,nq,nr,nv);
        }
    };
    band(Iron,.988,1.029,.132,.08);
    band(Body,1.029,1.111,.08,.065);
    band(Shell,1.111,1.171,.065,.054);
    band(Body,1.171,1.587,.054,0.);
    band(Body,1.587,waist-.04);
    band(Shell,waist-.04,waist+.04);
    band(Body,waist+.04,eave);
}

void vestibule(Model& m,const Spec& s,const TakasakiPlan& plan,int direction){
    const double length=plan.length,w=s.halfWidth()-corner;
    const bool front=direction==1,guard=plan.generator && (front!=plan.reverse);
    const double x=front?0.:-length;
    const V n{double(direction),0,0};
    auto end=[&](double y,double z,double out=0.){return V{x+out*direction,y,z};};
    for(int k:{-1,1}){
        cornerSkin(m,{x,0,0},k,w);
        double y=k*(.51+w)*.5;
        const double wide=w-.51,half=wide*.5;
        auto span=[&](double z1,double z2,Surface mat=Body){
            m.box(mat,end(y,(z1+z2)*.5,-.035),{.069,wide,z2-z1});
        };
        span(.988,1.029,Iron);span(1.029,1.111);span(1.111,1.171,Shell);
        span(1.171,waist-.04);span(waist-.04,waist+.04,Shell);
        if(guard){
            span(waist+.04,2.106);span(2.995,eave);
            const double trim=half-.268;
            for(int j:{-1,1})
                m.box(Body,end(y+j*(.268+trim*.5),2.5505,-.029),{.058,trim,.889});
            Face{end(y,2.5505),n}.plain(m,.268,.4445,.078);
            const V light=end(y,1.492);
            m.tube(Iron,light-n*.008,light+n*.073,.112,24);
            m.tube(Silver,light+n*.073,light+n*.081,.102,24);
            m.tube(Seal,light+n*.081,light+n*.088,.094,24);
            m.tube(front?Carmine:RedLight,light+n*.087,light+n*.102,.072,24);
            if(!front)m.lamps.push_back({light+n*.102,.072,n});
            // Lifting sockets for the end discs below the lamp.
            m.box(Iron,end(y,1.279,.021),{.049,.132,.116});
            m.tube(Alloy,end(y,1.245,.046),end(y,1.311,.046),.037,8);
            if(k*direction<0){
                m.tube(Silver,end(k*.316,2.024,.056),end(k*.316,2.237,.056),.014,8);
                for(double z:{2.024,2.237})m.tube(Iron,end(k*.316,z),end(k*.316,z,.056),.023,8);
                m.tube(Alloy,end(k*.322,2.113,.083),end(k*.183,2.113,.083),.019,9);
            }else for(double z:{1.336,2.398,3.074})
                m.box(Alloy,end(k*.412,z,.026),{.045,.133,.051});
            // Canvas hood and straps over the folded gangway.
            for(int j=0;j<8;j++){
                auto hood=[&](int i,double out){
                    double t=i/8.;
                    return end(k*t*.511,3.534-.161*t*t-.038*std::sin(t*2*pi)-.331*out,out);
                };
                m.quad(Seal,hood(j,.0),hood(j+1,.0),hood(j+1,.218),hood(j,.218));
                m.beam(Iron,hood(j,.218),hood(j+1,.218),.017,.035);
                if(!(j%3))m.beam(Iron,hood(j,0.),hood(j,.218),.019,.021);
            }
            m.box(Alloy,end(.509*k,2.284,.189),{.041,.039,2.017});
            for(double z:{1.32,1.64,3.012,3.244})
                m.box(Iron,end(k*.509,z,.21),{.012,.061,.056});
            for(double t:{.137,.287}){
                const double vy=k*(.768+t);
                V plug=end(vy,.883,.086);
                m.tube(Iron,plug-n*.107,plug+n*.026,.067,12);
                m.tube(Alloy,plug+n*.026,plug+n*.055,.053,12);
                m.tube(Seal,plug+n*.053,plug+n*.095,.042,12);
                auto cable=[&](double a){
                    return plug+V{direction*(.095-.24*(1.-std::cos(a))),
                                  k*.134*std::sin(a*.5),-(.604-t)*std::sin(a)};
                };
                for(int i=0;i<12;i++)m.tube(Rubber,cable(pi*i/12.),cable(pi*(i+1)/12.),.024,6);
            }
        }else span(waist+.04,eave);
        m.box(Seal,end(k*.494,2.22,.041),{.178,.059,2.228});
        m.box(Iron,end(k*.523,2.223,.117),{.072,.044,2.25});
        // Tucked folds facing the locomotive and on the free tail.
        for(int j=0;j<(guard?2:5);j++){
            const double out=.102+j*.042;
            m.box(Rubber,end(k*.538,2.241,out),{.033,.077,2.24});
            m.box(Iron,end(k*.272,3.353,out),{.038,.552,.064});
        }
        m.box(Body,end(k*.399,2.568,-.049),{.068,.173,.886});
        V hose=end(k*.712,.952,.047);
        m.box(Iron,hose,{.172,.448,.184});
        m.tube(Alloy,hose,hose+n*.133,.072,12);
        V elbow=hose+n*.174-up*.432;
        m.tube(Rubber,hose+n*.133,elbow,.04,9);
        m.tube(Rubber,elbow,elbow-n*.121-up*.121,.04,9);
        m.tube(Iron,elbow-n*.121-up*.121,elbow-n*.192-up*.146,.054,9);
    }
    m.box(Body,end(0,1.564,-.045),{.082,.968,1.122});
    m.box(Body,end(0,3.187,-.045),{.082,.968,.352});
    Face{end(0,2.568,-.012),n}.plain(m,.314,.443,.096,Linen,.067);
    m.box(Seal,end(0,3.366,.079),{.162,1.04,.11});
    m.box(Alloy,end(0,1.231,.112),{.264,1.037,.047});
    knuckle(m,x+direction*s.gap()*.5,direction,guard);
    if(guard && !front)m.tube(Iron,end(.2,1.007,.087),end(1.219,1.007,.087),.021,8);
    // Opposed interior sliding doors separate the saloon and deck.
    const double d=front?plan.near:plan.far;
    const V p{-d,0,2.526};
    for(int k:{-1,1}){
        m.box(Linen,p+V{0,.891*k,-.265},{.064,1.054,2.05});
        m.box(Alloy,p+V{0,.39*k,-.255},{.096,.029,2.067});
        m.box(Seal,p+V{0,.337*k,-.332},{.058,.059,.332});
        m.box(Iron,p+V{0,.836*k,.671},{.076,.723,.136});
    }
    m.box(Linen,p+V{0,0,-.863},{.05,.747,.849});
    m.box(Linen,p+V{0,0,.744},{.052,.747,.612});
    Face{p+n*.028,n}.plain(m,.366,.441,.126,Linen,.056,Linen);
}

void bay(Model& m,double d,int side,Seating* seats,bool renovated){
    // A shared seat pan and two fabric pads on each face of the
    // partition. The narrow metal handle stays on the aisle side.
    const double x=-d,y=.872*side;
    for(int look:{1,-1}){
        auto p=[&](double a,double b,double z){
            return V{x+(a-TakasakiPlan::pitch*.5)*look,y+b*side,z};
        };
        m.box(Iron,p(.316,0,1.439),{.369,.763,.356});
        m.box(CabMist,p(.326,0,1.511),{.442,.889,.203});
        for(int j=0;j<7;j++)m.box(Console,p(.547,-.361+j*.12,1.503),{.011,.093,.025});
        // The first and last backs have a wall behind them.
        m.box(Shell,p(.058,0,2.072),{.063,.938,.951});
        const auto textile=renovated?PlumWeave:Fabric;
        upholster(m,textile,p(.334,0,1.658),{.244,.466,.072},{.061,.036,.049},false);
        upholster(m,textile,p(.131,0,2.088),{.057,.438,.43},{.037,.021,.028},false);
        if(renovated){
            m.box(Timber,p(.085,0,2.542),{.074,.957,.032});
            for(double h:{1.839,2.191,2.445})
                m.tube(Fabric,p(.187,-.421,h),p(.187,.421,h),.004,6);
        }
        for(double t:{-.478,.478}){
            m.beam(Alloy,p(.092,t,1.804),p(.359,t,1.915),.025,.025);
            upholster(m,Shell,p(.297,t,1.946),{.222,.036,.029},{.032,.019,.017},false);
        }
        auto hoop=[&](double a,double z){return p(a,-.506,z);};
        V a=hoop(.073,2.187),b=hoop(.192,2.216);
        V c=hoop(.192,2.457),e=hoop(.073,2.483);
        m.tube(Alloy,a,b,.015,8);m.tube(Silver,b,c,.017,8);m.tube(Silver,c,e,.015,8);
        for(double z:{2.187,2.483})m.tube(Iron,p(.073,-.451,z),hoop(.073,z),.021,8);
        if(seats)for(double dy:{-.236,.236})seats->push_back({p(.321,dy,1.73),look>0?0.:pi});
    }
    // Trapezoidal shelf, bright edging, wall bracket.
    auto table=[&](int k,double a,double b,double z=1.962){return V{x+k*a,side*b,z};};
    V a=table(-1,.249,1.327),b=table(1,.249,1.327);
    V c=table(1,.136,1.073),e=table(-1,.136,1.073);
    m.quad(Shell,a,b,c,e);
    for(auto pair:{std::pair{a,e},std::pair{b,c},std::pair{c,e}})
        m.beam(Alloy,pair.first-up*.012,pair.second-up*.012,.011,.024);
    m.box(Iron,{x,side*1.291,1.901},{.181,.083,.085});
}

// The Mitsumine-bound train has its sales counter in the first two
// bays of car 4. The shorter cupboard opposite replaces just one bay.
void souvenirCounter(Model& m,const TakasakiPlan& plan,int k){
    const bool sale=k>0;
    const double length=(sale?2.:1.)*plan.pitch-.061;
    V center{-plan.near-.5*length,k*.907,1.272};
    auto point=[&](double x,double y,double z){return center+V{x,k*y,z};};
    m.box(CamphorWood,point(0,.037,.326),{length,.792,.666});
    m.box(CherryWood,point(0,-.358,.372),{length-.069,.041,.583});
    for(double x=-length*.5+.086;x<length*.5;x+=.128)
        m.box(Timber,point(x,-.383,.368),{.098,.013,.523});
    m.box(Bronze,point(0,-.384,.093),{length,.024,.032});
    m.box(Oak,point(0,0,.695),{length,.927,.077});
    m.box(Stripe,point(0,-.463,.698),{length,.009,.018});
    if(!sale){
        for(double x:{-.37,.37}){
            m.box(Carpet,point(x,.017,.91),{.631,.593,.349});
            m.box(Timber,point(x,.017,1.097),{.647,.613,.065});
            for(double d:{-.184,.184})m.box(Rubber,point(x+d,.017,.944),{.046,.618,.402});
        }
        return;
    }
    // Glass lid and brass-edged display case for souvenir tins.
    const V glass=point(.524,-.148,.744);
    m.box(Iron,glass,{1.774,.559,.043});
    m.box(Glazing,glass+V{0,0,.286},{1.763,.544,.011});
    for(double side:{-1.,1.}){
        m.box(Glazing,glass+V{0,side*.271,.148},{1.762,.008,.281});
        m.box(Bronze,glass+V{0,side*.269,.287},{1.779,.022,.03});
        m.box(Glazing,glass+V{side*.872,0,.148},{.01,.531,.281});
        for(double end:{-.875,.875})
            m.box(Bronze,glass+V{end,side*.269,.149},{.025,.025,.295});
    }
    for(int j=0;j<8;j++)for(int row:{-1,1}){
        auto v=glass+V{(j-3.5)*.21,row*.125,.022};
        m.tube(j%3==0?Body:j%3==1?CabBlue:RiverWeave,v,v+up*.102,.087,12);
        m.tube(Stripe,v+up*.102,v+up*.116,.09,12);
        m.tube(Linen,v+up*.116,v+up*.12,.073,12);
    }
    m.box(Iron,point(-1.072,.042,.813),{.504,.424,.148});
    m.beam(Console,point(-1.072,-.093,.869),point(-1.072,.02,1.085),.446,.063);
    m.box(Display,point(-1.072,-.087,.935),{.351,.041,.051});
}
void interior(Model& m,const Spec& s,const TakasakiPlan& plan,int car,Seating* seats){
    const double length=plan.length;
    m.box(Iron,{-length/2.,0,1.085},{length-.048,2.409,.216});
    m.box(Carpet,{-length/2.,0,1.208},{length-.084,2.434,.109});
    const double span=plan.far-plan.near,x=-(plan.far+plan.near)*.5;
    m.box(Linen,{-length/2.,0,3.516},{length-.113,1.808,.085});
    for(int k:{-1,1}){
        const bool service=s.paleo() && car==4;
        if(service)souvenirCounter(m,plan,k);
        for(int j=service?(k>0?2:1):0;j<plan.bays;j++)bay(m,plan.window(j),k,seats,s.paleo());
        for(int j=0;j<8;j++){
            const double y=k*(.934+j*.058);
            m.tube(j?Alloy:Silver,{-plan.near,y,3.072},{-plan.far,y,3.072},j?.011:.022,7);
        }
        for(int j=0;j<=plan.bays;j++){
            const double d=-plan.near-j*plan.pitch;
            m.beam(Alloy,{d,k*.947,3.046},{d,k*1.408,3.046},.048,.041);
            m.beam(Silver,{d,k*1.023,3.053},{d,k*1.338,3.261},.043,.032);
        }
        for(int j=0;j<6;j++){
            double d=x+span*(j-2.5)/6.;
            m.box(Plaster,{d,k*.644,3.43},{span/6.-.064,.173,.091});
            m.box(Light,{d,k*.644,3.382},{span/6.-.194,.091,.032});
            for(double y:{-.062,.062})m.box(Alloy,{d,k*.644+y,3.384},{span/6.-.131,.019,.025});
        }
        for(int i=0;i<8;i++){
            auto p=[&](int j,double d){
                const double a=j*pi/16.;
                return V{d,k*(.884+(.524*std::sin(a))),3.103+.373*std::cos(a)};
            };
            m.quad(Linen,p(i,0),p(i,-length),p(i+1,-length),p(i+1,0));
        }
        // Use separate compartments on either side of the clear deck.
        const bool guard=(plan.reverse && k<0)||(!plan.reverse && k>0);
        double d=guard?plan.gate(plan.reverse):plan.gate(!plan.reverse);
        if(guard && !plan.generator)continue;
        const double a=guard!=plan.reverse?1.:-1.;
        double edge=-d+a*.486;
        const double end=a>0.?-.06:-length+.06;
        m.box(Linen,{edge,.938*k,2.278},{.041,.923,2.046});
        m.box(Linen,{(edge+end)*.5,.479*k,2.278},{std::abs(end-edge),.038,2.046});
    }
    for(int j=0;j<6;j++){
        double d=x+span*(j-2.5)/6.;
        m.box(Alloy,{d,0,3.428},{.66,.597,.108});
        for(int i=-4;i<=4;i++)m.box(Iron,{d+i*.062,0,3.371},{.038,.523,.021});
    }
}

void cooling(Model& m,double d,bool mesh){
    const V c{-d,0,3.817};
    upholster(m,Iron,c-up*.134,{.754,.574,.058},{.079,.086,.021},false);
    upholster(m,Alloy,c,{.712,.539,.168},{.155,.141,.057},true);
    for(double k:{-1.,1.}){
        m.box(Seal,c+V{0,k*.537,0},{.863,.029,.218});
        for(int i=0;i<16;i++)
            m.box(Iron,c+V{-.411+i*.055,.554*k,0},{.023,.014,.213});
        for(int i=0;i<(mesh?7:2);i++)
            m.box(Alloy,c+V{0,k*.563,mesh?-.091+i*.03:-.072+i*.144},{.863,.012,.009});
    }
    const V fan=c+V{.087,0,.17};
    m.tube(Iron,fan-up*.011,fan+up*.007,.324,24);
    m.tube(Seal,fan+up*.007,fan+up*.012,.304,24);
    for(int j=-10;j<=10;j++){
        double y=.028*j,reach=std::sqrt(.09-y*y);
        m.box(Alloy,fan+V{0,y,.017},{2*reach,.011,.009});
    }
    for(int j=-1;j<=1;j++)m.box(Iron,fan+V{.188*j,0,.022},{.016,j?.452:.611,.011});
    m.box(Iron,c+V{-.426,0,.161},{.206,.549,.024});
    for(int j=0;j<5;j++)m.box(Alloy,c+V{-.502+j*.036,0,.179},{.019,.52,.012});
}

void roof(Model& m,const Spec& s,const TakasakiPlan& plan,int car){
    const double length=plan.length,w=s.halfWidth();
    // Rounded shoulders and shallow curved centre panel, with a blue
    // return end at both bulkheads and a continuous rain gutter.
    auto rim=[&](double a,double x){
        const double dy=std::sin(a);
        double t=std::clamp(1.+std::max(x,-length-x)/corner,0.,1.);
        return V{x,w*dy-corner*(1.-std::sqrt(1.-t*t))*std::pow(dy,9),eave+.397*std::cos(a)};
    };
    auto n=[&](double a){return V{0,.397*std::sin(a),w*std::cos(a)}.unit();};
    for(int j=-18;j<18;j++){
        double a=j*pi/36,b=(j+1)*pi/36;
        const double x[]={0.,-.006,-.031,-.071,-corner,-.254,-length+.254,
                          -length+corner,-length+.071,-length+.031,-length+.006,-length};
        for(int i=0;i<11;i++){
            const double z=x[i],t=x[i+1];
            Surface mat=(i!=5 || j<-16 || j>=16)?Body:Alloy;
            m.smooth(mat,rim(a,z),rim(b,z),rim(b,t),rim(a,t),n(a),n(b),n(b),n(a));
        }
        for(double x:{0.,-length})m.triangle(Body,rim(a,x),rim(b,x),{x,0,eave});
    }
    for(double k:{-1.,1.}){
        m.tube(Alloy,{-.171,k*w,3.381},{-length+.171,k*w,3.381},.019,7);
        for(double z:{.161,length-.161})
            m.tube(Blue,{-z,k*(w-.004),3.38},{-z,k*(w-.026),1.326},.013,7);
    }
    const int nUnits=plan.generator?5:6;
    double a=plan.near+.63,b=plan.far-.63;
    for(int i=0;i<nUnits;i++){
        double d=std::lerp(a,b,i/double(nUnits-1));
        cooling(m,d,(car==2 || car==3) && (i==1 || i==4));
        if(i==nUnits-1)continue;
        double mid=d+.5*(b-a)/(nUnits-1.);
        m.box(Seal,{-mid,0,3.772},{.479,.572,.11});
        upholster(m,Alloy,{-mid,0,3.848},{.292,.31,.071},{.071,.047,.046},false);
    }
    if(plan.generator){
        const double x=plan.reverse?-length+1.533:-1.533;
        m.box(Iron,{x,0,3.773},{.655,.596,.092});
        m.tube(Seal,{x,0,3.814},{x,0,3.948},.129,20);
        m.tube(Iron,{x,0,3.948},{x,0,3.966},.162,20);
    }
}

void runningGear(Model& m,Model& bogies,const Spec& s,const TakasakiPlan& plan,int car){
    const double length=plan.length;
    const Car role=car==s.cars-1?Car::Tail:Car::Coach;
    for(double cx:{-s.truckInset(car,false),-length+s.truckInset(car,true)})
        truckFrame(bogies,s,role,cx,bogiePitch(s,car)*.5);
    for(double k:{-1.,1.}){
        m.box(Seal,{-length*.5,.839*k,.936},{length-.314,.187,.143});
        m.tube(Iron,{-.099,k*1.044,.896},{-length+.099,k*1.044,.896},.026,7);
        if(plan.generator){
            // Generator cradle, intake and radiator on the brake car.
            V c{-length*.5,k*.719,.597};
            m.box(Iron,c,{4.426,.548,.541});
            for(int j=-1;j<=1;j++){
                V door=c+V{j*1.399,k*.283,0};
                m.box(Seal,door,{1.29,.032,.419});
                for(int i=0;i<11;i++)
                    m.box(Iron,door+V{0,k*.031,i*.037-.182},{1.286,.029,.018});
                m.box(Alloy,door+V{.537,k*.058,0},{.036,.021,.392});
            }
        }
        for(double x:{-6.385,-length+6.385}){
            V c{x,k*.779,.608};
            m.box(Seal,c,{1.907,.547,.547});
            m.box(Iron,c+V{0,k*.271,0},{1.821,.061,.48});
            for(int j=-1;j<=1;j++){
                V latch=c+V{j*.686,k*.313,.115};
                m.box(Alloy,latch,{.084,.041,.046});
                m.box(Rubber,latch-up*.037,{.05,.051,.113});
            }
        }
        if(!plan.generator){
            for(double x:{-8.926,-11.692}){
                V c{x,k*.813,.657},span{.863,0,0};
                m.tube(Iron,c-span,c+span,.212,16);
                for(double u:{-.71,.71})m.tube(Seal,c+V{u,0,0},c+V{u+.055,0,0},.221,16);
            }
        }
    }
}
} // namespace

Frame foldingPose(const Spec& s,int car,int part,double fraction){
    const auto plan=takasakiPlan(s,car);
    const int gate=part/2;
    const double leaf=s.lse()?(car==2?.484:.35):plan.leaf;
    const double center=s.lse()?entryCenter(s,roleOf(s,car),0,car):-plan.gate(gate);
    const double sign=(s.lse()?car>=5:gate!=0)?-1.:1.,t=std::clamp(fraction,0.,1.);
    // First leaf swings inboard. The following pin rides in a
    // straight guide, forcing precisely the opposite angular travel.
    const V pin{center+sign*leaf,s.halfWidth()-recess,0};
    const double angle=sign*1.442*t*t*(3.-2.*t);
    const double c=std::cos(angle),v=std::sin(angle);
    const V along{-sign*leaf,0,0};
    const V a{c,v,0},b{-v,c,0};
    Frame pose{{},a,b};
    V before=pin,after=pin;
    if(part%2){
        before=before+along;
        after=after+pose.point(along);
        pose.forward.y=-v;pose.left.x=v;
    }
    pose.origin=after-pose.point(before);
    return pose;
}

Model takasakiNumbers(const Spec& s,int car){
    Model m;
    const auto plan=takasakiPlan(s,car);
    constexpr const char* numbers[]={"","12-161","12-369","12-368","12-367","12-366","12-162"};
    constexpr const char* chichibu[]={"","12-102","12-112","12-111","12-101"};
    for(double k:{-1.,1.}){
        const V n{0,k,0},right{-k,0,0};
        const double w=s.halfWidth();
        numberPlate(m,{-plan.length*.5,k*(w-.011),1.468},n,right,s.paleo()?chichibu[car]:numbers[car],.087,Shell,Body,false);
        if(s.paleo()){
            numberPlate(m,{-.5*(plan.near+plan.far),k*(w+.003),3.201},n,right,
                        "PASSENGER CAR",.116,Stripe,Body,false);
            for(double side:{-1.,1.}){
                const double x=-.5*(plan.near+plan.far)+side*3.896;
                m.box(Stripe,{x,k*(w+.004),3.201},{5.23,.014,.014});
                m.box(Stripe,{x,k*(w+.004),1.772},{5.23,.014,.018});
            }
        }
        for(int i:{0,1}){
            V here{-plan.gate(i)+(i?1.:-1.)*(plan.leaf+.157),k*(w+.014),2.831};
            m.box(Shell,here,{.164,.014,.141});
            numberPlate(m,here+n*.006,n,right,std::to_string(car),.10,Blue,Shell,false);
            V inside{-(i?plan.far:plan.near)+(i?.041:-.041),.836*k,3.197};
            numberPlate(m,inside,{i?1.:-1.,0,0},{0,i?1.:-1.,0},k>0?(s.paleo()?"PALEO":"GUNMA"):std::to_string(car),
                        .078,Shell,Iron,false);
        }
    }
    return m;
}

Model takasakiCoach(const Spec& s,int car,Seating* places,Model* frame,FoldingDoors* doors,Model* sash){
    Model m;
    const auto plan=takasakiPlan(s,car);
    for(int k:{-1,1}){
        side(m,s,plan,k,doors,sash);
        vestibule(m,s,plan,k);
    }
    roof(m,s,plan,car);
    interior(m,s,plan,car,places);
    runningGear(m,frame?*frame:m,s,plan,car);
    return m;
}
}
