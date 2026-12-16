#include "Geometry.h"
#include "Corridor.h"
#include <algorithm>

namespace rail {
namespace {
struct Image {int x,y,w,h;};
constexpr Image number{0,400,256,256},exitPanel{256,400,512,256},alarm{768,400,256,256},
    drinks{1024,0,512,896},boarding{1024,896,512,128};
void graphic(Model& m,V centre,V right,V up,Image image){
    m.decal(Fixtures,centre-right+up,centre-right-up,centre+right-up,centre+right+up,
        (image.x+2)/1536.,(image.y+2)/1024.,(image.x+image.w-2)/1536.,(image.y+image.h-2)/1024.);
}
void streetFurniture(Model& m,const Frame& f,int bay,bool city){
    auto p=[&](double x,double y,double z){return f.point({x,y,z});};
    auto box=[&](Surface s,double x,double y,double z,double l,double w,double h){
        m.beam(s,p(x-l/2,y,z),p(x+l/2,y,z),w,h);
    };
    // Louvered equipment pedestal, accessible power panel and illuminated cabinet.
    if(bay%4==1){
        for(int i=0;i<(city?2:1);++i){
            double x=1.73+1.15*i;
            box(Shadow,x,5.84,1.369,.979,.656,.155);
            box(i?Blue:Linen,x,5.84,2.395,1.096,.739,1.92);
            box(Alloy,x,5.47,2.395,1.09,.013,1.906);
            graphic(m,p(x,5.46,2.408),f.forward*.512,f.up*.897,drinks);
            box(Light,x,5.44,3.318,1.03,.03,.012);
            for(int k=0;k<7;++k)box(Iron,x,5.427,1.463+.007*k,.979,.008,.003);
        }
        box(Alloy,4.039,5.82,1.817,.851,.585,1.06);
        box(Iron,4.039,5.82,2.373,.849,.59,.06);
        for(double x:{3.886,4.218})m.tube(Rubber,p(x,5.518,2.149),p(x,5.491,2.149),.095,16);
    }else{
        // A backrest follows the tilt of the painted supports.
        for(int i=0;i<5;i++)box(Oak,3.42,5.419+i*.104,1.719,3.37,.096,.056);
        for(int i=0;i<4;i++)box(Oak,3.42,5.883+i*.026,1.858+.103*i,3.38,.055,.091);
        for(double x:{1.98,3.42,4.87}){
            box(Iron,x,5.673,1.51,.116,.451,.43);
            box(Zinc,x,5.673,1.298,.217,.49,.031);
            m.beam(Zinc,p(x,5.794,1.61),p(x,6.012,2.25),.053,.055);
            m.tube(Alloy,p(x,5.459,1.738),p(x,5.459,1.952),.021,8);
            m.tube(Alloy,p(x,5.459,1.952),p(x,5.971,1.952),.021,8);
        }
        for(int i=0;i<2;++i){
            double x=2.661+i*1.532;
            box(Iron,x,6.223,3.017,1.493,.1,1.131);
            graphic(m,p(x,6.161,3.017),f.forward*.717,f.up*.515,{512*i,656,512,368});
            for(double dx:{-.592,.592})box(Zinc,x+dx,6.23,2.141,.058,.057,.821);
        }
    }
}
// A solid box behind the printed face competes for the same depth
// samples from the driver's seat, even with a 3 mm gap. Close the
// housing with the two prints themselves and a narrow rim around each.
void signCase(Model& m,const Frame& f,V centre,double depth,double w,double h,double trimW,double trimH){
    auto corners=[&](double width,double height){
        V r=f.left*width,u=f.up*height;
        return std::array<V,4>{centre-r+u,centre-r-u,centre+r-u,centre+r+u};
    };
    const auto inner=corners(w,h),outer=corners(w+trimW,h+trimH);
    const V d=f.forward*depth;
    for(int i=0;i<4;i++){
        const int j=(i+1)%4;
        m.quad(Console,outer[i]+d,outer[i]-d,outer[j]-d,outer[j]+d);
        m.quad(Console,outer[i]+d,outer[j]+d,inner[j]+d,inner[i]+d);
        m.quad(Console,outer[j]-d,outer[i]-d,inner[i]-d,inner[j]-d);
    }
}
void hangingBoard(Model& m,const Frame& frame,Surface sign,int bay,bool shortLine){
    const bool timetable=bay%4==0;
    double radius=timetable?1.454:1.125;
    double half=timetable?.301:.319;
    auto p=[&](double x,double y,double z){return frame.point({x,y,z});};
    for(double y:{-1.,1.})m.beam(Iron,p(2,3.90+y*(radius-.12),5.322),p(2,3.90+y*(radius-.12),4.766),.047,.047);
    if(shortLine)signCase(m,frame,p(2,3.90,4.485),.079,radius,half,.05,.037);
    else m.beam(Console,p(2,3.85-radius,4.485),p(2,3.95+radius,4.485),.152,half*2+.074);
    for(int face:{-1,1}){
        auto centre=p(2+face*.079,3.90,4.485);
        V right=frame.left*(radius*face),up=frame.up*half;
        if(timetable)graphic(m,centre,right,up,{0,sign==Midori?0:200,1024,200});
        else m.decal(sign,centre-right+up,centre-right-up,centre+right-up,centre+right+up,0.,0.,1.,1.);
    }
}

// Arched terminal trusses over the electrified roadbed. The service
// canopy below the vault leaves openings for direct light.
void vault(Model& m,const Frame& f,bool twin,int bay){
    double left=twin?19.9:9.8,right=-7.52;
    auto arch=[&](double i,double dx=0.,double dh=0.){
        return f.point({dx,std::lerp(left,right,i/20.),8.58+3.68*std::sin(i*pi/20.)+dh});
    };
    for(double y:{left,right}){
        m.beam(Concrete,f.point({0,y,-.8}),f.point({0,y,2.99}),.65,.712);
        for(double edge:{-.165,.165})m.beam(Zinc,f.point({edge,y,2.97}),f.point({edge,y,8.66}),.071,.494);
        m.beam(Iron,f.point({0,y,2.97}),f.point({0,y,8.66}),.307,.096);
    }
    for(int i=0;i<20;i++){
        for(double dz:{0.,.74})m.beam(Zinc,arch(i,0,dz),arch(i+1,0,dz),.13,.19);
        m.beam(Alloy,arch(i,0,i%2?.74:0.),arch(i+1,0,i%2?0.:.74),.075,.075);
        m.beam(Iron,arch(i,0,.791),arch(i,8,.791),.132,.123);
        if((i+1)%4 || bay==0)
            m.quad(i%4==1?Linen:Zinc,arch(i,0,.829),arch(i+1,0,.829),arch(i+1,8,.829),arch(i,8,.829));
        else m.quad(Glazing,arch(i,0,.829),arch(i+1,0,.829),arch(i+1,8,.829),arch(i,8,.829));
        if(i%5==1)m.beam(Light,arch(i,.68,-.135),arch(i,7.21,-.135),.09,.055);
    }
}
void stoppingMark(Model& m,const Frame& f){
    // Cantilever from the fence to leave the entire walking route clear.
    // The diamond and square face the approaching driver from the left.
    auto p=[&](double x,double y,double z){return f.point({x,y,z});};
    m.tube(Zinc,p(0,6.36,1.31),p(0,6.36,3.76),.069,12);
    for(double z:{1.61,2.38,3.69})m.tube(Iron,p(0,6.36,z),p(0,6.36,z+.091),.083,12);
    auto bend=[&](int n){const double a=pi*n/20.;return p(0,6.05+.31*std::cos(a),3.76+.31*std::sin(a));};
    for(int i=0;i<10;i++)m.tube(Zinc,bend(i),bend(i+1),.064,10);
    m.tube(Zinc,bend(10),p(0,2.04,4.07),.064,12);
    m.tube(Alloy,p(0,6.34,3.38),p(0,4.92,4.07),.044,10);
    for(int j=0;j<2;j++){
        const double y=2.04+.67*j;
        const V c=p(-.113,y,4.07);
        auto plate=[&](Surface material,double size,double x){
            auto corner=[&](int n){
                const double t=(n*.5+.25*j)*pi;
                return c+f.forward*x+(f.left*std::sin(t)+f.up*std::cos(t))*size;
            };
            m.quad(material,corner(0),corner(1),corner(2),corner(3));
        };
        m.beam(Iron,p(-.068,y,3.831),p(-.068,y,4.298),.079,.14);
        plate(Iron,j?.39:.411,0);
        plate(j?Linen:Yellow,j?.357:.389,-.005);
        for(int k=0;k<36;k++){
            auto ring=[&](int i,double r){
                const double theta=i*pi/18;
                return c+f.forward*(-.009)+(f.left*std::cos(theta)+f.up*std::sin(theta))*r;
            };
            m.quad(Seal,ring(k,.136),ring(k,.211),ring(k+1,.211),ring(k+1,.136));
        }
        for(int side:{-1,1})
            m.tube(Alloy,p(-.125,y,4.07+.229*side),p(-.109,y,4.07+.229*side),.011,6);
    }
    m.beam(Yellow,p(0,1.847,1.299),p(0,2.274,1.299),.168,.011);
}
}
static void platformRange(Model& m,double end,double offset,Surface sign,const Corridor* path,
                          int first,int last){
    auto line=[&](double d){
        Frame f=track(d,path);
        if(path)f.origin=f.point({0,offset,0});
        else f.origin.y+=offset;
        return f;
    };
    int density=path?(sign==Hinode?path->arrival:path->departure):0;
    const bool city=density>=2;
    const bool shortLine=path&&!path->course.empty();
    const auto hall=shortLine?path->halls[sign==Hinode]:Hall::Standard;
    const bool shelter=hall==Hall::Shelter;
    if(shortLine&&first==-path->platformReach)platformEnd(m,line(end+first),-1);
    if(shortLine&&last==12)platformEnd(m,line(end+12),1);
    // Extra cars stop on the open-air part beyond the station hall.
    for(int n=first;n<last;n+=2){
        Frame a=line(end+n),b=line(end+n+2);
        auto beam=[&](Surface mat,double y,double z,double w,double h){
            m.beam(mat,a.point({0,y,z}),b.point({0,y,z}),w,h);
        };
        beam(Concrete,4.235,.07,4.60,2.07);
        // At an exposed end the dark joint shares its end face with
        // both concrete beams. Fill just the 6 mm gap from 1.105 to
        // 1.111 m so the two materials cannot flash through each other.
        if(shortLine&&(n==-path->platformReach||n+2==12))
            beam(Shadow,2.031,1.108,.18,.006);
        else beam(Shadow,2.031,1.092,.18,.139);
        beam(Concrete,4.165,1.176,4.73,.13);
        beam(Paving,4.165,1.25,4.73,.04);
        beam(Yellow,2.46,1.283,.356,.026);
        for(int i=0;i<4;i++)beam(Yellow,2.338+.081*i,1.302,.042,.011);
        beam(Alloy,1.81,1.19,.06,.11);
        beam(Linen,2.99,1.28,.09,.02);
        beam(Tile,2.006,1.283,.329,.024);
        for(double y:{1.849,1.897,2.153})beam(Iron,y,1.292,.011,.014);
        for(double z:{1.6,2.,2.4})beam(Iron,6.38,z,.05,.05);
        m.beam(Alloy,a.point({0,6.38,1.26}),a.point({0,6.38,2.44}),.065,.065);
        if(n< -110 && n%16==0){
            m.beam(Zinc,a.point({0,6.12,1.26}),a.point({0,6.12,5.16}),.134,.134);
            m.beam(Iron,a.point({0,6.12,5.16}),a.point({0,3.55,5.16}),.148,.096);
            m.beam(Light,a.point({0,4.82,5.08}),a.point({0,3.55,5.08}),.175,.066);
        }
        const int bay=(n+104)/8;
        if(n>=-104 && n<8 && n%8==0){
            if(hall!=Hall::Standard && !shelter)hallBay(m,a,hall,bay);
            else if(density>=3)vault(m,a,path->tracks==2,bay);
        }
        if(n<(shelter?-40:city?-104:-80) || n>=(city?8:-8))continue;
        beam(shelter?Snow:Zinc,4.09,5.68,5.132,.141);
        beam(shelter?Timber:sign==Hinode?Rust:Blue,1.507,5.556,.14,.342);
        beam(Alloy,1.511,5.364,.174,.042);
        for(double y:{1.861,2.66,3.46,4.26,5.06,5.86,6.453}){
            beam(Alloy,y,5.54,.068,.159);
            beam(Zinc,y,5.466,.16,.023);
        }
        for(double y:{2.076,4.679,6.361}){
            beam(Iron,y,5.318,.157,.12);
            beam(Light,y,5.249,.119,.035);
        }
        for(double y:{5.674,5.779,5.881})beam(Console,y,5.387,.07,.066);
        m.beam(Iron,a.point({0,5.506,5.316}),a.point({0,6.013,5.316}),.084,.056);
        if(n%8)continue;
        auto p=[&](double x,double y,double z){return a.point({x,y,z});};
        m.beam(shelter?Timber:Zinc,p(0,5.4,1.26),p(0,5.4,5.51),.318,.322);
        m.beam(Concrete,p(0,5.4,1.26),p(0,5.4,1.681),.442,.453);
        for(double z:{2.956,4.009})m.beam(Blue,p(0,5.4,z),p(0,5.4,z+.057),.351,.349);
        for(double dy:{.241,-.241})m.tube(Iron,p(0,5.4+dy,1.261),p(0,5.4+dy,5.366),.046,8);
        m.beam(Alloy,p(0,5.4,4.13),p(0,2.18,5.41),.14,.17);
        m.beam(Iron,p(0,1.51,5.42),p(0,6.46,5.42),.19,.19);
        graphic(m,p(0,5.231,3.554),a.forward*.152,a.up*.152,number);
        graphic(m,p(0,5.231,2.321),a.forward*.145,a.up*.145,alarm);
        for(double face:{-1.,1.}){
            V right=a.left*(face*.32);
            V center=p(face*.177,5.397,3.76);
            graphic(m,center,right,a.up*.32,number);
        }
        if(bay%2==0)hangingBoard(m,a,sign,bay,shortLine);
        else {
            for(double y:{-.39,.39})m.tube(Iron,p(3,3.52+y,4.648),p(3,3.52+y,5.401),.021,7);
            if(shortLine)signCase(m,a,p(3,3.52,4.466),.042,.515,.251,.062,.016);
            else m.beam(Console,p(3,2.943,4.466),p(3,4.097,4.466),.077,.534);
            for(int dir:{-1,1})graphic(m,p(3+dir*.042,3.52,4.466),a.left*(dir*.515),a.up*.251,exitPanel);
        }
        streetFurniture(m,a,bay,city);
    }
    if(last<12)return;
    Frame door=line(end+(path?path->boarding:-12.6));
    graphic(m,door.point({0,3.41,1.278}),door.forward*(-.992),door.left*(-.248),boarding);
    if(path&&end>0)stoppingMark(m,line(end-1.));
}

void buildPlatform(Model& m,double end,double offset,Surface sign,const Corridor* path){
    platformRange(m,end,offset,sign,path,path?-path->platformReach:-110,12);
}

// A long formation can occupy three cells before its stopping mark.
// Let each cell own its local portion so the far end never materialises
// hundreds of metres inside the fog. Short tickets end on a cell seam.
void buildPlatformCell(Model& m,const Corridor& path,int segment){
    for(double end:{0.,path.distance}){
        const int from=160*segment-int(std::round(end));
        const int first=std::max(-path.platformReach,from),last=std::min(12,from+160);
        if(first<last)platformRange(m,end,0.,end>0?Hinode:Midori,&path,first,last);
    }
}
}
