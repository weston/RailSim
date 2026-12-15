#include "MizuProfile.h"
#include "Coupler.h"

// The deck railing is an open sweep. It wraps around the balcony
// independently of the windows and runs all the way up to the roof.
namespace rail::mizu {
namespace {
constexpr int slices=18;
constexpr double end=1.81;
constexpr double brow=3.333,corner=3.569;

double shield(double y,double z){
    const double q=std::clamp((z-brow)/.726,0.,1.);
    const double u=std::clamp(std::abs(y)/width(z),0.,1.);
    const double t=1.-std::sqrt(1.-u*u);
    const double nose=1.052+q*1.128+.035*q*q;
    return nose+(corner-nose)*(.069*t+.931*t*t);
}
struct Rib {
    double d,z,w;
    V at(int j,int k)const{
        const double t=j*pi/(2*slices),v=1.-std::cos(t);
        return {-d-(end-d)*v*(.236+.764*v),w*k*std::sin(t),z};
    }
};
template<class SurfacePoint>
void curved(Model& m,Surface finish,int j,int i,int k,int n,const SurfacePoint& pt){
    auto normal=[&](int a,int b){
        auto u=pt(std::min(a+1,slices),b)-pt(std::max(a-1,0),b);
        auto v=pt(a,std::min(n,b+1))-pt(a,std::max(0,b-1));
        return (u.cross(v)*k).unit();
    };
    const int a=k>0?j:j+1,b=k>0?j+1:j;
    m.smooth(finish,pt(a,i),pt(b,i),pt(b,i+1),pt(a,i+1),
        normal(a,i),normal(b,i),normal(b,i+1),normal(a,i+1));
}
// Projector, polished mounting bezel, amber filter and outer fairing.
void optics(Model& m,int k,bool inner,bool rear){
    const double y=inner?1.049:1.346;
    const double v=1.-std::sqrt(1.-std::pow(y/1.648,2.));
    const double x=.032+(end-.032)*v*(.236+.764*v);
    const V at={-x-.044,y*k,1.713+(inner?0.:.016)};
    V normal=V{1.,k*(inner?.144:.376),.015}.unit();
    auto ring=[&](Surface mat,double a,double b,double r){
        m.tube(mat,at+normal*a,at+normal*b,r,22);
    };
    ring(Paint,-.211,.047,.163);
    ring(Body,.042,.063,.134);
    ring(Silver,.056,.087,.113);
    ring(Seal,.083,.094,.105);
    ring(Alloy,.092,.099,.098);
    ring(rear?(inner?RedLight:Iron):inner?Yellow:Light,.098,.11,.086);
    if(!rear || inner){
        ring(rear?RedLight:Light,.109,.116,inner?.054:.076);
        m.lamps.push_back({at+normal*.115,inner?.099:.113,normal});
    }
    for(int j=0;j<4;j++){
        const double a=(j+.5)*pi*.5;
        const V p=at+normal*.051+V{0,.139*std::sin(a),.139*std::cos(a)};
        m.tube(Silver,p-normal*.049,p,.008,6);
    }
}
void pilot(Model& m,int k){
    // A wide notch in the apron leaves the tightlock and cross member
    // exposed. Taper the wing behind it, clear of the leading journal.
    const Rib rows[]={{.211,.139,1.317},{.161,.176,1.358},{.134,.234,1.391},{.136,.26,1.402},
                      {.17,.277,1.394},{.178,.335,1.424},{.208,.819,1.546},{.211,.869,1.552}};
    for(int j=0;j<slices;j++)for(int i=0;i<7;i++){
        if(i>=5 && j<7)continue;
        auto pt=[&](int a,int b){return rows[b].at(a,k);};
        curved(m,i==2?Body:Paint,j,i,k,7,pt);
        if(i==5 && j==7){
            V a=pt(j,i),b=pt(j,i+1),in{-.409,0.,0.};
            m.quad(Iron,a,b,b+in,a+in);
        }
    }
    for(int i=0;i<7;i++){
        V a=rows[i].at(slices,k),b=rows[i+1].at(slices,k);
        auto trim=[](V t){t.x-=.311*t.z+.62*std::max(.0,.616-t.z);return t;};
        m.triangle(Paint,a,b,trim(b));m.triangle(Paint,a,trim(b),trim(a));
        m.beam(Body,trim(a),trim(b),.026,.016);
    }
    m.box(Iron,{-1.204,.827*k,.755},{1.689,.265,.409});
    m.box(Alloy,{-.486,.744*k,.821},{.173,.192,.282});
    m.tube(Iron,{-.323,.71*k,.398},{-.311,.77*k,.79},.031,8);
    m.box(Iron,{-1.383,k*1.192,.839},{1.061,.206,.366});
    m.beam(Body,{-.436,k*1.013,.858},{-1.967,k*1.539,.858},.048,.05);
}
// The shoulder rolls into the upper canopy without a divider down
// the middle of the glass. Keep the wipers on this same curved sheet.
void canopy(Model& m,int k){
    const double rows[]={3.226,brow,3.39,3.416,3.514,3.619,3.733,3.823,3.911,3.942,3.971,spring};
    auto pt=[&](int j,int i){
        const double z=rows[i];
        const double y=k*width(z)*std::sin(j*pi/(2*slices));
        if(i==0)return V{-shield(y,brow)-.23*(1.-double(j)/slices),y,z};
        return point(y,z,0.);
    };
    for(int j=0;j<slices;j++){
        for(int i=0;i<11;i++){
            Surface mat=i==0?Body:Paint;
            if(i>0 && i<10)mat=Seal;
            if(i>=3 && i<9 && j!=11 && j<17)mat=Glazing;
            curved(m,mat,j,i,k,11,pt);
        }
        V a=pt(j,0),b=pt(j+1,0);
        auto inner=[](V p){
            if(std::abs(p.y)>1.33)return V{-corner,p.y,3.127};
            return V{std::min(p.x,-1.729),p.y,2.892};
        };
        m.quad(Seal,a,b,inner(b),inner(a));
        m.tube(Seal,pt(j,2),pt(j+1,2),.019,7);
        m.tube(Body,pt(j,9),pt(j+1,9),.021,7);
        // The overhanging peak narrows towards the corner posts.
        if(j<13){
            auto visor=[&](int n,double s){
                auto v=pt(n,9);return v+V{.273*s*(1.-std::pow(n/13.,4)),0.,s*.028};
            };
            m.quad(Paint,visor(j,0.),visor(j+1,0.),visor(j+1,1.),visor(j,1.));
            m.tube(Body,visor(j,1.),visor(j+1,1.),.021,8);
        }
        a=pt(j,11);b=pt(j+1,11);
        auto r=[](V v){return V{-join,v.y,top(v.y)};};
        auto lift=[](V v){v.z=top(v.y);return v;};
        m.quad(Paint,lift(a),lift(b),r(b),r(a));
        m.quad(Paint,a,b,lift(b),lift(a));
    }
    for(int i=0;i<11;i++){
        V a=pt(slices,i),b=pt(slices,i+1);
        m.quad(Paint,a,b,{-join,b.y,b.z},{-join,a.y,a.z});
    }
    m.box(Seal,{-.5*(corner+join),k*1.479,3.205},{join-corner,.185,.177});
}

void lower(Model& m,int k){
    const Rib skin[]={{.115,1.016,1.573},{.074,1.034,1.596},{.055,1.098,1.611},
        {.051,1.14,1.621},{.134,1.167,1.626},{.098,1.271,1.63},{.029,1.544,1.646},
        {.024,1.653,1.648},{.049,1.864,1.65},{.081,1.973,1.65}};
    auto pt=[&](int j,int i){return skin[i].at(j,k);};
    auto back=[&](int i){auto a=pt(slices,i);return V{-join,k*width(a.z),a.z};};
    for(int i=0;i<9;i++){
        for(int j=0;j<slices;j++)curved(m,i==3?Body:Paint,j,i,k,9,pt);
        m.quad(Paint,pt(slices,i),back(i),back(i+1),pt(slices,i+1));
    }
    // Inboard bulwark panels, inset step lamps and the deck itself.
    auto rim=[&](int j,double z, double inset){
        V a=pt(j,9);
        return V{-end+(end+a.x)*(1.-inset),a.y*(1.-inset),z};
    };
    for(int j=0;j<slices;j++){
        auto strip=[&](Surface mat,double z0,double z1,double d0,double d1){
            m.quad(mat,rim(j,z0,d0),rim(j+1,z0,d0),rim(j+1,z1,d1),rim(j,z1,d1));
        };
        strip(Body,1.973,2.003,0.,.014);
        strip(Stripe,2.003,2.008,.014,.04);
        strip(Paint,2.008,1.991,.04,.071);
        strip(Paint,1.991,floor+.026,.071,.089);
        strip(Silver,floor+.027,floor,.089,.089);
        if(j==3 || j==10 || j==16)strip(DeckLamp,floor+.058,floor+.078,.091,.091);
        if(j%6==2)m.beam(Body,rim(j,1.941,.075),rim(j,floor+.026,.091),.009,.009);
        auto a=rim(j,floor,.086),b=rim(j+1,floor,.086);
        m.triangle(Alloy,{-end,0.,floor},a,b);
        a=pt(j,0);b=pt(j+1,0);
        m.triangle(Iron,{-end,0.,a.z},a,b);
    }
    m.box(Alloy,{-(join+end)*.5,k*.686,floor-.025},{join-end,1.491,.05});
    for(int j=0;j<4;j++){
        auto p=V{-.417-.244*j,k*.241,floor+.004};
        m.box(Silver,p,{.17,.133,.006});
        m.tube(Iron,p,p+V{0.,0.,.005},.014,7);
    }
}
// Bend each solid oval rail around the rounded end and tangent to the
// wall. The edge inlay follows it past the crew door into the eaves.
void gallery(Model& m,int k){
    constexpr int steps=18,run=slices+steps;
    auto get=[&](int j,int i){
        const double a=std::min(j,slices)*pi/(2.*slices),b=1.-std::cos(a);
        double d=.054+(end-.054)*b*(.236+.764*b);
        if(j>slices)d=end+4.42*(j-slices)/steps;
        const double v=std::max(0.,(d-.21)/6.02);
        const double z=2.062+.222*i+std::pow(v,1.092)*(1.771-.198*i);
        const double r=j<slices?1.621*std::sin(a):width(z)+.058-.136*std::pow(v,14);
        return V{-d,k*r,z};
    };
    for(int i=0;i<5;i++){
        auto frame=[&](int j){
            V tangent=(get(std::min(run,j+1),i)-get(std::max(0,j-1),i)).unit();
            V outward=(tangent.cross({0.,0.,1.})*k).unit();
            return Frame{get(j,i),tangent,outward,(outward.cross(tangent)*k).unit()};
        };
        constexpr int around=10;
        auto ring=[&](const Frame& f,int p,bool normal){
            const double a=2.*pi*p/around;
            V v=f.left*(.042*std::cos(a))+f.up*(.035*std::sin(a));
            return normal?v.unit():f.origin+v;
        };
        Frame prev=frame(0);
        for(int j=1;j<=run;j++){
            Frame next=frame(j);
            for(int n=0;n<around;n++){
                int r=k>0?n:n+1,s=k>0?n+1:n;
                Surface mat=n==1?Stripe:n==2?Silver:n==9?Body:Paint;
                m.smooth(mat,ring(prev,r,false),ring(next,r,false),ring(next,s,false),ring(prev,s,false),
                             ring(prev,r,true),ring(next,r,true),ring(next,s,true),ring(prev,s,true));
            }
            if((j==4 || j==13 || j==20 || j==24) && i==4){
                V a=get(j,0),b=get(j,4),in=next.left*(-.041);
                m.tube(Body,a+in-V{0,0,.146},b+in,.039,9);
                m.tube(Body,a+in-V{0,0,.105},a+in,.051,8);
            }
            prev=next;
        }
    }
    // The inboard wall rises just below the bottom rail. Only the
    // driver has side windows above this point.
    for(int n=0;n<10;n++){
        double d=end+(join-end)*n/10.,next=end+(join-end)*(n+1)/10.;
        auto a=[](double d,double z){return V{-d,width(z),z};};
        auto at=[&](double d,double z){auto v=a(d,z);v.y*=k;return v;};
        auto height=[](double d){return 2.02+std::pow((d-.21)/6.02,1.092)*1.771;};
        double z=height(d),h=height(next);
        V l=at(d,z),r=at(next,h),bl=at(d,1.973),br=at(next,1.973);
        V inside{0.,-.12*k,0.};
        m.quad(Paint,l,r,br,bl);
        m.quad(Body,l,r,r+inside,l+inside);
        m.quad(Paint,l+inside,r+inside,br+inside,bl+inside);
        m.quad(Paint,bl+inside,br+inside,at(next,floor)+inside,at(d,floor)+inside);
        if(n>=3){
            m.quad(Body,l+inside,r+inside,at(next,3.26)+inside,at(d,3.26)+inside);
            m.box(Silver,{-d,k*1.56,3.186},{.016,.013,.12});
        }
    }
}
void underCab(Model& m,bool rear){
    m.box(Body,{-2.324,.139,2.022},{.79,1.391,1.823});
    m.box(Seal,{-1.912,.147,2.312},{.073,1.27,1.061});
    m.box(Paint,{-1.869,.134,2.339},{.027,1.187,.987});
    m.box(Iron,{-1.854,.142,2.28},{.01,.978,.189});
    for(int j=-3;j<=3;j++)
        m.box(Body,{-1.848,.142,2.28+j*.025},{.011,.966,.013});
    m.box(Seal,{-2.744,0.,2.882},{2.044,2.668,.085});
    // Recess at the driver's feet. The observation deck is reached
    // along the opposite side of this enclosure.
    m.box(Seal,{-3.35,.487,1.982},{1.42,1.628,1.713});
    m.box(Alloy,{-3.2,.342,2.802},{1.711,1.753,.079});
    for(int i:{-1,1}){
        V edge{-3.987,-.926+i*.513,2.125};
        m.box(Body,edge,{.156,.124,2.042});
        m.box(Silver,edge+V{-.074,-i*.047,0.},{.019,.011,2.007});
    }
    m.box(Seal,{-3.97,-.926,3.131},{.21,1.108,.163});
    m.box(DeckLamp,{-4.083,-.926,3.137},{.018,.867,.037});
    for(int k:{-1,1}){
        auto a=V{-2.036,k*1.469,1.728};
        for(int n=0;n<4;n++)m.box(Seal,a+V{0.,0.,n*.047},{.333,.024,.027});
        m.tube(Silver,{-2.76,k*1.369,1.947},{-3.85,k*1.369,1.947},.025);
    }
    for(int i=-2;i<=2;i++){
        V at{-1.482-.071*std::abs(i),.472*i,3.23};
        m.tube(Alloy,at,at-V{0.,0.,.016},.045,12);
        m.tube(rear?DeckLamp:Enamel,at-V{0,0,.015},at-V{0,0,.023},.033,10);
    }
}
}
Model balconyDoor(bool tail){
    Model m;
    constexpr double x=-4.064,y=-.926;
    for(int j:{-1,1}){
        m.box(Seal,{x,y+j*.416,2.113},{.076,.13,2.005});
        m.box(Silver,{x-.034,y+j*.36,2.403},{.023,.011,1.036});
    }
    m.box(Body,{x,y,1.512},{.081,.74,.816});
    m.box(Body,{x,y,2.993},{.081,.74,.202});
    m.box(Glazing,{x,y,2.399},{.018,.723,1.02});
    for(int j:{-1,1}){
        m.box(Stripe,{x+j*.045,y,1.847},{.014,.751,.026});
        m.box(Seal,{x+j*.052,y-.396,2.069},{.034,.133,.336});
        for(int n:{-1,1})m.box(Bronze,{x+j*.087,y-.396,2.079+n*.175},{.138,.047,.031});
        m.tube(Silver,{x+j*.145,y-.396,1.893},{x+j*.145,y-.396,2.262},.026);
    }
    // A detached showroom door is already in the finished tail frame.
    if(tail)for(auto& [id,part]:m.meshes)for(auto& v:part.vertices){
        v.x=-float(Plan{9}.end())-v.x;
        v.y*=-scale;v.nx*=-1;v.ny*=-1;
    }
    return m;
}
V point(double y,double z,double raise){return {-shield(y,z)+raise,y,z};}
void cab(Model& m,const Spec&,bool rear){
    for(int k:{-1,1}){
        pilot(m,k);
        lower(m,k);
        canopy(m,k);
        gallery(m,k);
        optics(m,k,true,rear);
        optics(m,k,false,rear);
    }
    underCab(m,rear);
    m.box(Seal,{-.956,0,.683},{.146,2.417,.689});
    m.box(Iron,{-.449,0,.511},{.247,2.017,.136});
    m.box(Body,{-.319,0,.499},{.043,1.945,.114});
    m.tube(Alloy,{-.337,-.873,.577},{-.337,.873,.577},.024,10);
    m.tube(Iron,{-1.346,0,.831},{-.13,0,.831},.183,14);
    tightCoupler(m,.831);
    m.box(Seal,{-.097,0,.832},{.362,.409,.327});
    upholster(m,Iron,{.012,0,.833},{.153,.243,.195},{.078,.068,.062});
    for(int k:{-1,1}){
        m.box(Iron,{-.472,k*.331,.783},{.114,.164,.422});
        m.tube(Seal,{-.241,k*.372,.515},{-.339,k*.479,.952},.042,10);
        m.tube(Alloy,{-.313,k*.457,.837},{-.322,k*.461,.892},.065,9);
        m.tube(Silver,{-.404,k*.323,.642},{-.371,k*.323,.642},.031,6);
        m.box(Iron,{-.36,k*.624,.941},{.11,.158,.093});
        m.tube(Alloy,{-.354,k*.525,.53},{-.351,k*.525,.799},.018,9);
    }
}
}
