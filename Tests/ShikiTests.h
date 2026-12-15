#pragma once
#include "Shiki.h"

static void checkShiki(){
    auto s=ridePreset(Series::ShikiShima);
    assert(s.shiki() && s.cars==10 && s.speedKmh==110);
    assert(std::abs(s.trainLength()-213.13)<1e-6);
    auto old=preset(s.series);
    old.cars=10;
    assert(!old.shiki() && old.noseCm==531);
    constexpr int beds[]={0,6,6,6,0,0,4,6,6,0},leaves[]={0,1,1,1,2,1,0,1,1,0};
    int tickets=0;
    checkExpress(s);
    checkBlades(s);
    for(int i=0;i<s.cars;i++){
        const auto role=roleOf(s,i);
        const shiki::Plan p{i};
        assert(p.end()==s.length(i));
        assert(leaves[i]==doorGroups(s,role,i));
        auto ax=axles(s,role);
        assert(std::abs(ax[0]-ax[1]-2.1)<1.e-6);
        assert(std::abs(ax[0]-ax[2]-(p.cab()?14.15:14.4))<1.e-6);
        Doors doors;
        Seating seats;
        Model arm;
        auto body=buildCar(s,role,{.seats=&seats,.doors=&doors,.pantograph=&arm,.carIndex=i});
        checkMesh(body);
        assert(body.lamps.size()==(p.cab()?2:0));
        assert(seats.size()==size_t(beds[i]));
        for(auto& seat:seats){
            auto v=seat.position;
            assert(std::abs(v.y)<1.192 && v.x<0 && v.x>-s.length(i));
            assert(std::abs(v.z-(p.deluxe()?shiki::low:shiki::deck)-.474)<.0001);
            ++tickets;
        }
        assert(body.triangles()<83000);
        if(i==1 || i==2 || i==7 || i==8)checkMesh(arm);
        else assert(!arm.triangles());
        if(!i){
            const auto eye=driverEye(s,false,true);
            assert(obstruction(s,body,eye,{eye.x+85.,0.,0.})==Count);
            assert(obstruction(s,body,eye,speedDial(s)-V{.021,0,0})==Count);
        }
        if(i==4){
            Doors other;
            const auto studio=buildCar(s,role,{.doors=&other,.carIndex=i,.separateInterior=true});
            assert(body.triangles()==studio.triangles()+88*12);
            // Opposite party boards by a different pair of leaves.
            const double d=shiki::otherGate;
            assert(obstruction(s,body,{-d-.36,-1.11,1.201},{-d-.35,-1.655,1.201})!=Count);
        }
        for(int j=0;j<2;j++){
            if(j>=leaves[i]){assert(doors[j].triangles()==0);continue;}
            checkMesh(doors[j]);
            const auto centre=entryCenter(s,role,j,i);
            const auto closed=doorPosition(s,0.,j,role,i);
            const auto raised=doorPosition(s,.156,j,role,i);
            const auto open=doorPosition(s,1.,j,role,i);
            assert(closed.norm()==0 && raised.x==0. && raised.y==open.y && open.y>.131);
            assert(std::abs(open.x-(p.lounge()?(j?-.953:.953):p.farDoor()?1.106:-1.106))<1.e-6);
            for(double offset:{-.274,.275}){
                const double x=centre+offset+(p.lounge()?(j?-.46:.46):0.);
                V a{x,1.174,1.201},b{x+.001,1.58,1.201};
                assert(obstruction(s,body,a,b)==Count);
                assert(obstruction(s,doors[j],a,b)!=Count);
                assert(obstruction(s,doors[j],a-open,b-open)==Count);
            }
        }
    }
    assert(tickets==34 && estimate(s).capacity==tickets);
}
