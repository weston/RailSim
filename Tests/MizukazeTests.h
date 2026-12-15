#pragma once
#include "Mizukaze.h"

static void checkMizukaze(){
    auto s=ridePreset(Series::Mizukaze);
    assert(s.mizukaze() && s.cars==10 && s.speedKmh==110);
    assert(std::abs(s.trainLength()-208.)<1.e-6 && s.halfWidth()==1.45);
    auto old=preset(s.series);old.cars=10;
    assert(!old.mizukaze() && old.noseCm==492);
    checkExpress(s);
    checkBlades(s);
    constexpr int beds[]={0,6,6,6,0,0,4,6,6,0};
    int guests=0,power=0;
    for(int i=0;i<s.cars;i++){
        const auto role=roleOf(s,i);
        mizu::Plan p{i};
        assert(p.end()==s.length(i));
        power+=p.motor();
        const auto ax=axles(s,role);
        assert(std::abs(ax[0]-ax[1]-2.1)<1.e-6);
        assert(std::abs(ax[0]-ax[2]-(p.cab()?13.95:14.2))<1.e-6);
        Doors doors;
        Seating seats;
        Model arm;
        auto body=buildCar(s,role,{.seats=&seats,.doors=&doors,.pantograph=&arm,.carIndex=i});
        checkMesh(body);
        assert(body.triangles()<(p.cab()?90500:61200));
        assert(!arm.triangles());
        assert(body.lamps.size()==(i==0?4:i==9?2:0));
        assert(seats.size()==size_t(beds[i]));
        for(auto& a:seats){
            auto v=a.position;
            assert(v.x<0. && v.x>-p.end() && std::abs(v.y)<1.167);
            assert(v.z>=mizu::floor+.46 && v.z<2.77);
            if(p.suite())assert(v.z>mizu::raised+.45);
            ++guests;
        }
        assert(!doors[1].triangles());
        if(!i){
            // Five solid handrails and four clear views between them.
            for(int j=0;j<9;j++){
                double h=2.062+.111*j;
                assert((obstruction(s,body,{-1.,.009,h},{.197,.011,h})!=Count)==(j%2==0));
            }
            const auto eye=driverEye(s,false,true);
            for(double z:{-.114,.0,.109})
                assert(obstruction(s,body,eye,speedDial(s)+V{-.026,0.,z})==Count);
        }
        if(i==9){
            auto open=buildCar(s,role,{.carIndex=i,.separateInterior=true});
            const auto gate=mizu::balconyDoor(true);
            checkMesh(gate);
            assert(body.triangles()==open.triangles()+gate.triangles());
            for(double y:{.672,.814,.977})for(double z:{1.492,2.511,2.734}){
                V a{1.124-p.end(),y,z},b{4.669-p.end(),y,z};
                assert(obstruction(s,open,a,b)==Count);
                auto hit=obstruction(s,body,a,b);
                if(z<1.88)assert(hit!=Count);
                assert(hit==obstruction(s,gate,a,b));
            }
        }
        if(p.suite()){
            // A low well between the wheelsets lets the corridor pass
            // below the full-width suite without crossing a floor slab.
            for(double z:{.321,1.02,1.875,2.023})
                assert(obstruction(s,body,{-14.253,.841,z},{-6.082,.841,z})==Count);
        }
        assert(doorGroups(s,role,i)==int(!p.cab()));
        if(p.cab()){
            assert(!doors[0].triangles());
            continue;
        }
        checkMesh(doors[0]);
        const auto raised=doorPosition(s,.156,0,role,i);
        const auto open=doorPosition(s,1.,0,role,i);
        assert(raised.x==0. && raised.y==open.y && open.y>.118);
        assert((open.x>0.)==aftOnly(s,i) && std::abs(open.x)>p.gate());
        for(double side:{-.239,.239})for(double h:{1.386,2.396,3.041}){
            double x=entryCenter(s,role,0,i)+side;
            V a{x,1.212,h},b{x+.001,1.576,h};
            assert(obstruction(s,body,a,b)==Count);
            assert(obstruction(s,doors[0],a,b)!=Count);
            assert(obstruction(s,doors[0],a-open,b-open)==Count);
        }
    }
    assert(power==4 && guests==34 && estimate(s).capacity==guests);
}
