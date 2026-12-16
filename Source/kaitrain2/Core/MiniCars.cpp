#include "Geometry.h"
#include "NumberPlate.h"

namespace rail {
namespace {
// Most cars fit two seats either side of the narrower aisle.
// Build in the same full-width coordinates as the wall, then let
// sizeBody apply the real width once, including the aisle and racks.
constexpr double seatLevel=1.746;
constexpr double centre[4]={-1.251,-.666,.666,1.251};

void chairBack(Model& m,Series id,bool green,Surface shell,Surface cloth){
    const bool old=id==Series::E3,akita=id==Series::E6;
    auto panel=[&](double z,double dx){return V{-.163-.133*z+dx,0,z};};
    m.beam(shell,panel(-.147,0),panel(.728,0),.478,.042);
    // A lumbar pad, a tapered back and wings with a narrower crown.
    const auto pad=old && !green?CharcoalWeave:cloth;
    upholster(m,pad,panel(.083,.082),{.082,.237,.157},{.061,.046,.059},false);
    upholster(m,cloth,panel(.393,.074),{.068,.239,.188},{.052,.044,.032},false);
    const auto head=green && id!=Series::E8?CharcoalWeave:cloth;
    upholster(m,head,panel(.69,.074),{.079,.243,.138},{.057,.069,.046},false);
    for(double k:{-1.,1.}){
        auto top=panel(.67,.123)+V{.009,.243*k,.009};
        upholster(m,head,top,{.096,.038,green?.159:.141},{.068,.022,.065},false);
        m.beam(head,top+V{0,0,-.116},panel(.349,.084)+V{0,.225*k,0},.048,.082);
    }
    const auto linen=green?(old?Yellow:akita?CabMist:Linen):old||akita?Plaster:cloth;
    if(old){
        constexpr V wrap[]={{-.084,0,.576},{-.102,0,.778},{-.147,0,.821},{-.215,0,.836},
                            {-.249,0,.819},{-.261,0,.787}};
        for(size_t j=1;j<std::size(wrap);j++)m.beam(linen,wrap[j-1],wrap[j],.315,.011);
    }else{
        // Adjustable pillow with stitched piping along the lower edge.
        upholster(m,linen,panel(.614,.194),{.073,.157,.101},{.051,.034,.032},false);
        m.beam(linen,panel(.534,.228)+V{0,-.143,0},panel(.534,.228)+V{0,.143,0},.011,.009);
    }
    // Closed tray with a pivot latch and elastic literature net.
    m.beam(Console,panel(.235,-.042),panel(.546,-.042),.394,.028);
    m.beam(shell,panel(.25,-.067),panel(.533,-.067),.362,.023);
    m.box(Iron,panel(.534,-.088),{.022,.068,.022});
    m.tube(Alloy,panel(.534,-.098),panel(.534,-.115),.012,8);
    m.beam(Rubber,panel(-.073,-.044),panel(.176,-.091),.414,.041);
    m.box(Linen,panel(.17,-.063)+V{0,.054,0},{.009,.152,.104});
    m.box(Blue,panel(.199,-.072)+V{0,.054,0},{.008,.152,.031});
    for(int i=-3;i<=3;++i){
        const V v{0,i*.044,0};
        m.beam(Iron,panel(-.059,-.071)+v,panel(.165,-.116)+v,.005,.006);
    }
    if(!green && !old){
        // Handle visible above the seat as you walk down the aisle.
        for(int k:{-1,1})m.box(shell,panel(.79,.048)+V{0,k*.048,0},{.031,.022,.138});
        m.box(shell,panel(.854,.048),{.038,.123,.025});
    }
}

void luggageBay(Model& m,double x,int side){
    const double y=1.094*side;
    for(double edge:{x-.421,x+.421}){
        m.box(Linen,{edge,y,1.958},{.044,.927,1.372});
        m.box(Alloy,{edge,side*.624,1.958},{.046,.019,1.361});
    }
    for(double z:{1.327,1.918,2.54}){
        m.box(Console,{x,y,z},{.809,.916,.064});
        m.box(Silver,{x,.624*side,z},{.809,.023,.051});
        for(double offset:{-.204,.204})m.box(Rubber,{x+offset,y,z+.035},{.043,.854,.014});
    }
    m.tube(Silver,{x-.428,.609*side,2.633},{x+.428,.609*side,2.633},.017,8);
}
}

Model miniChair(Series id,bool green){
    Model m;
    const bool old=id==Series::E3,akita=id==Series::E6;
    const Surface cloth=green?(old?CharcoalWeave:akita?CocoaWeave:RiverWeave):
                               old?PlumWeave:akita?GoldWeave:SafflowerWeave;
    const auto shell=green?Console:old?Iron:akita?Linen:CabSlate;
    // Dark base on the L sets. The G and Z seats share a split cushion.
    const auto base=old?CharcoalWeave:cloth;
    m.box(Console,{-.011,0,-.175},{.364,.453,.088});
    upholster(m,base,{.058,0,-.062},{.228,.246,.068},{.065,.043,.054},false);
    if(green){
        const V front{.246,0,-.28};
        upholster(m,base,front,{.053,.231,.145},{.035,.041,.033},false);
        m.box(Iron,{.247,0,-.112},{.055,.39,.038});
    }
    chairBack(m,id,green,shell,cloth);
    for(double k:{-1.,1.}){
        const double y=k*.261;
        const auto rail=green && !old?Oak:old?Rubber:Linen;
        m.beam(shell,{-.119,y,-.148},{.171,y,.164},.047,.067);
        m.box(shell,{-.062,y,.062},{.248,.042,.22});
        m.box(shell,{.135,y,.158},{.141,.051,.048});
        upholster(m,rail,{.014,y,.195},{.204,.026,.024},{.032,.009,.013},false);
        m.box(Rubber,{.219,y,.119},{.04,.039,.078});
        for(double z:{.104,.134})
            m.box(Alloy,{.24,y,z},{.004,.006,.019});
        if(green)m.box(Moss,{.249,y,.165},{.013,.025,.011});
    }
    return m;
}

// The L3 seats predate the tall winged seats on the L63. A broad
// one-piece headrest carries a folded half cover on both classes.
Model tsubasaChair(int car){
    Model m;
    const bool first=car==0;
    const Surface fabric=first?CharcoalWeave:car<5?PlumWeave:RiverWeave;
    const Surface linen=first?Yellow:Plaster;
    double width=first?.277:.244;
    auto back=[](double z,double d){return V{-.165-.142*z+d,0,z};};
    m.box(Iron,{-.026,0,-.178},{.401,2*width,.071});
    upholster(m,fabric,{.047,0,-.064},{.231,width,.084},{.067,.044,.052},false);
    m.beam(CabMist,back(-.148,-.022),back(.564,-.022),width*1.981,.058);
    for(int j=0;j<3;j++){
        const double z=.106+.209*j;
        upholster(m,fabric,back(z,.049-.013*j),{.088,width,.124},{.046,.048,.032},false);
    }
    upholster(m,fabric,back(.68,.027),{.105,width+.005,.151},{.066,.056,.055},false);
    constexpr V wrap[]={{-.103,0,.567},{-.119,0,.767},{-.139,0,.817},
                        {-.185,0,.84},{-.304,0,.84},{-.349,0,.805},{-.341,0,.719}};
    for(size_t j=1;j<std::size(wrap);j++)
        m.beam(linen,wrap[j-1],wrap[j],first?.324:.301,.013);
    for(double k:{-1.,1.}){
        double y=k*(width+.018);
        m.beam(Console,{-.169,y,-.144},{.152,y,.156},.044,.072);
        m.box(first?Timber:Console,{0,y,.148},{.433,.046,.077});
        upholster(m,Iron,{.019,y,.199},{.231,.027,.03},{.023,.011,.012},false);
        m.box(Alloy,{.218,y,.153},{.021,.043,.041});
        m.tube(Seal,{.227,y,.154},{.235,y,.154},.013,8);
    }
    if(first){
        m.beam(Iron,{-.116,0,-.221},{.27,0,-.336},.326,.052);
        upholster(m,CharcoalWeave,{.286,0,-.309},{.086,.224,.044},{.036,.044,.029},false);
    }
    m.beam(Iron,back(.21,-.068),back(.536,-.068),.418,.027);
    m.beam(Linen,back(.231,-.084),back(.518,-.084),.383,.022);
    m.box(Alloy,back(.516,-.108),{.018,.075,.027});
    m.box(Plaster,back(.079,-.08),{.018,.182,.228});
    m.box(Stripe,back(.145,-.091),{.012,.182,.034});
    for(int j=-4;j<=4;j++){
        const V v{0,.05*j,0};
        m.beam(Seal,back(-.082,-.072)+v,back(.116,-.134)+v,.008,.009);
    }
    m.box(Console,back(.116,-.134),{.009,.416,.014});
    return m;
}

void miniCabin(Model& m,const Spec& s,const RowPlan& plan,int car,Seating* seats,bool draw){
    const bool old=s.l3() || s.series==Series::E3,akita=s.series==Series::E6;
    const bool green=plan.green,rear=car==6;
    const double direction=rear?-1.:1.;
    const auto panel=old?Timber:green?Oak:akita?Linen:CabSlate;
    const double start=-plan.start,end=-plan.back();
    const double mid=(start+end)*.5,span=start-end;
    // An open passage at both ends of the passenger compartment.
    for(int side:{-1,1}){
        const double x=side>0?start+.081:end-.081;
        m.box(panel,{x,0,3.224},{.052,3.127,.233});
        m.box(Silver,{x,0,3.106},{.064,1.035,.012});
        for(double k:{-1.,1.}){
            m.box(panel,{x,k*1.033,2.207},{.056,1.081,1.872});
            m.box(Alloy,{x,k*.491,2.198},{.074,.019,1.863});
            m.box(Iron,{x-side*.034,k*1.034,1.337},{.014,1.084,.08});
            m.box(Seal,{x-side*.038,k*.614,2.521},{.014,.115,.264});
            m.box(Display,{x-side*.048,k*.614,2.57},{.009,.067,.064});
        }
        const auto number=s.l3()?"L3":old?"L63":akita?"Z8":"G7";
        numberPlate(m,{x-side*.046,0,3.208},{-double(side),0,0},{0,-double(side),0},
                    number,.089,Light,Console);
        // Overhead baggage racks, indirect lighting, and the returned
        // lip of each shelf. Keep the reading lights at the seat pitch.
        m.box(Linen,{mid,side*1.237,3.197},{span,.716,.108});
        m.box(Silver,{mid,side*.883,3.224},{span,.028,.105});
        m.box(green?Oak:Alloy,{mid,side*.893,3.157},{span,.054,.024});
        m.box(Light,{mid,side*.818,3.308},{span,.092,.019});
        m.box(Seal,{mid,side*1.529,1.441},{span,.07,.311});
        m.box(green?Oak:Silver,{mid,side*1.508,1.607},{span,.074,.031});
        for(int r=0;r<plan.rows;++r){
            double p=start-(r+.5)*plan.pitch;
            m.box(Iron,{p,side*1.29,3.133},{.338,.126,.022});
            for(double delta:{-.089,.089}){
                m.box(Silver,{p+delta,side*1.29,3.119},{.119,.081,.012});
                m.box(Light,{p+delta,side*1.29,3.108},{.069,.045,.014});
            }
            // The rolled-up blind sits inside the upper window frame.
            const double w=old?.757:.711;
            m.box(Linen,{p,side*1.529,3.013},{w,.063,.092});
            m.tube(Alloy,{p-w*.5,side*1.512,2.979},{p+w*.5,side*1.512,2.979},.012,7);
            for(double d:{-.5,.5})
                m.box(Linen,{p+w*d,side*1.573,2.632},{.026,.033,.731});
            m.box(Seal,{p,side*1.501,2.182},{.198,.191,.03});
            m.box(Silver,{p,side*1.463,2.199},{.153,.097,.008});
        }
    }
    if(old && green)for(double x=start;x>end;x-=.249)
        m.box(Iron,{x,0,1.275},{.083,.773,.007});
    const Model chair=!draw?Model{}:s.l3()?tsubasaChair(car):miniChair(s.series,green);
    constexpr double widePositions[]={-1.206,-.539,0,1.097};
    for(int row=0;row<plan.rows;row++){
        const double x=start-(row+.5)*plan.pitch;
        const int mask=miniPlaces(s,car,row,plan.rows);
        const bool bay=s.series==Series::E8 && car==1 && row<3;
        if(!bay && (mask==3 || mask==12))luggageBay(m,x,mask==3?int(direction):-int(direction));
        for(int j=0;j<4;++j){
            if(!(mask&(1<<j)))continue;
            // 1A and 2A in car 12 are bookable wheelchair spaces.
            // Keep them out of the list of fixed seat and rider anchors.
            const V p{x,direction*(s.l3() && green?widePositions[j]:centre[j]),seatLevel};
            if(bay && row<2 && j==0){
                m.box(Alloy,{x,p.y+.184,1.276},{.946,.819,.011});
                m.box(CharcoalWeave,{x,p.y+.184,1.283},{.909,.779,.004});
                m.box(Blue,{x+.248,p.y+.19,1.288},{.239,.239,.003});
                continue;
            }
            if(seats)seats->push_back({p,rear?-pi:0.});
            m.box(Iron,{x,p.y,1.373},{.248,.284,.195});
            m.box(Console,{x,p.y,1.506},{.328,.426,.081});
            if(draw)m.mount(chair,{p,{direction,0,0},{0,direction,0},{0,0,1}});
        }
    }
}
}
