#include "Supreme.h"

namespace rail {
namespace {
// A section through the tall moquette back. At shoulder height the
// sides curl towards the passenger. The broader Green Car chair has a
// reading light set into one wing.
void bolster(Model& m,bool green,Surface finish){
    constexpr double spine[]={-.127,-.114,-.105,-.118,-.178,-.196,-.198,-.208,-.212,-.216};
    constexpr double level[]={-.063,.024,.142,.241,.431,.572,.678,.752,.785,.798};
    constexpr double thick[]={.039,.086,.117,.103,.076,.081,.093,.092,.069,.014};
    constexpr double edge[]={.91,.995,.998,1.,.943,.963,1.,.981,.918,.79};
    constexpr int segments=32;
    auto point=[&](int j,int k){
        const double a=2*pi*k/segments;
        const auto round=[](double v){return std::copysign(std::pow(std::abs(v),.526),v);};
        const double u=round(std::cos(a)),v=round(std::sin(a));
        const double wing=v*v*v*v*(green?.094:.038)*std::clamp((j-3)*.33,0.,1.);
        return V{spine[j]+u*thick[j]+wing,v*edge[j]*(green?.259:.225),level[j]};
    };
    auto normal=[&](int j,int k){
        V up=point(std::min(j+1,9),k)-point(std::max(j-1,0),k);
        return (point(j,k+1)-point(j,k-1)).cross(up).unit();
    };
    for(int i=0;i<segments;i++){
        for(int j=0;j<9;j++){
            m.smooth(finish,point(j,i),point(j,i+1),point(j+1,i+1),point(j+1,i),
                normal(j,i),normal(j,i+1),normal(j+1,i+1),normal(j+1,i));
        }
        for(int j:{0,9}){
            const V center{spine[j],0,level[j]};
            m.triangle(finish,center,point(j,i+(j==0)),point(j,i+(j==9)));
        }
    }
}
// Antimacassar draped over the top, with a softly folded corner
// and a shorter return above the tray table on the other side.
void linen(Model& m,bool green){
    constexpr double x[]={-.308,-.308,-.272,-.19,-.133,-.105,-.095,-.107};
    constexpr double z[]={.726,.771,.799,.811,.799,.759,.682,.573};
    auto point=[&](int j,int i){
        const double y=i/6.;
        const double width=green?.149:.14;
        const double sag=y*y*(.007+.004*green);
        const double ripple=.005*std::cos(y*7.+.23*j)+.003*std::sin(y*17.+.152*j);
        return V{x[j]+ripple+(j>3?1.85:.66)*sag,width*y*(1.+.019*std::sin(j)),
                 z[j]-.37*sag+(j==7?.006*std::sin(4.*y)+.021*y*y:0.)};
    };
    auto normal=[&](int j,int i){
        auto cross=point(j,i+1)-point(j,i-1);
        return (point(std::min(j+1,7),i)-point(std::max(j-1,0),i)).cross(cross).unit();
    };
    for(int i=-6;i<6;i++){
        for(int j=0;j<7;j++)m.smooth(Linen,
            point(j,i),point(j+1,i),point(j+1,i+1),point(j,i+1),
            normal(j,i),normal(j+1,i),normal(j+1,i+1),normal(j,i+1));
        V a=point(7,i),b=point(7,i+1);
        m.quad(Linen,a,a-V{.014,0,.003},b-V{.014,0,.003},b);
    }
}

void tray(Model& m,bool green){
    // Fit the folding table to the rake of the back, and carry the
    // latch, hooks and literature net with the moving upholstery.
    Model panel;
    const auto trim=green?Oak:Plaster;
    const double w=green?.201:.181;
    upholster(panel,trim,{0,0,0},{.023,w,.147},{.007,.019,.022},false);
    panel.box(Alloy,{-.023,0,.163},{.023,.081,.032});
    panel.box(Iron,{-.036,0,.166},{.009,.051,.022});
    panel.box(trim,{-.044,0,.146},{.014,.019,.058});
    for(int side:{-1,1}){
        const double y=side*(w-.006);
        panel.box(Plaster,{.004,y,-.228},{.028,.019,.231});
        panel.tube(Alloy,{.002,y,-.132},{.002,y+side*.013,-.132},.017,8);
        panel.box(Plaster,{-.001,y,-.412},{.021,.014,.143});
    }
    for(double z:{-.34,-.48})panel.box(Plaster,{-.004,0,z},{.022,2*w,.012});
    // The pocket is a diamond mesh made of narrow, flat loops.
    for(int sign:{-1,1})for(int i=-6;i<=6;i++){
        double y=i*.035;
        auto end=[&](double f){
            double v=std::clamp(y+sign*f,-w,w);
            return V{-.011,v,-.41+sign*(v-y)};
        };
        V a=end(-.069),b=end(.069);
        if((b-a).norm()<.003)continue;
        const V thread{0,.003,-sign*.003};
        panel.quad(Plaster,a,b,b+thread,a+thread);
    }
    constexpr double sn=.141;
    const double cs=std::sqrt(1.-sn*sn);
    m.mount(panel,{{-.266,0,.457},{cs,0,sn},{0,1,0},{-sn,0,cs}});
}


void arms(Model& base,Model& back,bool green,Surface fabric){
    for(int k:{-1,1}){
        const double y=(green?.279:.238)*k;
        if(green){
            upholster(base,Plaster,{.064,y,-.028},{.205,.033,.204},{.108,.014,.112},false);
            upholster(base,fabric,{.061,y,-.021},{.161,.038,.132},{.081,.019,.074},false);
            upholster(base,Plaster,{.083,y,.173},{.224,.039,.038},{.044,.011,.019},false);
            upholster(base,Carmine,{.022,y,.21},{.154,.038,.023},{.033,.019,.011},false);
            base.box(Silver,{.241,y,.212},{.043,.036,.005});
            if(k<0){
                const V spot{-.056,k*.225,.683},direction{.082,-k*.026,-.044};
                back.tube(CocoaWeave,spot-direction*.412,spot,.027,12);
                back.tube(Iron,spot,spot+direction*.046,.022,12);
                back.tube(Alloy,spot+direction*.046,spot+direction*.067,.016,12);
                back.tube(Light,spot+direction*.067,spot+direction*.085,.011,12);
            }
        }else{
            // The pale hand rest is cantilevered from the underframe.
            base.beam(Plaster,{.164,y,-.113},{-.11,y,-.117},.029,.043);
            base.beam(Plaster,{-.11,y,-.117},{-.066,y,.167},.03,.043);
            base.beam(Plaster,{-.066,y,.167},{.138,y,.178},.031,.042);
            base.beam(Plaster,{.138,y,.178},{.256,y,.153},.031,.043);
            base.box(Alloy,{.241,y,.129},{.036,.023,.011});
        }
        // A power outlet is built into the forward edge of each rest.
        const V plug{green?.308:.259,y,green?.176:.152};
        base.box(Silver,plug,{.008,green?.054:.031,.043});
        for(int side:{-1,1})base.box(Seal,plug+V{.005,.007*side,0},{.003,.004,.015});
    }
}

void saloonEnd(Model& m,double x,double d,const RowPlan& p,double direction){
    const double center=(p.green || p.paired)?0.:.25*direction;
    auto finish=p.green?Timber:Plaster;
    m.box(finish,{x,0,3.175},{.057,3.172,.429});
    for(int k:{-1,1}){
        const double jamb=center+k*.404;
        const double w=1.583-std::abs(jamb);
        m.box(finish,{x,jamb+k*w/2,2.104},{.057,w,1.714});
        m.box(Alloy,{x-d*.013,jamb,2.104},{.044,.033,1.72});
        m.box(Alloy,{x-d*.029,jamb+k*w/2,1.347},{.012,w,.116});
        m.tube(Silver,{x-d*.064,jamb+k*.064,1.918},{x-d*.064,jamb+k*.064,2.414},.017,9);
        m.box(Seal,{x-d*.038,center+k*.693,3.149},{.034,.15,.164});
        m.box(Carmine,{x-d*.057,center+k*.693,3.152},{.011,.109,.084});
        // The glazed pocket door is open into the side recesses.
        m.box(Iron,{x+d*.018,jamb-.017*k,2.114},{.037,.029,1.703});
        m.box(Alloy,{x+d*.018,jamb-.038*k,2.114},{.034,.016,1.688});
    }
    m.box(Iron,{x-d*.032,center,3.157},{.019,1.21,.213});
    m.box(Seal,{x-d*.044,center,3.157},{.012,1.179,.183});
}

void canopy(Model& m,const RowPlan& p,double x,double span,int k){
    const auto lip=p.green?Timber:Plaster;
    // Suspended side rack, light under the shelf and curved valance.
    m.box(Plaster,{x,k*1.288,3.141},{span,.647,.039});
    m.box(Silver,{x,k*1.28,3.166},{span-.006,.591,.014});
    m.box(Plaster,{x,k*1.561,3.199},{span,.029,.332});
    m.box(lip,{x,k*.966,3.139},{span,.045,.068});
    m.box(Light,{x,k*1.33,3.115},{span,.043,.018});
    m.box(Plaster,{x,k*1.569,1.825},{span,.029,1.021});
    m.box(Linen,{x,k*1.525,2.309},{span,.103,.034});
    for(int r=0;r<p.rows;r++){
        const double u=-p.start-p.pitch*(r+.922);
        // Hooks, a pair of air vents, then the seat row marker.
        m.box(Plaster,{u,k*1.531,2.808},{.073,.041,.124});
        m.box(Silver,{u,k*1.5,2.779},{.042,.024,.028});
        m.box(Plaster,{u,k*1.245,3.106},{.126,.446,.026});
        for(int i:{-1,1})m.box(Alloy,{u+.023*i,k*1.232,3.091},{.014,.291,.006});
        m.box(lip,{u,k*1.542,3.041},{.139,.029,.094});
    }
}
}

ComfortSeat comfortSeat(bool green){
    ComfortSeat chair;
    auto& [base,pan,back]=chair;
    auto cloth=green?CocoaWeave:IndigoWeave;
    base.box(Iron,{.032,0,-.122},{.363,.38,.039});
    upholster(pan,cloth,{.064,0,-.046},{.231,green?.246:.219,.064},{.047,.024,.046},true);
    bolster(back,green,cloth);
    linen(back,green);
    tray(back,green);
    arms(base,back,green,cloth);
    return chair;
}

std::array<Frame,3> comfortFrames(bool green,double fraction){
    double v=std::isfinite(fraction)?std::clamp(fraction,0.,1.):0.;
    v=v*v*(3.-2.*v);
    // Move the pan and back together. The front of the seat stays
    // nearly level while the join below the passenger's hips drops.
    auto pivot=[&](double x,double angle){
        double c=std::cos(angle*v),s=std::sin(angle*v);
        return Frame{{x*(1.-c)+(green?.084:.063)*v,0,-.017*v-x*s},
                     {c,0,s},{0,1,0},{-s,0,c}};
    };
    return {Frame{},pivot(-.093,.044),pivot(-.093,green?.274:.205)};
}

Model fixedComfortSeat(bool green,bool c37){
    auto parts=c37?seat700(green):comfortSeat(green);
    Model chair;
    for(const auto& p:parts)chair.mount(p,{});
    return chair;
}

namespace {
// Two shelves, recessed toe space and a stainless lip on the aisle side.
void luggageBay(Model& m,double x,int side,double pitch){
    const double y=1.093*side,w=pitch-.107;
    for(int d:{-1,1}){
        double end=x+d*(w-.046)/2;
        m.box(Plaster,{end,y,2.012},{.046,.91,1.452});
        m.box(Alloy,{end,y-side*.458,2.014},{.043,.017,1.446});
    }
    for(double h:{1.415,2.084,2.754}){
        m.box(h>2.4?Plaster:Oak,{x,y,h},{w-.07,.891,.044});
        m.box(Silver,{x,y-.442*side,h+.021},{w-.061,.027,.062});
        if(h<2.4)m.tube(Alloy,{x-w*.47,y-.424*side,h+.095},{x+w*.47,y-.424*side,h+.095},.011,8);
    }
    m.box(Seal,{x,y,1.346},{w-.106,.78,.104});
}

void wheelchairPlace(Model& m,double x,double y){
    const V c{x,y,1.287};
    m.box(Blue,c,{.283,.283,.006});
    // Lay out the accessibility symbol on the floor looking down the aisle.
    auto at=[&](double across,double along){return c+V{along,across,.005};};
    auto rim=[&](double angle,double r){return at(-.024+r*std::cos(angle),-.042+r*std::sin(angle));};
    for(int j=0;j<16;j++){
        double a=1.28+.319*j,b=a+.319;
        m.quad(Shell,rim(a,.059),rim(b,.059),rim(b,.076),rim(a,.076));
    }
    m.tube(Linen,at(-.048,.091),at(-.048,.091)+V{0,0,.003},.023,12);
    for(const auto& link:std::array<std::pair<V,V>,5>{{
        {at(-.048,.064),at(-.029,-.016)},{at(-.045,.041),at(.039,.041)},
        {at(-.034,-.011),at(.047,-.011)},{at(.041,-.009),at(.075,-.088)},
        {at(.072,-.086),at(.109,-.074)}}}){
        m.beam(Linen,link.first,link.second,.015,.003);
    }
}
}

Model kamomeSeat(int car){
    if(car>=3){
        // Non-reserved cars use the slimmer N700S shell and matching
        // tray, upholstered all the way up to the headrest.
        Model m;
        m.box(Iron,{.032,0,-.122},{.363,.38,.039});
        upholster(m,GoldWeave,{.064,0,-.046},{.231,.219,.064},{.047,.024,.046});
        bolster(m,false,GoldWeave);
        tray(m,false);
        arms(m,m,false,GoldWeave);
        return m;
    }
    // Four separate rolls over a curved plywood back. The low side
    // boards sweep forward to meet the light wood on the armrests.
    Model m,pad;
    const auto cloth=car==0?CharcoalWeave:car==1?RiverWeave:IvoryWeave;
    m.box(Console,{.044,0,-.132},{.384,.468,.055});
    upholster(m,cloth,{.052,0,-.049},{.249,.257,.064},{.058,.036,.046});
    upholster(pad,Oak,{-.079,0,.338},{.023,.249,.444},{.016,.032,.047},false);
    for(int j=0;j<4;j++){
        double z=j==3?.69:.042+j*.202;
        double bulge=j==1?.011:j==2?-.005:.001;
        upholster(pad,cloth,{bulge,0,z},{.082,j==3?.27:.263,j==3?.141:.102},{.059,.039,.025});
    }
    // The ochre head cloth follows the rake and falls over the cushion.
    constexpr double u[]={-.111,-.103,-.056,.054,.082,.096,.094,.104};
    constexpr double v[]={.737,.81,.839,.839,.821,.781,.67,.586};
    auto drape=[&](int j,int i){
        double s=i/6.;
        return V{u[j]+.006*std::sin(10.*s+.47*j)+.012*s*s,.157*s,
                 v[j]-.006*s*s+(j==7?.007*std::sin(s*4.)+.021*s*s:0.)};
    };
    auto normal=[&](int j,int i){
        auto tangent=drape(std::min(7,j+1),i)-drape(std::max(0,j-1),i);
        return tangent.cross(drape(j,i+1)-drape(j,i-1)).unit();
    };
    for(int i=-6;i<6;i++)for(int j=0;j<7;j++){
        pad.smooth(Timber,drape(j,i),drape(j+1,i),drape(j+1,i+1),drape(j,i+1),
                   normal(j,i),normal(j+1,i),normal(j+1,i+1),normal(j,i+1));
    }
    const double a=.133;
    m.mount(pad,{{-.139,0,0},{std::cos(a),0,std::sin(a)},{0,1,0},{-std::sin(a),0,std::cos(a)}});
    for(int k:{-1,1}){
        double y=k*.294;
        upholster(m,Oak,{.044,y,-.014},{.208,.016,.172},{.092,.011,.071},false);
        upholster(m,Oak,{.069,y,.139},{.218,.036,.026},{.042,.017,.016},false);
    }
    return m;
}

void supremeSaloon(Model& m,const Spec& s,const RowPlan& p,int car,Seating* seats,bool draw){
    const double front=-p.start+(s.kamome() && car==2?1.142:.056),back=-p.back()-.056;
    const double x=(front+back)/2.,span=front-back;
    m.box(p.green?Carpet:SandWeave,{x,0,1.276},{span,3.148,.014});
    m.box(Linen,{x,0,3.39},{span,1.8,.062});
    for(int k:{-1,1}){
        canopy(m,p,x,span,k);
        m.box(Light,{x,k*.874,3.354},{span,.084,.019});
        m.box(Plaster,{x,k*1.243,3.383},{span,.643,.036});
    }
    const bool reverse=car==s.cars-1;
    const double direction=reverse?-1.:1.;
    saloonEnd(m,front,1.,p,direction);
    if(s.c37())interior700(m,p,car);
    if(s.j21())trim300(m,p,car);
    if(s.k47())trim200(m,p,car);
    if(s.railStar()){
        railStarVents(m,p,car);
        if(reverse)privateRooms(m,p,seats);
    }
    saloonEnd(m,back,-1.,p,direction);

    const bool kamome=s.kamome(),wide=p.green || p.paired;
    const auto seat=draw?(kamome?kamomeSeat(car):s.railStar()?fixedRailStarChair(p.paired):
                          s.j21()?fixed300Seat(p.green):s.k47()?fixed200Seat(p.green):fixedComfortSeat(p.green,s.c37())):Model{};
    const auto sage=draw && s.k47() && !p.green?fixed200Seat(false,true):Model{};
    constexpr double standard[]={-1.28,-.777,-.274,.767,1.27};
    constexpr double reserved[]={-1.233,-.601,.601,1.233};
    for(int i=0;i<p.rows;i++){
        const double row=-p.start-(i+.5)*p.pitch;
        if(s.railStar() && reverse && i<4)continue;
        const int places=kamome?placesKamome(car,i,p.rows):31;
        if(kamome){
            if(car==2){
                if(i==0)for(int k:{-1,1})luggageBay(m,front-.54,k,p.pitch);
                if(i>=p.rows-2)for(double y:{-.545,.826})wheelchairPlace(m,row,y);
            }else if(!i || i==p.rows-1)luggageBay(m,row,reverse?-1:1,p.pitch);
        }
        for(int j=0;j<(wide?4:5);j++){
            if(!(places&(1<<j)))continue;
            if(car==10 && j==2 && i>=p.rows-2)continue;
            if((s.railStar() || s.k47()) && car==6 && j==(s.k47()?2:1) && i>=p.rows-2){
                wheelchairPlace(m,row,s.k47()?-.274:-.595);
                continue;
            }
            const double y=(wide?reserved:standard)[j]*direction;
            const V at{row,y,1.748};
            if(seats)seats->push_back({at,reverse?-pi:0.});
            if(draw)m.mount(s.k47() && !p.green && (j==1 || j==4)?sage:seat,{at,{direction,0,0},{0,direction,0},{0,0,1}});
            m.box(Iron,{row,y,1.291},{.356,.294,.029});
            m.box(Console,{row,y,1.438},{.234,.152,.293});
            m.box(Alloy,{row,y,1.586},{.342,.391,.069});
            if(kamome && p.paired && j%2==0){
                // Shared arm console, split lid and paired sockets.
                double mid=y+.316;
                m.box(Seal,{row+.057,mid,1.897},{.459,.128,.064});
                for(double side:{-1.,1.}){
                    m.box(Oak,{row+.064,mid+.029*side,1.938},{.422,.055,.018});
                    for(double d:{-.006,.006})
                        m.box(Silver,{row+.289,mid+.031*side+d,1.897},{.005,.004,.017});
                }
            }
            if(p.green && i<p.rows-1){
                for(double side:{-1.,1.})m.beam(Alloy,{row-.059,y+.169*side,1.447},
                                         {row-.291,y+.169*side,1.379},.023,.021);
                m.box(Iron,{row-.299,y,1.38},{.19,.352,.033});
                m.box(Carpet,{row-.299,y,1.406},{.178,.333,.023});
            }
        }
    }
}
}
