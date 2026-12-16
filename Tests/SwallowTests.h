#pragma once
#include "Swallow.h"

static void checkVintage(){
    const auto s=ridePreset(Series::Consolidation);
    assert(s.kyuroku() && !preset(s.series).kyuroku() && s.speedKmh==65 && s.cars==3);
    assert(std::abs(s.trainLength()-56.563)<1.e-6 && estimate(s).capacity==168);
    const auto ax=steamLayout(s.series).tenderX(s);
    assert(ax.axles==3 && ax.x[0]<-s.nose()-3.3 && ax.x[2]>-s.length()+.77);
    assert(std::abs(ax.x[0]+ax.x[2]-2*ax.x[1])<1.e-7);
    int tender=0;
    for(auto part:mechanism(s,Car::Lead))
        if(part.kind==Part::Axle && part.x<-s.nose()-2.9){
            assert(tender<3 && std::abs(part.x-ax.x[tender])<1.e-6);
            tender++;
        }
    assert(tender==3);
    for(int i:{1,2}){
        const auto role=roleOf(s,i);
        assert(!drivingCab(s,role,true));
        assert(std::abs(s.carOffset(i)-s.carOffset(i-1)-s.length(i-1)-s.gap())<.0001);
        Seating seats;
        Model trucks;
        Doors doors;
        auto m=buildCar(s,role,{.seats=&seats,.trucks=&trucks,.oneWay=true,.doors=&doors,.carIndex=i,
                                .separatePanels=true,.separateInterior=true});
        checkMesh(m);checkMesh(trucks);
        checkLampPositions(s,m,role,true);
        const int bays=i==1?11:10;
        assert(seats.size()==size_t(bays*8) && doorGroups(s,role,i)==2);
        for(int j=0;j<bays;j++){
            double x=-vintage::window(j);
            int facing=0,reverse=0;
            for(auto [pos,dir]:seats)if(std::abs(x-pos.x)<.5){
                assert(std::abs(pos.y)>.54 && std::abs(pos.y)<1.202 && pos.z>1.64 && pos.z<1.71);
                if(pos.x<x && dir==0.)facing++;
                if(pos.x>x && dir==pi)reverse++;
            }
            assert(facing==4 && reverse==4);
            for(double k:{-1.,1.})
                assert(obstruction(s,m,{x,k*.766,2.486},{x+.001,k*1.637,2.486})==Count);
        }
        for(int j:{0,1}){
            checkMesh(doors[j]);
            double x=entryCenter(s,role,j,i);
            Model open;
            open.mount(doors[j],swallow::swing(s,i,1.,j));
            for(double dx:{-.264,0.,.264}){
                V start{x+dx,1.15,1.67},end{x+dx+.001,1.661,1.67};
                assert(obstruction(s,m,start,end)==Count);
                assert(obstruction(s,doors[j],start,end)!=Count);
                assert(obstruction(s,open,start,end)==Count);
            }
            for(double t:{0.,.25,.5,.75,1.})for(auto& [surface,mesh]:doors[j].meshes)
                for(auto& v:mesh.vertices){
                    auto world=swallow::swing(s,i,t,j).point({v.x,v.y,v.z});
                    assert(world.y<=1.453 && world.y>.531 && world.x<0 && world.x>-s.length(i));
                }
        }
    }
}

