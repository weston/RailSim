#pragma once
#include "Ginza.h"

static void checkGinza(){
    for(auto type:{Series::Ginza,Series::GinzaRetro}){
        auto s=ridePreset(type);
        assert(s.cars==6 && s.ginzaSet() && !preset(type).ginzaSet());
        assert(s.speedKmh==65 && estimate(s).capacity==610);
        assert(std::abs(s.trainLength()-96.)<1.e-6 && std::abs(s.halfWidth()-1.275)<1.e-6);
        checkBlades(s);
        size_t total=0;
        for(int i=0;i<6;i++){
            assert(s.carOffset(i)==(i?i*16.+.25:0.) && !collectorOn(s,i));
            Car role=roleOf(s,i);
            bool end=role!=Car::Coach;
            auto ax=mechanism(s,role,i);
            assert(ax.size()==4 && ax[0].radius==.43 && std::abs(ax[2].x-ax[3].x-2.)<1.e-7);
            Seating seats;
            Doors leaves;
            Model car=buildCar(s,role,{.seats=&seats,.doors=&leaves,.carIndex=i});
            checkMesh(car);
            checkLampPositions(s,car,role,true);
            assert(car.lamps.size()==size_t(!end?0:!i && s.ginzaRetro()?1:2));
            assert(car.triangles()<170000);
            assert(car.meshes.contains(DeckLamp)==s.ginzaRetro());
            assert(car.meshes.contains(s.ginzaRetro()?RiverWeave:GoldWeave));
            assert(seats.size()==size_t(end?28:s.ginzaRetro()?36:40));
            assert(localEntries(s,i)==3 && doorGroups(s,role,i)==2);
            for(int j=0;j<2;j++){
                checkMesh(leaves[j]);
                auto shift=doorPosition(s,1.,j,role,i);
                assert(shift.y==0 && shift.x==(j?.669:-.669));
                for(int d=0;d<3;d++){
                    double entry=entryCenter(s,role,d,i);
                    for(auto& [id,mesh]:leaves[j].meshes)
                        for(auto v:mesh.vertices)assert(std::abs(v.x+shift.x-entry)>.65);
                    for(auto p:seats)assert(std::abs(p.position.x-entry)>.877);
                }
            }
            total+=seats.size();
        }
        assert(total==size_t(s.ginzaRetro()?200:216));
    }
}

static void checkOsaka400(){
    const Spec s=ridePreset(Series::Osaka);
    assert(s.osaka400() && s.metroSet() && !s.ginzaSet() && !preset(s.series).osaka400());
    assert(s.cars==6 && s.speedKmh==95 && estimate(s).capacity==807);
    assert(std::abs(s.trainLength()-112.6)<1.e-6 && s.halfWidth()==1.4);
    checkBlades(s);
    constexpr int chairs[]={27,39,39,27,39,27};
    int total=0;
    for(int i=0;i<s.cars;i++){
        Car role=roleOf(s,i);
        assert(std::abs(s.carOffset(i)-(i?i*18.7+.55:0.))<1.e-6);
        assert(!collectorOn(s,i));
        auto ax=axles(s,role,i);
        assert(std::abs(ax[0]-ax[1]-2.1)<.00001);
        assert(std::abs((ax[0]+ax[1]-ax[2]-ax[3])*.5-12.6)<.00001);
        Seating places;
        Doors leaves;
        auto car=buildCar(s,role,{.seats=&places,.doors=&leaves,.carIndex=i});
        checkMesh(car);
        checkLampPositions(s,car,role,true);
        assert(car.lamps.size()==size_t(i==0?16:i==5?8:0));
        assert(car.triangles()<200000);
        assert(places.size()==size_t(chairs[i]));
        int forward=0,back=0;
        for(auto seat:places){
            if(std::abs(std::cos(seat.facing))>.9){
                if(seat.facing==0)forward++;
                else back++;
            }
            for(int j=0;j<4;j++){
                const double c=entryCenter(s,role,j,i);
                assert(std::abs(seat.position.x-c)>.861);
            }
        }
        assert(forward==(i==3?9:0) && back==forward);
        assert(car.meshes.contains(CharcoalWeave)==(i==3));
        assert(car.meshes.contains(IndigoWeave)==(role==Car::Coach));
        total+=int(places.size());
        for(int l=0;l<2;l++){
            checkMesh(leaves[l]);
            const auto shift=doorPosition(s,1.,l,role,i);
            assert(shift.y==0. && std::abs(shift.x)==.669);
            for(const auto& [key,part]:leaves[l].meshes){
                for(auto v:part.vertices)for(int j=0;j<4;j++)
                    assert(std::abs(v.x+shift.x-entryCenter(s,role,j,i))>.65);
            }
        }
    }
    assert(total==198);
}
