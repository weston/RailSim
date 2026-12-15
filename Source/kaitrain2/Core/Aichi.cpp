#include "Aichi.h"
#include "CoachPanes.h"
#include "NumberPlate.h"

namespace rail::aichi {
namespace {
constexpr double edge=7.103,wall=1.65,box=.96,gate=10.064;
constexpr double stripe=1.873,deck=1.281,hoodTop=2.797;
constexpr double openAt=3.215,closeAt=6.108;
}
V point(double y,double z,double lift){
    double u=std::clamp((std::abs(y)-1.464)/.186,0.,1.);
    return {-edge-.186*(1-std::sqrt(1.-u*u))-.04*std::max(0.,z-2.639)+lift,y,z};
}
void door(Model& m,int k,double d){
    panes::Field field;
    field.light(d,2.989,.436,.927,.084);
    field.build(m,k,Paint,Seal,[](double){return wall;},d-.346,d+.346,1.314,3.548,{},.112,.002,.044);
    m.box(Stripe,{-d,k*1.663,stripe},{.682,.029,.057});
    m.box(Body,{-d,k*1.663,1.58},{.668,.041,.508});
    for(double x:{-.316,.316})m.box(CabSlate,{-d+x,k*1.687,2.431},{.021,.017,2.203});
    m.box(Zinc,{-d+.212,k*1.708,2.315},{.092,.031,.154});
    m.box(Alloy,{-d+.169,k*1.746,2.312},{.163,.039,.029});
    for(double z:{1.454,2.291,3.351})m.box(Body,{-d-.337,k*1.684,z},{.041,.039,.075});
}

namespace {
void cabSide(Model& m,int k){
    auto p=[&](double d,double z,double y=wall){return V{k>0?-d:d-18.,k*y,z};};
    // Side of the central cab. Place doors diagonally so each driver
    // has a clear sliding light over the left armrest.
    constexpr double start=7.293,last=18.-start,stop=gate-.346;
    for(bool aft:{false,true}){
        double a=aft?gate+.346:start,b=aft?last:stop;
        double x=.5*(a+b),span=b-a;
        for(auto [lo,hi,mat]:std::array<std::tuple<double,double,Surface>,5>{{
            {1.24,stripe-.029,Body},{stripe-.029,stripe+.029,Stripe},
            {stripe+.029,2.625,Paint},{2.625,2.731,Seal},{3.493,3.623,Seal}}}){
            m.box(mat,p(x,(lo+hi)*.5,1.589),{span,.122,hi-lo});
        }
        if(aft){
            m.box(Seal,p(x,3.112,1.587),{span,.124,.762});
            continue;
        }
        panes::Field glass;
        for(int i=0;i<3;i++)glass.light(a+.426+i*.794,3.107,.702,.659,.059);
        Model windows;
        glass.build(windows,1,Seal,CabSlate,[](double){return wall;},a,b,2.731,3.493,{},.068,.004,.016);
        m.mount(windows,k>0?Frame{}:reverse);
        m.box(Iron,p(x,3.547,1.689),{span,.107,.041});
        for(double z:{2.72,2.771})
            m.box(Body,p(a+.772,z,1.67),{1.39,.03,.023});
        m.box(Seal,p(a+.84,2.63,1.665),{1.45,.037,.052});
        m.box(Body,p(a+.617,2.491,1.672),{1.125,.053,.196});
        numberPlate(m,p(a+.619,2.489,1.707),{0,double(k),0},{-double(k),0,0},"DD51 1801",.118,Seal,Body,false);
        numberPlate(m,p(a+1.815,2.373,1.667),{0,double(k),0},{-double(k),0,0},"KAI",.272,Stripe,Paint,false);
        m.box(Stripe,p(a+1.82,2.176,1.664),{.824,.021,.028});
        m.box(CabSlate,p(a+.58,2.106,1.665),{.314,.031,.159});
        for(int i=0;i<4;i++)
            m.box(Zinc,p(a+.574,2.057+i*.032,1.689),{.222-i*.021,.009,.012});
        for(int i=0;i<4;i++){
            double d=a+i*.771;
            m.box(Iron,p(d,1.565,1.665),{.016,.013,.535});
            for(double z:{1.34,1.774})m.tube(CabSlate,p(d+.056,z),p(d+.056,z,1.685),.019,7);
        }
    }
    m.box(Seal,p(gate,3.574,1.607),{.761,.097,.077});
    m.box(Iron,p(gate,1.269,1.573),{.777,.267,.097});
    m.box(Body,p(gate,1.279,1.714),{.803,.224,.059});
    for(double d:{gate-.346,gate+.346}){
        m.box(Seal,p(d,2.392,1.607),{.041,.073,2.243});
        m.tube(Stripe,p(d,1.337,1.695),p(d,2.271,1.695),.018,7);
        for(double z:{1.355,2.255})m.tube(Stripe,p(d,z),p(d,z,1.695),.016,7);
    }
    for(double z:{.639,.904,1.13}){
        m.box(Iron,p(gate,z,1.302),{.639,.273,.058});
        m.box(Body,p(gate,z+.022,1.434),{.628,.027,.02});
        for(int i=-4;i<=4;i++)m.box(CabSlate,p(gate+i*.064,z+.035,1.302),{.021,.171,.008});
    }
    for(double d:{gate-.304,gate+.304})
        m.beam(CabSlate,p(d,.603,1.213),p(d,1.26,1.509),.034,.033);
    if(k<0)door(m,k,18.-gate);
}

void windscreen(Model& m){
    for(int k:{-1,1}){
        constexpr double lo=2.724,hi=3.506;
        double w[]={0,.11,1.426,1.464,1.512,1.557,1.595,1.625,1.643,1.65};
        double z[]={1.246,stripe-.029,stripe+.029,2.627,lo,hi,3.623};
        for(int j=0;j<6;j++)for(int i=0;i<9;i++){
            auto mat=j==0?Body:j==1?Stripe:j==2?Paint:j==4 && i==1?Glazing:Seal;
            auto p=[&](int a,int b){return point(k*w[a],z[b]);};
            m.quad(mat,p(i,j),p(i+1,j),p(i+1,j+1),p(i,j+1));
        }
        m.box(Seal,{-7.319,1.593*k,3.084},{.131,.122,1.054});
        m.box(Body,{-7.101,.767*k,2.701},{.072,1.404,.039});
        m.box(Iron,{-7.029,.771*k,3.556},{.182,1.484,.043});
        m.box(CabSlate,{-7.024,.789*k,3.603},{.228,1.563,.057});
        m.box(CabGreen,{-7.264,.76*k,3.53},{.173,1.367,.059});
        m.box(Seal,{-7.301,.767*k,2.707},{.361,1.235,.044});
        m.box(Seal,{-7.337,.76*k,3.554},{.126,.932,.052});
        m.box(Seal,{-7.211,1.44*k,3.093},{.137,.081,.837});
        m.tube(Zinc,{-7.097,1.461*k,2.741},{-7.111,1.452*k,3.396},.02,7);
    }
    m.box(Seal,{-7.169,0,3.094},{.078,.143,.748});
    m.box(CabSlate,{-7.16,0,2.206},{.08,2.659,.928});
    m.box(CabSlate,{-7.239,0,3.52},{.12,2.786,.057});
}

void cab(Model& m){
    m.box(Carpet,{-9,0,1.286},{3.75,3.202,.068});
    m.box(Carpet,{-9,0,1.451},{3.717,2.62,.286});
    m.box(CabGreen,{-9,0,3.612},{3.687,3.23,.062});
    for(int k:{-1,1}){
        cabSide(m,k);
        auto rim=[&](double u,double x){
            return V{-x,k*u*1.727,3.8-.047*u*u-.161*std::pow(u,6)};
        };
        for(int j=0;j<22;j++){
            auto n=[&](double t){return V{0,k*(.094*t+.966*std::pow(t,5)),1.727}.unit();};
            double u=j/22.,v=(j+1)/22.;
            V a=rim(u,6.791),b=rim(v,6.791),c=rim(v,11.209),d=rim(u,11.209);
            m.smooth(CabSlate,a,b,c,d,n(u),n(v),n(v),n(u));
            for(auto [p,q]:{std::pair{a,b},std::pair{c,d}})
                m.quad(Seal,p,q,{q.x,q.y,3.577},{p.x,p.y,3.577});
        }
        m.box(Seal,{-9,k*1.682,3.563},{4.466,.141,.061});
        m.box(Seal,{-9,.863*k,3.585},{4.418,1.726,.018});
        V a={-9,1.209*k,3.739};
        m.box(Iron,a,{.586,.438,.039});
        m.box(CabSlate,a+V{0,0,.031},{.515,.394,.049});
        m.box(Seal,{-9,1.549*k,2.154},{1.088,.091,.48});
    }
    m.box(CabSlate,{-9.571,0,3.819},{.62,1.025,.043});
    m.box(Alloy,{-9.568,0,3.848},{.571,.88,.027});
    m.tube(Body,{-8.543,0,3.791},{-8.543,0,3.913},.051,9);
    m.tube(Iron,{-8.543,0,3.913},{-8.543,0,3.955},.063,9);
}

void radiator(Model& m,int k){
    auto p=[&](double x,double y,double z){return V{-x,k*y,z};};
    // Vented wall extends outward from the narrower equipment case.
    m.box(Body,p(2.239,1.181,2.012),{1.708,.267,1.372});
    m.box(Seal,p(2.241,1.329,2.007),{1.583,.045,1.265});
    for(double d:{1.469,2.246,3.011}){
        m.box(Body,p(d,1.369,2.014),{.068,.051,1.331});
        m.box(Alloy,p(d,1.398,2.051),{.015,.008,1.191});
    }
    for(int j=0;j<2;j++){
        double d=1.857+j*.767;
        for(int i=0;i<18;i++){
            V a=p(d,1.352,1.424+i*.0678);
            m.box(CabSlate,a,{.677,.029,.042});
            m.box(Body,a+V{0,k*.019,.023},{.676,.019,.009});
        }
        for(int i=-5;i<=5;i++){
            V a=p(d+.056*i,1.382,1.413);
            m.tube(Iron,a,a+V{0,0,1.194},.007,5);
        }
        m.box(Iron,p(d,1.33,2.687),{.177,.041,.045});
    }
    m.box(Body,p(2.242,1.234,1.327),{1.737,.331,.071});
    m.box(Body,p(2.242,1.178,2.726),{1.718,.321,.067});
    m.box(Iron,p(1.444,1.079,2.024),{.11,.349,1.291});
    m.box(Body,p(1.421,1.237,2.011),{.085,.192,1.42});
    for(double z:{1.651,1.936,2.311,2.604})
        m.tube(Iron,p(1.398,1.142,z),p(1.359,1.142,z),.021,7);
    m.box(CabSlate,p(2.882,1.179,1.489),{.253,.264,.319});
}
void cap(Model& m,bool rear){
    // Curved edges of the hood, then the flat front sheet above the
    // end platform. The raised lamp pockets are cut square on this series.
    for(int k:{-1,1}){
        auto p=[&](double d,double y,double z){return V{-d,k*y,z};};
        for(int i=0;i<9;i++){
            auto bend=[&](int j,double z){
                double a=j*pi/18.;
                return p(1.324-.166*std::cos(a),.794+.166*std::sin(a),z);
            };
            auto n=[&](int j){double a=j*pi/18.;return V{std::cos(a),k*std::sin(a),0};};
            auto level=[&](double lo,double hi,Surface tint){
                m.smooth(tint,bend(i,lo),bend(i+1,lo),bend(i+1,hi),bend(i,hi),n(i),n(i+1),n(i+1),n(i));
                if(i==0)m.quad(tint,bend(9,lo),p(1.41,box,lo),p(1.41,box,hi),bend(9,hi));
            };
            level(deck,stripe-.029,Body);
            level(stripe-.029,stripe+.029,Stripe);
            level(stripe+.029,2.711,Paint);
            m.triangle(Paint,p(1.326,.791,2.711),bend(i,2.711),bend(i+1,2.711));
        }
        V lamp=p(1.145,.708,2.506);
        upholster(m,Paint,lamp,{.062,.188,.182},{.029,.047,.046});
        for(int j:{-1,1})for(int s:{-1,1})
            m.tube(CabSlate,lamp+V{.052,j*.159,s*.145},lamp+V{.079,j*.159,s*.145},.009,6);
        m.box(CabSlate,lamp+V{.059,0,0},{.027,.322,.308});
        m.box(Alloy,lamp+V{.069,0,0},{.01,.309,.279});
        auto lens=[&](Surface tint,double start,double stop,double r){
            m.tube(tint,lamp+V{start,0,0},lamp+V{stop,0,0},r,21);
        };
        lens(Seal,.072,.09,.139);
        lens(Zinc,.089,.105,.133);
        lens(Silver,.101,.119,.116);
        lens(rear?Alloy:Light,.114,.128,.099);
        if(!rear)m.lamps.push_back({lamp+V{.128,0,0},.099});
        for(int n=-3;n<=3;n++){
            double dy=.024*n,h=std::sqrt(.0088-dy*dy);
            m.beam(Zinc,lamp+V{.131,dy,-h},lamp+V{.131,dy,h},.004,.003);
        }
        for(double y:{.462,.893})m.box(Paint,p(1.129,y,2.106),{.093,.024,.168});
        for(int j=0;j<3;j++)m.tube(CabSlate,p(1.155,.418,2.348-.074*j),p(1.115,.418,2.348-.074*j),.018,7);
        for(double z:{1.541,1.772})m.box(Iron,p(1.144,.473,z),{.039,.119,.043});
    }
    m.box(Body,{-1.202,0,(deck+stripe-.029)*.5},{.091,1.59,stripe-.029-deck});
    m.box(Stripe,{-1.202,0,stripe},{.091,1.59,.058});
    m.box(Paint,{-1.202,0,2.305},{.091,1.59,.807});
    upholster(m,Paint,{-1.735,0,2.705},{.593,.958,.078},{.145,.154,.071});
    m.box(Paint,{-1.688,0,2.671},{.713,1.662,.072});
    m.box(Body,{-1.139,0,2.579},{.044,.966,.199});
    numberPlate(m,{-1.102,0,2.586},{1,0,0},{0,1,0},"DD51 1801",.113,Seal,Body,false);
    m.box(Iron,{-1.196,0,1.752},{.138,.966,.311});
}

void covers(Model& m,int k){
    // Six narrow louvered leaves under each removable service panel.
    double span=closeAt-openAt;
    auto p=[&](double d,double h,double y=box){return V{-d,k*y,h};};
    m.box(Seal,p((openAt+closeAt)*.5,2.037,.921),{span,.043,1.427});
    m.box(Body,p((openAt+closeAt)*.5,1.57),{span,.086,.552});
    m.box(Stripe,p((openAt+closeAt)*.5,stripe),{span,.089,.057});
    m.box(Paint,p((openAt+closeAt)*.5,2.699),{span,.091,.127});
    m.box(Paint,p((openAt+closeAt)*.5,2.704,1.024),{span,.052,.052});
    for(int j=0;j<6;j++){
        double w=span/6,d=openAt+w*(j+.5);
        m.box(Paint,p(d,2.271,.963),{w-.016,.093,.741});
        for(int i=0;i<6;i++){
            V a=p(d,2.412+i*.037,1.013);
            m.box(Copper,a,{.276,.023,.021});
            m.box(Paint,a+V{0,k*.018,.014},{.291,.025,.012});
        }
        for(double z:{1.978,2.482})m.tube(Paint,p(d-.238,z-.044,1.021),p(d-.238,z+.044,1.021),.014,7);
        double h=d+(j%2?-.157:.157);
        m.box(Iron,p(h,2.166,1.012),{.082,.014,.103});
        m.tube(Paint,p(h,2.098,1.043),p(h,2.217,1.043),.018,7);
        for(double z:{2.109,2.21})m.tube(Paint,p(h,z,1.016),p(h,z,1.045),.017,6);
    }
    // Low mesh grating along the walking boards.
    m.box(Body,p(4.629,1.521,1.506),{2.91,.052,.042});
    m.box(Alloy,p(4.629,1.545,1.506),{2.905,.041,.016});
    for(int j=0;j<5;j++){
        V a=p(3.221+.707*j,1.304,1.506);
        m.tube(Body,a,a+V{0,0,.206},.021,7);
    }
}
void cooling(Model& m){
    m.box(Paint,{-2.312,0,2.101},{1.814,2.097,1.275});
    m.box(CabSlate,{-fan,0,2.733},{1.58,1.646,.021});
    m.tube(Seal,{-fan,0,2.735},{-fan,0,2.741},.701,36);
    auto edge=[&](int j,double r,double z){return V{-fan+r*std::cos(j*pi/22.),r*std::sin(j*pi/22.),z};};
    for(double rad:{.378,.569,.676}){
        for(int j=0;j<44;j++){
            V a=edge(j,rad,hoodTop+.059),b=edge(j+1,rad,hoodTop+.059);
            m.beam(CabSlate,a,b,.013,.018);
            if(rad>.656){
                m.quad(Iron,a,b,edge(j+1,rad,2.718),edge(j,rad,2.718));
                m.beam(Alloy,a,b,.034,.021);
            }
            if(rad>.65 && j%4==0)m.beam(CabSlate,edge(j,.079,hoodTop+.06),edge(j,.675,hoodTop+.06),.019,.013);
        }
    }
    m.tube(CabSlate,{-fan,0,2.828},{-fan,0,2.863},.091,14);
}

void endPlatform(Model& m,bool rear){
    // Two ladders, shunter steps, flexible hoses and a large hollow
    // casting on the pilot. The plough sits well below the running board.
    for(int k:{-1,1}){
        auto p=[&](double d,double y,double z){return V{-d,k*y,z};};
        m.box(Body,p(.953,.791,1.19),{1.028,1.54,.156});
        m.box(Iron,p(.899,.759,1.276),{.894,1.46,.023});
        for(int j=0;j<19;j++)m.box(CabSlate,p(.511+j*.036,.766,1.293),{.018,1.394,.01});
        m.box(Body,p(.513,.765,1.031),{.117,1.436,.262});
        m.quad(CabSlate,p(.628,0,.17),p(.866,1.444,.17),p(.953,1.4,.567),p(.773,0,.567));
        m.quad(Iron,p(.862,1.444,.17),p(1.166,1.457,.258),p(1.419,1.355,.529),p(.953,1.4,.567));
        m.beam(Body,p(.618,0,.174),p(.86,1.444,.174),.059,.053);
        m.box(CabSlate,p(.955,.792,.656),{.242,.151,.384});
        for(double d:{.511,1.248}){
            m.box(Body,p(d,1.336,.869),{.074,.464,.792});
            for(double y:{1.209,1.481})
                m.tube(Seal,p(d,y,.836),p(d-.051,y,.836),.057,9);
        }
        for(double z:{.511,.769,1.021}){
            m.box(Body,p(.876,1.393,z),{.731,.397,.059});
            m.box(Stripe,p(.899,1.597,z+.012),{.632,.034,.031});
            for(int i=0;i<9;i++)m.box(CabSlate,p(.582+.072*i,1.391,z+.035),{.024,.273,.01});
        }
        m.tube(Stripe,p(1.309,1.601,1.167),p(1.309,1.601,2.219),.021,7);
        m.tube(Stripe,p(1.309,1.601,2.219),p(1.406,1.601,2.316),.021,7);
        m.tube(Stripe,p(1.406,1.601,2.316),p(1.553,1.601,2.316),.021,7);
        m.tube(Stripe,p(1.553,1.601,2.316),p(1.645,1.601,2.205),.021,7);
        m.tube(Stripe,p(1.645,1.601,2.205),p(1.645,1.601,1.327),.021,7);
        m.box(Yellow,p(1.373,1.581,1.302),{.343,.096,.017});
        m.tube(Stripe,p(.422,1.542,1.021),p(.422,1.542,1.306),.023,7);
        m.tube(Stripe,p(.422,1.542,1.301),p(.422,1.159,2.158),.022,7);
        m.tube(Stripe,p(.422,1.164,2.149),p(.422,1.049,2.223),.022,7);
        m.tube(Stripe,p(.422,1.057,2.223),p(.422,.356,2.223),.022,7);
        for(double y:{.367,.976}){
            m.tube(Stripe,p(.417,y,2.22),p(.417,y,1.148),.021,7);
            m.tube(Body,p(.417,y,1.378),p(.417,y,1.146),.038,7);
        }
        m.box(Stripe,p(.417,.653,1.742),{.034,.598,.069});
        m.box(CabSlate,p(.388,.697,1.793),{.093,.158,.133});
        m.tube(Body,p(.449,.697,1.814),p(.283,.697,1.814),.083,11);
        m.tube(Beacon,p(.293,.697,1.814),p(.254,.697,1.814),.067,13);
        m.box(CabSlate,p(.376,1.043,1.021),{.227,.233,.184});
        m.box(CabSlate,p(.427,.688,1.111),{.095,.362,.191});
        for(double y:{.571,.817})for(double z:{1.057,1.171})
            m.tube(Zinc,p(.387,y,z),p(.358,y,z),.017,7);
        m.tube(CabSlate,p(.436,1.118,.912),p(.249,1.118,.912),.109,12);
        m.tube(Rubber,p(.256,1.118,.91),p(.241,1.118,.91),.082,11);
        for(int h=0;h<2;h++){
            double y=.382+.435*h;
            m.tube(Iron,p(.488,y,.967),p(.291,y,.967),.071,9);
            m.tube(Zinc,p(.315,y,.967),p(.24,y,.967),.054,9);
            m.tube(Alloy,p(.293,y,.998),p(.257,y-.047,1.116),.014,6);
            auto hose=[&](double t){
                return p(.261-.067*std::sin(t*pi),y-.191*t+.181*std::sin(t*pi),.95-.437*std::sin(t*pi*.814)-h*.131*t);
            };
            for(int j=0;j<15;j++)m.tube(j==2||j==13?Iron:Rubber,hose(j/15.),hose((j+1)/15.),j==2||j==13?.042:.028,7);
        }
        m.tube(CabSlate,p(.377,.181,.89),p(.387,.551,1.084),.018,7);
    }
    m.box(Iron,{-.356,0,.825},{.531,.28,.164});
    m.box(Iron,{-.153,.023,.823},{.298,.391,.234});
    m.box(Rubber,{-.031,0,.811},{.061,.168,.134});
    m.tube(CabSlate,{-.101,-.097,.695},{-.101,-.097,.977},.083,11);
    m.tube(CabSlate,{-.159,.192,.694},{-.159,.192,.972},.059,9);
    m.tube(Iron,{-.16,.191,.953},{-.256,.548,1.12},.023,7);
    for(int j=-10;j<10;j++){
        auto p=[&](int i){return V{-.41,.034*i,2.091+.00123*i*i};};
        m.tube(CabSlate,p(j),p(j+1),j%2?.012:.015,6);
    }
    if(rear)return;
    // Original tribute to the March 2021 farewell plates.
    V o={-.344,0,1.877},n={1,0,0},r={0,1,0};
    m.tube(Iron,o-n*.091,o,.392,43);
    m.tube(Silver,o,o+n*.014,.38,44);
    m.tube(Stripe,o+n*.012,o+n*.02,.361,44);
    for(int i=0;i<11;i++){
        auto p=[&](int j){
            double a=pi*(7+j)/24.;
            return o+V{.024,.362*std::cos(a),-.362*std::sin(a)};
        };
        m.triangle(Paint,o+V{.024,0,-.288},p(i),p(i+1));
    }
    numberPlate(m,o+V{.029,0,.015},n,r,"DD51",.119,CabSlate,Stripe,false);
    numberPlate(m,o+V{.036,0,.192},n,r,"AICHI",.067,Iron,Stripe,false);
    numberPlate(m,o+V{.041,0,-.164},n,r,"2021",.074,Paint,Stripe,false);
}

void hood(Model& m,bool rear,Model* cover){
    cap(m,rear);
    endPlatform(m,rear);
    cooling(m);
    for(int k:{-1,1}){
        auto p=[&](double d,double y,double h){return V{-d,y*k,h};};
        radiator(m,k);
        // The shop mirrors this panel and only opens the side
        // facing the camera. A train in service carries both.
        if(!cover || k<0)covers(cover?*cover:m,k);
        // The coolers and silencer stay attached at either side of
        // the removable panels.
        for(double d:{3.129,6.142})
            m.box(Body,p(d,.502,2.001),{.134,1.012,1.349});
        m.box(Iron,p(4.622,.691,1.279),{6.94,.73,.135});
        m.box(Body,p(4.199,1.318,1.241),{5.917,.621,.121});
        m.box(Body,p(4.164,1.617,1.264),{5.827,.049,.065});
        for(int j=0;j<3;j++)
            m.box(CabSlate,p(4.304,1.122+j*.163,1.319),{5.601,.036,.029});
        m.box(Body,p(6.687,1.031,1.559),{1.031,.231,.561});
        m.box(Stripe,p(6.683,1.034,stripe),{.978,.233,.064});
        m.box(Paint,p(6.657,.536,2.17),{1.001,1.12,.593});
        m.box(Seal,p(6.581,.921,2.492),{.872,.445,.678});
        for(int j=0;j<12;j++)
            m.box(Paint,p(6.573,1.164,2.292+j*.041),{.771,.064,.029});
        m.box(Zinc,p(6.779,1.104,1.667),{.667,.132,.435});
        m.box(Iron,p(6.782,1.183,1.664),{.561,.055,.344});
        for(int j=0;j<9;j++)
            m.box(Body,p(6.785,1.241,1.508+j*.039),{.527,.017,.011});
        m.tube(Stripe,p(6.856,1.551,1.299),p(6.856,1.551,2.262),.021,7);
        m.tube(Stripe,p(6.856,1.551,2.26),p(6.856,1.429,2.346),.021,7);
        m.tube(Stripe,p(6.856,1.431,2.349),p(6.856,1.131,2.349),.021,7);
        m.tube(Stripe,p(6.856,1.131,2.349),p(6.856,1.131,1.932),.021,7);
        m.box(CabSlate,p(4.653,.734,2.707),{2.93,.428,.072});
        for(int j=0;j<9;j++)
            m.box(Alloy,p(3.292+j*.343,.75,2.789),{.043,.058,.029});
    }
    m.box(Paint,{-4.612,0,2.741},{3.164,1.906,.089});
    m.box(Paint,{-4.654,0,2.788},{2.786,1.284,.052});
    for(double d:{3.597,5.759}){
        m.box(Copper,{-d,0,2.823},{.046,1.347,.027});
        m.box(Paint,{-d,0,2.842},{.052,1.351,.023});
    }
    m.box(CabSlate,{-6.617,0,2.585},{.967,1.694,.514});
    m.box(Paint,{-6.491,0,2.819},{.682,1.495,.099});
    m.tube(Iron,{-6.761,0,2.837},{-6.761,0,3.464},.274,25);
    m.tube(CabSlate,{-6.761,0,2.848},{-6.761,0,3.443},.295,25);
    m.tube(CabSlate,{-6.761,0,3.443},{-6.761,0,3.507},.284,24);
    m.tube(Seal,{-6.761,0,3.495},{-6.761,0,3.511},.228,26);
    m.box(Alloy,{-6.731,0,2.974},{.591,.411,.058});
    m.box(Iron,{-6.715,0,2.945},{.597,.401,.042});
}
}

void diesel(Model& m,Model* hoodPanels){
    cab(m);
    windscreen(m);
    hood(m,false,hoodPanels);
    Model other;
    hood(other,true,nullptr);
    windscreen(other);
    m.mount(other,reverse);
    m.box(Iron,{-9,0,1.195},{15.933,3.042,.188});
    for(int k:{-1,1}){
        m.box(Body,{-9,k*1.597,1.212},{3.893,.094,.124});
        m.box(Iron,{-9,k*1.377,1.082},{14.428,.226,.144});
        for(double d:{6.316,11.684}){
            m.box(CabSlate,{-d,k*.683,.678},{1.632,1.113,.734});
            m.box(Body,{-d,k*1.243,.699},{1.549,.034,.591});
            m.box(Iron,{-d,k*1.265,1.027},{1.591,.041,.109});
            for(double a:{-.631,.004,.636}){
                m.box(Iron,{-d+a,k*1.277,.692},{.065,.127,.696});
                m.box(Alloy,{-d+a,k*1.343,.586},{.021,.011,.416});
            }
            m.tube(Seal,{-d+.241,k*1.211,.819},{-d+.241,k*1.417,.847},.054,9);
            m.tube(Alloy,{-d+.241,k*1.414,.847},{-d+.241,k*1.447,.854},.067,9);
        }
    }
    if(!hoodPanels){
        // The cutaway operates in final-size rail coordinates. Apply
        // the inverse width now for the two fixed fans on the line.
        Model fanWheel=fanBlades();
        for(double d:{fan,18.-fan})
            m.mount(fanWheel,{{-d,0,2.777},{1,0,0},{0,1.65/1.459,0}});
    }
}

void truck(Model& m,double x,bool middle){
    const double length=middle?.8:1.1;
    m.box(Iron,{x,0,.594},{.473,1.874,.188});
    m.tube(CabSlate,{x,0,.62},{x,0,1.132},.237,12);
    for(int k:{-1,1}){
        auto p=[&](double a,double b,double z){return V{x+a,k*b,z};};
        m.box(CabSlate,p(0,1.093,.817),{2*length+.869,.151,.203});
        m.box(Iron,p(0,1.136,.826),{2*length+.742,.084,.154});
        m.box(CabSlate,p(0,1.169,.804),{2*length+.64,.046,.118});
        m.box(CabSlate,p(0,1.11,.431),{.675,.219,.286});
        m.box(Body,p(0,1.168,.465),{.649,.174,.142});
        if(!middle){
            m.tube(Iron,p(-.492,1.256,.694),p(.492,1.256,.694),.105,12);
            m.tube(Alloy,p(-.291,1.256,.694),p(.291,1.256,.694),.109,13);
            for(int sign:{-1,1})m.box(CabSlate,p(sign*.171,1.267,.693),{.052,.241,.24});
        }
        for(int j:{-1,1}){
            double a=length*j;
            m.box(CabSlate,p(a,1.043,.421),{.268,.277,.314});
            m.box(Iron,p(a,1.123,.417),{.213,.133,.219});
            m.tube(Iron,p(a,1.168,.43),p(a,1.237,.43),.139,12);
            m.tube(Body,p(a,1.236,.43),p(a,1.258,.43),.119,12);
            m.tube(CabSlate,p(a,1.248,.43),p(a,1.269,.43),.086,11);
            for(int n=0;n<5;n++){
                V b=p(a+.086*std::cos(n*2.*pi/5.),1.263,.43+.086*std::sin(n*2.*pi/5.));
                m.tube(Zinc,b,b+V{0,k*.019,0},.014,6);
            }
            m.box(CabSlate,p(a,1.067,.279),{.781,.181,.097});
            for(double side:{-.253,.253}){
                V b=p(a+side,1.09,.354);
                m.tube(Iron,b,b+V{0,0,.381},.073,9);
                for(int n=0;n<7;n++){
                    V c=b+V{0,0,.042+n*.048};
                    m.tube(CabSlate,c,c+V{0,0,.027},.112,9);
                }
                m.box(Iron,p(a+side,1.091,.687),{.272,.193,.071});
                m.box(Body,p(a+side,1.08,.369),{.252,.181,.061});
            }
            m.box(CabSlate,p(a+.401*j,.739,.343),{.075,.174,.234});
            m.box(Iron,p(a+.349*j,.765,.737),{.152,.433,.186});
            m.tube(CabSlate,p(j*(length+.372),.988,.679),p(j*(length+.372),-.174,.678),.061,9);
            m.tube(Alloy,p(a+.375*j,1.188,.385),p(a+.372*j,1.181,.816),.012,7);
        }
        m.tube(CabSlate,p(0,1.093,.552),p(0,1.093,.751),.165,11);
        m.box(Iron,p(.066,1.008,.226),{length+.111,.136,.061});
    }
}
}
