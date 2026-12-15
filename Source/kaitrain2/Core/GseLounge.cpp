#include "Odakyu.h"
#include "NumberPlate.h"

namespace rail::odakyu {
// Creases in the thin seat frame line up with the upholstery. A small
// table folds into the outer arm and a second tilts on the seat back.
Model chair(){
    Model m,back;
    m.box(Console,{.066,0,-.12},{.364,.482,.081});
    upholster(m,RiverWeave,{.056,0,-.043},{.232,.267,.057},{.048,.039,.038});
    static constexpr double x[]={.024,.016,-.001,-.025};
    for(int i=0;i<4;i++)
        upholster(back,RiverWeave,{x[i],0,.059+.195*i},{.077,.267,.109},{.055,.031,.039},false);
    for(int k:{-1,1}){
        double y=.241*k;
        upholster(back,RiverWeave,{.05,y,.496},{.073,.036,.244},{.059,.018,.068},false);
        // The two outer consoles each carry an AC outlet and the
        // table-release handle. Small satin switch on the inside face.
        upholster(m,CharcoalWeave,{.042,.291*k,.021},{.221,.025,.166},{.044,.018,.072},false);
        m.box(Alloy,{.044,.291*k,.166},{.429,.055,.039});
        m.box(Console,{.231,.291*k,.135},{.041,.047,.061});
        m.box(Linen,{.261,.291*k,.023},{.011,.037,.064});
        m.box(Iron,{.269,.291*k,.023},{.008,.023,.034});
        m.box(Silver,{.218,k*.261,.142},{.063,.016,.027});
    }
    upholster(back,CharcoalWeave,{-.068,0,.324},{.049,.276,.424},{.016,.044,.067});
    upholster(back,RiverWeave,{-.026,0,.698},{.074,.269,.092},{.037,.032,.064});
    // Fabric draped over the top rail, piped along the lower edge.
    const double u[]={-.112,-.096,.006,.053,.078,.083};
    const double z[]={.705,.782,.795,.763,.662,.549};
    auto p=[&](int i,int j){
        double t=j/6.;
        return V{u[i]+.007*std::sin(8.*t+i),.182*t,z[i]+.012*t*t-.004*std::sin(5.*t)};
    };
    for(int j=-6;j<6;j++){
        for(int i=0;i<5;i++)
            back.quad(SandWeave,p(i,j),p(i+1,j),p(i+1,j+1),p(i,j+1));
        back.beam(Linen,p(5,j),p(5,j+1),.008,.008);
    }
    back.tube(Linen,{-.085,-.258,.779},{-.085,.258,.779},.025,12);
    upholster(back,Iron,{-.126,0,.322},{.023,.228,.172},{.012,.044,.037},false);
    upholster(back,CocoaWeave,{-.149,0,.322},{.014,.213,.161},{.008,.041,.034},false);
    for(int k=-1;k<2;k++){
        V hook{-.135,.186*k,.666};
        back.box(BoilerBlack,hook,{.039,.021,.059});
        back.tube(Alloy,hook+V{-.027,0,-.022},hook+V{-.027,0,.016},.013,7);
    }
    back.box(Seal,{-.152,0,.501},{.081,.061,.031});
    back.box(Console,{-.118,0,.029},{.08,.306,.168});
    back.box(Iron,{-.148,0,.109},{.032,.316,.021});
    back.tube(Console,{-.164,-.226,.109},{-.164,-.226,.171},.05,12);
    back.tube(CabMist,{-.164,-.226,.166},{-.164,-.226,.177},.051,12);
    back.tube(Seal,{-.164,-.226,.175},{-.164,-.226,.181},.042,12);
    constexpr double angle=.152;
    m.mount(back,{{-.187,0,.022},{std::cos(angle),0,std::sin(angle)},{0,1,0},{-std::sin(angle),0,std::cos(angle)}});
    return m;
}

std::array<Model,2> ladder(){
    std::array<Model,2> steps;
    // Local X points toward the front. The upper half is fastened
    // to the hatch. Its nested lower half slides out after it swings.
    auto& lid=steps[0];
    lid.box(Linen,{-.5*drop,0,-.059},{drop+.073,.719,.043});
    lid.box(Console,{-.5*drop,0,-.023},{drop,.681,.033});
    for(int k:{-1,1}){
        lid.tube(Alloy,{0,k*.285,0},{0,k*.36,0},.041,10);
        lid.box(CabSlate,{-.5*drop,k*.283,.007},{drop,.031,.053});
        lid.tube(Seal,{-.123,k*.314,0},{-.488,k*.311,.068},.021,9);
        lid.tube(Silver,{-.451,k*.311,.061},{-.841,k*.313,.135},.012,9);
    }
    for(int j=0;j<2;j++){
        auto& m=steps[j];
        double span=j?.919:drop,depth=j?.164:.057;
        double width=j?.214:.259;
        for(int k:{-1,1}){
            m.box(Alloy,{-.5*span,k*width,depth},{span,.034,.081});
            m.box(Seal,{-.5*span,k*width,depth+.044},{span,.018,.009});
            for(double x:{-.037,.038-span})
                m.tube(Iron,{x,k*width,depth+.044},{x,k*width,depth+.058},.013,7);
            if(j)m.box(Rubber,{-span,k*width,depth},{.053,.051,.112});
        }
        for(int i=0;i<3;i++){
            V p{-.216-.263*i,0,depth};
            m.box(CabSlate,p,{.033,2*width,.094});
            for(int r:{-1,0,1})
                m.box(r?Silver:Rubber,p+V{.019,0,.024*r},{.009,2*width-.041,.013});
        }
    }
    return steps;
}

namespace {
void hatch(Model& m,bool separate){
    // The opening is on the driver's right. The centre aisle remains
    // open even when both ladder sections extend to the floor.
    m.box(Console,{-5.996,hinge.y,3.545},{1.153,.831,.032});
    for(int k:{-1,1}){
        const double y=hinge.y+.389*k;
        m.box(Console,{-5.992,y,3.238},{1.104,.032,.564});
        m.box(Alloy,{-5.992,y,2.963},{1.074,.042,.031});
        const double x=-5.992+.553*k;
        m.box(Linen,{x,hinge.y,3.222},{.037,.761,.547});
        m.box(Seal,{x,hinge.y,2.962},{.024,.767,.02});
    }
    // Recessed ceiling console, downlights and speaker.
    m.box(Linen,{-5.993,.512,2.989},{1.122,2.108,.053});
    m.box(Linen,{-5.993,-1.458,2.989},{1.122,.288,.053});
    for(int k:{-1,1}){
        double y=1.409*k;
        m.tube(Silver,{-6.376,y,2.947},{-6.376,y,2.99},.074,16);
        m.tube(Light,{-6.376,y,2.945},{-6.376,y,2.949},.06,16);
    }
    m.box(Linen,{-6.616,0,3.173},{.142,3.112,.426});
    m.box(Console,{-6.701,0,3.135},{.034,.183,.079});
    m.box(Iron,{-6.697,-1.284,3.126},{.036,.127,.132});
    if(!separate){
        for(auto& part:ladder())m.mount(part,{hinge});
    }
}

void lining(Model& m,double a,double b,bool rack){
    if(b<=a)return;
    const double x=-(a+b)/2.,span=b-a;
    auto point=[&](double d,int j){
        double y=1.571*j/16.;
        return V{-d,y,3.62-.131*y*y};
    };
    for(int i=-16;i<16;i++)
        m.quad(Linen,point(a,i),point(b,i),point(b,i+1),point(a,i+1));
    for(int k:{-1,1}){
        const double y=k*.952;
        m.box(Seal,{x,y,3.483},{span,.231,.039});
        m.box(Light,{x,y,3.457},{span,.154,.023});
        m.box(Alloy,{x,y*.909,3.439},{span,.035,.071});
        m.box(Seal,{x,1.343*k,3.371},{span,.061,.073});
        if(!rack)continue;
        // The observation cars have no overhead shelves.
        m.box(Alloy,{x,1.247*k,3.084},{span,.612,.068});
        m.box(Linen,{x,1.236*k,3.04},{span,.618,.043});
        m.box(Seal,{x,.962*k,3.121},{span,.049,.021});
        for(double d=a+.052;d<b;d+=1.966){
            m.beam(Alloy,{-d,k*1.183,3.447},{-d,.994*k,3.092},.034,.027);
            m.box(Light,{-d,k*1.058,3.009},{.103,.084,.019});
        }
    }
    for(double d=a+.707;d<b;d+=pitch){
        for(int i=-8;i<8;i++){
            V v{0,0,.007};
            m.beam(CabMist,point(d,i)-v,point(d,i+1)-v,.009,.007);
        }
    }
}
void wall(Model& m,double d,int side,int car){
    double x=-d;
    for(int k:{-1,1}){
        m.box(CocoaWeave,{x,k*1.04,2.347},{.079,1.032,2.204});
        m.box(Alloy,{x,k*.522,2.215},{.096,.036,1.938});
    }
    m.box(Oak,{x,0,1.652},{.051,1.037,.814});
    m.box(Glazing,{x,0,2.652},{.022,1.037,1.186});
    m.box(Linen,{x,0,3.381},{.098,2.938,.361});
    m.box(Seal,{x+.057*side,0,3.337},{.041,.948,.182});
    numberPlate(m,{x+.09*side,0,3.339},{double(side),0,0},{0,double(side),0},std::to_string(car+1),.109,Light,Seal,false);
}
}

void saloon(Model& m,const Spec& s,const Saloon& p,Seating* seats,bool separate,bool separateInterior){
    const double end=s.length(p.car)-.071;
    if(p.end()){
        hatch(m,separateInterior);
        lining(m,6.547,end,false);
    }else{
        lining(m,.071,p.start(),false);
        lining(m,p.start(),p.last(),true);
        lining(m,p.last(),end,false);
    }
    if(!p.end())wall(m,p.start(),-1,p.car);
    wall(m,p.last(),1,p.car);
    if(p.car==3){
        // Short removable seats by the two mobility spaces.
        for(int k:{-1,1}){
            m.box(Iron,{-3.001,k*.828,2.248},{4.341,.087,2.002});
            m.box(Linen,{-3.001,k*.789,2.327},{4.319,.028,1.746});
            m.tube(Silver,{-8.017,k*1.495,1.981},{-9.776,k*1.495,1.981},.016,9);
            m.box(CharcoalWeave,{-8.872,k*.843,1.258},{1.674,1.077,.028});
        }
    }
    if(p.car!=3){
        const bool aft=p.end() || p.car>=4;
        const double x=aft?-p.last()-.458:-p.start()+.433;
        if(std::abs(x+(p.end()?-s.door():-entryCenter(s,roleOf(s,p.car),0,p.car)))>.809)for(int k:{-1,1}){
            double y=k*1.088;
            for(double z:{1.314,1.98,2.713})m.box(Alloy,{x,y,z},{.74,.776,.046});
            for(int j:{-1,1})m.tube(Silver,{x+.311*j,y-k*.358,1.316},{x+.311*j,y-k*.358,2.713},.016,9);
        }
    }
    const Model seat=separate?Model{}:chair();
    auto place=[&](double d,int col,bool front){
        const bool reverse=p.car==6 && !front;
        const double y=(col<2?1:-1)*(col==0 || col==3?1.196:.576);
        const V at{-d,y,cushion};
        const double sign=reverse?-1:1;
        if(seats)seats->push_back({at,reverse?-pi:0.});
        if(!separate)m.mount(seat,{at,{sign,0,0},{0,sign,0}});
        m.box(Console,at+V{0,0,-.187},{.357,.53,.046});
        m.box(Alloy,at+V{0,0,-.308},{.256,.071,.213});
        m.box(Seal,at+V{0,0,-.417},{.34,.402,.036});
    };
    if(p.end())for(int row=0;row<4;row++)
        for(int col=0;col<4;col++)place(observation+pitch*row,col,true);
    for(int row=0;row<p.rows;row++)
        for(int col=0;col<4;col++)if(p.present(row,col))place(p.at(row),col,false);
}
}