static void checkDegoichi(){
    const auto s=ridePreset(Series::D51);
    assert(s.degoichi() && !preset(s.series).degoichi());
    assert(s.cars==7 && std::abs(s.trainLength()-139.5)<1.e-6 && estimate(s).capacity==472);
    int counts[]={0,48,88,88,80,88,80};
    for(int i=1;i<=6;i++){
        auto role=roleOf(s,i);
        Seating seats;
        Doors doors;
        Model trucks;
        auto shell=buildCar(s,role,{.seats=&seats,.trucks=&trucks,.oneWay=true,.doors=&doors,.carIndex=i,
            .separatePanels=true,.separateInterior=true});
        assert(std::abs(s.carOffset(i)-s.carOffset(i-1)-s.length(i-1)-.5)<1.e-5);
        checkMesh(shell);checkMesh(trucks);
        checkLampPositions(s,shell,role,true);
        assert(seats.size()==size_t(counts[i]) && doorGroups(s,role,i)==(i==1?1:2));
        assert(shell.meshes.count(i==6||i==1?IndigoWeave:RiverWeave));
        for(int j=0;j<counts[i]/8;j++){
            double x=-vintage::first(s,i)-j*vintage::pitch;
            int inBay=0;
            for(auto [pos,dir]:seats)if(std::abs(x-pos.x)<.5)inBay++;
            assert(inBay==8);
            for(double dx:{-.291,.291})
                assert(obstruction(s,shell,{x+dx,.847,2.511},{x+dx+.001,1.639,2.511})==Count);
        }
        for(int j=0;j<doorGroups(s,role,i);j++){
            double x=entryCenter(s,role,j,i);
            V a{x,1.11,1.813},b{x+.001,1.71,1.813};
            assert(obstruction(s,shell,a,b)==Count && obstruction(s,doors[j],a,b)!=Count);
            Model open;
            open.mount(doors[j],swallow::swing(s,i,1.,j));
            assert(obstruction(s,open,a,b)==Count);
        }
        if(i==1){
            auto closed=buildCar(s,role,{.oneWay=true,.carIndex=i});
            for(int j:{-1,1}){
                const double x=-vintage::hatch+.446*j;
                V a{x,-1.,1.609},b{x+.001,-1.731,1.609};
                assert(obstruction(s,shell,a,b)==Count && obstruction(s,closed,a,b)!=Count);
                auto leaf=vintage::shutter(-1,j);
                assert(obstruction(s,leaf,a,b)!=Count);
                checkMesh(leaf);
            }
            for(int j=0;j<3;j++)checkMesh(vintage::trunks(j));
        }
    }
}
static void checkImperial(){
    const auto s=ridePreset(Series::C58);
    assert(s.imperial() && !preset(Series::C58).imperial());
    assert(s.cars==6 && s.speedKmh==85 && std::abs(s.trainLength()-118.275)<1.e-6);
    assert(estimate(s).capacity==109 && s.installedKW()==1010.);
    auto engine=buildCar(s,Car::Lead,{.oneWay=true});
    checkMesh(engine);
    checkLampPositions(s,engine,Car::Lead,true);
    assert(engine.meshes.count(Carmine) && engine.meshes.at(Stripe).indices.size()>15000);
    const size_t count[]{0,28,25,10,46,0};
    for(int i=1;i<=5;i++){
        auto role=roleOf(s,i);
        auto gear=mechanism(s,role,i);
        const int n=i==1 || i==5?3:2;
        assert(gear.size()==size_t(2*n) && !drivingCab(s,role,true));
        for(int j=0;j<2*n;j++){
            assert(gear[j].kind==Part::Axle && gear[j].radius==.43);
            if(j%n)assert(std::abs(gear[j-1].x-gear[j].x-(n==3?1.74:2.5))<1.e-6);
        }
        assert(std::abs(s.carOffset(i)-s.carOffset(i-1)-s.length(i-1)-.5)<1.e-7);
        Seating seats;
        Model trucks;
        Doors doors;
        auto m=buildCar(s,role,{.seats=&seats,.trucks=&trucks,.oneWay=true,.doors=&doors,.carIndex=i,
                                .separatePanels=true,.separateInterior=true});
        checkMesh(m);checkMesh(trucks);checkMesh(doors[0]);
        checkLampPositions(s,m,role,true);
        assert(seats.size()==count[i] && doorGroups(s,role,i)==1);
        double x=entryCenter(s,role,0,i);
        Model open;
        open.mount(doors[0],swallow::swing(s,i,1.));
        for(double dx:{-.264,0.,.264}){
            V a{x+dx,1.147,1.67},b{x+dx+.001,1.667,1.67};
            assert(obstruction(s,m,a,b)==Count && obstruction(s,open,a,b)==Count);
            assert(obstruction(s,doors[0],a,b)!=Count);
        }
        if(i==3){
            for(double d:{2.677,4.267,6.567,8.33,10.093,12.157,13.661,15.165})
                for(double k:{-1.,1.})
                    assert(obstruction(s,m,{-d,k*.768,2.546},{-d+.001,k*1.667,2.546})==Count);
            // The lid and spout must clear the saloon lights and the two sofas.
            for(double y:{-.244,0.,.244}){
                assert(obstruction(s,m,{-8.33,y,1.849},{-8.329,y,2.835})==Count);
                assert(obstruction(s,m,{-8.33,y,1.86},{-8.329,y,1.831})==CherryWood);
            }
        }
    }
}

