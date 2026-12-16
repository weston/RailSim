#include "Roof.h"
#include "Sonic.h"
#include "Azusa.h"
#include "J21Roof.h"
#include "Kokuden.h"
#include "SevenStars.h"
#include "Seto.h"
#include "Kansai.h"
#include "Odakyu.h"
#include "Vse.h"
#include "Lse.h"
#include "Shima.h"
#include "Hinotori.h"
#include "Skyliner.h"
#include "EastI.h"
#include "Laview.h"
#include "Spacia.h"
#include "Saphir.h"
#include "Shiki.h"
#include "Mizukaze.h"
#include "Kintetsu.h"
#include "PS208.h"

namespace rail {
namespace {
bool overhead(const Spec& s){
    return !s.locomotive() && !s.metro() && s.series!=Series::KiHa40 && s.series!=Series::Mizukaze;
}
}
bool collectorOn(const Spec& s,int i){
    if(!overhead(s) || i<0 || i>=s.cars)return false;
    // For two-car models the flat patch behind the leading cab is long
    // enough for the entire rig. Other trains use the intermediate roofs.
    if(s.cars==2)return i==0;
    // Type 22 at the Tokyo end carried its own PS200 diamond.
    if(s.maxSet())return s.e1()?i==5 || i==9:s.maxIndex(i)==3 || s.maxIndex(i)==5;
    if(s.k47())return i%2==1 && i!=5;
    if(firstHikari(s) || s.skyliner())return i%2==1;
    if(s.shiki())return i==1 || i==2 || i==7 || i==8;
    if(s.saphir())return i==2 || i==4 || i==6;
    if(s.sonic())return sonic::Plan{i}.collector();
    if(s.azusa())return i==1 || i==3 || i==6;
    if(s.seto() || s.narita() || s.spacia())return i==2 || i==4;
    if(s.eastI())return i==1 || i==3 || i==5;
    if(s.laview())return i==1 || i==3 || i==5;
    if(s.gse())return i==1 || i==3 || i==5;
    if(s.lse())return lse::collector(i);
    if(s.vse())return i==2 || i==7;
    if(s.shima())return shima::plan(i).motor();
    if(s.hinotori())return hino::plan(i).motor();
    if(s.kansai())return i==1 || i==4;
    if(ls01(s))return i==1 || i==4 || i==7;
    if(i==0 || i==s.cars-1)return false;
    if((s.bodySeries()==Series::E5 || s.series==Series::E956) && s.cars==10)return i==2 || i==6;
    if(yamabiko(s))return i==3 || i==5;
    if(s.mini())return i==1 || i==(s.l3() || s.series==Series::E3?3:5);
    if(s.j21())return i==5 || i==8 || i==11;
    if(s.kodama() || s.railStar())return i==1 || i==6;
    if(s.nozomi500())return i==4 || i==12;
    if(kagayakiSet(s))return i==2 || i==6;
    if(s.t101())return i==1 || i==4 || i==7;
    if(yamanote(s) || s.yate70() || s.yate25())return i==2 || i==5 || i==8;
    if(shonan(s))return i==2 || i==6 || i==8;
    if(chuo(s))return i==1 || i==6 || i==9;
    if(grandHikariSet(s))return i==3 || i==5 || i==11 || i==13;
    if(s.series==Series::Zero)return i%2==1;
    if(s.cars<=4)return i==1;
    const int inset=s.cars/4;
    return i==inset || i==s.cars-1-inset;
}

namespace {
// The track builder places the overhead line 5.30 m above the rail.
// Keep the carbon strips in contact with its underside on the straight.
constexpr double wire=5.288;
void shoe(Model& m,V centre,bool vintage){
    const double z=centre.z;
    const double span=vintage?.736:.792;
    for(double dx:{-.107,.107}){
        const double x=centre.x+dx;
        m.box(Alloy,{x,0,z-.046},{.066,2*span,.046});
        m.box(Seal,{x,0,z-.013},{.051,2*span,.026});
        for(int k:{-1,1}){
            // Curved horns keep the head's silhouette visible from either
            // side, including on the folded standby arm.
            auto horn=[&](int i){
                double a=i*.19;
                return V{x,k*(span+.407*std::sin(a)),z-.041-.28*(1.-std::cos(a))};
            };
            for(int i=0;i<6;i++)m.beam(i==0?Silver:Alloy,horn(i),horn(i+1),.035,.033);
        }
    }
    m.tube(Iron,centre+V{0,-.497,-.116},centre+V{0,.497,-.116},.029,9);
    for(int k:{-1,1}){
        V middle=centre+V{0,k*.42,-.084};
        m.box(Iron,middle,{.314,.077,.041});
        for(int t:{-1,1})m.box(Silver,middle+V{t*.11,0,.017},{.046,.081,.034});
    }
}

void bracket(Model& m,V base,double lift){
    m.box(Alloy,base,{.282,.318,.062});
    m.tube(Iron,base,base+V{0,0,lift},.064,9);
    for(int i=0;i<4;i++){
        V p=base+V{0,0,.05+(lift-.092)*i/3.};
        m.tube(Linen,p-V{0,0,.011},p+V{0,0,.012},.101,9);
    }
    m.box(Iron,base+V{0,0,lift},{.189,.153,.048});
    for(int k:{-1,1})m.box(Iron,base+V{k*.114,k*.123,.033},{.028,.027,.014});
}

void mounts(Model& m,V base,bool diamond){
    const double half=diamond?.778:.704;
    for(int k:{-1,1}){
        const double y=k*.549;
        V a=base+V{0,y,.274};
        for(int p:{-1,1}){
            bracket(m,base+V{p*half,y,0},.231);
            m.tube(Iron,a+V{p*.524,0,0},a+V{p*.524,-y,0},.038,9);
        }
        m.box(Iron,a,{2*half+.233,.122,.09});
        m.box(Silver,a+V{0,0,.047},{2*half+.248,.143,.014});
    }
    m.tube(Iron,base+V{-.429,0,.267},base+V{.458,0,.267},.105,14);
    m.tube(Alloy,base+V{-.383,0,.267},base+V{.356,0,.267},.112,16);
    for(int i=0;i<8;i++){
        V a=base+V{.14-.051*i,.261,.27};
        m.tube(Seal,a,a+V{.036,0,0},.062,9);
    }
    m.tube(Seal,base+V{-.52,.261,.271},base+V{.52,.261,.271},.032,9);
}

// Twin knuckles and a crossed brace between each pair of upper links.
// Shorter longitudinal reach leaves room for the four 0 Series coolers.
void diamondArm(Model& m,V base,bool express){
    const V crown{base.x,0,wire-.116};
    mounts(m,base,true);
    if(express){
        m.box(CabMist,base+V{0,0,.303},{1.341,.633,.213});
        m.box(Alloy,base+V{0,0,.416},{1.27,.592,.036});
    }
    const double low=base.z+.356;
    for(int p:{-1,1}){
        V spindle{base.x+.541*p,0,low};
        const V knuckle{base.x+p*(express?1.467:1.721),0,std::lerp(low,crown.z,.489)};
        m.tube(Iron,spindle-V{0,.592,0},spindle+V{0,.592,0},.059,10);
        m.tube(Iron,knuckle-V{0,.416,0},knuckle+V{0,.416,0},.022,8);
        for(int k:{-1,1}){
            V a=spindle+V{0,k*.48,0},b=knuckle+V{0,k*.37,0},c=crown+V{0,k*.306,0};
            m.beam(express?Alloy:Iron,a,b,.074,.078);
            m.tube(Alloy,b,c,.033,9);
            m.tube(Iron,a-V{p*.339,0,.04},b-V{p*.019,0,.054},.017,7);
            m.beam(Iron,b+V{p*.013,0,0},c-V{0,k*.612,0},.023,.023);
            m.tube(Iron,b-V{0,.061,0},b+V{0,.061,0},.057,12);
            m.tube(Silver,b+V{0,k*.061,0},b+V{0,k*.073,0},.034,10);
        }
    }
    shoe(m,{base.x,0,wire},true);
}

}

// The operating and standby arms share their lower and upper link lengths.
// As they fold, the contact head travels a few centimetres along the roof.
void singleArm(Model& m,V base,int facing,bool folded){
    mounts(m,base,false);
    const double d=facing;
    const double z=folded?base.z+.717:wire;
    const V pivot=base+V{-.51*d,0,.366};
    const double a=2.039,b=1.548;
    const double rise=(z-.116-pivot.z)/(a+b),reach=d*std::sqrt(1.-rise*rise);
    const V bend=pivot+V{a*reach,0,a*rise},end=bend+V{-b*reach,0,b*rise};
    m.tube(Iron,pivot-V{0,.62,0},pivot+V{0,.62,0},.066,14);
    m.tube(Alloy,pivot,bend,.079,12);
    m.tube(Iron,bend-V{0,.182,0},bend+V{0,.182,0},.092,14);
    m.tube(Iron,bend+V{0,.109,-.063},end+V{0,.091,-.047},.024,8);
    for(int k:{-1,1}){
        const V bearing=bend+V{0,k*.163,0},top=end+V{0,k*.416,0};
        m.tube(Alloy,bearing,top,.031,9);
        m.tube(Silver,bearing,bearing+V{0,k*.041,0},.048,12);
        m.tube(Iron,pivot+V{.331*d,k*.293,-.033},bearing-V{d*.025,0,.068},.022,8);
        m.beam(Iron,pivot+V{0,k*.394,0},pivot+V{.331*d,k*.293,-.033},.05,.063);
        m.tube(Iron,top,top-V{0,k*.046,0},.039,10);
    }
    m.tube(Iron,bend+(end-bend)*.38+V{0,-.264,0},bend+(end-bend)*.38+V{0,.264,0},.015,7);
    m.tube(Alloy,base+V{d*.487,-.264,.25},base+V{d*.487,-.264,.488},.099,12);
    m.tube(Iron,base+V{d*.487,-.264,.488},base+V{d*.487,-.264,.512},.106,12);
    shoe(m,{end.x,0,z},false);
}

namespace {
// WPS204 on the original 500. A telescoping oval mast rises through
// an open well. The side walls dip beside the post, exposing the
// zigzag ridges. Two narrow carbon strips meet the contact wire.
void wingCollector(Model& m,V base){
    const double cap=wire-base.z;
    constexpr double half=.786;
    auto shroud=[&](double a,double t,double recess=0.){
        auto pinch=[](double x,double p){return std::copysign(std::pow(std::abs(x),p),x);};
        double x=pinch(std::cos(a),.677),y=pinch(std::sin(a),.72);
        double u=std::clamp((std::abs(x)-.167)/.247,0.,1.);
        double height=.452+.202*u*u*(3.-2.*u);
        double reach=std::lerp(3.168,1.526,1.09*t-.09*t*t);
        double width=std::lerp(1.273,.843,t*t);
        return base+V{x*(reach-recess),y*(width-recess),std::lerp(-.079,height,t)};
    };
    constexpr int sections=72;
    auto normal=[&](double a,double v){
        return (shroud(a+.002,v)-shroud(a-.002,v)).cross(shroud(a,v+.004)-shroud(a,v-.004)).unit();
    };
    for(int j=0;j<sections;j++){
        const double a=j*2*pi/sections,b=(j+1)*2*pi/sections;
        for(int i=0;i<5;++i){
            const double u=i*.2,v=(i+1)*.2;
            m.smooth(Roof,shroud(a,u),shroud(b,u),shroud(b,v),shroud(a,v),
                     normal(a,u),normal(b,u),normal(b,v),normal(a,v));
        }
        m.quad(Silver,shroud(a,1.),shroud(b,1.),shroud(b,1.,.032),shroud(a,1.,.032));
        auto wall=[&](double angle){
            auto p=shroud(angle,1.,.032);
            return V{p.x,p.y,base.z+.056};
        };
        m.quad(Iron,wall(a),shroud(a,1.,.032),shroud(b,1.,.032),wall(b));
        m.triangle(Seal,base+V{0,0,.056},wall(a),wall(b));
        if(j%9==3)for(int i=0;i<4;i++)
            m.tube(Iron,shroud(a,i*.25),shroud(a,(i+1)*.25),.008,5);
    }
    V platform=base+V{0,0,.065};
    for(int k:{-1,1}){
        for(int t:{-1,1}){
            V foot=platform+V{k*.934,t*.404,0};
            bracket(m,foot,.315);
            m.beam(Alloy,foot+V{0,0,.322},platform+V{k*.529,t*.311,.111},.066,.064);
            m.tube(Silver,foot+V{0,0,.32},foot+V{0,0,.36},.056,9);
            m.tube(Iron,foot+V{0,0,.356},foot+V{-.248*k,0,.357},.009,6);
        }
        m.box(Alloy,platform+V{0,k*.273,.117},{1.427,.092,.112});
        m.tube(Iron,platform+V{k*.387,0,.081},platform+V{k*.773,0,.11},.049,10);
    }
    upholster(m,Stripe,platform+V{0,0,.177},{.681,.423,.154},{.216,.087,.103},false);
    auto ring=[&](double width,double depth,double low,double high,Surface material){
        for(int i=0;i<32;i++){
            auto sample=[&](int n){return V{width*std::cos(n*pi/16),depth*std::sin(n*pi/16),0};};
            auto p=sample(i),q=sample(i+1);
            auto side=[&](V v){return V{v.x/(width*width),v.y/(depth*depth),0}.unit();};
            auto bottom=base+V{0,0,low},top=base+V{0,0,high};
            m.smooth(material,bottom+p,bottom+q,top+q,top+p,side(p),side(q),side(q),side(p));
            m.triangle(Alloy,top,top+p,top+q);
        }
    };
    ring(.21,.129,.333,.647,Alloy);
    ring(.252,.156,.591,cap-.111,Zinc);
    ring(.266,.162,.584,.617,Iron);
    ring(.254,.164,cap-.132,cap-.089,Iron);
    for(double k:{-1.,1.}){
        for(double edge:{-1.,1.}){
            auto ridge=[&](int j){
                double x=edge*(j%2?.126:.071);
                double y=.156*std::sqrt(1.-x*x/(.252*.252));
                return base+V{x,k*y,std::lerp(.644,cap-.144,j/14.)};
            };
            for(int j=0;j<14;j++)m.tube(Silver,ridge(j),ridge(j+1),.009,6);
        }
        auto p=base+V{0,k*.112,cap-.089};
        m.beam(Iron,p,p+V{0,k*.137,.029},.105,.062);
        // Horns sweep down at the outer ends of the contact head.
        auto horn=[&](int j){
            double t=j/13.;
            return base+V{0,k*(half+.444*t),cap-.037-.348*t*t};
        };
        for(int j=0;j<13;++j)m.tube(Alloy,horn(j),horn(j+1),.023,8);
    }
    m.box(Iron,base+V{0,0,cap-.051},{.219,2.*half,.057});
    for(double dx:{-.076,.076}){
        m.box(Seal,base+V{dx,0,cap-.0115},{.054,2.*half,.023});
        m.tube(Alloy,base+V{1.37*dx,-half,cap-.053},base+V{1.37*dx,half,cap-.053},.021,10);
    }
}

// The contact head stays at wire height as the roof height changes.
// High-speed sets use a single articulated arm behind the wind shields.
void expressCollector(Model& m,const Spec& s,double roof){
    auto easeIn=[](double v){v=std::clamp(v,0.,1.);return v*v*(3.-2.*v);};
    const double upper=roof+.284,joint=std::lerp(upper,5.214,.51);
    m.box(Iron,{-13,0,roof+.052},{2.16,1.327,.169});
    for(int side:{-1,1}){
        for(double x:{-13.77,-12.31}){
            double y=side*.506;
            m.tube(Iron,{x,y,roof+.096},{x,y,upper+.069},.062,9);
            for(int k=0;k<4;k++){
                double z=roof+.153+k*.047;
                m.tube(Linen,{x,y,z},{x,y,z+.027},.106,10);
            }
        }
        m.box(Alloy,{-13,side*.506,upper+.068},{1.78,.105,.089});
        // Aerodynamic baffles shield the base from the slipstream.
        {
            double h=s.bodySeries()==Series::E5||s.series==Series::E6||s.series==Series::E956?.78:.447;
            auto top=[&](double t,double y,double v){
                double height=h*easeIn(t/.267)*easeIn((1.-t)/.246);
                return V{-15.52+t*6.77,side*(1.065+y-.091*v),roof-.044+(.144+height)*v};
            };
            for(int i=0;i<22;i++){
                double a=i/22.,b=(i+1)/22.;
                for(double dy:{-.118,0.})
                    m.quad(dy==0.?Body:Alloy,top(a,dy,0.),top(a,dy,1.),top(b,dy,1.),top(b,dy,0.));
                m.quad(Silver,top(a,-.118,1.),top(b,-.118,1.),top(b,0.,1.),top(a,0.,1.));
            }
            for(double t:{0.,1.})m.quad(Alloy,top(t,0.,0.),top(t,0.,1.),top(t,-.118,1.),top(t,-.118,0.));
        }
        m.tube(Alloy,{-13.74,side*.408,upper+.116},{-11.043,side*.109,joint},.048,9);
        m.tube(Iron,{-12.75,side*.399,upper+.141},{-11.117,side*.111,joint-.091},.024,8);
        m.tube(Iron,{-11.041,side*.098,joint},{-12.849,side*.277,5.09},.039,8);
        m.tube(Alloy,{-12.865,side*.28,5.092},{-12.865,side*.34,5.208},.025,9);
        m.box(Iron,{-12.879,side*.353,5.207},{.316,.071,.055});
        for(double dx:{-13.01,-12.752}){
            m.tube(Alloy,{dx,side*.793,5.223},{dx,side*1.019,5.138},.023,9);
            m.tube(Alloy,{dx,side*1.019,5.138},{dx,side*1.078,5.043},.018,8);
        }
    }
    m.tube(Iron,{-13.73,-.51,upper+.119},{-13.73,.51,upper+.119},.079,10);
    m.tube(Iron,{-11.048,-.18,joint},{-11.048,.18,joint},.083,12);
    m.tube(Iron,{-12.865,-.305,5.09},{-12.865,.305,5.09},.043,10);
    for(double dx:{-13.01,-12.752}){
        m.box(Iron,{dx,0,5.232},{.064,1.646,.044});
        m.box(Silver,{dx,0,5.266},{.049,1.652,.027});
        m.box(Seal,{dx,0,wire-.007},{.046,1.649,.014});
    }
}

void k47Roof(Model& m,const Spec& s,bool cab,double length,Model* arm){
    const double top=s.roof();
    // The coils sit below the roof. Only the low grilles and access
    // covers show above the 4 m crown.
    for(double x=length-9.33;x>=(cab?7.66:2.137);x-=3.764){
        m.box(Body,{-x,0,top+.013},{3.549,1.808,.151});
        for(double k:{-1.,1.}){
            m.box(Alloy,{-x+.81*k,0,top+.094},{1.463,1.421,.033});
            m.box(Iron,{-x+.81*k,0,top+.109},{1.227,1.181,.006});
            for(int j=-6;j<=6;j++)m.box(CabMist,{-x+.81*k+.089*j,0,top+.112},{.043,1.183,.006});
        }
    }
    if(cab){
        V fin{-6.263,0,top+.039};
        m.box(Alloy,fin,{.626,.181,.073});
        m.beam(Body,fin,fin+V{-.224,0,.361},.081,.266);
    }
    if(!arm)return;
    // Closed-front winter fairings around the high-tension gear.
    const V center{4.11-length,0,top};
    arm->box(CabMist,center+V{0,0,.036},{4.13,2.209,.085});
    for(int k:{-1,1}){
        auto edge=[&](double x,bool upper){
            return center+V{x,k*(upper?1.112:1.238),upper?.47:-.08};
        };
        arm->beam(Body,edge(0,false),edge(0,true),4.751,.081);
        arm->beam(Alloy,edge(-2.375,true),edge(2.375,true),.068,.034);
        for(int i=-3;i<=3;i++)arm->beam(Alloy,edge(i*.657,false),edge(i*.657,true),.05,.051);
    }
    for(int d:{-1,1}){
        double run=d>0?1.473:1.239;
        auto wall=[&](int i,int k){
            double t=i/8.;
            return center+V{d*(2.375+t*run),k*(1.112+.126*t*t),.47-.55*t*t};
        };
        for(int j=0;j<8;j++){
            arm->quad(Body,wall(j,-1),wall(j,1),wall(j+1,1),wall(j+1,-1));
            for(int k:{-1,1}){
                V a=wall(j,k),b=wall(j+1,k);
                arm->quad(Body,a,b,{b.x,k*1.238,top-.094},{a.x,k*1.238,top-.094});
            }
        }
        for(int k:{-1,1}){
            V base=center+V{d*.721,k*.568,.097};
            bracket(*arm,base,.189);
            arm->box(Iron,center+V{0,k*.568,.319},{1.906,.101,.071});
        }
        V pivot=center+V{d*.414,0,.362};
        arm->tube(Iron,pivot-V{0,.621,0},pivot+V{0,.621,0},.061,12);
    }
    auto parts=j21roof::links();
    auto pose=j21roof::pose(s,1.);
    Model scissors;
    for(size_t i=0;i<pose.size();i++)scissors.mount(parts[i],pose[i]);
    arm->mount(scissors,{{center.x+j21roof::position,0,0}});
}

void airUnit(Model& m,double x,double z,double len){
    m.box(Alloy,{x,0,z+.123},{len,1.63,.31});
    m.box(Zinc,{x,0,z+.282},{len-.085,1.57,.045});
    for(int side:{-1,1}){
        for(int i=0;i<12;i++)m.box(Iron,{x-len*.4+i*len*.073,side*.817,z+.163},{len*.04,.022,.14});
        double cx=x+side*len*.234;
        m.tube(Iron,{cx,0,z+.305},{cx,0,z+.318},.426,32);
        for(int k=-5;k<=5;k++)m.box(Silver,{cx+k*.07,0,z+.322},{.011,.76,.009});
    }
}



// Pressed commuter cooler with an arched casing. The fan wells, blades,
// mesh and side vents all follow the same transverse curvature.
void commuterCooler(Model& m,V center,const Spec& s){
    const bool paired=s.suburban(),old=s.series==Series::JNR103 || s.series==Series::JNR201;
    const double half=s.metro()?1.974:paired?2.377:2.163;
    const double width=.943,crown=old?.34:.362,fall=paired?.201:.227;
    const Surface lid=old?Alloy:Zinc;
    auto at=[&](double x,double y,double lift=0.){
        return center+V{x,y,crown+lift-fall*y*y/(width*width)};
    };
    auto normal=[&](double y){return V{0,2*y*fall/(width*width),1}.unit();};
    auto skin=[&](Surface mat,double x,double x2,double a,double b,double height){
        V v=normal(a),w=normal(b);
        m.smooth(mat,at(x,a,height),at(x2,a,height),at(x2,b,height),at(x,b,height),v,v,w,w);
    };
    m.box(Iron,center+V{0,0,.011},{2*half+.112,2*width+.039,.074});
    for(int i=0;i<20;i++){
        const double a=width*(i-10)*.1,b=width*(i-9)*.1;
        skin(lid,-half,half,a,b,0.);
        for(double x:{-half,half}){
            V start=center+V{x,a,.041},end=center+V{x,b,.041};
            if(x>0)m.quad(Alloy,start,end,at(x,b),at(x,a));
            else m.quad(Alloy,end,start,at(x,a),at(x,b));
            skin(Silver,x-.013,x+.013,a,b,.006);
        }
        for(int k:{-1,1}){
            double seam=paired?(k>0?.014:-half+.112):k*.42*half;
            skin(Iron,seam-.009,seam+.009,a,b,.005);
        }
    }
    auto vent=[&](double from,double to,int n,int side){
        const double dir=side;
        for(int band=0;band<4;band++){
            double a=dir*(.528+band*.09),b=a+dir*.084;
            if(a>b)std::swap(a,b);
            skin(Seal,from,to,a,b,.005);
            skin(Alloy,from,to,a,a+.012,.012);
        }
        for(int i=0;i<=n;i++){
            double x=std::lerp(from,to,double(i)/n),w=i%3?.008:.014;
            skin(Silver,x-w,x+w,.708*side-.18,.708*side+.18,.017);
        }
    };
    for(int side:{-1,1}){
        double y=side*width;
        m.box(Alloy,center+V{0,y,.083},{2*half,.039,.117});
        int n=paired?16:6;
        for(int i=0;i<n;i++){
            double x=half*((2.*i+1)/n-1.);
            if(paired){
                for(double z:{.065,.101})
                    m.box(Iron,center+V{x,y+side*.021,z},{half*1.42/n,.009,.016});
            }else m.box(Alloy,center+V{x,y,.091},{.127,.103,.118});
        }
        if(paired)vent(-half+.137,-.074,15,side);
        else for(int k:{-1,1})vent(half*k*.675-.52,half*k*.675+.52,6,side);
        for(int k:{-1,1}){
            V latch=at((paired?.994:0)+k*.191,.581*side,.019);
            m.box(Seal,latch,{.067,.105,.014});
            m.box(Silver,latch+V{0,0,.014},{.039,.087,.017});
        }
    }
    for(int side:{-1,1}){
        const double x=paired?-half*.5+.546*side:half*.685*side,r=paired?.439:.467;
        auto disk=[&](int i,double radius,double height){
            const double t=pi*i/16.;
            return at(x+radius*std::cos(t),radius*std::sin(t),height);
        };
        for(int i=0;i<32;i++){
            m.triangle(Seal,at(x,0,.019),disk(i,r,.022),disk(i+1,r,.022));
            m.quad(Silver,disk(i,r,.021),disk(i,r+.019,.021),disk(i+1,r+.019,.021),disk(i+1,r,.021));
        }
        for(int i=0;i<32;i+=4){
            m.quad(Alloy,disk(i,.08,.033),disk(i+2,.393,.036),disk(i+4,.386,.039),disk(i+3,.08,.036));
        }
        m.tube(Iron,at(x,0,.019),at(x,0,.052),.088,16);
        // Narrow protective grille, cut to the circle on both edges.
        for(int i=-12;i<=12;i++){
            double y=i*r/12.58,dx=std::sqrt(r*r-y*y);
            skin(Silver,x-dx,x+dx,y-.006,y+.006,.06);
        }
        for(int i=-2;i<=2;i++){
            double dx=.146*i,dy=std::sqrt(r*r-dx*dx);
            for(int j=-2;j<2;j++)skin(Alloy,x+dx-.006,x+dx+.006,dy*.5*j,dy*.5*(j+1),.068);
        }
    }
}

// Cable conduits run along the curved shoulder of the car. The paired
// clamps bridge both pipes. The returns meet the brackets at the base.
void conduits(Model& m,double first,double last,double h){
    if(first-last<1.)return;
    for(int k:{-1,1}){
        for(double y:{1.046,1.142}){
            double z=h+.034-.37*(y-1.046);
            m.tube(Iron,{first,k*y,z},{last,k*y,z},.024,7);
            m.tube(Iron,{last,k*y,z},{last-.091,k*y,z-.071},.024,7);
            m.tube(Iron,{first,k*y,z},{first+.091,k*y,z-.071},.024,7);
        }
        int ties=1+int((first-last)/1.704);
        for(int j=0;j<=ties;j++){
            double x=std::lerp(first,last,double(j)/ties);
            m.box(Alloy,{x,k*1.092,h-.016},{.051,.249,.113});
            m.beam(Silver,{x,k*.953,h+.083},{x,k*1.22,h+.026},.052,.024);
        }
    }
}
}

void cityCollectors(Model& m,const Spec& s,int car,bool coach){
    singleArm(m,{-s.length()+3.411,0,s.roof()+.016},1,false);
    if(coach && standbyArm(s,car))singleArm(m,{-3.411,0,s.roof()+.016},-1,true);
}
void roofEquipment(Model& m,const Spec& s,Car role,double h,bool collector,Model* separate,int car){
    if(s.jnrLocal()){
        car=role==Car::Lead?0:role==Car::Tail?s.cars-1:car;
        kokuden::roof(m,s,car);
        if(collector && collectorOn(s,car)){
            Model& arm=separate?*separate:m;
            const double d=s.t101()?2.403:s.length(car)-2.432;
            if(s.t101() && car!=1)singleArm(arm,{-d,0,h+.024},1,false);
            else diamondArm(arm,{-d,0,h+.024},false);
        }
        return;
    }
    if(s.eastI()){
        car=role==Car::Tail?5:role==Car::Lead?0:car;
        easti::roof(m,s,car);
        if(collector && collectorOn(s,car)){
            Model& arm=separate?*separate:m;
            const double x=easti::shoe(car);
            singleArm(arm,{x,0,h+.017},car==5?1:-1,car==1);
            if(car==3)easti::instrument(arm,x);
        }
        return;
    }
    if(s.lse()){
        lse::roof(m,car);
        if(collector && lse::collector(car))
            singleArm(separate?*separate:m,{car<5?-1.645:1.645-s.length(car),0,3.501},car<5?1:-1,false);
        return;
    }
    if(s.vse()){
        vse::roof(m,car);
        if(collector && vse::plan(car).cafe())
            for(int k:{-1,1})singleArm(separate?*separate:m,{-s.length(car)*.5+k*4.751,0,h+.037},k,false);
        return;
    }
    if(s.gse()){
        odakyu::roof(m,s,car);
        if(collector && car%2==1)
            singleArm(separate?*separate:m,{car==5?2.61-s.length(car):-2.61,0,h+.052},car==5?1:-1,false);
        return;
    }
    if(s.nanatsu()){
        if(car)stars::roof(m,{car});
        return;
    }
    if(s.mizukaze()){
        mizu::roof(m,car);
        return;
    }
    if(s.shiki()){
        shiki::roof(m,car);
        if(collector && collectorOn(s,car))
            singleArm(separate?*separate:m,{car<4?-18.547:-2.253,0,3.627},-1,false);
        return;
    }
    if(s.saphir()){
        izu::roof(m,izu::plan(car));
        if(collector && collectorOn(s,car)){
            // PS33H. The extra arm at the Shimoda end of car 5 is stowed.
            singleArm(separate?*separate:m,{-17.614,0,3.634},1,false);
            if(car==4)singleArm(separate?*separate:m,{-2.386,0,3.634},-1,true);
        }
        return;
    }
    if(s.spacia()){
        spx::roof(m,spx::plan(car));
        if(collector && collectorOn(s,car)){
            for(int k:{-1,1})
                singleArm(separate?*separate:m,{-s.length(car)*.5+k*7.325,0,h+.081},k,false);
        }
        return;
    }
    if(s.laview()){
        laview::roof(m,car);
        if(collector && collectorOn(s,car))singleArm(separate?*separate:m,{-2.169,0,h+.042},-1,false);
        return;
    }
    if(s.skyliner()){
        ae::roof(m,car);
        if(collector && collectorOn(s,car)){
            const bool rear=car==7;
            singleArm(separate?*separate:m,{rear?2.552-s.length(car):-2.552,0,h+.057},rear?1:-1,false);
        }
        return;
    }
    if(s.sonic()){
        sonic::roof(m,{car});
        if(collector && collectorOn(s,car)){
            // On a White Sonic the frame of the truck carries the collector.
            Model& arm=separate?*separate:m;
            arm.box(Seal,{-2.483,0,sonic::top+.118},{1.876,1.116,.106});
            for(int k:{-1,1}){
                arm.box(Zinc,{-2.483,k*.452,sonic::top+.171},{1.884,.138,.081});
                for(int j:{-1,1})arm.box(Iron,{-2.483+j*.672,k*.387,sonic::top},{.106,.119,.242});
            }
            singleArm(arm,{-2.483,0,sonic::top+.212},-1,false);
        }
        return;
    }
    if(s.azusa()){
        azusa::roof(m,{car});
        if(collector && collectorOn(s,car)){
            singleArm(separate?*separate:m,{-17.676,0,azusa::top+.043},1,false);
            if(standbyArm(s,car))singleArm(separate?*separate:m,{-2.375,0,azusa::top+.018},-1,true);
        }
        return;
    }
    if(s.narita()){
        h=shellHeight(s,role,car);
        // Cooling units are under the floor. The spines stay low apart
        // from antenna pods and the pantograph wells in cars 3 and 5.
        const bool motor=role==Car::Coach;
        const double lo=motor?.142:4.58,hi=s.length(car)-.142;
        for(int k:{-1,1}){
            m.box(Alloy,{-(hi+lo)*.5,.718*k,h-.013},{hi-lo,.039,.061});
            for(int j=0;j<3;j++){
                const double d=std::lerp(lo,hi,.099+.392*j);
                m.box(Body,{-d,.715*k,h+.016},{.414,.13,.046});
            }
        }
        m.box(Alloy,{-(hi+lo)*.5,0,h+.009},{hi-lo,.127,.069});
        m.box(Body,{-17.914,0,h+.043},{.468,1.211,.089});
        if(!motor){
            for(double d:{5.437,8.44,11.44}){
                m.tube(Body,{-d,0,h+.046},{-d,0,h+.268},.047,10);
                m.tube(Rubber,{-d,0,h+.268},{-d,0,h+.318},.043,10);
            }
        }
        if(collector && collectorOn(s,car)){
            Model& arms=separate?*separate:m;
            singleArm(arms,{-17.676,0,h+.019},1,false);
            if(standbyArm(s,car)){
                // The spare arm parks in a shallow well at the Tokyo end.
                Model spare;
                singleArm(spare,{-2.324,0,0.},-1,true);
                const double scale=(3.98-h)/.717;
                for(auto& [finish,g]:spare.meshes)for(auto& v:g.vertices){
                    v.z=float(h+scale*v.z);
                    const auto n=V{v.nx,v.ny,v.nz/scale}.unit();
                    v.nx=float(n.x);v.ny=float(n.y);v.nz=float(n.z);
                }
                arms.mount(spare,{});
            }
        }
        return;
    }
    if(s.hinotori()){
        // Two central cooling units on each low roof. All four arms
        // hinge toward Osaka at the far end of their motor cars.
        auto p=hino::plan(car);
        h=shellHeight(s,role,car);
        if(!p.premium()){
            for(double d:{7.842,12.158})kintetsu::airUnit(m,h,-d,4.237,.269);
            for(int k:{-1,1}){
                m.box(Zinc,{-10.,.674*k,h+.023},{19.442,.112,.068});
                for(double d:{1.317,5.224,14.765,18.191})
                    m.tube(Iron,{-d,.674*k,h},{-d,.674*k,h+.101},.09,10);
            }
            if(collector && p.motor())
                singleArm(separate?*separate:m,{-17.04,0,h+.041},1,false);
        }else{
            m.box(Body,{-20.694,0,h+.034},{.819,.842,.091});
            m.tube(Zinc,{-20.698,0,h+.058},{-20.698,0,h+.208},.064,12);
            m.box(Body,{-20.687,0,h+.203},{.551,.124,.192});
        }
        return;
    }
    if(s.shima()){
        shima::roof(m,s,car);
        if(collector && shima::plan(car).motor()){
            Model& arms=separate?*separate:m;
            if(car==1)singleArm(arms,{-3.602,0,3.81},-1,false);
            singleArm(arms,{3.602-s.length(car),0,3.81},car==1?-1:1,false);
        }
        return;
    }
    if(s.kansai()){
        kansai::roof(m,s,car);
        if(collector && (car==1 || car==4))for(double d:{3.263,s.length(car)-3.263})
            diamondArm(separate?*separate:m,{-d,0,h+.024},false);
        return;
    }
    const double length=s.length(role==Car::Coach?1:0);
    if(s.seto()){
        seto::roof(m,s,car);
        if(collector && seto::motor(car))seto::collector(separate?*separate:m,s,car);
        return;
    }
    if(s.series==Series::SevenStars){
        for(int i=0;i<5;i++)airUnit(m,-3.3-3.571*i,h-.093,2.06);
        return;
    }
    if(s.steam()){
        for(double x=3;x<length-1;x+=2.04){
            m.tube(Iron,{-x,0,h-.03},{-x,0,h+.16},.154,16);
            m.tube(Alloy,{-x,0,h+.16},{-x,0,h+.215},.199,16);
        }
        return;
    }
    if(s.series==Series::KiHa40){
        for(int k=0;k<6;k++){
            double x=-4.-k*2.67;
            m.box(Iron,{x,0,h+.068},{.68,.58,.15});
            m.box(Alloy,{x,0,h+.154},{.84,.741,.074});
        }
        m.tube(Iron,{-3.2,.58,h-.08},{-3.2,.58,h+.41},.087);
        return;
    }
    const bool coach=role==Car::Coach;
    const bool active=overhead(s) && collector &&
                      (coach || (role==Car::Lead && s.cars==2) || (role==Car::Tail && (firstHikari(s) || s.k47() || ls01(s))));
    const double edge=coach?.287:s.nose()+.357;
    if(s.maxSet()){
        // PS201 family. Keep the roof below the wire and expose the
        // mechanism instead of enclosing it in a full noise hood.
        double at=car==3 || car==9?length-3.392:3.392;
        const bool socket=coach && collectorOn(s,car);
        if(socket){
            auto& arm=separate?*separate:m;
            m.box(CabSlate,{-at,0,h-.017},{4.599,1.934,.089});
            m.box(Iron,{-at,0,h+.026},{4.268,1.537,.016});
            if(active)diamondArm(arm,{-at,0,h+.036},false);
        }
        for(int end:{0,1}){
            const double d=end?length-2.884:edge+1.542;
            if(socket && std::abs(d-at)<3.48)continue;
            V c{-d,0,h+.023};
            m.box(Body,c,{2.876,1.519,.126});
            for(int side:{-1,1}){
                V p=c+V{0,side*.475,.061};
                m.box(Seal,p,{2.471,.382,.048});
                for(int j=0;j<18;j++)
                    m.box(CabMist,p+V{(j-8.5)*.139,0,.032},{.079,.394,.032});
            }
        }
        if(coach)for(int k:{-1,1}){
            m.tube(Iron,{-.261,k*.682,h-.013},{-length+.261,k*.682,h-.013},.029,9);
            for(int i=0;i<10;i++)m.box(Body,{-1.341-2.349*i,k*.682,h-.019},{.138,.138,.031});
        }
        return;
    }
    if(s.k47() || s.l3()){
        k47Roof(m,s,!coach,length,active?(separate?separate:&m):nullptr);
        return;
    }
    if(s.series==Series::Doctor){
        if(!coach && !active)inspectionHatches(m,s);
        if(coach && hasTestPanels(s)){
            // Each live collector occupies the inboard end of its well.
            // The opposite standby arms and fairings travel with the bays.
            if(active)singleArm(separate?*separate:m,{-length*.5,0,h+.061},1,false);
            return;
        }
    }else if(suburbanGreen(s,car)){
        for(double x:{-2.08,2.08-length})airUnit(m,x,h,3.14);
        return;
    }else if(s.commuter()){
        commuterCooler(m,{-length*.5,0,h},s);
        conduits(m,-edge,-length+.354,h);
    }else if(s.conventional()){
        const double x=std::max(s.scenic()?8.6:6.23,edge+1.54);
        airUnit(m,-x,h,2.77);
        if(!coach && !active)airUnit(m,-length*.786,h,2.77);
        conduits(m,-edge,-length+.354,h);
    }else if(s.series==Series::Zero){
        if(!coach){
            // White swept radio fin immediately behind the cab roof.
            V foot{-s.nose()-.26,0,h+.024};
            m.box(Alloy,foot-V{0,0,.008},{.589,.186,.038});
            auto rim=[&](int side,bool top,bool aft){
                return foot+V{(top?.038:0.)+(aft?-.249:top?-.026:.251),
                    side*(top?.016:.046),top?.398:0.};
            };
            for(int k:{-1,1}){
                m.quad(Body,rim(k,false,false),rim(k,false,true),rim(k,true,true),rim(k,true,false));
                for(double x:{-.227,.213}){
                    auto base=foot+V{x,k*.069,0.};
                    m.tube(Iron,base,base+V{0,0,.019},.014,6);
                }
            }
            for(bool end:{false,true})m.quad(Body,rim(-1,false,end),rim(1,false,end),rim(1,true,end),rim(-1,true,end));
            m.quad(Body,rim(-1,true,false),rim(1,true,false),rim(1,true,true),rim(-1,true,true));
        }
        // Keep the rear diamond clear of the distributed coolers, even
        // with a longer driving cab or a two-car test formation.
        for(double x=length-6.389;x>edge+1.46;x-=3.463)airUnit(m,-x,h,2.71);
    }
    if(s.j21()){
        // The quiet cowling straddles the gap. Its forward lip must
        // follow the preceding car independently around a bend.
        if(car==4 || car==7 || car==10)m.mount(j21roof::lip(s),{});
        if(active)j21roof::install(separate?*separate:m,s,car);
        return;
    }
    if(!active)return;
    auto& arm=separate?*separate:m;
    if(s.hayabusa()){
        ps208(arm,s,car);
        return;
    }
    if(s.series==Series::Nozomi500){
        wingCollector(arm,{-length+3.679,0,h});
        return;
    }
    if(!s.conventional() && !linearSpeedometer(s)){
        Model rig;
        expressCollector(rig,s,h);
        if((s.tsubame() || s.mini() || s.kodama()) && coach){
            // Place the heads over the inner bogies of the two collectors.
            const bool ahead=car!=1;
            const double d=ahead?-1.:1.;
            const double center=ahead?-3.68:-length+3.68;
            arm.mount(rig,{{center+12.879*d,0,0},{d,0,0},{0,d,0},{0,0,1}});
            return;
        }
        const double dx=!coach?17.042-length:0.;
        arm.mount(rig,{{dx,0,0}});
        return;
    }
    V base{-length+3.411,0,h+.016};
    const bool vintage=s.olderDesk() || linearSpeedometer(s) || s.series==Series::Rapit;
    if(vintage)diamondArm(arm,base,!s.conventional());
    else if(s.suburban())cityCollectors(arm,s,car,coach);
    else singleArm(arm,base,1,false);
}
}
