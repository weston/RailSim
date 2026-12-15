#include "Shima.h"
#include "NumberPlate.h"

namespace rail::shima {
Model chair(){
    Model m,back;
    // Perforated leather centre panel, padded wraparound headrest with
    // speaker grilles, calf support, and a folded rear tray.
    upholster(m,IvoryWeave,{.022,0,-.054},{.24,.261,.069},{.061,.046,.044});
    upholster(m,GoldWeave,{.018,0,-.135},{.227,.266,.046},{.039,.033,.026},false);
    upholster(m,IvoryWeave,{.211,0,-.269},{.062,.249,.155},{.041,.062,.041},false);
    upholster(back,GoldWeave,{-.067,0,.405},{.077,.267,.422},{.047,.057,.056});
    upholster(back,IvoryWeave,{.027,0,.128},{.083,.261,.136},{.057,.039,.037},false);
    upholster(back,IvoryWeave,{.007,0,.441},{.068,.257,.173},{.049,.047,.036},false);
    for(int j:{-1,1}){
        const double y=.297*j;
        upholster(m,GoldWeave,{.036,y,-.024},{.236,.041,.193},{.032,.023,.051},false);
        upholster(m,IvoryWeave,{.051,y,.176},{.208,.039,.031},{.044,.022,.018},false);
        m.box(Seal,{.185,y,.118},{.091,.089,.038});
        m.box(Silver,{.237,y,.129},{.039,.072,.038});
        m.box(Alloy,{.041,y,.204},{.084,.043,.009});
        for(int i=-1;i<=1;i++)m.box(CharcoalWeave,{.041+.023*i,y,.211},{.014,.034,.006});
        upholster(back,IvoryWeave,{.044,j*.2,.446},{.071,.062,.181},{.039,.029,.052},false);
        upholster(back,IvoryWeave,{.091,j*.219,.723},{.123,.062,.122},{.064,.043,.064},false);
        back.tube(Bronze,{.128,j*.166,.733},{.128,j*.152,.733},.045,12);
        back.tube(CharcoalWeave,{.128,j*.153,.733},{.128,j*.15,.733},.037,12);
        back.box(Alloy,{-.146,j*.206,.307},{.019,.033,.286});
    }
    upholster(back,Linen,{.092,0,.738},{.065,.146,.102},{.026,.041,.045});
    back.box(Stripe,{.159,0,.743},{.005,.063,.008});
    back.box(GoldWeave,{-.149,0,.324},{.026,.208,.129});
    back.tube(Silver,{-.162,-.162,.503},{-.162,.162,.503},.017,11);
    back.box(Console,{-.172,0,.501},{.039,.04,.049});
    back.box(SandWeave,{-.145,0,.074},{.018,.375,.115});
    constexpr double a=.107;
    m.mount(back,{{-.174,0,.01},{std::cos(a),0,std::sin(a)},{0,1,0},{-std::sin(a),0,std::cos(a)}});
    return m;
}

namespace {
void lockers(Model& m,double d,double sign,int count){
    for(int i=0;i<count;i++){
        const double x=-d-i*.398;
        for(int j=0;j<3;j++){
            const double z=deck+.357+j*.562;
            m.box(CabSlate,{x,sign*1.248,z},{.401,.596,.573});
            m.box(CabBlue,{x,sign*.935,z},{.387,.033,.547});
            m.box(Console,{x+.134,sign*.914,z-.044},{.064,.024,.107});
            m.box(Alloy,{x+.134,sign*.892,z-.039},{.033,.028,.079});
            m.box(Plaster,{x-.116,sign*.916,z+.217},{.083,.014,.045});
        }
    }
}
void lobby(Model& m,double d,double width){
    const double x=-d;
    for(int k:{-1,1}){
        m.box(CamphorWood,{x,k*1.027,2.296},{width,.997,2.287});
        m.box(Silver,{x,k*.496,2.296},{width+.028,.042,2.292});
    }
    m.box(Oak,{x,0,3.297},{width,1.018,.238});
    m.box(Glazing,{x,0,2.229},{.019,.942,1.899});
    m.box(Seal,{x,0,3.301},{width+.028,.779,.151});
    for(int k:{-1,1})m.box(StripLamp,{x+k*(width+.027)*.5,0,3.297},{.004,.471,.023});
}
void premium(Model& m,const Plan& p,Seating* seats,bool separate){
    const double start=p.first-.625,end=p.at(p.rows-1)+.625,range=end-start;
    const double x=-.5*(start+end),f=p.height(),h=p.cab()?4.021:3.61;
    const double side=p.car==5?-1.:1.;
    if(p.cab()){
        m.box(Carpet,{x,0,f-.056},{range+.086,3.158,.112});
        m.box(CamphorWood,{x,0,1.431},{range,3.096,.61});
        for(int j=0;j<4;j++){
            const double z=deck+(j+.5)*(f-deck)/4.;
            m.box(Carpet,{-end-.828+.233*j,0,z},{.236,1.074,.18});
            m.box(Alloy,{-end-.942+.233*j,0,z+.092},{.027,1.076,.017});
        }
        for(int k:{-1,1}){
            m.box(CamphorWood,{-end-.574,k*1.065,2.172},{1.168,1.017,2.036});
            m.box(Oak,{-end-.06,k*1.058,3.55},{.079,1.077,.729});
            m.tube(Silver,{-end-.017,k*.536,2.629},{-end-1.022,k*.536,1.934},.023,9);
            lockers(m,16.657,k,3);
            lockers(m,19.426,k,4);
        }
        lobby(m,16.433,.092);
    }else{
        lobby(m,start-.057,.095);
        lobby(m,end+.061,.103);
        const double x=p.car==1?-1.798:-18.05;
        for(int k:{-1,1})m.box(CabBlue,{x,k*1.041,2.251},{3.326,1.002,2.19});
    }
    // A translucent rack and four reading lights above each window.
    m.box(Linen,{x,0,h+.029},{range,2.749,.061});
    for(int k:{-1,1}){
        const double y=k*1.05;
        m.box(CamphorWood,{x,k*.763,h-.051},{range,.469,.127});
        m.box(StripLamp,{x,k*.509,h-.025},{range,.032,.038});
        m.box(Plaster,{x,k*.816,h-.117},{range,.353,.027});
        m.box(Glazing,{x,k*1.218,h-.202},{range,.714,.038});
        m.box(Silver,{x,k*.841,h-.186},{range,.031,.072});
        for(int j=0;j<p.rows;j++){
            double d=-p.at(j);
            m.box(Plaster,{d-.612,y,h-.094},{.027,.34,.236});
            for(int i=0;i<4;i++)
                m.box(StripLamp,{d+(i-1.5)*.281,k*.787,h-.134},{.206,.042,.009});
        }
        m.box(Plaster,{x,k*1.529,f+.054},{range,.053,.111});
    }
    m.box(RiverWeave,{x,.348*side,f+.002},{range,.549,.003});
    for(int j=0;j<p.rows*4;j++)for(int k:{-1,1}){
        double d=-start-.313*j;
        m.beam(Carpet,{d,.348*side,f+.004},{d-.124,.348*side+k*.246,f+.004},.061,.002);
    }
    if(p.car==1){
        m.box(CharcoalWeave,{-p.first-.625,1.069,f+.014},{2.374,.938,.024});
        m.tube(Silver,{-p.first+.431,1.449,f+.61},{-p.first-1.633,1.449,f+.61},.022,10);
        for(int j=0;j<2;j++)m.box(Alloy,{-p.at(j),1.032,f+.035},{.084,.379,.026});
    }
    const Model cushion=separate?Model{}:chair();
    for(int row=0;row<p.rows;row++)for(int col=0;col<3;col++){
        if(!p.fitted(row,col))continue;
        V at{-p.at(row),p.lateral(col),f+.469};
        if(seats)seats->push_back({at,p.car==5?-pi:0.});
        m.box(Console,at+V{0,0,-.306},{.254,.274,.242});
        m.box(Alloy,at+V{0,0,-.436},{.412,.357,.062});
        if(!separate)m.mount(cushion,{at,{side,0,0},{0,side,0}});
    }
}
}
void interior(Model& m,const Spec& s,Plan p,Seating* seats,bool separate){
    const double hi=s.length(p.car),lo=p.cab()?seam:0.;
    if(!p.cafe())m.box(Carpet,{-(hi+lo)*.5,0,deck-.048},{hi-lo,3.191,.096});
    if(p.rows)premium(m,p,seats,separate);
    else if(p.cafe())cafe(m);
    else rooms(m,seats);
}
}
