#pragma once
#include "EastI.h"

static void checkS51(){
    const auto s=ridePreset(Series::E926);
    assert(!preset(s.series).eastI() && s.eastI() && s.cars==6);
    assert(s.speedKmh==275 && std::abs(s.trainLength()-128.)<1.e-6);
    assert(s.halfWidth()==1.4725 && s.type().tonnes*s.cars==275);
    const int places[]={6,8,12,4,12,4};
    const int windows[]={15,11,20,9,14,6}; // also includes one fixed gate per car
    int total=0;
    for(int i=0;i<s.cars;i++){
        auto role=roleOf(s,i);
        Doors doors;
        Seating seats;
        Model arm,trucks;
        auto car=buildCar(s,role,{.seats=&seats,.trucks=&trucks,.collector=collectorOn(s,i),.doors=&doors,
                                  .pantograph=&arm,.carIndex=i});
        checkMesh(car);checkMesh(trucks);checkMesh(doors[0]);
        assert(doorGroups(s,role,i)==1 && !doors[1].triangles());
        assert(car.lamps.size()==(i==0?6:i==5?2:0));
        assert(seats.size()==size_t(places[i]));
        const double gate=entryCenter(s,role,0,i);
        const auto open=doorPosition(s,1.,0,role,i);
        assert(open.y>.11 && (open.x>0)==(role==Car::Coach));
        for(double d:{-.334,0.,.334}){
            const V a{gate+d-.001,1.367,1.467},b{gate+d+.001,1.517,1.467};
            assert(obstruction(s,car,a,b)==Count);
            assert(obstruction(s,doors[0],a,b)!=Count);
            assert(obstruction(s,doors[0],a-open,b-open)==Count);
        }
        for(auto& place:seats){
            assert(place.position.x<0 && place.position.x>-s.length(i));
            assert(std::abs(place.position.x-gate)>1.03);
            total++;
        }
        int sidePanes=0;
        for(auto& v:car.meshes.at(Glazing).vertices)if(v.u<0.)sidePanes++;
        assert(sidePanes==windows[i]*64);
        if(i%2){
            checkMesh(arm);
            assert(arm.meshes.contains(Copper)==(i==3));
        }else assert(!arm.triangles());
        const auto ax=mechanism(s,role,i);
        assert(ax.size()==4 && trucks.meshes.contains(CabTurquoise)==(i==2));
        for(int j=0;j<4;j++){
            assert(ax[j].radius==(i==2?.41:.43));
            assert(ax[j].x==axles(s,role)[j]);
        }
        if(i==2){
            const V desk{-4.35,0,2.636},eye{-5.928,0,2.541};
            assert(obstruction(s,car,eye,desk-V{.097,0,0})==Count);
            assert(obstruction(s,car,eye,desk)!=Count);
        }
    }
    assert(estimate(s).capacity==total && total==46);
}
