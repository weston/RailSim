#pragma once
#include "Company.h"
#include "Studio.h"

namespace rail {
// The company owns the only motion state for a service. A visitor borrows
// its pose and controls, leaving the original workshop journey intact.
class Play : public Studio {
    Journey prototype;
    bool returnToOffice=false;
    void sync(){
        const auto& t=company.trains[active];
        if(game.train!=t.design){
            game.train=t.design;game.foot={game.train.door(),0,platform};
            game.deck=0;game.change(game.view);
        }
        game.run=t.run;game.run.automatic=!manual;
        game.remainder=company.substep();
        game.direction=t.direction;game.offset=serviceOffset(active);
    }
public:
    Company company;
    int active=-1,focus=0,survey=-1;
    bool office=true,manual=false;
    const Journey& workshop()const{return active<0?game:prototype;}
    Spec draft()const{return editing()?prototype.train:workshop().train;}
    bool visiting()const{return active>=0;}
    void manage(){
        if(editing())return;
        if(visiting())game=prototype;
        active=-1;office=true;manual=false;
    }
    void explore(){
        if(editing())return;
        manage();office=false;company.rate=1;
    }
    void follow(int index){
        if(index>=0 && index<company.count){focus=index;survey=-1;}
    }
    void inspect(int town){
        if(town==0 || town==1)survey=survey==town?-1:town;
    }
    Yen quote()const{
        if(!company.open)return Company::connection;
        if(company.count==maxServices)return company.exchangePrice(focus,game.train);
        return company.price(game.train);
    }
    bool purchase(){
        if(!office)return false;
        if(!company.open){survey=-1;return company.connect();}
        if(company.count<maxServices){
            if(!company.order(game.train))return false;
            follow(company.count-1);
        }else{
            if(!company.exchange(focus,game.train))return false;
            // Keep the retiring design available for the next factory edit.
            game.train=company.trains[focus].design;game.home();survey=-1;
        }
        return true;
    }
    bool visit(int index,bool drive){
        if(editing() || index<0 || index>=company.count)return false;
        if(!visiting())prototype=game;
        follow(index);active=index;manual=drive;office=false;company.rate=1;
        game=Journey{};game.train=company.trains[index].design;
        game.onboard=true;game.change(drive?View::Driver:View::Seat);
        sync();return true;
    }
    void control(bool drive){
        if(!visiting())return;
        manual=drive;sync();
    }
    void view(View target){
        if(visiting() && (target==View::Driver || target==View::Seat || target==View::Walk))
            control(target==View::Driver);
        game.change(target);
    }
    bool begin(){
        if(visiting() || editing())return false;
        returnToOffice=office;
        if(office)game.home();
        prototype=game;
        if(!Studio::begin())return false;
        office=false;return true;
    }
    void finish(bool accept){
        if(!editing())return;
        Studio::finish(accept);
        office=returnToOffice;returnToOffice=false;
    }
    void tick(double dt,Controls input){
        if(visiting() && (input.power || input.brake) && game.view==View::Driver)manual=true;
        company.tick(dt,manual?active:-1,input);
        if(visiting()){
            sync();game.walkAboard(dt,input);
        }else if(!office)game.tick(dt,input);
    }
    Camera camera()const{
        if(!office)return game.camera();
        if(survey>=0){
            auto station=track((survey?endOfLine:0.)-52.);
            return {station.point({48,-54,56}),station.point({0,32,-11}),64};
        }
        if(!company.count)return {{29,-17,13},{-9,company.open?9.:2.,.25},60};
        Frame f=track(company.displayMotion(focus).position-22.);
        f.origin.y+=serviceOffset(focus);
        return {f.point({43,51,34}),f.point({0,0,-4.-company.count*2.5}),58};
    }
};
}
