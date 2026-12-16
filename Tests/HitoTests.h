#pragma once
#include "Hito.h"

static void checkHito(){
    const auto s=ridePreset(Series::Hitoyoshi);
    assert(s.hitoyoshi() && !preset(s.series).hitoyoshi());
    assert(s.bodySeries()==Series::Mogul && s.cars==4 && s.speedKmh==85);
    assert(std::abs(s.trainLength()-76.765)<1.e-6 && estimate(s).capacity==132);
    assert(!valid(s));
    auto lead=buildCar(s,Car::Lead,{.oneWay=true});
    checkLampPositions(s,lead,Car::Lead,true);
    auto layout=steamLayout(s.series);
    auto ax=layout.tenderX(s);
    assert(ax.axles==3 && ax.x[0]<-s.nose()-3.3 && ax.x[2]>-s.length()+.77);
    assert(std::abs(ax.x[0]+ax.x[2]-2*ax.x[1])<1.e-7);
    int tender=0;
    for(auto part:mechanism(s,Car::Lead))
        if(part.kind==Part::Axle && part.x<-s.nose()-2.9)tender++;
    assert(tender==3);
    size_t counts[]={0,40,48,44};
    for(int i=1;i<=3;i++){
        hito::Plan plan{i};
        assert(std::abs(s.carOffset(i)-s.carOffset(i-1)-s.length(i-1)-s.gap())<1.e-6);
        auto role=roleOf(s,i);
        auto a=axles(s,role,i);
        assert(!drivingCab(s,role,true) && std::abs(a[0]-a[1]-2.1)<1.e-7);
        assert(std::abs(a[0]-a[2]-14.)<1.e-7);
        Seating seats;
        Model trucks;
        Doors doors;
        auto car=buildCar(s,role,{.seats=&seats,.trucks=&trucks,.oneWay=true,.doors=&doors,.carIndex=i});
        checkMesh(car);checkMesh(trucks);
        checkLampPositions(s,car,role,true);
        assert(doorGroups(s,role,i)==1 && seats.size()==counts[i]);
        int left=0;
        for(auto [p,dir]:seats){
            assert(dir==0 || dir==pi);
            assert(std::abs(p.z-1.692)<1.e-6 && std::abs(p.y)<1.08);
            double d=-p.x+.026*std::cos(dir);
            int j=int(std::round((d-plan.bay())/plan.pitch()));
            assert(j>=0 && j<13 && std::abs(d-plan.seat(j))<1.e-6);
            if(p.y>0)left++;
        }
        assert(left==(plan.buffet()?26:static_cast<int>(counts[i])/2));
        if(!plan.buffet()){
            double x=plan.leading()?0.:-19.5;
            for(double y:{-.87,0.,.87})for(double z:{1.564,2.598}){
                V eye{x-.422,y,z},target{x+.422,y,z};
                assert(obstruction(s,car,eye,target)==Count);
            }
        }
        checkMesh(doors[0]);
        double x=entryCenter(s,role,0,i);
        assert(std::abs(x+plan.door())<1.e-7);
        for(double dx:{-.314,0.,.314}){
            V start{x+dx,1.19,1.781},end{x+dx+.001,1.596,1.781};
            assert(obstruction(s,car,start,end)==Count);
            for(double t:{0.,1.}){
                auto shift=doorPosition(s,t,0,role,i);
                assert((obstruction(s,doors[0],start-shift,end-shift)==Count)==(t==1.));
            }
        }
        assert(buildCar(s,role,{.oneWay=true,.carIndex=i}).triangles()==
               car.triangles()+trucks.triangles()+doors[0].triangles());
    }
}
