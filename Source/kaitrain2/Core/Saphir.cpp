#include "Saphir.h"
#include "CarGlass.h"
#include "Gangway.h"
#include "NumberPlate.h"

namespace rail::izu {
namespace {
constexpr double belt=2.407,border=.579;
constexpr double skin=1.65,liner=1.566;
struct Pane {double d,w;};
struct Side {
    Model& m;
    Plan p;
    int k;
    double length,gate;
    double start()const{return p.cab()?seam:0.;}
    bool ocean()const{return p.rear()?k<0:k>0;}
    Surface lining()const{return p.premium()?CocoaWeave:p.rooms()?CherryWood:Linen;}

    // The private saloons and the gallery opposite them have different
    // window centres. Even the café counter has its own glazing rhythm.
    std::vector<Pane> openings()const{
        std::vector<Pane> out;
        if(p.rooms()){
            if(ocean()){
                for(int j=0;j<4;j++){
                    double mid=p.suite(j);
                    if(j==1 || j==2)out.push_back({mid,2.041});
                    else for(int n:{-1,1})out.push_back({mid+n*.978,1.532});
                }
            }else for(int j=-2;j<=2;j++)out.push_back({p.suiteEdge(2)+2.32*j,1.912});
        }else if(p.cafe()){
            for(int j=ocean()?0:5;j<7;j++)out.push_back({4.13+2.32*j,1.909});
        }else{
            if(ocean() && p.car==4)out.push_back({6.431,.719});
            for(int i=0;i<p.rows;i+=2)out.push_back({p.at(i)+p.pitch()*.5,p.premium()?2.074:1.916});
            if(p.rear())out.push_back({19.941,.74});
        }
        return out;
    }
    void wall(Surface mat,double a,double b,double z0,double z1,double y=skin)const{
        if(b<=a || z0>=z1)return;
        V v{-a,k*y,z0},w{-b,k*y,z0},u{-a,k*y,z1},t{-b,k*y,z1};
        if((k>0)==(y>=skin))m.quad(mat,v,w,t,u);
        else m.quad(mat,u,t,w,v);
    }
    void panel(double a,double b,double low=deck,double high=eaves,double in=liner)const{
        wall(Paint,a,b,low,high);
        wall(lining(),a,b,low,high,in);
    }
    void door(Doors* doors)const{
        auto& leaf=doors?(*doors)[0]:m;
        constexpr double z=2.447,h=.52,head=3.129;
        const double a=gate-.5*gateWidth,b=gate+.5*gateWidth;
        panel(a,b,head,eaves);
        for(int sign:{-1,1}){
            double x=-gate+sign*(gateWidth*.5+.016);
            m.box(Seal,{x,1.611*k,2.126},{.042,.105,2.006});
            m.box(Silver,{x,1.654*k,2.13},{.022,.011,1.984});
            leaf.box(Rubber,{-gate+sign*.495,1.622*k,2.135},{.015,.063,1.985});
        }
        for(bool upper:{false,true}){
            double lo=upper?z+h:deck,hi=upper?head:z-h;
            V size{gateWidth-.018,.035,hi-lo};
            leaf.box(Body,{-gate,1.633*k,.5*(lo+hi)},size);
            leaf.box(lining(),{-gate,1.601*k,.5*(lo+hi)},size);
        }
        for(bool in:{false,true})
            glass::window(leaf,-gate,k*(in?1.585:skin),.656,z,.857,gateWidth-.018,in?lining():Body,h,.175,in);
        leaf.box(Seal,{-gate,k*1.654,deck+.118},{.95,.014,.071});
        leaf.box(Alloy,{-gate,k*1.654,deck+.042},{.952,.018,.083});
        m.box(Silver,{-gate,k*1.535,deck-.016},{1.086,.223,.032});
        m.box(Yellow,{-gate,k*1.385,deck+.004},{1.055,.072,.011});
        m.box(Iron,{-gate,k*1.614,3.139},{1.037,.106,.021});
        m.box(DeckLamp,{-gate,k*1.414,3.176},{.944,.048,.026});
    }
    void field(double a,double b,const std::vector<Pane>& windows)const{
        // The sliding panel fits behind the near skin.
        double d=gate+(p.car==3 || p.car==4?1.:-1.)*1.052;
        auto blank=[&](double l,double h){
            const auto i=std::clamp(d-.547,l,h),j=std::clamp(d+.547,l,h);
            panel(l,i);panel(i,j,deck,eaves,1.447);panel(j,h);
        };
        double center=belt+(p.premium()?.12:0.);
        double after=a;
        for(const auto& w:windows){
            if(w.d<a || w.d>b)continue;
            double u=w.d-w.w*.5-.091,v=w.d+w.w*.5+.091;
            if(u-after>.45)blank(after,u);
            else{
                panel(after,u,deck,center-border);
                wall(Body,after,u,center-border,center+border);
                wall(lining(),after,u,center-border,center+border,liner);
                panel(after,u,center+border);
            }
            panel(u,v,deck,center-border);
            panel(u,v,center+border);
            for(bool in:{false,true})
                glass::window(m,-w.d,k*(in?liner:skin),w.w,center,p.premium()?.908:.867,v-u,
                    in?lining():Body,border,.115,in,in);
            m.box(p.cafe()?Linen:CherryWood,{-w.d,k*1.516,center-.498},{w.w+.118,.126,.037});
            after=v;
        }
        blank(after,b);
    }
    // Stripes feather the ends of the dark ribbon along the window sill.
    void pinstripes(double d,int sign)const{
        double z=belt+(p.premium()?.12:0.);
        for(int j=0;j<10;j++){
            const double a=d+sign*j*.116,r=.053-.0047*j;
            wall(Body,a-r,a+r,z-border,z+border,skin+.003);
        }
    }
    void lettering(double d,bool large=false)const{
        double size=large?.178:.092;
        V c{-d,k*(skin+.014),2.492},n{0.,double(k),0.},r{-double(k),0.,0.};
        numberPlate(m,c,n,r,"SAPHIR",size,Stripe,Body,false);
        numberPlate(m,c-V{0.,0.,size*1.45},n,r,"ODORIKO",size*.576,Stripe,Body,false);
        c=c+V{0.,0.,size*1.364};
        for(int j=0;j<6;j++){
            auto pt=[&](int i){return c+V{size*.493*std::sin(i*pi/3.),0,size*.567*std::cos(i*pi/3.)};};
            m.tube(Stripe,pt(j),pt(j+1),.0053,5);
        }
    }

