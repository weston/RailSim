#pragma once
#include "Saphir.h"

static void checkSaphir(){
    const auto s=ridePreset(Series::Saphir);
    assert(!preset(s.series).saphir() && s.saphir() && s.cars==8);
    assert(s.speedKmh==120 && std::abs(s.trainLength()-165.37)<1.e-6);
    for(bool first:{false,true})for(bool fine:{false,true})checkMesh(izu::chair(first,fine));
    const int tickets[]={20,20,20,0,14,36,30,24};
    const double gates[]={20.256,19.34,17.467,1.132,4.217,19.034,17.467,2.543};
    int count=0;
    for(int i=0;i<s.cars;i++){
        const auto role=roleOf(s,i);
        auto p=izu::plan(i);
        Doors doors;
        Seating seats;
        Model arm,gear;
        auto car=buildCar(s,role,{.seats=&seats,.separateChairs=true,.trucks=&gear,
            .doors=&doors,.pantograph=&arm,.carIndex=i});
        checkMesh(car);checkMesh(gear);checkMesh(doors[0]);
        assert(!doors[1].triangles() && seats.size()==size_t(tickets[i]));
        assert(car.lamps.size()==(p.cab()?2:0));
        if(i==2 || i==4 || i==6)checkMesh(arm);
        else assert(!arm.triangles());
        // Daylight passes through real shoulder glass on either side.
        for(double k:{-1.,1.}){
            int panes=0;
            for(const auto& v:car.meshes.at(Glazing).vertices)
                if(v.y*k>.84 && v.z>3.47 && v.x<(i==0?-4.:0.) && v.x>(i==7?-16.82:-s.length(i)))++panes;
            assert(panes>20);
        }
        auto ax=axles(s,role);
        assert(std::abs(ax[0]-ax[1]-2.1)<1.e-6 && std::abs(ax[0]-ax[2]-14.2)<1.e-6);
        for(auto& seat:seats){
            auto v=seat.position;
            const double d=p.rear()?s.length(i)+v.x:-v.x;
            assert(std::abs(v.y)<1.248 && d>0 && d<s.length(i));
            if(p.rows)assert(d>p.start() && d<p.stop() && std::abs(v.z-p.floor()-.467)<1.e-6);
            if(p.rooms())assert(d>p.suiteEdge(0) && d<p.suiteEdge(4));
            if(i==4 && d<p.at(2)-.1)assert(v.y>1.);
            ++count;
        }
        if(i==4)for(int row=0;row<2;row++){
            assert(std::abs(seats[row].position.x+p.at(row))<1.e-6);
            V a{-p.at(row),-.844,p.floor()+.081};
            assert(obstruction(s,car,a,a+V{.003,0.,1.24})==Count);
        }
        const auto gate=entryCenter(s,role,0,i);
        assert(std::abs(gate+gates[i])<1.e-6);
        auto slide=doorPosition(s,1.,0,role,i);
        assert(std::abs(slide.x-(i==3 || i==4 || i==7?-1.046:1.046))<1.e-6 && slide.y<-.108);
        assert(gate+slide.x<-.506 && gate+slide.x>.506-s.length(i));
        for(double d:{-.426,0.,.126,.429}){
            const V a{gate+d-.002,1.19,1.419},b{gate+d+.002,1.577,1.419};
            assert(obstruction(s,car,a,b)==Count);
            assert(obstruction(s,doors[0],a,b)!=Count);
        }
        if(!i){
            const auto eye=driverEye(s,false,true);
            assert(obstruction(s,car,eye,{eye.x+85.,0.,0.})==Count);
            assert(obstruction(s,car,eye,speedDial(s)-V{.021,0,0})==Count);
        }
    }
    assert(count==164 && estimate(s).capacity==count);
}
