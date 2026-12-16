#pragma once
#include "Max.h"

static void checkMax(){
    constexpr int E1[]={86,121,121,135,124,110,110,91,75,91,91,80};
    constexpr int E4[]={75,133,119,124,110,122,91,43};
    for(bool first:{false,true}){
        const auto s=ridePreset(first?Series::MaxE1:Series::MaxE4);
        assert(s.maxSet() && s.speedKmh==240 && s.e1()==first && s.cars==(first?12:8));
        assert(std::abs(s.trainLength()-(first?302.1:201.4))<.001);
        assert(s.installedKW()==(first?9840.:6720.) && s.tareTonnes()==(first?692.5:428.));
        int total=0,premium=0,level=0,snacks=0,collectors=0;
        for(int i=0;i<s.cars;i++){
            const auto role=roleOf(s,i);
            const bool rear=role==Car::Tail;
            const maxi::Plan p{first,i};
            assert(s.length(i)==p.length() && std::abs(s.halfWidth()*2.-3.38)<1.e-6);
            assert(p.places()==(first?E1[i]:E4[i]));
            assert(p.six()==(i<(first?4:3)));
            assert(p.kiosk()==(i==(first?7:4)));
            assert(p.cartLift()==(!first && i==4));
            if(p.cartLift()){
                Model shaft;
                deckFloors(shaft,s,4.485,0,i,true);
                checkMesh(shaft);
                for(double z:{lowerDeck+.53,platform+.68,upperDeck+.49}){
                    // The platform travels behind a clear cut through the centre
                    // of the cabinet, within two fixed steel runners.
                    V c{-p.liftSill()-.51,0,z};
                    assert(obstruction(s,shaft,c,{c.x+1.142,0,z})==Count);
                    assert(obstruction(s,shaft,c,c+V{.001,.39,0})!=Count);
                }
            }
            snacks+=p.kiosk();
            Seating seats;
            Doors doors;
            Model arm;
            auto car=buildCar(s,role,{.seats=&seats,.separateChairs=true,.collector=collectorOn(s,i),.oneWay=true,.doors=&doors,
                                      .pantograph=&arm,.carIndex=i});
            checkMesh(car);
            assert(seats.size()==size_t(p.places()));
            if(arm.triangles()){checkMesh(arm);collectors++;}
            size_t cursor=0;
            for(int floor:{0,1,2}){
                if(!p.rows(floor))continue;
                int places=0;
                checkMesh(maxi::chair(p,p.style(floor)));
                for(int row=0;row<p.rows(floor);row++){
                    const double d=p.row(floor,row);
                    const double x=rear?d-p.length():-d;
                    const double z=floor==2?2.473:floor?3.32:1.575;
                    if(floor!=2)assert(d>p.a()+p.flight() && d<p.b()-p.flight());
                    const int n=p.count(floor,row);
                    for(int k:{-1,1}){
                        // Both window reveals must leave the middle of the glass clear.
                        V a{x,1.442*k,z},b{x+.001,1.791*k,z};
                        assert(obstruction(s,car,a,b)==Count);
                    }
                    for(int j=0;j<n;j++){
                        auto [pos,dir]=seats.at(cursor++);
                        assert(std::abs(pos.x-x)<1.e-6 && std::abs(dir-(rear?pi:0.))<1.e-6);
                        assert(std::abs(pos.z-maxi::cushion(floor))<1.e-6 && std::abs(pos.y)<1.29);
                        for(int a=1;a<=j;a++)assert(std::abs(pos.y-seats[cursor-a-1].position.y)>.42);
                    }
                    places+=n;
                }
                assert(places==(floor==2?p.flat():floor==1?p.upper():p.lower()));
                if(floor==1 && p.green())premium+=places;
                if(floor==2)level+=places;
                total+=places;
            }
            assert(cursor==seats.size());
            assert(doorGroups(s,role,i)==2);
            for(int j:{0,1}){
                checkMesh(doors[j]);
                auto shift=doorPosition(s,1.,j,role,i);
                for(double u:{-.414,0.,.414}){
                    double x=entryCenter(s,role,j,i)+u*maxi::gateWidth(p,j);
                    V a{x,1.412,1.832},b{x+.001,1.793,1.832};
                    assert(obstruction(s,car,a,b)==Count);
                    assert(obstruction(s,doors[j],a,b)!=Count);
                    assert(obstruction(s,doors[j],a-shift,b-shift)==Count);
                }
            }
        }
        assert(snacks==1 && collectors==2);
        assert(premium==(first?102:54) && level==(first?28:40));
        assert(total==(first?1235:817) && estimate(s).capacity==total);
    }
}

static void checkMaxPair(){
    const auto s=ridePreset(Series::MaxTwin);
    assert(s.maxPair() && s.maxSet() && !s.e1() && s.speedKmh==240 && s.cars==16);
    auto unit=ridePreset(Series::MaxE4);
    assert(std::abs(s.trainLength()-402.4)<1.e-6 && estimate(s).capacity==1634);
    assert(s.installedKW()==unit.installedKW()*2 && s.tareTonnes()==unit.tareTonnes()*2);
    int total=0,collectors=0;
    for(int i=0;i<s.cars;i++){
        const int local=i%8;
        const auto role=roleOf(s,i);
        const auto expected=roleOf(unit,local);
        assert(std::abs(s.carOffset(i)-unit.carOffset(local)-(i<8?0.:201.))<1.e-6);
        assert(s.length(i)==unit.length(local) && axles(s,role,i)==axles(unit,expected,local));
        assert(collectorOn(s,i)==collectorOn(unit,local));
        collectors+=collectorOn(s,i);
        Seating seats;
        Doors doors;
        auto car=buildCar(s,role,{.seats=&seats,.separateChairs=true,.collector=collectorOn(s,i),
                                  .oneWay=true,.doors=&doors,.carIndex=i});
        checkMesh(car);
        assert(car.meshes.contains(i<8?Safflower:Stripe));
        assert(!car.meshes.contains(i<8?Stripe:Safflower));
        if(i==7 || i==8){
            assert(car.lamps.empty());
            // The full service model uses the two open covers, head,
            // hoses and bulkhead from the showroom on the inner cars.
            assert(car.meshes.contains(Bronze) && car.meshes.contains(Rubber));
        }else if(i==0 || i==15)assert(!car.lamps.empty());
        const maxi::Plan plan{false,local,i>=8};
        assert(plan.number()==i+1 && seats.size()==size_t(plan.places()));
        total+=seats.size();
        for(int j:{0,1}){
            double x=entryCenter(s,role,j,i);
            assert(std::abs(x-entryCenter(unit,expected,j,local))<1.e-6);
            V a{x,1.419,1.847},b{x+.001,1.786,1.847};
            auto shift=doorPosition(s,1.,j,role,i);
            assert(obstruction(s,car,a,b)==Count);
            assert(obstruction(s,doors[j],a,b)!=Count);
            assert(obstruction(s,doors[j],a-shift,b-shift)==Count);
        }
    }
    assert(total==1634 && collectors==4);
    for(bool reverse:{false,true})for(int i=-20;i<80;i++){
        const double distance=i*15.527;
        const auto a=carriage(distance,7,s,2.53,nullptr,reverse);
        const auto b=carriage(distance,8,s,2.53,nullptr,reverse);
        assert((a.point({-s.length(7)+maxRecess,0,1.092})-b.point({-maxRecess,0,1.092})).norm()<1.e-6);
    }
}
