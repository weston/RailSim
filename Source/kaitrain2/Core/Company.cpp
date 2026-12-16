#include "Company.h"
#include "Azusa.h"
#include "Saloon.h"
#include <algorithm>
#include <iomanip>
#include <sstream>

namespace rail {
namespace {
constexpr double stepTime=1./120.;
constexpr int limit=1200;
constexpr int maxFare=600,minFare=250;
bool allowedFare(int fare){return fare>=minFare && fare<=maxFare && fare%50==0;}
}
Estimate estimate(const Spec& s){
    // Seated + standing capacity. Both driving cabs displace paying passengers.
    int perCar=s.commuter()?98:s.series==Series::Sunrise?44:s.series==Series::E259?52:64;
    int capacity=perCar*s.cars-int(s.nose()*4)+(s.maxSeries()?54*(s.cars-2):0);
    if(!s.conventional() && s.cars>4)capacity=bulletSeats(s);
    else if(s.seto())capacity=2*21+2*26+20+14+30;
    else if(s.gse())capacity=2*(56+60+64)+40;
    else if(s.lse())capacity=2*50+5*44+30+2*36+32;
    else if(s.vse())capacity=2*48+6*40+12+10;
    else if(s.kansai())capacity=198+54;
    else if(s.sonic())capacity=314;
    else if(s.azusa())capacity=azusa::seats();
    else if(s.narita())capacity=40+56*3+54+28;
    else if(s.skyliner())capacity=40*2+56*4+52+42;
    else if(s.laview())capacity=26+5*60+2*48;
    // The two observation decks, lounge and dining places aren't berths.
    else if(s.nanatsu())capacity=2*(1+2+3+2+2);
    else if(s.shiki())capacity=5*6+4;
    else if(s.mizukaze())capacity=5*6+4; // 13 twins, two bunks and a suite with two fold-outs.
    // In car 4 café places are shared by passengers with a seat elsewhere.
    else if(s.saphir())capacity=20+2*20+14+36+30+24;
    else if(s.spacia())capacity=20+35+2*56+22+23;
    else if(s.hinotori())capacity=21*2+52*3+40+48+41;
    else if(s.shima())capacity=27+28+26+30+27; // Café chairs are shared.
    else if(s.kihaPair())capacity=2*96;
    else if(s.osaka400())capacity=2*125+3*139+140;
    else if(s.ginzaSet())capacity=2*93+4*106;
    else if(s.jnrLocal())capacity=2*136+8*144+(s.yate25()?154:0);
    else if(ls01(s))capacity=1197;
    else if(yamanote(s))capacity=142*2+160*9;
    else if(shonan(s))capacity=135*2+161*2+160*4+90*2;
    else if(chuo(s))capacity=142*2+160*7+155+86+94;
    else if(s.aichi())capacity=12*45;
    else if(s.annaka())capacity=483; // whole tonnes from 12 x 40.3 t
    else if(s.kintaro())capacity=256; // whole tonnes from 24 x 10.7 t
    else if(s.momotaro())capacity=(s.cars-1)*5*5;
    else if(s.railCargo())capacity=322; // 28 loaded units at 11.5 t gross
    else if(s.freight())capacity=(s.cars-1)*(s.bodySeries()==Series::EH500?38:30)+(s.series==Series::M250?16:0);
    // Only reserved seats count. Keep the dining room and the
    // observation lounge available to passengers with tickets.
    else if(s.imperial())capacity=28+25+10+16+30;
    else if(s.kyuroku())capacity=88+80;
    else if(s.degoichi())capacity=48+3*88+2*80;
    else if(s.umekoji())capacity=108+100;
    else if(s.swallow())capacity=48+5*80+5*44+14;
    else if(s.hitoyoshi())capacity=40+48+44;
    else if(s.ginga())capacity=32+62+64+18;
    else if(s.shitsugen())capacity=2*36+40+2*64;
    else if(s.yamaguchi())capacity=46+72+40+64+23;
    else if(s.paleo())capacity=80+2*88+68;
    else if(s.takasaki())capacity=2*80+4*88;
    else if(s.steam())capacity=(s.cars-1)*52;
    else if(s.category()==Group::Luxury && !s.splitLevel())capacity=32*(s.cars-int(s.locomotive()));
    else if(s.scenic())capacity=(s.cars*44)-int(s.nose()*2);
    else if(s.series==Series::Bullet100)capacity+=42*(s.cars-2);
    Yen build=12000+s.cars*(11000+(s.splitLevel()?2500:0))+s.speedKmh*65+s.noseCm*3;
    Yen energy=Yen(s.type().tonnes*s.cars*14)+s.speedKmh*4+(s.series==Series::KiHa40?900:0);
    Yen upkeep=s.cars*460+s.speedKmh*3+(s.splitLevel()?850:0);
    return {capacity,build,energy,upkeep};
}
bool Company::connect(){
    if(open || cash()<connection)return false;
    open=true;invested+=connection;return true;
}
bool Company::order(const Spec& design){
    if(!open || count>=maxServices || !valid(design) || cash()<price(design))return false;
    invested+=price(design);
    trains[count++].design=design;
    return true;
}
Yen Company::exchangePrice(int index,const Spec& design)const{
    if(index<0 || index>=count || count<maxServices || !valid(design))return 0;
    const auto& t=trains[index];
    if(t.replacement || design==t.design)return 0;
    // Reuse the existing track. Trade in up to 75% of the old train's value.
    return std::max<Yen>(5000,estimate(design).build-estimate(t.design).build*3/4);
}
bool Company::exchange(int index,const Spec& design){
    Yen cost=exchangePrice(index,design);
    if(!cost || cost>cash())return false;
    auto& t=trains[index];
    retiredCost+=estimate(t.design).build+cost-estimate(design).build;
    invested+=cost;
    t.replacement=design;
    return true;
}
bool Company::setFare(int amount){
    if(!allowedFare(amount))return false;
    fare=amount;return true;
}
void Company::board(Service& train){
    auto& origin=towns[1-train.destination()];
    // Open the doors first. Spread boarding across the five remaining seconds.
    int seats=estimate(train.design).capacity;
    int ready=int(seats*std::clamp(1.-train.dwell/5.,0.,1.));
    auto& queue=train.design.freight()?origin.goods:origin.waiting;
    int boarders=std::min(queue,std::max(0,ready-train.load));
    if(!train.fare && (boarders || !train.dwell))train.fare=train.design.freight()?freightRate:fare;
    train.load+=boarders;
    queue-=boarders;
}
void Company::arrive(Service& train){
    auto& stop=towns[train.destination()];
    if(train.design.freight())stop.tonnes+=train.load;
    else stop.delivered+=train.load;
    for(auto ledger:{&train.total,&today,&total}){
        if(train.design.freight()){
            ledger->freight+=train.load*train.fare;
            ledger->tonnes+=train.load;
        }else{
            ledger->tickets+=train.load*train.fare;
            ledger->riders+=train.load;
        }
        ledger->operations+=estimate(train.design).running();
    }
    if(cash()<0)aid-=cash();
    if(train.replacement){
        train.design=*train.replacement;
        train.replacement.reset();
    }
    train.run.open=true;train.run.automatic=false;
    train.direction=-train.direction;train.load=0;train.fare=0;train.dwell=6;
}
void Company::step(int manual,Controls input){
    if(++ticks%(daySeconds*120)==0)today={};
    for(int i=0;i<2;++i){
        auto& town=towns[i];
        // Lower fares draw more travellers. Development increases both directions.
        double demand=(i?1.16:1.42)+.31*town.level()+.1*towns[1-i].level();
        town.goodsFraction+=stepTime*((i?.54:.72)+.16*town.level());
        if(town.goodsFraction>=1){
            town.goods=std::min(limit,town.goods+1);
            town.goodsFraction-=1;
        }
        town.fraction+=stepTime*demand*(1.+(400-fare)*.0026);
        if(town.fraction>=1){
            town.waiting=std::min(limit,town.waiting+1);
            town.fraction-=1;
        }
    }
    for(int i=0;i<count;i++){
        auto& train=trains[i];
        auto& run=train.run;
        if(train.atStation()){
            run.door=std::min(1.,run.door+stepTime*1.35);
            train.dwell=std::max(0.,train.dwell-stepTime);
            board(train);
            if(train.atStation())continue;
            if(i==manual && (!input.power || input.brake)){
                train.dwell=stepTime;
                continue;
            }
            run.open=false;
        }
        run.automatic=i!=manual;
        run.advance(train.design,run.automatic?Controls{}:input,stepTime,train.direction,train.design.freight()?train.load:0);
        double remaining=train.direction>0?endOfLine-run.position:run.position;
        if(remaining<=2 && run.speed==0)arrive(train);
    }
}
void Company::tick(double dt,int manual,Controls input){
    if(rate<0 || rate>3 || !std::isfinite(dt))return;
    remainder+=std::clamp(dt,0.,.25)*speeds[rate];
    while(remainder+1.e-10>=stepTime){
        remainder-=stepTime;step(manual,input);
    }
}
const char* Company::advice()const{
    if(!open)return "Buy the line to connect the two towns. The first track and both platforms are included.";
    if(!count)return "Choose a train in the factory, then start service. Your driver will make the return trip too.";
    if(trains[0].design.freight() && count==1)return "Freight earns 950 yen per tonne. Add a passenger train to take the people waiting.";
    if(count==1 && !total.riders)return "Tickets pay out at the next stop. Try 12× to speed up the trip.";
    if(count<maxServices && towns[0].waiting+towns[1].waiting>250)
        return "The platforms are busy. Try a double-decker or a commuter train to carry more people.";
    if(towns[0].waiting+towns[1].waiting<60)return "Plenty of seats! A lower fare will bring more riders.";
    if(count==maxServices)return "All three tracks are busy. Try adjusting the fare to balance queues and income.";
    return "Drive a train yourself or take a window seat. Your crew keeps the other trains moving.";
}

std::string Company::save(const Spec& draft)const{
    std::ostringstream out;
    out.imbue(std::locale::classic());
    out<<std::setprecision(17)<<"kaitrain2Company 2\n"<<encode(draft)
       <<ticks<<' '<<remainder<<' '<<open<<' '<<count<<' '<<fare<<' '<<invested<<' '<<aid<<' '<<retiredCost<<'\n';
    auto ledger=[&](const Ledger& l){out<<l.tickets<<' '<<l.operations<<' '<<l.riders<<' '<<l.tonnes<<' '<<l.freight<<'\n';};
    ledger(today);ledger(total);
    for(const auto& t:towns)out<<t.waiting<<' '<<t.fraction<<' '<<t.delivered<<' '<<t.goods<<' '<<t.goodsFraction<<' '<<t.tonnes<<'\n';
    for(int i=0;i<count;i++){
        auto& t=trains[i];auto& r=t.run;
        out<<encode(t.design)<<t.direction<<' '<<t.load<<' '<<t.fare<<' '<<t.dwell<<' '
           <<r.position<<' '<<r.speed<<' '<<r.acceleration<<' '<<r.door<<'\n';
        ledger(t.total);
        out<<(t.replacement?encode(*t.replacement):"-\n");
    }
    return out.str();
}
bool Company::load(std::string_view data,Spec& draft){
    if(data.size()>8192)return false;
    Company c;
    std::istringstream in{std::string(data)};
    in.imbue(std::locale::classic());
    std::string word;Spec design;int version=0;
    if(!(in>>word>>version) || (word!="kaitrain2Company" && word!="DreamRailCompany") || (version!=1 && version!=2) ||
       !(in>>word) || !decode(word,design))return false;
    auto range=[](double value,double lo,double hi){return value>=lo && value<=hi;};
    auto ledger=[&](Ledger& l){
        if(!(in>>l.tickets>>l.operations>>l.riders))return false;
        if(version==2 && !(in>>l.tonnes>>l.freight))return false;
        return range(l.tonnes,0,1e12) && l.freight==l.tonnes*freightRate && range(l.tickets,0,1e15) &&
            range(l.operations,0,1e15) && range(l.riders,0,1e12) &&
            l.tickets>=l.riders*minFare && l.tickets<=l.riders*maxFare;
    };
    if(!(in>>c.ticks>>c.remainder>>c.open>>c.count>>c.fare>>c.invested>>c.aid>>c.retiredCost)
        || !range(c.ticks,0,1e12) || !range(c.remainder,-1e-9,stepTime)
        || c.count<0 || c.count>(c.open?maxServices:0) || !allowedFare(c.fare)
        || !range(c.retiredCost,0,1e15) || (c.retiredCost && c.count<maxServices)
        || !range(c.aid,0,1e15) || !ledger(c.today) || !ledger(c.total)
        || c.today.tonnes>c.total.tonnes || c.today.riders>c.total.riders || c.today.tickets>c.total.tickets
        || c.today.operations>c.total.operations)return false;
    for(auto& t:c.towns){
        if(!(in>>t.waiting>>t.fraction>>t.delivered) || t.waiting<0 || t.waiting>limit ||
            !range(t.fraction,0,1) || !range(t.delivered,0,1e12))return false;
        if(version==2 && (!(in>>t.goods>>t.goodsFraction>>t.tonnes) || t.goods<0 || t.goods>limit ||
            !range(t.goodsFraction,0,1) || !range(t.tonnes,0,1e12)))return false;
    }
    Ledger check;
    Yen capital=c.open?connection:0;
    for(int i=0;i<c.count;i++){
        auto& t=c.trains[i];auto& r=t.run;
        if(!(in>>word) || !decode(word,t.design) ||
            !(in>>t.direction>>t.load>>t.fare>>t.dwell>>r.position>>r.speed>>r.acceleration>>r.door) ||
            (t.direction!=1 && t.direction!=-1) || t.load<0 || t.load>estimate(t.design).capacity ||
            !range(t.dwell,0,6) || !range(r.position,0,endOfLine) || !range(r.speed,0,150) ||
            !range(r.acceleration,-2,2) || !range(r.door,0,1) || (r.speed && r.door) || !ledger(t.total))return false;
        bool rateOK=t.design.freight()?t.fare==freightRate:allowedFare(t.fare);
        r.open=t.atStation();r.automatic=!r.open;
        if(r.open){
            if(((t.load || t.fare) && !rateOK) || r.speed || (t.direction==1?r.position:endOfLine-r.position)>2)return false;
        }else if(!rateOK)return false;
        check.tonnes+=t.total.tonnes;
        check.tickets+=t.total.tickets;check.operations+=t.total.operations;check.riders+=t.total.riders;
        if(!(in>>word))return false;
        if(word!="-"){
            Spec next;
            if(c.count<maxServices || !decode(word,next) || next==t.design)return false;
            t.replacement=next;
        }
        capital+=estimate(t.replacement.value_or(t.design)).build+(i?extraTrack:0);
    }
    if(!(in>>std::ws).eof() || c.invested!=capital+c.retiredCost || check.tickets!=c.total.tickets ||
        check.operations!=c.total.operations || check.riders!=c.total.riders ||
        check.tonnes!=c.total.tonnes || c.towns[0].tonnes+c.towns[1].tonnes!=check.tonnes ||
        c.towns[0].delivered+c.towns[1].delivered!=check.riders || c.cash()<0)return false;
    *this=c;draft=design;return true;
}
}
