#pragma once
#include "Journey.h"
#include <algorithm>

namespace rail {
// Native hosts keep the old creation tools dormant while the game offers stock models.
inline constexpr bool showDesigner=false;
// Hosts handle disk IO and route platform input into these reversible design transactions.
class Studio {
    Spec original;
    std::vector<Spec> past, future;
    void swap(std::vector<Spec>& from,std::vector<Spec>& to){
        if(from.empty())return;
        to.push_back(game.train);game.train=from.back();from.pop_back();message.clear();
    }
public:
    Journey game;
    std::string message;
    bool editing()const{return game.view==View::Design;}
    bool begin(){
        if(editing())return false;
        game.change(View::Design);
        if(!editing())return false;
        original=game.train;past.clear();future.clear();message.clear();return true;
    }
    bool preview(const Proposal& p){
        if(!editing())return false;
        if(!p){message=p.error.empty()?"Please try a different design.":p.error;return false;}
        if(p.spec!=game.train){
            if(past.size()==32)past.erase(past.begin());
            past.push_back(game.train);future.clear();game.train=p.spec;
        }
        message.clear();return true;
    }
    void select(Series id){if(known(id))preview({preset(id),{}});}
    void next(int delta){select(Series(((int(game.train.series)+delta)%fleetSize+fleetSize)%fleetSize));}
    void cycle(int field,int amount=1) {
        Spec s=game.train;
        auto adjust=[&](int n,int step,int low,int high){
            int value=n+step*amount;return value>high?low:value<low?high:value;
        };
        switch(field){
            case 0:s.paint=Finish(adjust(int(s.paint),1,0,int(Finish::Count)-1));break;
            case 1:s.noseCm=adjust(s.noseCm,s.conventional()?25:75,s.minNose(),s.maxNose());break;
            case 2:s.cars=adjust(s.cars,1,2,4);break;
            case 3:s.speedKmh=adjust(s.speedKmh,40,60,500);break;
        }
        preview({s,{}});
    }
    void undo(){if(editing())swap(past,future);}
    void redo(){if(editing())swap(future,past);}
    void finish(bool accept){
        if(!editing())return;
        if(!accept)game.train=original;
        game.change(View::Walk);message.clear();
    }
};
}
