#include "CabDetail.h"
#include "Express.h"
#include "NumberPlate.h"
#include <algorithm>

namespace rail {
namespace {
double ease(double x){x=std::clamp(x,0.,1.);return x*x*(3-2*x);}
double curve(double x,double power){return std::copysign(std::pow(std::abs(x),power),x);}

// Each section is a rounded rectangle with independent roof, belt line and keel.
// t is distance back from the coupler as a fraction of the adjustable nose length.
struct Section {double roof,keel,belt,breadth,crown,power;};
Section section(const Spec& spec,double t){
    auto id=spec.bodySeries();
    double tip=1.38,cap=.165,beam=.84,flare=.67,upper=.57,step=.51,rise=.485;
    double tuck=.22,power=.575,base=.71,roof=3.81;
    switch(id){
        case Series::E956:{
            // The first two metres of the nose form a broad shield.
            // Beyond that, the longer car carries a low waist and a
            // distinctly separate canopy over the driver's instruments.
            const bool longEnd=spec.noseCm>2000;
            const double u=std::clamp(t,0.,1.);
            const double metres=u*spec.nose();
            const double round=std::pow(1.-std::pow(std::max(0.,1.-metres/.517),2),.307);
            const double shoulder=ease((metres-.423)/(longEnd?2.153:1.543));
            const double slope=ease((u-.036)/.69);
            const double cabin=longEnd?ease((u-.638)/.34):ease((u-.496)/.49);
            const double cheeks=ease((metres-.812)/2.16)*(1.-ease((u-.689)/.262));
            const double line=ease((u-.593)/.404);
            return {1.089+round*(.564+.487*slope+1.67*cabin),
                    1.089-.61*round-.189*shoulder-.04*cheeks,
                    1.089+.861*line,round*(.947+.497*shoulder+.206*ease(metres/4.85)),
                    cheeks*(longEnd?.282:.204),.621-.046*line};
        }
        case Series::E5:{
            // U38. The round coupling hatch ends in a narrow keel,
            // then two wider skirts rise around it. The canopy makes a
            // separate low hump ahead of the full-width passenger roof.
            const double u=std::clamp(t,0.,1.);
            const double cap=std::sqrt(1.-std::pow(std::max(0.,1.-u/.091),2));
            const double cheeks=ease((u-.092)/.173);
            const double ridge=ease((u-.029)/.556);
            const double waist=ease((u-.132)/.559);
            const double dome=ease((u-.399)/.273);
            const double back=ease((u-.733)/.267);
            // The projector bank faces down the line, nestled in a
            // short brow. Continue its top edge into the cab crown.
            const double brow=ease((u-.623)/.043)*(1.-ease((u-.666)/.172));
            return {1.285+cap*(.693+.371*ridge+1.112*dome+.219*back+.152*brow),
                    1.285-.753*cap-.242*cheeks,
                    1.285+.665*waist,
                    cap*(1.073+.557*cheeks+.02*waist),
                    .067*(1.-back),.743-.138*waist-.03*back};
        }
        case Series::Bullet700:case Series::Doctor:{
            // The two 700-series bodies share the same low, widening bill.
            // Its upper surface rises in two stages, with a shallow patch
            // below the headlamps and a second ramp up to the cab.
            const double u=std::clamp(t,0.,1.);
            const double bill=std::sqrt(1.-std::pow(std::max(0.,1.-u/.174),2));
            const double end=ease((u-.79)/.21);
            const double body=.448+.809*ease(u/.558)+1.743*ease((u-.311)/.689);
            const double rim=.81+1.14*ease(u/.73);
            return {.81+bill*body,.81-.52*bill,rim,
                    bill*(1.063+.545*ease(u/.311)+.042*ease((u-.513)/.395)),
                    .062*ease((u-.28)/.312)*(1.-end),
                    .872-.417*ease((u-.124)/.441)+.12*end};
        }
        case Series::Bullet800:{
            // Kyushu U001. A continuous rising arch from the low divided
            // cover to the dark visor. Only the floor flares over the wheels.
            const double u=std::clamp(t,0.,1.);
            const double round=std::sqrt(1.-std::exp(-18.*u));
            const double blend=std::max(0.,u-.666);
            const double hood=.587*round+2.49*(u-blend*blend/.668)/.833;
            const double slope=ease((u-.057)/.819);
            return {.733+hood,.733-.427*round-.016*ease(u/.482),.733+.216*round+1.001*slope,
                    std::sqrt(1.-std::exp(-30.*u))*(1.028+.622*ease(u/.493)),
                    .124*ease((u-.028)/.371)*(1.-ease((u-.671)/.29)),
                    .782-.207*ease((u-.26)/.457)};
        }
        case Series::E926:{
            // S51 has the earlier Mini face. Its tilted lamp panel
            // and windscreen rise in a single plane above a wide chin.
            const double u=std::clamp(t,0.,1.);
            const double lip=std::sqrt(1.-std::exp(-43.*u));
            const double bend=std::max(0.,u-.601);
            const double ramp=(u-bend*bend/.798)/.8005;
            return {.892+.368*lip+2.55*ramp,.892-lip*(.392+.21*ease(u/.48)),
                    .892+1.058*ease((u-.12)/.835),lip*(1.31+.34*ease(u/.562)),
                    .108*ease(u/.22)*(1.-ease((u-.65)/.29)),
                    .756-.342*ease(u/.22)+.161*ease((u-.605)/.395)};
        }
        case Series::Tsubasa400:{
            // L3 has a blunt elliptical cover, a long polished flank,
            // then a second steeper rise under the high cab windows.
            const double u=std::clamp(t,0.,1.);
            const double dome=std::sqrt(1.-std::exp(-17.81*u));
            const double rise=u-.5*std::pow(std::max(0.,u-.756),2)/.244;
            const double cab=ease((u-.405)/.52);
            return {1.339+dome*(.764+1.387*rise+.489254*cab),
                    1.339-dome*(.578+.471*ease((u-.098)/.295)),
                    1.339+.611*ease((u-.127)/.627),
                    dome*(1.253+.397*ease((u-.009)/.57)),
                    .133*ease(u/.372)*(1.-ease((u-.697)/.303)),
                    1.018-.341*ease((u-.047)/.459)-.102*ease((u-.531)/.469)};
        }
        case Series::E3:{
            // The older Tsubasa has a broad, almost flat inclined face.
            // Its windscreen follows the same rake as the lamp panel.
            const double u=std::clamp(t,0.,1.);
            const double tip=std::sqrt(1.-std::exp(-49.*u));
            const double blend=std::max(0.,u-.607);
            const double rise=(u-blend*blend/.786)/.8035;
            return {.899+.421*tip+2.49*rise,.899-tip*(.372+.237*ease(u/.447)),
                    .899+1.051*ease((u-.114)/.841),
                    tip*(1.289+.361*ease(u/.522)),
                    .121*ease(u/.211)*(1.-ease((u-.6)/.36)),
                    .772-.356*ease(u/.219)+.159*ease((u-.615)/.385)};
        }
        case Series::E8:{
            // A much longer, lower bow. The circular coupling cover
            // grows into a narrow spine that climbs into the cab roof.
            const double u=std::clamp(t,0.,1.);
            const double round=std::sqrt(1.-std::exp(-21.*u));
            const double lip=ease((u-.109)/.32);
            const double rise=.562*round+.762*ease((u-.023)/.648)+1.44*ease((u-.349)/.53);
            return {1.046+rise,1.046-round*(.563+.193*lip),1.046+.904*ease((u-.116)/.813),
                    round*(1.106+.488*lip+.056*ease((u-.615)/.34)),
                    .212*ease((u-.128)/.303)*(1.-ease((u-.668)/.258)),
                    .855-.28*ease((u-.323)/.586)};
        }
        case Series::E2:{
            const double u=std::clamp(t,0.,1.);
            const double cap=std::sqrt(1.-std::pow(std::max(0.,1.-u/.173),2));
            const double cheek=ease(u/.654);
            const double upper=.592+.694*ease(u/.702)+1.364*ease((u-.339)/.641);
            return {1.16+cap*upper,1.16-cap*(.565+.305*cheek),
                    1.16+.79*ease(u/.836),cap*(1.147+.503*cheek),
                    .159*ease((u-.308)/.374)*(1.-ease((u-.773)/.227)),.844-.269*ease((u-.381)/.437)};
        }
        case Series::E6:{
            // Komachi has a short, blunt coupling door with a horizontal
            // colour break. Behind it the narrow centre ridge stays low
            // until the steep transition into the relatively high cab.
            const double u=std::clamp(t,0.,1.);
            const double cover=std::pow(1.-std::pow(std::max(0.,1.-u/.102),2),.424);
            const double lip=ease((u-.053)/.293);
            const double top=.595+.301*ease(u/.577)+1.746*ease((u-.487)/.438);
            const double flank=ease((u-.241)/.755);
            return {1.168+top*cover,1.168-cover*(.668+.21*lip),1.168+.782*flank,
                    cover*(1.131+.448*lip+.071*ease((u-.6)/.325)),.236*ease((u-.223)/.451)*(1.-ease((u-.748)/.245)),
                    .884-.309*ease((u-.466)/.509)};
        }
        case Series::E7:{
            // A continuous incline up from the broad coupling doors.
            // Keep the shoulder low as the dark canopy rises through it.
            const double u=std::clamp(t,0.,1.);
            const double rounded=std::sqrt(1.-std::exp(-17.*u));
            const double line=ease((u-.051)/.813);
            const double ramp=std::min(.956,u);
            const double blend=std::max(0.,ramp-.585);
            const double incline=ramp-blend*blend/.742;
            const double rise=.8*std::sqrt(1.-std::exp(-12.23*u))+2.31*incline+.333*ease((u-.436)/.325);
            return {.897+rise,.897-.346*rounded-.261*ease((u-.044)/.278),
                    .897+.18*rounded+.873*line,rounded*(1.07+.58*ease(u/.618)),
                    .153*ease((u-.145)/.387)*(1.-ease((u-.749)/.251)),.842-.267*ease((u-.32)/.476)};
        }
        case Series::Bullet300:{
            // The first Nozomi has a continuous, raked wedge all the way
            // down to the skirt. There is no shelf below the windscreen.
            double u=std::clamp(t,0.,1.);
            double round=std::sqrt(1.-std::pow(std::max(0.,1.-u/.36),2));
            double hood=.49+3.32*(.73*(1.-std::pow(1.-u,1.55))+.27*std::sqrt(1.-std::pow(1.-u,6)));
            return {hood,.49-.26*round+.06*ease(u),.49+1.46*ease(u/.95),round*(1.46+.19*ease(u/.69)),
                .095*ease(u/.38)*(1.-ease((u-.77)/.23)),.64-.065*ease((u-.68)/.32)};
        }
        case Series::MaxE1:{
            // A blunt vertical leading edge and a tall, narrow upper cab
            // distinguish the original Max from the scooped E4.
            double u=std::clamp(t,0.,1.);
            if(spec.maxSet()){
                const double cap=std::sqrt(1.-std::pow(std::max(0.,1.-u/.208),2));
                const double round=std::sqrt(1.-std::pow(std::max(0.,1.-u/.267),2));
                const double ramp=(u-.5*std::pow(std::max(0.,u-.734),2)/.266)/.867;
                return {1.19+cap*(.492+2.803*ramp),1.19-cap*.9,
                    1.19+.76*ease((u-.09)/.746),round*(1.297+.353*ease(u/.565)),
                    .081*ease((u-.101)/.358)*(1.-ease((u-.741)/.259)),.488+.087*ease((u-.719)/.281)};
            }
            double round=std::sqrt(1.-std::pow(std::max(0.,1.-u/.31),2));
            double hood=1.14+round*(.645+2.675*(1.-std::pow(1.-u,1.32)));
            return {hood,1.14-round*(.767+.083*ease(u/.67)),1.14+.81*ease(u/.91),round*(1.32+.33*ease(u/.61)),
                .169*ease(u/.51)*(1.-ease((u-.74)/.26)),.524+.051*ease((u-.72)/.28)};
        }
        case Series::N700S:{
            // J1. An almost level chine wraps around the silver nose.
            // The two wings widen before the steeper central spine
            // runs up into the low, three-piece windscreen.
            double u=std::clamp(t,0.,1.);
            double cap=std::sqrt(1.-std::pow(std::max(0.,1.-u/.255),2));
            double ramp=ease((u-.344)/.655);
            double floor=1.031-cap*(.759+.058*ease(u/.356)-.076*ease((u-.68)/.32));
            double roof=1.031+.789*cap+.473*ease(u/.51)+1.517*ramp;
            return {roof,floor,1.031+.919*ease((u-.465)/.535),
                    cap*(1.479+.171*ease(u/.571)),0.,.679-.181*ease((u-.172)/.662)};
        }
        case Series::Jet500:tip=1.068;cap=.245;beam=.738;flare=.741;upper=.513;step=1.077;rise=.316;tuck=.082;power=1.013;break;
        case Series::MaxE4:{
            // On the second Max a broad, almost level shelf carries the
            // projector pods. The spine above it narrows at the glass
            // before opening out into the full height of the upper deck.
            const double u=std::clamp(t,0.,1.);
            const double cap=std::sqrt(1.-std::pow(std::max(0.,1.-u/.158),2));
            const double shelf=.565+.713*ease(u/.552);
            const double cabin=ease((u-.495)/.505);
            const double end=ease((u-.802)/.198);
            return {1.18+cap*(shelf+1.912*cabin)+(spec.maxSet()?.115*end:0.),
                    1.18-cap*(.523+.367*ease((u-.032)/.261)),
                    1.18+.77*ease((u-.08)/.853),
                    cap*(1.128+.502*ease(u/.517)+.02*end),
                    .103*ease((u-.127)/.469)*(1.-end),.793-.218*ease((u-.337)/.398)};
        }
        default:break;
    }
    double taper=std::sqrt(std::max(0.,1.-std::pow(std::max(0.,1-t/cap),2)));
    double top=tip+taper*(upper+step*ease(t/.83)+(roof-tip-upper-step)*ease((t-rise)/(1-rise)));
    double bottom=tip-taper*(base+(tip-.29-base)*ease(t/.62));
    double waist=tip+(1.95-tip)*ease(t/.95);
    double width=taper*(beam+(1.65-beam)*ease(t/flare));
    return {top,bottom,waist,width,tuck*ease((t-.43)/.32)*(1-ease((t-.78)/.22)),power+(.575-power)*ease((t-.8)/.2)};
}

// Measured from the roof centreline toward either rail. Solving for
// angle at a given height lets the sill and pinstripes meet the straight
// car sides without floating mesh overlays.
double atHeight(const Section& q,double z){
    double extent=z>q.belt?q.roof-q.belt:q.belt-q.keel;
    if(extent<.00001)return pi*.5;
    return std::acos(curve(std::clamp((z-q.belt)/extent,-1.,1.),1./q.power));
}

struct Skin {
    const Spec& spec;
    double length;
    Series id;
    explicit Skin(const Spec& s):spec(s),length(s.nose()),id(s.bodySeries()){}
    V point(const Section& s,double t,double angle)const{
        // The side panes sweep back into the shoulders. Reparameterise
        // the meridians on the existing shell so the window, gasket and
        // wiper continue to lie on exactly the same surface.
        if(id==Series::N700S && t>.446 && t<.986){
            double a=std::abs(angle);
            double wrap=ease((a-.39)/.503)*(1.-ease((a-.919)/.418));
            double u=t+.128*wrap*ease((t-.446)/.227)*(1.-ease((t-.673)/.313));
            return loft(section(spec,u),u,angle);
        }
        if(id==Series::E5 && t>.278 && t<.862){
            const double a=std::abs(angle);
            const double wrap=ease((a-.208)/.563)*(1.-ease((a-.827)/.479));
            const double u=t+.053*wrap*ease((t-.278)/.273)*(1.-ease((t-.619)/.243));
            return loft(section(spec,u),u,angle);
        }
        if((id==Series::E3 || id==Series::E926 || id==Series::E8) && t>.264 && t<.977){
            const double a=std::abs(angle);
            const double bow=ease((a-.168)/.691)*(1.-ease((a-.94)/.465));
            const double cove=ease((t-.264)/.283)*(1.-ease((t-.788)/.189));
            const double u=t+(id==Series::E3?.077:id==Series::E926?.106:.046)*bow*cove;
            return loft(section(spec,u),u,angle);
        }
        if(id==Series::E7 && t>.322 && t<.923){
            const double a=std::abs(angle);
            const double cove=ease((t-.322)/.229)*(1.-ease((t-.723)/.2));
            const double u=t+.059*cove*ease(a/.783)*(1.-ease((a-.837)/.261));
            return loft(section(spec,u),u,angle);
        }
        if(id==Series::Bullet800 && t>.338 && t<.957){
            const double a=std::abs(angle);
            const double wrap=ease((t-.338)/.203)*(1.-ease((t-.724)/.233));
            const double u=t+.069*wrap*ease((a-.155)/.606)*(1.-ease((a-.82)/.429));
            return loft(section(spec,u),u,angle);
        }
        if((id==Series::MaxE4 || id==Series::E2) && t>.439 && t<.964){
            const double a=std::abs(angle);
            const double sweep=ease((a-.217)/.538)*(1.-ease((a-.818)/.484));
            const double glass=ease((t-.439)/.308)*(1.-ease((t-.762)/.202));
            const double u=t+(id==Series::MaxE4?.047:.042)*sweep*glass;
            if(t<u)return loft(section(spec,u),u,angle);
        }
        return loft(s,t,angle);
    }
    V loft(const Section& s,double t,double angle)const{
        double z=curve(std::cos(angle),s.power),y=curve(std::sin(angle),s.power);
        const bool bill=id==Series::Doctor || id==Series::Bullet700;
        if(bill && z>.46){
            // The nearly planar cab glass sits between two much rounder
            // shoulders. Preserve the stripe heights lower on the flank.
            double flat=ease((t-.365)/.214)*(1.-ease((t-.746)/.173));
            double edge=(1.-z)/.54;
            z+=flat*.51*edge*(1.-edge)*(1.-edge);
        }
        double height=s.belt+z*(z>0?s.roof-s.belt:s.belt-s.keel);
        double narrowing=1-s.crown*z*ease(z/.27);
        if(id==Series::E5){
            // Flat apron along the underside of the coupling doors.
            // Retain the raised spine between two shallow channels.
            const double tip=1.-ease((t-.079)/.134);
            if(z<0.){
                narrowing-=.244*tip*ease(-z);
                y=std::lerp(y,curve(std::sin(angle),.252),tip);
            }else{
                const double back=ease((t-.73)/.221);
                const double shoulder=ease((t-.081)/.154)*(1.-back);
                const double lip=height-s.belt;
                narrowing+=shoulder*(.023*std::exp(-lip*lip/.063)-.197*ease(lip/.592));
                narrowing-=.23*tip*std::pow(z,1.8);
                // Keep the base of the windscreen almost flat across
                // the cab, with two radiused quarter lights at its ends.
                const double brow=ease((t-.321)/.173)*(1.-back);
                height+=brow*.563*(1.-z)*std::pow(z,3);
            }
        }
        if(id==Series::E3 || id==Series::E926){
            const double tip=1.-ease((t-.076)/.225);
            if(z<0.){
                narrowing-=.237*tip*ease(-z);
                y=std::lerp(y,curve(std::sin(angle),.269),tip);
            }
            // Sharp chine under the coloured stripe and a small
            // return around the bottom edge of the cover.
            double edge=(height-.921-.447*ease((t-.061)/.434))/.134;
            narrowing+=(.061*std::exp(-edge*edge)-.031*ease(edge))*
                ease((t-.056)/.168)*(1.-ease((t-.568)/.22));
        }
        if(id==Series::E8){
            if(z<0.){
                const double tip=1.-ease((t-.091)/.144);
                narrowing-=.2*tip*ease(-z);
                y=std::lerp(y,curve(std::sin(angle),.36),tip);
            }
            double ridge=(height-1.137-.381*ease((t-.17)/.311))/.243;
            narrowing+=(.069*std::exp(-ridge*ridge)-.043*ease(ridge))*
                ease((t-.077)/.211)*(1.-ease((t-.476)/.224));
        }
        if(id==Series::Bullet800){
            const double end=1.-ease((t-.123)/.205);
            if(z<0.){
                narrowing-=.147*end*ease(-z);
                y=std::lerp(y,curve(std::sin(angle),.243),end);
            }
            // Run a polished white chine back from the snowplough.
            const double line=(height-.622-.444*ease((t-.116)/.347))/.181;
            const double skirt=ease((t-.082)/.209)*(1.-ease((t-.519)/.366));
            narrowing+=skirt*(.072*std::exp(-line*line)-.063*ease(line*.726));
        }
        if(id==Series::E956){
            // The removable shield is almost pentagonal seen head on.
            // Flatten the bottom edge and draw in the upper corners.
            const double cap=1.-ease((t*length-.481)/1.227);
            narrowing-=cap*(z>0?.481*std::pow(z,1.44):.336*std::pow(-z,1.27));
            y=std::lerp(y,curve(std::sin(angle),z<0?.216:.381),cap);
            // Separate the narrow spine from the two ledges over the
            // running gear. A crease follows the horizontal ledge until
            // the shoulder dissolves into the passenger compartment.
            double lip=(height-1.257)/.205;
            double bulge=ease((t*length-.525)/1.904)*(1.-ease((t-.728)/.191));
            narrowing+=bulge*(.056*std::exp(-lip*lip)-.066*ease(lip-.08));
        }
        if(id==Series::Jet500){
            // A low shelf beside the coupling blends back into the
            // cylindrical casing at the top of the bogie cover.
            const double ridge=ease((t-.088)/.151)*(1.-ease((t-.398)/.311));
            double fold=(height-.987)/.173;
            narrowing+=ridge*(.067*std::exp(-fold*fold)-.039*ease(.66*fold));
        }
        if(id==Series::E6){
            const double seal=1.-ease((t-.092)/.107);
            if(z<0.){
                narrowing-=.229*seal*ease(-z);
                y=std::lerp(y,curve(std::sin(angle),.338),seal);
            }
            const double ridge=ease((t-.079)/.147)*(1.-ease((t-.589)/.175));
            const double edge=(height-1.247)/.248;
            narrowing+=ridge*(.047*std::exp(-edge*edge)-.121*ease(edge*.826));
        }
        if(id==Series::N700S){
            const double cabin=ease((t-.414)/.192)*(1.-ease((t-.835)/.159));
            const double wing=ease((t-.091)/.138)*(1.-ease((t-.526)/.257));
            const double root=ease((t-.225)/.214)*(1.-ease((t-.71)/.248));
            // Two rounded ridges beside the headlights. A narrow
            // trough runs inboard of each crest on the way to the cab.
            if(z>0.){
                const double bowl=z-.884,crest=z-.586;
                height+=wing*ease(z/.463)*ease((1.-z)/.063)*
                    (.128*std::exp(-crest*crest/.062)-.047*std::exp(-bowl*bowl/.008));
                const double ledge=height-1.846;
                narrowing+=root*(.024*std::exp(-ledge*ledge/.068)-.201*ease((ledge-.081)/.677));
                narrowing-=cabin*(.043*ease((z-.594)/.402));
                // A nearly planar centre pane and wrapped quarter windows.
                const double panel=ease((z-.706)/.193);
                y=std::lerp(y,curve(std::sin(angle),.827),panel*cabin);
                height+=cabin*panel*.719*(s.roof-height);
            }else{
                const double tip=1.-ease((t-.066)/.177);
                narrowing-=.111*tip*ease(-z);
                y=std::lerp(y,curve(std::sin(angle),.307),tip);
            }
        }
        if(id==Series::MaxE1 && spec.maxSet()){
            // A straight windscreen across the front, then a separate
            // quarter light carried around each shoulder of the cab.
            const double cabin=ease((t-.281)/.251)*(1.-ease((t-.735)/.253));
            if(z>0.){
                const double pane=ease((z-.678)/.179);
                height+=.67*cabin*pane*(s.roof-height);
                y=std::lerp(y,curve(std::sin(angle),.719),cabin*pane);
                const double crown=(height-1.414-.753*ease(t/.637))/.44;
                narrowing-=.082*ease(crown)*ease(t/.263)*(1.-ease((t-.467)/.289));
            }else{
                const double tip=1.-ease((t-.084)/.221);
                narrowing-=.211*tip*ease(-z);
                y=std::lerp(y,curve(std::sin(angle),.31),tip);
            }
        }
        if(id==Series::MaxE4){
            const double ridge=ease((t-.31)/.204)*(1.-ease((t-.773)/.175));
            const double rise=height-(2.26+.846*ease((t-.499)/.329));
            narrowing+=ridge*(.021*std::exp(-rise*rise/.028)-.192*ease(rise/.416));
            // The shoulder rolls up sharply beneath each light and
            // carries on horizontally along the base of the cab.
            const double cheek=ease((z-.21)/.47)*(1.-ease((z-.84)/.159));
            height+=.098*cheek*ease((t-.135)/.151)*(2.*ease((t-.306)/.171)-1.)*
                    (1.-ease((t-.494)/.128));
            if(z<0.)narrowing-=.273*(1.-ease((t-.107)/.121))*ease(-z);
        }
        if(id==Series::E2){
            if(z<0.)narrowing-=.303*(1.-ease((t-.096)/.133))*ease(-z);
            const double ridge=ease((t-.128)/.219)*(1.-ease((t-.606)/.273));
            const double brim=(height-1.487)/.333;
            narrowing+=ridge*(.04*std::exp(-brim*brim)-.135*ease(brim*.638));
        }
        if(id==Series::E7){
            // Convex rim above the copper line, then a gently concave
            // cheek. Pull in both lower corners of the access cover.
            double rim=height-1.187-.291*ease(t/.56);
            double ridge=ease((t-.081)/.166)*(1.-ease((t-.593)/.274));
            narrowing+=ridge*(.048*std::exp(-rim*rim/.083)-.082*ease(rim/.612));
            if(z<0.){
                const double end=1.-ease((t-.072)/.177);
                narrowing-=.252*end*ease(-z);
                // Return the lower lip up around the central cut-out.
                height+=.113*end*ease(t/.041)*ease(-z)*(1.-ease(std::abs(y)/.383));
            }
        }
        if(bill){
            // Follow a broad shoulder over the wheel arches. Keep its
            // crease below the light clusters and wrap it up the cheeks.
            const double shoulder=height-1.046-.667*ease(t/.6);
            const double ridge=ease((t-.141)/.217)*(1.-ease((t-.588)/.336));
            narrowing+=ridge*(.021*std::exp(-shoulder*shoulder/.047)-.194*ease((shoulder-.017)/.539));
        }
        if(id==Series::Tsubasa400){
            const double skirt=ease((t-.092)/.108)*(1.-ease((t-.551)/.397));
            const double lip=height-1.036;
            narrowing-=skirt*(.154*std::exp(-lip*lip/.058)+.04*ease((1.-height)/.598));
            if(z>0.){
                const double glass=ease((t-.291)/.298)*(1.-ease((t-.766)/.224));
                height+=glass*ease((z-.647)/.28)*.668*(s.roof-height);
            }
        }
        double beam=s.breadth*narrowing;
        // The running gear occupies a wider section than the upper fairing.
        // Form a low shoulder, behind the coupling cover, around each truck.
        {
            const bool round=id==Series::Jet500;
            double x=length*t;
            double seat=ease((x-.934)/2.754)*(1.-ease((x-6.39)/2.77))*(1.-ease((t-.683)/.241));
            double low=seat*(1.-ease((height-.69)/(round?.819:1.04)));
            double margin=(round?1.336:1.51)*1.65/spec.halfWidth()-beam;
            double spread=.5*(margin+std::sqrt(margin*margin+.002));
            beam+=spread*low;
            y=std::lerp(y,curve(std::sin(angle),round?.354:.315),low);
            height=std::lerp(height,.254+(s.belt-.254)*(1.+z),seat*ease(-z));
        }
        double width=beam*y;
        // Blend to the roof, vertical flank and returned sill in bodyProfile.
        if(t>.758){
            double top=s.roof-.36,sill=s.keel+.98;
            double h=height>top?(height-top)/.36:height<sill?(sill-height)/.98:0.;
            const bool arched=id==Series::Jet500 || id==Series::E6;
            const double exponent=arched && height>top?.5:1./6.;
            double edge=std::abs(y)<.0001?0.:1.65*std::pow(std::max(0.,1.-h*h),exponent);
            double start=arched?.792+.053*ease(z):.758+.087*ease(z);
            width=std::lerp(width,std::copysign(edge,y),ease((t-start)/(1.-start)));
        }
        if(id==Series::Jet500 || id==Series::E6 || id==Series::E5 || id==Series::E8 || id==Series::E956){
            const double fair=ease((t*length-1.647)/1.776)*(1.-ease((t*length-6.57)/1.79))*
                              (1.-ease((t-.793)/.207));
            const double cover=1.65*(id==Series::Jet500?1.342:1.356)/spec.halfWidth();
            const double lip=ease((height-.239)/.147)*(1.-ease((height-.574)/.736));
            double distance=cover-std::abs(width);
            double smooth=.5*(distance+std::sqrt(distance*distance+.011));
            width+=std::copysign(smooth*fair*lip,width);
        }
        return {-length*t,width,height};
    }
    V point(double t,double angle)const{return point(section(spec,t),t,angle);}
    V normal(double t,double a)const{
        if(t<.001)return {1,0,0};
        V across=point(t,a+.0001)-point(t,a-.0001);
        return across.cross(point(t+.0001,a)-point(t-.0001,a)).unit();
    }
    V raised(double t,double a,double h)const{return point(t,a)+normal(t,a)*h;}
};

struct Cab {
    int first,last;
    double front,back,bow;
    double width(double t)const{
        double v=std::clamp((t*100-first)/(last-first),0.,1.);
        return std::lerp(front,back,v)+bow*2.*std::sqrt(v*(1.-v));
    }
};
Cab windshield(const Spec& s){
    auto id=s.bodySeries();
    if(id==Series::E956)return s.noseCm>2000?Cab{74,94,.63,.487,.116}:Cab{65,92,.748,.551,.178};
    switch(id){
        case Series::E5:       return {47,63,.377,.421,.244};
        case Series::E6:       return {65,89,.522,.438,.217};
        case Series::E7:       return {46,71,.526,.545,.187};
        case Series::N700S:    return {55,78,.583,.582,.329};
        case Series::Doctor:
        case Series::Bullet700:return {61,78,.757,.482,.247};
        case Series::Bullet300:return {46,84,.79,.715,.112};
        case Series::MaxE1:    return s.maxSet()?Cab{49,75,.873,.886,.084}:Cab{48,76,.69,.59,.128};
        case Series::Jet500:   return {53,87,.637,.413,.307};
        case Series::MaxE4:    return {61,75,.473,.543,.204};
        case Series::Bullet800:return {47,73,.568,.543,.207};
        case Series::E8:       return {52,78,.557,.431,.313};
        case Series::Tsubasa400:return {54,77,.685,.609,.167};
        case Series::E3:       return {48,75,.781,.643,.165};
        case Series::E926:     return {46,75,.744,.607,.174};
        case Series::E2:       return {54,72,.644,.591,.139};
        default:               return {61,84,.4,.4,.2};
    }
}

// A cross-section has three independent paint boundaries. The sampling
// follows these curves instead of crossing them, so even the thin lower
// line stays continuous as the viewing distance changes.
struct Meridians {
    double glass,cap,edge,belt,sill,pin,hem;
    Surface roof,trim,cheek,band,gap,fine,bottom;
    double chin=0.,shoulder=0.;
    bool silver=false,narrowPost=false;
    double post=0.;
    double arc(int k,double power)const{
        double angle;
        int j=std::abs(k);
        // At the waist an equal angle step can span a quarter of a metre.
        // Keep the sloping paint boundaries but sample evenly in height.
        auto flank=[&](double a,double b,double f){
            if(chin==0. || f==1.)return std::lerp(a,b,f);
            double z=std::lerp(curve(std::cos(a),power),curve(std::cos(b),power),f);
            return std::acos(curve(z,1./power));
        };
        if(post>0. && j<=7)angle=post*std::pow(j/7.,.94/power);
        else if(post>0. && j<=10)angle=std::lerp(post+.036,glass,(j-8)/2.);
        else if(j<=10)angle=glass*std::pow(narrowPost && j==8?.754:j/10.,.94/power);
        else if(j==11)angle=glass+.021;
        else if(j<=14)angle=std::lerp(glass+.021,cap,(j-11)/3.);
        else if(j<=16)angle=std::lerp(cap,edge,(j-14)/2.);
        else if(j<=23)angle=flank(edge,belt,(j-16)/7.);
        else if(j<=25)angle=flank(belt,sill,(j-23)/2.);
        else if(j<=27)angle=flank(sill,pin,(j-25)/2.);
        else if(j==28)angle=hem;
        else if(chin>0. && j<=34)angle=flank(hem,shoulder,(j-28)/6.);
        else if(chin>0. && j<=40)angle=std::lerp(shoulder,chin,(j-34)/6.);
        else if(chin>0.)angle=std::lerp(chin,pi,(j-40)/8.);
        else angle=std::lerp(hem,pi,(j-28)/20.);
        return k<0?-angle:angle;
    }
    Surface color(int j)const{
        if(post>0. && j>=7 && j<14)return j==7?Safflower:Body;
        if(silver && j>=40)return Zinc;
        return j<14?roof:j<16?trim:j<23?cheek:j<25?band:j<27?gap:j==27?fine:bottom;
    }
};

Meridians paint(const Skin& skin,const Cab& cab,double t,const Section& q){
    using enum Series;
    const auto id=skin.id;
    auto level=[&](double z){return atHeight(q,z);};
    const bool yellow=id==Doctor,dual=yellow||id==Bullet700||id==N700S;
    Surface base=dual||id==Bullet800||id==Bullet300?Paint:Body;
    Meridians p{cab.width(t),1.013,1.089,1.531,1.572,1.73,1.764,base,base,base,base,base,base,base};
    auto belt=[&](double z,double thickness,Surface color){
        p.belt=level(z+thickness*.5);
        p.sill=level(z-thickness*.5);
        p.band=thickness>.0002?color:p.cheek;
    };
    auto pinstripe=[&](double z,double thickness,Surface color){
        p.pin=level(z+thickness*.5);
        p.hem=level(z-thickness*.5);
        p.fine=thickness>.0002?color:p.gap;
    };
    if(id==E956){
        // Silver shell, midnight canopy and a tapered turquoise accent
        // over the nose. The two sides meet on the top centreline.
        const bool stretched=skin.length>20.;
        p.roof=Paint;p.trim=Paint;p.cheek=Paint;
        p.band=Paint;p.gap=Paint;p.fine=Paint;p.bottom=Paint;
        const double start=stretched?.384:.316,split=stretched?.689:.602;
        const double flare=ease((t-start)/(split-start));
        if(t>start && t<split){
            p.roof=Stripe;
            p.cap=.044+.304*flare;
        }else if(t>=split){
            p.roof=Body;
            const double spread=ease((t-split)/(stretched?.095:.107));
            p.cap=.458+.573*spread-.303*ease((t-.925)/.075);
        }
        p.edge=p.cap+.045;
        p.chin=2.579;
    }else if(id==Bullet300){
        const double tip=ease((t-.622)/.244),flare=ease((t-.657)/.208);
        belt(1.536+.43*tip,.058*ease((t-.622)/.131),Stripe);
        pinstripe(1.521+.182*flare,.358*flare,Stripe);
        p.chin=2.563;
    }else if(id==MaxE1 && skin.spec.maxSet()){
        // M1 in the original silver mist and white. The thin green belt
        // stops below the quarter light, just ahead of the crew hatch.
        if(t>=.28)p.roof=Paint;
        p.cap=std::lerp(.063,level(2.589-.428*ease((t-.372)/.603)),ease((t-.273)/.082));
        p.edge=p.cap+.0017;
        if(t>.453)belt(2.0045,.109,t>.969?Stripe:Body);
        p.chin=2.567;
        p.narrowPost=true;
    }else if(id==MaxE1){
        // The blue-grey cap wraps around the windows, its lower edge
        // rising to the high roof above the first row of double glazing.
        double u=ease((t-.36)/.606);
        if(t>=.30)p.roof=Paint;
        p.cap=std::lerp(.073,level(2.78+.994*u),ease((t-.292)/.058));
        p.edge=p.cap+.045;
        if(t>.41)belt(1.971+.0035*u,.169*ease((t-.708)/.209),Stripe);
        p.chin=2.567;
    }else if(id==N700S){
        p.narrowPost=true;
        double v=ease((t-.713)/.287);
        double width=std::clamp((t-.596)/.261,0.,1.);
        belt(2.043-.154*v,.258*width,Stripe);
        pinstripe(1.72-.079*v,.058*ease((t-.826)/.152),Stripe);
        if(t<.596){
            double r=ease((t-.461)/.135);
            p.belt=std::lerp(1.133,p.belt,r);
            p.sill=std::lerp(1.157,p.sill,r);
        }
        if(t<.826){
            double r=ease((t-.506)/.32);
            p.pin=std::lerp(1.194,p.pin,r);
            p.hem=std::lerp(1.22,p.hem,r);
        }
        p.chin=level(1.031-.553*ease((t-.456)/.391));
        if(t<.06)p.chin=pi*.5;
        p.silver=t<.91;
        if(skin.spec.series==Kamome){
            // Y1's vermilion apron rises to the coupling cover.
            // A single fine line sweeps up the white cheek.
            const double rise=ease((t-.589)/.391);
            // The lower wing and the wrapped windshield deform the
            // cross section. Find the stripe on the finished surface.
            auto line=[&](double z){
                double lo=1.05,hi=2.21;
                for(int n=0;n<18;n++){
                    double a=(lo+hi)*.5;
                    if(skin.point(q,t,a).z>z)lo=a;
                    else hi=a;
                }
                return (lo+hi)*.5;
            };
            p.belt=line(1.602+.211*rise);
            p.sill=line(1.56+.211*rise);
            p.band=t>.445?Stripe:Paint;
            p.hem=level(1.27-.123*(1.-ease((t-.077)/.498)));
            p.pin=(p.hem+p.sill)*.5;
            p.fine=Paint;p.bottom=Body;p.silver=false;
            p.chin=0.;
            if(t>=.532){
                p.cap=.723-.643*ease((t-.759)/.203);
                if(t<.955)p.roof=Seal;
            }
        }
    }else if(skin.spec.series==RailStar){
        // On an E set the dark visor sweeps forward around the twin
        // headlamps. The amber ribbon begins at the first saloon window.
        p.narrowPost=true;
        if(t>=.399 && t<.836){
            double u=std::clamp((t-.394)/.207,.0,1.);
            double taper=std::sqrt(std::max(0.,u*(2.-u)));
            const double fade=1.-ease((t-.79)/.053);
            p.cap=std::max(t>=.61 && t<=.78?p.glass+.048:.096,(.061+.729*taper)*fade);
            p.roof=CabSlate;
        }
        p.chin=std::lerp(1.584,2.762,ease((t-.171)/.369));
        p.silver=t<.54;
    }else if(dual){
        p.narrowPost=true;
        // The two converging points don't have the same start or sweep.
        double sweep=ease((t-.481)/.403);
        belt(2.027-.138*sweep,.258*ease((t-.531)/.221),Stripe);
        pinstripe(1.771-.13*sweep,.058*ease((t-.622)/.193),Stripe);
        if(t<.531){
            double v=ease((t-.401)/.13);
            p.belt=std::lerp(1.154,p.belt,v);p.sill=std::lerp(1.238,p.sill,v);
        }
        if(t<.622){
            double v=ease((t-.484)/.138);
            p.pin=std::lerp(1.318,p.pin,v);p.hem=std::lerp(1.367,p.hem,v);
        }
        if(!yellow){
            // Give the lower fairing its own longitudinal mesh line. The
            // chin and the pinstripe previously shared one vertex, making
            // it jump up a metre at the point where the blue line starts.
            p.chin=std::lerp(1.584,2.762,ease((t-.171)/.369));
            p.silver=t<.54;
        }else p.chin=2.48;
    }else if(id==E5 || id==E2 || id==MaxE4){
        p.narrowPost=true;
        if(id==E2){
            // Continue the visor smoothly past the headlight recess.
            auto d=std::clamp((t-.72)/.09,0.,1.);
            p.glass-=.297*(.71*d+.29*d*d*d*d);
        }
        bool green=id==E5;
        if(green && t>.63){
            // Run the visor as a single continuous outside edge right
            // around the light housing. A change in the number of dark
            // panels here would leave jagged spurs above the side panes.
            const double u=std::clamp((t-.63)/.057,0.,1.);
            p.glass=.421-.151*ease(u)-.043*u;
        }
        p.roof=p.trim=p.cheek=green?Paint:Body;
        p.bottom=p.gap=p.fine=green?Body:Paint;
        double depth=green?.088*ease((t-.246)/.295):.062+.026*ease((t-.123)/.213);
        double start=id==E2?1.16:1.18;
        if(id==MaxE4)depth=.107+.071*ease(t/.614)-.09*ease((t-.79)/.21);
        if(!green){
            // Leave room for both edges of the stripe on the first
            // ring. It is only a few centimetres above the coupler.
            p.cap=.573+.44*ease(t/.047);
            p.edge=p.cap+.076;
        }
        double z=green?1.285+.709*ease((t-.116)/.566):std::lerp(start,1.994,ease((t-.076)/.813));
        belt(z,depth,Stripe);
        if(green && depth<.0002)p.band=Paint;
    }else if(id==E926){
        // Three ivory breaks across the lower end of the red bib.
        // Use the ring boundaries for crisp edges at every distance.
        if(t<.46){
            const double width=.889+.224*ease((t-.133)/.331);
            p.cap=std::asin(curve(std::min(.882,width/(q.breadth*(1.-q.crown)+.001)),1./q.power));
            p.glass=p.cap*.77;
            p.edge=p.cap+.076;
            if(t>=.185 || (t>.107 && t<.122) || (t>.132 && t<.146) || (t>.157 && t<.177))
                p.roof=Paint;
        }else p.narrowPost=true;
    }else if(id==Tsubasa400){
        // The silver nose remains uninterrupted below the cab. At the
        // shoulder a charcoal ribbon and a fine green line open out.
        const double flare=ease((t-.748)/.232);
        belt(2.657-.033*flare,1.172*flare,Paint);
        pinstripe(2.657-.663*flare,.088*flare,Stripe);
        if(t>.511 && t<.812)p.roof=Seal;
        p.narrowPost=true;
    }else if(id==E3){
        // The white spear wraps around the quarter glass. Its inside
        // edge runs all the way up the cab on a painted window post.
        const double sweep=ease((t-.738)/.155);
        const double stripe=.386+.934*std::exp(-std::max(0.,t-.128)/.051)-.069*sweep;
        const bool spear=t>=.128 && t<.887;
        p.roof=Paint;
        const double opening=ease((t-.128)/.018)*(1.-sweep);
        const double rim=1.259+2.376*std::max(0.,t-.112);
        p.cap=std::max(stripe+.104,std::lerp(stripe+.104,level(rim),opening));
        p.edge=std::lerp(p.cap+.095,level(rim-.077),opening);
        if(t<.128){p.cap=1.269;p.edge=1.336;}
        p.trim=spear?Safflower:Paint;
        p.cheek=Paint;
        if(spear){
            p.post=stripe;
            p.glass=std::clamp(p.glass,stripe+.048,p.cap-.043);
        }
        const double height=.909+2.356*ease((t-.116)/.874)
                            -.234*ease((t-.379)/.23)*(1.-ease((t-.729)/.271));
        belt(height,.029+.081*ease((t-.096)/.716),t>.71?Stripe:Safflower);
        p.chin=2.524;
    }else if(id==E8){
        const double rise=ease((t-.155)/.765);
        const double gold=.059+.051*rise;
        p.roof=Paint;
        p.trim=Stripe;
        p.cap=level(1.046+2.219*rise+gold*.5);
        p.edge=level(1.046+2.219*rise-gold*.5);
        p.chin=2.534;
        p.narrowPost=true;
    }else if(id==E6 || id==E7 || id==Jet500){
        p.roof=id==Jet500?Stripe:Paint;
        double back=ease((t-.713)/.287);
        if(id==Jet500){
            // The grey graphite cap curls around the jet's cockpit.
            p.cap=.536+.345*ease(t/.313);
            p.cap*=1.-.943*ease((t-.835)/.165);
            p.trim=p.roof;
            p.edge=p.cap+.026;
        }else if(id==E6){
            const double trace=ease((t-.125)/.465);
            p.cap=1.571-.891*trace;
            p.edge=p.cap+.015+.231*trace;
            p.trim=Stripe;
        }else if(id==E7){
            // The blue goes all the way around the coupling cover to
            // the lower edge of the copper band. The copper sweeps
            // upwards in front of the lamp, leaving an ivory wedge.
            const double u=std::max(0.,t-.051);
            const double rake=1.105+.439*(1.-std::exp(-u/.078))+u*2.522;
            const double blend=ease((t-.145)/.37);
            p.cap=std::lerp(level(rake+.126),.619+.21*ease((t-.296)/.461),blend);
            p.edge=std::lerp(level(rake-.046),p.cap+.127,blend);
            p.trim=t<.051?Paint:Stripe;
            if(t>.71){
                double top=std::clamp((t-.71)/.132,0.,1.);
                p.glass=.545*std::sqrt(1.-top*top);
            }
        }
        if(id!=Jet500){
            p.cap=std::lerp(p.cap,level(3.32),back);
            p.edge=std::lerp(p.edge,level(3.185),back);
        }
        if(id==E7){
            const double u=ease((t-.581)/.419);
            belt(1.014+.172*ease(t/.473)+.627*u,.234-.128*u,t<.051?Paint:Stripe);
            if(t<.067)p.cheek=p.trim;
            pinstripe(.61+1.031*ease((t-.411)/.589),.058*ease((t-.808)/.184),Paint);
        }else if(id==E6){
            double u=ease((t-.109)/.272)*(1.-ease((t-.561)/.236));
            p.cheek=u>.001?Paint:Body;
            p.belt=p.edge+.381*u;
            p.sill=p.belt+.02;
            p.chin=2.52;
        }
    }else if(id==Bullet800){
        // On the original U sets a single line ends below the cab.
        // The black visor wraps down outside both quarter windows.
        const double span=.643+.366*ease((t-.47)/.126)-.162*ease((t-.684)/.164);
        p.cap=span*(1.-ease((t-.864)/.074));
        p.edge=p.cap+.056;
        if(t>=.47 && t<.94)p.roof=Seal;
        belt(1.829,.073*ease((t-.499)/.037),Stripe);
        pinstripe(1.746,0.,Stripe);
        p.narrowPost=true;
    }
    if(id==Jet500 && t>.712){
        double u=std::min(1.,(t-.712)/.245);
        double flare=std::sqrt(u*(2.-u));
        belt(2.64+.058*(1.-u),1.14*flare,Paint);
        pinstripe(1.986,.088*ease(u),Stripe);
    }
    // Keep every meridian strictly ordered, even on a shortened nose or
    // where a pair of ribbons comes to a point just under the windscreen.
    if(t<cab.first*.01 || t>cab.last*.01)
        p.glass=std::max(.028,std::min(p.glass,p.cap-.052));
    p.cap=std::clamp(p.cap,p.glass+.038,1.80);
    // At the waist of M1 a fraction of a degree spans the white line.
    const bool mist=id==MaxE1 && skin.spec.maxSet();
    p.edge=std::clamp(p.edge,p.cap+(mist?.001:.011),1.94);
    p.belt=std::clamp(p.belt,p.edge+(mist?.001:.014),2.22);
    p.sill=std::clamp(p.sill,p.belt+(skin.spec.series==Kamome?.00008:.002),2.37);
    p.pin=std::clamp(p.pin,p.sill+.009,2.59);
    p.hem=std::clamp(p.hem,p.pin+.002,2.712);
    if(p.chin>0.){
        double v=id==N700S?0.:ease((t-.54)/.2);
        p.chin=std::lerp(std::max(p.hem+.28,p.chin),std::lerp(p.hem,pi,.6),v);
        p.shoulder=std::lerp(std::min(std::max(1.615,p.hem+.095),p.chin-.115),std::lerp(p.hem,pi,.3),v);
    }
    return p;
}

// Sample the two tangents at a fixed station and meridian. The adaptive
// spacing changes quickly beside the windscreen and the tips of ribbons.
// Deriving a normal from those long, skewed triangles kinks highlights.
// Mirror one half of the cross section to keep the sampling cost bounded.
constexpr int segments=96;
// A hatch seam is a curve on the skin. Give each meridian its own
// station there so the rim and moving halves share identical vertices.
constexpr int hatchRing=10;
double hatchStation(Series id,double angle){
    double side=std::abs(std::sin(angle));
    if(id==Series::MaxE4)return .091-.038*side*side;
    return id==Series::E5?.089-.026*side*side:.107-.014*side;
}
struct Ring {
    Meridians scheme;
    V p[segments];
    V normal[segments];
    void sample(const Skin& s,const Cab& cab,int i,bool hatch){
        // Shorten the first few slabs to round off the coupler cover.
        double t=i<16?.16*std::pow(i/16.,2)*(2.-i/16.):i*.01;
        if(s.id==Series::E956 && i<16)t=.16*std::pow(i/16.,2.8)*(2.8-1.8*i/16.);
        auto q=section(s.spec,t);
        scheme=paint(s,cab,t,q);
        constexpr double dt=.00013,da=.0021;
        auto prev=section(s.spec,std::max(0.,t-dt)),next=section(s.spec,std::min(1.,t+dt));
        for(int j=0;j<=segments/2;j++){
            double a=scheme.arc(j-48,q.power);
            double u=t;
            if(hatch && i<16){
                constexpr double r=hatchRing/16.,join=.16*r*r*(2.-r);
                double seam=hatchStation(s.id,a);
                u=i<=hatchRing?seam*t/join:std::lerp(seam,.16,(t-join)/(.16-join));
            }
            p[j]=u==t?s.point(q,t,a):s.point(u,a);
            if(!i && s.id==Series::E8){
                p[j].z+=std::clamp(j-33,-1,1)*.0295;
            }
            if(!i && s.id==Series::E3){
                p[j].z+=std::clamp(j-24,-1,1)*.0145;
            }
            if(!i && (s.id==Series::MaxE4 || s.id==Series::E2)){
                // Finish the colour break on a tiny vertical line at
                // the tip. A single apex pinches the ribbon to a point.
                p[j].z+=std::clamp(j-24,-1,1)*(s.id==Series::MaxE4?.0535:.031);
            }
            if(!i)normal[j]={1,0,0};
            else if(u!=t)normal[j]=s.normal(u,a);
            else{
                V across=s.point(q,t,a+da)-s.point(q,t,a-da);
                V along=i==100?V{-1,0,0}:s.point(next,t+dt,a)-s.point(prev,t-dt,a);
                normal[j]=across.cross(along).unit();
            }
            if(!j||j==segments/2){
                p[j].y=0.;
                normal[j].y=0.;
                normal[j]=normal[j].unit();
            }else{
                p[segments-j]={p[j].x,-p[j].y,p[j].z};
                normal[segments-j]={normal[j].x,-normal[j].y,normal[j].z};
            }
        }
    }
};
void hatchEdge(Model& body,Model& leaf,const Ring& a,const Ring& b,int j,int k,bool rim,bool first,double center){
    auto inside=[](const Ring& ring,int i){return ring.p[i]-ring.normal[i]*.029;};
    V p=inside(a,j),q=inside(a,k),r=inside(b,k),s=inside(b,j);
    if(first)leaf.triangle(Iron,p,s,r);
    else leaf.smooth(Iron,p,s,r,q,a.normal[j]*-1,b.normal[j]*-1,b.normal[k]*-1,a.normal[k]*-1);
    if(j==0 || j==48)leaf.quad(Seal,a.p[j],b.p[j],s,p);
    if(k==0 || k==48)leaf.quad(Seal,a.p[k],q,r,b.p[k]);
    if(!rim)return;
    leaf.quad(Seal,b.p[j],b.p[k],r,s);
    // Rolled lip, weather seal and recessed end bulkhead. Leave a
    // pocket between the liner and outer shell for the sliding cover.
    auto ring=[&](V v,double setback,double scale){
        return V{v.x-setback,v.y*scale,center+(v.z-center)*scale};
    };
    auto back=[&](V v){auto w=ring(v,0,.907);w.x=-2.644;return w;};
    V c=ring(b.p[j],.026,.971),d=ring(b.p[k],.026,.971);
    V e=ring(c,.048,.936),f=ring(d,.048,.936);
    body.quad(Seal,b.p[j],c,d,b.p[k]);
    body.quad(Iron,c,e,f,d);
    body.quad(Rubber,e,back(b.p[j]),back(b.p[k]),f);
    body.triangle(Seal,{-2.644,0,center},back(b.p[k]),back(b.p[j]));
}

void panels(Model& m,const Skin& skin,const Cab& cab,Doors* hatch){
    const auto id=skin.id;
    const bool mist=id==Series::E956 || id==Series::E5 || id==Series::E6 || id==Series::E7 || id==Series::E8;
    const Surface liner=mist?CabMist:id==Series::Jet500?CabSlate:linearSpeedometer(skin.spec)?Console:Alloy;
    Ring rings[2];
    rings[0].sample(skin,cab,0,hatch);
    for(int i=0;i<100;i++){
        auto& a=rings[i%2];auto& b=rings[(i+1)%2];
        b.sample(skin,cab,i+1,hatch);
        for(int j=0;j<segments;j++){
            int k=(j+1)%segments,lat=j<48?47-j:j-48;
            Surface s=a.scheme.color(lat);
            // At the sill the outer rings fan out into the quarter panes.
            // Keep the red between the two front posts on the final strip.
            if(id==Series::E926 && i+1==cab.first && lat>=7)s=Body;
            const bool cover=hatch && i<hatchRing;
            Model& target=cover?(*hatch)[j<48?0:1]:m;
            if(cover)hatchEdge(m,target,a,b,j,k,i+1==hatchRing,!i,id==Series::E5?1.285:1.168);
            // The 500's two lamp banks share the lower edge of a single
            // dark visor. The windscreen itself starts above the lights.
            if(id==Series::Jet500 && i>=45 && i<cab.first && lat<14)s=Seal;
            if(id==Series::E2 && i>=cab.last && i<81 && lat<11)s=Seal;
            if(id==Series::E5 && i>=cab.last && i<68 && lat<11)s=Seal;
            if(id==Series::E7 && i>=cab.last && i<84 && lat<11)s=Seal;
            if(i>=cab.first && i<cab.last && lat<=10){
                bool quarter=(lat==7 && (a.scheme.narrowPost || id==Series::E7)) ||
                    (lat==8 && ((id==Series::MaxE1 && !a.scheme.narrowPost) || id==Series::Bullet300));
                s=i==cab.first||i==cab.last-1||lat==10||quarter?Seal:Glazing;
                if(quarter && id==Series::MaxE1 && a.scheme.narrowPost)s=Paint;
                if(a.scheme.post>0. && lat==7)s=Safflower;
            }
            // Insulate the cab from the outside paint. The inner window
            // trim is also the backing plate for roof-mounted lamps.
            if(i>=cab.first-4 && lat<29 && s!=Glazing){
                const bool edge=i>=cab.first && i<cab.last;
                // Only the narrow meridian follows the window itself.
                // The next spans a variable angle to reach the paint
                // boundary and would leave a conspicuous triangular fin.
                Surface mat=edge && lat<11?Rubber:liner;
                auto lining=[](const Ring& r,int h){return r.p[h]-r.normal[h]*.031;};
                m.smooth(mat,lining(a,j),lining(b,j),lining(b,k),lining(a,k),
                    a.normal[j]*-1.,b.normal[j]*-1.,b.normal[k]*-1.,a.normal[k]*-1.);
            }
            if(i==0 && (a.p[j]-a.p[k]).norm()<.00001){
                target.triangle(s,a.p[j],b.p[k],b.p[j]);
                // The three normal samples converge to one point at the
                // tip. A flat fan leaves a faceted spot in reflected sky.
                auto& vertices=target.meshes.at(s).vertices;
                size_t n=vertices.size()-3;
                for(auto normal:{a.normal[j],b.normal[k],b.normal[j]}){
                    auto& v=vertices[n++];
                    v.nx=float(normal.x);v.ny=float(normal.y);v.nz=float(normal.z);
                }
            }else target.smooth(s,a.p[j],a.p[k],b.p[k],b.p[j],a.normal[j],a.normal[k],b.normal[k],b.normal[j]);
            if(s==Safflower){
                // The lower stripe reaches gold first. Retain a local
                // pigment coordinate through mirroring and installation.
                auto& v=target.meshes.at(s).vertices;
                const double offset=lat==7?62.:lat<16?48.:31.;
                for(int n=0;n<4;n++)
                    v[v.size()-1-n].u=float(ease((i+(n<2)-offset)/40.));
            }
        }
    }
}

// Continuous narrow trim. Adjacent segments share a mitre instead of
// drawing an entire capped cylinder for every few centimetres of seam.
template<class Curve>
void bead(Model& m,Surface mat,int steps,double width,Curve point){
    auto pair=[&](int i){
        auto [p,n]=point(i/double(steps));
        V direction=point(std::min(steps,i+1)/double(steps)).first-point(std::max(0,i-1)/double(steps)).first;
        V across=direction.cross(n).unit()*(width*.5);
        return std::pair{p-across,p+across};
    };
    auto edge=pair(0);
    for(int i=1;i<=steps;i++){
        auto next=pair(i);
        m.quad(mat,edge.first,edge.second,next.second,next.first);
        edge=next;
    }
}
void joints(Model& m,const Skin& s,const Cab& cab,Doors* hatch){
    auto seam=[&](double t,double angle,double height=.0055){
        auto n=s.normal(t,angle);
        return std::pair{s.point(t,angle)+n*height,n};
    };
    if(s.id==Series::Bullet300 || (s.id==Series::MaxE1 && !s.spec.maxSet())){
        bead(m,Seal,36,.05,[&](double u){return seam(std::lerp(cab.first,cab.last,u)*.01,0.,.014);});
    }
    for(int sign:{-1,1}){
        Model& leaf=hatch?(*hatch)[sign<0?0:1]:m;
        if(s.id==Series::Bullet800){
            bead(m,Iron,66,.013,[&](double u){
                const double a=pi*u;
                return seam(.091-.047*std::sin(a)*std::sin(a),sign*a,.011);
            });
            bead(m,Alloy,32,.011,[&](double u){return seam(.091*u*u,sign>0?0.:pi,.012);});
        }else if(s.id==Series::N700S){
            // The pale access seam dips between the swept lamp
            // recesses. Two flush catches sit low in the silver chin.
            bead(m,Alloy,68,.009,[&](double u){
                const double a=u*pi;
                return seam(.062+.03*std::sin(a)*std::sin(a),sign*a,.006);
            });
            auto [p,n]=seam(.031,sign*2.54,.004);
            m.tube(Seal,p-n*.008,p+n*.009,.041,16);
            m.tube(Alloy,p+n*.009,p+n*.012,.027,12);
            m.tube(Iron,p+n*.012,p+n*.019,.016,6);
        }else if(s.id==Series::E5){
            // Top hinge, two leaves and the wide rubber seal round a
            // shield-shaped recess. Both halves meet under the keel.
            bead(m,Seal,78,.016,[&](double u){
                const double a=pi*u;
                return seam(hatchStation(s.id,a),sign*a,.014);
            });
            bead(leaf,Iron,38,.009,[&](double u){return seam(.089*u*u,sign>0?0.:pi,.013);});
            bead(m,Alloy,64,.009,[&](double u){return seam(.137,sign*pi*u,.009);});
        }else if(s.id==Series::MaxE4){
            bead(m,Rubber,82,.016,[&](double u){return seam(hatchStation(s.id,pi*u),sign*pi*u,.011);});
            // The cover divides vertically through the band. Continue
            // both halves of its centre seal over the short flat tip.
            bead(leaf,Iron,54,.009,[&](double u){return seam(.091*u*u,sign>0?0.:pi,.012);});
            if(sign>0)leaf.box(Seal,{.008,0,1.18},{.014,.008,.111});
        }else if(s.id==Series::E6 || s.id==Series::Tsubasa400){
            bead(m,Rubber,70,.022,[&](double u){return seam(hatchStation(s.id,pi*u),sign*pi*u,.015);});
            // Both leaves of the cover open at the centreline.
            bead(leaf,Iron,48,.011,[&](double u){return seam(.107*u*u,sign>0?0.:pi,.015);});
        }else if(s.id==Series::E956){
            bead(m,Seal,72,.027,[&](double u){
                return seam((.486+.026*std::sin(pi*u))/s.length,sign*pi*u,.024);
            });
        }else if(s.id!=Series::Bullet300){
            bead(m,Iron,52,.012,[&](double u){
                double a=u*pi;
                double t=s.id==Series::Jet500?.135:
                    s.id==Series::E7?.097-.025*std::pow(std::sin(a),2):
                    s.id==Series::E2?.091-.038*std::pow(std::sin(a),2):
                    s.id==Series::E926?.096-.055*std::pow(std::sin(a),2):
                    s.id==Series::E3?.13-.066*std::pow(std::sin(a),2):
                    s.id==Series::E8?.122-.039*std::pow(std::sin(a),2):.081;
                return seam(t,sign*a,.009);
            });
            if(sign>0 && (s.id==Series::E8||s.id==Series::E3))
                bead(m,Alloy,16,.007,[&](double u){
                    const double length=s.id==Series::E3?.128:.12;
                    return seam(.002+length*u,0.,.005);
                });
        }
        if(s.id==Series::E7){
            // Pair of round service latches below the blue portion
            // of the coupling doors. Seat each ring on the rounded lip.
            const double t=.027,a=sign*2.537;
            auto [p,n]=seam(t,a,.007);
            m.tube(Silver,p-n*.008,p+n*.011,.048,16);
            m.tube(Iron,p+n*.011,p+n*.014,.033,16);
            m.tube(Alloy,p+n*.014,p+n*.018,.014,6);
        }
        bead(m,Alloy,58,.012,[&](double u){return seam(.994,sign*u*pi);});
        auto sill=[&](double t){
            return s.id==Series::E7?.706+.475*ease((t-.72)/.28):1.181-.388*(1.-ease((t-.188)/.406));
        };
        bead(m,Iron,82,.016,[&](double u){
            double t=.188+.812*u;
            return seam(t,sign*atHeight(section(s.spec,t),sill(t)),.009);
        });
        {
            // Hinges and panel breaks underneath the coupling access door.
            for(double t:{.194,.421,.641,.858}){
                double edge=atHeight(section(s.spec,t),sill(t));
                bead(m,Alloy,20,.01,[&](double u){
                    return seam(t-.018*u,sign*std::lerp(edge,2.568,u),.007);
                });
                for(double offset:{-.041,.041})bead(m,Iron,5,.023,[&](double u){
                    double k=t+(offset+.046*(u-.5))/s.length;
                    return seam(k,sign*(edge+.083),.011);
                });
            }
        }
        // A moulding proud of the leading edge of the windscreen.
        bead(m,Rubber,18,.023,[&](double u){return seam(cab.first*.01,sign*cab.front*u,.01);});
        bead(m,Seal,48,.018,[&](double u){
            double t=std::lerp(cab.first,cab.last,u)*.01;
            return seam(t,sign*(cab.width(t)+.016),.011);
        });
    }
}

// Interior weather seal, blind guide and retained fasteners. All follow
// the same curved glass edge as the exterior. No second flat windscreen.
void windowTrim(Model& m,const Skin& s,const Cab& cab){
    if(linearSpeedometer(s.spec))return;
    const double back=cab.last*.01;
    auto inside=[&](double t,double a,double d){
        auto n=s.normal(t,a)*-1.;
        return std::pair{s.point(t,a)+n*d,n};
    };
    for(int k:{-1,1}){
        bead(m,Alloy,20,.009,[&](double u){
            const double t=back+.003;
            return inside(t,k*u*cab.back,.041);
        });
        bead(m,Iron,38,.018,[&](double u){
            const double t=std::lerp(cab.first*.01+.005,back-.006,u);
            return inside(t,k*(cab.width(t)+.018),.045);
        });
        for(int i=0;i<7;i++){
            const double t=std::lerp(cab.first*.01+.025,back-.013,i/6.);
            const auto [p,n]=inside(t,k*cab.width(t),.04);
            m.tube(Alloy,p-n*.018,p+n*.002,.011,8);
            m.tube(Seal,p+n*.002,p+n*.004,.005,6);
        }
        // Liner seams fall away from the upper corners of the opening.
        bead(m,Iron,26,.009,[&](double u){
            return inside(std::lerp(back+.009,.995,u),k*(cab.back+.012+.298*u),.039);
        });
    }
    // The roller is set just above the opening, clear of the wipers
    // even on the shortest noses.
    const double t=back+.018;
    // The outer supports sit lower than the crown, particularly on the
    // rounder E2 and 800 roofs. Fit the bracket to the lower corner.
    double low=0.,high=pi*.5;
    const double edge=t-.039/s.length;
    auto cross=section(s.spec,edge);
    for(int i=0;i<14;i++){
        double a=(low+high)*.5;
        if(s.point(cross,edge,a).y<.511)low=a;
        else high=a;
    }
    V center{-s.length*t,0,s.point(cross,edge,high).z-.057},half{0,.485,0};
    m.tube(Rubber,center-half,center+half,.027,14);
    m.tube(Iron,center-half*.878,center+half*.878,.03,14);
    m.box(Alloy,center+V{-.025,0,-.022},{.014,.827,.011});
    m.box(Seal,center+V{-.035,0,-.027},{.026,.131,.016});
    for(int k:{-1,1}){
        V end=center+half*k;
        m.tube(Seal,end-V{0,.021,0},end+V{0,.021,0},.039,12);
        m.box(Seal,end+V{0,0,.012},{.058,.047,.067});
    }
}

// These sets carry the formation number in the top corner of the
// glass. Follow the sloping panel so the arm passes over the lettering.
void billFittings(Model& m,const Skin& skin,const Cab& cab,bool p12){
    const double t=cab.last*.01-.029,angle=-.174;
    const V normal=skin.normal(t,angle),up=normal.cross({0,1,0}).unit();
    const auto code=skin.spec.series==Series::RailStar?"E1":skin.spec.series==Series::Kamome?"Y1":skin.id==Series::N700S?"J1":
                    skin.spec.series==Series::Nozomi500?"W9":skin.id==Series::Jet500?"V9":
                    skin.id==Series::Doctor?"T4":skin.id==Series::E926?"S51":skin.id==Series::MaxE4?(p12?"P12":"P20"):skin.id==Series::MaxE1?"M1":skin.id==Series::E2?"J70":
                    skin.spec.series==Series::H5?"H1":skin.id==Series::E5?"U38":skin.id==Series::E3?"L63":skin.id==Series::E8?"G7":"C37";
    Model tag;
    tag.box(Seal,{0,0,0},{.007,.298,.14});
    numberPlate(tag,{.004,0,0},{1,0,0},{0,1,0},code,.096,Shell,Seal,false);
    m.mount(tag,{skin.raised(t,angle,.012),normal,up.cross(normal),up});
    if(skin.id==Series::MaxE4 || skin.id==Series::E2 || skin.id==Series::E3 ||
       skin.id==Series::E5 || skin.id==Series::E8 || skin.id==Series::Jet500 || skin.id==Series::N700S)return;
    for(int k:{-1,1}){
        // Twin washer nozzles on raised sockets above the rubber seal.
        const double x=cab.last*.01+.012,a=k*.311;
        const V p=skin.point(x,a),n=skin.normal(x,a);
        m.tube(Alloy,p-n*.006,p+n*.027,.027,10);
        m.tube(Iron,p+n*.027,p+n*.05,.018,10);
        m.tube(Seal,p+n*.036,p+n*.036+V{.036,0,0},.011,8);
    }
}

// The lens is laid out in local coordinates, then projected onto the
// compound-curved skin. The reflector cups and light sources are separate
// surfaces. Only the outer markers light up at the tail of a train.
struct LampLayout {
    double station,lateral,run,radius,sweep,shear,shape;
    int lights;
    bool vertical=false,centreline=false;
};
LampLayout optics(Series id){
    using enum Series;
    // Lateral coordinate is an angle, except for lights spanning the
    // crown where spacing is in metres to keep the emitters equidistant.
    switch(id){
        case E5:       return {.644,0,.018,.624,0,0,.428,6,false,true};
        case E2:       return {.757,0,.039,.566,0,0,.32,4,false,true};
        case Tsubasa400:return {.82,0,.036,.546,0,0,.531,4,false,true};
        case N700S:    return {.183,.902,.043,.224,.987,-.151,.634,2};
        case E6:       return {.619,.768,.052,.139,.06,-.312,.345,2,true};
        case E8:       return {.55,.966,.043,.12,.16,-.31,.506,2,true};
        case E7:       return {.274,1.028,.102,.164,-.31,-.402,1.538,3,true};
        case E3:       return {.306,.439,.031,.382,.203,.072,.58,3,false,true};
        case E926:     return {.344,.385,.036,.331,.052,.178,.363,2,false,true};
        case Jet500:   return {.489,.634,.033,.333,.065,.132,.285,3,false,true};
        case MaxE4:    return {.394,.778,.043,.247,.669,.03,.815,2};
        case MaxE1:    return {.376,.594,.039,.237,.08,0,.191,2,false,true};
        case Doctor:
        case Bullet700:return {.491,.537,.026,.362,.044,.131,.193,3,false,true};
        case Bullet800:return {.306,.529,.097,.131,.067,.289,.422,3,true};
        default:       return {};
    }
}
struct Cluster {
    const Skin& skin;
    LampLayout layout;
    int side;
    bool standby=false;
    V point(double u,double v,double h)const{
        auto& l=layout;
        if((skin.id==Series::E8 || skin.id==Series::Tsubasa400) && !l.vertical){
            // The lights face the approaching platform. Tilt the
            // display forward out of the convex roof and return
            // the moulding to the paint at its outside edge.
            const double y=u*l.radius;
            const auto q=section(skin.spec,l.station);
            const double a=std::asin(curve(y/(q.breadth*(1.-q.crown)),1./q.power));
            const V root=skin.point(l.station,a);
            if(skin.id==Series::Tsubasa400)
                return root+V{.938,0,.347}*h+V{-.074*v,0,.057+.074*v};
            return root+V{.954,0,.299}*h+V{-.018*v,0,.041+.049*v};
        }
        if(skin.id==Series::MaxE4)v*=1.+.367*u;
        if(skin.id==Series::N700S) v=v*(.872+.229*u)-.174*u*u;
        if(skin.id==Series::E3)v=v*(.801+.228*u)+.184*(1.-u*u);
        if(skin.id==Series::E926)u*=1.+.091*v;
        if(skin.id==Series::E8 && layout.vertical)u*=1.+.166*v;
        if(skin.id==Series::Bullet800)u=u*(1.-.235*v)-.108*v*v;
        double t=l.station+l.run*(v+l.sweep*u);
        double a=l.lateral+l.radius*(u+l.shear*v);
        if(l.centreline){
            auto q=section(skin.spec,t);
            a=std::asin(curve(std::clamp(a/(q.breadth*(1.-q.crown)),-.983,.983),1./q.power));
        }
        return skin.raised(t,side*a,h);
    }
    void fit(Model& m,bool rear)const{
        const auto& l=layout;
        constexpr int steps=32;
        const bool led=skin.id==Series::N700S;
        // J1 has a single raked reflector behind each projector pair.
        // The back of the surround rises above the sloping bonnet,
        // then rolls back under the perimeter seal.
        auto bowl=[&](double size,double v){
            return led?(.013+.092*ease((v+.35)/.978))*(1.-ease((size-.666)/.371)):0.;
        };
        for(int i=0;i<steps;i++){
            auto profile=[&](int j,double size,double h){
                double a=j*2*pi/steps;
                double v=size*curve(std::sin(a),l.shape);
                return point(size*curve(std::cos(a),l.shape),v,h+bowl(size,v));
            };
            auto ring=[&](Surface material,double outer,double high,double inner,double low){
                m.quad(material,profile(i,outer,high),profile(i+1,outer,high),
                    profile(i+1,inner,low),profile(i,inner,low));
            };
            Surface reflector=led?Alloy:Shadow;
            ring(Alloy,1.064,.003,1.016,.016);
            ring(led?Iron:Rubber,1.016,.016,.933,.025);
            ring(led?Silver:Iron,.933,.025,.833,.011);
            if(led){
                ring(Silver,.833,.011,.705,.021);
                ring(Alloy,.705,.021,.427,.017);
            }else ring(reflector,.833,.011,.427,.017);
            m.triangle(reflector,profile(i,.427,.017),profile(i+1,.427,.017),point(0,0,.017+bowl(0.,0.)));
        }
        const bool bill=skin.id==Series::Bullet700 || skin.id==Series::Doctor;
        for(int k=0;k<l.lights;k++){
            bool marker=k==l.lights-1 || (l.lateral==0. && k==0);
            bool active=!standby && (rear?marker && skin.id!=Series::Bullet800:!(bill && marker));
            if(skin.id==Series::E5)active=rear==marker;
            if(skin.id==Series::E3)active=rear==(k==0);
            if(skin.id==Series::E926)active=rear?l.lights==1:true;
            if(skin.id==Series::E8)active=rear!=l.vertical;
            double spacing=1.676/l.lights;
            double pos=(k-.5*(l.lights-1))*spacing;
            // The outboard aperture on 700-series trains houses a
            // smaller red marker, separate from the two white lamps.
            if(bill)pos=marker?.729:-.514+.717*k;
            double u=l.vertical?0.:pos,v=l.vertical?pos:0.;
            if(led)v=-.182;
            const bool kodama=skin.id==Series::Jet500;
            double a=l.vertical?.642:spacing*(kodama?.503:.455),b=l.vertical?spacing*.434:.616;
            if(bill){a=marker?.133:.342;b=marker?.388:.722;}
            if(skin.id==Series::E5){a=marker?.113:.138;b=marker?.289:.701;}
            if(skin.id==Series::MaxE4){a=marker?.371:.241;b=marker?.596:.431;}
            if(skin.id==Series::E3){a=k?.264:.217;b=k?.647:.582;}
            if(skin.id==Series::E7){
                a=marker?.298:.392;
                b=.136;
                v=(k-1)*.426;
            }
            V center=point(u,v,.037);
            V x=point(u+a,v,.031)-point(u-a,v,.031);
            V y=point(u,v+b,.031)-point(u,v-b,.031);
            // Maintain a round projector when its fairing is very swept.
            double smaller=std::min(x.norm(),y.norm());
            x=x.unit()*std::min(x.norm()*.5,smaller*(l.vertical?.63:.502));
            double aspect=kodama?1.26:l.vertical?.938:.844;
            if(skin.id==Series::MaxE4 && marker)aspect=.928;
            y=y.unit()*std::min(y.norm()*.5,smaller*aspect);
            // Local U runs across the hood and V runs back along it.
            // The far bank mirrors U. Both lenses must bulge out of their
            // bezels, or the socket hides the centre of each headlight.
            V n=x.cross(y).unit()*side;
            const V baseNormal=n;
            if(led){
                // The two round LED projectors face forward even as
                // their common housing sweeps back along the wing.
                center=center+n*.038;
                n=(n+V{.969,0,.013}).unit();
                x=V{0,0,1}.cross(n).unit()*(.091*side);
                y=n.cross(x).unit()*(.089*side);
            }else if(skin.id==Series::E5){
                // Each lens is tilted forwards in the angled surround.
                // Seen from a platform, all four white lights remain round.
                center=center+n*.021;
                n=(n+V{.976,0,.128}).unit();
                x=n.cross(x).cross(n).unit()*x.norm();
                y=n.cross(x).unit()*x.norm()*(marker?.513:.96);
            }
            if(active)m.lamps.push_back({center+n*.027,.69*std::sqrt(x.norm()*y.norm()),n});
            auto lens=[&](int j,double r,double h){
                double theta=side*j*pi/10;
                return center+(x*std::cos(theta)+y*std::sin(theta))*r+n*h;
            };
            for(int j=0;j<20;j++){
                auto ring=[&](Surface material,double a0,double h0,double a1,double h1){
                    m.quad(material,lens(j,a0,h0),lens(j+1,a0,h0),lens(j+1,a1,h1),lens(j,a1,h1));
                };
                if(led){
                    auto seat=[&](int i){
                        auto p=lens(i,1.054,-.018);
                        V d=p-center;
                        double depth=d.x*baseNormal.x+d.y*baseNormal.y+d.z*baseNormal.z;
                        return p-baseNormal*(depth+.078);
                    };
                    m.quad(Alloy,seat(j),seat(j+1),lens(j+1,1.,-.018),lens(j,1.,-.018));
                }
                ring(Iron,1.,-.018,.937,.002);
                ring(Silver,.937,.002,.816,-.004);
                const bool warm=skin.id==Series::E926 && l.lights==2 && !rear;
                ring(active?(warm?Yellow:kodama&&!rear?Light:Alloy):Rubber,.816,-.004,.69,.004);
                Surface mat=active?(rear?RedLight:Light):Seal;
                if(warm)ring(Yellow,.69,.004,.454,.004);
                const double rim=warm?.454:.69,h=.004;
                m.triangle(mat,lens(j,rim,h),lens(j+1,rim,h),center+n*.027);
            }
        }
    }
};
void lighting(Model& m,const Skin& s,bool rear,bool standby){
    auto layout=optics(s.id);
    if(s.id==Series::E956){
        // Car 1 has paired low lamps. Car 10 carries the light clusters
        // on either side of the glass, above the long, lowered forebody.
        layout=s.length>20.?LampLayout{.824,.941,.024,.097,.135,-.344,.58,2,true}:
            LampLayout{1.286/s.length,1.84,.379/s.length,.143,-.093,-.122,.425,2,true};
    }
    if(!layout.lights)return;
    if(s.id==Series::Tsubasa400){
        const auto visor=Cluster{s,layout,1};
        for(int i=-16;i<16;++i){
            auto edge=[&](int j,double t){
                const double u=j/16.;
                const V a=visor.point(u,std::sqrt(std::max(0.,1.-u*u)),.009);
                return a+V{-.48*t,0,-.116*t*t-.02*std::abs(u)};
            };
            m.quad(Body,edge(i,0.),edge(i+1,0.),edge(i+1,1.),edge(i,1.));
        }
    }
    Cluster{s,layout,1,standby}.fit(m,rear);
    if(layout.lateral>0)Cluster{s,layout,-1,standby}.fit(m,rear);
    if(s.id==Series::E926){
        // A second pair of lamps lies below and outboard of the banks.
        for(int k:{-1,1})Cluster{s,{.247,.624,.036,.206,.065,.218,.224,1,false,true},k}.fit(m,rear);
    }
    if(s.id==Series::E8){
        // A continuous bar of six red lights just above the windscreen.
        const Cluster bar{s,{.793,0.,.01,.408,0.,0.,.39,6,false,true},1};
        bar.fit(m,rear);
        auto edge=[&](int i,double setback){
            const double a=i*2.*pi/32.;
            auto p=bar.point(1.064*curve(std::cos(a),.39),1.064*curve(std::sin(a),.39),.003);
            return p+V{-.236*setback,0,-.105*setback};
        };
        for(int i=0;i<32;i++)
            m.quad(Seal,edge(i,0.),edge(i,1.),edge(i+1,1.),edge(i+1,0.));
    }
    if(s.id==Series::Doctor){
        // The inspection window on the sloping hood of the test train.
        auto point=[&](double x,double y,double h){
            auto q=section(s.spec,x);
            return s.raised(x,std::asin(curve(y/q.breadth,1./q.power)),h);
        };
        for(int j=-9;j<9;j++)for(int i=0;i<12;i++){
            double a=.294+i*.007,b=a+.007,y=j*.034;
            Surface paint=j==-9||j==8||!i||i==11?Alloy:j==-8||j==7||i==1||i==10?Rubber:Seal;
            m.quad(paint,point(a,y,.013),point(a,y+.034,.013),point(b,y+.034,.013),point(b,y,.013));
        }
        for(double y:{-.126,.126}){
            V p=point(.336,y,.027);
            m.tube(Iron,p,p+V{.006,0,.012},.061,14);
            m.tube(Rubber,p+V{.006,0,.012},p+V{.011,0,.023},.042,14);
        }
    }
}

// Find the forebody at each point of the trim on the early sets
// so the rim, light bezels and dome stay seated at every nose length.
double frontX(const Skin& s,double y,double z){
    double a=0.,b=.48;
    for(int i=0;i<16;i++){
        double t=(a+b)*.5;
        auto q=section(s.spec,t);
        if(z>q.roof||z<q.keel||s.point(q,t,atHeight(q,z)).y<std::abs(y))a=t;
        else b=t;
    }
    return -s.length*a;
}
void railStarLettering(Model& m,const Skin& s){
    // Seat each letter on the compound curve just in front of the crew
    // door. The raised letters use the same original strokes as the cab.
    constexpr std::string_view text="RAIL STAR";
    const double h=std::min(.186,s.length*.021);
    for(int k:{-1,1}){
        for(int i=0;i<9;i++){
            if(text[i]==' ')continue;
            const double t=.882+k*(i-4)*h*.974/s.length;
            const double a=k*atHeight(section(s.spec,t),2.544);
            V normal=s.normal(t,a),right=V{0,0,1}.cross(normal).unit();
            numberPlate(m,s.raised(t,a,.008),normal,right,text.substr(i,1),h,CabSlate,Paint,false);
        }
    }
}
void kamomeBadge(Model& m,const Skin& s){
    // Slightly domed coupling-door shield. Project the rim onto
    // the actual cover, then inlay a small pair of brass wings.
    auto at=[&](double y,double z,double d){
        return V{frontX(s,y,z)+d,y,z};
    };
    auto edge=[&](int n,double scale,double depth){
        double a=n*pi/16.;
        double y=.127*std::cos(a)*(.84+.27*std::sin(a))-.012*std::sin(2*a);
        double z=.102*std::sin(a)-.015*std::cos(2*a);
        return at(y*scale,1.201+z*scale,depth);
    };
    for(int i=0;i<32;i++){
        const auto a=edge(i,.959,.018),b=edge(i+1,.959,.018);
        m.quad(Bronze,edge(i,1.,.011),edge(i+1,1.,.011),b,a);
        m.triangle(Seal,a,b,at(0,1.201,.022));
    }
    auto wing=[&](double y,double z){return at(y,z,.036);};
    for(int k:{-1,1}){
        m.quad(Bronze,wing(0,1.17),wing(.042*k,1.209),wing(.074*k,1.238),wing(0,1.19));
        m.triangle(Bronze,wing(.079*k,1.238),wing(.025*k,1.219),wing(0,1.188));
    }
    // The two flanking gulls above the fine red line. Sample the
    // surface again at each vertex so the rings follow the flare.
    for(int k:{-1,1}){
        auto point=[&](double x,double z){
            double t=.824+x/s.length;
            auto q=section(s.spec,t);
            double a=.751,b=1.813;
            for(int i=0;i<15;i++){
                double t0=(a+b)*.5;
                if(s.point(q,t,t0).z>2.511+z)a=t0;
                else b=t0;
            }
            V p=s.point(q,t,k*(a+b)*.5);
            return p+V{0,.011*k,0};
        };
        for(int j:{-1,0,1}){
            auto arc=[&](int i,double r){
                return point(j*.29+r*std::cos(i*pi/12.),r*std::sin(i*pi/12.));
            };
            for(int i=0;i<24;i++)m.quad(Stripe,arc(i,.169),arc(i+1,.169),arc(i+1,.153),arc(i,.153));
        }
        for(double side:{-1.,1.}){
            auto line=[&](int i,double r){
                double t=i/15.;
                return point(side*.596*t,.071*(1.-std::pow(1.-t,6))-.047+.042*r*(1.-t));
            };
            for(int i=0;i<15;i++)m.quad(Stripe,line(i,0),line(i+1,0),line(i+1,1),line(i,1));
        }
    }
}
void tsubameCover(Model& m,const Skin& s,bool rear){
    // Two flush strips on the coupling doors, entirely separate from
    // the upper projectors. Follow the curve of the hood across each lens.
    for(double sign:{-1.,1.}){
        constexpr double z=.776;
        auto front=[&](double y,double h,double d){return V{frontX(s,y,h)+d,y,h};};
        auto strip=[&](Surface finish,double span,double height,double offset){
            auto point=[&](int i,double k){return front(sign*(.384+i*span/12.),z+k*height,offset);};
            for(int j=-12;j<12;j++)
                m.quad(finish,point(j,-sign),point(j+1,-sign),point(j+1,sign),point(j,sign));
            // Centre the bloom on the shared edge of the two middle quads.
            return (point(0,-1.)+point(0,1.))*.5;
        };
        strip(Alloy,.25,.028,.011);
        strip(Seal,.239,.022,.015);
        auto center=strip(rear?RedLight:Rubber,.228,.014,.018);
        if(rear)m.lamps.push_back({center,.054,V{1,.408*sign,.024}.unit()});
        const std::string_view label=sign<0?"800":"U001";
        for(size_t i=0;i<label.size();++i){
            const double y=sign*.358+.086*(i-.5*(label.size()-1));
            auto p=front(y,.653,.017);
            V right=(front(y+.019,.653,0.)-front(y-.019,.653,0.)).unit();
            numberPlate(m,p,{right.y,-right.x,0},right,label.substr(i,1),.071,Iron,Paint,false);
        }
        // The two winglets are pressed outwards from the white pilot.
        // Fold them back into the skirt before the first wheel opening.
        auto edge=[&](double u,double k){
            double t=.099+.292*u;
            const double splay=std::sin(pi*u);
            double z=.398+.357*ease((u-.069)/.622)+splay*.102*k;
            auto q=section(s.spec,t);
            V p=s.point(q,t,sign*atHeight(q,z));
            return p+V{0,sign*(.007+splay*(1.-k*k)*.071),.021*splay};
        };
        for(int i=0;i<26;i++)for(int j=0;j<6;j++){
            double a=i/26.,b=(i+1)/26.,v=j/3.-1.,w=(j+1)/3.-1.;
            V x=edge(a,v),y=edge(b,v),p=edge(b,w),q=edge(a,w);
            if(sign<0){std::swap(x,y);std::swap(p,q);}
            auto mat=!j?Alloy:Paint;
            if(!i || i==25){
                if((x-q).norm()<.0001)m.triangle(mat,x,y,p);
                else m.triangle(mat,x,y,q);
            }else m.quad(mat,x,y,p,q);
        }
    }
}
// The 300's lamps sit at one height across the entire nose. A strip
// following a single section would kink downward around the shoulders.
void nozomiFront(Model& m,const Skin& s,bool rear){
    auto face=[&](double y,double z,double h=.022){return V{frontX(s,y,z)+h,y,z};};
    for(int side:{-1,1}){
        // Hinged coupler cover, with the polished central bridge attached.
        auto seam=[&](double y,double z){return std::pair{face(y*side,z,.012),V{1,0,.48}.unit()};};
        bead(m,Iron,28,.012,[&](double u){return seam(.431-.043*ease(u),.739+1.333*u);});
        for(double z:{.739,2.072})bead(m,Iron,16,.012,[&](double u){
            return seam((z>1?.388:.431)*u,z);
        });
        for(int i=0;i<36;i++){
            auto point=[&](int j,double v){
                double y=j<12?.412*j/12.:.412+(j-12)*.035;
                double r=std::max(0.,(y-1.112)/.146);
                double height=.137*std::sqrt(1.-r*r);
                return face(side*(y-.007*v),1.645+height*v);
            };
            auto band=[&](Surface mat,double a,double b){
                m.quad(mat,point(i,a),point(i+1,a),point(i+1,b),point(i,b));
            };
            band(Iron,-1.,-.893);
            band(i<12?Zinc:i==12||i==35?Rubber:Seal,-.893,.886);
            band(Alloy,.886,1.);
        }
        // Two inset reflectors and an outer tail marker per light pod.
        for(int lamp=0;lamp<3;++lamp){
            bool marker=lamp==2,active=marker==rear;
            Surface beam=active?(rear?RedLight:Light):Rubber;
            auto glass=[&](int j,double r,double h){
                double a=j*pi/10.;
                return face(side*(.558+.237*lamp+(marker?.081:.114)*r*std::cos(a)),
                            1.645+.103*r*std::sin(a),h);
            };
            if(active){
                const V u=glass(0,1.,.075)-glass(10,1.,.075);
                const V v=glass(5,1.,.075)-glass(15,1.,.075);
                m.lamps.push_back({glass(0,0.,.075),marker?.061:.079,u.cross(v).unit()*side});
            }
            for(int j=0;j<20;j++){
                auto rim=[&](Surface mat,double radius,double out,double inner,double in){
                    m.quad(mat,glass(j,radius,out),glass(j+1,radius,out),glass(j+1,inner,in),glass(j,inner,in));
                };
                rim(Alloy,1.,.035,.883,.055);
                rim(active?Silver:Iron,.883,.055,.712,.045);
                m.triangle(beam,glass(j,.712,.045),glass(j+1,.712,.045),glass(j,0.,.075));
            }
        }
    }
}

// Pressed steel snow guard. A raised central opening leaves clearance
// above the rails. The flanges wrap around the leading truck.
// Ventilated inspection doors sit below the longitudinal crease. Follow
// the section on both axes, including on the longer experimental nose.
void skirtVents(Model& m,const Skin& s){
    struct Hatch {double centre,width;bool ventilated;};
    constexpr Hatch trial[]={{7.56,.648,true},{8.37,.387,true},{9.14,.387,true},
                             {11.47,1.36,false},{13.62,.387,true},{16.96,.387,true},{18.42,1.36,false}};
    constexpr Hatch komachi[]={{7.244,.41,true},{7.814,.41,true},{8.385,.41,true},{9.72,1.53,false},
                               {11.514,.94,false}};
    constexpr Hatch kodama[]={{7.295,.375,true},{7.869,.375,true},{8.67,.75,false},
                              {9.826,.425,true},{10.41,.425,true},{11.871,1.42,false}};
    constexpr Hatch max[]={{7.547,.568,false},{8.632,.383,true},{9.88,1.47,true}};
    constexpr Hatch m1[]={{7.861,1.358,false},{8.876,.391,true}};
    constexpr Hatch kagayaki[]={{7.388,.453,false},{8.473,.334,true}};
    constexpr Hatch tsubame[]={{7.943,.97,false},{8.856,.556,false}};
    constexpr Hatch u38[]={{4.382,1.21,false},{5.66,1.21,false},{6.944,1.21,false},
                           {8.224,1.21,false},{9.503,1.21,false},{10.822,1.291,false}};
    auto cut=[&](Hatch door){
        const auto [x,w,grille]=door;
        if(x+w*.5>s.length-.31)return;
        const double sill=x<8.5?.49:.526;
        const double top=.991+.087*ease((x-8.)/3.);
        for(int k:{-1,1}){
            auto point=[&](double dx,double z,double relief){
                double t=(x+dx)/s.length;
                return s.raised(t,k*atHeight(section(s.spec,t),z),relief);
            };
            auto strip=[&](Surface material,double a,double b,double lo,double hi,double inner,double outer){
                if(k<0)std::swap(a,b);
                m.quad(material,point(a,lo,inner),point(b,lo,inner),point(b,hi,outer),point(a,hi,outer));
            };
            const double a=-.5*w,b=.5*w;
            for(int i=0;i<10;i++){
                const double pitch=(top-sill)/10.,z=sill+i*pitch;
                for(double end:{a,b})strip(Iron,end,end+.012,z,z+pitch,.008,.008);
                if(grille){
                    strip(Seal,a,b,z,z+pitch,.008,.008);
                    strip(Iron,a,b,z+.006,z+.022,.024,.011);
                }
            }
            for(double edge:{sill,top})strip(Iron,a,b,edge-.012,edge,.012,.012);
            if(!grille)for(double c:{a+.137,b-.137}){
                strip(Seal,c-.071,c+.071,top-.086,top-.031,.012,.012);
                strip(Alloy,c-.061,c+.061,top-.072,top-.042,.02,.022);
            }
        }
    };
    if(s.id==Series::E956)for(auto door:trial)cut(door);
    if(s.id==Series::E6)for(auto door:komachi)cut(door);
    if(s.id==Series::E5)for(auto door:u38)cut(door);
    if(s.id==Series::Jet500)for(auto door:kodama)cut(door);
    if(s.id==Series::E7)for(auto door:kagayaki)cut(door);
    if(s.id==Series::Bullet800)for(auto door:tsubame)cut(door);
    if(s.id==Series::MaxE4)for(auto door:max)cut(door);
    if(s.id==Series::MaxE1 && s.spec.maxSet())for(auto door:m1)cut(door);
}

void pilot(Model& m,const Skin& skin){
    double from=skin.id==Series::Jet500?2.238:1.23;
    double to=std::min(skin.length*.94,6.328);
    Surface color=skin.id==Series::MaxE4||skin.id==Series::Bullet300?Paint:
        skin.id==Series::MaxE1||skin.spec.series==Series::Kamome?Body:Zinc;
    const bool trial=skin.id==Series::E956;
    const bool komachi=skin.id==Series::E6;
    const bool u38=skin.id==Series::E5;
    const bool plough=skin.spec.maxSet() || skin.id==Series::MaxE4 || skin.id==Series::E2;
    const bool kagayaki=skin.id==Series::E7;
    if(kagayaki){from=.977;to=3.946;color=Body;}
    if(skin.id==Series::Bullet800){from=.895;to=3.29;color=Paint;}
    if(skin.id==Series::E3 || skin.id==Series::E8 || skin.id==Series::E926){from=.807;to=3.26;color=Body;}
    if(plough){from=1.374;to=3.807;color=Paint;}
    if(skin.id==Series::MaxE1 && skin.spec.maxSet()){from=.793;to=3.693;color=Body;}
    if(trial){from=.517;to=3.42;color=Paint;}
    if(komachi){from=.928;to=2.956;color=Body;}
    if(u38){from=.971;to=3.115;color=Body;}
    for(int k:{-1,1}){
        auto panel=[&](double u,double v){
            double forward=1.-std::min(1.,u/1.15);
            double y=std::sin(u*pi/2.);
            double arc=plough?.627*y+.373*(1.-std::cos(u*1.571)):1.-std::cos(u*1.571);
            double height=trial?.652:komachi?.577:.625;
            double bottom=.207+(trial?.053:komachi?.016:plough?.012:.142)*std::pow(forward,5);
            if(kagayaki || u38)bottom=.192+.21*(1.-ease(u/.269));
            double width=(trial?1.408:1.313)+v*.064;
            return V{-from-arc*(to-from)+(.039+.082*y)*v,k*y*width,std::lerp(bottom,height,v)};
        };
        for(int i=0;i<26;i++){
            double a=i/26.,b=(i+1)/26.;
            auto face=[&](Surface mat,double lo,double hi){
                auto n=[&](double u){
                    V q=panel(u+.0001,.5)-panel(u-.0001,.5);
                    return q.cross(panel(u,1.)-panel(u,0.)).unit();
                };
                m.smooth(mat,panel(a,lo),panel(b,lo),panel(b,hi),panel(a,hi),n(a),n(b),n(b),n(a));
            };
            double lip=trial?.246:komachi?.345:plough?.324:u38?.242:.053;
            face(Iron,0.,lip);
            face(color,lip,.759);
            face(trial||komachi?Seal:color,.759,.786);
            face(color,.786,1.);
            for(double h:{0.,1.}){
                auto inside=[&](V p){return V{-to,p.y,p.z+(h>.5?-.132:.008)};};
                V p=panel(a,h),q=panel(b,h);
                m.quad(h>.5?color:Shadow,p,inside(p),inside(q),q);
            }
            if((trial || komachi || kagayaki || u38) && i>=8 && i<=14 && i%2==0){
                V p=panel(a,.628);
                m.tube(Iron,p,p+V{.022,k*.008,0},.022,6);
            }
        }
    }
}

}

void shinkansen(Model& m,const Spec& spec,bool rear,Doors* noseDoors,bool p12){
    if(spec.classic())return roundNose(m,spec,rear,noseDoors);
    if(spec.series==Series::Bullet100)return grandHikari(m,spec,rear);
    const Skin skin(spec);
    const Cab cab=windshield(spec);
    panels(m,skin,cab,noseDoors);
    joints(m,skin,cab,noseDoors);
    skirtVents(m,skin);
    windowTrim(m,skin,cab);
    if(skin.id==Series::Jet500 || skin.id==Series::N700S || skin.id==Series::Bullet700 || spec.series==Series::Doctor || spec.series==Series::MaxE4 ||
       spec.maxSet() || spec.series==Series::E2 || spec.series==Series::E3 || spec.series==Series::E926 || spec.series==Series::E8 || spec.bodySeries()==Series::E5)
        billFittings(m,skin,cab,p12);
    if(spec.series==Series::Bullet300)nozomiFront(m,skin,rear);
    else lighting(m,skin,rear,skin.id==Series::MaxE4 && noseDoors);
    if(spec.series==Series::Bullet800)tsubameCover(m,skin,rear);
    if(spec.series==Series::Kamome)kamomeBadge(m,skin);
    if(spec.series==Series::RailStar)railStarLettering(m,skin);
    pilot(m,skin);
}
// The same sweep describes the moving mechanism and the patch of rain
// it clears. Reach is measured at the real cabin opening, in unscaled
// construction coordinates. Mini-Shinkansen are sized with their body.
WiperSweep windscreen(const Spec& s){
    if(s.classic())return roundSweep(s);
    if(s.series==Series::Bullet100)return hikariSweep();
    if(s.category()==Group::Local)return localGlass(s);
    if(s.locomotive() && !s.steam())return powerGlass(s);
    if(s.conventional())return expressGlass(s);
    if(s.bodySeries()==Series::N700S)return {.591,.746,.634,false};
    const Skin skin(s);
    auto cab=windshield(s);
    double bottom=cab.first*.01+.028,top=cab.last*.01-.045;
    if(s.bodySeries()==Series::MaxE4){bottom-=.007;top+=.011;}
    bool pair=s.series==Series::Tsubasa400 || s.series==Series::E956 || s.series==Series::E926 || s.series==Series::E2 || s.series==Series::E3 || s.series==Series::E8 ||
        s.bodySeries()==Series::E5 || s.series==Series::E6 || s.series==Series::E7 ||
        s.series==Series::Bullet300 || s.series==Series::MaxE1;
    double width=1.066;
    for(int i=0;i<=8;i++){
        double t=std::lerp(bottom,top,i/8.);
        width=std::min(width,skin.point(t,cab.width(t)*.946).y/(.866+.288*i/8.));
    }
    const bool right=s.series==Series::Doctor || s.bodySeries()==Series::Bullet700 || s.bodySeries()==Series::MaxE4 ||
        s.series==Series::Bullet800;
    // Sweep the main screen between the two narrow quarter posts.
    if(right)width*=.692;
    if(s.series==Series::E2 || s.bodySeries()==Series::E5)width*=.719;
    if(s.series==Series::E7)width*=.722;
    if(s.series==Series::E3 || s.series==Series::E926)width*=.751;
    if(s.series==Series::E8)width*=.68;
    return {bottom,top,width,pair,0.,right};
}

// Resolve the blade against the actual loft. A rigid pivot straight through
// this compound curve would cut through the centre and float near each end.
void buildWiper(Model& m,const Spec& spec,double sweep){
    if(spec.classic())return roundBlades(m,spec,sweep);
    if(spec.conventional() && windscreen(spec).reach>0.)return uprightBlades(m,spec,sweep);
    if(spec.conventional())return;
    const Skin skin(spec);
    const WiperSweep w=windscreen(spec);
    const double u=std::clamp(sweep,-1.,1.)*(w.parkRight?-1.:1.);
    double top=w.top-.017*u*u,bottom=w.bottom-.004*u*u;
    for(int side:{1,-1}){
        if(side<0 && !w.pair)break;
        const double pivot=side*(spec.series==Series::E2?.626:spec.bodySeries()==Series::E5?.493:
                                 spec.series==Series::E3?.142:
                                 w.pair?w.reach*.477:w.parkRight?.412:0.);
        const double reach=w.reach*(w.pair?side*(.51-.434*u):u);
        auto p=[&](double t,double y,double gap){
            if(spec.series==Series::Bullet100)return hikariScreen(spec,t,y,gap);
            Section q=section(spec,t);
            double lo=-1.24,hi=1.24;
            for(int i=0;i<13;i++){
                double a=(lo+hi)*.5;
                if(skin.point(q,t,a).y>y)hi=a;else lo=a;
            }
            return skin.raised(t,(lo+hi)*.5,gap);
        };
        auto arm=[&](int i,double offset=0.){
            double k=i/9.;
            return p(std::lerp(w.bottom-.043,(top+bottom)*.5,k),
                std::lerp(pivot,reach,k)+offset,.061+.049*std::sin(pi*k));
        };
        auto blade=[&](int i,double gap){
            double k=i/12.;
            return p(std::lerp(bottom,top,k),reach*(.858+.288*k),gap);
        };
        V a=arm(0),b=blade(0,.024),c=blade(0,.044);
        m.tube(Seal,a-V{.022,0,.061},a+V{.013,0,.018},.048,10);
        m.tube(Alloy,a+V{.013,0,.018},a+V{.016,0,.027},.018,8);
        if(spec.bodySeries()==Series::MaxE4){
            // The parallel guide runs on a second pin just outside
            // the blade carrier. Both arms follow the moving knuckle.
            auto guide=[&](int j){return arm(j,.069);};
            V pin=guide(0);
            m.tube(Seal,pin-V{.033,0,.056},pin,.029,9);
            m.tube(Alloy,pin,pin+V{.004,0,.017},.014,8);
            for(int j=1;j<=9;j++){
                V next=guide(j);
                m.beam(Rubber,pin,next,.023,.017);
                pin=next;
            }
            m.beam(Seal,pin,arm(9),.031,.032);
        }
        for(int i=1;i<=9;i++){
            V d=arm(i);
            m.beam(Rubber,a,d,.033,.023);
            a=d;
        }
        double width=w.pair?.026:.033;
        for(int i=1;i<=12;i++){
            V d=blade(i,.024),e=blade(i,.044+.012*std::sin(pi*i/12));
            m.beam(Rubber,b,d,width,.023);
            m.beam(Iron,c,e,width*.71,.017);
            b=d;c=e;
        }
        m.tube(Iron,a,blade(6,.038),.027,9);
    }
}
}
