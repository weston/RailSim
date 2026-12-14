#include "Engines.h"
#include "Saloon.h"
#include "Express.h"
#include "NumberPlate.h"
#include <algorithm>
namespace rail {
namespace {
// A continuous panel with radiused seal and an actual glazed aperture.
void window(Model& m,double x,double y,double width,double z,double h,double span,Surface surround,double band=.57,double exponent=.39) {
    constexpr int n=32;
    double side=y>0?1:-1;
    auto edge=[&](int i,double offset,double out) {
        double a=2*pi*i/n;
        return V{x+(width*.5+offset)*std::copysign(std::pow(std::abs(std::cos(a)),exponent),std::cos(a)),y+out*side,
                 z+(h*.5+offset)*std::copysign(std::pow(std::abs(std::sin(a)),exponent),std::sin(a))};
    };
    auto outside=[&](int i) {
        double a=2*pi*i/n,scale=std::max(std::abs(std::cos(a)),std::abs(std::sin(a)));
        return V{x+span*.5*std::cos(a)/scale,y,z+band*std::sin(a)/scale};
    };
    for(int i=0;i<n;++i){
        m.quad(surround,outside(i+1),outside(i),edge(i,.055,0),edge(i+1,.055,0));
        m.quad(Seal,edge(i+1,.055,0),edge(i,.055,0),edge(i,0,-.026),edge(i+1,0,-.026));
    }
    for(int i=0;i<n/2;i++) {
        m.quad(Glazing,edge(i,0,-.026),edge(i+1,0,-.026),edge(n-i-1,0,-.026),edge(n-i,0,-.026));
    }
}
struct Livery {Surface roof,windows,sill,line,skirt;};
Livery scheme(Series id){
    switch(id){
        case Series::D51:case Series::C11:case Series::C62:case Series::C57:case Series::C58:
        case Series::Mogul:case Series::Consolidation:return {Iron,Body,Body,Stripe,Body};
        case Series::DD51:case Series::EF210:case Series::EH500:case Series::M250:return {Body,Paint,Paint,Stripe,Body};
        case Series::Bullet100:case Series::Bullet200:return {Body,Paint,Body,Stripe,Paint};
        case Series::Bullet700:case Series::Bullet800:return {Paint,Paint,Paint,Stripe,Paint};
        case Series::E8:case Series::E3:return {Paint,Body,Body,Body,Body};
        case Series::E2:return {Body,Body,Paint,Stripe,Paint};
        case Series::JNR103:case Series::JNR201:return {Alloy,Paint,Paint,Paint,Paint};
        case Series::JR205:case Series::Osaka:return {Alloy,Body,Body,Paint,Body};
        case Series::Ginza:return {Stripe,Paint,Paint,Stripe,Paint};
        case Series::Rapit:return {Paint,Paint,Paint,Paint,Paint};
        case Series::GSE:case Series::VSE:return {Paint,Paint,Paint,Stripe,Paint};
        case Series::Hinotori:return {Seal,Seal,Paint,Stripe,Paint};
        case Series::Shimakaze:return {Paint,Paint,Body,Stripe,Body};
        case Series::Spacia:case Series::Laview:return {Paint,Paint,Paint,Stripe,Paint};
        case Series::Skyliner:return {Paint,Body,Body,Stripe,Body};
        case Series::Saphir:return {Body,Seal,Paint,Stripe,Paint};
        case Series::ShikiShima:case Series::Mizukaze:case Series::SevenStars:return {Paint,Paint,Paint,Stripe,Paint};
        case Series::E6:return {Paint,Body,Body,Iron,Body};
        case Series::E7:return {Paint,Body,Body,Stripe,Body};
        case Series::N700S:case Series::Doctor:return {Paint,Paint,Paint,Stripe,Paint};
        case Series::Zero:return {Body,Paint,Body,Body,Paint};
        case Series::Jet500:return {Body,Paint,Body,Stripe,Body};
        case Series::MaxE4:return {Body,Body,Paint,Stripe,Paint};
        case Series::E235:return {Alloy,Body,Body,Body,Body};
        case Series::E233:return {Alloy,Body,Body,Paint,Body};
        case Series::E259:return {Body,Seal,Body,Body,Body};
        case Series::KiHa40:return {Alloy,Paint,Paint,Paint,Paint};
        case Series::Sunrise:return {Paint,Paint,Body,Stripe,Body};
        default:return {Paint,Paint,Body,Stripe,Body};
    }
}
enum class Opening { Filler, Passenger, Entry, CrewPanel, CrewEntry, Coach, Leaf };
// Coach sides on the locomotive-hauled trains have different window
// schedules from the express cars. Keep the openings aligned to the
// saloon bay even on the shorter C11 coaches.
void heritageSide(Model& m,const Spec& s,double a,double b,int k,bool windows,bool entry){
    double length=b-a,x=-(a+b)*.5,y=1.65*k;
    const bool cream=s.series==Series::C11 || s.series==Series::C58;
    const bool stainless=s.series==Series::C62;
    Surface trim=stainless?Silver:Stripe;
    Surface frame=cream&&!entry?Linen:Body;
    m.box(Body,{x,y-.027*k,1.608},{length,.054,.676});
    m.box(frame,{x,y-.027*k,3.257},{length,.054,.126});
    if(windows){
        int count=std::max(1,int(length/1.201+.44));
        const double pitch=length/count,w=std::min(.922,pitch-.171);
        for(int i=0;i<count;i++){
            double cx=-a-(i+.5)*pitch;
            window(m,cx,y,w,2.57,.953,pitch,frame,.624,.126);
            m.box(Body,{cx,y+k*.006,2.721},{w+.11,.047,.042});
            m.box(trim,{cx,y+k*.031,2.703},{w+.041,.017,.014});
            m.box(Body,{cx,y+k*.026,2.064},{w+.155,.071,.068});
            m.box(Alloy,{cx,y+k*.045,2.106},{w+.119,.05,.021});
            m.box(Oak,{cx,y-k*.093,2.023},{w+.09,.197,.041});
            for(double sign:{-1.,1.}){
                m.box(Body,{cx+sign*(w*.5+.039),y+k*.006,2.57},{.039,.055,1.029});
                m.box(Seal,{cx+sign*(w*.5-.065),y+k*.035,2.144},{.086,.024,.039});
            }
            if(i%2==0)m.box(Linen,{cx,y-k*.071,2.963},{w,.043,.163});
        }
        m.box(trim,{x,y+k*.021,3.201},{length,.028,.022});
        numberPlate(m,{-a-.754,y+k*.003,1.483},{0,double(k),0},{-double(k),0,0},"35-1",.105,Linen,Body,false);
    }else if(entry){
        window(m,x,y,.654,2.57,.816,length,Body,.624,.131);
        for(double sign:{-1.,1.}){
            m.box(Rubber,{x+.469*sign*length,y+k*.018,2.282},{.026,.029,2.024});
            double px=x+sign*length*.427;
            m.tube(trim,{px,y+k*.075,1.634},{px,y+k*.075,2.356},.021,8);
            for(double z:{1.634,2.356})
                m.tube(Alloy,{px,y,z},{px,y+k*.075,z},.03,8);
        }
        m.box(Iron,{x,y+k*.053,1.249},{length,.165,.064});
        for(double dx:{-.412,.412})m.box(Iron,{x+dx,y+k*.108,1.164},{.068,.084,.179});
        m.box(Alloy,{x,y+k*.116,1.066},{length*.77,.189,.041});
        m.box(Seal,{x,y+k*.034,3.226},{length,.091,.052});
    }else m.box(frame,{x,y-.027*k,2.57},{length,.054,1.248});
    if(!entry){
        m.box(trim,{x,y+k*.009,1.945},{length,.027,.042});
        m.box(trim,{x,y+k*.009,1.881},{length,.023,.013});
    }
    m.box(Body,{x,y+k*.009,3.308},{length,.068,.041});
}
void sleeperSide(Model& m,double a,double b,int k,bool lounge){
    double y=k*1.65;
    // Windows for the dining lounge are paired. Suites have a small
    // vestibule light in between their two larger picture windows.
    double pitch=(b-a)/(lounge?7.:6.);
    for(int i=0;i<(lounge?7:6);i++){
        double cx=-a-(i+.5)*pitch;
        bool badge=lounge?i==3:i==4;
        double height=(!lounge && i==2)?.516:.996;
        double width=height*(lounge?1.319:(i==0?1.409:.898));
        double top=3.017,sill=top-height;
        if(badge){
            m.box(Paint,{cx,y-.027*k,2.295},{pitch,.054,2.05});
            V centre{cx,y+.023*k,2.572};
            V out{0,double(k),0};
            for(double r:{.384,.312}){
                auto pt=[&](int j){return centre+V{r*std::sin(pi*j/16.),0,r*std::cos(pi*j/16.)};};
                for(int j=0;j<32;j++)m.tube(Stripe,pt(j),pt(j+1),.011,5);
            }
            auto tip=[&](int j){
                double r=j%2?.099:.276;
                return centre+V{r*std::sin(pi*j/7.),0,r*std::cos(pi*j/7.)};
            };
            for(int j=0;j<14;j++)m.triangle(Stripe,centre,tip(j),tip(j+1));
            numberPlate(m,{cx,y+.007*k,1.883},out,{-double(k),0,0},"SEVEN STARS",.113,Stripe,Paint,false);
        }else{
            window(m,cx,y,width,(sill+top)*.5,height,pitch,Paint,height*.5+.08,.091);
            m.box(Paint,{cx,y-.027*k,(1.19+sill)*.5},{pitch,.054,sill-1.35});
            m.box(Paint,{cx,y-.027*k,3.2085},{pitch,.054,.223});
            for(double dx:{-1.,1.})
                m.box(Stripe,{cx+dx*(width*.5+.048),y+.011*k,(sill+top)*.5},{.019,.031,height+.112});
            for(double z:{sill-.048,top+.048})m.box(Stripe,{cx,y+.011*k,z},{width+.096,.031,.019});
        }
    }
}
void sidePanel(Model& m,const Spec& spec,double front,double back,int sign,Opening kind) {
    const bool windows=kind==Opening::Passenger || kind==Opening::Coach;
    const bool leaf=kind==Opening::Leaf;
    const bool entry=kind==Opening::Entry || kind==Opening::CrewEntry || leaf;
    const bool crew=kind==Opening::CrewPanel || kind==Opening::CrewEntry;
    double span=back-front,x=-(front+back)/2,y=sign*1.65;
    if(span<.001)return;
    if(kind==Opening::Entry && spec.commuter()){
        sidePanel(m,spec,front,-x,sign,Opening::Leaf);
        sidePanel(m,spec,-x,back,sign,Opening::Leaf);
        return;
    }
    auto id=spec.series;
    auto l=scheme(id);
    if(id==Series::E259 && !windows)l.windows=Body;
    if(kind==Opening::Coach && id==Series::Spacia)l.windows=Seal;
    if(entry && (id==Series::E235 || id==Series::Osaka))l={Alloy,Paint,Paint,Paint,Paint};
    auto sheet=[&](Surface s,double bottom,double top){
        if(top>bottom)m.box(s,{x,y-sign*.027,(bottom+top)*.5},{span,.054,top-bottom});
    };
    if(crew){
        const bool diesel=id==Series::DD51,stars=id==Series::SevenStars;
        const double out=y+sign*.016;
        if(id==Series::M250){
            sheet(Body,1.27,1.649);
            sheet(Paint,1.649,2.07);
        }else sheet(Paint,1.27,2.07);
        sheet(Paint,3.21,3.32);
        if(entry){
            window(m,x,y,.57,2.64,.887,span,Paint,.57,.235);
            for(double dir:{-1.,1.}){
                double px=x+dir*.49*span;
                m.box(Seal,{px,out,2.301},{.015,.018,2.048});
                m.box(Paint,{px-dir*.126,out,2.301},{.246,.026,2.03});
                m.box(diesel?Stripe:Iron,{px-dir*.233,out+sign*.014,2.297},{.019,.027,2.019});
                if(!diesel){
                    V lower{px-dir*.128,out+sign*.101,1.385};
                    V upper=lower+V{0,0,1.591};
                    m.tube(stars?Stripe:Alloy,lower,upper,.021);
                    for(auto v:{lower,upper})m.tube(Alloy,v,v-V{0,sign*.112,0},.024,7);
                }
                if(dir<0)for(double z:{1.671,2.184,3.055})
                    m.tube(Iron,{px+.242,out+sign*.022,z},{px+.242,out+sign*.022,z+.116},.02,7);
            }
            m.box(Rubber,{x,out+sign*.021,3.306},{span,.046,.049});
            m.box(Silver,{x+.296,out+sign*.061,2.036},{.173,.068,.033});
        }else sheet(Paint,2.07,3.21);
        if(diesel)m.box(Stripe,{x,y+.041*sign,2.245},{span,.014,.13});
        if(stars)for(double z:{1.28,2.383})m.box(Stripe,{x,y+.044*sign,z},{span,.015,.017});
        return;
    }
    if(spec.steam()){
        heritageSide(m,spec,front,back,sign,windows,entry);
        return;
    }
    if(id==Series::SevenStars){
        m.box(Stripe,{x,y+sign*.009,1.391},{span,.019,.019});
        if(windows){
            sleeperSide(m,front,back,sign,kind==Opening::Coach);
            return;
        }
    }
    if(windows && (id==Series::Hinotori || id==Series::Shimakaze)){
        bool bird=id==Series::Hinotori,raised=!bird && kind!=Opening::Coach;
        double z=bird?2.614:raised?2.64:2.574,half=bird?.685:raised?.68:.557;
        const int n=std::max(1,int(span/(bird?1.692:1.39)));
        if(!bird && !raised){
            sheet(Body,1.27,1.804);sheet(Paint,1.804,1.879);sheet(Body,1.879,z-half);
        }else sheet(l.sill,1.27,z-half);
        sheet(l.windows,z+half,3.32);
        m.box(Stripe,{x,y+.009*sign,bird?1.747:1.879},{span,.021,bird?.052:.044});
        for(int i=0;i<n;i++){
            double pitch=span/n;
            window(m,-front-(i+.5)*pitch,y,pitch-(bird?.108:raised?.139:.433),z,2*half-.114,
                   pitch,bird?Seal:raised?Paint:Body,half,bird?.073:.14);
        }
        return;
    }
    if(windows && (id==Series::GSE || id==Series::VSE)){
        bool dome=id==Series::GSE;
        const double z=dome?2.491:2.612,half=dome?.746:.573;
        const int n=std::max(1,int(span/(dome?2.376:2.491)));
        sheet(Paint,1.27,z-half);sheet(Paint,z+half,3.32);
        if(!dome)m.box(Stripe,{x,y+.005*sign,1.984},{span,.019,.078});
        for(int i=0;i<n;i++){
            const double pitch=span/n;
            window(m,-front-(i+.5)*pitch,y,pitch-.109,z,half*2-.126,pitch,Paint,half,.087);
        }
        return;
    }
    if(windows && id==Series::Sunrise){
        // The driving cars retain a seated lounge below the sleeping
        // compartments. The intermediate car has bunks on both decks.
        sheet(Body,1.27,1.526);sheet(Body,2.59,2.667);
        sheet(Stripe,2.667,2.719);sheet(Paint,2.719,2.899);
        const int n=std::max(1,int(span/1.628));
        const double pitch=span/n;
        for(int i=0;i<n;i++){
            double mid=-front-(i+.5)*pitch;
            window(m,mid,y,.894,2.058,.971,pitch,Body,.532,.17);
            window(m,mid,y,.75,3.424,.921,pitch,Paint,.525,.21);
            m.box(Oak,{mid-pitch*.475,sign*1.172,3.427},{.054,.846,1.126});
            m.box(Linen,{mid,sign*1.194,2.911},{pitch-.074,.814,.127});
            m.box(Stripe,{mid,sign*1.176,3.915},{pitch,.056,.037});
        }
        return;
    }
    if(windows && (id==Series::Laview || (id==Series::Spacia && kind!=Opening::Coach) || id==Series::ShikiShima)){
        bool wide=id==Series::Laview,angled=id==Series::Spacia;
        double centre=wide?2.397:2.56,half=wide?.863:.714;
        sheet(l.sill,1.27,centre-half);sheet(l.windows,centre+half,3.32);
        int bays=std::max(1,int(span/(wide?2.12:angled?2.25:2.76)));
        double pitch=span/bays;
        for(int k=0;k<bays;k++){
            double mid=-front-(k+.5)*pitch;
            if(wide)window(m,mid,y,pitch-.384,centre,1.531,pitch,l.windows,half,.092);
            else{
                double halfW=pitch*(angled?.44:k%2?.29:.192);
                for(int side:{-1,1}){
                    auto pt=[&](double xPos,double z){return V{mid+side*xPos,y,centre+z};};
                    V a=pt(0,-half+.066),b=pt(halfW*(angled?.561:.76),-half+.066),c=pt(halfW,angled?0:.34);
                    V d=pt(halfW*(angled?.561:.47),half-.062),e=pt(0,half-.062);
                    V boundary[]={pt(0,-half),pt(pitch*.4,-half),pt(pitch*.5,0),pt(pitch*.4,half),pt(0,half)};
                    V pane[]={a,b,c,d,e};
                    for(int z=0;z<4;z++){
                        m.quad(l.windows,pane[z],pane[z+1],boundary[z+1],boundary[z]);
                        m.tube(Seal,pane[z],pane[z+1],.024,7);
                    }
                    m.quad(l.windows,boundary[1],pt(pitch*.5,-half),boundary[2],boundary[2]);
                    m.quad(l.windows,boundary[3],pt(pitch*.5,half),boundary[2],boundary[2]);
                    m.quad(Glazing,a,b,c,e);m.quad(Glazing,c,d,e,e);
                }
            }
        }
        return;
    }
    if(id==Series::Sunrise && !entry && !windows && back<=spec.nose()+.971){
        sheet(Body,1.27,3.32);
        return;
    }
    if(id==Series::Hinotori || id==Series::Shimakaze){
        bool bird=id==Series::Hinotori;
        sheet(l.sill,1.27,1.912);
        sheet(l.windows,1.912,2.07);
        m.box(Stripe,{x,y+.009*sign,bird?1.747:1.879},{span,.021,bird?.052:.044});
    }else if(id==Series::Rapit || id==Series::Laview || id==Series::GSE || id==Series::Spacia){
        sheet(Paint,1.27,2.07);
        if(id==Series::GSE)m.box(Stripe,{x,y+sign*.006,1.775},{span,.018,.026});
    }else if(id==Series::Skyliner){
        sheet(Body,1.27,1.494);sheet(Paint,1.494,1.531);sheet(Body,1.531,2.07);
    }else if(id==Series::N700S || id==Series::Doctor || id==Series::E7 || id==Series::Bullet700){
        sheet(l.sill,1.27,1.612);sheet(id==Series::E7?Paint:Stripe,1.612,1.67);
        sheet(l.sill,1.67,1.76);sheet(Stripe,1.76,id==Series::E7?1.866:2.018);
        sheet(l.sill,id==Series::E7?1.866:2.018,2.07);
    }else if(id==Series::Bullet800){
        sheet(Paint,1.27,1.737);sheet(Stripe,1.737,1.759);
        sheet(Paint,1.759,1.874);sheet(Stripe,1.874,1.962);sheet(Paint,1.962,2.07);
    }else if(id==Series::E233){
        sheet(Body,1.27,1.38);
        sheet(Stripe,1.38,1.566);
        sheet(Paint,1.566,1.775);
        sheet(Body,1.775,2.07);
        // Pressed sill and two shallow reveals at the lower body seam.
        m.box(Alloy,{x,y+sign*.001,1.321},{span,.012,.025});
        m.box(Silver,{x,y+sign*.004,1.291},{span,.014,.009});
        if(entry)for(int side:{-1,1})m.box(Silver,{x+side*.459*span,y+sign*.008,2.273},{.011,.012,1.94});
    }else if(id==Series::Osaka){
        sheet(entry?Paint:Body,1.27,2.07);
        if(entry)m.box(Body,{x,y+sign*.008,1.925},{span,.018,.02});
    }else if(id==Series::JR205){
        sheet(Body,1.27,1.54);sheet(Stripe,1.54,1.599);sheet(Paint,1.599,1.84);sheet(Body,1.84,2.07);
    }else{
        sheet(l.sill,1.27,1.95);sheet(l.line,1.95,2.038);sheet(l.windows,2.038,2.07);
    }
    sheet(id==Series::E8 || id==Series::E3 || id==Series::E7 || id==Series::E6?Stripe:l.windows,3.21,3.32);
    if(id==Series::E233){
        m.box(Alloy,{x,y+sign*.006,3.28},{span,.024,.035});
        if(!entry){
            m.box(Stripe,{x,y+sign*.003,3.225},{span,.011,.025});
            m.box(Paint,{x,y+sign*.003,3.249},{span,.011,.023});
        }
    }
    if(id==Series::JR205 && !entry){
        for(double z:{1.342,1.405,1.471,1.942,1.992,2.042,3.262})
            m.box(Alloy,{x,y+sign*.003,z},{span,.022,.022});
    }
    if(leaf){
        m.box(Rubber,{x,y+sign*.009,1.293},{span,.034,.042});
        m.box(Silver,{x,y+sign*.027,1.306},{span,.035,.011});
        m.box(Alloy,{x,y+sign*.012,3.309},{span,.055,.016});
        m.box(Rubber,{x,y+sign*.019,3.28},{span-.018,.017,.031});
        window(m,x,y,.38,2.64,.8,span,l.windows);
        for(double dx:{-1.,1.})
            m.box(Seal,{x+dx*(span*.5-.007),y-sign*.013,2.29},{.014,.067,2.04});
        // A recessed grip, metal flange and two small fasteners.
        m.box(Rubber,{x,y+sign*.007,2.072},{.079,.018,.161});
        m.box(Alloy,{x,y+sign*.017,2.072},{.049,.014,.136});
        for(double z:{2.024,2.12})m.box(Iron,{x,y+sign*.025,z},{.009,.004,.009});
        if(id==Series::E235){
            // Printed silver fade at the foot of each lime panel. Keep
            // its pattern local to the leaf so it moves with the window.
            for(int r=0;r<6;r++)for(int c=0;c<13;c++){
                double dx=span/13.,w=dx*(.447-.068*r),z=1.351+r*.037;
                double px=x+dx*(c-6.+(r%2?.186:-.046));
                auto dot=[&](double u,double v){return V{px+u*w*sign,y+sign*.003,z+v*w};};
                m.quad(Alloy,dot(-1,0),dot(0,1),dot(1,0),dot(0,-1));
            }
        }
        return;
    }
    if(entry){
        window(m,x,y,.58,2.64,.8,span,l.windows);
        for(double dx:{-.49,.49})m.box(Seal,{x+dx*span,y+sign*.014,2.29},{.022,.021,2.04});
        m.box(Silver,{x+.496,y+sign*.023,2.13},{.046,.032,.28});
    }else if(windows){
        double interval=spec.commuter()?1.68:id==Series::Doctor?2.34:id==Series::E259?2.03:id==Series::KiHa40?1.12:1.38;
        if(spec.scenic())interval=id==Series::Rapit?1.51:id==Series::Saphir?2.41:2.04;
        if(spec.category()==Group::Luxury && !spec.splitLevel())interval=2.28;
        if(spec.fiveAcross())interval=1.04;
        int n=std::max(1,int(span/interval+.38));
        double size=spec.commuter()?1.67:id==Series::Doctor?.56:id==Series::E259?1.94:id==Series::E7?.78:.99;
        for(int i=0;i<n;i++){
            double cx=-front-(i+.5)*span/n;
            if(spec.scenic() && id!=Series::Rapit)size=interval-.15;
            if(id==Series::Skyliner)size=1.476;
            if(spec.fiveAcross())size=.706;
            const bool sliding=id==Series::KiHa40 || id==Series::JNR103 || id==Series::JNR201 || id==Series::JR205;
            double opening=std::min(size,span/n-.186);
            window(m,cx,y,opening,2.64,id==Series::Skyliner?.722:spec.conventional()?.957:id==Series::Jet500?.624:.752,span/n,l.windows,.57,
                   id==Series::Rapit?1.:id==Series::Skyliner?.102:sliding?.156:spec.commuter()?.254:.39);
            if(sliding){
                m.box(Silver,{cx,y+sign*.014,2.607},{opening+.061,.031,.029});
                m.box(Alloy,{cx,y+sign*.011,2.127},{opening+.132,.034,.018});
                if(id!=Series::KiHa40)m.box(Alloy,{cx,y,2.629},{.023,.04,.962});
            }
            if(id==Series::Mizukaze){
                for(double z:{2.031,3.229})m.box(Stripe,{cx,y+sign*.015,z},{span/n,.025,.033});
                for(double d:{-.53,.53})m.box(Stripe,{cx+d,y+sign*.012,2.64},{.038,.023,1.15});
            }
            if(!sliding && (id==Series::E233 || id==Series::E235))
                m.box(Alloy,{cx,y,2.673},{std::min(size,span/n-.185),.024,.026});
        }
    }else sheet(l.windows,2.07,3.21);
}
void seat(Model& m,double x,double y) {
    m.box(Iron,{x,y,1.49},{.31,.19,.41});
    m.box(Fabric,{x,y,1.735},{.49,.49,.14});
    m.tube(Fabric,{x+.236,y-.238,1.74},{x+.236,y+.238,1.74},.065,12);
    m.beam(Fabric,{x-.22,y,1.71},{x-.33,y,2.54},.49,.135);
    m.tube(Fabric,{x-.33,y-.195,2.535},{x-.33,y+.195,2.535},.084,12);
    m.box(Linen,{x-.248,y,2.48},{.032,.33,.21});
    for(int side:{-1,1})m.box(Oak,{x,y+side*.25,1.93},{.43,.045,.064});
}
void cockpit(Model& m,const Spec& spec) {
    bool suburban=spec.series==Series::E233;
    const bool upstairs=spec.series==Series::VSE || spec.series==Series::GSE;
    const bool touring=spec.scenic() || spec.series==Series::Sunrise || spec.series==Series::E259;
    double L=spec.nose(),rise=deskRise(spec);
    bool vintage=spec.classic() || spec.series==Series::KiHa40 || spec.series==Series::JNR103 || spec.series==Series::JNR201 || spec.steam() || spec.series==Series::DD51;
    Surface dash=vintage?Moss:suburban?Iron:spec.commuter()?Alloy:Console;
    std::map<Surface,size_t> offsets;
    for(auto& entry:m.meshes)offsets[entry.first]=entry.second.vertices.size();
    if(upstairs){
        m.box(Console,{-L+1.512,0,2.554},{.89,2.408,.351});
    }else m.box(suburban?Zinc:Console,{-L+1.56,0,1.965},{.96,spec.conventional()?2.59:1.976,1.53});
    if(spec.category()==Group::Local || (touring && !upstairs)){
        // Exposed back of the driving desk as seen through the cab glass.
        double x=-L+2.049;
        m.box(Shadow,{x,0,2.359},{.031,2.592,.748});
        for(int i=-1;i<=1;i++){
            m.box(Console,{x+.02,.846*i,2.38},{.042,.818,.657});
            for(int j=0;j<8;j++)
                m.box(Rubber,{x+.044,.846*i,2.427+.03*j},{.014,.626,.014});
        }
    }
    if(touring){
        // A partition above the vestibule and a pair of driver's headrests
        // keep the bright ceiling of the saloon out of the windscreen.
        m.box(Console,{-L-.596,0,3.231},{.094,3.08,.41});
        m.box(Iron,{-L-.542,0,3.074},{.059,3.094,.069});
        for(int k:{-1,1}){
            double y=k*.912;
            m.box(Console,{-L-.597,k*1.145,2.494},{.112,.802,1.075});
            m.box(Rubber,{-L-.528,k*1.017,2.629},{.036,.507,.624});
            m.box(Seal,{-L-.516,k*1.017,2.637},{.034,.454,.565});
            m.tube(Silver,{-L-.29,y,2.285},{-L-.29,y,2.775},.03,8);
            m.box(Rubber,{-L-.281,y,2.862},{.126,.43,.241});
            m.box(Fabric,{-L-.206,y,2.864},{.049,.408,.199});
            m.box(Rubber,{-L+2.087,k*1.237,2.519},{.027,.08,.432});
        }
    }
    m.box(Iron,{-L+1.51,0,2.74},{.91,spec.conventional()?2.45:1.91,.089});
    m.box(dash,{-L+1.14,0,2.68},{.29,2.33,.382});
    m.box(Rubber,{-L+1.184,0,2.884},{.46,2.39,.031});
    m.box(Alloy,{-L+.93,0,2.455},{.63,2.42,.042});
    const V gauge{-L+.937,meterOffset(spec),2.736};
    m.tube(Silver,gauge+V{.01,0,0},gauge+V{.07,0,0},.142,64);
    m.tube(Rubber,gauge+V{.007,0,0},gauge+V{.012,0,0},.134,64);
    // A circular dial sits behind the independent physical needle. The
    // fascia and labels share a material with the three LCD cutouts.
    instrumentFace(m,gauge+V{.006,0,0},.133,896,dialRange(spec)==400?128:384,127.49);
    for(int mark=0;mark<=40;mark++){
        double angle=speedAngle(mark*dialRange(spec)/40./3.6,spec);
        V radial{0,std::sin(angle),std::cos(angle)};
        V center=gauge+V{.004,0,0};
        m.beam(mark>33?RedLight:Light,center+radial*(mark%4?.114:.099),center+radial*.126,.003,.003);
    }
    for(double y:{-.785,-.267,meterOffset(spec)>.5?.22:spec.series==Series::JNR201?.934:.715}){
        double dx=-L+.973;
        if(vintage){
            for(double offset:{-.108,.108}){
                V dial{dx,y+offset,2.724};
                m.tube(Iron,dial+V{-.034,0,0},dial+V{.049,0,0},.102,32);
                m.tube(Alloy,dial+V{-.042,0,0},dial+V{-.033,0,0},.094,32);
                instrumentFace(m,dial+V{-.044,0,0},.089,643,410,95);
                m.beam(Rubber,dial+V{-.05,0,0},dial+V{-.05,.064*std::sin(y*6+offset),.052},.005,.006);
                m.tube(Iron,dial+V{-.055,0,0},dial+V{-.045,0,0},.009,9);
            }
            m.box(Oak,{dx-.037,y,2.547},{.434,.421,.04});
            continue;
        }
        int monitor=y>0?0:y>-.5?1:2;
        double u=double(monitor)*.25;
        auto label=[&](double x,double z,double w,double h,double top,double bottom){
            m.decal(Panel,{x,y+w,z+h},{x,y+w,z-h},{x,y-w,z-h},{x,y-w,z+h},u+.001,top/512.,u+.249,bottom/512.);
        };
        m.box(Seal,{dx+.004,y,2.708},{.065,.467,.303});
        m.box(Rubber,{dx-.026,y,2.708},{.018,.444,.265});
        label(dx-.0352,2.708,.205,.115,1,143);
        for(int side:{-1,1}){
            m.box(Console,{dx-.039,y+.218*side,2.708},{.016,.016,.257});
            m.box(Console,{dx-.039,y,2.708+side*.124},{.016,.443,.018});
            for(int edge:{-1,1}){
                V screw{dx-.049,y+.218*side,2.708+edge*.125};
                m.tube(Alloy,screw,screw+V{.003,0,0},.0036,8);
            }
        }
        label(dx-.029,2.527,.199,.019,169,207);
        for(int j=0;j<5;j++){
            V key{-L+.851,y+.08*j-.16,2.478};
            m.tube(Seal,key,key+V{0,0,.009},.029,12);
            m.tube(Iron,key+V{0,0,.009},key+V{0,0,.021},.024,12);
            m.tube(j==1?RedLight:j==4?Display:Silver,key+V{0,0,.021},key+V{0,0,.027},.019,12);
        }
    }
    if(!vintage){
        // Vents, annunciators, recessed edges and an engraved desk plate.
        for(int i=0;i<14;i++)m.box(Rubber,{-L+.988,-.017,2.562+i*.019},{.019,.071,.007});
        for(int side:{-1,1}){
            for(int i=0;i<5;i++){
                V p{-L+.975,.22+side*.181,2.596+i*.045};
                m.box(Seal,p,{.037,.043,.034});
                m.box(i==2?Display:i==3?Yellow:Iron,p-V{.02,0,0},{.01,.03,.017});
            }
        }
        m.box(Seal,{-L+.824,.213,2.481},{.16,.338,.012});
        m.decal(Panel,{-L+.887,.377,2.488},{-L+.764,.377,2.488},{-L+.764,.05,2.488},{-L+.887,.05,2.488},.001,240./512.,.249,309./512.);
        m.box(Rubber,{-L+.621,0,2.465},{.057,2.394,.072});
        m.box(Silver,{-L+.649,0,2.486},{.008,2.386,.009});
    }
    if(!suburban)for(int k:{-1,1}){
        double y=k>0 && meterOffset(spec)>.5?1.266:k*1.042;
        if(y>1.18)m.box(Alloy,{-L+.935,1.224,2.452},{.647,.306,.051});
        m.box(Seal,{-L+.8,y,2.502},{.32,.19,.08});
        m.tube(Iron,{-L+.8,y,2.53},{-L+.66,y,2.813},.023);
        m.tube(Rubber,{-L+.66,y-.102,2.813},{-L+.66,y+.102,2.813},.038);
    }
    if(spec.category()==Group::Local && !suburban){
        // Vented switch hood and turned-over edges to the instrument shelf.
        for(int k:{-1,1}){
            double y=k*.591;
            m.box(Iron,{-L+1.284,y,2.901},{.168,.845,.009});
            for(int i=-5;i<=5;i++)
                m.box(Seal,{-L+1.281,y+i*.072,2.907},{.121,.044,.006});
            m.box(Alloy,{-L+1.136,k*1.203,2.731},{.317,.042,.31});
        }
        m.box(Iron,{-L+.957,0,2.861},{.012,2.393,.016});
        for(double y:{-.957,.968}){
            m.box(Seal,{-L+.926,y,2.516},{.131,.318,.037});
            for(int j=-2;j<3;j++){
                V at{-L+.912,y+.059*j,2.534};
                m.tube(Alloy,at,at+V{0,0,.025},.02,8);
                m.tube(j==0?Rust:Rubber,at+V{0,0,.023},at+V{0,0,.046},.014,8);
            }
        }
    }
    if(!upstairs)seat(m,-L+.29,suburban?.56:0);
    else{
        m.box(Fabric,{-L-.25,.56,2.216},{.136,.486,.457});
        m.box(Rubber,{-L+.047,.56,2.135},{.456,.494,.124});
    }
    if(rise!=0)for(auto& pair:m.meshes){
        auto& vertices=pair.second.vertices;
        for(size_t i=offsets[pair.first];i<vertices.size();i++)vertices[i].z+=float(rise);
    }
    if(suburban)suburbanCab(m,spec);
}
void pantograph(Model& m,double roof){
    for(int i:{-1,1}){
        double y=.46*i;
        m.tube(Linen,{-13,y,roof-.03},{-13,y,roof+.24},.07);
        m.tube(Iron,{-13,y,roof+.24},{-10.68,y,4.65+(roof-3.81)*.41},.043);
        m.tube(Iron,{-10.68,y,4.65+(roof-3.81)*.41},{-12.78,y,5.24},.035);
        m.tube(Alloy,{-12.8,y,roof+.24},{-10.72,y,4.54+(roof-3.81)*.41},.022);
        m.tube(Iron,{-12.8,.79*i,5.255},{-12.8,1.02*i,5.14},.024);
    }
    m.box(Alloy,{-13,0,roof+.22},{.68,1.22,.105});
    m.tube(Iron,{-12.8,-.8,5.26},{-12.8,.8,5.26},.04);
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
            double h=s.series==Series::E5||s.series==Series::E6?.78:.447;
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
        m.box(Silver,{dx,0,5.257},{.049,1.652,.017});
    }
}

// Untextured train glass uses the spare UV channel for the saloon light.
// Negative U marks passenger panes, with a warmer lamp on older coaches.
// Start after the nose so the cab windscreen and marker lights stay dark.
void saloonGlass(Model& m,const Spec& s,size_t first){
    if(!m.meshes.contains(Glazing))return;
    auto& vertices=m.meshes.at(Glazing).vertices;
    const bool warm=s.steam()||s.category()==Group::Luxury||s.scenic()||s.classic()||s.series==Series::KiHa40;
    for(size_t i=first;i<vertices.size();i++){
        auto& v=vertices[i];
        if(v.z<1.18)continue;
        v.u=warm?-2.f:-1.f;
        double z=v.z;
        if(s.splitLevel())z+=(z<2.46?.832:-.581);
        v.v=float(std::clamp((z-2.021)/1.121,0.,1.));
    }
}
void sizeBody(Model& m,const Spec& spec){
    double scale=spec.halfWidth()/1.65;
    if(scale==1)return;
    for(auto& pair:m.meshes)for(auto& v:pair.second.vertices){
        v.y*=float(scale);
        V n=V{v.nx,v.ny/scale,v.nz}.unit();
        v.nx=float(n.x);v.ny=float(n.y);v.nz=float(n.z);
    }
}
}
Model buildDoor(Spec spec){
    Model m;
    if(spec.steam()){
        m.box(Paint,{0,1.624,1.775},{1.254,.052,1.012});
        window(m,0,1.65,.885,2.798,.798,1.254,Paint,.528);
        m.tube(Stripe,{.489,1.695,1.892},{.489,1.695,2.286},.023);
    }else sidePanel(m,spec,-.625,.625,1,spec.locomotive()?Opening::CrewEntry:Opening::Entry);
    if(!spec.locomotive())saloonGlass(m,spec,0);
    sizeBody(m,spec);
    return m;
}
Model buildPointer(){
    Model m;
    m.box(RedLight,{0,0,.044},{.003,.008,.129});
    m.tube(Silver,{-.007,0,0},{.004,0,0},.014,18);
    return m;
}
Model buildAxle(){
    Model m;
    m.tube(Iron,{0,-1.04,0},{0,1.04,0},.106,18);
    for(double s:{-1.,1.}){
        // Turned tread, flange and dished wheel centre. Radial sections
        // avoid stacking solid end caps over the brake rotor.
        auto radial=[](int n) {return V{std::sin(pi*n/24),0,std::cos(pi*n/24)};};
        auto rim=[&](Surface metal,double y,double r,double end,double radius){
            auto pt=[&](int k,double j,double a){return radial(k)*a+V{0,s*j,0};};
            auto normal=[&](int k){return (radial(k)*(end-y)+V{0,s*(r-radius),0}).unit();};
            for(int k=0;k<48;k++){
                auto a=pt(k,y,r),b=pt(k+1,y,r),c=pt(k+1,end,radius),d=pt(k,end,radius);
                auto p=normal(k),q=normal(k+1);
                if(s>0)m.smooth(metal,a,b,c,d,p,q,q,p);
                else m.smooth(metal,d,c,b,a,p,q,q,p);
            }
        };
        rim(Iron,.635,.1,.635,.449);
        rim(Alloy,.635,.449,.655,.452);
        rim(Silver,.655,.452,.671,.432);
        rim(Silver,.671,.432,.788,.428);
        rim(Alloy,.788,.428,.797,.418);
        rim(Alloy,.797,.418,.797,.374);
        rim(Iron,.797,.374,.764,.33);
        rim(Iron,.764,.33,.799,.114);
        m.tube(Alloy,{0,s*.783,0},{0,s*.814,0},.318,36);
        m.tube(Iron,{0,s*.815,0},{0,s*.844,0},.199,24);
        for(int k=0;k<10;++k) {
            V p{.23*std::sin(pi*k/5),s*.813,.23*std::cos(pi*k/5)};
            m.tube(Silver,p,p+V{0,.017*s,0},.018,6);
        }
    }
    return m;
}
namespace {
void vestibule(Model& m,double x,double limit,bool front){
    // Offset passage between the two- and three-seat banks. Keep a clear
    // route through both bulkheads into the middle gangway.
    double sign=front?1.:-1.;
    for(int k:{-1,1}){
        double in=k<0?-.326:.79;
        double y=(in+1.605*k)*.5;
        m.box(Linen,{x,y,2.345},{.066,2*std::abs(in-y),2.15});
        m.box(Alloy,{x,in,2.215},{.084,.035,1.884});
        m.box(Seal,{x,in-k*.019,2.215},{.046,.023,1.881});
        m.box(Console,{x,y,1.336},{.087,2*std::abs(in-y),.135});
    }
    m.box(Linen,{x,.233,3.288},{.084,1.136,.264});
    m.box(Console,{x-sign*.062,.233,3.249},{.124,1.287,.197});
    m.box(Display,{x-sign*.127,.233,3.231},{.006,.524,.019});
    double room=sign*(limit-x);
    if(room<1.51)return;
    double span=std::min(1.886,room-1.);
    if(span<.65)return;
    const double center=x+sign*(span*.5+.14);
    for(int k:{-1,1}){
        const double y=k*1.246;
        for(int d:{-1,1})m.box(Linen,{center+d*(span*.5+.023),y,2.216},{.049,.704,1.895});
        for(double z:{1.409,2.184,2.965}){
            m.box(Blue,{center,y,z},{span,.659,.059});
            m.box(Zinc,{center,k*.919,z+.019},{span,.041,.066});
        }
        int count=int(span/.442);
        for(int i=0;i<count;i++){
            bool high=(i+k)%3==0;
            const double h=high?.613:.482;
            const double s=center+(.5+i)*span/count-span*.5,z=(high?2.253:1.481)+h*.5;
            auto color=(i+k+2)%3==0?Rust:(i%2?Console:Zinc);
            m.box(color,{s,y,z},{.379,.425,h});
            for(int f:{-1,1}){
                m.box(Iron,{s+f*.117,y,z},{.031,.431,h+.004});
                m.box(Rubber,{s+f*.127,y-.136*k,z-h*.5-.019},{.048,.046,.042});
            }
            m.box(Console,{s,y,z+h*.5+.017},{.162,.054,.036});
        }
    }
}
void bench(Model& m,double x,double span,int sign,Seating* seats){
    double y=1.276*sign;
    m.box(Iron,{x,y,1.461},{span,.564,.36});
    int count=std::max(2,int(span/.504));
    for(int i=0;i<count;i++){
        double p=x-span*.5+(i+.5)*span/count;
        if(seats)seats->push_back({{p,y,1.778},-sign*pi*.5});
        m.box(Fabric,{p,y,1.698},{span/count-.01,.598,.16});
        m.beam(Fabric,{p,sign*1.54,1.73},{p,sign*1.58,2.131},span/count-.01,.111);
        m.tube(Fabric,{p-.48*span/count,sign*.99,1.69},{p+.48*span/count,sign*.99,1.69},.073,10);
        m.tube(Iron,{p,sign*.84,3.083},{p,sign*.84,2.792},.016,6);
        auto ring=[&](int k){return V{p+.096*std::sin(k*pi/7),sign*.84,2.692+.096*std::cos(k*pi/7)};};
        for(int k=0;k<14;++k)m.tube(Linen,ring(k),ring(k+1),.015,5);
    }
    m.tube(Silver,{x-span*.5,sign*.84,3.083},{x+span*.5,sign*.84,3.083},.024);
    for(int k:{-1,1}){
        double a=x+k*(span*.5-.049);
        m.tube(Silver,{a,sign*.917,1.29},{a,sign*.917,3.38},.024);
        m.box(Linen,{a,sign*1.266,1.772},{.044,.635,.947});
    }
}
void splitCoach(Model& m,const Spec& spec,int sign,double height,Seating* seats){
    bool sleeper=spec.series==Series::Sunrise;
    double span=spec.length()-4.6,y=sign*1.65,x=-spec.length()*.5;
    auto panel=[&](Surface mat,double bot,double top){
        m.box(mat,{x,y-sign*.025,(bot+top)/2},{span,.05,top-bot});
    };
    Surface top=sleeper?Paint:Body,bottom=sleeper?Body:Paint;
    panel(bottom,.905,1.07);panel(bottom,2.07,2.43);panel(Stripe,2.43,2.518);
    panel(top,2.518,2.774);panel(top,3.774,height-.36);
    int n=splitRows(spec);
    for(int i=0;i<n;++i){
        double cx=-2.3-(i+.5)*span/n;
        window(m,cx,y,sleeper?.78:1.04,1.57,.711,span/n,bottom,.50);
        window(m,cx,y,sleeper?.86:1.04,3.274,.758,span/n,top,.5);
        if(sleeper){
            m.box(Oak,{cx-span/n*.48,sign*.985,2.48},{.052,1.17,3.16});
            for(double z:{1.24,2.944}){
                m.box(Linen,{cx,sign*1.12,z},{span/n-.128,.812,.126});
                m.box(Fabric,{cx,sign*1.12,z+.079},{.789,.812,.086});
            }
        }else for(double z:{1.154,2.875}){
            if(seats)for(double offset:{.767,1.28})seats->push_back({{cx,sign*offset,z+.0815},0});
            m.box(Fabric,{cx,sign*1.022,z},{.49,1.055,.163});
            m.box(Fabric,{cx-.26,sign*1.022,z+.291},{.107,1.055,.663});
            m.box(Linen,{cx-.201,sign*1.022,z+.526},{.018,.95,.18});
        }
    }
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
void roofEquipment(Model& m,const Spec& s,Car role,double h,bool collector){
    double length=s.length();
    if(s.series==Series::SevenStars){
        // Low-profile air conditioning banks on the sleeping cars.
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
    if(s.series==Series::Doctor){
        for(double x:{-13.,-18.}){
            m.box(Paint,{x,0,h+.166},{2.56,1.42,.415});
            m.box(Seal,{x+.967,0,h+.228},{.672,1.457,.177});
            for(int k:{-1,1})m.tube(Seal,{x,k*.453,h+.392},{x,k*.453,h+.575},.115,12);
        }
    }else if(s.conventional()){
        airUnit(m,s.scenic()?-8.6:-6.23,h,2.77);
        if(role!=Car::Coach)airUnit(m,-length+.214*length,h,2.77);
    }else if(s.series==Series::Zero){
        for(int k=0;k<4;++k)airUnit(m,-9-k*3.58,h,2.71);
    }
    if(s.series==Series::Ginza || s.series==Series::Osaka || s.series==Series::Mizukaze)return;
    if(collector && (role==Car::Coach || (role==Car::Lead && s.cars==2))){
        // Keep the collector over a full-height roof on short formations.
        Model rig;
        if(s.conventional() || s.classic() || s.series==Series::Bullet100)pantograph(rig,h);
        else expressCollector(rig,s,h);
        double dx=s.series==Series::Doctor?4.4:role==Car::Lead?-6.5:0.;
        for(auto& pair:rig.meshes){
            auto& dest=m.meshes[pair.first];
            uint32_t base=uint32_t(dest.vertices.size());
            for(auto v:pair.second.vertices){v.x+=float(dx);dest.vertices.push_back(v);}
            for(auto i:pair.second.indices)dest.indices.push_back(i+base);
        }
    }
}

// Flush access panels in the outer fairing. Use the actual cross-section
// of the sill, including the two-storey coaches, for every vent slat.
void bulletFairings(Model& m,const Spec& s,double start,bool split,int sign){
    const double sill=split?.905:1.27,depth=split?.31:.98;
    auto at=[&](double x,double z,double gap=.008){
        double r=std::clamp((sill-z)/depth,0.,1.);
        double y=1.65*std::pow(1.-r*r,1./6.);
        return V{-x,sign*(y+gap),z};
    };
    double top=sill-.014,bottom=split?.701:.525;
    double run=s.length()-start;
    int bays=std::max(1,int(run/1.674+.5));
    const double pitch=run/bays;
    m.box(Iron,{-start-run*.5,sign*1.651,top+.013},{run,.013,.014});
    for(int i=0;i<bays;i++){
        double x=start+pitch*i,mid=x+pitch*.5;
        for(int k=0;k<7;k++){
            double a=std::lerp(bottom,top,k/7.),b=std::lerp(bottom,top,(k+1)/7.);
            m.quad(Iron,at(x,a),at(x+.011,a),at(x+.011,b),at(x,b));
        }
        for(double y:{mid-.346*pitch,mid+.346*pitch}){
            m.quad(Alloy,at(y-.057,top-.081),at(y+.057,top-.081),at(y+.057,top-.053),at(y-.057,top-.053));
            m.quad(Iron,at(y-.044,top-.073,.012),at(y+.044,top-.073,.012),at(y+.044,top-.062,.012),at(y-.044,top-.062,.012));
        }
        // The truck covers are continuous. Only the equipment bay is
        // louvred, leaving a gap for the power and brake isolators.
        if(split || mid<6.74 || mid>s.length()-6.23 || i%5>2)continue;
        double w=pitch*(i%5==2?.207:.348);
        auto vent=[&](double z,double h){return at(mid+w,z,h);};
        const V across{2*w,0,0};
        for(int k=0;k<9;k++){
            double z=.671+.043*k;
            V a=vent(z,.009),b=vent(z+.043,.009);
            m.quad(Shadow,a,a+across,b+across,b);
            V c=vent(z+.017,.023);
            m.quad(Alloy,c,c+across,b+across,b);
        }
    }
}
void cabHatch(Model& m,const Spec& s,int k){
    const double y=k*1.663,x=-s.nose()-.454;
    m.box(Iron,{x,y,3.181},{.706,.011,.014});
    for(int side:{-1,1}){
        m.box(Iron,{x+side*.347,y,2.228},{.011,.012,1.919});
        m.box(Alloy,{x+side*.332,y+.002*k,2.228},{.012,.013,1.912});
    }
    // Slender quarter light in the driver's hatch, with a raised gasket.
    auto corner=[&](int j,double border,double out){
        double t=j*pi/16.;
        auto radius=[&](double a){return std::copysign(std::pow(std::abs(a),.547),a);};
        return V{x+(.124+border)*radius(std::cos(t)),y+out*k,2.677+(.344+border)*radius(std::sin(t))};
    };
    for(int j=0;j<32;j++){
        auto ring=[&](Surface mat,double a,double b,double hi,double lo){
            m.quad(mat,corner(j,a,hi),corner(j+1,a,hi),corner(j+1,b,lo),corner(j,b,lo));
        };
        ring(Silver,.022,.015,-.008,.013);
        ring(Rubber,.015,0,.014,.01);
        m.triangle(Seal,{x,y+k*.01,2.677},corner(j,0,.01),corner(j+1,0,.01));
    }
    m.box(Seal,{x+.247,y+.007*k,2.074},{.079,.017,.147});
    m.box(Silver,{x+.256,y+.018*k,2.074},{.034,.021,.119});
    m.box(Iron,{x,y,1.269},{.68,.028,.029});
    m.box(Silver,{x,y+.017*k,1.272},{.659,.015,.015});
    // An amber door-status lens, recessed into the header.
    m.box(Alloy,{x-.38,y+k*.004,3.223},{.14,.031,.065});
    m.box(Rubber,{x-.38,y+k*.024,3.223},{.11,.014,.037});
    m.box(Yellow,{x-.38,y+k*.035,3.223},{.078,.013,.022});
}

void bodyProfile(Model& m,const Spec& s,double L,double h,bool split){
    auto f=scheme(s.series);
    double span=s.length()-L;
    auto edge=[&](int j,bool top){
        if(top)return coachRim(-L,h,j,s.steam()||s.series==Series::SevenStars);
        double a=j*pi/48;
        double y=1.65*std::cos(a);
        double z=std::sqrt(std::max(0.,1.-std::pow(y/1.65,6)));
        double rim=split?.905:1.27;
        return V{-L,y,rim+(s.conventional()?-.337:split?-.31:-.98)*z};
    };
    for(bool top:{false,true})for(int i=0;i<48;++i){
        V a=edge(i,top),b=edge(i+1,top),d{-span,0,0};
        if(!top)std::swap(a,b);
        m.quad(top?f.roof:f.skirt,a,a+d,b+d,b);
    }
    if(!split){
        for(int k:{-1,1}) {
            double gap=h-.36-3.32;
            if(s.series==Series::Sunrise){
                auto top=[&](double a,double b,Surface mat){
                    m.box(mat,{-(a+b)*.5,k*1.623,3.32+gap*.5},{b-a,.054,gap});
                };
                top(L,L+.97,Body);
                top(L+.97,L+2.23,Paint);
                top(s.length()-2.1,s.length(),Paint);
                m.box(Paint,{-L-span*.5,k*1.66,.986},{span,.024,.14});
            }else if(s.series==Series::E259){
                m.box(Paint,{-L-span/2,k*1.623,3.466},{span,.054,.292});
                m.box(Body,{-L-span/2,k*1.623,3.612+(gap-.292)*.5},{span,.054,gap-.292});
            }else m.box(f.roof,{-L-span/2,k*1.623,3.32+gap*.5},{span,.054,gap});
            if(s.conventional())m.box(f.skirt,{-L-span/2,k*1.621,1.095},{span,.056,.35});
        }
    }
}
void skirtPanels(Model& m,const Spec& spec,int k,bool cab){
    const bool red=spec.series==Series::GSE;
    const Surface metal=red?Alloy:Paint;
    // A continuous sill bridges the wheel openings. Between the bogies
    // the individual doors turn under the floor, over the traction boxes.
    double length=spec.length(),start=spec.bogieInset()+1.948;
    double span=length-start*2;
    int n=std::max(1,int(span/1.285));
    const double y=k*1.651,step=span/n;
    const double startRail=cab?-express::Hull(spec).point(1.65,1.062).x:0.;
    m.box(Iron,{-(length+startRail)*.5,y,1.022},{length-startRail,.024,.093});
    m.box(Silver,{-(length+startRail)*.5,y,1.069},{length-startRail,.031,.027});
    for(int j=0;j<n;j++){
        double x=-start-j*step,mid=x-step*.5;
        auto point=[&](double dx,double t,double proud=0.){
            return V{mid+dx*(step-.016)*.5,y-k*(.082*t+.163*t*t-proud),.993-.606*t};
        };
        for(int i=0;i<5;i++){
            double a=i*.2,b=(i+1)*.2;
            m.quad(metal,point(1,a),point(-1,a),point(-1,b),point(1,b));
        }
        m.box(Iron,{x,y-k*.121,.705},{.038,.108,.582});
        m.box(Iron,{mid,y-k*.324,.391},{step,.146,.048});
        for(int side:{-1,1}){
            V p{mid+side*.371*step,y-k*.014,.864};
            m.box(Iron,p,{.076,.016,.036});
            m.box(Silver,p+V{0,k*.008,0},{.054,.019,.018});
        }
        if(j==2 || j==n-2){
            for(int v=0;v<6;v++){
                double t=.393+.068*v;
                m.quad(Iron,point(-.682,t,.019),point(.682,t,.019),point(.682,t+.028,.019),point(-.682,t+.028,.019));
            }
        }
    }
}
// Stationary components in the wheelset coordinate system. The journal
// covers, speed pickups and dampers remain fixed as the axles turn.
void truckFrame(Model& m,double cx,double halfSpacing=1.15){
    for(int end:{-1,1}){
        m.box(Iron,{cx+end*.36,0,.612},{.203,1.96,.299});
        m.tube(Iron,{cx+end*.712,-.534,.425},{cx+end*.712,.534,.425},.264,14);
        m.tube(Alloy,{cx+end*.712,-.21,.425},{cx+end*.712,.21,.425},.274,14);
        m.box(Iron,{cx+end*.712,end*.491,.51},{.56,.211,.41});
        m.box(Alloy,{cx+end*.712,end*.491,.723},{.31,.163,.036});
        m.box(Iron,{cx+end*1.474,0,.714},{.108,1.983,.162});
    }
    m.tube(Iron,{cx,0,.58},{cx,0,.931},.228,16);
    for(int k:{-1,1}){
        double y=k*.998;
        m.box(Iron,{cx,y,.528},{1.49,.228,.273});
        m.box(Alloy,{cx,y,.672},{1.28,.254,.028});
        m.tube(Iron,{cx,y,.671},{cx,y,.744},.33,18);
        for(int h=0;h<3;h++)
            m.tube(Rubber,{cx,y,.743+.079*h},{cx,y,.808+.079*h},.283+.023*(h%2),18);
        m.tube(Alloy,{cx,y,.963},{cx,y,.997},.322,18);
        m.tube(Iron,{cx,y,.996},{cx,y,1.04},.187,14);
        for(int end:{-1,1}){
            double x=cx+end*halfSpacing;
            m.beam(Iron,{cx+end*.54,y,.52},{x,y,.761},.188,.199);
            m.box(Iron,{x+end*.067,y,.776},{.761,.208,.179});
            m.box(Alloy,{x,y,.878},{.449,.248,.036});
            m.box(Iron,{x,y,.494},{.36,.26,.315});
            for(int i=0;i<3;i++)
                m.tube(Rubber,{x,y,.564+.047*i},{x,y,.605+.047*i},.151,12);
            m.tube(Iron,{x,k*.87,.43},{x,k*1.147,.43},.177,18);
            m.tube(Alloy,{x,k*1.146,.43},{x,k*1.18,.43},.155,18);
            m.tube(Iron,{x,k*1.18,.43},{x,k*1.196,.43},.091,12);
            // Exact symmetry across the cover. Avoid platform-dependent
            // rounding of sin/cos at multiples of sixty degrees.
            constexpr double z=.124*.86602540378443864676;
            for(V bolt:{V{.124,0,0},V{.062,0,z},V{-.062,0,z},V{-.124,0,0},V{-.062,0,-z},V{.062,0,-z}}){
                V p=V{x,k*1.179,.43}+bolt;
                m.tube(Silver,p,p+V{0,k*.023,0},.017,6);
            }
            m.beam(Alloy,{x,k*1.112,.326},{cx+end*.48,k*1.112,.448},.065,.076);
            m.tube(Iron,{cx+end*.36,k*1.207,.467},{cx+end*.688,k*1.207,.684},.074,10);
            m.tube(Silver,{cx+end*.677,k*1.207,.677},{cx+end*.949,k*1.207,.846},.035,10);
            m.box(Alloy,{x-end*.216,k*1.155,.842},{.112,.201,.114});
            // Pneumatic line over the low point in the side frame.
            auto hose=[&](int j){
                double f=j*.125;
                return V{cx+end*(.23+1.16*f),k*(1.143+.049*std::sin(pi*f)),.669+.205*f+.06*std::cos(2*pi*f)};
            };
            for(int j=0;j<8;j++)m.tube(Rubber,hose(j),hose(j+1),.025,6);
        }
    }
}
// Keep the reservoirs and cabinets between the moving bogies. The pipes
// and braces hang from the body, so they rise with it in the workshop.
void suburbanEquipment(Model& m,const Spec& s){
    const double span=s.length()-10.,y=s.halfWidth()-.259;
    const double bay=span/6.;
    for(int side:{-1,1}){
        const double wall=side*y;
        m.box(Iron,{-s.length()*.5,wall,.963},{span+.137,.093,.142});
        for(int i=0;i<6;i++){
            double x=-5.-(i+.5)*bay;
            if(i==(side<0?1:4)){
                // Steel air tank with clamps and a pipe to the brake unit.
                V a{x-.42*bay,wall*.762,.61},b{x+.42*bay,wall*.762,.61};
                m.tube(Iron,a,b,.221,14);
                for(int k:{-1,1}){
                    V p{x+k*.298*bay,a.y,.61};
                    m.tube(Alloy,p,p+V{.044,0,0},.235,14);
                    m.box(Iron,{p.x+.021,p.y,.905},{.062,.151,.214});
                }
                m.tube(Rubber,a,b+V{bay*.179,0,.18},.043,8);
                m.tube(Iron,a-V{.11,0,0},a,.072,8);
                continue;
            }
            bool inverter=(i==2 || i==5);
            double width=bay-(inverter?.167:.069),height=inverter?.609:i==0?.524:.489;
            double z=.939-height*.5;
            m.box(Iron,{x,side*(y-.472),z},{width,.939,height});
            m.box(Shadow,{x,wall,z},{width-.05,.056,height-.052});
            if(inverter){
                for(int j=0;j<9;j++){
                    double h0=z-.197+j*.047;
                    m.quad(Alloy,{x-.45*width,wall+side*.052,h0},{x+.45*width,wall+side*.052,h0},
                           {x+.45*width,wall+side*.027,h0+.033},{x-.45*width,wall+side*.027,h0+.033});
                }
                for(int k:{-1,0,1})m.box(Iron,{x+k*width*.456,wall+side*.044,z},{.024,.054,height-.022});
            }else{
                for(int k:{-1,1}){
                    double door=x+k*(width-.074)*.25;
                    m.box(Alloy,{door,wall+side*.029,z},{(width-.105)*.5,.033,height-.078});
                    for(double h:{z-.109,z+.112})
                        m.box(Iron,{door+k*width*.19,wall+side*.058,h},{.069,.034,.041});
                    m.box(Rubber,{door-k*.127,wall+side*.048,z+.056},{.135,.012,.05});
                }
            }
            m.box(Iron,{x,wall+side*.023,.909},{width,.117,.038});
        }
    }
}
void bogies(Model& m,const Spec& s,Model& trucks){
    double offset=s.bogieInset();
    for(double cx:{-offset,-s.length()+offset})truckFrame(trucks,cx);
    if(s.freight())return; // The open frame and air tanks belong to the flatcar.
    if(s.commuter()){
        suburbanEquipment(m,s);
        return;
    }
    if(!s.conventional())return; // Shinkansen intakes sit on the outer fairing.
    for(int k:{-1,1}){
        for(double pos=offset+2.8;pos<s.length()-offset-1.9;pos+=1.55){
            double y=1.06;
            m.box(Alloy,{-pos,k*y,.896},{1.52,.025,.49});
            for(int j=0;j<6;j++)m.box(Iron,{-pos,k*(y+.018),.807+j*.045},{1.12,.014,.016});
        }
    }
    for(double p=5.52;p<s.length()-4.41;p+=1.63)m.box(Iron,{-p,0,.678},{1.5,2.048,.598});
}
}
Model buildCar(Spec spec,Car role,CarBuild options){
    const auto [animatedWiper,seats,separateChairs,trucks,collector,oneWay,doors]=options;
    if(seats)seats->clear();
    if(doors){
        *doors={};
        if(role==Car::Lead && !spec.commuter())(*doors)[0]=buildDoor(spec);
    }
    if(role==Car::Lead && spec.steam())return buildSteam(spec);
    if(role==Car::Tail && spec.locomotive() && !(oneWay && spec.series==Series::M250))spec.noseCm=260;
    Model m;
    const bool driving=drivingCab(spec,role,oneWay);
    const bool observation=role==Car::Tail && !driving && !spec.freight();
    // Preserve the seating plan beyond the end vestibule in every mode.
    double L=(driving||observation)?spec.nose():0.,length=spec.length();
    double span=length-L,x=-L-span/2;
    bool split=spec.splitLevel() && role==Car::Coach;
    double h=split?std::max(4.35,spec.roof()):spec.roof();
    bool engine=role==Car::Lead && spec.locomotive();
    bool wagon=spec.freight() && !engine;
    if(engine || wagon){
        if(L){
            bool diesel=engine && spec.series==Series::DD51;
            Spec cab=spec;
            if(diesel)cab.noseCm=240;
            buildNose(m,cab,role==Car::Tail,animatedWiper && engine);
            if(diesel)for(auto& part:m.meshes)for(auto& v:part.second.vertices)v.x-=float(L-cab.nose());
            m.box(Carpet,{-L-.412,0,1.219},{4.011,3.256,.102});
            m.box(Paint,{-L-2.372,0,2.454},{.098,3.201,2.387});
            powerRoof(m,spec);
            for(int k:{-1,1}){
                sidePanel(m,spec,L,L+.971,k,Opening::CrewPanel);
                if(!engine || k<0)sidePanel(m,spec,L+.971,L+2.23,k,Opening::CrewEntry);
                sidePanel(m,spec,L+2.23,L+2.421,k,Opening::CrewPanel);
            }
            cockpit(m,spec);
            if(engine){
                double reach=1.793*1.65/spec.halfWidth();
                m.box(Alloy,{spec.door(),(reach+1.44)*.5,1.245},{1.25,reach-1.44,.045});
            }
        }
        if(engine)powerUnit(m,spec);
        else freightBed(m,spec,L?L+2.43:0.,role==Car::Tail);
        if(engine && (spec.series==Series::EF210 || spec.series==Series::EH500)){
            freightCollector(m,6.081,false);
            freightCollector(m,spec.length()-6.081,false);
        }
        if(spec.series==Series::M250 && role!=Car::Coach)freightCollector(m,5.432,true);
    }else{
        if(driving)buildNose(m,spec,role==Car::Tail,animatedWiper && role==Car::Lead);
        const size_t cabPanes=m.meshes.contains(Glazing)?m.meshes.at(Glazing).vertices.size():0;
        if(observation)observationEnd(m,spec);
        bodyProfile(m,spec,observation?0.:L,h,split);
        if(split){
            for(double z:{.869,2.504})m.box(Carpet,{x,0,z},{span,3.24,.084});
        }else m.box(Carpet,{x,0,1.219},{span,3.25,.102});
        m.box(Linen,{x,0,h-.38},{span,2.78,.059});
        for(int k:{-1,1}){
            if(spec.series==Series::GSE || spec.series==Series::VSE || spec.series==Series::ShikiShima)
                skirtPanels(m,spec,k,L>0.);
            if(!spec.conventional()){
                bulletFairings(m,spec,L,split,k);
                if(L>0)cabHatch(m,spec,k);
            }
            bool active=role==Car::Lead && k==1;
            auto panel=[&](double a,double b,bool glazed,bool entry=false){
                if(spec.commuter() && entry){
                    double center=(a+b)*.5,span=b-a;
                    // Keep the threshold and jambs on the car. On the
                    // reversed cab the platform is on the other local side.
                    double y=1.65*k;
                    for(double edge:{a,b}){
                        m.box(Seal,{-edge,y-.018*k,2.296},{.036,.132,2.048});
                        m.box(Alloy,{-edge,y+.052*k,2.296},{.028,.018,2.048});
                    }
                    m.box(Silver,{-center,y+.017*k,3.334},{span+.126,.093,.034});
                    if(spec.series==Series::E235){
                        m.box(Paint,{-center,y+.003*k,3.402},{span,.019,.104});
                        m.box(Paint,{-center,y-.013*k,3.501},{span,.036,.099});
                    }
                    // Amber door status lens in a small stainless bezel.
                    m.box(Seal,{-b-.091,y+.007*k,3.225},{.111,.027,.063});
                    m.box(Yellow,{-b-.091,y+.023*k,3.225},{.078,.019,.034});
                    m.box(Iron,{-center,y+.009*k,1.264},{span+.074,.124,.037});
                    m.box(Yellow,{-center,y+.057*k,1.284},{span-.06,.024,.006});
                    if(doors && k==(role==Car::Tail?-1:1)){
                        // Every pocket is the same depth. Reverse both
                        // the socket order and the meshes at the far cab.
                        int forward=role==Car::Tail?0:1;
                        sidePanel((*doors)[forward],spec,a,center,k,Opening::Leaf);
                        sidePanel((*doors)[1-forward],spec,center,b,k,Opening::Leaf);
                        return;
                    }
                }
                const auto windows=role==Car::Coach?Opening::Coach:Opening::Passenger;
                sidePanel(m,spec,a,b,k,entry?Opening::Entry:glazed?windows:Opening::Filler);
            };
            if(split){
                splitCoach(m,spec,k,h,seats);
                for(double d:{0.,length-2.3}){
                    panel(d,d+.49,false);panel(d+.49,d+1.81,false,true);panel(d+1.81,d+2.3,false);
                    m.box(Body,{-d-1.15,k*1.624,1.0875},{2.3,.052,.365});
                    m.box(Body,{-d-1.15,k*1.624,3.32+(h-3.68)/2},{2.3,.052,h-3.68});
                }
            }else{
                if(!observation){
                    panel(L,L+.97,false);
                    if(!active || spec.commuter())panel(L+.97,L+2.23,false,true);
                }
                if(spec.commuter()){
                    double start=L+2.23;
                    for(int j=1;j<localEntries(spec);j++){
                        double center=localEntry(spec,role,j);
                        // A solid recess either side conceals the sliding
                        // leaves instead of exposing them behind windows.
                        double pocket=std::min(.688,(center-.66-start)*.21);
                        panel(start,start+pocket,false);
                        panel(start+pocket,center-.66-pocket,true);
                        panel(center-.66-pocket,center-.66,false);
                        bench(m,-(start+center-.66)/2,center-.66-start-.128,k,seats);
                        panel(center-.66,center+.66,false,true);
                        start=center+.66;
                    }
                    panel(start,length,false);
                }else{
                    const auto [front,back,pitch,first,last]=saloon(spec,L);
                    if(spec.fiveAcross()){
                        panel(L+2.23,front,false);
                        if(k==1){
                            vestibule(m,-front,-L-2.23,true);
                            vestibule(m,-back,-length+.2,false);
                        }
                    }
                    panel(front,back,true);
                    if(spec.conventional())panel(back,back+1.24,false,true);
                    panel(spec.conventional()?back+1.24:back,length,false);
                    for(double offset=first;offset<last;offset+=pitch){
                        auto passenger=[&](double y){
                            if(!separateChairs || !seats)seat(m,-offset,k*y);
                            if(seats)seats->push_back({{-offset,k*y,1.805},0});
                        };
                        if(spec.category()==Group::Luxury || spec.scenic()){
                            passenger(1.034);
                            if(spec.category()==Group::Luxury){
                                m.box(Oak,{-offset+.42,k*1.19,1.967},{.246,.571,.052});
                                m.tube(Stripe,{-offset+.42,k*1.317,2.},{-offset+.42,k*1.317,2.28},.018);
                                m.tube(Light,{-offset+.42,k*1.317,2.24},{-offset+.42,k*1.317,2.38},.112,14);
                            }
                        }else if(spec.fiveAcross()){
                            if(L && offset+pitch>back){
                                if(k>0)passenger(1.34);
                            }else{
                                if(k<0)passenger(.31);
                                passenger(.825);passenger(1.34);
                            }
                        }else{passenger(.68);passenger(1.235);}
                    }
                }
                const bool express=!spec.conventional();
                if(spec.series!=Series::Sunrise){
                    m.box(express?Linen:Oak,{x,k*1.31,3.16},{span,.46,.033});
                    m.box(express?Linen:Silver,{x,k*1.09,3.2},{span,.024,.07});
                }
                if(express){
                    m.box(Zinc,{x,k*1.075,3.21},{span,.012,.021});
                    m.box(Light,{x,k*1.115,3.195},{span,.022,.013});
                    m.box(Linen,{x,k*.812,h-.407},{span,.288,.056});
                    m.box(Alloy,{x,0,h-.413},{span,.016,.009});
                }
            }
            m.box(Light,{x,k*.65,h-.42},{span,.076,.023});
        }
        saloonGlass(m,spec,cabPanes);
        if(driving)cockpit(m,spec);
        roofEquipment(m,spec,role,h,collector);
        const bool connected=!spec.locomotive()&&!spec.splitLevel();
        auto endWall=[&](double edge){
            if(!connected){m.box(Linen,{edge,0,2.27},{.08,3.12,2.37});return;}
            for(double y:{-1.02,1.02}){
                m.box(Linen,{edge,y,2.29},{.086,1.105,2.35});
                m.box(Silver,{edge,y*.445,2.25},{.1,.064,2.16});
            }
            m.box(Console,{edge,0,3.39},{.104,.97,.21});
        };
        endWall(-length+.05);
        if(!connected)m.box(Console,{-length+.1,0,2.27},{.04,1.02,2.03});
        if(!L)endWall(-.06);
        if(spec.locomotive()){
            double edge=L?-length:0.;
            m.box(Rubber,{edge,0,2.264},{.083,1.463,2.315});
            m.box(Body,{edge+(L?-.049:.049),0,2.264},{.042,1.201,2.06});
            m.box(Seal,{edge+(L?-.077:.077),0,2.626},{.026,.796,.831});
            for(double y:{-.702,.702})
                m.box(Silver,{edge+(L?-.082:.082),y,2.286},{.038,.04,2.084});
        }
        if(role!=Car::Tail){
            m.box(Iron,{-length-.28,0,.79},{.7,.45,.33});
            if(connected){
                m.box(Alloy,{-length-.28,0,1.22},{.72,1.1,.098});
                m.box(Rubber,{-length-.28,0,3.44},{.72,2.45,.23});
                for(int i=0;i<9;++i)for(int k:{-1,1})
                    m.box(Rubber,{-length-.028-.062*i,k*.88,2.33},{.064,.8+(i%2)*.127,2.54});
            }else for(int i=0;i<9;++i)m.box(Rubber,{-length-.028-.062*i,0,2.33},{.051,2.43+(i%2)*.16,2.62});
        }
        if(role==Car::Lead){
            double reach=1.793*1.65/spec.halfWidth();
            m.box(Alloy,{spec.door(),(reach+1.44)*.5,1.245},{1.25,reach-1.44,.045});
            m.box(Yellow,{spec.door(),reach-.03,1.269},{1.22,.043,.005});
        }
    }
    sizeBody(m,spec);
    if(seats)for(auto& seat:*seats){
        seat.position.y*=spec.halfWidth()/1.65;
        if(role==Car::Tail){
            seat.position.x=-length-seat.position.x;
            seat.position.y*=-1;
            seat.facing+=pi;
        }
    }
    if(engine){
        // Build each frame around its actual wheelset centres, including
        // the shorter wheelbase on the two sections of the EH500.
        const auto gear=mechanism(spec,role);
        for(size_t j=1;j<gear.size();j+=2){
            double a=gear[j-1].x,b=gear[j].x;
            truckFrame(trucks?*trucks:m,(a+b)*.5,std::abs(a-b)*.5);
        }
    }else bogies(m,spec,trucks?*trucks:m);
    auto reverse=[&](Model& part){
        if(role==Car::Tail)for(auto& pair:part.meshes)for(auto& v:pair.second.vertices){
            v.x=-float(length)-v.x;v.y=-v.y;v.nx=-v.nx;v.ny=-v.ny;
        }
    };
    reverse(m);
    if(doors && spec.commuter())for(auto& group:*doors){
        saloonGlass(group,spec,0);
        sizeBody(group,spec);
        reverse(group);
    }
    return m;
}
}
