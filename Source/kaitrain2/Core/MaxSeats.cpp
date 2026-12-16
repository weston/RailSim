#include "Max.h"
#include "NumberPlate.h"

namespace rail::maxi {
namespace {
constexpr V up{0,0,1};
constexpr Surface fabric[]={RiverWeave,CharcoalWeave,IndigoWeave,CocoaWeave,PlumWeave};
constexpr double narrow=.427,ordinary=.464,leaf=.582;

void rows(Model& m,Plan p,Seating* seats,bool fixed,int level){
    if(!p.rows(level))return;
    const int style=p.style(level);
    bool green=style==0,dense=style==1;
    double step=green?leaf:dense?narrow:ordinary;
    const double z=cushion(level);
    Model shell;
    if(fixed)shell=chair(p,style);
    for(int row=0;row<p.rows(level);row++){
        const int n=p.count(level,row);
        for(int k:{-1,1}){
            // The pair and triple swap sides between floors so that the
            // aisle meets the correct staircase at each end.
            bool triple=(k>0)==(level==1);
            int count=n==6?3:n==5?(triple?3:2):n==3?(!triple?2:1):n/2;
            double d=p.row(level,row);
            double y=green?1.202:dense?1.218:1.239;
            V c{-d,k*(y-step*(count-1)*.5),z};
            m.box(Console,c-up*.172,{.422,count*step-.046,.093});
            m.box(CabSlate,c-up*.298,{.28,.222,.178});
            m.box(Seal,c-up*.383,{.379,.324,.016});
            if(dense){
                // One arm at each end of the triple. There are no intermediate arms.
                for(int j:{-1,1}){
                    V edge=c+V{.027,count*step*j*.5,.093};
                    m.box(Console,edge,{.396,.043,.218});
                    m.box(CabMist,edge+up*.117,{.426,.051,.037});
                }
            }
            for(int j=0;j<count;j++){
                V a{-d,k*(y-step*j),z};
                if(fixed)m.mount(shell,{a});
                if(seats)seats->push_back({a,0});
            }
        }
    }
}

void endWall(Model& m,Plan p,int level,double d,int dir){
    const bool flat=level==2,green=p.green() && level==1;
    const double low=base(level),height=flat?2.193:level==0?1.514:1.477;
    const Surface wall=green?Oak:level==1?Plaster:Linen;
    const Surface door=green?Oak:p.first?CabTurquoise:level?CabBlue:GoldWeave;
    const int k=level==1?-dir:dir;
    const double middle=flat?0.:k*.912,x=-d;
    for(int j:{-1,1}){
        const double edge=middle+j*.43,end=1.535*j;
        V q{x,.5*(edge+end),low+height*.5};
        m.box(wall,q,{.086,std::abs(edge-end),height});
        m.box(CabMist,{x,edge,q.z},{.127,.047,height});
        m.box(Console,{x+dir*.04,q.y,low+.089},{.029,std::abs(edge-end),.16});
    }
    V c{x,middle,low+height*.5};
    m.box(door,c,{.045,.831,height});
    for(int j:{-1,1}){
        V at=c+V{dir*.026,j*.201,.199};
        m.box(Seal,at,{.017,.233,.679});
        m.box(CabMist,at+V{.01*dir,0,0},{.007,.206,.641});
    }
    m.box(Alloy,c+V{dir*.023,0,0},{.013,.033,height});
    if(flat)return;
    V sign{x+.054*dir,k*-.353,low+1.184};
    m.box(CabSlate,sign,{.032,.727,.206});
    m.box(Seal,sign+V{.016*dir,0,0},{.022,.695,.181});
    V out{double(dir),0,0},right{0,double(dir),0};
    numberPlate(m,sign+out*.033,out,right,std::to_string(p.number()),.116,Light,Seal,false);
    numberPlate(m,sign+out*.035+right*.211,out,right,level?"2F":"1F",.097,Yellow,Seal,false);
    // A small mountain landscape in a brushed frame, beside the stair door.
    const V frame{x+.058*dir,k*-1.109,low+1.051};
    m.box(green?Bronze:Alloy,frame,{.036,.582,.362});
    m.box(Linen,frame+out*.017,{.016,.555,.341});
    m.box(CabMist,frame+out*.026,{.005,.514,.283});
    auto point=[&](double y,double z,double offset){
        return frame+out*(.03+offset)+right*y+up*z;
    };
    for(int j=0;j<4;j++){
        double peak=-.166+.1*j;
        m.triangle(j%2?CabBlue:CabGreen,point(std::max(-.256,peak-.138),-.137,j*.002),
                   point(peak,j%2?.121:.077,j*.002),point(std::min(.256,peak+.163),-.137,j*.002));
        if(j%2)m.triangle(Linen,point(peak-.031,.063,.009),point(peak,.121,.009),point(peak+.037,.062,.009));
    }
    V sun=point(.177,.088,.006);
    m.tube(Carmine,sun,sun+out*.004,.029,10);
}

void headCover(Model& m,Surface fabric,double h,double width,bool bolster){
    // One continuous folded antimacassar, hung from behind the crown.
    // The short reverse hem curls in against the back of the seat.
    struct Section { double x,z; };
    const double pad=bolster?.104:.073;
    const Section points[]={
        {-.065,-.086},{-.074,-.082},{-.073,-.046},{-.061,-.014},
        {-.041,.006},{-.016,.011},{.023,.011},{.049,.003},
        {pad-.009,-.032},{pad,-.074},{pad+.004,-.194},{pad+.003,-.202},{pad-.006,-.202}
    };
    constexpr int end=std::size(points)-1;
    auto sample=[&](int i,double t){
        auto [x,z]=points[i];
        const double flank=std::abs(t),curl=std::max(0.,(flank-.825)/.175);
        const bool hem=i>=end-2;
        double relief=.0015*std::cos(t*7.8)+.0007*std::sin(t*13.);
        double rise=curl*(i>=end-1?.019:i==end-2?.008:i<2?.012:0.);
        return V{x+(i>=8?1.:-.5)*relief*(hem?2.:1.),
                 width*t,h+z+rise+.004*(1.-flank*flank)};
    };
    constexpr double folds[]={-1.,-.825,-.4,0.,.49,.825,1.};
    auto normal=[&](int i,int j){
        double t=folds[j];
        V along=sample(std::min(i+1,end),t)-sample(std::max(0,i-1),t);
        return along.cross(sample(i,t+.001)-sample(i,t-.001)).unit();
    };
    for(int i=0;i<end;i++)for(int j=1;j<int(std::size(folds));j++){
        const double a=folds[j-1],b=folds[j];
        m.smooth(fabric,sample(i,a),sample(i+1,a),sample(i+1,b),sample(i,b),
                 normal(i,j-1),normal(i+1,j-1),normal(i+1,j),normal(i,j));
    }
}

void finishLevel(Model& m,Plan p,int level){
    const double middle=p.middle(level),half=p.pitch(level)*p.rows(level)*.5;
    const double low=base(level);
    const bool green=level==1 && p.green();
    double a=middle-half-.049,b=middle+half+.049;
    const double length=b-a;
    for(int dir:{-1,1})endWall(m,p,level,dir<0?a:b,dir);
    // A narrow dropped aisle in both lower rooms. The offset of the
    // carpet line follows the side with three seats.
    double y=green || (level==1 && p.six())?0.:level?-.229:.229;
    m.box(green?CocoaWeave:CabSlate,{-middle,y,low+.004},{length,green?.612:.375,.007});
    for(int j:{-1,1}){
        m.box(green?Bronze:CabMist,{-middle,y+j*(green?.317:.197),low+.009},{length,.016,.009});
        V edge{-middle,j*.501,level==0?2.435:4.02};
        m.box(green?Oak:Linen,edge,{length,.864,.042});
        m.box(Alloy,edge+V{0,-.417*j,-.021},{length,.019,.012});
        if(green)m.box(GoldWeave,edge+V{0,.297*j,-.023},{length,.017,.017});
    }
    for(int n=0;n<p.rows(level)+1;n++){
        double x=-middle+(n-p.rows(level)*.5)*p.pitch(level);
        m.box(CabMist,{x,0,level?3.996:2.412},{.013,1.432,.013});
    }
}
}

Model chair(Plan p,int style){
    bool green=style==0,bench=style==1;
    const Surface cloth=fabric[style],cover=green?GoldWeave:IvoryWeave;
    const double w=(green?leaf:bench?narrow:ordinary)*.5,half=w-(green?.041:bench?.006:.025);
    Model m;
    // A curved seat pan, raked back, loose head cloth and magazine tray.
    upholster(m,cloth,{.029,0,-.057},{.247,half,.067},{.066,.037,.041},false);
    V tilt{-std::sin(green?.204:.154),0,std::cos(green?.204:.154)};
    Model back;
    double h=green?.812:bench?.719:.768;
    upholster(back,cloth,{0,0,h*.493},{.069,w-.007,h*.513},{.047,.049,.066},false);
    if(green || bench){
        upholster(back,cloth,{.062,0,h*.52},{.038,w-.048,h*.409},{.023,.043,.062},false);
        if(green){
            for(int k:{-1,1})upholster(back,cloth,{.057,k*(w-.049),h*.525},{.066,.039,.37},{.046,.022,.069},false);
        }
    }
    headCover(back,cover,h,green?.179:bench?.135:.151,green || bench);
    if(!bench){
        back.box(Console,{-.069,0,.443},{.029,half*1.782,.246});
        back.box(CabMist,{-.085,0,.443},{.017,half*1.706,.224});
        back.box(Iron,{-.094,0,.561},{.018,.073,.026});
        back.box(CabMist,{-.089,0,.202},{.016,half*1.814,.136});
        back.box(Linen,{-.097,0,.245},{.019,half*1.365,.122});
        back.box(CabBlue,{-.109,0,.267},{.012,half*1.371,.018});
        back.box(Console,{-.113,0,.182},{.018,half*1.919,.108});
        if(green){
            back.box(Seal,{-.079,0,.091},{.042,.377,.044});
            back.box(cloth,{-.127,0,.114},{.083,.39,.086});
        }
    }else{
        // Wire cup holder in place of the tables on regular seats.
        back.box(Console,{-.071,0,.368},{.019,.097,.118});
        back.box(Alloy,{-.092,0,.365},{.022,.046,.076});
        if(p.first)back.box(CabMist,{-.093,0,.301},{.023,.089,.026});
    }
    m.mount(back,{{-.165,0,-.052},{tilt.z,0,-tilt.x},{0,1,0},tilt});
    if(!bench)for(int k:{-1,1}){
        V c{.024,k*(w-(green?.02:.012)),.152};
        m.box(Console,c-up*.073,{.279,green?.037:.022,.241});
        m.box(green?Oak:CabSlate,c+up*.032,{.438,green?.04:.023,.055});
        if(green)m.box(Bronze,c+V{.185,0,.081},{.032,.035,.014});
    }
    return m;
}
void saloon(Model& m,Plan p,Seating* seats,bool fixed,bool separate){
    for(int level:{0,1}){
        rows(m,p,seats,fixed,level);
        finishLevel(m,p,level);
    }
    if(p.extension()){
        const double d=p.fore()?p.frontRoom()*.5:p.length()-.5*p.rearRoom();
        m.box(Carpet,{-d,0,platform-.059},{p.extension(),3.195,.118});
        if(p.kiosk())kiosk(m,p,separate);
        else{
            rows(m,p,seats,fixed,2);
            endWall(m,p,2,d+(p.fore()?1:-1)*1.543,p.fore()?-1:1);
        }
    }
}
}
