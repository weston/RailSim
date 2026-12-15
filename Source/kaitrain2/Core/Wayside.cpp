#include "Corridor.h"
#include "Geometry.h"
#include <algorithm>

namespace rail {
// Water alongside a climb cannot climb with the train. Choose one
// elevation for each connected stretch, including its bridges. Preserve
// the usual depth at the midpoint of the range, leaving at least 3.2 m
// of clearance at the lowest canal bank. Gorge rivers follow the valley.
void Corridor::levelWater(){
    auto depth=[](const Survey& cell){
        auto either=[&](Land k){return cell.leftBank==k||cell.rightBank==k;};
        if(cell.structure==doubleDeck||either(Land::Shore))return 24.;
        if(cell.structure==1)return 8.;
        if(either(Land::Coast))return 7.54;
        if(either(Land::Canal))return 4.74;
        return 0.;
    };
    for(auto& cell:terrain)cell.water.reset();
    for(size_t i=0;i<terrain.size();){
        if(!depth(terrain[i])){++i;continue;}
        size_t first=i;
        double low=point(160.*i).z-depth(terrain[i]),high=low;
        while(i<terrain.size()&&depth(terrain[i])){
            for(int j=0;j<=20;j++){
                const double z=point(i*160.+j*8.).z-depth(terrain[i]);
                low=std::min(low,z);
                high=std::max(high,z);
            }
            ++i;
        }
        const double surface=std::min((low+high)*.5,low+1.5);
        for(;first<i;first++)terrain[first].water=surface;
    }
}

namespace {
// Distances from the outside rail centre. Using the same cross-section
// everywhere lets two independently streamed cells share their last edge.
constexpr double rows[]={5.4,7.5,10.,12.,16.,23.,34.,49.,76.,114.,172.,260.,420.,760.};
double easing(double t){
    t=std::clamp(t,0.,1.);
    return t*t*(3.-2.*t);
}
// At close range, be perpendicular to the rails. Rotate towards a
// world axis beyond the shore so the outside of a curve cannot fold
// back on itself. Every land, pier and water edge uses this cross section.
V transverse(const Frame& f,int side,double pad,double d){
    const double k=easing((d-70.)/245.);
    return f.origin+(f.left*(1.-k)+V{0,k,0})*(side*(d+pad));
}
V atLevel(V p,double z){p.z=z;return p;}
void waterPlane(Model& m,const Frame& a,const Frame& b,int side,double pad,double height,bool valley=false){
    auto edgeAt=[&](const Frame& f,double d){return atLevel(transverse(f,side,pad,d),height);};
    V prev=edgeAt(a,-pad),next=edgeAt(b,-pad);
    for(double d:rows){
        auto u=edgeAt(a,d),v=edgeAt(b,d);
        m.quad(Water,prev,next,v,u);
        prev=u;next=v;
        if(valley&&d==49.)break;
    }
}
Land land(const Survey& v,int side){return side>0?v.leftBank:v.rightBank;}
bool hasWater(Land kind){return kind==Land::Canal||kind==Land::Coast||kind==Land::Gorge||kind==Land::Ravine;}

bool retained(Land kind){return hasWater(kind)||kind==Land::Elevated||kind==Land::Paddies;}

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
V edge(const Corridor& line,int segment,int side,double s,const Frame& f,double d,double field){
    const auto cell=line.section(segment);
    const Land kind=land(cell,side);
    const double pad=side>0&&line.tracks==2?12.:0.;
    const double u=s-160.*segment;
    const double width=std::min(68.,19.+d*.31);
    const double fade=(land(line.section(segment-1),side)==kind?1.:easing(u/width))*
                      (land(line.section(segment+1),side)==kind?1.:easing((160.-u)/width));
    const double x=line.chainage(s);
    const int bank=line.returning?-side:side;
    const double wave=std::sin(x*.017+bank*.7)+.36*std::cos(x*.033+d*.063)+.22*std::sin(x*.13+bank*d);
    const V p=transverse(f,side,pad,d);
    const double surface=cell.water.value_or(f.origin.z)-f.origin.z;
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
        // One flat flooded plot per 16 m, with a new waterline on
        // each shelf. Only the short banks between plots carry the
        // grade. The reverse journey uses the same plot midpoints.
        if(kind==Land::Paddies&&d>=16.&&d<=172.)z+=field-f.origin.z;
        z+=easing((d-172.)/220.)*(28.+wave*9.);
    }else if(kind==Land::Canal){
        z=std::lerp(z,surface,easing((d-10.)/2.)*(1.-easing((d-34.)/15.)));
    }else if(kind==Land::Coast){
        z=std::lerp(z,surface,easing((d-7.5)/8.5));
    }else if(kind==Land::Gorge||kind==Land::Ravine){
        if(kind==Land::Gorge)z-=easing((d-7.5)/15.5)*14.;
        else{
            // At a bridge, join the falling channel to its level pool.
            // Keep both banks aligned at the edge of the valley floor.
            double level=-8.;
            if(cell.structure==1)level=surface;
            else if(u<32.||u>128.){
                const auto neighbor=line.section(segment+(u<32.?-1:1));
                if(neighbor.structure==1&&neighbor.water)
                    level=std::lerp(*neighbor.water-f.origin.z,level,easing(std::min(u,160.-u)/32.));
            }
            z=std::lerp(z,level,easing((d-7.5)/8.5));
        }
        z+=fade*(easing((d-49.)/27.)*(26.+wave*6.)+easing((d-76.)/96.)*(51.+wave*13.));
    }else if(kind==Land::Elevated){
        z-=easing((d-5.4)/2.1)*9.;
    }else if(kind==Land::Grass){
        z+=easing((d-62.)/107.)*(2.+wave*1.1);
        // The street west of Kuze is below the railway. A short flight of
        // steps leaves the level crossing, with tea on either side.
        if(cell.footpath&&bank<0)
            z-=3.33*easing((d-5.4)/6.6)*easing((49.-d)/16.)*
                easing((26.-std::abs(u-cell.crossing))/14.);
    }
    // At the mouth of a cutting taper into the next plot. At a pier
    // or quay a retaining wall, not a ramp of water, closes the edge.
    if(!retained(kind)&&kind!=Land::Shore){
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

// Close only the space between cross sections. If the slopes cross,
// split at the intersection instead of drawing an overlapping bow tie.
void retainingWall(Model& m,Surface material,V l,V r,double left,double right){
    const double a=left-l.z,b=right-r.z;
    if(a*b<0.){
        const V mid=l+(r-l)*(a/(a-b));
        m.quad(material,l,mid,mid,atLevel(l,left));
        m.quad(material,r,mid,mid,atLevel(r,right));
        return;
    }
    // Model::quad takes its normal at the first corner.
    if(std::abs(b)>std::abs(a)){std::swap(l,r);std::swap(left,right);}
    if(std::abs(left-l.z)>.0001)m.quad(material,l,r,atLevel(r,right),atLevel(l,left));
}

void bank(Model& m,const Corridor& line,int segment,int side,double s,const Frame& a,const Frame& b){
    const auto survey=line.section(segment);
    const Land kind=land(survey,side);
    const double offset=line.tracks==2&&side>0?12.:0.;
    const double base=offset*side;
    auto strip=[&](Surface mat,double y,double z,double v,double h){
        m.quad(mat,a.point({0,base+side*y,z}),b.point({0,base+side*y,z}),
            b.point({0,base+side*v,h}),a.point({0,base+side*v,h}));
    };
    strip(Gravel,-offset,-.91,3.4,-.9);
    const bool verge=kind==Land::Hill||kind==Land::Grass||kind==Land::Terrace||kind==Land::Paddies;
    if(survey.contact==Contact::Open&&verge){
        // On the open rural lines a shallow earth drain gives way to
        // grass close to the shoulder. Keep the foundations on stone.
        strip(Gravel,3.4,-.9,4.,-.91);
        strip(Bank,4.,-.91,4.24,-1.16);
        strip(Bank,4.24,-1.16,4.52,-.95);
        strip(Grass,4.52,-.95,5.4,-.94);
    }else strip(Gravel,3.4,-.9,5.4,-.94);
    const bool first=int(s)%16==0;
    const double field=(first?b:a).origin.z;
    const auto p=[&](double d){return edge(line,segment,side,s,a,d,field);};
    const auto q=[&](double d){return edge(line,segment,side,s+8,b,d,field);};
    const double x=s-160.*segment;
    const bool from=kind==Land::Coast&&x<48.&&headland(line,segment-1,side);
    const bool to=kind==Land::Coast&&x>=112.&&headland(line,segment+1,side);
    if(kind==Land::Shore){
        // Intersect a water plane with the uneven bank. Applying the
        // water shader to sloping quads would paint it up the cliff.
        waterPlane(m,a,b,side,offset,*line.section(segment).water);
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
                const double top=(t==x?a:b).origin.z-.94;
                point.z=std::lerp(top,*line.section(segment).water-2.1,easing(away/slope));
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
        if(kind==Land::Paddies&&d>=12.&&d<=172.){
            // A short vertical skirt behind the earth bund covers the
            // step between adjacent water planes, including cell seams.
            const V lo=first?prev:next,hi=first?u:v,down{0,0,.49};
            m.quad(Bank,lo,hi,hi-down,lo-down);
        }
        if(retained(kind)){
            auto close=[&](int neighbor,V l,V r){
                const auto adjacent=line.section(neighbor);
                const auto other=land(adjacent,side);
                if(other==kind&&(adjacent.structure!=1||d>=16.))return;
                const auto& frame=neighbor<segment?a:b;
                const double top=frame.origin.z-.94;
                const double z=adjacent.structure==1?adjacent.water.value_or(top):top;
                const auto material=kind==Land::Canal?Pier:Bank;
                if(adjacent.structure==1||!retained(other)){
                    retainingWall(m,material,l,r,z,z);
                    return;
                }
                // Both banks would normally build a wall up to street
                // level. Use one owner in either travel direction and
                // join the actual profiles, e.g. viaduct to canal.
                if(kind>other)return;
                const bool before=neighbor<segment;
                const double at=before?s:s+8.;
                const double level=other==Land::Paddies?line.point(at+(before?-8.:8.)).z:0.;
                auto height=[&](double width){return edge(line,neighbor,side,at,frame,width,level).z;};
                retainingWall(m,material,l,r,height(d),height(rows[j]));
            };
            if(s==segment*160.)close(segment-1,prev,u);
            if(s+8==(segment+1)*160.)close(segment+1,next,v);
        }
        prev=u;
        next=v;
    }
    // The platform edge takes the place of the parapet or fence.
    if(line.through&&side==(line.returning?-1:1)&&line.through->contains(line.chainage(s+4.))){
        buildThroughStationBay(m,line,s);
        return;
    }
    if(kind==Land::Elevated||survey.contact==Contact::Express){
        parapet(m,line,side,s,kind==Land::Elevated||kind==Land::Yard);
        return;
    }
    if(survey.contact==Contact::Open&&verge)return;
    // The uphill fence follows the outside of the loop in both directions.
    const bool loop=line.loop&&side==(line.returning?-1:1);
    const double y=base+side*5.78+(loop?line.trackSpacing(s):0.);
    const double v=loop?side*5.78+line.trackSpacing(s+8.):y;
    // End the field fence at the road. The gap has a post on each side.
    const double gap=survey.footpath?2.86:4.62;
    const bool start=survey.crossing&&x==survey.crossing;
    const bool end=survey.crossing&&x+8==survey.crossing;
    const auto l=start?line.roadside(s+gap):a,r=end?line.roadside(s+8-gap):b;
    for(double z:{-.49,.12,.48})m.beam(Iron,l.point({0,y,z}),r.point({0,v,z}),.048,.044);
    m.beam(Zinc,l.point({0,y,-1.2}),l.point({0,y,.59}),.098,.093);
    if(end)m.beam(Zinc,r.point({0,v,-1.2}),r.point({0,v,.59}),.098,.093);
}
}

void buildWayside(Model& m,const Corridor& line,int segment){
    for(int j=0;j<20;j++){
        const double s=segment*160.+j*8.;
        auto a=line.roadside(s),b=line.roadside(s+8.);
        for(int side:{-1,1})bank(m,line,segment,side,s,a,b);
    }
}

// Low parallel plate girders keep the river in view. The sea crossing
// also carries the underslung equipment from the full-length bridge.
void buildOpenBridge(Model& m,const Corridor& line,int segment){
    const auto cell=line.section(segment);
    const bool sea=cell.structure==doubleDeck,valley=cell.leftBank==Land::Ravine;
    // The 96 m through truss on the first Yoshino span carries its
    // whole deck between the piers at 32 m and 128 m (in either view).
    const auto approach=line.section(segment+(line.returning?1:-1));
    const bool truss=valley&&line.tracks==1&&approach.structure!=1;
    if(sea)rigging(m,line,segment);
    const double pad=line.tracks>1?12.:0.,centre=pad*.5;
    const double width=sea?12.4:centre+5.7;
    const double water=*cell.water;
    const double start=160.*segment;
    for(int i=0;i<20;++i){
        const double s=start+8.*i;
        const auto a=line.roadside(s),b=line.roadside(s+8.);
        auto deck=[&](Surface mat,double y,double z,double w,double h){
            m.beam(mat,a.point({0,centre+y,z}),b.point({0,centre+y,z}),w,h);
        };
        deck(sea?BeamShadow:Concrete,0,bridgeDeckTop-.405,width*2,.81);
        // A narrow service passage between the lines, with a covered
        // cable trough on either side. The dark joints break up the
        // uninterrupted concrete strip in the view from a low cab.
        if(line.tracks==2&&line.openSpacing<12.){
            // Both walkways follow the outside of the paired lines.
            for(int side:{-1,1}){
                deck(sea?Catwalk:Concrete,6.56*side,-.759,2.41,.31);
                m.beam(Iron,a.point({0,centre+5.38*side,-.59}),a.point({0,centre+7.74*side,-.59}),.084,.056);
            }
        }else if(line.tracks==2){
            deck(sea?Catwalk:Zinc,0,-.759,2.56,.31);
            m.beam(Iron,a.point({0,4.72,-.59}),a.point({0,7.28,-.59}),.084,.056);
        }
        for(int side:{-1,1}){
            const double y=side*(width-.31),web=.35;
            deck(sea?Enamel:Iron,y,-1.96,web,2.43);
            deck(sea?Enamel:Zinc,y,-2.98,.76,.29);
            const double trough=side*(line.tracks==1?3.86:line.openSpacing<12.?8.:1.42);
            deck(Iron,trough,-.69,.32,.49);
            deck(Alloy,trough,-.435,.39,.066);
            if(sea){
                // Seat the walkway between the kerb and the girder web.
                // Overlapping end faces flicker when Outside looks back
                // at the abutment as the train reaches the shore.
                const double inner=seaKerbOffset+seaKerbWidth*.5,outer=std::abs(y)-web*.5;
                deck(Catwalk,(inner+outer)*.5*side,bridgeDeckTop+.215,outer-inner,.43);
            }else{
                for(double z:{-.19,.37,.76})deck(Alloy,y,z,.078,.067);
                for(double dx:{0.,4.}){
                    auto p=line.roadside(s+dx);
                    m.beam(Zinc,p.point({0,centre+y,-.95}),p.point({0,centre+y,.84}),.093,.094);
                }
            }
        }
        if(!sea&&i%4==0&&!(truss&&(i==8||i==12))){
            m.beam(Pier,a.point({0,-5,-2.18}),a.point({0,pad+5,-2.18}),3.6,1.4);
            for(int j=0;j<line.tracks;j++){
                const V cap=a.point({0,j*12.,-2.7});
                m.tube(Pier,atLevel(cap,water-1),cap,1.57,12);
            }
        }
        for(int side:{-1,1}){
            const double offset=side>0?pad:0.;
            waterPlane(m,a,b,side,offset,water,valley);
            if(!valley)continue;
            // Continue the forested gorge around both banks instead
            // of abruptly opening onto a flat sea at the crossing.
            auto left=atLevel(transverse(a,side,offset,49.),water);
            auto right=atLevel(transverse(b,side,offset,49.),water);
            for(double d:rows){
                if(d<=49.)continue;
                const V u=edge(line,segment,side,s,a,d,0);
                const V v=edge(line,segment,side,s+8.,b,d,0);
                m.quad(d<=76.?Bank:d<=172.?Pine:Moss,left,right,v,u);
                left=u;right=v;
            }
        }
        auto abutment=[&](double x,int side){
            if(line.section(segment+side).structure==line.section(segment).structure)return;
            const auto f=line.roadside(x);
            if(!sea){
                // Where the deck follows a bank, continue the inlet
                // instead of raising a straight wall across the water.
                const auto next=line.section(segment+side);
                const auto foot=line.roadside(x-side*8.);
                for(int bankSide:{-1,1}){
                    const double bankPad=bankSide>0?pad:0.;
                    V prev=atLevel(f.origin,f.origin.z-.92),low=atLevel(foot.origin,water-.4);
                    for(double d:rows){
                        const V high=atLevel(transverse(f,bankSide,bankPad,d),f.origin.z-.92);
                        const V toe=atLevel(transverse(foot,bankSide,bankPad,d),water-.4);
                        m.quad(Bank,prev,high,toe,low);
                        if(hasWater(land(next,bankSide)))break;
                        prev=high;low=toe;
                    }
                }
            }
            const double depth=f.origin.z-water;
            m.beam(Pier,f.point({0,-6,-depth*.5-1.2}),f.point({0,pad+6,-depth*.5-1.2}),3.,depth);
        };
        if(i==0)abutment(s,-1);
        if(i==19)abutment(s+8.,1);
    }
}
}