static void checkSwallow(){
    checkImperial();
    checkVintage();
    checkDegoichi();
    const auto s=ridePreset(Series::C62);
    assert(s.swallow() && s.cars==14 && s.speedKmh==110);
    assert(!preset(s.series).swallow() && !s.tsubame());
    assert(std::abs(s.trainLength()-281.475)<1.e-6 && estimate(s).capacity==682);
    assert(s.installedKW()==1610. && std::abs(s.tareTonnes()-604.67)<1.e-6);
    auto loco=buildCar(s,Car::Lead,{.oneWay=true});
    assert(loco.meshes.count(CabBlue) && loco.meshes.count(Stripe));
    checkLampPositions(s,loco,Car::Lead,true);
    size_t count=0;
    int openings=0;
    for(int i=1;i<=13;i++){
        swallow::Plan p{i};
        const auto role=roleOf(s,i);
        assert(!drivingCab(s,role,true));
        assert(std::abs(s.carOffset(i)-s.carOffset(i-1)-s.length(i-1)-s.gap())<.0001);
        auto gear=mechanism(s,role,i);
        assert(gear.size()==(p.first()?6:4));
        int pair=p.first()?3:2;
        for(int j=0;j<int(gear.size());j++){
            assert(gear[j].kind==Part::Axle && gear[j].radius==.43);
            if(j%pair)assert(std::abs(gear[j-1].x-gear[j].x-(p.first()?1.74:2.5))<1.e-6);
        }
        Seating seats;
        Model trucks;
        Doors doors;
        auto m=buildCar(s,role,{.seats=&seats,.trucks=&trucks,.oneWay=true,.doors=&doors,.carIndex=i,
                                .separatePanels=true,.separateInterior=true});
        checkMesh(m);checkMesh(trucks);
        checkLampPositions(s,m,role,true);
        auto code=swallow::numbers(i);
        checkMesh(code);
        assert(seats.size()==size_t(p.first()?14:4*p.rows()));
        for(auto [pos,dir]:seats){
            assert(pos.x<-.1 && pos.x>-p.end()+.1 && std::abs(pos.y)<1.27 && pos.z>1.649 && pos.z<1.721);
            if(!p.first()){
                int j=int(std::round((-pos.x-p.bay(0))/p.pitch()));
                assert(j>=0 && j<p.rows() && std::abs(pos.x+p.bay(j))<.051 && dir==0.);
            }
        }
        if(p.second() || p.third())for(int j=0;j<p.rows();j++){
            double x=-p.bay(j);
            assert(obstruction(s,m,{x,.766,2.486},{x+.001,1.637,2.486})==Count);
        }
        count+=seats.size();
        int n=doorGroups(s,role,i);
        assert(n==(i==9?0:1));openings+=n;
        if(n){
            checkMesh(doors[0]);
            double x=entryCenter(s,role,0,i);
            auto pose=swallow::swing(s,i,1.);
            assert(std::abs(pose.forward.y)>.999 && std::abs(pose.left.x)>.999);
            Model open;
            open.mount(doors[0],pose);
            for(double dx:{-.264,0.,.264}){
                V start{x+dx,1.15,1.67},end{x+dx+.001,1.661,1.67};
                assert(obstruction(s,m,start,end)==Count);
                assert(obstruction(s,doors[0],start,end)!=Count);
                assert(obstruction(s,open,start,end)==Count);
            }
            for(double t:{0.,.25,.5,.75,1.})for(auto& [surface,mesh]:doors[0].meshes)
                for(auto& v:mesh.vertices){
                    auto world=swallow::swing(s,i,t).point({v.x,v.y,v.z});
                    assert(world.y<=1.453 && world.y>.531 && world.x<0 && world.x>-s.length(i));
                }
        }
        auto assembled=buildCar(s,role,{.oneWay=true,.carIndex=i});
        size_t extra=p.first()?swallow::deckDoor().triangles():0;
        assert(assembled.triangles()==m.triangles()+trucks.triangles()+code.triangles()+doors[0].triangles()+extra);
        if(p.first()){
            V eye{-swallow::rear-.322,0,1.677},look=eye+V{.633,0,0};
            assert(obstruction(s,m,eye,look)==Count);
            assert(obstruction(s,assembled,eye,look)!=Count);
        }
    }
    assert(count==682 && openings==12);
}
