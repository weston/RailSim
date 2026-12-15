#include "Hayabusa.h"

namespace rail {
namespace {
constexpr double cushion=1.769;

// A white cloth draped over a separate pillow. Keep the lower hem
// free of the moquette, with a crease on either side of the centre.
void cover(Model& m,bool green){
    const double w=green?.184:.164;
    auto point=[&](double y,int j){
        constexpr double x[]={-.294,-.288,-.213,-.114,-.057,-.009,.004,.014,-.004,-.011};
        constexpr double z[]={.643,.766,.819,.826,.802,.772,.718,.661,.615,.584};
        const double wrinkle=.004*std::cos(7.*y)+.004*std::sin(11.*y+.16*j);
        const double sag=y*y*(green?.021:.012);
        const double fold=y*y*y*y*(j>4?.062:.001);
        return V{x[j]+wrinkle-sag*.8-fold,w*y,z[j]-sag+(j==9?.009*std::sin(3.*y):0.)};
    };
    auto normal=[&](double y,int j){
        V along=point(y,std::min(9,j+1))-point(y,std::max(0,j-1));
        return along.cross(point(y+.05,j)-point(y-.05,j)).unit();
    };
    for(int k=-6;k<6;k++){
        const double a=k/6.,b=(k+1)/6.;
        for(int j=0;j<9;j++)
            m.smooth(Linen,point(a,j),point(a,j+1),point(b,j+1),point(b,j),
                     normal(a,j),normal(a,j+1),normal(b,j+1),normal(b,j));
        m.quad(Linen,point(a,9),point(a,9)-V{.008,0,.006},point(b,9)-V{.008,0,.006},point(b,9));
    }
}

// Two-tier luggage bay in the former 1D and 1E positions.
void cases(Model& m,double x){
    for(double z:{1.326,1.984}){
        m.box(Timber,{x,1.017,z},{.733,.946,.067});
        m.box(Silver,{x,.536,z+.025},{.737,.029,.066});
        for(int i=0;i<6;i++)m.box(Alloy,{x+.117*(i-2.5),1.02,z+.038},{.028,.933,.009});
    }
    for(double d:{-1.,1.}){
        V foot{x+.393*d,.559,1.29};
        m.tube(Silver,foot,foot+V{0,0,1.283},.023,10);
        for(double z:{1.62,2.403})
            m.tube(Silver,{foot.x,.559,z},{foot.x,1.511,z},.017,9);
        m.box(Plaster,{foot.x,1.033,1.64},{.031,.93,.666});
    }
    for(double side:{-1.,1.}){
        const double y=1.04+.226*side;
        const V center{x,y,1.672};
        upholster(m,side<0?CabSlate:CabBlue,center,{.258,.189,.266},{.051,.057,.051},false);
        for(int j=-2;j<=2;++j)
            m.box(Iron,{x+.079*j,y-.19,1.672},{.012,.009,.41});
        for(double k:{-1.,1.})m.tube(Seal,{x+.199*k,y-.161,1.389},{x+.199*k,y-.114,1.389},.032,8);
    }
}

void bulkhead(Model& m,double x,double d,bool green){
    const double center=green?0.:.25;
    const auto wood=green?CherryWood:Oak;
    m.box(wood,{x,0,3.175},{.058,3.17,.427});
    for(double k:{-1.,1.}){
        const double edge=center+k*.395;
        const double w=1.581-std::abs(edge);
        m.box(wood,{x,edge+k*w/2.,2.115},{.058,w,1.705});
        m.box(Alloy,{x-.026*d,edge,2.12},{.029,.032,1.705});
        m.box(Silver,{x-.035*d,edge+k*w/2.,1.418},{.016,w,.065});
        // Painted protection rails beside the vestibule openings.
        m.tube(Plaster,{x-.061*d,edge+.076*k,1.989},{x-.061*d,edge+.076*k,2.449},.019,9);
    }
    m.box(Iron,{x-.036*d,center,3.157},{.022,1.204,.214});
    m.box(Seal,{x-.045*d,center,3.157},{.024,1.169,.182});
}

void cornice(Model& m,const RowPlan& p,double x,double span,int k){
    const auto rim=p.green?CherryWood:Oak;
    const double y=k*1.291;
    // Downlights and a rounded wood fascia over a brushed-metal shelf.
    m.box(Plaster,{x,y,3.141},{span,.635,.054});
    m.box(Alloy,{x,y,3.173},{span-.006,.597,.016});
    m.box(rim,{x,k*.955,3.259},{span,.087,.216});
    m.box(Light,{x,k*.874,3.329},{span,.084,.018});
    m.box(Silver,{x,k*.921,3.168},{span,.042,.046});
    m.box(Linen,{x,k*1.573,1.851},{span,.021,1.003});
    m.box(rim,{x,k*1.541,2.332},{span,.057,.035});
    for(int i=0;i<p.rows;i++){
        const V at{-p.start-p.pitch*(i+.937),k*1.353,3.084};
        m.box(Silver,at,{.086,.427,.067});
        m.box(Plaster,at+V{0,k*.197,-.076},{.087,.054,.119});
        const V spot{at.x+.183,k*1.117,3.113};
        m.tube(Iron,spot,spot-V{0,0,.032},.041,9);
        m.tube(Light,spot-V{0,0,.032},spot-V{0,0,.038},.023,9);
    }
}
}

Model hayabusaSeat(bool green){
    Model m;
    const auto cloth=green?CocoaWeave:CharcoalWeave;
    const double w=green?.259:.229;
    upholster(m,cloth,{.064,0,-.064},{.233,w,.069},{.072,.044,.055},false);
    // Flared shell with a cinched waist. The light-coloured return
    // wraps all the way under the cushion into the arm supports.
    auto edge=[&](int level,int k,bool inside){
        constexpr double x[]={.272,-.121,-.19,-.232,-.261,-.281};
        constexpr double z[]={-.118,-.119,.09,.368,.65,.748};
        return V{x[level]+(level>1&&inside?.03:0),k*(w-.013),z[level]+(level<2&&inside?.043:0)};
    };
    for(int j=0;j<5;j++){
        for(bool inner:{true,false})
            m.quad(Plaster,edge(j,1,inner),edge(j+1,1,inner),edge(j+1,-1,inner),edge(j,-1,inner));
        for(int k:{-1,1})m.quad(Plaster,edge(j,k,false),edge(j,k,true),edge(j+1,k,true),edge(j+1,k,false));
    }
    upholster(m,cloth,{-.092,0,.178},{.097,w,.201},{.065,.044,.069},false);
    upholster(m,cloth,{-.144,0,.475},{.094,w,.177},{.057,.049,.073},false);
    upholster(m,cloth,{-.183,0,.665},{.093,w,.146},{.076,.047,.091},false);
    upholster(m,Linen,{-.107,0,.685},{.089,green?.181:.152,.099},{.066,.091,.084},true);
    cover(m,green);
    for(int k:{-1,1}){
        const double y=k*(w+.017);
        V base{-.102,y,-.076};
        if(green){
            upholster(m,cloth,{-.101,k*.234,.654},{.111,.041,.155},{.094,.019,.062},false);
            const V switchAt{-.073,k*.276,.656};
            m.tube(Iron,switchAt,switchAt+V{0,k*.008,0},.042,12);
            m.tube(Silver,switchAt+V{0,k*.008,0},switchAt+V{0,k*.011,0},.032,12);
            m.box(Plaster,{.033,y,-.037},{.436,.047,.388});
            upholster(m,cloth,{.032,y+.023*k,-.039},{.187,.016,.149},{.049,.012,.068},false);
            m.box(CherryWood,{.057,y,.183},{.454,.069,.072});
            m.box(Silver,{.214,y,.221},{.081,.049,.009});
        }else{
            m.beam(Plaster,base,{-.051,y,.176},.023,.071);
            upholster(m,Plaster,{.091,y,.178},{.171,.014,.031},{.02,.01,.022},false);
            m.box(Silver,{.212,y,.146},{.029,.025,.02});
        }
    }
    // Recessed reading tray with a flush latch and lower magazine sling.
    m.box(Plaster,{-.271,0,.386},{.043,.381,.286});
    m.box(Alloy,{-.294,0,.537},{.023,.082,.034});
    m.box(Iron,{-.302,0,.531},{.019,.04,.048});
    m.box(Seal,{-.209,0,.04},{.061,.329,.111});
    m.box(cloth,{-.241,0,.043},{.013,.322,.128});
    m.box(Plaster,{-.244,0,.103},{.016,.324,.013});
    return m;
}

void hayabusaSaloon(Model& m,const Spec& s,const RowPlan& p,int car,Seating* seats,bool draw){
    const double front=-p.start+.056,back=-p.back()-.056;
    const double x=(front+back)*.5,span=front-back;
    for(int k:{-1,1})cornice(m,p,x,span,k);
    m.box(Linen,{x,0,3.379},{span,1.891,.043});
    if(s.series==Series::H5)m.box(p.green?DriftIceCarpet:SnowflakeCarpet,{x,0,1.277},{span,3.154,.012});
    else if(p.green)m.box(CabSlate,{x,0,1.277},{span,3.154,.012});
    bulkhead(m,front,1,p.green);
    bulkhead(m,back,-1,p.green);
    const auto seat=draw?hayabusaSeat(p.green):Model{};
    constexpr double standard[]={-1.289,-.771,-.253,.754,1.272};
    constexpr double reserved[]={-1.239,-.615,.615,1.239};
    for(int i=0;i<p.rows;i++){
        const int mask=placesE5(car,i,p.rows);
        const double row=-p.start-(i+.5)*p.pitch;
        if(mask==0b00111)cases(m,row);
        for(int j=0;j<(p.green?4:5);j++)if(mask&(1<<j)){
            const V at{row,(p.green?reserved:standard)[j],cushion};
            if(seats)seats->push_back({at,0.});
            if(draw)m.mount(seat,{at});
            m.box(Console,{row,at.y,1.419},{.241,.189,.269});
            m.box(Alloy,{row,at.y,1.584},{.346,.393,.081});
        }
    }
}
}
