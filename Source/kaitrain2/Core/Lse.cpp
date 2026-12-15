#include "Lse.h"
#include "CarGlass.h"
#include "NumberPlate.h"

namespace rail::lse {
namespace {
constexpr double heel=.917;
double flare(double z){
    return z<1.529?1.65-.077*std::pow((1.529-z)/.612,2):1.65-std::max(0.,z-2.755)*.054;
}
struct Sheet {
    Model& m;
    int side;
    double y(double lift=0.)const{return side*(1.65+lift);}
    void metal(Surface mat,double a,double b,double z,double top,double lift=0.)const{
        if(b<=a || top<=z)return;
        auto p=[&](double x,double v){return V{-x,side*(flare(v)+lift),v};};
        m.quad(mat,p(a,z),p(b,z),p(b,top),p(a,top));
    }
    void band(double a,double b,double z,double top,double lift=0.)const{
        auto paint=[&](Surface mat,double h,double t){
            metal(mat,a,b,std::max(h,z),std::min(t,top),lift);
        };
        paint(Paint,.917,1.023);
        paint(Body,1.023,1.134);
        paint(Stripe,1.134,1.158);
        paint(Body,1.158,1.247);
        paint(Stripe,1.247,1.271);
        paint(Body,1.271,1.347);
        paint(Paint,1.347,1.579);
        paint(Stripe,1.579,1.761);
        paint(Body,1.761,2.79);
        paint(Paint,2.79,2.916);
        paint(Body,2.916,shoulder);
    }
};
struct Panel:Sheet {
    Saloon p;
    double d;
    double leaf;
    void blank(double a,double b)const{
        if(b<=a)return;
        band(a,b,heel,shoulder);
        metal(Oak,a,b,p.floor(),shoulder,-.107);
    }
    void pane(double center,double w)const{
        const double span=w+.124,z=2.311,h=.804;
        const double a=center-span*.5,b=a+span;
        band(a,b,heel,z-.47);
        band(a,b,z+.47,shoulder);
        metal(Oak,a,b,p.floor(),z-.47,-.107);
        metal(Oak,a,b,z+.47,shoulder,-.107);
        glass::window(m,-center,y(),w,z,h,span,Body,.47,.159);
        glass::window(m,-center,y(-.107),w+.006,z,h,span,Linen,.47,.159,true,true);
        m.box(CherryWood,{-center,y(-.142),1.838},{span+.032,.23,.052});
        m.box(Silver,{-center,y(-.244),1.821},{span,.019,.017});
        m.box(Seal,{-center,y(-.076),2.785},{span,.059,.026});
        // Tie a pleated curtain at the rear edge of each window.
        const auto x=b-.074;
        for(int j=0;j<5;j++)
            m.box(j%2?CabMist:Linen,{-x+j*.021,y(-.162+.013*(j%2)),2.374},{.027,.026,.962});
        m.box(Oak,{-x+.039,y(-.184),2.31},{.119,.014,.049});
    }
    void crew(double length)const{
        const double x=length-.584;
        Sheet gate{m,side};
        gate.band(x-.25,x+.25,heel,2.031,-.014);
        gate.band(x-.25,x+.25,2.91,shoulder,-.014);
        glass::window(m,-x,y(-.014),.33,2.47,.718,.5,Body,.439,.148);
        glass::window(m,-x,y(-.107),.33,2.47,.718,.5,Oak,.439,.148,true,true);
        metal(Oak,x-.25,x+.25,p.floor(),2.031,-.107);
        for(int j:{-1,1}){
            auto v=-x+j*.25;
            m.box(Seal,{v,y(-.044),2.07},{.018,.076,1.87});
            m.tube(Silver,{v,y(.013),1.384},{v,y(.013),2.722},.014,7);
        }
        m.box(CabSlate,{-x,y(-.023),2.86},{.424,.035,.13});
        m.box(Seal,{-x-.111,y(.006),1.883},{.173,.017,.126});
        m.tube(Alloy,{-x-.154,y(.022),1.893},{-x-.051,y(.022),1.893},.016,9);
        blank(x+.25,length);
    }
    void gate(FoldingDoors* moving)const{
        const double sign=!p.end() && p.car>=5?-1.:1.;
        const double floor=p.floor();
        band(d-leaf,d+leaf,heel,floor);
        band(d-leaf,d+leaf,2.991,shoulder);
        for(int i=0;i<2;i++){
            auto& part=moving?(*moving)[i]:m;
            const double x=d+(i?.5:-.5)*sign*leaf;
            const Sheet skin{part,side};
            const double a=x-.5*leaf+.007,b=x+.5*leaf-.007;
            skin.band(a,b,floor+.015,1.829,-.023);
            skin.band(a,b,2.784,2.977,-.023);
            skin.metal(Oak,a,b,floor+.014,1.829,-.089);
            skin.metal(Oak,a,b,2.784,2.978,-.089);
            for(int k:{-1,1}){
                double y0=y(k<0?-.023:-.089);
                glass::window(part,-x,y0,leaf-.132,2.3065,.831,b-a,k<0?Body:Oak,.4775,.241,k>0,k>0);
            }
            for(double z:{floor+.198,2.079,2.778}){
                V hinge{-d+sign*(i?0.:leaf),side*(1.65-.057),z};
                part.tube(Iron,hinge-V{0,0,.039},hinge+V{0,0,.039},.019,8);
            }
            for(double u:{a,b})part.box(Seal,{-u,y(-.061),.5*(2.991+floor)},{.016,.077,2.991-floor});
            part.box(Alloy,{-x,y(-.093),floor+.112},{b-a-.037,.019,.159});
        }
        for(int k:{-1,1}){
            const double x=-d+k*leaf;
            m.box(Seal,{x,y(-.073),.5*(2.991+floor)},{.027,.139,2.991-floor});
            m.box(Silver,{x,y(.001),2.224},{.011,.014,1.271});
        }
        m.box(Seal,{-d,y(-.075),2.979},{2*leaf,.116,.029});
        m.box(Alloy,{-d,y(-.093),floor-.01},{2*leaf,.212,.034});
        m.box(Yellow,{-d,y(-.164),floor+.01},{2*leaf-.037,.031,.009});
        m.box(Iron,{-d+sign*(leaf+.084),y(.012),2.689},{.069,.031,.098});
        m.box(Carmine,{-d+sign*(leaf+.084),y(.025),2.703},{.043,.021,.033});
    }

