#include "Geometry.h"
#include "Corridor.h"
#include <algorithm>

namespace rail {
namespace {
struct Random {
    uint32_t seed;
    double operator()(){seed=seed*1664525u+1013904223u;return double(seed>>8)/16777216.;}
};
// A short six-span deck across the lower Kushiro. The narrow maintenance
// ledge and guard rails are tied to the same centreline as the vehicles.
void riverSpan(Model& m,const Corridor& line,double origin){
    const double f=line.returning?-1.:1.;
    for(int rail=0;rail<line.tracks;++rail){
        auto p=[&](double x,double y,double z){
            return line.point(line.chainage(origin+x))+V{0,12.*rail+f*y,z};
        };
        for(int k:{-1,1}){
            const double y=2.015*k;
            auto girder=[&](Surface mat,double offset,double z,double h,double w){
                m.beam(mat,p(.044,y+k*offset,z),p(31.956,y+k*offset,z),w,h);
            };
            girder(Girder,0,-1.35,1.96,.089);
            for(double z:{-.41,-2.31})girder(Girder,0,z,.126,.48);
            girder(Iron,-.48,-.59,.34,.41);
            girder(Girder,.47,-.95,.112,.82);
            girder(Snow,.52,-.828,.154,.81);
            for(double z:{-.12,.39}){
                m.tube(Girder,p(0,y+k*.893,z),p(32,y+k*.893,z),.035,6);
            }
            for(int i=0;i<16;i++){
                const double x=i*2.;
                m.beam(Girder,p(x+.15,y+.099*k,-.49),p(x+.15,y+.099*k,-2.25),.189,.089);
                m.tube(Girder,p(x,y+k*.893,-.97),p(x,y+k*.893,.41),.043,7);
                m.beam(Iron,p(x,y,-2.26),p(x+2,-y,-2.26),.116,.096);
                m.beam(Girder,p(x,y,-.46),p(x,-y,-.46),.22,.24);
                if(i%2==0){
                    m.beam(Girder,p(x,y,-2.25),p(x,y+k*.87,-.95),.128,.118);
                    m.box(Rust,p(x+.95,y+k*.057,-1.65),{.113,.036,.29});
                }
            }
        }
        if(origin>line.riverStart){
            m.box(Concrete,p(0,0,-3.14),{2.34,6.36,.81});
            m.box(Rime,p(0,0,-2.707),{2.39,6.41,.14});
            m.box(Concrete,p(0,0,-4.99),{1.82,5.15,3.24});
            for(int side:{-1,1}){
                for(double z:{-6.61,-5.48,-4.32,-3.76}){
                    V v=p(0,2.42*side,z);
                    m.tube(Concrete,v,v+V{0,0,1.172},.923,16);
                }
                m.box(Iron,p(0,2.015*side,-2.504),{1.67,.692,.326});
            }
        }
    }
}

// Keep the snow flush with both lips of the crossing. Past each concrete
// abutment the shelf widens into scalloped drifts and a thin apron of ice.
// Work in physical chainage so either train sees the same shoreline.
void snowShelf(Model& m,const Corridor& line,double s,double side){
    const auto origin=line.point(line.chainage(s));
    const double direction=line.returning?-1.:1.;
    auto rim=[&](double y){
        const double d=std::abs(y);
        const double open=std::clamp((d-4.)/18.,0.,1.);
        const double phase=y+.13*s;
        const double swell=.61*std::sin(.13*phase)+.27*std::sin(.34*phase)+.12*std::cos(y*1.57);
        const double depth=3.6+open*(11.8+7.2*swell);
        const double roll=open*(.52*std::sin(y*.46)+.31*std::sin(phase*.23)+.17*std::cos(phase*2.1));
        auto p=[&](double fraction,double z){
            return origin+V{direction*side*depth*fraction,direction*y,z};
        };
        const bool reeds=d>6.&&d<156.;
        return std::array<V,6>{p(0,-.78),p(.22,reeds?-1.04+.47*roll:-.91),
            p(.53,-2.52+.45*swell),p(.79,-4.76+.24*roll),
            p(.93,-5.13+.12*swell),p(1.,-5.63)};
    };
    double y=-860.;
    auto a=rim(y);
    while(y<860.){
        if(y<-156.)y=std::min(-156.,y+16.);
        else y=std::min(860.,y+(y<156.?3.:16.));
        const auto b=rim(y);
        const auto& left=side>0?a:b;
        const auto& right=side>0?b:a;
        for(int i=0;i<5;++i)
            m.quad(i<3?Snow:Ice,left[i],left[i+1],right[i+1],right[i]);
        a=b;
    }
}

void channel(Model& m,const Corridor& line,double start){
    const double w=192.;
    const double nearBank=line.riverStart,farBank=nearBank+w;
    auto p=[&](double x,double y,double z){
        return line.point(line.chainage(x))+V{0,y,z};
    };
    auto strip=[&](Surface mat,double x,double z,double to,double h){
        m.decal(mat,p(x,-860,z),p(to,-860,h),p(to,860,h),p(x,860,z),-172,x/5,172,to/5);
    };
    strip(River,start,-5.41,start+4,-5.41);
    if(start==nearBank||start==farBank-4){
        const double s=start==nearBank?nearBank:farBank;
        const double side=start==nearBank?1.:-1.;
        if(line.course.empty()){
            strip(Snow,s,-.78,s+side*2.1,-2.9);
            strip(DriftShade,s+side*2.1,-2.9,s+side*3.48,-5.48);
        }else snowShelf(m,line,s,side);
        for(int rail=0;rail<line.tracks;rail++){
            const double y=rail*12.;
            m.box(Concrete,p(s-side*.98,y,-3.27),{2.87,6.39,5.38});
            for(int k:{-1,1})m.box(Concrete,p(s-side*2.28,y+k*3.,-2.4),{4.81,.52,4.36});
        }
    }
    // Broken ice collects in the lee of the piers and at either bank.
    Random rand{uint32_t(start*13)*9384557u};
    for(int i=0;i<17;i++){
        const double x=start+rand()*4,y=rand()*230.-115.;
        const double strength=std::max(.12,1.-std::abs(std::remainder(x-nearBank,32.))*.1);
        const double coast=std::max(0.,1.-std::min(x-nearBank,nearBank+w-x)/31.);
        if(rand()>.19+coast+strength*.34)continue;
        const double r=(.17+rand()*.79)*(.55+coast+.4*strength);
        const double z=-5.36+.086*rand();
        const V center=p(x,y,z);
        V v=center+V{r,0,0};
        for(int j=1;j<=10;j+=2){
            const auto outer=[&](int n){
                const double t=pi*.2*n,a=n==10?r:r*(.73+.51*rand());
                return center+V{a*std::cos(t),a*1.33*std::sin(t),-.014};
            };
            const V b=outer(j),c=outer(j+1);
            m.quad(Ice,center,v,b,c);
            for(auto edge:{std::pair{v,b},std::pair{b,c}})
                m.quad(Rime,edge.first,edge.second,edge.second-V{0,0,.13},edge.first-V{0,0,.13});
            v=c;
        }
    }
}
void banks(Model& m,const Corridor& line,double start,bool town){
    for(int n=0;n<4;n++){
        const double d=start+n;
        const Frame a=track(d,&line),b=track(d+1,&line);
        auto wave=[](double x,double f){
            return std::sin(x*.53+f)+.62*std::sin(x*2.38-f)+.23*std::cos(x*9.31);
        };
        for(int rail=0;rail<line.tracks;++rail){
            const double y0=12.*rail;
            // Leave both rail heads and flangeways exposed. Windrow height
            // falls away at stations and under the swept width of a train.
            auto ribbon=[&](Surface mat,double y,double z,double h,double t,double slope,double gain){
                auto v=[&](const Frame& axis,double x,double off,double up,double mult){
                    const double along=line.chainage(x);
                    const double across=!line.course.empty()&&line.returning?-off:off;
                    return axis.point({0,y0+off,up+mult*wave(along,across)});
                };
                m.decal(mat,v(a,d,y,z,slope),v(b,d+1,y,z,slope),
                    v(b,d+1,h,t,gain),v(a,d,h,t,gain),y/4,d/4,h/4,(d+1)/4);
            };
            if(line.course.empty())ribbon(DriftShade,-.52,-.147,.52,-.147,.009,.009);
            else{
                // Compressed snow collects between the timber sleepers.
                // Vary its depth about the -191 mm rail seat so groups of
                // sleepers show through, even on the plain white marsh.
                // Keep clear of both flangeways and taper into the stone.
                ribbon(Snow,-.56,-.241,-.41,-.194,0,.025);
                ribbon(Snow,-.41,-.194,.41,-.194,.025,.025);
                ribbon(Snow,.41,-.194,.56,-.241,.025,0);
            }
            for(int side:{-1,1}){
                auto s=[&](double y,double z,double h,double t,double a,double b){
                    ribbon(Snow,y*side,z,h*side,t,a,b);
                };
                s(.91,-.14,1.24,-.094,.009,.026);
                s(1.24,-.094,1.63,.0,.026,.068);
                s(1.63,.0,1.96,.035,.068,.064);
                const double rise=town?.061:.25,peak=town?.008:.304;
                s(1.96,.035,2.24,rise,.064,.107);
                s(2.24,rise,2.71,peak,.107,.126);
                s(2.71,peak,3.31,-.21,.126,.093);
                s(3.31,-.21,4.8,-.94,.093,.053);
            }
        }
    }
}


// Common vertices along successive pieces close even on curves.
// At a distance the marsh is wide enough that a curved cross-section would
// fold over itself. Blend to world-aligned strips past the near embankment.
void marsh(Model& m,const Corridor& line,double start,int side,bool town){
    const double nearBank=line.riverStart,farBank=nearBank+192.;
    const bool shortRide=!line.course.empty();
    // Keep a snowy verge behind the waiting room and a feeding meadow
    // opposite it. Taper back into the two wandering channels.
    auto clearing=[&](double d){
        return line.marshHalt?std::clamp((86.-std::abs(d-line.marshHalt))/38.,0.,1.):0.;
    };
    const double pad=side>0&&line.tracks>1?12.:0.;
    const int bank=line.returning?-side:side;
    const Frame first=track(start,&line),last=track(start+4,&line);
    const auto a=line.chainage(start),b=line.chainage(start+4);
    const int segment=int(std::floor(start/160.));
    const bool seamStart=line.urban(segment-1)!=town;
    const bool seamEnd=line.urban(segment+1)!=town;
    struct Edge {double y,z;bool surface=false;};
    auto p=[&](const Frame& axis,double d,Edge edge){
        const auto [y,z,surface]=edge;
        const double k=std::clamp((y-45.)/160.,0.,1.);
        const auto f=axis.left*(1.-k)+V{0,k,0};
        if(surface)return axis.origin+f*((y+pad)*side)+V{0,0,z};
        const double ripple=.089*std::sin(d*.19+y)+.056*std::cos(d*.52-y*.13);
        // The transverse bank lip and the road at the edge of town
        // each use a single shared datum, regardless of tessellation.
        const double bank=std::clamp(std::min(std::abs(d-nearBank),std::abs(d-farBank))/18.,0.,1.);
        const double t=line.chainage(d)-segment*160.;
        const double seam=std::clamp(std::min(seamStart?t:160.,seamEnd?160.-t:160.)/16.,0.,1.);
        double h=-.83+(z+.83+(town?0.:ripple))*seam;
        if(line.marshHalt && y>=5 && y<=24){
            const double flat=std::clamp(std::min((y-5.)/3.,(24.-y)/5.),0.,1.);
            h+=(-1.27-h)*flat*clearing(d);
        }
        return axis.origin+f*((y+pad)*side)+V{0,0,-.78+(h+.78)*bank};
    };
    auto fill=[&](Surface mat,Edge left,Edge right,Edge u,Edge v){
        m.quad(mat,p(first,a,left),p(last,b,right),p(last,b,v),p(first,a,u));
        auto q=m.meshes[mat].vertices.data()+m.meshes[mat].vertices.size()-4;
        for(int i=0;i<4;i++){
            auto& vertex=q[i];
            vertex.u=vertex.y*.125f;
            vertex.v=(vertex.x+float(line.base))*.125f;
        }
    };
    auto flat=[&](Surface mat,double near,double low,double far,double high){
        fill(mat,{near,low},{near,low},{far,high},{far,high});
    };
    flat(Snow,-pad,-1.11,3,-.868);
    if(town){
        flat(Snow,3,-.868,10.79,-.76);
        flat(Snow,10.79,-.76,11.52,-.319);
        flat(Snow,11.52,-.319,12.14,-.848);
        m.decal(Asphalt,first.point({0,side*(pad+12),-.83}),last.point({0,side*(pad+12),-.83}),
            last.point({0,side*(pad+21),-.83}),first.point({0,side*(pad+21),-.83}),0,0,2,1);
        for(double y:{12.34,20.56})flat(Rime,y,-.812,y+.14,-.812);
        if(int(start/4.)%4==0)flat(Yellow,16.54,-.81,16.68,-.81);
        flat(Snow,20.84,-.82,21.5,-.475);
        flat(Snow,21.5,-.475,22.01,-.69);
        flat(Snow,22.01,-.69,316.,-1.36);
        flat(Snow,316.,-1.36,853.,-2.6);
        return;
    }
    flat(Snow,3,-.868,5.,-.996);
    flat(Snow,5.,-.996,8.,-1.36);
    // These shallow backwaters sit higher than the main channel. Round
    // off each end behind a reed bed. They cannot climb the bridge bank
    // or run straight into a station road. Use a different setback on
    // the two sides of the line, measured in the original direction.
    auto remaining=[&](double x){
        const double t=line.chainage(x)-segment*160.;
        const double road=std::min(seamStart?t:160.,seamEnd?160.-t:160.);
        const double bridge=std::min(std::abs(x-nearBank),std::abs(x-farBank));
        return std::min(road,bridge)-(32.+(x<nearBank?12.:-12.)*bank);
    };
    auto level=[&](double x){
        const double bend=std::sin(x*.00331)+.36*std::sin(x*.00926)+.076*std::sin(x*.031);
        const double channel=shortRide?1.:std::clamp((x-2650.)/1100.,0.,1.)*std::clamp((46400.-x)/970.,0.,1.);
        const double y=shortRide?32.+18.*std::sin(x*.014+bank*1.74)+8.*std::cos(x*.033):
            bank==1?80.+46.*bend:198.+58.*bend;
        const double w=(shortRide?(bank>0?19.:42.):bank==1?44.:13.)*
            (1.03+.39*std::sin(x*.0014)+.39*std::cos(x*.0085));
        double inner=std::max(shortRide?11.:19.,y+(.5-channel)*12.);
        inner=std::max(inner,11.+13.*clearing(x));
        double outer=inner+10+w;
        double low=-1.47-channel*.59;
        const double end=shortRide?remaining(x):72.;
        if(end<72.){
            const double t=std::clamp(1.-end/72.,0.,1.);
            const double radius=std::sqrt(1.-t*t);
            // Hold a half metre between the two ice margins at the tip.
            const double retreat=(outer-inner-5.8)*.5*(1.-radius);
            inner+=retreat;
            outer-=retreat;
            low+=.82*std::clamp(-end/12.,0.,1.);
        }
        const bool surface=shortRide&&end>=0.;
        const double rise=.32+.29*std::sin(x*.021)+.11*std::sin(x*.11);
        return std::array<Edge,13>{{{8,-1.36},{8+(inner-8)*.5,-1.44+rise*.43},
           {inner,-1.42+rise*.3},{inner+1.,low},{inner+2.31,low-.35,surface},
           {outer-3.,low-.35,surface},{outer-1.,low-.14},{outer,-1.63},
           {outer+2.5,-1.4},{outer+18.,-1.2+rise*.88},
           {346.,-1.86+rise*2.32},{502.,-2.86+rise*3.3},{857.,-3.26}}};
    };
    const auto f=level(a),l=level(b);
    const bool water=shortRide?f[4].surface&&l[4].surface:std::min(a,b)>2750&&std::max(a,b)<46400;
    const bool rim=water||(shortRide&&(f[4].surface||l[4].surface));
    for(int i=0;i<12;i++){
        const auto mat=water&&i==4?River:rim&&i>=3&&i<=5?Ice:Snow;
        fill(mat,f[i],l[i],f[i+1],l[i+1]);
    }
}

// Kayanuma has just one short, low platform. Use the same frames as
// the snowbanks so the kerb follows the bend even across a cell seam.
// Offsets point right when headed up the marsh from Kushiro.
void halt(Model& m,const Corridor& line,double start,double offset){
    const int sign=line.returning?-1:1;
    const Frame a=track(start+(line.returning?4:0),&line);
    const Frame b=track(start+(line.returning?0:4),&line);
    auto p=[&](const Frame& f,double y,double z){return f.point({0,-sign*y,z});};
    auto strip=[&](Surface material,double y,double z,double end,double h){
        m.quad(material,p(a,y,z),p(b,y,z),p(b,end,h),p(a,end,h));
    };
    strip(Concrete,2.06,.68,2.06,.51);
    strip(Girder,2.06,.51,2.15,.49);
    strip(Concrete,2.15,.49,2.15,-1.36);
    strip(Concrete,2.43,.68,2.06,.68);
    strip(Asphalt,4.19,.68,2.43,.68);
    strip(Rime,5.94,.73,4.19,.68);
    strip(Snow,6.71,.88,5.94,.73);
    strip(Snow,9.15,-1.61,6.71,.88);
    if(offset==-34||offset==34){
        const Frame& f=offset<0?a:b;
        auto end=[&](double y,double z,double far,double h){
            const V l=p(f,y,z),r=p(f,far,h),u=p(f,far,-1.61),v=p(f,y,-1.61);
            if(offset<0)m.quad(Concrete,l,v,u,r);
            else m.quad(Concrete,l,r,u,v);
        };
        end(2.06,.68,4.19,.68);
        end(4.19,.68,6.71,.88);
        // Timber steps descend into the windrow. Keep the fence inset
        // from the rail and the walking surface clear between uprights.
        const int outward=offset<0?-sign:sign;
        auto step=[&](double x,double y,double z){return f.point({outward*x,-sign*y,z});};
        for(int i=0;i<9;i++){
            const double x=.18+.36*i,z=.68-.18*(i+1);
            m.beam(Concrete,step(x,2.54,(z-1.18)/2),step(x,4.35,(z-1.18)/2),.36,z+1.1);
            m.beam(Timber,step(x,2.5,z-.04),step(x,4.39,z-.04),.37,.08);
            m.beam(Rime,step(x,4.08,z+.014),step(x,4.38,z+.014),.37,.034);
        }
        for(double y:{2.59,4.32}){
            for(double x:{0.,1.44,2.88})
                m.beam(Girder,step(x,y,.42-x*.5),step(x,y,1.58-x*.5),.064,.064);
            m.beam(Girder,step(0,y,1.58),step(3.,y,.08),.077,.074);
            m.beam(Rime,step(0,y,1.63),step(3.,y,.13),.078,.034);
        }
        // A sloping drift buries the far corner of the retaining wall.
        const V left=step(0,4.19,.73),right=step(0,6.71,.88);
        const V toe=step(2.66,4.34,-1.17),rim=step(3.74,7.32,-1.53);
        if(offset<0)m.quad(Snow,left,toe,rim,right);
        else m.quad(Snow,left,right,rim,toe);
    }
}

// Sections of slatted snow fence run along exposed stretches. Striped
// stakes rise above the snowploughed shoulder at 40 m intervals.
void fence(Model& m,const Corridor& path,double s,int side){
    const double pad=side>0&&path.tracks==2?12.:0.;
    const auto f=track(s,&path),g=track(s+4,&path);
    auto p=[&](double y,double z){return f.point({0,side*(y+pad),z});};
    if(int(s)%40==0){
        m.tube(Rime,p(3.46,-.86),p(3.46,1.28),.046,7);
        // On the short marsh approach leave a white collar under the
        // reflector. Both the red paint and cap have a 49 mm radius.
        for(int j=0;j<3;j++){
            const double top=j==2 && !path.course.empty()?1.24:.59+.36*j;
            m.tube(Rust,p(3.46,.41+.36*j),p(3.46,top),.049,7);
        }
        m.tube(Beacon,p(3.46,1.265),p(3.46,1.304),.049,7);
    }
    const double x=path.chainage(s+2);
    if(x<3400||std::sin(std::floor(x/244.)+side*2.09)<.72)return;
    m.beam(Zinc,p(11,-1.62),p(10.4,2.01),.132,.132);
    m.beam(Iron,p(12.61,-1.6),p(10.54,1.52),.092,.094);
    for(int i=0;i<11;i++){
        const double h=-.974+i*.269,y=10.72-h*.17;
        m.beam(Girder,p(y,h),g.point({0,side*(y+pad),h}),.054,.19);
        m.beam(Rime,p(y,h+.107),g.point({0,side*(y+pad),h+.107}),.117,.032);
    }
}
}
void buildWetland(Model& m,const Corridor& line,int segment){
    const double nearBank=line.riverStart,farBank=nearBank+192.;
    const bool town=line.urban(segment);
    for(int i=0;i<160;i+=4){
        const double start=160.*segment+i;
        const double x=line.chainage(start+2.)-2.;
        if(x>=nearBank && x<farBank){
            channel(m,line,x);
            if(int(x-nearBank)%32==0)riverSpan(m,line,x);
            continue;
        }
        banks(m,line,start,town);
        const double offset=line.marshHalt?line.chainage(start+2.)-line.marshHalt:100.;
        if(std::abs(offset)<36.)halt(m,line,start,offset);
        for(int side:{-1,1}){
            marsh(m,line,start,side,town);
            if(!town&&std::abs(offset)>60.)fence(m,line,start,side);
        }
    }
}
}
