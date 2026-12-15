#pragma once
#include "Shima.h"

static void checkShimakaze(){
    const auto s=ridePreset(Series::Shimakaze);
    assert(!preset(s.series).shima() && s.shima() && s.cars==6 && s.speedKmh==130);
    assert(std::abs(s.trainLength()-125.2)<1.e-6);
    checkMesh(shima::chair());
    // Café patrons already have tickets elsewhere. Do not add the
    // nineteen places at the counter to the transport capacity.
    constexpr int tickets[]={27,28,0,26,30,27};
    int count=0,trucks=0;
    for(int i=0;i<6;i++){
        const auto role=roleOf(s,i);
        const auto p=shima::plan(i);
        assert(shellHeight(s,role,i)==(p.high()?4.15:3.782));
        Seating seats;
        Doors doors;
        Model arm,gear;
        const auto car=buildCar(s,role,{.seats=&seats,.separateChairs=true,.trucks=&gear,
            .doors=&doors,.pantograph=&arm,.carIndex=i});
        checkMesh(car);
        checkMesh(doors[0]);
        checkMesh(gear);
        assert(!doors[1].triangles() && seats.size()==size_t(tickets[i]));
        assert(car.lamps.size()==(i==0?4:i==5?2:0));
        assert(collectorOn(s,i)==p.motor());
        if(p.motor())checkMesh(arm);
        else assert(!arm.triangles());
        count+=int(seats.size());
        for(auto& seat:seats){
            auto v=seat.position;
            assert(v.x<0 && v.x>-s.length(i) && std::abs(v.y)<s.halfWidth()-.3);
            if(p.rows){
                assert(!seat.facing);
                const double d=i==5?s.length(i)+v.x:-v.x;
                const double row=(d-p.first)/shima::pitch;
                assert(row>-.001 && row<p.rows-.99 && std::abs(std::round(row)-row)<1.e-5);
                assert(std::abs(v.z-p.height()-.469)<1.e-6);
                if(i==1 && row<1.01)assert(v.y<0.);
            }
        }
        const auto wheels=mechanism(s,role);
        assert(wheels.size()==4);
        for(int n=0;n<4;n++){
            assert(wheels[n].radius==.44);
            if(n%2)assert(std::abs(wheels[n].x+2.2-wheels[n-1].x)<1.e-6);
        }
        trucks+=2;
        const auto gate=entryCenter(s,role,0,i);
        auto slide=doorPosition(s,1.,0,role,i);
        assert(std::abs(std::abs(slide.x)-.936)<1.e-6 && slide.y>.1 && (slide.x>0)==(i==0 || i==4));
        for(double z:{1.414,2.451}){
            for(double edge:{-.291,0.,.291}){
                double x=gate+edge;
                V a{x-.002,1.147,z},b{x+.002,1.55,z};
                assert(obstruction(s,car,a,b)==Count);
                assert((obstruction(s,doors[0],a,b)==Count)==(edge==0. && z>2.));
            }
        }
        if(i==0){
            const auto eye=driverEye(s,false,true);
            assert(obstruction(s,car,eye,{eye.x+85.,0.,0.})==Count);
            assert(obstruction(s,car,eye,speedDial(s)-V{.021,0,0})==Count);
        }
        if(p.cab()){
            const V a{-4.321,-.063,3.212},b{62.,0.,.694};
            auto flip=[&](V q){return V{-s.length()-q.x,-q.y,q.z};};
            assert((i?obstruction(s,car,flip(b),flip(a)):obstruction(s,car,a,b))==Count);
        }
        if(p.cafe()){
            for(double z:{1.365,3.232})for(int j=3;j<=6;j++){
                const double x=-shima::counter-j*shima::bay;
                assert(obstruction(s,car,{x-.001,-1.041,z},{x+.001,-1.57,z})==Count);
            }
        }
    }
    assert(count==138 && estimate(s).capacity==count && trucks==12);
}
