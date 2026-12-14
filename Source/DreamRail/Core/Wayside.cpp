#include "Corridor.h"
#include "Geometry.h"
#include <algorithm>

namespace rail {
namespace {
// Distances from the outside rail centre. Using the same cross-section
// everywhere lets two independently streamed cells share their last edge.
constexpr double rows[]={5.4,7.5,10.,12.,16.,23.,34.,49.,76.,114.,172.,260.,420.,760.};
double easing(double t){
    t=std::clamp(t,0.,1.);
    return t*t*(3.-2.*t);
}
Land land(const Survey& v,int side){return side>0?v.leftBank:v.rightBank;}
bool hasWater(Land kind){return kind==Land::Canal||kind==Land::Coast||kind==Land::Gorge||kind==Land::Ravine;}

// Turn the far shore of a bay into a shallow, uneven beach. Both sides
// of a crossing should stay open to the same expanse of water.
bool headland(const Corridor& line,int i,int side){
    const auto neighbor=line.section(i);
    return neighbor.structure!=1 && land(neighbor,side)!=Land::Coast;
}

// At either end of the two-level bridge the sea wraps behind the abutment.
// The coast fans out to meet the next level plot over one streaming cell.
double beach(const Corridor& line,int segment,double u){
    const double away=line.section(segment-1).structure==doubleDeck?u:160.-u;
    return 5.4+away*(.43+.029*away);
}

// Use vertical cuts where rail and valley diverge. On the far side of a
// curve, fan the last strips out parallel to the world Y axis to avoid
// folding terrain back over the line.
V edge(const Corridor& line,int segment,int side,double s,const Frame& f,double d){
    const Land kind=land(line.section(segment),side);
    const double pad=side>0&&line.tracks==2?12.:0.;
    const double u=s-160.*segment;
    const double width=std::min(68.,19.+d*.31);
    const double fade=(land(line.section(segment-1),side)==kind?1.:easing(u/width))*
                      (land(line.section(segment+1),side)==kind?1.:easing((160.-u)/width));
    const double x=line.chainage(s);
    const int bank=line.returning?-side:side;
    const double wave=std::sin(x*.017+bank*.7)+.36*std::cos(x*.033+d*.063)+.22*std::sin(x*.13+bank*d);
    const double k=easing((d-70.)/245.);
    const V across=f.left*(1.-k)+V{0,k,0};
    const V p=f.origin+across*(side*(d+pad));
    double z=-.94;
    if(kind==Land::Shore){
        const double shelf=beach(line,segment,u);
        z-=25.*easing((d-shelf)/19.);
        z+=easing((d-16.)/22.)*easing((shelf-d)/26.)*easing((756.-shelf)/485.)*(15.+wave*4.8);
    }else if(kind==Land::Cutting){
        z+=easing((d-7.5)/9.)*(8.+wave*1.4)+easing((d-14.)/95.)*(22.+wave*7.);
    }else if(kind==Land::Hill){
        z+=easing((d-10.)/41.)*(15.+wave*3.6)+easing((d-37.)/128.)*(31.+wave*13.);
    }else if(kind==Land::Terrace||kind==Land::Paddies){
        z-=easing((d-7.5)/8.5)*2.7+easing((d-34.)/15.)*3.6+easing((d-76.)/38.)*5.2;
        z+=easing((d-170.)/220.)*(28.+wave*9.);
    }else if(kind==Land::Canal){
        z-=easing((d-10.)/2.)*(1.-easing((d-34.)/15.))*3.8;
    }else if(kind==Land::Coast){
        z-=easing((d-7.5)/8.5)*6.6;
    }else if(kind==Land::Gorge||kind==Land::Ravine){
        z-=kind==Land::Gorge?easing((d-7.5)/15.5)*14.:easing((d-7.5)/8.5)*7.06;
        z+=fade*(easing((d-49.)/27.)*(26.+wave*6.)+easing((d-76.)/96.)*(51.+wave*13.));
    }else if(kind==Land::Elevated){
        z-=easing((d-5.4)/2.1)*9.;
    }else if(kind==Land::Grass){
        z+=easing((d-62.)/107.)*(2.+wave*1.1);
    }
    // At the mouth of a cutting taper into the next plot. At a pier
    // or quay a retaining wall, not a ramp of water, closes the edge.
    if(!hasWater(kind)&&kind!=Land::Elevated&&kind!=Land::Shore&&kind!=Land::Paddies){
        z=-.94+(z+.94)*fade;
    }
    return p+V{0,0,z};
}

Surface cover(Land kind,double d){
    switch(kind){
    case Land::Elevated:return d<7.5?Pier:Concrete;
    case Land::Yard:return Concrete;
    case Land::Cutting:return d<7.5?Gravel:d<12.?Headwall:d<16.?Bank:d<114.?Pine:Moss;
    case Land::Hill:return d<10.?Grass:d<23.?Bank:d<114.?Pine:Moss;
    case Land::Paddies:
        if(d==16.||d==23.||d==49.||d==114.)return Water;
        [[fallthrough]];
    case Land::Terrace:return d==7.5||d==10.||d==12.||d==34.||d==76.?Bank:d>=172.?Moss:Grass;
    case Land::Canal:return d==10.||d==34.?Pier:d<10.?Concrete:d<34.?Water:Grass;
    case Land::Coast:return d<10.?Concrete:d<16.?Bank:Water;
    case Land::Gorge:return d<7.5?Grass:d<23.?Bank:d<49.?Water:d<76.?Bank:d<172.?Pine:Moss;
    case Land::Ravine:return d<7.5?Grass:d<16.?Bank:d<49.?Water:d<76.?Bank:d<172.?Pine:Moss;
    default:return Grass;
    }
}

void bank(Model& m,const Corridor& line,int segment,int side,double s,const Frame& a,const Frame& b){
    const Land kind=land(line.section(segment),side);
    const double offset=line.tracks==2&&side>0?12.:0.;
    const double base=offset*side;
    auto strip=[&](Surface mat,double y,double z,double v,double h){
        m.quad(mat,a.point({0,base+side*y,z}),b.point({0,base+side*y,z}),
            b.point({0,base+side*v,h}),a.point({0,base+side*v,h}));
    };
    strip(Gravel,-offset,-.91,3.4,-.9);
    strip(Gravel,3.4,-.9,5.4,-.94);
    const auto p=[&](double d){return edge(line,segment,side,s,a,d);};
    const auto q=[&](double d){return edge(line,segment,side,s+8,b,d);};
    const double x=s-160.*segment;
    const bool from=kind==Land::Coast&&x<48.&&headland(line,segment-1,side);
    const bool to=kind==Land::Coast&&x>=112.&&headland(line,segment+1,side);
    if(kind==Land::Shore){
        // Intersect a water plane with the uneven bank. Applying the
        // water shader to sloping quads would paint it up the cliff.
        strip(Water,0,-24.,920.,-24.);
    }
    auto prev=p(rows[0]),next=q(rows[0]);
    for(size_t j=1;j<std::size(rows);++j){
        const double d=rows[j-1];
        auto u=p(rows[j]),v=q(rows[j]);
        auto surface=cover(kind,d);
        if((from||to)&&d>=7.5){
            auto sand=[&](V point,double across,double t){
                const double away=from?t:160.-t;
                const double slope=12.+easing((across-16.)/52.)*
                    (20.+7.*std::sin(across*.031)+5.*std::cos(across*.117));
                point.z+=6.6*easing((across-7.5)/8.5)-8.7*easing(away/slope);
                return point;
            };
            m.quad(Bank,sand(prev,d,x),sand(next,d,x+8.),
                sand(v,rows[j],x+8.),sand(u,rows[j],x));
        }
        if(kind==Land::Shore){
            const double shelf=beach(line,segment,s+4.-segment*160.);
            surface=d>shelf-4.?Bank:d>16.?Pine:Grass;
        }
        m.quad(surface,prev,next,v,u);
        if(hasWater(kind)||kind==Land::Elevated||kind==Land::Paddies){
            auto close=[&](int neighbor,V l,V r){
                if(land(line.section(neighbor),side)==kind)return;
                const double at=line.section(neighbor).structure==1?-8.:-.94;
                const double z=(neighbor<segment?a:b).origin.z+at;
                // quad computes its face normal at the first corner.
                // Use the open end of a wedge, skip an already closed seam.
                if(std::abs(r.z-z)>std::abs(l.z-z))std::swap(l,r);
                if(std::abs(l.z-z)<.0001)return;
                m.quad(kind==Land::Canal?Pier:Bank,l,r,{r.x,r.y,z},{l.x,l.y,z});
            };
            if(s==segment*160.)close(segment-1,prev,u);
            if(s+8==(segment+1)*160.)close(segment+1,next,v);
        }
        prev=u;
        next=v;
    }
    const double y=base+side*5.78;
    for(double z:{-.49,.12,.48})m.beam(Iron,a.point({0,y,z}),b.point({0,y,z}),.048,.044);
    m.beam(Zinc,a.point({0,y,-1.2}),a.point({0,y,.59}),.098,.093);
}
}

void buildWayside(Model& m,const Corridor& line,int segment){
    for(int j=0;j<20;j++){
        const double s=segment*160.+j*8.;
        auto a=track(s,&line),b=track(s+8.,&line);
        for(int side:{-1,1})bank(m,line,segment,side,s,a,b);
    }
}

// Low parallel plate girders keep the river in view. The sea crossing
// also carries the underslung equipment from the full-length bridge.
void buildOpenBridge(Model& m,const Corridor& line,int segment){
    const bool sea=line.section(segment).structure==doubleDeck;
    if(sea)rigging(m,line,segment);
    const double width=sea?12.4:11.7;
    const double water=sea?-24.:-8.;
    const double start=160.*segment;
    for(int i=0;i<20;++i){
        const double s=start+8.*i;
        const auto a=track(s,&line),b=track(s+8.,&line);
        auto deck=[&](Surface mat,double y,double z,double w,double h){
            m.beam(mat,a.point({0,6+y,z}),b.point({0,6+y,z}),w,h);
        };
        deck(sea?BeamShadow:Concrete,0,-1.29,width*2,.81);
        // A narrow service passage between the lines, with a covered
        // cable trough on either side. The dark joints break up the
        // uninterrupted concrete strip in the view from a low cab.
        deck(sea?Catwalk:Zinc,0,-.759,2.56,.31);
        m.beam(Iron,a.point({0,4.72,-.59}),a.point({0,7.28,-.59}),.084,.056);
        for(int side:{-1,1}){
            const double y=side*(width-.31);
            deck(sea?Enamel:Iron,y,-1.96,.35,2.43);
            deck(sea?Enamel:Zinc,y,-2.98,.76,.29);
            deck(Iron,1.42*side,-.69,.32,.49);
            deck(Alloy,1.42*side,-.435,.39,.066);
            if(sea){
                // Join the existing rigging and handrails of the long
                // Bisan crossing to the lower railway deck.
                deck(Catwalk,10.86*side,-.67,2.48,.43);
            }else{
                for(double z:{-.19,.37,.76})deck(Alloy,y,z,.078,.067);
                for(double dx:{0.,4.}){
                    auto p=track(s+dx,&line);
                    m.beam(Zinc,p.point({0,6+y,-.95}),p.point({0,6+y,.84}),.093,.094);
                }
                // The outer mast of the second line sits beyond the
                // railing. Weld a seat and knee to the plate girder.
                if(i%5==0 && side>0){
                    m.beam(Iron,a.point({0,17.,-1.14}),a.point({0,19.78,-1.14}),1.1,.44);
                    m.beam(Zinc,a.point({0,17.38,-2.83}),a.point({0,19.2,-1.21}),.34,.31);
                    m.beam(Concrete,a.point({0,19.15,-.96}),a.point({0,19.15,-.43}),.72,.71);
                }
            }
        }
        if(!sea&&i%4==0){
            m.beam(Pier,a.point({0,-5,-2.18}),a.point({0,17,-2.18}),3.6,1.4);
            for(double y:{0.,12.})m.tube(Pier,a.point({0,y,water-1}),a.point({0,y,-2.7}),1.57,12);
        }
        // World-aligned water strips have no overlapping triangles on curves.
        auto fill=[&](Surface surface,V u,V v){
            m.quad(surface,u+V{0,-920,0},v+V{0,-920,0},v+V{0,920,0},u+V{0,920,0});
        };
        fill(Water,a.origin+V{0,0,water},b.origin+V{0,0,water});
        auto abutment=[&](double x,int side){
            if(line.section(segment+side).structure==line.section(segment).structure)return;
            const auto f=track(x,&line);
            if(!sea){
                // Where the deck follows a bank, continue the inlet
                // instead of raising a straight wall across the water.
                const auto next=line.section(segment+side);
                const double lo=hasWater(next.rightBank)?-5.4:-920.;
                const double hi=hasWater(next.leftBank)?17.4:920.;
                m.quad(Bank,f.point({0,lo,-.92}),f.point({0,hi,-.92}),
                    f.point({-side*8.,hi,water-.4}),f.point({-side*8.,lo,water-.4}));
            }
            m.beam(Pier,f.point({0,-6,water*.5-1.2}),f.point({0,18,water*.5-1.2}),3.,-water);
        };
        if(i==0)abutment(s,-1);
        if(i==19)abutment(s+8.,1);
    }
}
}