    // The second band of tinted glass is curved, with light entering
    // from directly above the racks. Each side matches its own bays.
    V angle(double d,double t,double recess=0.)const{
        return {-d,k*(.884+(.766-recess)*std::cos(t)),eaves+(.63-recess)*std::sin(t)};
    }
    void curve(Surface mat,double a,double b,double t,double u,double recess=0.)const{
        if(b<=a)return;
        auto n=[&](double v){return V{0.,k*.63*std::cos(v),.766*std::sin(v)}.unit();};
        auto p1=angle(a,t,recess),p2=angle(b,t,recess),p3=angle(b,u,recess),p4=angle(a,u,recess);
        if((k>0)==(recess<.054))m.smooth(mat,p1,p2,p3,p4,n(t),n(t),n(u),n(u));
        else m.smooth(mat,p2,p1,p4,p3,n(t),n(t),n(u),n(u));
    }
    void roof(const std::vector<Pane>& panes)const{
        const double a=start(),b=length,lo=.374,hi=1.147;
        for(int i=0;i<4;i++){
            curve(i>=2?Body:Stripe,a,b,i*lo/4,(i+1)*lo/4);
            curve(p.premium()?Body:Linen,a,b,i*lo/4,(i+1)*lo/4,.083);
            curve(i?Alloy:Body,a,b,std::lerp(hi,pi*.5,i/4.),std::lerp(hi,pi*.5,(i+1)/4.));
            curve(p.premium()?CherryWood:Linen,a,b,std::lerp(hi,pi*.5,i/4.),std::lerp(hi,pi*.5,(i+1)/4.),.083);
        }
        auto edge=[&](double u,double v,double t){
            m.quad(Seal,angle(u,t),angle(v,t),angle(v,t,.084),angle(u,t,.084));
        };
        edge(a,b,lo);edge(a,b,hi);
        double last=a;
        auto pier=[&](double x){
            for(int j=0;j<7;j++){
                double t=std::lerp(lo,hi,j/7.),u=std::lerp(lo,hi,(j+1)/7.);
                curve(Body,last,x,t,u);
                curve(p.premium()?Body:Linen,last,x,t,u,.083);
            }
        };
        for(auto& w:panes){
            if(w.w<1.)continue;
            double u=w.d-w.w*.5,v=w.d+w.w*.5;
            pier(u);
            for(int j=0;j<7;j++){
                double t=std::lerp(lo,hi,j/7.),z=std::lerp(lo,hi,(j+1)/7.);
                curve(Glazing,u,v,t,z,.028);
                for(double d:{u,v})m.quad(Seal,angle(d,t),angle(d,z),angle(d,z,.084),angle(d,t,.084));
            }
            last=v;
        }
        pier(b);
    }
    void build(Doors* leaves)const{
        auto windows=openings();
        field(start(),gate-.5*gateWidth,windows);
        field(gate+.5*gateWidth,length,windows);
        door(leaves);
        if(p.rows){
            if(!p.cab())pinstripes(p.start()-.16,-1);
            pinstripes(p.stop()+.16,1);
        }
        if(p.cab())lettering(4.003);
        if(p.cafe() && !ocean())lettering(5.338,true);
        if(p.car==4 && ocean())lettering(1.807,true);
        if(p.rooms() || p.cafe())for(int i=0;i<5;i++)
            wall(Paint,windows.front().d-.952,windows.back().d+.952,1.816+.039*i,1.83+.039*i,skin+.004);
        roof(windows);
    }
};

// The large cooling unit and intake grilles sit below the floor.
// Leave a flat roof to either side of the pantograph wells.
void underframe(Model& m,Plan p){
    const double x=p.cab()?-10.935:-10.;
    m.box(Iron,{x,0,.852},{9.374,2.402,.344});
    for(int k:{-1,1}){
        V c{x+.46,k*1.124,.689};
        m.box(Alloy,c,{3.358,.672,.628});
        m.box(Silver,c+V{-.119,.338*k,.013},{2.177,.014,.542});
        m.box(Iron,c+V{-.118,k*.361,.094},{1.149,.047,.026});
        for(int n:{-1,1}){
            V f=c+V{n*1.316,.353*k,.046};
            m.tube(Seal,f,f+V{0,.017*k,0},.221,15);
            m.tube(Alloy,f+V{0,.017*k,0},f+V{0,.038*k,0},.057,9);
            for(int i=0;i<8;i++){
                auto blade=[&](double a,double r){return f+V{std::sin(a)*r,k*.021,std::cos(a)*r};};
                double a=i*pi*.25;
                m.quad(Zinc,blade(a,.054),blade(a+.249,.054),blade(a+.498,.217),blade(a+.117,.217));
            }
            for(int i=-3;i<=3;i++){
                double d=i*.051;
                m.box(Alloy,f+V{0.,k*.037,d},{2*std::sqrt(.049-d*d),.014,.013});
            }
            int bins=n<0?4:3;
            for(int j=0;j<bins;j++){
                V b=c+V{n*(2.074+j*.755),-.096*k,-.006};
                if(!p.motor() && j==2){
                    for(int z:{-1,1}){
                        V tank=b+V{0,0,z*.133};
                        m.tube(Iron,tank-V{.358,0,0},tank+V{.358,0,0},.126,13);
                        m.tube(Zinc,tank-V{.211,0,0},tank-V{.161,0,0},.138,12);
                    }
                    continue;
                }
                m.box(Iron,b,{.712,.576,.615});
                V cover=b+V{0,.291*k,0};
                m.box(Alloy,cover,{.666,.029,.571});
                if((j+p.car)%2){
                    for(int i=-4;i<=4;i++)
                        m.box(Seal,cover+V{-.043,k*.024,i*.056},{.478,.016,.037});
                }else{
                    m.box(Iron,cover+V{0,k*.026,.092},{.604,.027,.329});
                    m.box(Silver,cover+V{-.143,k*.048,.189},{.144,.013,.061});
                    m.box(Seal,cover+V{0,k*.024,-.182},{.067,.016,.102});
                }
            }
        }
    }
}
}

void body(Model& m,const Spec& s,int car,Doors* doors,Seating* seats,bool separate){
    const Plan p=plan(car);
    const double end=s.length(car),start=p.cab()?seam:0.;
    const double d=-entryCenter(s,roleOf(s,car),0,car);
    for(int k:{-1,1}){
        const Side side{m,p,k,end,p.rear()?end-d:d};
        side.build(side.ocean()?doors:nullptr);
        side.wall(Paint,start,end,.856,deck);
        side.wall(Body,start,end,.846,.888,skin+.003);
        side.wall(Silver,start,end,.903,.916,skin+.003);
    }
    m.box(Iron,{-(end+start)*.5,0,.952},{end-start,3.256,.177});
    gangwayEnd(m,s,top,false,roleOf(s,car),Paint);
    underframe(m,p);
    interior(m,p,seats,separate);
}

void roof(Model& m,Plan p){
    const double start=p.cab()?seam:0.,end=p.cab()?20.935:20.;
    const bool raised=p.car==2 || p.car==4 || p.car==6;
    const double a=p.car==4?3.926:start,b=raised?16.074:end;
    m.box(Alloy,{-.5*(a+b),0,top-.023},{b-a-.022,1.772,.046});
    for(int k:{-1,1}){
        m.box(Zinc,{-.5*(a+b),k*.819,top-.003},{b-a-.034,.077,.061});
        for(int j=0;j<3;j++){
            const double t=std::lerp(a,b,.124+.367*j);
            m.box(Iron,{-t,.719*k,top+.014},{.435,.068,.038});
            m.box(Silver,{-t,.719*k,top+.036},{.275,.042,.016});
        }
        for(double d=a+.416;d<b;d+=1.276)
            m.box(Iron,{-d,.413*k,top+.002},{.012,.801,.006});
    }
    if(raised)for(int t:{-1,1}){
        if(t==-1 && p.car!=4)continue;
        const double x=-10.-8.037*t;
        m.box(Body,{x,0,3.571},{3.894,1.778,.058});
        m.box(Alloy,{x+t*1.927,0,3.713},{.063,1.764,.265});
        m.box(Alloy,{x-t*1.927,0,3.713},{.063,1.764,.265});
        for(int k:{-1,1}){
            m.box(Alloy,{x,.846*k,3.715},{3.894,.098,.267});
            m.tube(Seal,{x+1.711,.754*k,3.644},{x-1.711,.754*k,3.644},.034,9);
            V base{x+t*1.616,.473*k,3.603};
            m.box(Zinc,base+V{0,0,.129},{.276,.217,.256});
            m.box(Alloy,base+V{0,0,.273},{.294,.237,.034});
        }
    }
    if(p.cab()){
        for(double d:{-4.334,-7.419}){
            m.box(Seal,{d,0,top+.008},{.512,.352,.022});
            m.box(Alloy,{d,0,top+.088},{.148,.143,.137});
            m.box(Zinc,{d,0,top+.173},{.344,.094,.052});
        }
    }
}
}
