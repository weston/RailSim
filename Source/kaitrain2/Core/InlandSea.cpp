#include "Corridor.h"
#include "Geometry.h"
#include <algorithm>
#include <array>

namespace rail {
// Chainage runs from Okayama even on a returning service. Keep the rail
// level continuous through the changes of grade at the shipping channels.
double bridgeElevation(double s){
    auto ease=[](double t){
        constexpr double shoulder=193;
        if(t<=-shoulder)return 0.;
        if(t>=shoulder)return t;
        return (t+shoulder)*(t+shoulder)/(4*shoulder);
    };
    return 35.+.01*(ease(s-33200.)-ease(s-36900.)-ease(s-40800.)+ease(s-44500.));
}

namespace {
enum class Form { Suspension, Stays, Through };
struct Crossing {
    double start,length,centre,top;
    Form form;
    double end()const{return start+length;}
    double first()const{return start+(length-centre)*.5;}
    double last()const{return first()+centre;}
};
// Main spans in metres from the HSBE route guide. The links between
// islands are fitted to the compressed geography of the game corridor.
constexpr Crossing spans[]={
    {31200,1400,940,150,Form::Suspension}, // Shimotsui
    {33490,790,420,149,Form::Stays},       // Hitsuishijima
    {34318,790,420,161,Form::Stays},       // Iwakurojima
    {35144,850,245,0,Form::Through},       // Yoshima
    {37300,1538,990,184,Form::Suspension}, // Kita Bisan
    {38924,1648,1100,194,Form::Suspension} // Minami Bisan
};

struct Site {
    const Corridor& line;
    Model& m;
    double lo,hi;
    bool owns(double s)const{return s>=lo && s<hi;}
    V deck(double s,double side=0,double z=0)const{
        const double y=(line.tracks>1?6.:0.)+(line.returning?-side:side);
        return line.point(line.chainage(s))+V{0,y,z};
    }
    V sea(double s,double side,double level)const{
        return deck(s,side,level-bridgeElevation(s));
    }
};

// A complete upper expressway, lower railway and braced sides. The 16 m
// bays belong to only one stream sector, including the skewed end frames.
void deck(const Site& site,double s){
    auto& m=site.m;
    const auto a=[&](double y,double z){return site.deck(s,y,z);};
    const auto b=[&](double y,double z){return site.deck(s+16,y,z);};
    const int n=int(s/16.);
    const bool tall=s>35144&&s<35994;
    const double lower=tall?-2.8-5.6*std::pow(std::abs(std::cos((s-35570)*pi/245)),6.):-2.62;
    // Each rail may be purchased separately. Empty space on the lower
    // floor becomes the second track once a second service is ordered.
    m.beam(BeamShadow,a(0,-1.72),b(0,-1.72),25.74,1.61);
    m.beam(Enamel,a(-13.,-2.16),a(13.,-2.16),1.07,1.95);
    m.beam(BeamShadow,a(0,10.5),b(0,10.5),26.98,1.2);
    m.beam(Highway,a(0,11.34),b(0,11.34),26.36,.59);
    m.beam(Enamel,a(0,11.99),b(0,11.99),.85,.74);
    m.beam(BeamShadow,a(-12,9.64),a(12,9.64),.73,.66);
    for(int side:{-1,1}){
        const double y=12.55*side;
        m.beam(Enamel,a(y,lower),b(y,lower),1.21,1.39);
        m.beam(Enamel,a(y,10.41),b(y,10.41),1.13,1.11);
        m.beam(Enamel,a(y,lower),a(y,10.54),.65,.67);
        const V start=a(y,n%2?10.45:lower),stop=b(y,n%2?lower:10.45);
        m.beam(Enamel,start,stop,.784,.843);
        m.beam(BeamShadow,start+V{0,.399*side,0},stop+V{0,.399*side,0},.045,.56);
        for(double z:{lower,10.32})m.box(Enamel,a(y,z),{1.92,1.36,1.76});
        m.beam(Catwalk,a(10.86*side,-.67),b(10.86*side,-.67),2.48,.43);
        for(double z:{-.18,.49})m.beam(Enamel,a(y,z),b(y,z),.099,.084);
        m.beam(BeamShadow,a(6.91*side,9.53),b(6.91*side,9.53),.44,.94);
        m.beam(Catwalk,a(1.24*side,9.71),b(1.24*side,9.71),.29,.69);
        m.beam(Enamel,a(13.05*side,11.86),b(13.05*side,11.86),.5,1.29);
        m.beam(Enamel,a(13.05*side,12.96),b(13.05*side,12.96),.21,.24);
        m.beam(Enamel,a(13.05*side,12.46),a(13.05*side,13.07),.21,.31);
        for(double lane:{1.51,11.15})
            m.beam(Linen,a(lane*side,11.651),b(lane*side,11.651),.16,.029);
        m.beam(Linen,a(6.2*side,11.651),site.deck(s+7.,6.2*side,11.651),.176,.027);
        if(n%4==0){
            m.beam(Catwalk,a(y,12.12),a(y,19.61),.142,.17);
            m.beam(Catwalk,a(y,19.54),a(y*.82,20.14),.105,.12);
            m.box(DeckLamp,a(y*.81,20.1),{.53,1.12,.134});
        }
    }
    if(tall){
        // Deeper panels below the rail at the cantilever supports.
        for(int side:{-1,1}){
            const double y=11.9*side;
            m.beam(Enamel,a(y,lower),b(y,-2.),.72,.84);
            m.beam(Enamel,a(y,-2),b(y,lower),.72,.84);
        }
    }
}

void pier(const Site& site,double s,double width,bool heavy,bool towerBase=false){
    if(!site.owns(s))return;
    auto& m=site.m;
    const double top=towerBase?8.4:bridgeElevation(s)-3.21;
    const double thickness=heavy?14.:6.3;
    auto p=[&](double z){return site.sea(s,0,z);};
    m.box(Pier,p(-1),{thickness+5,width+6.,8});
    m.box(BeamShadow,p(.57),{thickness+5.16,width+6.16,1.87});
    if(heavy)m.box(Pier,p((top+2.)*.5),{thickness,width,top-2.});
    else for(double side:{-1.,1.}){
        const V offset={0,side*(width*.36),0};
        m.beam(Pier,p(2.)+offset,p(top-1.43)+offset*.79,thickness,6.45);
        m.beam(Pier,p(top-1.43)+V{0,side*13.,0},p(top-6.6)+offset*.79,thickness,2.38);
    }
    m.box(Pier,p(top-1.44),{thickness+2,std::max(29.,width+2),2.88});
    if(!heavy)return;
    for(int y:{-1,1}){
        m.box(Catwalk,p(3.45)+V{0,y*(width*.5+2),0},{thickness+4,1.45,.68});
        m.box(DeckLamp,p(4.12)+V{0,y*(width*.5+2),0},{1.33,.72,.8});
    }
}


void tower(const Site& site,const Crossing& r,double s){
    if(!site.owns(s))return;
    auto& m=site.m;
    const bool stays=r.form==Form::Stays;
    const bool north=r.start<32000;
    const double top=r.top-bridgeElevation(s),base=12.7;
    const auto half=[&](double z){
        const double f=std::clamp((z-base)/(top-base),0.,1.);
        return std::lerp(16.82,stays?7.98:15.18,f);
    };
    const auto p=[&](int side,double z){return site.deck(s,side*half(z),z);};
    pier(site,s,42.,true,true);
    const double below=8.4-bridgeElevation(s);
    for(int side:{-1,1}){
        m.beam(Enamel,p(side,below),p(side,-2.6),6.5,6.33);
        m.box(BeamShadow,p(side,below+.72),{7.21,7.75,1.67});
        m.box(Enamel,p(side,-2.1),{7.01,7.32,3.88});
        m.box(DeckLamp,p(side,below+3),{6.81,6.72,.27});
        m.beam(Enamel,p(side,-3.2),p(side,base),6.4,6.4);
        m.beam(Enamel,p(side,base),p(side,top),5.5,5.5);
        for(double u:{-2.21,2.21})
            m.beam(BeamShadow,p(side,base)+V{u,side*2.75,0},p(side,top)+V{u,side*2.75,0},.32,.22);
        m.box(Enamel,p(side,top-.52),{6.4,6.38,3.34});
        m.box(Beacon,p(side,top+1.48),{.66,.69,.74});
        m.box(Enamel,p(side,top-6.39),{6.02,6.31,.61});
        m.box(DeckLamp,p(side,17.3),{6.31,.39,.57});
        for(int j=0;j<4;j++){
            double z=22.1+(top-26)*j*.25;
            m.box(Enamel,p(side,z),{5.83,5.89,.39});
        }
    }
    m.beam(Enamel,p(-1,-3.64),p(1,-3.64),5.65,4.27);
    m.beam(BeamShadow,p(-1,-1.78),p(1,-1.78),6.7,.68);
    if(stays){
        m.beam(Enamel,p(-1,top-34),p(1,top-34),4.42,4.17);
        m.beam(Enamel,p(-1,top-30),p(1,top-30),2.13,1.74);
    }else{
        const double high=top-4,low=top-54;
        for(double z:{low,high})m.beam(Enamel,p(-1,z),p(1,z),4.7,4.27);
        if(!north){
            for(int j=0;j<2;j++){
                double z=low+j*25;
                for(int side:{-1,1})
                    m.beam(Enamel,p(side,z),p(-side,z+25.),2.07,2.6);
            }
            m.beam(Enamel,p(-1,low+25.),p(1,low+25.),2.12,2.13);
        }
    }
}


void stays(const Site& site,const Crossing& r){
    for(double apex:{r.first(),r.last()}){
        if(!site.owns(apex))continue;
        const double inward=apex==r.first()?1.:-1.;
        for(int side:{-1,1})for(int n=0;n<11;n++){
            const double f=n/10.,h=r.top-29.+26.*f;
            const auto top=site.sea(apex,side*(8.4+2.6*(1.-f)),h);
            for(int sign:{-1,1}){
                const double reach=sign*inward>0?r.centre*.5:r.first()-r.start;
                const auto toe=site.deck(apex+sign*std::lerp(34.,reach-7.,f),side*13.5,12.1);
                site.m.tube(Cable,toe,top,.175,6);
                site.m.tube(Enamel,toe,toe+(top-toe).unit()*4.,.34,7);
            }
        }
    }
}


void suspended(const Site& site,const Crossing& r){
    const double span=r.last()-r.first();
    auto altitude=[&](double s){
        if(s>=r.first() && s<=r.last()){
            const double f=(s-r.first())/span;
            return r.top-1.35-(r.top-bridgeElevation((r.first()+r.last())*.5)-26.)*4.*f*(1.-f);
        }
        double end=s<r.first()?r.start:r.end();
        const double f=std::abs(s-end)/(r.first()-r.start);
        return std::lerp(bridgeElevation(end)+16.,r.top-1.35,f*(.79+.21*f));
    };
    for(double tip:{r.start,r.end()}){
        if(!site.owns(tip))continue;
        pier(site,tip,34.,true);
        for(int side:{-1,1}){
            V toe=site.deck(tip,side*15.,7.12);
            site.m.box(Pier,toe,{25.,5.9,20.71});
            site.m.box(BeamShadow,toe+V{0,0,9.92},{22.,5.95,1.82});
        }
    }
    std::array<double,4> ends={r.start,r.first(),r.last(),r.end()};
    for(int j=0;j<3;j++){
        const double a=ends[j],b=ends[j+1];
        const int count=int(std::round((b-a)/14.5));
        for(int k=0;k<count;k++){
            const double s=std::lerp(a,b,double(k)/count);
            const double t=std::lerp(a,b,double(k+1)/count);
            if(!site.owns(s))continue;
            for(int side:{-1,1}){
                auto start=site.sea(s,side*15.18,altitude(s));
                auto stop=site.sea(t,side*15.18,altitude(t));
                site.m.tube(Cable,start,stop,.61,8);
                if(k==0)continue;
                auto toe=site.deck(s,side*13.14,10.75);
                site.m.beam(Cable,start,toe,.201,.205);
                site.m.tube(BeamShadow,start,start+(stop-start).unit()*.55,.681,7);
                site.m.box(Enamel,toe,{1.74,1.32,2.04});
                if(!(k%4))site.m.box(DeckLamp,start+V{0,0,.64},{.75,.75,.51});
            }
        }
    }
}
}

Model buildCrossing(const Corridor& line,int sector){
    Model m;
    Site site{line,m,sector*640.,(sector+1)*640.};
    for(int j=0;j<40;j++){
        const double s=site.lo+j*16.;
        if(!line.across(line.chainage(s+8)))continue;
        deck(site,s);
        const bool gap=std::none_of(std::begin(spans),std::end(spans),[s](const auto& crossing){
            return s>crossing.start-36. && s<crossing.end()+36.;
        });
        if(gap && !(int(s/16)%5))pier(site,s,21.,false);
    }
    for(const auto& span:spans){
        if(span.end()<site.lo || span.start>=site.hi)continue;
        if(span.form==Form::Through){
            for(int offset:{0,130,265,440,685,850})pier(site,span.start+offset,28.,false);
            continue;
        }
        tower(site,span,span.first());
        tower(site,span,span.last());
        if(span.form==Form::Stays){
            stays(site,span);
            for(double edge:{span.start,span.end()})pier(site,edge,28.,false);
        }else suspended(site,span);
    }
    return m;
}

// Near details use the same 160 m chunks as the sleeper bed. Catenary
// is hung from the deck above, leaving the view between the trusses clear.
void rigging(Model& m,const Corridor& line,int segment){
    auto at=[&](double s,double y,double z){
        const double d=segment*160.+s;
        if(line.openSpacing<12.)return line.roadside(d).point({0,y,z});
        return line.point(d)+V{0,y,z};
    };
    double centre=line.tracks>1?6.:0.;
    const bool shortDeck=line.section(segment).structure==doubleDeck;
    for(int j=0;j<10;j++){
        const double s=16.*j;
        for(int side:{-1,1}){
            double y=centre+side*11.73;
            for(double z:{-.2,.19,.69})m.beam(Alloy,at(s,y,z),at(s+16,y,z),.055,.062);
            for(int i=0;i<16;i+=4)m.beam(BeamShadow,at(s+i,y,-.48),at(s+i,y,.74),.086,.089);
            for(double z:{-.23,.09,.36}){
                m.beam(Catwalk,at(s,y+side*.24,z),at(s+16,y+side*.24,z),.161,.122);
            }
            m.box(Enamel,at(s,y,8.37),{1.39,1.48,.24});
            m.box(DeckLamp,at(s,y,8.21),{.74,.72,.13});
            const double kerb=centre+side*(line.tracks>1?seaKerbOffset:3.62);
            // Seat the concrete on this deck. The long Bisan deck is deeper.
            const double z=shortDeck?(bridgeDeckTop-.335)*.5:-.65;
            m.beam(Pier,at(s,kerb,z),at(s+16,kerb,z),seaKerbWidth,shortDeck?-.335-bridgeDeckTop:.63);
            m.beam(BeamShadow,at(s,kerb,-.31),at(s+16,kerb,-.31),.58,.065);
        }
        for(int index=0;index<line.tracks;index++){
            auto p=[&](double x,double dy,double z){
                const double spacing=line.trackSpacing(segment*160.+s+x);
                return at(s+x,centre+(index-.5)*spacing+dy,z);
            };
            if(!(j%2)){
                m.beam(Catwalk,p(0,1.73,9.74),p(0,1.73,5.67),.15,.17);
                m.beam(Catwalk,p(0,1.73,6.38),p(0,-1.16,7.52),.127,.13);
                for(int i=0;i<6;i++)
                    m.tube(Linen,p(0,1.73,7.65+i*.13),p(0,1.73,7.71+i*.13),.179,8);
                m.beam(BeamShadow,p(0,1.73,5.67),p(0,0,5.3),.049,.055);
                m.beam(Catwalk,p(0,-.73,7.13),p(0,0,6.67),.06,.067);
            }
            const double z=j%2?6.17:6.66;
            m.beam(Iron,p(0,0,5.3),p(16,0,5.3),.034,.03);
            m.beam(Iron,p(0,0,z),p(16,0,12.83-z),.03,.026);
            m.beam(Iron,p(0,0,z),p(0,0,5.3),.022,.025);
            m.beam(Iron,p(8,0,6.415),p(8,0,5.3),.022,.025);
        }
    }
}
}