    void sidewall(double length,FoldingDoors* moving)const{
        const bool early=p.end() || p.car<5;
        const double stop=p.end()?length-.834:length;
        if(early)blank(p.end()?seam:0.,d-leaf);
        double pos=early?d+leaf:0.;
        for(int r=0;r<p.rows;){
            const bool half=(p.halfFirst() && !r) || r==p.rows-1;
            const double center=p.at(r)+(half?0.:pitch*.5);
            const double w=half?.765:1.6;
            blank(pos,center-w*.5-.062);
            pane(center,w);
            pos=center+w*.5+.062;
            r+=half?1:2;
        }
        blank(pos,early?stop:d-leaf);
        if(!early)blank(d+leaf,length);
        if(p.end())crew(length);
        gate(moving);
        if(p.wash()){
            const double x=p.car==3?-2.359:2.359-length;
            m.box(Seal,{x,y(.007),2.529},{.457,.014,.175});
            m.box(Alloy,{x,y(.016),2.527},{.416,.012,.151});
            for(int j=0;j<5;j++)m.box(Iron,{x,y(.025),2.472+j*.027},{.392,.011,.012});
        }
        const V out{0,double(side),0},right{-double(side),0,0};
        numberPlate(m,{-.5*length,y(0),1.202},out,right,std::to_string(numbers[p.car]),.091,Iron,Body,false);
        numberPlate(m,{-d-signum()*(leaf+.123),y(.011),2.702},out,right,std::to_string(p.car+1),.082,Iron,Body,false);
        auto a=d+signum()*(leaf+.458);
        numberPlate(m,{-a,y(.012),1.461},out,right,"LSE",.101,Stripe,Paint,false);
    }
    double signum()const{return !p.end() && p.car>=5?-1.:1.;}
};

V canopy(double a,double x){
    const double c=std::cos(a),u=std::sin(a);
    const double z=shoulder+(arch-shoulder)*std::pow(std::max(0.,c),.727);
    return {-x,flare(shoulder)*u,z};
}
void crown(Model& m,double length,double first){
    const double a=first?seam+1.619:0.,b=length;
    auto point=[](double x,int n){return canopy(n*pi/32.,x);};
    auto normal=[&](double x,int n){
        V across=point(x,std::min(n+1,16))-point(x,std::max(n-1,-16));
        return V{0,-across.z,across.y}.unit();
    };
    for(int i=-16;i<16;i++)
        m.smooth(Body,point(a,i),point(a,i+1),point(b,i+1),point(b,i),
                      normal(a,i),normal(a,i+1),normal(b,i+1),normal(b,i));
}
void joint(Model& m,const Saloon& p,double length,bool front){
    const double x=front?0.:-length,sign=front?1.:-1.;
    const double f=p.floor();
    auto at=[&](double s,double y,double z){return V{x+sign*s,y,z};};
    for(int k:{-1,1}){
        m.box(Body,at(-.018,k*1.155,1.993),{.049,.951,2.157});
        m.box(Oak,at(-.058,k*1.108,2.096),{.052,.924,1.909});
        m.box(Seal,at(-.037,k*.681,2.053),{.093,.096,1.94});
        m.beam(Alloy,at(-.071,k*.669,1.729),at(-.071,k*.473,f),.063,.051);
        m.quad(Oak,at(-.078,k*.665,1.683),at(-.078,k*.665,f),at(-.078,k*.441,f),at(-.078,k*.625,1.683));
        m.box(Seal,at(.028,k*1.549,2.164),{.106,.113,.221});
    }
    for(int n=-12;n<12;n++){
        V a=canopy(n*pi/24.,length),b=canopy((n+1)*pi/24.,length);
        m.quad(Body,at(0,a.y,2.982),at(0,b.y,2.982),at(0,b.y,b.z),at(0,a.y,a.z));
    }
    // Nested folds on each side of the turntable permit the small
    // overlap between the outer cuff and the moving inside sleeve.
    const bool outer=p.car==10 || front;
    for(int j=0;j<5;j++){
        const double d=j*.049;
        auto rim=[&](int i,int n){
            const double bump=(outer?.118:0.)+(i%2?.033:0.);
            const double w=1.21+bump;
            const V ends[]={{0,-w,f},{0,-w,2.897},{0,-w+.288,3.236+bump},
                            {0,w-.288,3.236+bump},{0,w,2.897},{0,w,f}};
            return at(i*.049,ends[n].y,ends[n].z);
        };
        for(int k=0;k<5;k++)
            m.quad(j%2?Rubber:Iron,rim(j,k),rim(j+1,k),rim(j+1,k+1),rim(j,k+1));
        if(j<4)for(int k:{-1,1})m.box(Alloy,at(d+.029,k*1.542,1.201),{.057,.044,.062});
    }
    m.box(Silver,at(.096,0,f-.027),{.236,1.343,.052});
}
void underframe(Model& m,const Saloon& p,double length,double start){
    const double h=p.floor();
    m.box(Carpet,{-.5*(start+length),0,h-.066},{length-start,3.162,.132});
    m.box(Iron,{-.5*(length+start),0,.953},{length-start,3.155,.068});
    const double front=p.end()?5.763:1.826;
    const double a=front+.195,b=length-2.012;
    for(int k:{-1,1}){
        m.box(Iron,{-.5*(a+b),k*1.263,.852},{b-a+.231,.094,.096});
        const bool resistors=(p.end() || p.car==4 || p.car==6) && k==(p.car==6?-1:1);
        if(resistors){
            const int count=p.end()?10:9;
            const double pitch=(b-a-1.459)/count;
            for(int j=0;j<count;j++){
                const double x=-a-pitch*(.5+j);
                m.box(Iron,{x,k*.846,.543},{pitch-.034,1.004,.449});
                for(int t=0;t<6;t++)
                    m.box(Alloy,{x,k*1.358,.377+t*.066},{pitch-.158,.02,.032});
            }
            m.box(Iron,{-b+.641,k*.793,.526},{1.186,.961,.466});
        }else{
            for(int n=0;n<3;n++){
                const double x=-std::lerp(a,b,(n+.5)/3.);
                if(n==1){
                    for(int j:{-1,1}){
                        const auto v=V{x,k*.951,.546+j*.121};
                        m.tube(Iron,v-V{.928,0,0},v+V{.928,0,0},.115,12);
                        for(double d:{-.623,.623})m.tube(Alloy,v+V{d,0,0},v+V{d+.027,0,0},.12,12);
                    }
                }else{
                    m.box(Iron,{x,k*.874,.551},{2.103,.826,.471});
                    for(int j:{-1,1}){
                        const V v{x+j*.5,k*1.306,.554};
                        m.box(Alloy,v,{.922,.034,.38});
                        m.box(Iron,v+V{0,k*.027,.016},{.826,.036,.318});
                        m.box(Body,v+V{.264,k*.054,.046},{.114,.012,.041});
                    }
                }
            }
        }
    }
}
}

void body(Model& m,const Spec& s,int car,FoldingDoors* leaves,Seating* places,bool separate){
    const auto p=plan(car);
    const double length=s.length(car),first=p.end()?seam:0.;
    crown(m,length,first);
    underframe(m,p,length,p.end()?2.603:0.);
    for(int k:{-1,1}){
        const Panel skin{{m,k},p,p.gate(),p.wide()?.484:.35};
        skin.sidewall(length,k==(car==10?-1:1)?leaves:nullptr);
    }
    if(!p.end())joint(m,p,length,true);
    joint(m,p,length,false);
    interior(m,places,p,separate);
}

void roof(Model& m,int car){
    const auto p=plan(car);
    const double z=3.612;
    const bool boom=collector(car);
    const double first=p.end()?7.031:boom && car<5?3.066:.327;
    const double last=p.end()?15.704:boom && car>=5?9.034:11.779;
    const double center=-.5*(first+last);
    m.box(Body,{center,0,z-.076},{last-first,1.811,.341});
    const int n=p.end()?6:8;
    const double width=(last-first)/n;
    for(int i=0;i<n;i++){
        const double x=-first-(i+.5)*width;
        m.box(Body,{x,0,z+.084},{width-.016,1.786,.283});
        m.box(Alloy,{x+.5*width,0,z+.213},{.017,1.808,.031});
        if(i%2==0){
            for(int k:{-1,1}){
                m.box(Seal,{x,k*.92,z+.02},{width*.648,.044,.156});
                for(int j=0;j<4;j++)m.box(Iron,{x,k*.951,z-.034+j*.037},{width*.615,.03,.018});
            }
        }else{
            const double r=std::min(.407,.39*width);
            m.tube(Iron,{x,0,z+.217},{x,0,z+.24},r,26);
            for(int k:{-1,1})m.box(Alloy,{x,k*.509,z+.219},{width*.802,.126,.021});
            for(int j=-6;j<=6;j++){
                const double v=r*j/7.;
                m.box(Alloy,{x+v,0,z+.25},{.019,2*std::sqrt(r*r-v*v),.018});
            }
        }
    }
    if(p.end()){
        m.box(Body,{-6.543,0,3.756},{.384,.314,.176});
        m.beam(Alloy,{-6.461,0,3.723},{-6.701,0,3.967},.099,.11);
        m.box(Body,{-6.796,0,3.966},{.309,.107,.087});
    }
    if(boom){
        double x=car<5?-1.645:-10.455;
        for(double k:{-.58,.58})m.box(Iron,{x,k,3.457},{1.87,.158,.084});
    }
}
}
