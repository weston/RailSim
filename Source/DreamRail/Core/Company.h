#pragma once
#include "Journey.h"
#include <algorithm>
#include <optional>

namespace rail {
using Yen=std::int64_t;
inline constexpr int maxServices=3;
inline constexpr double serviceOffset(int index){return 13.+index*10.;}
inline constexpr const char* stops[]={"Aobane","Hinode"};
struct Estimate {
    int capacity;
    Yen build,energy,upkeep;
    static constexpr Yen driver=1800;
    Yen running()const{return driver+energy+upkeep;}
};
Estimate estimate(const Spec& spec);
struct Town {
    int waiting=0;
    double fraction=0;
    std::int64_t delivered=0;
    int goods=80;
    double goodsFraction=0;
    std::int64_t tonnes=0;
    std::int64_t traffic()const{return delivered+tonnes;}
    int level()const{return traffic()>=1500?3:traffic()>=650?2:traffic()>=200?1:0;}
};
struct Ledger {
    Yen tickets=0,operations=0;
    std::int64_t riders=0;
    std::int64_t tonnes=0;
    Yen freight=0;
    Yen sales()const{return tickets+freight;}
    Yen profit()const{return sales()-operations;}
};
struct Service {
    Spec design;
    std::optional<Spec> replacement;
    Motion run;
    int direction=1,load=0,fare=0;
    double dwell=6;
    int destination()const{return direction>0?1:0;}
    bool atStation()const{return dwell>0;}
    Ledger total;
};
class Company {
    double remainder=0;
    void step(int manual,Controls input);
    void board(Service& train);
    void arrive(Service& train);
public:
    static constexpr Yen budget=185000,connection=80000,extraTrack=20000;
    static constexpr int daySeconds=240,freightRate=950;
    static constexpr int speeds[]={0,1,4,12};
    std::array<Town,2> towns{{{168},{126}}};
    std::array<Service,maxServices> trains{};
    int count=0,rate=1,fare=400;
    bool open=false;
    std::int64_t ticks=0;
    Yen invested=0,aid=0,retiredCost=0;
    Ledger today,total;
    Yen cash()const{return budget+aid+total.profit()-invested;}
    int day()const{return int(ticks/(daySeconds*120))+1;}
    int slots()const{return std::max(int(open),count);}
    double substep()const{return remainder;}
    Motion displayMotion(int index)const{
        const auto& train=trains[index];
        return train.run.displayed(remainder,train.direction,endOfLine);
    }
    Yen price(const Spec& s)const{return estimate(s).build+(count?extraTrack:0);}
    bool connect();
    bool order(const Spec& design);
    Yen exchangePrice(int index,const Spec& design)const;
    bool exchange(int index,const Spec& design);
    bool setFare(int amount);
    void tick(double dt,int manual=-1,Controls input={});
    const char* advice()const;
    std::string save(const Spec& draft)const;
    bool load(std::string_view data,Spec& draft);
};
}
