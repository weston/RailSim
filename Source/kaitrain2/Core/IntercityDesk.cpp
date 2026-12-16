#include "CabDetail.h"

namespace rail::desk {
namespace {
using enum Series;
// The screen returns are measured in radians towards the driver. The
// desk origin is at the height and longitudinal plane of the speed dial.
struct Trim {
    Surface shell,face,edge;
    double left,right,rake;
};
Trim trim(Series id){
    switch(id){
        case Rapit:      return {CabBlue,Seal,Silver,0.,0.,0.};
        case Sunrise:    return {CabMist,CabGreen,Timber,0.,0.,0.};
        case GSE:        return {Console,Iron,Carmine,-.17,.183,.177};
        case LSE:        return {CabGreen,CabSlate,Alloy,-.195,.219,.176};
        case VSE:        return {CabMist,CabSlate,Linen,-.282,.248,.214};
        case Hinotori:   return {Seal,Rubber,Bronze,-.225,.13,.266};
        case Shimakaze:  return {CabMist,CabBlue,Enamel,-.149,.278,.179};
        case WhiteSonic: return {CabSlate,CabBlue,Silver,-.142,.219,.172};
        case Laview:     return {Enamel,CabSlate,Yellow,-.154,.269,.218};
        case Spacia:     return {Linen,Iron,Bronze,-.196,.199,.14};
        case ShikiShima: return {Timber,Console,Bronze,-.238,.267,.111};
        case Mizukaze:   return {CabGreen,Seal,Bronze,-.218,.292,.124};
        case Saphir:     return {CabBlue,CabSlate,Silver,-.221,.21,.213};
        case E353:       return {CabSlate,Iron,Silver,-.109,.124,.173};
        case E259:       return {CabSlate,Iron,Carmine,-.106,.142,.192};
        default:         return {CabSlate,Console,Enamel,-.095,.18,.209};
    }
}

// 7004 carries a single master controller in a shallow upper cab.
// A separate face of round instruments leaves the timetable on the left.
void hakone(Model& m,const Spec& s,const Trim& t){
    m.box(t.shell,{-.154,0,-.248},{.624,2.244,.063});
    m.box(Iron,{-.157,0,-.216},{.609,2.236,.014});
    m.tube(t.shell,{-.465,-1.118,-.246},{-.465,1.118,-.246},.033,12);
    m.box(t.shell,{.108,0,-.017},{.153,2.211,.372});
    m.box(t.face,{.029,0,-.006},{.044,2.127,.353});
    m.box(Rubber,{.055,0,.193},{.224,2.227,.028});
    m.box(Alloy,{-.059,0,.181},{.012,2.222,.015});
    m.box(t.shell,{.063,0,.214},{.185,2.101,.019});
    for(int side:{-1,1}){
        auto p=V{.062,side*.642,.225};
        m.box(Seal,p,{.152,.611,.011});
        for(int i=-5;i<=5;i++)m.box(Iron,p+V{0,i*.052,.009},{.134,.024,.01});
    }
    circularMeter(m,{0,meterOffset(s),0});
    for(int i=0;i<2;i++)dial(m,{-.019,.534+i*.246,.017},.106,i);
    for(int i=0;i<2;i++)dial(m,{-.019,-.076-i*.198,.033},.085,2+i);
    for(double y:{-.278,-.077,.537,.779})m.box(Silver,{-.002,y,-.109},{.019,.093,.021});
    schedule(m,{.005,-.635,-.017},.329);
    for(int k:{-1,1}){
        m.box(Seal,{-.013,k*.968,-.001},{.041,.097,.319});
        for(int j=-1;j<=1;j++)
            indicator(m,{-.044,k*.968,j*.108},k==1 && !j?Light:k<0 && j==1?Yellow:Iron);
    }
    m.box(Seal,{-.053,.22,.159},{.084,.316,.018});
    m.box(CabGreen,{-.111,.22,.179},{.052,.304,.012});
}

void counter(Model& m,const Spec& s,const Trim& t){
    // The shallow console above the observation gallery ends just short
    // of the upper deck. Nothing drops into the front row of windows.
    const bool high=s.loft() || s.series==Mizukaze;
    const double half=high?1.199:s.series==Laview?1.307:1.347;
    m.box(t.shell,{.029,0,-.273},{.937,half*2,.098});
    m.box(Rubber,{.043,0,-.224},{.941,half*2-.025,.011});
    m.tube(t.shell,{-.44,-half,-.274},{-.44,half,-.274},.049,18);
    m.tube(t.edge,{-.484,-half,-.28},{-.484,half,-.28},.008,10);
    if(high){
        m.box(t.face,{.386,0,-.051},{.463,2.369,.375});
        m.box(Seal,{.193,0,.14},{.321,2.382,.019});
        m.box(t.edge,{.18,0,.117},{.29,2.388,.014});
    }else if(s.laview()){
        // Tuck the lower ducts inboard of the spherical nose.
        m.box(t.face,{.276,0.,-.028},{.343,2.493,.371});
        m.box(Console,{.148,0.,-.735},{.261,1.75,.984});
        m.box(Seal,{.016,0.,-.514},{.014,1.577,.281});
        for(int j=-3;j<=3;j++)m.box(Iron,{.006,0.,-.518+j*.037},{.013,1.541,.015});
        for(int k:{-1,1}){
            m.box(t.shell,{.075,k*1.138,-.601},{.332,.203,.727});
            V foot{-.137,meterOffset(s)+.19*k,-1.133};
            m.tube(Iron,foot-V{0,.094,0},foot+V{0,.094,0},.031);
            m.beam(Rubber,foot-V{.071,0,.026},foot+V{.13,0,.067},.151,.024);
        }
    }else{
        // Recess for the driver's knees, including a foot rest, two pedal
        // pads and the service covers behind the opposite window.
        m.box(Console,{.393,0,-.661},{.43,2.567,1.367});
        m.box(t.face,{.295,0,-.026},{.38,2.636,.373});
        // Keep the air duct inside the tapered cheeks under the Rapi:t's windscreen.
        m.box(Iron,{.686,0,-.644},{.238,s.kansai()?2.073:2.501,1.305});
        for(int side:{-1,1}){
            m.box(t.shell,{-.032,side*1.163,-.813},{.647,.315,.99});
            m.box(Seal,{-.359,side*1.163,-.58},{.013,.281,.211});
            for(int i=-3;i<=3;i++)
                m.box(Iron,{-.367,side*1.163,-.58+i*.025},{.013,.215,.009});
            V foot{-.025,meterOffset(s)+.19*side,-1.081};
            m.tube(Iron,foot-V{0,.094,0},foot+V{0,.094,0},.031);
            m.beam(Rubber,foot-V{.071,0,.026},foot+V{.13,0,.067},.151,.024);
        }
        for(int j=0;j<3;j++){
            V plate{.823,(j-1)*.78,-.328};
            m.box(Seal,plate,{.036,.723,.517});
            for(int i=-3;i<=3;i++)
                m.box(Iron,plate+V{.019,0,i*.043},{.021,.574,.018});
        }
    }
    double lip=high?.164:.189;
    m.box(Seal,{.303,0,lip},{.467,2*half,.04});
    for(int k:{-1,1}){
        V p{.316,k*.674,lip+.023};
        m.box(Rubber,p,{.182,.786,.008});
        for(int j=-7;j<=7;j++)m.box(Iron,p+V{0,j*.05,.005},{.12,.021,.004});
    }
}

void chair(Model& m,const Spec& s,const Trim& t){
    const double y=meterOffset(s),z=s.loft()?-.785:-.935;
    if(s.gse() || s.articulated()){
        // Above the panorama the driver sits on a low fixed cushion.
        // Keep the entire frame above the observation room ceiling.
        m.box(Seal,{-1.298,y,-.286},{.47,.519,.071});
        upholster(m,Fabric,{-1.277,y,-.229},{.236,.248,.042},{.038,.025,.021});
        m.beam(Fabric,{-1.453,y,-.207},{-1.548,y,.443},.465,.093);
        upholster(m,Fabric,{-1.552,y,.499},{.065,.17,.085},{.038,.042,.039});
        if(s.gse())m.box(Console,{-1.665,0,.152},{.069,2.972,1.092});
        return;
    }
    if(s.mizukaze()){
        // The 87's suspended seat sits directly over the deck passage.
        m.box(Seal,{-1.239,y,-.428},{.475,.526,.091});
        upholster(m,Fabric,{-1.218,y,-.368},{.235,.247,.057},{.045,.02,.031});
        m.beam(Fabric,{-1.445,y,-.374},{-1.53,y,.363},.488,.129);
        upholster(m,Fabric,{-1.531,y,.399},{.069,.183,.096},{.017,.041,.045});
        return;
    }
    if(s.loft() || s.series==Mizukaze){
        // The folding seat rides in the aft recess, behind the wall of
        // the observation room, with the driver's legs under the desk.
        m.box(Seal,{-1.271,y,z-.074},{.435,.507,.089});
        m.box(Fabric,{-1.266,y,z},{.417,.467,.097});
        m.beam(Fabric,{-1.455,y,z},{-1.527,y,z+.77},.458,.123);
        m.box(Fabric,{-1.521,y,z+.843},{.123,.31,.176});
        m.box(Console,{-1.635,0,-.204},{.074,2.938,1.699});
        return;
    }
    m.box(Seal,{-1.032,y,z-.087},{.441,.424,.092});
    m.box(Fabric,{-1.031,y,z},{.498,.474,.11});
    m.tube(Fabric,{-.786,y-.234,z},{-.786,y+.234,z},.061,12);
    m.tube(Iron,{-1.042,y,-1.42},{-1.042,y,z-.128},.083,16);
    m.beam(Fabric,{-1.273,y,z},{-1.424,y,z+.736},.474,.124);
    for(int k:{-1,1}){
        double a=y+k*.221;
        m.tube(Fabric,{-1.28,a,z},{-1.415,a,z+.728},.061,10);
        m.tube(t.edge,{-1.412,y+k*.071,z+.72},{-1.412,y+k*.071,z+.899},.014,10);
    }
    m.box(Seal,{-1.412,y,z+.921},{.128,.367,.215});
    m.box(Fabric,{-1.362,y,z+.928},{.086,.357,.207});
    if(s.sonic() || s.kintetsu() || s.laview() || s.spacia() || s.saphir() || s.shiki())return; // Clear partition to the observation seats.
    if(s.azusa()){
        m.box(Console,{-1.555,0,.302},{.078,2.514,.209});
        m.box(CabSlate,{-1.601,0,-.501},{.058,2.523,1.417});
        return;
    }
    // Keep the vestibule light out of the upper half of the windscreen.
    {
        m.box(t.face,{-1.555,0,.466},{.064,3.105,.417});
        for(int k:{-1,1}){
            m.box(Seal,{-1.552,1.174*k,-.153},{.07,.698,.826});
            m.box(Console,{-1.51,1.174*k,-.143},{.04,.609,.712});
            m.box(Enamel,{-1.485,1.174*k,.149},{.014,.208,.027});
        }
    }
}

void controls(Model& m,const Spec& s,const Trim& t){
    const auto gate=pivot(s,0);
    if(s.twinLevers()){
        for(int i=0;i<2;i++){
            const auto p=pivot(s,i);
            m.box(t.shell,p,{.278,.149,.032});
            m.box(Silver,p+V{0,0,.018},{.246,.134,.006});
            m.box(Seal,p+V{0,0,.022},{.232,.046,.004});
            for(int j=-5;j<=5;j++)m.box(j==0?Carmine:Rubber,p+V{.021*j,.042,.022},{.004,j%2?.013:.022,.005});
        }
        keys(m,{-.241,.601,-.212},5,true);
    }else{
        masterStand(m,gate,t.face);
        keys(m,gate+V{.037,-.387,-.004},4,true);
        keys(m,gate+V{.135,-.387,-.004},4);
    }
    // Guarded emergency pushbutton.
    V red{-.191,s.loft()?.94:1.23,-.212};
    m.tube(Silver,red,red+V{0,0,.024},.052,16);
    m.tube(Carmine,red+V{0,0,.023},red+V{0,0,.061},.037,16);
    for(int k:{-1,1})m.box(Alloy,red+V{0,k*.059,.042},{.087,.011,.09});
    if(!s.twinLevers()){
        auto q=red-V{.169,0,0};
        m.tube(Seal,q,q+V{0,0,.021},.046);
        m.tube(t.edge,q+V{0,0,.021},q+V{0,0,.031},.041);
    }
    for(int j=0;j<4;j++){
        V p{-.346,-.832+.109*j,-.214};
        m.tube(Iron,p,p+V{0,0,.022},.034,12);
        auto direction=V{j==1?-.034:.013,0,.047};
        m.tube(Silver,p+V{0,0,.02},p+direction,.011,9);
        m.tube(Seal,p+direction,p+direction*1.46,.018,10);
    }
    if(s.kintetsu())callSet(m,{-.29,1.389,-.09},false);
    else callSet(m,{-.209,s.loft()?-1.049:-1.188,-.217},s.series!=GSE && s.series!=Rapit);
}

// The low SV01 driving desk occupies only the left side of the cab.
// A glazed aisle and steps behind it preserve the central sightline.
void islandDesk(Model& m,const Spec& s){
    const double y=meterOffset(s);
    m.box(Console,{.215,.683,-.806},{.625,1.434,1.082});
    m.box(CabSlate,{-.087,.679,-.318},{.853,1.472,.181});
    m.box(Iron,{-.076,.678,-.226},{.849,1.453,.019});
    m.box(Seal,{.12,.631,-.02},{.164,1.274,.394});
    m.box(Console,{.032,.632,-.013},{.027,1.248,.359});
    m.box(Rubber,{.061,.638,.185},{.209,1.286,.022});
    m.box(Seal,{.087,1.344,-.121},{.145,.175,.195});
    m.beam(Seal,{.085,1.26,.119},{.085,1.427,-.035},.141,.066);
    m.box(Seal,{-.037,1.338,-.104},{.636,.162,.073});
    m.box(Seal,{-.032,.008,-.016},{.146,.031,.407});
    m.box(CabSlate,{-.133,1.482,-.656},{1.096,.176,1.267});
    circularMeter(m,{.004,y,0});
    for(int k:{-1,1}){
        dial(m,{.015,y+k*.304,.016},.104,k==1?0:1);
        m.box(Bronze,{.009,y+k*.304,-.131},{.013,.154,.039});
        m.box(Seal,{-.001,y+k*.304,-.129},{.013,.142,.024});
        for(int j=-1;j<=1;j++)indicator(m,{.004,y+.466*k,.067*j},j==1?Yellow:Iron);
    }
    // Right-hand pedestal with raised rim and recessed timetable monitor.
    m.box(Console,{-.402,-.827,-.799},{.887,.913,1.087});
    m.box(CabSlate,{-.42,-.827,-.262},{.941,.963,.088});
    m.box(MossFabric,{-.422,-.827,-.51},{.914,.923,.057});
    m.box(Iron,{-.056,-.374,-.107},{.274,.527,.226});
    m.box(Console,{-.16,-.365,.014},{.169,.5,.336});
    m.box(Seal,{-.244,-.366,.029},{.035,.448,.286});
    schedule(m,{-.265,-.365,.027},.386);
    m.box(CabSlate,{-.572,1.344,-.298},{.453,.377,.172});
    m.box(CharcoalWeave,{-.602,1.329,-.219},{.242,.276,.026});
    m.box(CabSlate,{-.824,.674,-1.28},{.647,1.476,.048});
    for(int j:{-1,1})m.box(Rubber,{-.681,y+.213*j,-1.238},{.217,.133,.044});
}

void traditional(Model& m,const Spec& s,const Trim& t){
    const bool airport=s.series==Rapit;
    V p{0,meterOffset(s),0};
    circularMeter(m,p+V{.012,0,0});
    m.box(t.face,{.082,.373,0},{.103,1.86,.386});
    visor(m,t.shell,{-.059,.399,.002},.933,.211,.215);
    for(int j=0;j<(airport?4:3);++j){
        double shift=j==0?.326:-.299*j;
        V d=p+V{.015,shift,airport?0.:-.013};
        const bool small=j==3;
        const double r=small?.089:.115;
        dial(m,d,r,j);
        if(airport){
            m.tube(Silver,d+V{.004,0,0},d+V{.014,0,0},r+.011,32);
            m.tube(Seal,d+V{.009,0,0},d+V{.016,0,0},r+.018,32);
        }else m.box(Seal,d+V{.04,0,0},{.051,.274,.25});
        if(!small){
            m.box(Iron,d+V{.007,0,-.144},{.014,.09,.028});
            m.box(Linen,d+V{-.001,0,-.144},{.003,.068,.009});
        }
    }
    for(int i=-1;i<=1;i++){
        V q{.017,1.197,i*.09};
        indicator(m,q,i==0?RedLight:Iron);
    }
    for(int i=0;i<12;i++)m.box(i==2?Yellow:i==7?Display:Iron,{.018,1.005-i*.112,.168},{.034,.079,.026});
    schedule(m,{-.017,-.808,-.016},.378);
    for(int k:{-1,1})rotary(m,{.049,-1.156,k*.064},k>0);
    if(airport){
        // A switch pod echoes the portholes of the saloon.
        for(int i=-1;i<=1;i++){
            V b{-.142,-.695+i*.106,-.213};
            m.tube(Silver,b,b+V{0,0,.023},.042,16);
            m.tube(i==0?Carmine:Seal,b,b+V{0,0,.029},.033,16);
        }
    }else keys(m,{-.131,-.562,-.21},6,true);
}

void glassDesk(Model& m,const Spec& s,const Trim& t){
    const auto id=s.series;
    const double y=meterOffset(s);
    const bool cruise=id==ShikiShima || id==Mizukaze;
    const bool island=id==Laview || id==Spacia;
    const bool wide=id==WhiteSonic || id==E353 || id==E259 || id==Skyliner;
    const bool loft=s.loft();
    roundSpeedometer(m,s,{0,y,0});
    // Match each raked monitor to a separate removable bay. The sides
    // of an outer bay turn back in towards the seat.
    auto bay=[&](V p,double w,int number,double angle){
        auto f=plane(p,angle,t.rake);
        Model recess;
        recess.box(t.face,{.081,0,0},{.157,w,.331});
        recess.box(Seal,{.052,0,.147},{.241,w+.003,.052});
        recess.box(t.edge,{-.062,0,.174},{.023,w,.011});
        for(int k:{-1,1}){
            V q{-.022,k*(w*.5-.016),0};
            recess.box(t.shell,q,{.047,.032,.311});
            for(double h:{-.108,.118})recess.tube(Silver,q+V{-.029,0,h},q+V{-.021,0,h},.005,8);
        }
        screen(recess,{},number,w-.037,loft || island,wide);
        m.mount(recess,f);
    };
    m.box(t.face,{.072,y,0},{.078,.428,.337});
    m.box(t.edge,{.027,y,.173},{.056,.437,.011});
    for(int k:{-1,1})for(int j=-1;j<=1;j++){
        auto p=V{.025,y+k*.17,.054*j};
        m.box(Rubber,p,{.018,.052,.043});
        m.box(k==1 && j==0?Display:k==-1 && j==1?Yellow:Iron,p-V{.011,0,0},{.006,.033,.013});
    }
    const double side=loft?.429:wide?.497:.472;
    const double depth=loft?-.036:cruise?-.065:-.044;
    bay({depth,y+side,0},side+.012,0,t.left);
    bay({depth,y-side,0},side+.012,1,t.right);

    if(loft){
        // A pair of small vent wheels fits on the shallow upper deck.
        for(int k:{-1,1}){
            V p{.058,k*1.037,-.022};
            m.box(t.shell,p+V{.042,0,0},{.115,.245,.273});
            m.tube(t.edge,p-V{.046,0,0},p,.083,20);
            m.tube(Seal,p-V{.052,0,0},p-V{.04,0,0},.071,20);
            for(int i=-2;i<=2;i++)m.box(Iron,p+V{-.053,0,i*.023},{.012,.128-.009*i*i,.007});
        }
        bay({-.141,-.696,-.011},.415,2,.323);
    }else if(wide){
        // A stepped radio and monitor pedestal faces back towards the
        // driver's seat, with the controls along the sloping inner edge.
        const bool skyliner=id==Skyliner;
        double turn=skyliner?.527:.344;
        auto f=plane({skyliner?-.214:-.144,skyliner?-.438:-.64,-.012},turn);
        Model wing;
        wing.box(t.shell,{.078,0,-.584},{.379,.682,1.534});
        wing.box(t.face,{-.111,0,-.066},{.039,.668,.474});
        screen(wing,{{-.141,0,0}},2,.522,false,true);
        wing.box(t.shell,{-.155,0,-.594},{.103,.553,.511});
        for(int j=-5;j<=5;++j)
            wing.box(Iron,{-.208,0,-.595+.028*j},{.01,.452,.011});
        wing.box(t.shell,{-.215,0,-.21},{.275,.672,.086});
        keys(wing,{-.239,0,-.157},5);
        wing.tube(Enamel,{-.351,-.329,-.211},{-.351,.329,-.211},.022,10);
        for(int k:{-1,1})indicator(wing,{-.129,k*.283,0},k==1?Carmine:Light);
        m.mount(wing,f);
        m.box(Rubber,{.038,-1.016,.005},{.113,.245,.328});
        for(int j=-1;j<=1;j++)
            m.box(Iron,{-.014,-1.012,j*.077},{.039,.205,.061});
    }else{
        double turn=cruise?.421:island?.296:.245;
        bay({depth-.126,y-2*side-.041,-.004},.469,2,turn);
        const double x=cruise?-.284:-.232;
        V anchor{x,-1.031,0};
        if(id==ShikiShima)anchor.y=-1.102;
        m.box(t.shell,anchor+V{.102,0,0},{.292,.282,.357});
        m.box(Seal,anchor-V{.029,0,0},{.034,.218,.331});
        for(int j=0;j<3;j++){
            const V p=anchor+V{-.048,0,.111-.107*j};
            if(cruise)rotary(m,p,j%2!=0);
            else indicator(m,p,j==0?Yellow:j==1?RedLight:Iron);
        }
        if(cruise){
            m.tube(t.edge,{-.447,-1.221,-.226},{-.447,1.245,-.226},.009,10);
            m.box(t.edge,{.269,0,.209},{.007,2.567,.005});
        }
        if(island){
            // Faceted cover over the route screen, enamel on Laview.
            for(int k:{-1,1}){
                auto a=V{-.076,y+k*.226,.158},b=V{-.162,y+k*.716,.176};
                m.beam(t.shell,a,b,.093,.037);
                m.beam(t.edge,a-V{.056,0,.011},b-V{.056,0,.011},.009,.01);
            }
        }
    }
}
}

void intercity(Model& m,const Spec& s){
    const auto t=trim(s.series);
    Model desk;
    if(s.lse())hakone(desk,s,t);
    else if(s.kintetsu())islandDesk(desk,s);
    else {
        counter(desk,s,t);
        if(s.series==Sunrise || s.series==Rapit)traditional(desk,s,t);
        else glassDesk(desk,s,t);
    }
    chair(desk,s,t);
    if(s.kintetsu())controls(desk,s,{Console,Seal,Silver,0.,0.,0.});
    else controls(desk,s,t);
    m.mount(desk,{{-s.nose()+.937,0,2.736+deskRise(s)}});
}
}
