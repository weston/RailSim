#include "CabDetail.h"
#include "NumberPlate.h"

namespace rail {
// LS01 has a bowed face with a nearly flat emergency exit. The driver and
// guard panes turn into the cab sides. Blades must follow that same bow.
V loopPoint(Series,double y,double z,double gap){
    const double a=std::abs(y);
    const double r=std::clamp((a-1.283)/.367,0.,1.);
    const double turn=.346*(1.-std::sqrt(1.-r*r));
    const double waist=std::max(0.,1.534-z);
    const double rake=std::max(0.,z-1.78)*.049+std::max(0.,z-3.404)*.197;
    return {gap-.036-.079*y*y-turn-rake-.253*waist*waist,y,z};
}
namespace {
V front(double y,double z,double gap=0.){return loopPoint(Series::Loop323,y,z,gap);}
V normal(double y,double z){
    if(std::abs(y)>1.64999)return {0,y>0?1.:-1.,0};
    return (front(y+.00001,z)-front(y-.00001,z)).cross(front(y,z+.00001)-front(y,z-.00001)).unit();
}
double crown(double y){return 3.45+.36*std::sqrt(std::max(0.,1.-std::pow(y/1.65,6)));}
double turnUp(double y){
    const double a=std::abs(y)/1.65;
    return 1.743+.127*a*a+.378*std::pow(a,3.83);
}
double sill(double y){return 1.34+.298*std::pow(std::abs(y)/1.65,2.18);}
// Each pair of sections shares a set of vertices at the seals, the orange
// eyebrows and the waist. Keep normals continuous across paint boundaries.
void face(Model& m,int k,double length){
    auto band=[&](double a,double b){
        const double center=std::abs(a+b)*.5;
        const bool exit=center<=.408,post=center<=.523 || center>1.588;
        auto levels=[&](double y){
            const double s=sill(y),edge=turnUp(y);
            const double floor=exit?2.02:std::max(2.185,edge+.04);
            const double top=crown(y);
            return std::array<double,17>{.938,1.077,s-.116,s-.039,s,s+.082,edge-.053,edge,
                floor,floor+.041,2.594,2.991,3.176,3.221,top-.145,top-.093,top};
        };
        const auto u=levels(a),v=levels(b);
        const bool pane=(exit && center<.319) || !post;
        const Surface shoulder=exit?Seal:post?Seal:Glazing;
        Surface finish[]={Alloy,Body,Alloy,Paint,Seal,Enamel,Paint,Seal,
                          Rubber,pane?Glazing:Seal,pane?Glazing:Seal,pane?Glazing:Seal,
                          exit?Seal:shoulder,Seal,Paint,Enamel};
        if(center>1.588){
            for(int j=7;j<15;j++)finish[j]=center>1.615?Enamel:Paint;
            if(center>1.615)finish[6]=Enamel;
        }
        for(int j=0;j<16;j++){
            const double depth=exit?.029:0.;
            const V p=front(a,u[j],depth),q=front(b,v[j],depth),
                    r=front(b,v[j+1],depth),t=front(a,u[j+1],depth);
            m.smooth(finish[j],p,q,r,t,normal(a,u[j]),normal(b,v[j]),normal(b,v[j+1]),normal(a,u[j+1]));
        }
        if(exit)for(int j:{0,16})m.quad(Alloy,front(a,u[j]),front(b,v[j]),front(b,v[j],.029),front(a,u[j],.029));
        auto roof=[](double y,double z){return V{0,(1.08/1.65)*std::pow(y/1.65,5),(z-3.45)/.36}.unit();};
        const double za=u.back(),zb=v.back();
        m.smooth(Body,front(a,za),front(b,zb),{-length,b,zb},{-length,a,za},
                 roof(a,za),roof(b,zb),roof(b,zb),roof(a,za));
        m.quad(Iron,front(b,.938),front(a,.938),{-length,a,.938},{-length,b,.938});
        // Two returns of the anti-climber and the stepped sill.
        for(int j=0;j<3;j++){
            constexpr double z[]={.938,.954,1.029,1.068},d[]={0.,.07,.07,.002};
            m.quad(j==0?Alloy:Body,front(a,z[j],d[j]),front(b,z[j],d[j]),
                                   front(b,z[j+1],d[j+1]),front(a,z[j+1],d[j+1]));
        }
    };
    double y=0.;
    auto next=[&](double end,int n){
        for(int j=0;j<n;j++){
            double a=std::lerp(y,end,double(j)/n)*k,b=std::lerp(y,end,double(j+1)/n)*k;
            if(k<0)std::swap(a,b);
            band(a,b);
        }
        y=end;
    };
    next(.319,5);next(.408,2);next(.523,3);next(1.283,14);
    next(1.516,7);next(1.588,5);next(1.615,3);next(1.644,5);next(1.65,4);
    for(int j=0;j<18;j++){
        double a=.94+2.833*j/18,b=.94+2.833*(j+1)/18;
        double q=.408*k;
        m.quad(Seal,front(q,a,-.001),front(q,a,.032),front(q,b,.032),front(q,b,-.001));
        m.beam(Rubber,front(q,a,.031),front(q,b,.031),.019,.016);
        m.beam(Seal,front(.382*k,a,.031),front(.382*k,b,.031),.008,.008);
    }
    for(int j=0;j<3;j++){
        V pt=front(.429*k,1.954+.498*j,.022);
        m.tube(Iron,pt,pt+V{0,0,.146},.021,8);
        m.tube(Alloy,pt,pt+V{0,0,.039},.0225,8);
    }
    m.beam(Alloy,front(.287*k,1.123,.061),front(0,1.117,.061),.033,.027);
    for(double y:{.119,.272})m.tube(Iron,front(y*k,1.125,.028),front(y*k,1.125,.067),.012,7);
}
// Three round optical cells in a swept, recessed black housing. The bezel
// and lens rings are projected onto the skin, including at the outer tip.
void headlamp(Model& m,int k,bool rear){
    auto lens=[&](double y,double z,double d){return front(k*y,z,d);};
    auto outline=[&](double a,double scale,double gap){
        const double h=std::cos(a),v=std::sin(a);
        const double y=1.007+.342*scale*h;
        const double z=1.661+.102*scale*h+.133*scale*v*(1.-.17*std::pow(h,2))-.017*h*h;
        return lens(y,z,gap);
    };
    constexpr int cuts=36;
    for(int j=0;j<cuts;j++){
        double a=k*j*2*pi/cuts,b=k*(j+1)*2*pi/cuts;
        m.quad(Silver,outline(a,1.076,.003),outline(b,1.076,.003),outline(b,1.,.012),outline(a,1.,.012));
        m.quad(Rubber,outline(a,1.,.012),outline(b,1.,.012),outline(b,.942,.019),outline(a,.942,.019));
        m.quad(Seal,outline(a,.942,.019),outline(b,.942,.019),outline(b,.41,.024),outline(a,.41,.024));
        m.triangle(Seal,lens(1.007,1.661,.024),outline(a,.41,.024),outline(b,.41,.024));
    }
    for(int cell=0;cell<3;cell++){
        const bool marker=cell==2,live=marker==rear;
        const double y=.823+.16*cell,z=1.59+(cell==1?.079:cell==2?.12:0.);
        const double radius=cell==0?.065:cell==1?.079:.053;
        const Surface bulb=live?(rear?RedLight:Light):marker?RedFabric:Iron;
        auto point=[&](double t,double scale,double d){
            return lens(y+std::cos(t)*scale*radius*1.119,z+std::sin(t)*scale*radius,d);
        };
        V tip=lens(y,z,.052);
        for(int i=0;i<20;i++){
            double a=k*2*pi*i/20,b=k*2*pi*(i+1)/20;
            m.quad(Alloy,point(a,1.07,.023),point(b,1.07,.023),point(b,.979,.04),point(a,.979,.04));
            m.quad(!cell && live?Yellow:i%2?Silver:Enamel,point(a,.979,.04),point(b,.979,.04),
                   point(b,.758,.033),point(a,.758,.033));
            m.triangle(bulb,tip,point(a,.758,.033),point(b,.758,.033));
        }
        if(live)m.lamps.push_back({tip,radius*.82,normal(k*y,z)});
    }
}
void apron(Model& m,int k){
    // A slot through the pressed centre section exposes the drawbar.
    auto pt=[&](double u,double z,double gap=0.){
        return V{gap-.013-.115*u*u-.133*std::max(0.,u-1.225)-.062*(.938-z),u*k,z};
    };
    for(int i=0;i<16;i++){
        const double a=.1*i,b=a+.1;
        double low=.202+.013*a,high=.202+.013*b;
        double top=i<8?.422:.888;
        V p=pt(a,low),q=pt(b,high),r=pt(b,top),t=pt(a,top),d{-.09,0,0};
        m.quad(Body,p,q,r,t);
        m.quad(Iron,p,q,q+d,p+d);
        m.quad(Body,t,r,r+d,t+d);
        if(i==0 || i==8)m.quad(Alloy,p,t,t+d,p+d);
        if(i==15){
            m.quad(Body,q,r,{-1.152,k*1.547,.91},{-1.022,k*1.547,.257});
            for(int j=0;j<3;j++)m.box(Alloy,{-.802,k*1.586,.388+j*.168},{.351,.056,.025});
        }
        if(i>=8 && i<12){
            for(double z:{.466,.875})
                m.beam(Alloy,pt(a,z,.002),pt(b,z,.002),.007,.007);
            if(i==8 || i==11){
                double y=i==8?.823:1.18;
                m.beam(Iron,pt(y,.472,.003),pt(y,.875,.003),.006,.008);
                for(double z:{.502,.839})m.tube(Silver,pt(y,.001+z),pt(y,.001+z,.012),.014,7);
            }
        }
    }
    m.box(Iron,{-.338,k*.754,.896},{.316,.093,.187});
    m.beam(Silver,{-.264,k*.858,.519},{-.165,k*.283,.641},.056,.092);
}
void flank(Model& m,const Spec& s,int k){
    // A single recessed crew door occupies the side of each driver's cab.
    const double y=k*1.65,back=-s.nose();
    const double a=back+.123,b=a+.826;
    const double edge=sill(y);
    const double z[]={.938,1.069,1.25,edge-.116,edge-.039,edge,edge+.082,2.074,2.129,
                      2.561,3.074,3.123,3.261,3.45};
    for(int j=0;j<13;j++){
        auto section=[&](Surface finish,double u,double v){
            m.quad(finish,{u,y,z[j]},{v,y,z[j]},{v,y,z[j+1]},{u,y,z[j+1]});
        };
        Surface skin=j==3?Alloy:j==4?Paint:j==5?Seal:j<3?Body:Enamel;
        section(skin,back,a);
        bool window=j>=8 && j<10;
        section(skin,a,a+.128);
        section(window?Glazing:j==7 || j==10?Seal:skin,a+.128,b-.128);
        section(skin,b-.128,b);
        m.quad(skin,{b,y,z[j]},front(y,z[j]),front(y,z[j+1]),{b,y,z[j+1]});
    }
    for(double x:{a+.128,b-.128})m.box(Seal,{x,y,2.603},{.049,.024,1.04});
    for(double x:{a,b}){
        m.box(Rubber,{x,y,2.271},{.033,.038,2.027});
        m.box(Silver,{x+.012,y+k*.018,2.27},{.009,.022,2.002});
        V u{x+.035*(x==a?-1:1),y+k*.058,1.445};
        m.tube(Alloy,u,u+V{0,0,1.289},.018,8);
        for(double dz:{0.,1.289})m.tube(Silver,u+V{0,0,dz},V{x,y,1.445+dz},.017,8);
    }
    for(double z:{1.26,3.279})m.box(Rubber,{a+.413,y, z},{.85,.032,.019});
    for(double z:{1.513,1.823}){
        m.box(Silver,{a+.163,y+k*.034,z},{.168,.051,.048});
        m.tube(Alloy,{a+.112,y,z},{a+.112,y+k*.061,z},.034,9);
    }
    for(double z:{1.123,1.232})m.box(Alloy,{a+.413,y,z},{.85,.135,.042});
    m.box(Alloy,{a+.413,y,3.334},{.934,.077,.031});
    V p{back+.247,k*1.163,3.765};
    m.box(Alloy,p,{.195,.11,.057});
    m.tube(Rubber,p,p+V{0,0,.088},.042,10);
    m.tube(Alloy,p+V{0,0,.082},p+V{0,0,.283},.026,10);
}
}
void loopFront(Model& m,const Spec& s,bool rear){
    for(int k:{-1,1}){
        face(m,k,s.nose());
        flank(m,s,k);
        headlamp(m,k,rear);
        apron(m,k);
    }
    // Orange ring low in the emergency door, beneath the class display.
    for(int i=0;i<20;i++){
        auto p=[](double a,double r){return front(std::sin(a)*r,2.347+std::cos(a)*r,.033);};
        double a=pi*i/10,b=a+.201;
        m.quad(i%2?Paint:Carmine,p(a,.197),p(b,.197),p(b,.242),p(a,.242));
    }
    const auto board=headboard(s);
    for(bool middle:{false,true}){
        V p=middle?board.run:board.center;
        double w=middle?board.runWidth:board.width,h=middle?board.runHeight:board.height;
        Model panel;
        panel.box(Seal,{-.077,0,0},{.116,w+.081,h+.063});
        panel.box(Rubber,{-.021,0,0},{.025,w+.019,h+.019});
        destination(panel,middle?"LOCAL":"OSAKA",-.029,0.,.018);
        const double slope=middle?0.:board.slope;
        m.mount(panel,{p,{1,-slope,0},{slope,1,0}});
    }
    numberPlate(m,front(-1.282,2.414,.011),normal(-1.282,2.414),{.213,1,0},"LS01",.073,Shell,Seal,false);
    drawgear(m,s);
}
}
