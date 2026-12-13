#include "Play.h"
static void checkCompany(){
    using namespace rail;
    for(int i=0;i<maxServices;i++){
        for(int j=0;j<lineSections;j++){
            auto trackModel=buildServiceSection(i,j);checkMesh(trackModel);
            assert(trackModel.meshes.count(Hinode)==(j==lineSections-1));
            assert(trackModel.meshes.count(Midori)==(j==0));
        }
    }
    for(int town:{0,1})for(int level=0;level<=3;level++)checkMesh(buildDistrict(town,level));
    Play p;auto& c=p.company;
    assert(p.office && c.cash()==185000 && !c.order({}) && !p.visit(0,false));
    assert(c.connect() && !c.connect() && c.cash()==105000);
    assert(p.begin() && !p.office);
    p.select(Series::E235);p.cycle(2);p.cycle(0);
    Spec custom=p.game.train;
    assert(custom.cars==2 && custom.paint==Finish::Orange && p.draft()==Spec{});
    p.finish(true);assert(p.office && p.draft()==custom);
    assert(c.order(custom) && c.count==1 && !c.order(preset(Series::E7)));
    assert(c.cash()==105000-estimate(custom).build);
    auto& first=c.trains[0];
    assert(!c.setFare(0) && !c.setFare(700) && !c.setFare(401));
    c.rate=0;auto start=c.save(custom);
    for(int i=0;i<100;++i)p.tick(.1,{});
    assert(c.save(custom)==start);
    c.rate=1;
    for(int i=0;i<30;i++)p.tick(.1,{});
    assert(first.atStation() && first.load>0 && first.load<estimate(custom).capacity);
    Company loading;Spec original;assert(loading.load(c.save(custom),original));
    assert(loading.trains[0].load==first.load && loading.trains[0].fare==400);
    c.rate=3;
    for(int i=0;i<20;++i)p.tick(.1,{});
    assert(first.run.speed>0 && first.load>0 && !c.total.tickets);
    int onboard=first.load;
    assert(first.fare==400 && c.setFare(500) && first.fare==400);
    auto state=c.save(custom);
    Company replica;Spec restored;
    assert(replica.load(state,restored) && custom==restored && state==replica.save(restored));
    replica.rate=c.rate;
    for(int i=0;i<10;i++){replica.tick(.1);p.tick(.1,{});}
    assert(c.save(custom)==replica.save(restored));
    for(auto invalid:{state+"garbage",state.substr(0,state.size()/2),std::string("DreamRailCompany 9"),std::string(8193,'x')}){
        assert(!replica.load(invalid,restored) && c.save(custom)==replica.save(restored));
    }
    assert(p.visit(0,true) && p.manual && p.game.view==View::Driver);
    auto speed=first.run.speed;
    for(int i=0;i<30;i++)p.tick(.1,{0,0,false,true});
    assert(first.run.speed<speed && p.game.run.position==first.run.position);
    p.view(View::Seat);assert(!p.manual);
    for(int i=0;i<1500 && first.direction==1;i++)p.tick(.1,{});
    assert(first.direction==-1 && first.atStation() && first.load==0);
    assert(c.total.riders==onboard && c.total.tickets==400*onboard && c.total.operations==estimate(custom).running());
    assert(c.towns[1].delivered==onboard && c.towns[0].delivered==0);
    p.view(View::Driver);
    assert(p.game.interiorCar()==custom.cars-1 && p.game.camera().target.x<p.game.camera().eye.x);
    for(int i=0;i<100;i++)p.tick(.1,{});
    assert(c.total.riders==onboard && first.atStation());
    for(int i=0;i<100;i++)p.tick(.1,{0,0,true,false});
    assert(first.fare==500 && first.run.position<endOfLine-12 && first.run.speed>1);
    p.manage();assert(p.office && !p.visiting() && p.workshop().offset==0);
    assert(p.begin());p.select(Series::MaxE4);p.finish(true);
    assert(first.design==custom && c.order(p.draft()));
    assert(estimate(p.draft()).capacity>estimate(Spec{}).capacity);
    assert(p.visit(1,false) && p.game.offset==serviceOffset(1));
    assert(p.visit(0,true) && p.game.offset==serviceOffset(0));
    p.manage();assert(p.game.train.series==Series::MaxE4);
    c.rate=3;
    for(int i=0;i<200;i++)p.tick(.1,{});
    assert(c.day()==2 && c.towns[0].delivered>0 && c.towns[1].level()>0);
    assert(c.today.riders<c.total.riders && c.trains[1].total.tickets>0);
    assert(c.order(Spec{}) && !c.order(custom));
    for(int i=0;i<500;i++)p.tick(.1,{});
    assert(replica.load(c.save(p.draft()),restored));
    assert(c.cash()==replica.cash() && c.total.riders==replica.total.riders);
    p.inspect(1);assert(p.camera().eye.x>1100);p.inspect(0);assert(p.camera().eye.x<80);
    p.follow(0);assert(p.survey==-1);
    auto old=first.design;auto funds=c.cash();auto cost=p.quote();auto next=p.draft();
    assert(cost>0 && old!=next && p.purchase() && p.draft()==old && c.cash()==funds-cost);
    assert(!p.purchase() && first.design==old && first.replacement==next);
    assert(replica.load(c.save(p.draft()),restored) && restored==old && replica.trains[0].replacement==next);
    assert(p.visit(0,false));
    for(int i=0;i<1300 && first.replacement;i++)p.tick(.1,{});
    assert(first.design==next && !first.replacement && first.atStation() && p.game.train==next);
    p.manage();
    assert(replica.load(c.save(p.draft()),restored) && replica.cash()==c.cash() && restored==old);
    auto validSave=c.save(p.draft());
    auto badSave=validSave;
    auto key=badSave.find(" "+std::to_string(c.invested)+" ");
    assert(key!=std::string::npos);
    badSave[key+1]='9';
    assert(!replica.load(badSave,restored) && replica.save(restored)==validSave);
    for(std::string bad:{"-1","99999999999999999999999","NaN","1e309"}){
        badSave=validSave;
        auto pos=badSave.find('\n',badSave.find('\n')+1)+1;
        badSave.replace(pos,badSave.find(' ',pos)-pos,bad);
        assert(!replica.load(badSave,restored) && replica.save(restored)==validSave);
    }
    Company low,high;
    low.setFare(250);high.setFare(600);
    for(int i=0;i<100;i++){low.tick(.1);high.tick(.1);}
    assert(low.towns[1].waiting>high.towns[1].waiting);
    for(int i=0;i<fleetSize;i++){
        Company trial;trial.rate=3;
        Spec s=preset(Series(i));
        assert(trial.connect() && trial.order(s));
        for(int k=0;k<250;k++)trial.tick(.1);
        assert(trial.towns[0].delivered>0 && trial.towns[1].delivered>0 && trial.total.profit()>0);
    }
    std::cout<<"Company round trips, reinvestment, control transfers and save replay passed. "
        <<c.total.riders<<" riders, "<<c.cash()<<" yen\n";
}
