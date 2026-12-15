#include "Spacia.h"
#include "NumberPlate.h"

namespace rail::spx {
namespace {
void mount(Model& m,const Model& seat,V point,double angle){
    m.mount(seat,{point,{std::cos(angle),std::sin(angle),0},{-std::sin(angle),std::cos(angle),0}});
}
}
Model chair(bool premium,bool fine){
    // Flared head wings and a narrow waist distinguish the two classes.
    // The premium recliner travels inside a fixed high-backed shell.
    const double w=premium?.298:.241;
    const Surface fabric=premium?GoldWeave:CharcoalWeave;
    Model m,back;
    upholster(m,fabric,{.059,0.,-.061},{.263,w,.078},{.072,.047,.032},fine);
    m.box(Iron,{.011,0,-.148},{.468,w*1.96,.063});
    upholster(back,fabric,{0.,0.,.345},{.076,w,.454},{.054,.058,.071},fine);
    upholster(back,fabric,{.056,0.,.124},{.057,w-.015,.174},{.039,.036,.068},false);
    for(int k:{-1,1}){
        V p{0.,k*(w+.022),.047};
        upholster(m,premium?GoldWeave:CherryWood,p,{.203,.031,.177},{.041,.014,.056},false);
        m.box(Body,p+V{0.,0.,.194},{.446,.081,.044});
        m.box(Stripe,p+V{.194,0.,.177},{.073,.083,.048});
        if(premium){
            m.box(Stripe,{-.178,k*(w+.057),.32},{.158,.053,.871});
            m.box(Bronze,{-.132,k*(w+.029),.543},{.114,.029,.548});
        }
        // Pressed indents in the back carry the adjustable wings.
        for(int i=0;i<12;i++){
            auto q=[&](int j,int side){
                const double a=j/12.;
                const double r=std::sin(a*pi*.79);
                const double f=(premium?.213:.076)*r;
                const double z=.312+.476*a;
                const double y=k*(w+.074*r-.031*a);
                switch(side){
                    case 0:return V{-.046,k*(w-.023),z};
                    case 1:return V{.023+f,y,z};
                    case 2:return V{.073+f,y-.041*k,z};
                    default:return V{.048,k*(w-.061),z};
                }
            };
            for(int j=0;j<3;j++)back.quad(fabric,q(i,j),q(i,j+1),q(i+1,j+1),q(i+1,j));
            if(i==11)back.quad(fabric,q(12,0),q(12,1),q(12,2),q(12,3));
        }
    }
    if(premium){
        upholster(back,CocoaWeave,{.131,0,.682},{.076,.162,.102},{.061,.074,.067},fine);
        // Reading light and armrest controls.
        V light{.277,.266,.668};
        back.tube(Alloy,light-V{.049,0,0},light+V{.018,0,0},.062,12);
        back.tube(Seal,light,light+V{.021,0,0},.047,12);
        back.tube(Enamel,light+V{.019,0,0},light+V{.023,0,0},.026,10);
        V panel{.084,-w-.022,.27};
        m.box(Bronze,panel,{.164,.078,.014});
        m.box(Seal,panel+V{0,0,.008},{.158,.071,.009});
        for(int j=-1;j<=1;j++)
            m.tube(Alloy,panel+V{j*.045,0,.012},panel+V{j*.045,0,.016},.017,8);
        m.box(Body,{-.312,0,.305},{.035,.689,1.009});
    }else{
        back.box(CocoaWeave,{.081,0,.696},{.014,.337,.208});
        back.box(CocoaWeave,{.01,0,.802},{.148,.337,.012});
        back.box(CocoaWeave,{-.077,0,.738},{.015,.337,.127});
    }
    V table=premium?V{-.34,0.,.343}:V{-.082,0.,.296};
    auto& unit=premium?m:back;
    unit.box(Body,table,{.024,w*1.81,.289});
    unit.box(Stripe,table+V{-.016,0.,0.},{.021,w*1.74,.269});
    unit.box(Zinc,table+V{-.037,0.,.141},{.018,.061,.042});
    double a=premium?.076:.146;
    m.mount(back,{{-.17,0,.012},{std::cos(a),0.,std::sin(a)},{0,1,0},{-std::sin(a),0,std::cos(a)}});
    return m;
}

namespace {
void ends(Model& m,Plan p,double d,bool front){
    const double sign=front?-1.:1.;
    if(p.cab() && front){
        m.box(CocoaWeave,{-d,0,1.479},{.092,3.098,.707});
        m.box(Body,{-d,0,3.184},{.092,3.131,.391});
        m.quad(Glazing,{-d,-1.558,1.831},{-d,1.558,1.831},{-d,1.558,3.063},{-d,-1.558,3.063});
        for(int k:{-1,1}){
            m.box(Seal,{-d,k*.481,2.388},{.062,.047,1.234});
            m.box(Body,{-d,k*1.487,2.384},{.069,.169,1.253});
        }
        m.box(Bronze,{-d-.043,-.406,2.147},{.061,.022,.309});
        return;
    }
    m.box(Stripe,{-d,0,3.101},{.087,3.161,.529});
    for(int k:{-1,1}){
        m.box(Stripe,{-d,k*1.023,2.081},{.084,1.085,1.933});
        m.box(Bronze,{-d,k*.472,2.03},{.09,.019,1.809});
    }
    m.box(Body,{-d,0,2.018},{.053,.931,1.799});
    m.box(CabMist,{-d+sign*.026,0.,2.209},{.018,.767,1.188});
    for(int j=-4;j<=4;j++)
        m.box(Linen,{-d+sign*.037,0.,2.144+j*.018},{.009,.753,.006});
    m.box(Seal,{-d+sign*.057,0.,3.067},{.044,.619,.317});
    m.box(CabSlate,{-d+sign*.083,0.,3.067},{.009,.581,.284});
    numberPlate(m,{-d+sign*.091,0.,3.073},{sign,0,0},{0,sign,0},"SPACIA X",.059,DeckLamp,Body,false);
    numberPlate(m,{-d+sign*.052,sign*.508,3.091},{sign,0,0},{0,sign,0},std::to_string(p.car+1),.112,Linen,Body,false);
}

void compartments(Model& m,Plan p,Seating* seats,bool separate){
    auto premium=p.premium();
    const bool linked=separate && p.rowsOnly();
    const Model section=linked?Model{}:chair(premium,false);
    for(int j=0;j<p.rows;j++){
        const double d=p.at(j);
        for(int i=0;i<p.width(j);i++){
            const double y=premium?(i==0?-1.069:i==1?1.094:.315):p.width(j)==1?1.234:
                (i<2?-1.:1.)*(i==0 || i==3?1.232:.603);
            const V a{-d,y,1.597};
            m.box(Body,a+V{0.,0.,-.319},{.278,.308,.312});
            m.box(Iron,a+V{0.,0.,-.19},{.391,.496,.054});
            m.box(Bronze,a+V{.144,0,-.312},{.017,.111,.068});
            if(seats)seats->push_back({a,0.});
            if(!linked)mount(m,section,a,0.);
        }
        for(int k:{-1,1}){
            m.box(Body,{-d,k*1.46,1.868},{p.pitch,.159,.043});
            m.box(Bronze,{-d,k*1.374,1.856},{p.pitch,.031,.019});
            for(int n:{-1,1}){
                m.box(Stripe,{-d+n*.424,k*1.536,2.441},{.099,.06,.979});
                m.box(Bronze,{-d+n*.446,k*1.498,2.441},{.008,.024,.971});
            }
            m.box(Zinc,{-d,k*.791,2.894},{.142,.088,.043});
            m.box(DeckLamp,{-d,k*.791,2.866},{.088,.071,.012});
        }
    }
    const double start=p.box()?.41:p.start()-.035,end=p.stop()+.078;
    const double x=-.5*(start+end);
    ends(m,p,start,true);
    ends(m,p,end,false);
    for(int k:{-1,1}){
        m.box(Body,{x,k*1.164,2.941},{end-start,.822,.107});
        m.box(Enamel,{x,k*.799,2.911},{end-start,.04,.069});
        m.box(Stripe,{x,k*.823,3.028},{end-start,.089,.097});
        m.box(Bronze,{x,k*.79,3.081},{end-start,.051,.022});
        m.box(StripLamp,{x,k*.677,3.238},{end-start,.087,.026});
    }
    for(int j=0;j<2*p.rows;j++){
        double t=p.start()+j*p.pitch*.5;
        m.box(Zinc,{-t,0,3.288},{.247,.51,.024});
        for(int n=-2;n<=2;n++)m.box(Body,{-t+n*.042,0,3.27},{.023,.479,.013});
    }
    if(p.box()){
        for(int k:{-1,1}){
            const double y=k*1.109;
            // Two small tapered shelves keep the footwell open. The
            // folded blinds frame the socket panels above the sill.
            m.box(Body,{-1.683,1.418*k,1.481},{1.929,.164,.597});
            m.box(CocoaWeave,{-1.683,1.378*k,1.796},{1.938,.276,.043});
            for(int j:{-1,1}){
                V a{-1.683+.421*j,1.239*k,1.796},b=a-V{.244*j,.613*k,0};
                V c=b+V{.26*j,0,0},e=a+V{.239*j,0,0};
                a.x-=.255*j;
                V t{0.,0.,.021};
                m.quad(CocoaWeave,a+t,b+t,c+t,e+t);
                m.quad(Body,e-t,c-t,b-t,a-t);
                for(auto pair:{std::pair{a,b},std::pair{b,c},std::pair{c,e}})
                    m.quad(Body,pair.first+t,pair.second+t,pair.second-t,pair.first-t);
                V cord{-1.683+j*.386,1.479*k,2.415};
                for(int i=-2;i<=2;i++){
                    const double dx=i*.024;
                    for(int n:{-1,1})m.beam(CocoaWeave,cord+V{dx,(i%2)*.017,0.},
                        cord+V{j*.024+dx*1.54,(i%2)*.025,.581*n},.029,.036);
                }
                m.box(Bronze,cord-V{0,.038*k,0},{.144,.032,.023});
                V panel{-1.683+j*.568,1.494*k,1.953};
                m.box(Bronze,panel,{.147,.022,.088});
                for(int n:{-1,1})
                    m.box(Seal,panel+V{-.024+n*.014,-k*.014,0},{.01,.013,.034});
                m.box(Body,panel+V{.037,-k*.014,0},{.031,.014,.015});
            }
            for(int j:{-1,1}){
                const V v{-1.683+j*.641,y,1.568};
                if(seats)seats->push_back({v,j<0?0.:pi});
                m.box(Body,v+V{0,0,-.248},{.538,.818,.386});
                upholster(m,IndigoWeave,v+V{0,0,-.056},{.26,.369,.078},{.04,.041,.037});
                m.box(IndigoWeave,v+V{.361*j,0,.327},{.185,.402,.765});
                upholster(m,IndigoWeave,v+V{.289*j,0,.364},{.147,.361,.424},{.072,.041,.075},false);
                upholster(m,IndigoWeave,v+V{.172*j,-.365*k,.576},
                    {.218,.035,.302},{.08,.016,.098},false);
            }
            m.box(IndigoWeave,{-1.683,k*.624,2.824},{2.362,.097,.246});
            m.box(DeckLamp,{-1.683,k*1.071,2.866},{1.579,.058,.023});
        }
        m.box(CocoaWeave,{-16.627,1.044,2.118},{4.824,.922,2.014});
        m.box(CocoaWeave,{-17.721,-1.013,2.118},{2.524,.849,2.014});
        m.box(Linen,{-15.526,-1.153,1.587},{1.531,.812,.902});
        m.box(CabMist,{-15.521,-1.239,2.131},{1.099,.438,.206});
    }
}
}
// Shared interior shell for the lounge, two seating classes, box seats
// and the private suites. The coach floor is 1125 mm above the rail.
void privateCars(Model&,Plan,Seating*,bool);
void interior(Model& m,Plan p,Seating* seats,bool separate,bool showroom){
    const double a=p.cab()?seam:0.,b=p.cab()?21.08:19.5;
    double x=-.5*(a+b);
    m.box(Carpet,{x,0,floor-.041},{b-a,3.124,.082});
    m.box(Linen,{x,0,3.368},{b-a,2.866,.13});
    for(int k:{-1,1}){
        m.box(Stripe,{x,k*1.447,3.162},{b-a,.181,.301});
        m.box(Linen,{x,k*.971,3.224},{b-a,.861,.094});
    }
    if(p.cab()){
        ends(m,p,crew,true);
        privateCars(m,p,seats,showroom);
    }else{
        compartments(m,p,seats,separate);
        const double gate=p.premium()?3.528:p.box()?12.147:16.991;
        if(p.premium()){
            for(int k:{-1,1})m.box(CocoaWeave,{-1.347,k*1.057,2.129},{2.358,.876,2.036});
        }
        m.box(StripLamp,{-gate,0,3.295},{.63,.287,.053});
    }
}
}
