#pragma once
#include "Lse.h"
#include "Jacobs.h"
#include "Gunma.h"

static void checkLse(){
    const auto s=ridePreset(Series::LSE);
    assert(s.lse() && s.articulated() && !preset(s.series).lse() && s.speedKmh==110);
    assert(s.cars==11 && std::abs(s.trainLength()-145.2)<.00001 && estimate(s).capacity==454);
    constexpr size_t counts[]={50,44,30,36,44,44,44,36,32,44,50};
    checkMesh(lse::chair());
    int axles=0,engines=0,trailers=0;
    for(int i=0;i<s.cars;i++){
        const auto role=roleOf(s,i);
        Seating places;
        Model trucks;
        FoldingDoors leaves;
        auto car=buildCar(s,role,{.seats=&places,.separateChairs=true,.trucks=&trucks,.carIndex=i,.folds=&leaves});
        checkMesh(car);
        checkMesh(trucks);
        for(int j=0;j<2;j++){
            checkMesh(leaves[j]);
            assert(!leaves[j+2].triangles());
        }
        const auto p=lse::plan(i);
        assert(places.size()==counts[i] && car.lamps.size()==(p.end()?2:0));
        for(size_t j=0;j<places.size();j++){
            const auto& seat=places[j];
            assert(seat.position.x<0 && seat.position.x>-s.length(i));
            assert(std::abs(seat.position.y)<s.halfWidth()-.181);
            const double sign=i==10?-1:1;
            const double d=i==10?s.length(i)+seat.position.x:-seat.position.x;
            if(p.end() && j<14){
                assert(std::abs(d-lse::gallery-lse::pitch*(j/4))<.001);
                if(j>=12)assert(seat.position.y*sign>0);
                if(j<4){
                    V eye{seat.position.x+sign*.034,seat.position.y,2.224};
                    V at{eye.x+sign*60,0.,0.};
                    assert((i?obstruction(s,car,at,eye):obstruction(s,car,eye,at))==Count);
                }
            }
        }
        if(i==0){
            const auto eye=driverEye(s,false,true);
            assert(obstruction(s,car,eye,{eye.x+88.,0.,0.})==Count);
            assert(obstruction(s,car,eye,speedDial(s)-V{.028,0,0})==Count);
        }
        const auto wheels=mechanism(s,role);
        axles+=int(wheels.size());
        for(int pair=0;pair<(i?1:2);pair++){
            auto type=jacobs::truck(s,i,pair);
            if(type==jacobs::Stand::FS008)trailers++;
            else if(type==jacobs::Stand::FS508B || type==jacobs::Stand::FS508A)engines++;
            for(int k=0;k<2;k++){
                const auto& axle=wheels[2*pair+k];
                assert(std::abs(axle.x-jacobs::pivot(s,i,pair)-(k?-1.1:1.1))<.0001);
                assert(axle.kind==Part::Axle && axle.radius==.43);
            }
        }
        const double gate=entryCenter(s,role,0,i);
        const double sign=i<5?1:-1,leaf=i==2?.484:.35;
        const V pin{gate+sign*leaf,s.halfWidth()-.057,0},hinge{gate,pin.y,0},end{gate-sign*leaf,pin.y,0};
        for(int n=0;n<=90;n++){
            const auto a=foldingPose(s,i,0,n/90.),b=foldingPose(s,i,1,n/90.);
            assert((a.point(pin)-pin).norm()<1.e-8 && (a.point(hinge)-b.point(hinge)).norm()<1.e-8);
            assert(a.point(hinge).y<=pin.y+.0001 && std::abs(b.point(end).y-pin.y)<1.e-8);
            if(n==90)assert((b.point(end)-pin).norm()<leaf*.26);
        }
        for(int j:{-1,1}){
            const double x=gate+j*.169;
            for(double z:{1.301,2.536}){
                V a{x-.002,1.162,z},b{x+.002,1.59,z};
                assert(obstruction(s,car,a,b)==Count);
                if(z<2.)assert(obstruction(s,leaves[j*sign>0?0:1],a,b)!=Count);
            }
        }
    }
    assert(axles==24 && engines==8 && trailers==4);
}
