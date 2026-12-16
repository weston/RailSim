#include "Engines.h"
#include "Morioka.h"
#include "Gangway.h"
#include "CabDetail.h"
#include "Bogie.h"
#include "SevenStars.h"
#include "Kokuden.h"
#include "Ginza.h"
#include "Osaka400.h"
#include "Kiha.h"
#include "Parcels.h"
#include "Koki.h"
#include "Kintaro.h"
#include "Aichi.h"
#include "Kushiro.h"
#include "Ginga.h"
#include "Hito.h"
#include "Swallow.h"
#include "Max.h"
#include "Umekoji.h"
#include "Saloon.h"
#include "Express.h"
#include "NumberPlate.h"
#include "Roof.h"
#include "GranClass.h"
#include "Hayabusa.h"
#include "Supreme.h"
#include "Tsubame.h"
#include "Gunma.h"
#include "Yamaguchi.h"
#include "CarGlass.h"
#include "Seto.h"
#include "Kansai.h"
#include "Odakyu.h"
#include "Vse.h"
#include "Jacobs.h"
#include "Lse.h"
#include "Shima.h"
#include "Hinotori.h"
#include "Narita.h"
#include "Azusa.h"
#include "Sonic.h"
#include "Skyliner.h"
#include "EastI.h"
#include "Laview.h"
#include "Spacia.h"
#include "Saphir.h"
#include "Shiki.h"
#include "Mizukaze.h"
#include <algorithm>
namespace rail {
// A continuous panel with radiused seal and an actual glazed aperture.
void glass::window(Model& m,double x,double y,double width,double z,double h,double span,Surface surround,
                   double band,double exponent,bool inside,bool reveal) {
    constexpr int n=32;
    double side=(y>0?1:-1)*(inside?-1:1);
    auto edge=[&](int i,double offset,double out) {
        // The powers round the corners and amplify even a tiny sin(pi).
        // Pin the quadrants to close the reveal on narrow and wide panes.
        double a=2*pi*i/n;
        const double u=i%(n/2)==n/4?0.:std::cos(a);
        const double v=i%(n/2)==0?0.:std::sin(a);
        return V{x+(width*.5+offset)*std::copysign(std::pow(std::abs(u),exponent),u),y+out*side,
                 z+(h*.5+offset)*std::copysign(std::pow(std::abs(v),exponent),v)};
    };
    auto outside=[&](int i) {
        double a=2*pi*i/n,scale=std::max(std::abs(std::cos(a)),std::abs(std::sin(a)));
        return V{x+span*.5*std::cos(a)/scale,y,z+band*std::sin(a)/scale};
    };
    for(int i=0;i<n;++i){
        m.quad(surround,outside(i+1),outside(i),edge(i,.055,0),edge(i+1,.055,0));
        // On the Hayabusa the roller runs inside the cream reveal,
        // between a chamfered liner and the outer pane.
        if(reveal){
            m.quad(Linen,edge(i+1,.055,0),edge(i,.055,0),edge(i,.009,-.011),edge(i+1,.009,-.011));
            m.quad(Plaster,edge(i+1,.009,-.011),edge(i,.009,-.011),edge(i,.002,-.013),edge(i+1,.002,-.013));
            m.quad(Seal,edge(i+1,.002,-.013),edge(i,.002,-.013),edge(i,0,-.033),edge(i+1,0,-.033));
        }else{
            const double depth=inside?-.033:-.026;
            m.quad(Seal,edge(i+1,.055,0),edge(i,.055,0),edge(i,0,depth),edge(i+1,0,depth));
        }
    }
    if(inside)return;
    for(int i=0;i<n/2;i++) {
        m.quad(Glazing,edge(i,0,-.026),edge(i+1,0,-.026),edge(n-i-1,0,-.026),edge(n-i,0,-.026));
    }
}
namespace {
using glass::window;
struct Livery {Surface roof,windows,sill,line,skirt;};
Livery scheme(Series id){
    switch(id){
        case Series::Gunma:case Series::D51:case Series::C11:case Series::C62:case Series::C57:case Series::C58:
        case Series::Mogul:case Series::Consolidation:return {Iron,Body,Body,Stripe,Body};
        case Series::DD51:case Series::EF210:case Series::Annaka:case Series::EH500:case Series::M250:return {Body,Paint,Paint,Stripe,Body};
        case Series::Tsubasa400:return {Body,Paint,Body,Stripe,Body};
        case Series::Bullet100:return {Body,Paint,Body,Stripe,Iron};
        case Series::Bullet200:return {Body,Paint,Body,Stripe,Paint};
        case Series::Bullet300:case Series::Bullet700:case Series::Bullet800:return {Paint,Paint,Paint,Stripe,Paint};
        case Series::MaxE1:return {Paint,Body,Body,Stripe,Body};
        case Series::E956:return {Paint,Paint,Paint,Stripe,Paint};
        case Series::E926:return {Body,Body,Body,Paint,Body};
        case Series::E8:case Series::E3:return {Paint,Body,Body,Body,Body};
        case Series::E2:return {Body,Body,Paint,Stripe,Paint};
        case Series::JNR103:case Series::JNR201:return {Alloy,Paint,Paint,Paint,Paint};
        case Series::JR205:case Series::Osaka:return {Alloy,Body,Body,Paint,Body};
        case Series::GinzaRetro:case Series::Ginza:return {Stripe,Paint,Paint,Stripe,Paint};
        case Series::Rapit:return {Paint,Paint,Paint,Paint,Paint};
        case Series::GSE:case Series::VSE:case Series::LSE:return {Paint,Paint,Paint,Stripe,Paint};
        case Series::Hinotori:return {Seal,Seal,Paint,Stripe,Paint};
        case Series::Shimakaze:return {Paint,Paint,Body,Stripe,Body};
        case Series::Spacia:case Series::Laview:return {Paint,Paint,Paint,Stripe,Paint};
        case Series::Skyliner:return {Paint,Body,Body,Stripe,Body};
        case Series::Saphir:return {Body,Seal,Paint,Stripe,Paint};
        case Series::ShikiShima:case Series::Mizukaze:case Series::SevenStars:return {Paint,Paint,Paint,Stripe,Paint};
        case Series::E6:return {Paint,Body,Body,Iron,Body};
        case Series::E7:return {Paint,Body,Body,Stripe,Body};
        case Series::N700S:case Series::Doctor:return {Paint,Paint,Paint,Stripe,Paint};
        case Series::Kamome:return {Paint,Paint,Paint,Stripe,Body};
        case Series::RailStar:return {Paint,CabSlate,Paint,Stripe,Iron};
        case Series::Zero:return {Body,Paint,Body,Body,Paint};
        case Series::Nozomi500: case Series::Jet500:return {Body,Paint,Body,Stripe,Body};
        case Series::MaxE4:return {Body,Body,Paint,Stripe,Paint};
        case Series::Loop323:case Series::E235:return {Alloy,Body,Body,Body,Body};
        case Series::Chuo:case Series::E233:return {Alloy,Body,Body,Paint,Body};
        case Series::WhiteSonic:case Series::E353:case Series::E259:return {Body,Seal,Body,Body,Body};
        case Series::KiHa40:return {Alloy,Paint,Paint,Paint,Paint};
        case Series::Sunrise:return {Paint,Paint,Body,Stripe,Body};
        default:return {Paint,Paint,Body,Stripe,Body};
    }
}
enum class Opening { Filler, Passenger, Entry, CrewPanel, CrewEntry, Coach, Leaf, Observer, Facing };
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
constexpr double sideSheetDepth=.054;
void sidePanel(Model& m,const Spec& spec,double front,double back,int sign,Opening kind,
               const RowPlan* layout=nullptr) {
    const bool windows=kind==Opening::Passenger || kind==Opening::Coach ||
                       kind==Opening::Observer || kind==Opening::Facing;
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
    if(id==Series::RailStar && !windows)l.windows=Paint;
    if(id==Series::E259 && !windows)l.windows=Body;
    if(kind==Opening::Coach && id==Series::Spacia)l.windows=Seal;
    if(entry && (id==Series::E235 || id==Series::Osaka))l={Alloy,Paint,Paint,Paint,Paint};
    auto sheet=[&](Surface s,double bottom,double top){
        if(top>bottom)m.box(s,{x,y-sign*sideSheetDepth/2,(bottom+top)*.5},{span,sideSheetDepth,top-bottom});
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
    if(kind==Opening::Filler && !spec.locomotive() && !spec.commuter()){
        // Flush panels cover the back of the exterior bands in the
        // vestibule, especially opposite a pair of open platform doors.
        const bool warm=spec.category()==Group::Luxury;
        const auto liner=warm?Timber:Linen;
        const double wall=y-sign*.067;
        m.box(liner,{x,wall,2.331},{span-.008,.018,2.128});
        m.box(warm?Oak:Alloy,{x,wall-.012*sign,1.352},{span-.008,.017,.166});
        if(spec.mini() && span>.845){
            // A flush service cupboard faces the vestibule. Keep the
            // plate clear of the door return and the saloon bulkhead.
            const bool nearFront=back==spec.length() || (front>0. && front!=spec.nose() && front<=spec.length()*.5);
            const double inset=std::min(.594,span*.5);
            const double at=nearFront?-front-inset:-back+inset;
            const auto finish=id==Series::E8?Oak:Alloy;
            m.box(finish,{at,wall-.019*sign,2.292},{.538,.019,1.493});
            m.box(liner,{at,wall-.031*sign,2.292},{.509,.011,1.465});
            m.box(Iron,{at,wall-.046*sign,2.672},{.386,.017,.373});
            m.box(Shell,{at,wall-.058*sign,2.661},{.354,.013,.327});
            m.box(Stripe,{at,wall-.068*sign,2.778},{.336,.008,.072});
            for(int line=0;line<6;++line){
                double width=line%3==2?.198:.291;
                m.box(Alloy,{at+sign*(width-.291)*.5,wall-.068*sign,2.699-.033*line},{width,.007,.009});
            }
            for(int j=0;j<6;j++)m.box(Iron,{at,wall-.039*sign,1.651+j*.031},{.398,.009,.012});
            m.box(Seal,{at+sign*.176,wall-.043*sign,2.239},{.049,.018,.156});
            m.box(Silver,{at+sign*.176,wall-.056*sign,2.247},{.014,.013,.116});
        }
        if(spec.fiveAcross() && span>.8){
            const double width=std::min(.512,span-.291);
            m.box(Silver,{x,wall-.012*sign,2.362},{width+.031,.018,.77});
            m.box(liner,{x,wall-.024*sign,2.362},{width,.008,.737});
            for(int k=0;k<5;k++)
                m.box(Alloy,{x,wall-.03*sign,2.078+k*.031},{width-.074,.01,.014});
            m.box(Seal,{x+.32*width,wall-.033*sign,2.48},{.036,.01,.134});
            m.box(Alloy,{x+.32*width,wall-.04*sign,2.48},{.01,.011,.106});
        }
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
    if(windows && (id==Series::GSE || id==Series::VSE || id==Series::LSE)){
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
    }else if(id==Series::E956){
        sheet(Paint,1.27,1.358);sheet(Stripe,1.358,1.446);sheet(Paint,1.446,2.07);
        m.box(Stripe,{x,y+sign*.004,3.248},{span,.009,.044});
    }else if(id==Series::Bullet100){
        sheet(Body,1.27,1.95);sheet(Stripe,1.95,2.038);sheet(Body,2.038,2.07);
        m.box(Body,{x,y+sign*.004,2.095},{span,.011,.06});
    }else if(id==Series::Bullet300){
        sheet(Paint,1.27,1.524);sheet(Stripe,1.524,1.882);
        sheet(Paint,1.882,1.937);sheet(Stripe,1.937,1.995);sheet(Paint,1.995,2.07);
    }else if(id==Series::MaxE1){
        sheet(Body,1.27,1.89);sheet(Stripe,1.89,2.059);sheet(Body,2.059,2.07);
    }else if(id==Series::RailStar){
        sheet(Paint,1.27,1.832);
        sheet(windows?Stripe:Paint,1.832,2.07);
    }else if(id==Series::Kamome){
        sheet(Paint,1.27,1.771);
        sheet(entry?Paint:Stripe,1.771,1.813);
        sheet(Paint,1.813,2.07);
    }else if(id==Series::N700S || id==Series::Doctor || id==Series::E7 || id==Series::Bullet700){
        sheet(l.sill,1.27,1.612);sheet(id==Series::E7?Paint:Stripe,1.612,1.67);
        sheet(l.sill,1.67,1.76);sheet(Stripe,1.76,id==Series::E7?1.866:2.018);
        sheet(l.sill,id==Series::E7?1.866:2.018,2.07);
    }else if(id==Series::Bullet800){
        sheet(Paint,1.27,1.7925);sheet(Stripe,1.7925,1.8655);sheet(Paint,1.8655,2.07);
    }else if(spec.bodySeries()==Series::E233){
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
    sheet(id==Series::RailStar?Paint:id==Series::Bullet100 || firstHikari(spec)?Body:
        id==Series::E8 || id==Series::E3 || id==Series::E7 || id==Series::E6?Stripe:l.windows,3.21,3.32);
    if(spec.bodySeries()==Series::E233){
        m.box(Alloy,{x,y+sign*.006,3.28},{span,.024,.035});
        if(shonan(spec) || chuo(spec)){
            if(!entry)m.box(Stripe,{x,y+sign*.006,3.355},{span,.017,.141});
        }else if(!entry){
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
        if(citySet(spec)){
            // Inside the pocket door, stainless around the glazing and
            // a narrow band at the kick plate. All of it moves as a unit.
            window(m,x,y-.059*sign,.38,2.64,.8,span,Shell,.57,.39,true);
            m.box(Shell,{x,y-.059*sign,1.693},{span-.03,.009,.754});
            m.box(Alloy,{x,y-.067*sign,1.404},{span-.03,.011,.16});
            m.box(Shell,{x,y-.059*sign,3.25},{span-.03,.009,.08});
            for(int k:{-1,1})
                m.box(Iron,{x+k*.211,y-.067*sign,2.066},{.033,.015,.132});
            if(shonan(spec) || chuo(spec))m.box(Yellow,{x,y-sign*.066,1.561},{span-.036,.008,.047});
        }
        return;
    }
    if(entry){
        window(m,x,y,.58,2.64,.8,span,l.windows);
        if(!spec.locomotive()){
            // A pale inside lining covers the back of the exterior
            // paint all the way around the glazed opening.
            auto lining=spec.category()==Group::Luxury?Timber:Linen;
            double wall=y-sign*.059;
            window(m,x,wall,.58,2.64,.8,span,lining,.57,.39,true);
            m.box(lining,{x,wall,1.67},{span-.012,.008,.80});
            m.box(lining,{x,wall,3.265},{span-.012,.008,.11});
            m.box(Alloy,{x,wall-.007*sign,1.368},{span-.025,.009,.174});
            m.box(Seal,{x+.474,wall-.007*sign,2.263},{.061,.007,.302});
            m.box(Silver,{x+.474,wall-.012*sign,2.269},{.026,.009,.263});
        }
        for(double dx:{-.49,.49})m.box(Seal,{x+dx*span,y+sign*.014,2.29},{.022,.021,2.04});
        m.box(Silver,{x+.496,y+sign*.023,2.13},{.046,.032,.28});
    }else if(windows){
        if(!spec.locomotive()){
            m.box(Linen,{x,y-sign*.059,1.67},{span,.008,.8});
            m.box(Alloy,{x,y-sign*.065,2.054},{span,.016,.039});
        }
        if(shonan(spec) || chuo(spec)){
            window(m,x,y,span-.17,2.64,.974,span,Body,.57,.188);
            window(m,x,y-.059*sign,span-.17,2.64,.974,span,Shell,.57,.188,true);
            if(span>1.8){
                const int n=kind==Opening::Facing?2:1;
                for(int i=0;i<n;i++){
                    const double cx=x+span*((i+1.)/(n+1.)-.5);
                    m.box(Seal,{cx,y-.026*sign,2.64},{.045,.053,.987});
                    m.box(Alloy,{cx,y-.003*sign,2.64},{.021,.017,.979});
                }
            }
            return;
        }
        if(yamanote(spec)){
            // A narrow centre post between the large door pockets.
            // The converted trailer also has a second end window.
            int count=span>1.73?2:1;
            double pitch=span/count;
            for(int i=0;i<count;i++){
                const double x=-front-pitch*(i+.5);
                window(m,x,y,pitch-.154,2.645,.958,pitch,Body,.575,.193);
                window(m,x,y-.059*sign,pitch-.154,2.645,.958,pitch,Shell,.575,.193,true);
            }
            return;
        }
        if(layout){
            // One wide opening per pair of rows. Single panes serve
            // the odd last row and the Green Car in J70.
            for(int i=0;i<layout->rows;){
                const bool early=firstHikari(spec);
                int rows=kagayakiSet(spec) || spec.hayabusa() || spec.bodySeries()==Series::N700S || spec.comfortSeries() || spec.set500() ||
                         layout->mini || layout->swivel || (layout->green && !early)?1:std::min(2,layout->rows-i);
                double pitch=rows*layout->pitch;
                double width=pitch-(rows==2?.376:layout->green?.48:.391);
                const bool v9=grandHikariSet(spec);
                if(spec.comfortSeries() || spec.kamome()){
                    const double mid=-front-pitch*.5;
                    const double w=spec.k47()?std::min(pitch-.194,layout->green?.804:.712):
                                   spec.j21()?std::min(pitch-.232,layout->green?.767:.718):
                                   spec.c37() || spec.railStar()?std::min(pitch-.223,layout->green?.846:.779):layout->green?.64:.5;
                    window(m,mid,y,w,2.64,.516,pitch,l.windows,.57,.498);
                    window(m,mid,y-.059*sign,w,2.64,.516,pitch,Plaster,.57,.498,true,true);
                    m.box(Plaster,{mid,y-.059*sign,3.265},{pitch,.009,.111});
                    m.box(Silver,{mid,y-.081*sign,2.345},{pitch,.047,.024});
                }else if(spec.hayabusa()){
                    const double mid=-front-pitch*.5;
                    const double w=layout->suite?.588:.566;
                    window(m,mid,y,w,2.64,.507,pitch,Paint,.57,.37);
                    window(m,mid,y-.059*sign,w,2.64,.507,pitch,Linen,.57,.37,true,true);
                    m.box(Linen,{mid,y-.059*sign,3.265},{pitch,.009,.111});
                    m.box(Plaster,{mid,y-.096*sign,2.348},{pitch,.089,.042});
                }else if(spec.set500()){
                    const double mid=-front-pitch*.5;
                    const double w=std::min(.641,pitch-.174);
                    window(m,mid,y,w,2.64,.635,pitch,Paint,.57,.243);
                    window(m,mid,y-.059*sign,w,2.64,.635,pitch,Linen,.57,.243,true);
                    m.box(Linen,{mid,y-.059*sign,3.265},{pitch,.009,.111});
                    m.box(Alloy,{mid,y-.079*sign,2.249},{pitch,.051,.021});
                }else if(layout->mini){
                    const double mid=-front-pitch*.5;
                    const double w=spec.l3()?.634:spec.series==Series::E3?.509:spec.series==Series::E8?.421:.455;
                    const double h=spec.l3()?.641:spec.series==Series::E3?.673:.559;
                    window(m,mid,y,w,2.64,h,pitch,Body,.57,.339);
                    window(m,mid,y-.059*sign,w,2.64,h,pitch,Linen,.57,.339,true);
                    m.box(Linen,{mid,y-.059*sign,3.265},{pitch,.009,.11});
                    m.box(Silver,{mid,y-.059*sign,2.209},{pitch,.032,.020});
                }else if(layout->swivel){
                    const double mid=-front-pitch*.5;
                    window(m,mid,y,.638,2.64,.79,pitch,Paint,.57,.373);
                    window(m,mid,y-.059*sign,.638,2.64,.79,pitch,Linen,.57,.373,true);
                    m.box(Linen,{mid,y-sign*.059,3.266},{pitch,.009,.111});
                }else if(kagayakiSet(spec)){
                    const double mid=-front-pitch*.5;
                    const double w=layout->suite?.804:layout->green?.728:.671;
                    window(m,mid,y,w,2.64,.681,pitch,Body,.57,.332);
                    window(m,mid,y-.059*sign,w,2.64,.681,pitch,Linen,.57,.332,true);
                    m.box(Linen,{mid,y-sign*.059,3.266},{pitch,.009,.111});
                    m.box(Silver,{mid,y-sign*.074,2.219},{pitch,.051,.016});
                }else if(early){
                    // The wide panes of the original 0 Series span two
                    // seat pitches even in the first-class coaches.
                    width=std::min(pitch-.211,rows==1?.64:layout->green?1.87:1.46);
                    double mid=-front-pitch*.5;
                    window(m,mid,y,width,2.64,.736,pitch,Paint,.57,.286);
                    window(m,mid,y-.059*sign,width,2.64,.736,pitch,Linen,.57,.286,true);
                    m.box(Alloy,{mid,y-sign*.092,2.221},{pitch,.102,.025});
                    m.box(Linen,{mid,y-sign*.059,3.265},{pitch,.008,.111});
                }else window(m,-front-pitch*.5,y,width,2.64,v9?.749:.671,pitch,v9?Paint:Body,.57,.277);
                front+=pitch;i+=rows;
            }
            return;
        }
        if(hasTestPanels(spec) && kind==Opening::Coach)return;
        if(id==Series::Doctor){
            // A row of equipment stations in car 1, an isolated window
            // followed by a much closer row in the observation saloon.
            const bool rear=kind==Opening::Observer;
            const int count=rear?11:kind==Opening::Coach?8:7;
            const double pitch=span/(count+(rear?2.2:1.28));
            for(int i=0;i<count;i++){
                double width=pitch*(rear && !i?2.2:1.);
                window(m,-front-width*.5,y,std::min(.656,width-.153),2.64,.598,width,Paint,.57,.34);
                front+=width;
            }
            m.box(Paint,{-(front+back)*.5,y-sign*.027,2.64},{back-front,.054,1.14});
            return;
        }
        double interval=spec.commuter()?1.68:id==Series::E259?2.03:id==Series::KiHa40?1.12:1.38;
        if(spec.scenic())interval=id==Series::Rapit?1.51:id==Series::Saphir?2.41:2.04;
        if(spec.category()==Group::Luxury && !spec.splitLevel())interval=2.28;
        if(spec.fiveAcross())interval=1.04;
        if(id==Series::E956)interval=1.237;
        int n=std::max(1,int(span/interval+.38));
        double size=spec.commuter()?1.67:id==Series::E259?1.94:id==Series::E7?.78:.99;
        for(int i=0;i<n;i++){
            double cx=-front-(i+.5)*span/n;
            if(spec.scenic() && id!=Series::Rapit)size=interval-.15;
            if(id==Series::Skyliner)size=1.476;
            if(spec.fiveAcross())size=.706;
            if(id==Series::E956)size=.587;
            const bool sliding=id==Series::KiHa40 || id==Series::JNR103 || id==Series::JNR201 || id==Series::JR205;
            double opening=std::min(size,span/n-.186);
            window(m,cx,y,opening,2.64,id==Series::Skyliner?.722:spec.conventional()?.957:spec.bodySeries()==Series::Jet500?.624:.752,span/n,l.windows,.57,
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
            if(!sliding && spec.suburban())
                m.box(Alloy,{cx,y,2.673},{std::min(size,span/n-.185),.024,.026});
        }
    }else sheet(l.windows,2.07,3.21);
}
void seat(Model& m,double x,double y,Surface covering=Fabric) {
    m.box(Iron,{x,y,1.49},{.31,.19,.41});
    m.box(covering,{x,y,1.735},{.49,.49,.14});
    m.tube(covering,{x+.236,y-.238,1.74},{x+.236,y+.238,1.74},.065,12);
    m.beam(covering,{x-.22,y,1.71},{x-.33,y,2.54},.49,.135);
    m.tube(covering,{x-.33,y-.195,2.535},{x-.33,y+.195,2.535},.084,12);
    m.box(Linen,{x-.248,y,2.48},{.032,.33,.21});
    for(int side:{-1,1})m.box(Oak,{x,y+side*.25,1.93},{.43,.045,.064});
}
// A dark equipment wall behind the driving seat shields the glass from
// saloon light. Keep the central passage open through both cab cars. The
// Max sets have their own taller end wall at the split-level landing.
void cabBulkhead(Model& m,const Spec& spec,bool rear){
    const double depth=cabLining(spec,rear);
    const double x=-spec.nose()-depth;
    const Surface finish=linearSpeedometer(spec)?CabGreen:Console;
    // Carry the floor forward from the cylindrical body under the chair
    // and footrest. Stop the bright saloon ceiling at the partition.
    const double under=1.11+spec.deskAdvance();
    m.box(Carpet,{-spec.nose()+under*.5,0,1.22},{under,2.71,.10});
    const double lining=x+depth*.5;
    m.box(finish,{lining,0,3.413},{depth,3.145,.031});
    for(int k:{-1,1}){
        const double y=k*1.035;
        if(!spec.eastI() || rear)m.box(finish,{lining,k*1.553,2.345},{depth,.022,2.148});
        else m.box(finish,{x+.063,k*1.553,2.345},{.126,.022,2.148});
        m.box(finish,{x,y,2.345},{.066,1.112,2.15});
        m.box(Linen,{x-.039,y,2.345},{.012,1.111,2.15});
        m.box(Iron,{x,k*.479,2.218},{.081,.044,1.893});
        m.box(Seal,{x,k*.455,2.218},{.064,.014,1.893});
        m.box(Alloy,{x-.057,y,1.335},{.025,1.111,.13});
        // Two inset instrument lockers. The handles face the cab.
        m.box(Seal,{x+.035,y,2.434},{.016,.878,1.58});
        m.box(finish,{x+.045,y,2.434},{.012,.861,1.561});
        const auto pull=V{x+.084,k*.681,2.286};
        m.tube(Alloy,pull,pull+V{0,0,.166},.011,8);
        for(double z:{0.,.166})
            m.tube(Alloy,pull+V{0,0,z},pull+V{-.035,0,z},.011,8);
        for(int n=0;n<5;n++)
            m.box(Shadow,{x+.052,y,3.011+n*.029},{.004,.603,.015});
        // Recessed metal handhold beside the entrance, on the
        // vestibule face. Leave the platform door's full width clear.
        m.box(Seal,{x-.047,k*.594,2.243},{.006,.119,.537});
        m.tube(Silver,{x-.077,k*.594,1.982},{x-.077,k*.594,2.506},.017,10);
        for(double z:{1.99,2.498})
            m.tube(Alloy,{x-.077,k*.594,z},{x-.041,k*.594,z},.021,8);
    }
    m.box(finish,{x,0,3.287},{.066,.961,.266});
    m.box(Linen,{x-.039,0,3.287},{.012,.961,.266});
    m.box(Seal,{x,0,3.164},{.088,.944,.032});
    m.box(Alloy,{x-.055,0,3.272},{.027,.583,.092});
    m.box(Iron,{x-.071,0,3.272},{.008,.556,.067});
}
void cityBulkhead(Model& m,const Spec& s){
    const double x=-s.nose()-.691;
    // Build in the side-window frame, then turn the glazed partition
    // across the end of the saloon. The crew door is off-centre.
    Model bulk;
    window(bulk,0,.006,.884,2.667,.827,1.134,Shell,.771,.16);
    window(bulk,-.926,.006,.389,2.667,.827,.716,Shell,.771,.187);
    m.mount(bulk,{{x,0,0},{0,1,0},{-1,0,0}});
    m.box(Shell,{x+.017,1.083,2.359},{.05,1.032,2.159});
    m.box(Shell,{x+.017,-1.446,2.359},{.05,.323,2.159});
    m.box(Shell,{x+.017,-.358,1.583},{.045,1.851,.626});
    m.box(Alloy,{x-.01,0,1.328},{.038,3.2,.115});
    for(double y:{-.567,-1.284}){
        m.box(Iron,{x-.014,y,2.286},{.021,.021,2.023});
        m.box(Alloy,{x-.024,y-.016,2.286},{.018,.022,2.023});
    }
    m.box(Silver,{x-.026,-.926,3.309},{.027,.746,.018});
    m.box(Seal,{x-.019,-1.207,1.917},{.03,.049,.107});
    m.tube(Silver,{x-.073,-1.208,1.943},{x-.073,-1.031,1.943},.014,8);
    m.box(Silver,{x-.043,0,2.14},{.08,.875,.061});
    m.box(Seal,{x-.014,.986,2.847},{.023,.691,.472});
    m.box(CabMist,{x-.032,.986,2.847},{.02,.657,.438});
    m.box(CabGreen,{x-.051,.986,2.974},{.019,.616,.139});
    for(int i=0;i<3;i++)
        m.box(CabSlate,{x-.051,.986,2.697+i*.069},{.018,.423+.051*i,.019});
    m.box(Seal,{x-.008,-.958,3.354},{.023,.608,.131});
    numberPlate(m,{x-.033,-.958,3.354},{-1,0,0},{0,-1,0},
                shonan(s)?"E-01":chuo(s)?"T1":s.osakaLoop()?"LS01":"47",.081,Shell,Iron);
    // Equipment cupboard stays behind the door pocket.
    m.box(Alloy,{x-.121,.988,1.784},{.226,.613,1.009});
    m.box(Silver,{x-.127,.988,2.29},{.237,.617,.014});
    m.box(Iron,{x-.234,.988,1.754},{.009,.007,.942});
    m.box(Silver,{x-.245,1.044,1.899},{.029,.042,.146});
    for(int i=0;i<4;i++)m.box(Iron,{x-.24,.817,1.438+i*.023},{.01,.154,.011});
}
void cockpit(Model& m,const Spec& spec,bool rear=false,bool animateJunior=false) {
    if(rear && spec.kodama())juniorCab(m,spec,animateJunior);
    else if(!spec.conventional() && !spec.maxSeries())cabBulkhead(m,spec,rear);
    if(linearSpeedometer(spec)){
        classicDesk(m,spec);
        seat(m,-spec.nose()+.29,.22);
        return;
    }
    if(!spec.conventional()){
        bulletDesk(m,spec,rear);
        const double x=-spec.nose()+spec.deskAdvance(rear)+.073;
        if(spec.cabRise()>0.){
            Model chair;
            seat(chair,x,meterOffset(spec));
            m.mount(chair,{{0,0,spec.cabRise()}});
            m.box(Carpet,{x+.56,0,1.27+spec.cabRise()*.5},{1.93,2.56,spec.cabRise()});
        }else seat(m,x,meterOffset(spec));
        return;
    }
    if(spec.osakaLoop()){
        loopDesk(m,spec);
        cityBulkhead(m,spec);
        return;
    }
    if(spec.suburban()){
        suburbanCab(m,spec);
        if(citySet(spec))cityBulkhead(m,spec);
        return;
    }
    if(spec.metro()){
        desk::metro(m,spec);
        if(!spec.metroSet())seat(m,-spec.nose()-.023,meterOffset(spec));
        return;
    }
    if(spec.powerDesk()){
        desk::freight(m,spec);
        seat(m,-spec.nose()-.012,meterOffset(spec));
        return;
    }
    if(spec.expressDesk()){
        desk::intercity(m,spec);
        return;
    }
    Model cab;
    const double L=spec.nose();
    if(spec.kihaPair()){
        cab.box(CabGreen,{-L+1.131,.786,1.934},{.746,1.408,1.24});
        for(int j=0;j<7;j++)cab.box(Iron,{-L+1.507,.809,2.133+.038*j},{.015,.751,.017});
        vintageDesk(cab,spec);
        seat(cab,-L+.453-spec.deskAdvance(),meterOffset(spec),IndigoWeave);
        m.mount(cab,{{spec.deskAdvance(),0,deskRise(spec)}});
        return;
    }
    cab.box(Console,{-L+1.56,0,1.965},{.96,2.59,1.53});
    if(spec.category()==Group::Local){
        // Exposed back of the driving desk as seen through the cab glass.
        double x=-L+2.049;
        cab.box(Shadow,{x,0,2.359},{.031,2.592,.748});
        for(int i=-1;i<=1;i++){
            cab.box(Console,{x+.02,.846*i,2.38},{.042,.818,.657});
            for(int j=0;j<8;j++)
                cab.box(Rubber,{x+.044,.846*i,2.427+.03*j},{.014,.626,.014});
        }
    }
    vintageDesk(cab,spec);
    seat(cab,-L+(spec.jnrLocal()?.412:.29),meterOffset(spec));
    m.mount(cab,{{0,0,deskRise(spec)}});
}
// Untextured train glass uses the spare UV channel for the saloon light.
// Negative U marks passenger panes, with a warmer lamp on older coaches.
// Start after the nose so the cab windscreen and marker lights stay dark.
void saloonGlass(Model& m,const Spec& s,size_t first,bool twoDeck=false){
    if(!m.meshes.contains(Glazing))return;
    auto& vertices=m.meshes.at(Glazing).vertices;
    const bool warm=s.steam()||s.category()==Group::Luxury||s.scenic()||s.classic()||
                    s.series==Series::KiHa40 || grandHikariSet(s);
    for(size_t i=first;i<vertices.size();i++){
        auto& v=vertices[i];
        if(v.z<1.18)continue;
        if((citySet(s) || s.osakaLoop() || s.metroSet() || s.kihaPair() || s.laview() || s.spacia() || s.saphir() || s.shiki()) && std::abs(v.nx)>.99 && std::abs(v.y)<1.555){
            v.u=-3.f;v.v=0.f;
            continue;
        }
        v.u=warm?-2.f:-1.f;
        double z=v.z;
        if(twoDeck || (s.splitLevel() && !grandHikariSet(s)))z+=(z<2.46?.832:-.581);
        v.v=float(std::clamp((z-2.021)/1.121,0.,1.));
    }
}
void sizeBody(Model& m,const Spec& spec){
    double scale=spec.halfWidth()/1.65;
    if(scale==1)return;
    for(auto& lamp:m.lamps){
        lamp.center.y*=scale;
        lamp.normal.y/=scale;
        lamp.normal=lamp.normal.unit();
    }
    for(auto& pair:m.meshes)for(auto& v:pair.second.vertices){
        v.y*=float(scale);
        V n=V{v.nx,v.ny/scale,v.nz}.unit();
        v.nx=float(n.x);v.ny=float(n.y);v.nz=float(n.z);
    }
}
}
TrialPanel trialPanel(const Spec& s,int carIndex){
    if(s.series==Series::Doctor){
        switch(carIndex+1){
            case 2:return TrialPanel::Supply;
            case 3:return TrialPanel::ForwardDome;
            case 4:return TrialPanel::Survey;
            case 5:return TrialPanel::RearDome;
            case 6:return TrialPanel::Briefing;
        }
    }
    switch(carIndex+1){
        case 2:return TrialPanel::Close;
        case 3:return TrialPanel::Small;
        case 5:return TrialPanel::Meeting;
        case 7:return TrialPanel::Tall;
        case 8:return TrialPanel::Split;
        case 9:return TrialPanel::Wide;
        default:return TrialPanel::Standard;
    }
}
Model trialPanels(const Spec& s,TrialPanel layout){
    Model m;
    const auto bay=saloon(s,0.);
    const double a=bay.front,b=bay.back;
    for(int side:{-1,1}){
        auto blank=[&](double from,double to){
            m.box(Paint,{-(from+to)*.5,side*1.623,2.64},{to-from,.054,1.14});
        };
        auto run=[&](double from,double to,int count,double w,double h){
            const double pitch=(to-from)/count;
            for(int i=0;i<count;i++)
                window(m,-from-(i+.5)*pitch,side*1.65,w,2.64,h,pitch,Paint,.57,.27);
        };
        // Bay centres along the 25 m car. Solid panels cover the racks.
        auto ports=[&](std::initializer_list<double> stations){
            double from=a;
            for(double station:stations){
                const bool tall=layout==TrialPanel::Survey && station==8.25;
                blank(from,station-.5);
                window(m,-station,side*1.65,tall?.545:.656,2.64,tall?.808:.598,1.,Paint,.57,tall?.126:.34);
                from=station+.5;
            }
            blank(from,b);
        };
        switch(layout){
            case TrialPanel::Close:run(a,b,24,.56,.75);break;
            case TrialPanel::Small:run(a,b,22,.407,.484);break;
            case TrialPanel::Tall:run(a,b,22,.327,.821);break;
            case TrialPanel::Meeting:
                run(a,a+1.21,1,.52,.75);
                blank(a+1.21,b-1.21);
                run(b-1.21,b,1,.52,.75);
                break;
            case TrialPanel::Split:
                run(a,a+7.2,6,.66,.75);
                blank(a+7.2,b-7.2);
                run(b-7.2,b,6,.66,.75);
                break;
            case TrialPanel::Wide:
                blank(a,a+1.12);
                run(a+1.12,b-1.12,14,1.16,.75);
                blank(b-1.12,b);
                break;
            case TrialPanel::Standard:run(a,b,22,.60,.75);break;
            case TrialPanel::Supply:ports({3.49,6.66,16.14,22.45});break;
            case TrialPanel::ForwardDome:ports({3.59,6.83,10.03,15.21,17.31,19.42,21.51});break;
            case TrialPanel::Survey:ports({2.86,4.95,7.04,8.25,19.22,21.35});break;
            case TrialPanel::RearDome:ports({3.61,6.91,11.74,13.97,16.17,19.64});break;
            case TrialPanel::Briefing:ports({2.93,6.06,9.21,13.97,17.09,20.11});break;
        }
    }
    saloonGlass(m,s,0);
    // The observation windows are above the saloon and stay dark.
    if(s.series==Series::Doctor)inspectionGear(m,s,layout);
    return m;
}
Model buildDoor(Spec spec){
    Model m;
    if(spec.aichi())aichi::door(m,1,0.);
    else if(spec.kintaro() || spec.momotaro())koki::gangwayDoor(m,1,0.,spec.kintaro()?CabSlate:CabBlue);
    else if(spec.railCargo())parcel::door(m,1,0.);
    else if(spec.steam()){
        m.box(Paint,{0,1.624,1.775},{1.254,.052,1.012});
        window(m,0,1.65,.885,2.798,.798,1.254,Paint,.528);
        m.tube(Stripe,{.489,1.695,1.892},{.489,1.695,2.286},.023);
    }else sidePanel(m,spec,-.625,.625,1,spec.locomotive()?Opening::CrewEntry:Opening::Entry);
    if(!spec.locomotive())saloonGlass(m,spec,0);
    sizeBody(m,spec);
    return m;
}
Model buildPointer(const Spec& s){
    Model m;
    if(linearSpeedometer(s)){
        // Its reference point is the centre of the track on the white scale.
        V axis=scaleUp(),y{0,.004,0};
        m.beam(RedLight,axis*-.068,axis*-.003,.008,.004);
        m.triangle(Carmine,axis*.014,axis*-.012-y*2.5,axis*-.012+y*2.5);
        m.box(Seal,axis*-.07,{.009,.034,.011});
        return m;
    }
    m.box(RedLight,{0,0,.044},{.003,.008,.129});
    m.tube(Silver,{-.007,0,0},{.004,0,0},.014,18);
    if(s.suburban())for(auto& entry:m.meshes)for(auto& p:entry.second.vertices){
        p.y*=.785f;
        p.z*=.785f;
    }
    return m;
}
namespace {
void vestibule(Model& m,double x,double limit,bool front,bool centered=false){
    // Offset passage between the two- and three-seat banks. Keep a clear
    // route through both bulkheads into the middle gangway.
    double sign=front?1.:-1.;
    for(int k:{-1,1}){
        double in=centered?k*.558:k<0?-.326:.79;
        double y=(in+1.605*k)*.5;
        m.box(Linen,{x,y,2.345},{.066,2*std::abs(in-y),2.15});
        m.box(Alloy,{x,in,2.215},{.084,.035,1.884});
        m.box(Seal,{x,in-k*.019,2.215},{.046,.023,1.881});
        m.box(Console,{x,y,1.336},{.087,2*std::abs(in-y),.135});
    }
    const double aisle=centered?0.:.233;
    m.box(Linen,{x,aisle,3.288},{.084,1.136,.264});
    m.box(Console,{x-sign*.062,aisle,3.249},{.124,1.287,.197});
    m.box(Display,{x-sign*.127,aisle,3.231},{.006,.524,.019});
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
// Span only the seats. A full-length rack crosses the open doors at
// head height, and clips the vestibule lights above the entry steps.
void luggageRack(Model& m,int k,double x,double span,bool express){
    if(span<.2)return;
    m.box(express?Linen:Oak,{x,k*1.31,3.16},{span,.46,.033});
    m.box(express?Linen:Silver,{x,k*1.09,3.2},{span,.024,.07});
    if(express){
        m.box(Zinc,{x,k*1.075,3.21},{span,.012,.021});
        m.box(Light,{x,k*1.115,3.195},{span,.022,.013});
    }
}
// Both the one-piece native model and the shared web coach call this
// builder. Supply just the leaves when generating the common chassis.
void saloonWall(Model* shell,const Spec& s,int car,int k,Seating* seats,bool drawSeats,
                  bool slide,Doors* leaves){
    const auto layout=rowPlan(s,car);
    const double start=(car==0 || car==s.cars-1)?s.nose():0.;
    const bool early=firstHikari(s),buffet=buffetCar(s,car);
    const double aft=buffet?buffetExit-rearDoorWidth/2:s.length(car)-aftLanding(s,car);
    const double first=buffet?buffetDoor+.63:start+2.23+gateOffset(s,car);
    auto doorway=[&](double a,double b,int channel){
        if(shell)entryTrim(*shell,s,a,b,k);
        auto* leaf=slide?(leaves?&(*leaves)[channel]:nullptr):shell;
        if(leaf)sidePanel(*leaf,s,a,b,k,Opening::Entry);
    };
    if(!aftOnly(s,car))doorway(first-1.26,first,0);
    if(!foreOnly(s,car))doorway(aft,aft+rearDoorWidth,aftOnly(s,car)?0:1);
    if(!shell)return;
    auto& m=*shell;
    if(buffet){
        // A solid pantry opposite the Fuji-side counter windows.
        if(k<0){
            constexpr RowPlan counter{10,0,false,2.042,.826};
            sidePanel(m,s,0,counter.start,k,Opening::Filler);
            sidePanel(m,s,counter.start,counter.back(),k,Opening::Passenger,&counter);
            sidePanel(m,s,counter.back(),first-1.26,k,Opening::Filler);
        }else{
            sidePanel(m,s,0,first-1.26,k,Opening::Filler);
            buffetInterior(m);
        }
    }else if(!aftOnly(s,car))sidePanel(m,s,start,first-1.26,k,Opening::Filler);
    const double jamb=aftOnly(s,car)?start:first;
    const double end=foreOnly(s,car)?s.length(car):aft;
    sidePanel(m,s,jamb,layout.start,k,Opening::Filler);
    sidePanel(m,s,layout.start,layout.back(),k,Opening::Passenger,&layout);
    sidePanel(m,s,layout.back(),end,k,Opening::Filler);
    if(!foreOnly(s,car))sidePanel(m,s,aft+rearDoorWidth,s.length(car),k,Opening::Filler);
    if(s.set500()){
        if(k>0)saloon500(m,s,layout,car,seats,drawSeats);
        return;
    }
    if(s.comfortSeries() || s.kamome()){
        if(k>0)supremeSaloon(m,s,layout,car,seats,drawSeats);
        return;
    }
    if(layout.mini){
        if(k>0)miniCabin(m,s,layout,car,seats,drawSeats);
        return;
    }
    if(layout.swivel){
        if(k>0)tsubameSaloon(m,layout,car,seats,drawSeats);
        return;
    }
    if(layout.suite){
        if(k>0)granSaloon(m,s,layout,seats,drawSeats);
        return;
    }
    if(s.hayabusa()){
        if(k>0)hayabusaSaloon(m,s,layout,car,seats,drawSeats);
        return;
    }
    luggageRack(m,k,-(layout.start+layout.back())*.5,layout.back()-layout.start-.094,true);
    if(k>0){
        vestibule(m,-layout.start,-jamb,true,layout.green);
        vestibule(m,-layout.back(),-end,false,layout.green);
    }
    // Reserve space beside the vestibule for the wheelchair bays.
    // Some driving cars also omit the last aisle seat by the cab.
    for(int i=0;i<layout.rows;i++){
        const bool last=i==layout.rows-1;
        const double x=-layout.start-(i+.5)*layout.pitch;
        auto place=[&](double y){
            if(drawSeats)seat(m,x,k*y,kagayakiSet(s) && layout.green?Blue:Fabric);
            if(seats)seats->push_back({{x,k*y,1.805},0});
        };
        if(layout.green){
            if(!last || k<0 || !layout.omitted)place(.655);
            place(1.276);
            const double y=k*.967;
            if(!last || k<0 || !layout.omitted){
                m.box(Oak,{x,y,1.941},{.514,.093,.147});
                if(early)continue;
                m.box(Seal,{x+.263,y,1.935},{.014,.076,.094});
                for(int port:{-1,1})m.box(Alloy,{x+.272,y+.018*port,1.945},{.009,.012,.043});
            }
        }else{
            if(k<0 && !(last && layout.omitted))place(.31);
            if(!last || k>0 || layout.omitted<2)place(.825);
            place(1.34);
            if(early)continue;
            // Reading light and recessed socket below the shared pane.
            m.box(Alloy,{x,k*1.271,3.131},{.251,.115,.018});
            m.box(Light,{x,k*1.271,3.12},{.163,.061,.009});
            m.box(Console,{x+.203,k*1.574,1.516},{.157,.032,.094});
            m.box(Silver,{x+.203,k*1.555,1.516},{.093,.01,.062});
        }
    }
}
void bench(Model& m,double x,double span,int sign,Seating* seats){
    double y=1.276*sign;
    luggageRack(m,sign,x,span,false);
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
// The Grand Hikari carries the window band of its single-level
// cars straight between its two rows of glass. Car 8 has a solid
// kitchen wall below tall picture windows, with a gap at the pantry.
void hikariWall(Model& m,const Spec& s,int k,double height,int car){
    const bool diner=diningCar(s,car);
    const double y=k*1.65,span=s.length()-4.6;
    auto sheet=[&](Surface surface,double a,double b,double low,double high){
        if(a<b)m.box(surface,{-(a+b)*.5,y-.026*k,.5*(low+high)},{b-a,.052,high-low});
    };
    const double a=2.3,b=s.length()-2.3;
    const double inside=deckEnd,back=s.length()-deckEnd;
    sheet(Body,a,b,.905,1.268);
    if(diner){
        sheet(Body,a,b,1.268,1.95);
        // The vending and galley services are accessed from below.
        for(double x:{7.77,13.16,17.493}){
            m.box(Iron,{-x,k*1.653,1.772},{.541,.012,.248});
            m.box(Alloy,{-x,k*1.663,1.77},{.497,.011,.211});
            m.box(Seal,{-x,k*1.673,1.817},{.126,.011,.044});
        }
    }else{
        const int rows=hikariRows(car);
        const double pitch=1.166;
        double start=(s.length()-pitch*rows)*.5;
        sheet(Body,a,start,1.268,1.95);
        sheet(Body,s.length()-start,b,1.268,1.95);
        for(int i=0;i<rows;i++)
            window(m,-start-pitch*(i+.5),y,.836,1.609,.51,pitch,Body,.341,.372);
    }
    sheet(Stripe,a,b,1.95,2.038);
    sheet(Body,a,b,2.038,2.125);
    sheet(Paint,a,b,2.125,2.813);
    const double start=inside+.082,finish=back-.082;
    sheet(Body,a,start,2.813,4.022);
    sheet(Body,finish,b,2.813,4.022);
    sheet(Body,a,b,4.022,height-.36);
    int panes=diner?8:7;
    for(int i=0;i<panes;i++){
        // A wider break in the restaurant window row marks the
        // kitchen lift. Windows in the Green Cars have lower heads.
        const double gap=diner?.607:0.;
        const double pitch=(finish-start-gap)/panes;
        double x=start+(i+.5)*pitch+(i>=6?gap:0.);
        if(i==6 && diner)sheet(Body,x-.5*pitch-gap,x-.5*pitch,2.813,4.022);
        const double width=pitch-(diner?.356:.403),h=diner?.914:.661;
        window(m,-x,y,width,3.4175,h,pitch,Body,.6045,.298);
        window(m,-x,k*1.591,width,3.4175,h,pitch,Linen,.6045,.298,true);
        for(int side:{-1,1}){
            double dx=side*(width*.5-.035);
            // Pleated curtains gathered into a brass tie-back.
            auto pleat=[&](int fold,int row){
                constexpr double widths[]={.148,.093,.13,.246};
                constexpr double levels[]={2.916,3.165,3.433,3.977};
                double gather=row==1?.081:row==2?.057:row==0?.026:0.;
                double px=-x+dx+side*(gather+(fold/12.-.5)*widths[row]);
                return V{px,k*(1.549-.018*std::cos(pi*fold*.667)),levels[row]};
            };
            for(int i=0;i<12;i++)for(int j=0;j<3;j++)
                m.quad(Linen,pleat(i,j),pleat(i+1,j),pleat(i+1,j+1),pleat(i,j+1));
            m.box(Bronze,{-x+dx+side*.081,k*1.529,3.165},{.114,.025,.034});
        }
    }
    m.box(Oak,{-s.length()*.5,k*1.553,2.905},{span-.04,.138,.051});
    m.box(Linen,{-s.length()*.5,k*1.581,2.739},{span-.04,.042,.282});
    // Pairs of roof-end cooling vents outside the two stairs.
    for(double x:{2.982,s.length()-2.982})for(int j=0;j<3;j++){
        m.box(Seal,{-x+(j-1)*.322,y+k*.007,3.81},{.275,.017,.252});
        for(int f=0;f<4;f++)m.box(Alloy,{-x+(j-1)*.322,y+k*.019,3.73+f*.052},{.27,.02,.012});
    }
}
void splitCoach(Model& m,const Spec& spec,int sign,double height,double nose,Seating* seats){
    bool sleeper=spec.series==Series::Sunrise;
    const double start=deckStart(nose);
    double span=spec.length()-start-4.6,y=sign*1.65,x=-(spec.length()+start)*.5;
    auto panel=[&](Surface mat,double bot,double top){
        m.box(mat,{x,y-sign*.025,(bot+top)/2},{span,.05,top-bot});
    };
    const bool max=spec.maxSeries(),first=spec.series==Series::MaxE1;
    const Surface top=max?Body:Paint,bottom=sleeper||first?Body:Paint;
    const double lowerSill=1.07,lowerHead=first?1.89:max?1.95:2.07;
    // Carry the Max's stripe through the entire set. On Series 100
    // each window row has its own blue band, separated by a white sill.
    panel(max?bottom:Body,.905,lowerSill);
    if(max){
        panel(Stripe,lowerHead,first?2.059:2.038);
        panel(Body,first?2.059:2.038,2.774);
    }else if(sleeper){
        panel(Body,lowerHead,2.667);panel(Stripe,2.667,2.719);panel(Paint,2.719,2.774);
    }else panel(Body,lowerHead,2.774);
    panel(sleeper||first?Paint:Body,3.774,height-.36);
    int n=splitRows(spec,nose);
    // End pockets beside the two stairways replace the window rows
    // that would otherwise cut through the landing.
    double pitch=deckPitch(spec,nose);
    for(double d:{start+(2.3+deckEnd)*.5,spec.length()-(2.3+deckEnd)*.5}){
        m.box(max?bottom:Body,{-d,y-sign*.025,(lowerSill+lowerHead)/2},{deckEnd-2.3,.05,lowerHead-lowerSill});
        m.box(sleeper?Paint:Body,{-d,y-sign*.025,3.274},{deckEnd-2.3,.05,1.});
    }
    for(int i=0;i<n;++i){
        double cx=deckBay(spec,i,nose);
        double opening=std::min(1.04,pitch-.171);
        window(m,cx,y,sleeper?.78:opening,(lowerSill+lowerHead)/2,max?.662:.711,pitch,bottom,(lowerHead-lowerSill)/2);
        window(m,cx,y,sleeper?.86:opening,3.274,.758,pitch,top,.5);
        if(sleeper){
            m.box(Oak,{cx-pitch*.48,sign*.985,2.48},{.052,1.17,3.16});
            for(double z:{1.24,2.944}){
                m.box(Linen,{cx,sign*1.12,z},{pitch-.128,.812,.126});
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
// Flush access panels in the outer fairing. Use the actual cross-section
// of the sill, including the two-storey coaches, for every vent slat.
void bulletFairings(Model& m,const Spec& s,double start,bool split,int sign,double length){
    const double sill=split?.905:1.27,depth=split?.31:.98;
    auto at=[&](double x,double z,double gap=.008){
        double r=std::clamp((sill-z)/depth,0.,1.);
        double y=1.65*std::pow(1.-r*r,1./6.);
        return V{-x,sign*(y+gap),z};
    };
    double top=sill-.014,bottom=split?.701:.525;
    double run=length-start;
    if(s.series==Series::Bullet100){
        const double bottom=split?.81:1.092;
        m.quad(Paint,at(start,sill,.004),at(start,bottom,.004),
               at(length,bottom,.004),at(length,sill,.004));
    }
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
        if(split || mid<6.74 || mid>length-6.23 || i%5>2)continue;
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
void cabHatch(Model& m,const Spec& s,int k,bool p12){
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
    if(s.maxSet() || s.series==Series::E7 || s.bodySeries()==Series::E5 || s.bodySeries()==Series::N700S || s.comfortSeries())
        numberPlate(m,{x,y+k*.019,2.473},{0,double(k),0},{-double(k),0,0},
                    s.maxSet()?(s.e1()?"M1":p12?"P12":"P20"):s.k47()?"K47":s.j21()?"J21":s.railStar()?"E1":s.c37()?"C37":s.series==Series::E7?"F1":s.series==Series::N700S?"J1":
                    s.series==Series::Kamome?"Y1":s.series==Series::H5?"H1":"U38",
                    .063,Linen,Seal,false);
    m.box(Silver,{x+.256,y+.018*k,2.074},{.034,.021,.119});
    m.box(Iron,{x,y,1.269},{.68,.028,.029});
    m.box(Silver,{x,y+.017*k,1.272},{.659,.015,.015});
    // An amber door-status lens, recessed into the header.
    m.box(Alloy,{x-.38,y+k*.004,3.223},{.14,.031,.065});
    m.box(Rubber,{x-.38,y+k*.024,3.223},{.11,.014,.037});
    m.box(Yellow,{x-.38,y+k*.035,3.223},{.078,.013,.022});
}

void bodyProfile(Model& m,const Spec& s,double L,double h,bool split,double length){
    auto f=scheme(s.series);
    double span=length-L;
    const bool lowCab=L && s.bodySeries()==Series::E5;
    const double ramp=std::min(3.,span);
    auto rise=[&](double t){return V{-ramp*t,0,-.13*(1.-t)*(1.-t)};};
    auto edge=[&](int j,bool top){return coachEdge(s,-L,h,split,top,j);};
    for(bool top:{false,true})for(int i=0;i<48;++i){
        V a=edge(i,top),b=edge(i+1,top),d{-span,0,0};
        if(!top)std::swap(a,b);
        if(top && lowCab){
            // The spine of the 15 m nose ends above the passenger door.
            for(int j=0;j<6;++j){
                V from=rise(j/6.),to=rise((j+1)/6.);
                m.quad(f.roof,a+from,a+to,b+to,b+from);
            }
            m.quad(f.roof,a+rise(1.),a+d,b+d,b+rise(1.));
        }else if(split && L && !top){
            // Blend the low nose undertray into the shorter skirt below
            // the lower windows before the first passenger door.
            auto fair=[&](V p){
                p.z=1.27+(p.z-.905)*(.98/.31);
                return p;
            };
            V join{-.45,0,0};
            m.quad(f.skirt,fair(a),a+join,b+join,fair(b));
            m.quad(f.skirt,a+join,a+d,b+d,b+join);
        }else m.quad(top?f.roof:f.skirt,a,a+d,b+d,b);
    }
    if(!split){
        for(int k:{-1,1}) {
            double gap=h-.36-3.32;
            if(lowCab){
                V a{-L,k*1.65,3.32},b=a+V{0,0,gap};
                for(int j=0;j<6;++j){
                    V from=rise(j/6.),to=rise((j+1)/6.);
                    V start{from.x,0,0},end{to.x,0,0};
                    if(!j)m.triangle(f.roof,a,a+end,b+to);
                    else m.quad(f.roof,a+start,a+end,b+to,b+from);
                }
                m.box(f.roof,{-L-(span+ramp)*.5,k*1.623,3.32+gap*.5},{span-ramp,.054,gap});
            }else if(s.series==Series::Sunrise){
                auto top=[&](double a,double b,Surface mat){
                    m.box(mat,{-(a+b)*.5,k*1.623,3.32+gap*.5},{b-a,.054,gap});
                };
                top(L,L+.97,Body);
                top(L+.97,L+2.23,Paint);
                top(length-2.1,length,Paint);
                m.box(Paint,{-L-span*.5,k*1.66,.986},{span,.024,.14});
            }else if(s.series==Series::E259){
                m.box(Paint,{-L-span/2,k*1.623,3.466},{span,.054,.292});
                m.box(Body,{-L-span/2,k*1.623,3.612+(gap-.292)*.5},{span,.054,gap-.292});
            }else m.box(f.roof,{-L-span/2,k*1.623,3.32+gap*.5},{span,.054,gap});
            if(s.conventional())m.box(f.skirt,{-L-span/2,k*1.621,1.095},{span,.056,.35});
            if(firstHikari(s))m.box(Paint,{-L-span/2,k*1.649,h-.411},{span,.009,.058});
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
void bogies(Model& m,const Spec& s,Model* trucks,Car role,int car){
    // The tail frame is built as a second leading cab before reversal.
    const int local=role==Car::Coach?car:0;
    if(trucks)for(double cx:{-s.truckInset(local,false),-s.length(local)+s.truckInset(local,true)})
        truckFrame(*trucks,s,role,cx,bogiePitch(s,local)*.5,car);
    if(s.metroSet() || s.jnrLocal() || s.kihaPair())return;
    if(s.fittedExpress() && !s.articulated())return;
    if(s.seto()){
        if(car==2 || car==4)suburbanEquipment(m,s);
        return;
    }
    if(s.freight())return; // The open frame and air tanks belong to the flatcar.
    if(s.commuter()){
        if(!suburbanGreen(s,car))suburbanEquipment(m,s);
        return;
    }
    if(!s.conventional())return; // Shinkansen intakes sit on the outer fairing.
    const double offset=s.bogieInset();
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
Model coachArm(const Spec& spec,int car){
    Model m;
    if(spec.commuter())cityCollectors(m,spec,car,true);
    else{
        Model shell;
        roofEquipment(shell,spec,Car::Coach,spec.roof(),true,&m,car);
    }
    sizeBody(m,spec);
    return m;
}
Model saloonDoor(const Spec& spec,int car,int group){
    if(!rowByCar(spec) || car<1 || car>=spec.cars-1 ||
       group<0 || group>=doorGroups(spec,Car::Coach,car))return {};
    Doors leaves;
    saloonWall(nullptr,spec,car,1,nullptr,false,true,&leaves);
    saloonGlass(leaves[group],spec,0);
    sizeBody(leaves[group],spec);
    return std::move(leaves[group]);
}
Model saloonPanels(const Spec& spec,int car,Seating* seats){
    Model m;
    if(seats)seats->clear();
    if(!rowByCar(spec) || hikariDeck(spec,car) || buffetCar(spec,car) || car<1 || car>=spec.cars-1)return m;
    for(int k:{-1,1})saloonWall(&m,spec,car,k,seats,!seats,k>0,nullptr);
    saloonGlass(m,spec,0);
    sizeBody(m,spec);
    if(seats)for(auto& place:*seats)place.position.y*=spec.halfWidth()/1.65;
    return m;
}
Model buildCar(Spec spec,Car role,CarBuild options){
    if(spec.maxPair())return pairedMaxCar(role,options);
    if(spec.series==Series::MaxTwin){
        spec.series=Series::MaxE4;
        options.maxUnit=1;
    }
    const auto [animatedWiper,seats,separateChairs,trucks,collector,oneWay,doors,movingHandle,arm,
                carIndex,separatePanels,animateJunior,noseDoors,cylinderCover,folds,sash,separateInterior,steerTrucks,separateFreight,maxUnit,scenicService]=options;
    const bool p12=maxUnit==1 && spec.series==Series::MaxE4;
    if(noseDoors)*noseDoors={};
    if(arm)arm->meshes.clear();
    if(seats)seats->clear();
    if(doors){
        *doors={};
        if(role==Car::Lead && spec.locomotive())(*doors)[0]=buildDoor(spec);
    }
    if(cylinderCover)*cylinderCover={};
    if(folds)*folds={};
    if(sash)*sash={};
    if(role==Car::Lead && spec.steam())return buildSteam(spec,movingHandle,trucks,cylinderCover);
    // The Seven Stars has a full-height picture window at each end of
    // the rake. Both are built in train coordinates, with no second cab.
    if(spec.nanatsu() && role!=Car::Lead){
        const int car=role==Car::Tail?7:carIndex;
        Model coach;
        stars::coach(coach,spec,{car},doors,seats,separateInterior);
        saloonGlass(coach,spec,0);
        sizeBody(coach,spec);
        if(seats)for(auto& seat:*seats)seat.position.y*=stars::scale;
        if(doors){
            saloonGlass(doors->front(),spec,0);
            sizeBody(doors->front(),spec);
        }
        const auto gear=axles(spec,role);
        for(int j:{0,2})truckFrame(trucks?*trucks:coach,spec,role,(gear[j]+gear[j+1])*.5,bogiePitch(spec)*.5,car);
        return coach;
    }
    if(role==Car::Coach && spec.helper(carIndex)){
        const auto helper=ridePreset(Series::C57);
        // The second locomotive has its own rotating gear and firebox.
        // Only the first headlamp lights the way down the track.
        auto m=buildSteam(helper,false,trucks,cylinderCover,true);
        m.lamps.clear();
        Model unlit;
        for(auto id:{Light,RedLight}){
            if(m.meshes.contains(id)){
                unlit.meshes[id==Light?CabMist:Carmine]=std::move(m.meshes[id]);
                m.meshes.erase(id);
            }
        }
        m.mount(unlit,{});
        auto door=buildDoor(helper);
        if(doors)(*doors)[0]=std::move(door);
        else m.mount(door,{doorPosition(helper,0)});
        return m;
    }
    if(spec.umekoji())return kyoto::coach(spec,role==Car::Tail?2:1,seats,trucks,doors,separateInterior);
    if(spec.imperial())return imperial::coach(spec,role==Car::Tail?5:carIndex,seats,trucks,doors,separateInterior);
    if(spec.vintageCoaches()){
        const int car=role==Car::Tail?spec.cars-1:carIndex;
        auto coach=vintage::coach(spec,car,seats,trucks,doors,separateInterior);
        if(spec.degoichi()&&!separatePanels)coach.mount(vintage::numbers(car),{});
        return coach;
    }
    if(spec.swallow()){
        const int car=role==Car::Tail?13:carIndex;
        auto coach=swallow::coach(spec,car,seats,trucks,doors,separateInterior);
        if(!separatePanels)coach.mount(swallow::numbers(car),{});
        return coach;
    }
    if(spec.hitoyoshi()){
        int car=role==Car::Tail?3:carIndex;
        return hito::coach(spec,car,seats,trucks,doors);
    }
    if(spec.ginga()){
        int car=role==Car::Tail?4:carIndex;
        return ginga::coach(spec,car,seats,trucks,doors);
    }
    if(spec.shitsugen()){
        int car=role==Car::Tail?5:carIndex;
        return kushiro::coach(spec,car,seats,trucks,doors);
    }
    if(spec.yamaguchi()){
        int car=role==Car::Tail?spec.cars-1:carIndex;
        return yama::coach(spec,car,seats,trucks,doors,separateInterior);
    }
    if(spec.series12()){
        int car=role==Car::Tail?spec.cars-1:carIndex;
        auto coach=takasakiCoach(spec,car,seats,trucks,folds,sash);
        if(!separatePanels)coach.mount(takasakiNumbers(spec,car),{});
        saloonGlass(coach,spec,0);
        if(sash)saloonGlass(*sash,spec,0);
        if(folds)for(auto& leaf:*folds)saloonGlass(leaf,spec,0);
        return coach;
    }
    const int car=role==Car::Lead?0:role==Car::Tail?spec.cars-1:carIndex;
    if(spec.aichi() && car)return oil::wagon(spec,car,separateFreight,trucks);
    if(spec.annaka() && car>=2)return taki::car(spec,car,separateFreight,trucks);
    if(spec.koki() && car>=spec.firstWagon())return koki::wagon(spec,car,separateFreight,trucks);
    if(role==Car::Tail)spec.noseCm=spec.rearNoseCm();
    Model m;
    const bool driving=drivingCab(spec,role,oneWay);
    const bool observation=role==Car::Tail && !driving && !spec.freight();
    // Preserve the seating plan beyond the end vestibule in every mode.
    double L=(driving||observation)?spec.nose():0.,length=spec.length(role==Car::Coach?1:0);
    // Keep the lining inside the bulkheads. Ending the interior lights,
    // shelves and ceiling flush with the end stamping caused flicker.
    double span=length-L-(L?.027:.054),x=-length+.027+span/2;
    bool split=hasDecks(spec,role,carIndex);
    double h=shellHeight(spec,role,carIndex);
    bool engine=role==Car::Lead && spec.locomotive();
    bool wagon=spec.freight() && !engine;
    if(spec.aichi()){
        aichi::diesel(m,cylinderCover);
        if(!animatedWiper)buildWiper(m,spec,-1);
        cockpit(m,spec);
        Model back;
        buildWiper(back,spec,-1);
        cockpit(back,spec);
        m.mount(back,aichi::reverse);
    }else if(spec.kintaro()){
        buildNose(m,spec,car==1,!car && animatedWiper);
        cockpit(m,spec);
        kintaro::body(m,car==1);
    }else if(spec.momotaro()){
        buildNose(m,spec,false,animatedWiper);
        cockpit(m,spec);
        Model back;
        buildNose(back,spec,true);
        cockpit(back,spec);
        m.mount(back,{{-18.2,0,0},{-1,0,0},{0,-1,0}});
        koki::efBody(m,spec);
    }else if(spec.railCargo()){
        if(driving){
            buildNose(m,spec,role==Car::Tail,animatedWiper && engine);
            cockpit(m,spec);
        }
        parcel::frame(m,spec,role==Car::Lead?0:role==Car::Tail?15:carIndex,!engine);
    }else if(engine || wagon){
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
        if(engine && (spec.series==Series::EF210 || spec.bodySeries()==Series::EH500)){
            freightCollector(m,6.081,false);
            freightCollector(m,spec.length()-6.081,false);
        }
        if(spec.series==Series::M250 && role!=Car::Coach)freightCollector(m,5.432,true);
    }else if(spec.articulated()){
        const int car=driving?role==Car::Lead?0:spec.cars-1:carIndex;
        if(driving)buildNose(m,spec,role==Car::Tail,animatedWiper && role==Car::Lead);
        const auto cab=m.meshes.contains(Glazing)?m.meshes.at(Glazing).vertices.size():0;
        if(spec.lse())lse::body(m,spec,car,folds,seats,separateChairs && seats);
        else vse::body(m,spec,car,doors,seats,separateChairs && seats);
        saloonGlass(m,spec,cab);
        if(driving)cockpit(m,spec,role==Car::Tail);
        roofEquipment(m,spec,role,car==2 || car==7?3.573:spec.roof(),collector,arm,car);
    }else if(spec.gse()){
        const int car=driving?role==Car::Lead?0:6:carIndex;
        if(driving)buildNose(m,spec,role==Car::Tail,animatedWiper && role==Car::Lead);
        const auto cab=m.meshes.contains(Glazing)?m.meshes.at(Glazing).vertices.size():0;
        odakyu::body(m,spec,car,doors,seats,separateChairs && seats,separateInterior);
        saloonGlass(m,spec,cab);
        if(driving)cockpit(m,spec,role==Car::Tail);
        roofEquipment(m,spec,role,spec.roof(),collector,arm,car);
    }else if(spec.fittedExpress()){
        const int car=driving?role==Car::Lead?0:spec.cars-1:carIndex;
        if(driving)buildNose(m,spec,role==Car::Tail,animatedWiper && role==Car::Lead);
        const auto cab=m.meshes.contains(Glazing)?m.meshes.at(Glazing).vertices.size():0;
        if(spec.shima())shima::body(m,spec,car,doors,seats,separateChairs && seats);
        else if(spec.hinotori())hino::body(m,spec,car,doors,seats,separateChairs && seats);
        else if(spec.sonic())sonic::body(m,spec,car,doors,seats,separateChairs && seats);
        else if(spec.azusa())azusa::body(m,spec,car,doors,seats,separateChairs && seats);
        else if(spec.narita())narita::body(m,spec,car,doors,seats,separateChairs && seats);
        else if(spec.skyliner())ae::body(m,spec,car,doors,seats,separateChairs && seats);
        else if(spec.laview())laview::body(m,spec,car,doors,seats,separateChairs && seats);
        else if(spec.mizukaze())mizu::body(m,spec,car,doors,seats,separateInterior);
        else if(spec.shiki())shiki::body(m,spec,car,doors,seats,separateInterior);
        else if(spec.saphir())izu::body(m,spec,car,doors,seats,separateChairs && seats);
        else if(spec.spacia())spx::body(m,spec,car,doors,seats,separateChairs && seats,separateInterior);
        else kansai::body(m,spec,car,doors,seats,separateChairs && seats,separateInterior);
        saloonGlass(m,spec,cab);
        if(driving)cockpit(m,spec,role==Car::Tail);
        roofEquipment(m,spec,role,spec.roof(),collector,arm,car);
    }else if(spec.seto()){
        const int car=driving?role==Car::Lead?0:6:carIndex;
        if(driving)buildNose(m,spec,role==Car::Tail,animatedWiper && role==Car::Lead);
        const auto cab=m.meshes.contains(Glazing)?m.meshes.at(Glazing).vertices.size():0;
        seto::sleeper(m,spec,car,seats,doors,scenicService);
        saloonGlass(m,spec,cab,true);
        if(driving)cockpit(m,spec,role==Car::Tail);
        roofEquipment(m,spec,role,spec.roof(),collector,arm,car);
    }else if(spec.kihaPair()){
        const bool rear=role==Car::Tail;
        buildNose(m,spec,rear,animatedWiper && !rear);
        Model inner;
        kiha::front(inner,spec,rear,true);
        buildWiper(inner,spec,-1);
        m.mount(inner,{{-spec.length()+kiha::face,0,0},{-1,0,0},{0,-1,0},{0,0,1}});
        const auto cab=m.meshes.at(Glazing).vertices.size();
        kiha::body(m,spec,rear,doors,seats);
        saloonGlass(m,spec,cab);
        cockpit(m,spec,rear);
    }else if(spec.metroSet()){
        const int car=role==Car::Lead?0:role==Car::Tail?spec.cars-1:carIndex;
        if(driving)buildNose(m,spec,role==Car::Tail,animatedWiper && role==Car::Lead);
        const auto cab=m.meshes.contains(Glazing)?m.meshes.at(Glazing).vertices.size():0;
        if(spec.osaka400())osaka400::saloon(m,spec,car,seats,doors);
        else ginza::saloon(m,spec,car,seats,doors);
        saloonGlass(m,spec,cab);
        if(driving)cockpit(m,spec,role==Car::Tail);
        gangwayEnd(m,spec,h,false,role,spec.osaka400()?Body:Paint);
    }else if(spec.jnrLocal()){
        const int car=role==Car::Lead?0:role==Car::Tail?spec.cars-1:carIndex;
        if(driving)buildNose(m,spec,role==Car::Tail,animatedWiper && role==Car::Lead);
        const auto cab=m.meshes.contains(Glazing)?m.meshes.at(Glazing).vertices.size():0;
        kokuden::hull(m,spec,car);
        for(int k:{-1,1})kokuden::side(m,spec,role,car,k,seats,doors);
        if(spec.sixDoor(car))kokuden::standingRoom(m,spec,car,separateInterior);
        kokuden::ceilingFittings(m,spec,car,separateInterior,!separatePanels);
        saloonGlass(m,spec,cab);
        if(driving)cockpit(m,spec,role==Car::Tail);
        roofEquipment(m,spec,role,h,collector,arm,car);
        gangwayEnd(m,spec,h,false,role,spec.yate25()?Body:Paint);
    }else if(split && suburbanGreen(spec,carIndex)){
        // The roof arches over the upper windows, then drops to the
        // height of an ordinary car above each platform vestibule.
        greenCoach(m,spec,carIndex,doors,seats,separateChairs && seats);
        gangwayEnd(m,spec,spec.roof(),false,role,Body);
        roofEquipment(m,spec,role,spec.roof(),false,nullptr,carIndex);
        saloonGlass(m,spec,0,true);
    }else{
        if(driving && ((noseDoors && (spec.hayabusa() || spec.series==Series::E6 || spec.k47() || spec.l3() ||
                           spec.series==Series::MaxE4)) || p12)){
            shinkansen(m,spec,role==Car::Tail,noseDoors,p12);
            if(noseDoors)for(auto& leaf:*noseDoors)sizeBody(leaf,spec);
            if(!animatedWiper || role==Car::Tail)buildWiper(m,spec,-1);
        }else if(driving)buildNose(m,spec,role==Car::Tail,animatedWiper && role==Car::Lead);
        const size_t cabPanes=m.meshes.contains(Glazing)?m.meshes.at(Glazing).vertices.size():0;
        if(observation)observationEnd(m,spec);
        bodyProfile(m,spec,observation?0.:L,h,split,length);
        if(split){
            deckFloors(m,spec,h,L,car,separateInterior);
            if(spec.maxSet())maxi::saloon(m,{spec.e1(),car,maxUnit==2},seats,!separateChairs || !seats,separateInterior);
        }else m.box(Carpet,{x,0,1.219},{span,3.25,.102});
        const bool divider=driving && !spec.conventional() && !split;
        const double cabin=divider?cabLining(spec,role==Car::Tail)+.039:0.;
        const double ceilingX=x-cabin*.5,litSpan=span-cabin;
        m.box(Linen,{ceilingX,0,h-.38},{litSpan,2.78,.059});
        for(int k:{-1,1}){
            if(spec.loft() || spec.series==Series::ShikiShima)
                skirtPanels(m,spec,k,L>0.);
            if(!spec.conventional()){
                bulletFairings(m,spec,split?deckStart(L):L,split,k,length);
                if(L>0 && !spec.eastI())cabHatch(m,spec,k,p12);
            }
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
                    if(citySet(spec))cityThreshold(m,spec,center,k,span);
                    if(doors && k==(role==Car::Tail?-1:1)){
                        // Every pocket is the same depth. Reverse both
                        // the socket order and the meshes at the far cab.
                        int forward=role==Car::Tail?0:1;
                        sidePanel((*doors)[forward],spec,a,center,k,Opening::Leaf);
                        sidePanel((*doors)[1-forward],spec,center,b,k,Opening::Leaf);
                        return;
                    }
                }
                if(entry && !spec.commuter() && !spec.locomotive()){
                    entryTrim(m,spec,a,b,k);
                    if(doors && k==(role==Car::Tail?-1:1)){
                        // The second opening is beside the rear gangway.
                        int index=doorGroups(spec,role,carIndex)==2 && a>length-3.?1:0;
                        sidePanel((*doors)[index],spec,a,b,k,Opening::Entry);
                        return;
                    }
                }
                const auto windows=shonanBoxes(spec,carIndex)?Opening::Facing:role==Car::Coach?Opening::Coach:
                    role==Car::Tail && spec.series==Series::Doctor?Opening::Observer:Opening::Passenger;
                sidePanel(m,spec,a,b,k,entry?Opening::Entry:glazed?windows:Opening::Filler);
            };
            if(spec.maxSet()){
                maxi::wall(m,spec,{spec.e1(),car,maxUnit==2},k,doors);
            }else if(split){
                if(grandHikariSet(spec)){
                    hikariWall(m,spec,k,h,carIndex);
                    if(k==1)hikariInterior(m,spec,carIndex,seats);
                }else splitCoach(m,spec,k,h,L,seats);
                if(L){
                    panel(L,deckStart(L),false);
                    const double y=k*1.65;
                    m.triangle(scheme(spec.series).skirt,{-L,y,1.27},{-deckStart(L),y,1.27},{-deckStart(L),y,.905});
                }
                for(double d:{deckStart(L),length-2.3}){
                    if(grandHikariSet(spec) && d==0.)panel(d,d+2.3,false);
                    else{
                        panel(d,d+.49,false);panel(d+.49,d+1.81,false,true);panel(d+1.81,d+2.3,false);
                    }
                    m.box(spec.series==Series::MaxE4?Paint:Body,{-d-1.15,k*1.624,1.0875},{2.3,.052,.365});
                    const double width=d==deckStart(L)?d-L+2.3:2.3;
                    const double c=width*.5-d-2.3;
                    if(spec.series==Series::MaxE1){
                        m.box(Body,{c,k*1.624,3.547},{width,.052,.454});
                        m.box(Paint,{c,k*1.624,3.774+(h-4.134)/2},{width,.052,h-4.134});
                    }else m.box(spec.series==Series::Sunrise?Paint:Body,{c,k*1.624,3.32+(h-3.68)/2},{width,.052,h-3.68});
                }
            }else{
                if(!observation && !rowByCar(spec) && !citySet(spec) && !spec.osakaLoop() && !spec.eastI()){
                    panel(L,L+.97,false);
                    panel(L+.97,L+2.23,false,true);
                }
                if(spec.eastI()){
                    const int car=role==Car::Lead?0:role==Car::Tail?5:carIndex;
                    easti::laboratory(m,spec,car,k,seats,doors);
                }else if(spec.osakaLoop()){
                    loopWall(m,spec,role,carIndex,k,seats,doors);
                }else if(rowByCar(spec)){
                    const int car=role==Car::Lead?0:role==Car::Tail?spec.cars-1:carIndex;
                    const bool slide=doors && k==(role==Car::Tail?-1:1);
                    const bool detached=role==Car::Coach && separatePanels && !buffetCar(spec,car);
                    saloonWall(detached?nullptr:&m,spec,car,k,seats,!separateChairs||!seats,slide,doors);
                }else if(citySet(spec)){
                    double start=L;
                    for(int gap=0;gap<=4;gap++){
                        const double center=gap==4?length:localEntry(spec,role,gap,carIndex);
                        const double end=gap==4?length:center-(gap==0 && L?.63:.66);
                        if(gap==0 && L)panel(start,end,false);
                        else{
                            // Keep each glass opening clear of a fully
                            // retracted door as it slips behind the wall.
                            double near=start+(gap>0?.688:.138);
                            double far=end-(gap<4?.688:.138);
                            panel(start,near,false);
                            // End cars of E-01 have an accessible WC in
                            // one corner and wheelchair room opposite.
                            bool wc=((shonan(spec) && L) || chuoToilet(spec,carIndex)) && gap==4 && k<0;
                            panel(near,far,!wc);
                            panel(far,end,false);
                            cityBay(m,spec,role,carIndex,gap,k,start,end,seats);
                        }
                        if(gap==4)break;
                        start=2*center-end;
                        panel(end,start,false,true);
                    }
                    if(role==Car::Coach && offsetTrailer(spec,carIndex))
                        m.box(Silver,{-length*.5,1.655*k,3.504},{length-.083,.068,.043});
                }else if(spec.commuter()){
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
                    const bool aft=rearEntry(spec,L);
                    const double landing=length-(aft?rearLanding:.2);
                    if(spec.series!=Series::Sunrise)
                        luggageRack(m,k,-(front+back)*.5,back-front-.094,!spec.conventional());
                    if(spec.fiveAcross()){
                        panel(L+2.23,front,false);
                        if(k==1){
                            vestibule(m,-front,-L-2.23,true);
                            vestibule(m,-back,-landing,false);
                        }
                    }
                    if(spec.series==Series::E956 && L>0.){
                        panel(front,front+.894,false);
                        // Leave a full-height solid bay between the
                        // glazed entrance and the first test window.
                        auto ribbon=[&](double a,double b,double band,Surface finish){
                            auto p=[&](double u,double z){return V{-front-u,k*(finish==Body?1.657:1.664),z};};
                            m.quad(finish,p(a,1.358),p(a+band,1.358),p(b+band,3.27),p(b,3.27));
                        };
                        ribbon(.079,.759,.056,Body);
                        ribbon(.721,.111,.127,Stripe);
                        panel(front+.894,back,true);
                    }else panel(front,back,true);
                    if(aft){
                        if(landing>back+.001)panel(back,landing,false);
                        panel(landing,landing+rearDoorWidth,false,true);
                    }
                    panel(aft?landing+rearDoorWidth:back,length,false);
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
                if(!spec.conventional()){
                    m.box(Linen,{ceilingX,k*.812,h-.407},{litSpan,.288,.056});
                    if(k>0)m.box(Alloy,{ceilingX,0,h-.413},{litSpan,.016,.009});
                }
            }
            m.box(Light,{ceilingX,k*.65,h-.42},{litSpan,.076,.023});
        }
        saloonGlass(m,spec,cabPanes,split);
        if(driving)cockpit(m,spec,role==Car::Tail,animateJunior);
        roofEquipment(m,spec,role,h,collector,arm,carIndex);
        if(citySet(spec) || spec.osakaLoop()){
            // Long central air return, end-to-end diffusers and bright
            // cross fittings over the doorways.
            m.box(Plaster,{x,0,3.385},{span,.481,.05});
            for(int i=-3;i<=3;i++)
                m.box(Silver,{x,i*.054,3.341},{span,.026,.036});
            for(int i=0;i<8;i++)m.box(Console,{x+span*(i-3.5)/8,0,3.353},{span/8-.201,.379,.018});
            for(int k:{-1,1}){
                m.box(Iron,{x,k*.773,3.383},{span,.047,.042});
                m.box(Plaster,{x,k*.547,3.362},{span,.044,.074});
            }
        }
        if(spec.series==Series::Doctor && hasTestPanels(spec) && role!=Car::Coach){
            for(double side:{-1.,1.}){
                V p{-length+spec.bogieInset(),side*1.65,1.458};
                numberPlate(m,p,{0,side,0},{-side,0,0},role==Car::Lead?"923-1":"923-7",.097,Iron,Paint,false);
            }
        }
        // On the Tama and at Fukuyama the ends of the passing cars
        // come into view beside the camera. Stop the stamping at the
        // inside of the side sheets so their colours never overlap.
        const bool boxed=scenicService && (spec.series==Series::E233 || spec.series==Series::Jet500);
        gangwayEnd(m,spec,h,split,role,scheme(spec.series).roof,boxed?sideSheetDepth:0.);
        if(spec.locomotive()){
            double edge=L?-length:0.;
            m.box(Rubber,{edge,0,2.264},{.083,1.463,2.315});
            m.box(Body,{edge+(L?-.049:.049),0,2.264},{.042,1.201,2.06});
            m.box(Seal,{edge+(L?-.077:.077),0,2.626},{.026,.796,.831});
            for(double y:{-.702,.702})
                m.box(Silver,{edge+(L?-.082:.082),y,2.286},{.038,.04,2.084});
        }
        if(role==Car::Lead && !spec.mini()){
            double reach=1.793*1.65/spec.halfWidth();
            m.box(Alloy,{spec.door(),(reach+1.44)*.5,1.245},{1.25,reach-1.44,.045});
            m.box(Yellow,{spec.door(),reach-.03,1.269},{1.22,.043,.005});
        }
    }
    if(p12){
        auto gold=[](Model& part){
            if(auto stripe=part.meshes.extract(Stripe);stripe){
                stripe.key()=Safflower;
                part.meshes.insert(std::move(stripe));
            }
        };
        gold(m);
        if(doors)for(auto& door:*doors)gold(door);
        if(noseDoors)for(auto& leaf:*noseDoors)gold(leaf);
    }
    sizeBody(m,spec);
    if(arm)sizeBody(*arm,spec);
    if(spec.aichi() || spec.momotaro() || (spec.kintaro() && car==1)){
        // These locomotives have a second desk at rest. On an EH500 it
        // sits in the independently turning rear half, facing the wagons.
        const Frame rear=spec.aichi()?aichi::reverse:spec.kintaro()?kintaro::turn:Frame{{-18.2,0,0},{-1,0,0},{0,-1,0}};
        if(spec.kintaro()){
            Model unit=std::move(m);
            m={};
            m.mount(unit,rear);
        }
        Model controls;
        for(int i=0;i<controllerCount(spec,Car::Lead);i++)
            controls.mount(masterHandle(spec,i),handleFrame(spec,{},false,i));
        double a=-speedAngle(0,spec);
        controls.mount(buildPointer(spec),{pointerPosition(spec,0),{1,0,0},{0,std::cos(a),std::sin(a)},
                                          {0,-std::sin(a),std::cos(a)}});
        m.mount(controls,rear);
    }
    if(spec.railCargo() && !separateFreight){
        const auto box=parcel::container();
        const int local=role==Car::Coach?carIndex:0;
        for(int i=0;i<parcel::count(local);i++)
            m.mount(box,{{-parcel::bay(local,i),0,parcel::deck}});
    }
    if(driving && !movingHandle)for(int j=0;j<controllerCount(spec,role);j++){
        auto handle=handleFrame(spec,Motion{},false,j);
        if(role==Car::Tail)handle.origin.x+=spec.deskAdvance(true)-spec.deskAdvance();
        m.mount(masterHandle(spec,j),handle);
    }
    if(!spec.conventional())openWheelWells(m,spec,driving);
    if(role==Car::Coach && hasTestPanels(spec) && !separatePanels)
        m.mount(trialPanels(spec,trialPanel(spec,carIndex)),{});
    if(seats)for(auto& seat:*seats){
        seat.position.y*=spec.halfWidth()/1.65;
        if(role==Car::Tail){
            seat.position.x=-length-seat.position.x;
            seat.position.y*=-1;
            seat.facing+=pi;
        }
    }
    if(spec.aichi()){
        if(cylinderCover)sizeBody(*cylinderCover,spec);
        for(double d:{3.43,9.,14.57})aichi::truck(trucks?*trucks:m,-d,d==9.);
    }else if(spec.kintaro()){
        kintaro::collectorBase(m,car==1,arm!=nullptr);
        for(bool back:{false,true}){
            double x=spec.truckInset(car,back);
            koki::driveTruck(trucks?*trucks:m,back?x-spec.length(car):-x,false);
        }
    }else if(spec.momotaro()){
        for(double d:{3.7,9.1,14.5})koki::driveTruck(trucks?*trucks:m,-d,d==9.1);
    }else if(spec.railCargo()){
        const int local=role==Car::Coach?carIndex:0;
        for(bool back:{false,true}){
            double inset=spec.truckInset(local,back);
            parcel::truck(trucks?*trucks:m,back?inset-spec.length(local):-inset,spec.parcelMotor(local));
        }
    }else if(engine){
        // Build each frame around its actual wheelset centres, including
        // the shorter wheelbase on the two sections of the EH500.
        const auto gear=mechanism(spec,role);
        for(size_t j=1;j<gear.size();j+=2){
            double a=gear[j-1].x,b=gear[j].x;
            truckFrame(trucks?*trucks:m,spec,role,(a+b)*.5,std::abs(a-b)*.5);
        }
    }else if(spec.articulated()){
        const int car=role==Car::Lead?0:role==Car::Tail?spec.cars-1:carIndex;
        if(!steerTrucks)for(int pair=0;pair<(car?1:2);pair++){
            const double x=jacobs::pivot(spec,car,pair);
            const bool turn=role==Car::Tail && !trucks;
            (trucks?*trucks:m).mount(jacobs::chassis(jacobs::truck(spec,car,pair)),{{turn?-length-x:x,0.,0.}});
        }
    }else bogies(m,spec,steerTrucks?nullptr:trucks?trucks:&m,role,carIndex);
    auto reverse=[&](Model& part){
        if(role!=Car::Tail)return;
        for(auto& lamp:part.lamps){
            lamp.center.x=-length-lamp.center.x;
            lamp.center.y=-lamp.center.y;
            lamp.normal.x=-lamp.normal.x;
            lamp.normal.y=-lamp.normal.y;
        }
        for(auto& pair:part.meshes)for(auto& v:pair.second.vertices){
            v.x=-float(length)-v.x;v.y=-v.y;v.nx=-v.nx;v.ny=-v.ny;
        }
    };
    reverse(m);
    // Detached conventional trucks were drawn with the leading
    // overhang even on a reversed cab. Shared Jacobs frames already
    // use the final car coordinates and must not be turned again.
    if(trucks && !spec.articulated())reverse(*trucks);
    if(arm)reverse(*arm);
    if(folds && spec.lse())for(auto& leaf:*folds){
        saloonGlass(leaf,spec,0);
        sizeBody(leaf,spec);
        reverse(leaf);
    }
    if(doors && !spec.locomotive() && !spec.lse())for(auto& group:*doors){
        saloonGlass(group,spec,0);
        sizeBody(group,spec);
        reverse(group);
    }
    return m;
}
}
