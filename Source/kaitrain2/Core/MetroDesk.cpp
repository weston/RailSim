#include "CabDetail.h"

namespace rail::desk {
namespace {
// The glass partition on a subway cab sits very close to the operator.
// Use a short adjustable seat, with its headrest just ahead of the wall.
void operatorSeat(Model& m,const Spec& s){
    auto p=[&](double x,double y,double z){return V{x-s.nose(),meterOffset(s)+y,z};};
    m.box(Rubber,p(.314,0,1.27),{.399,.432,.048});
    for(int k:{-1,1}){
        m.box(Silver,p(.316,k*.153,1.303),{.373,.036,.024});
        for(double x:{.154,.478})m.tube(Iron,p(x,k*.153,1.308),p(x,k*.153,1.323),.017,6);
    }
    m.tube(Iron,p(.316,0,1.304),p(.316,0,1.517),.094,16);
    m.tube(Alloy,p(.316,0,1.507),p(.316,0,1.708),.06,16);
    m.box(Seal,p(.313,0,1.701),{.348,.412,.039});
    m.tube(Silver,p(.326,.163,1.684),p(.444,.337,1.63),.012,9);
    m.tube(Rubber,p(.429,.321,1.632),p(.473,.384,1.608),.023,9);
    upholster(m,CabSlate,p(.338,0,1.787),{.237,.31,.082},{.052,.069,.064});
    upholster(m,Seal,p(.066,0,2.091),{.062,.317,.352},{.038,.066,.052});
    upholster(m,CabSlate,p(.12,0,2.102),{.07,.292,.318},{.05,.078,.081});
    upholster(m,CabSlate,p(.074,0,2.554),{.078,.236,.102},{.051,.068,.059});
    for(int k:{-1,1}){
        m.tube(Alloy,p(.066,.143*k,2.4),p(.066,.143*k,2.493),.014,10);
        m.beam(Iron,p(.136,.29*k,1.753),p(.23,.317*k,1.97),.045,.046);
        upholster(m,Seal,p(.301,.316*k,1.982),{.171,.051,.033},{.027,.028,.018},false);
    }
}

void gooseneck(Model& m,V at){
    m.tube(Silver,at,at+V{0,0,.017},.038,14);
    V prev=at;
    for(int j=1;j<=11;j++){
        double a=1.346*j/11.;
        V q=at+V{.024*std::sin(a)-.052*(1.-std::cos(a)),
                 .175*(1.-std::cos(a)),.199*std::sin(a)};
        m.tube(Iron,prev,q,.009,8);
        if(j==11)m.tube(Rubber,q,q+(q-prev)*3.4,.021,12);
        prev=q;
    }
}

// Osaka has a second screen on a returned wing. The travelling tablet
// sits on its own yoke above the worktop, clear of the forward view.
void osaka(Model& m,V face){
    auto b=face+V{.02,-.317,0};
    m.box(Seal,b,{.053,.177,.268});
    for(int k=0;k<6;k++)for(int j:{-1,1}){
        V p=b+V{-.029,.04*j,.108-k*.042};
        m.box(k==3?Yellow:k==4?RedLight:Iron,p,{.009,.061,.033});
        m.box(Silver,p-V{.005,0,0},{.003,.034,.005});
    }
    Model wing;
    wing.box(Seal,{.064,0,0},{.139,.568,.379});
    wing.box(Rubber,{-.027,0,.184},{.113,.597,.024});
    screen(wing,{{-.014,0,0}},1,.524);
    wing.box(Seal,{-.115,0,-.211},{.46,.574,.069});
    wing.box(Iron,{-.333,0,-.225},{.057,.579,.052});
    wing.box(Console,{.004,0,-.684},{.376,.574,.836});
    callSet(wing,{-.186,.153,-.167},true);
    keys(wing,{-.093,-.099,-.166},4,true);
    m.mount(wing,plane(face+V{-.088,-.682,.004},.438));
    V p=face+V{.25,-.477,.306};
    m.box(Rubber,p+V{.023,0,-.087},{.051,.044,.201});
    m.box(Seal,p,{.055,.252,.159});
    m.box(Iron,p-V{.024,0,0},{.017,.228,.136});
    m.decal(Panel,p+V{-.033,.106,.061},p+V{-.033,.106,-.061},
            p+V{-.033,-.106,-.061},p+V{-.033,-.106,.061},.501,.002,.749,.281);
    for(int k:{-1,1})m.box(Console,p+V{-.018,.109*k,-.074},{.042,.021,.036});
    keys(m,face+V{-.234,-.291,-.163},3,true);
}

void ginza(Model& m,V face){
    screen(m,plane(face+V{-.006,-.447,0},0,.224),1,.475);
    V p=face+V{.02,-.834,0};
    m.box(CabGreen,p,{.105,.151,.36});
    m.box(Iron,p+V{-.155,0,-.157},{.274,.167,.062});
    V c=p+V{-.055,.078,0};
    m.box(Seal,c,{.024,.069,.265});
    for(int i=0;i<4;i++)indicator(m,c+V{-.017,0,.089-i*.06},i==0?Display:Iron);
    keys(m,face+V{-.182,-.402,-.167},4,true);
    gooseneck(m,face+V{-.295,-.649,-.165});
    for(int k:{-1,1}){
        V q=face+V{-.29,-.292+k*.044,-.166};
        m.tube(Seal,q,q+V{0,0,.015},.033,12);
        m.tube(Linen,q+V{0,0,.015},q+V{0,0,.029},.027,12);
    }
    // Separate the yellow station panel from the main cast console.
    p=face+V{.091,.722,.39};
    m.box(Linen,p,{.181,.247,.554});
    for(int j=-1;j<=1;j++){
        V q=p+V{-.093,0,j*.13};
        m.box(Iron,q,{.025,.208,.112});
        for(int k=-1;k<=1;k++)indicator(m,q+V{-.017,k*.065,0},k==j?RedLight:Rubber);
    }
}
}

void metro(Model& m,const Spec& spec){
    if(spec.ginzaSet())operatorSeat(m,spec);
    bool tokyo=spec.bodySeries()==Series::Ginza;
    V face{-spec.nose()+.937,meterOffset(spec),2.736+deskRise(spec)};
    const Surface enamel=tokyo?CabGreen:Seal;
    roundSpeedometer(m,spec,face);
    m.box(enamel,face+V{.167,0,-.564},{.316,1.583,.852});
    m.box(Iron,face+V{.209,-.723,-.381},{.317,2.92,.942});
    m.box(Seal,face+V{.209,-.723,.071},{.332,2.928,.194});
    m.box(enamel,face+V{.098,tokyo?-.035:.148,-.005},
          {.109,tokyo?1.623:1.241,.366});
    m.box(Rubber,face+V{.211,-.674,.178},{.364,2.844,.022});
    for(double y:{-.966,.107}){
        m.box(Seal,face+V{.214,y,.191},{.114,.743,.008});
        for(int i=-6;i<=6;++i)m.box(Iron,face+V{.217,y+.055*i,.196},{.096,.024,.004});
    }
    // Driver shelf and single combined master controller.
    m.box(enamel,face+V{-.118,-.026,-.217},{.545,1.602,.082});
    m.box(Rubber,face+V{-.368,-.026,-.243},{.056,1.616,.052});
    m.box(Silver,face+V{-.39,-.026,-.199},{.004,1.566,.008});
    masterStand(m,face+V{0,-face.y,0}+pivot(spec,0),tokyo?CabGreen:Console);
    screen(m,plane(face+V{-.009,.387,0},0,tokyo?.224:.122),0,.439,true);
    m.box(Iron,face+V{.013,.683,.003},{.083,.117,.317});
    for(int i=-2;i<=2;i++)indicator(m,face+V{-.033,.683,.057*i},i==2?Yellow:i==0?Display:Seal);
    keys(m,face+V{-.2,.324,-.166},3,!tokyo);
    callSet(m,face+V{-.207,.59,-.169},false);
    if(tokyo)ginza(m,face);
    else osaka(m,face);
}
}
