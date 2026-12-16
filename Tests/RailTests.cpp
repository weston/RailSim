#include "Geometry.h"
#include "Corridor.h"
#include "SketchPad.h"
#include "Studio.h"
#include "Seto.h"
#include "Kansai.h"
#include "Odakyu.h"
#include "Express.h"
#include <cassert>
#include <chrono>
#include <iostream>
#include <cstring>
using namespace rail;
static void checkMesh(const Model& m){
    assert(!m.meshes.empty());
    for(auto& pair:m.meshes){
        const Mesh& mesh=pair.second;
        assert(mesh.indices.size()%3==0);
        for(auto i:mesh.indices)assert(i<mesh.vertices.size());
        for(auto v:mesh.vertices)assert(std::isfinite(v.x+v.y+v.z+v.nx+v.ny+v.nz+v.u+v.v));
    }
}
#include "FleetTests.h"
#include "CabTests.h"
#include "VseTests.h"
#include "LseTests.h"
#include "ShimaTests.h"
#include "HinotoriTests.h"
#include "NaritaTests.h"
#include "AzusaTests.h"
#include "SonicTests.h"
#include "SteeringTests.h"
#include "SkylinerTests.h"
#include "EastITests.h"
#include "LaviewTests.h"
#include "SpaciaTests.h"
#include "SaphirTests.h"
#include "ShikiTests.h"
#include "MizukazeTests.h"
#include "SevenStarsTests.h"
#include "KokudenTests.h"
#include "MetroTests.h"
#include "KihaTests.h"
#include "ParcelTests.h"
#include "KokiTests.h"
#include "JanneyTests.h"
#include "KintaroTests.h"
#include "AichiTests.h"
#include "YamaguchiTests.h"
#include "KushiroTests.h"
#include "GingaTests.h"
#include "MaxTests.h"
#include "SwallowTests.h"
#include "UmekojiTests.h"
#include "HitoTests.h"
#include "CompanyTests.h"
#include "SceneryTests.h"
static void checkShortRides(){
    assert(profile(Series::E7).speed==275 && profile(Series::EH500).speed==110);
    assert(ridePreset(Series::N700S).cars==16 && ridePreset(Series::E5).cars==10);
    assert(ridePreset(Series::E6).cars==7 && ridePreset(Series::Jet500).cars==8);
    assert(ridePreset(Series::Bullet300).cars==16 && ridePreset(Series::Bullet300).speedKmh==270);
    assert(ridePreset(Series::MaxE1).cars==12 && ridePreset(Series::MaxE1).speedKmh==240);
    auto trial=ridePreset(Series::E956);
    assert(trial.cars==10 && trial.speedKmh==360 && trial.noseCm==1600 && trial.rearNoseCm()==2200);
    for(int i=0;i<fleetSize;++i){
        auto s=ridePreset(Series(i));
        auto batch=preset(Series(i));
        if(s.kyuroku())assert(s.cars==batch.cars && estimate(s).capacity==168 && !valid(s));
        else if(s.umekoji())assert(s.cars==batch.cars && estimate(s).capacity==208 && !valid(s));
        else if(s.kihaPair())assert(s.cars==batch.cars && estimate(s).capacity==192 && !valid(s));
        else if(s.conventional() && !citySet(s) && !s.series12() && !s.heritage() && !ls01(s) && !s.seto() &&
           !s.fittedExpress() && !s.nanatsu() && !s.jnrLocal() && !s.metroSet() && !s.railCargo() && !s.hauledGoods())assert(s==batch);
        else {
            assert(s.cars>=(s.hitoyoshi()?4:s.ginga() || s.paleo()?5:6) && s.cars<=16 && s.cars>batch.cars);
            if(s.degoichi())assert(estimate(s).capacity==472);
            else if(s.imperial())assert(estimate(s).capacity==109);
            else if(s.swallow())assert(estimate(s).capacity==682);
            else if(s.hitoyoshi())assert(estimate(s).capacity==132);
            else if(s.ginga())assert(estimate(s).capacity==176);
            else if(s.shima())assert(estimate(s).capacity==138);
            else if(s.hinotori())assert(estimate(s).capacity==327);
            else if(s.azusa())assert(estimate(s).capacity==524);
            else if(s.sonic())assert(estimate(s).capacity==314);
            else if(s.narita())assert(estimate(s).capacity==290);
            else if(s.skyliner())assert(estimate(s).capacity==398);
            else if(s.nanatsu())assert(estimate(s).capacity==20);
            else if(s.shiki() || s.mizukaze())assert(estimate(s).capacity==34);
            else if(s.saphir())assert(estimate(s).capacity==164);
            else if(s.spacia())assert(estimate(s).capacity==212);
            else if(s.laview())assert(estimate(s).capacity==422);
            else if(s.eastI())assert(estimate(s).capacity==46);
            else assert(estimate(s).capacity>estimate(batch).capacity);
            auto last=carriage(0,s.cars-1,s).point({-s.length(s.cars-1),0,0});
            assert(std::abs(last.x+s.trainLength())<.001);
        }
        double freight=s.freight()?estimate(s).capacity:0;
        int metres=std::max(1280,shortRideMetres(s,freight));
        if(s.series==Series::E233)metres=1280;
        assert(metres%160==0&&metres<=10240);
        for(double height:{0.,1000.}){
            Corridor path;
            path.outing=path.shortRide=true;
            path.distance=metres;
            path.terrain.assign(1+metres/160,{height,0,0,0,0});
            path.prepare();
            Motion run;
            run.automatic=true;
            double peak=0,elapsed=0,cruising=0;
            constexpr double step=1./120;
            do{
                const auto prior=run;
                run.advance(s,{},step,1,freight,&path);
                assert(run.position>=prior.position && run.position<=metres);
                assert(run.speed>=0 && run.speed*3.6<=s.speedKmh+.0001);
                assert(std::abs(run.speed-prior.speed)<=1.66*step);
                peak=std::max(peak,run.speed*3.6);
                if(run.speed*3.6>=s.speedKmh-.5)cruising+=step;
                elapsed+=step;
            }while(elapsed<200 && (run.position<1||run.speed>0));
            assert(std::round(peak)==s.speedKmh);
            assert(cruising>(s.series==Series::E233?1.:6.));
            assert(elapsed<170 && run.position>=metres-2 && run.speed==0);
        }
    }
}
static void checkGse(){
    auto s=ridePreset(Series::GSE);
    assert(s.gse() && !preset(s.series).gse() && s.cars==7 && s.speedKmh==110);
    assert(std::abs(s.trainLength()-142.6)<1.e-5 && estimate(s).capacity==400);
    constexpr int counts[]={56,60,64,40,64,60,56};
    const double gates[]={18.922,2.287,2.104,6.731,17.346,17.163,2.103};
    checkMesh(odakyu::chair());
    for(auto& part:odakyu::ladder())checkMesh(part);
    int total=0;
    for(int car=0;car<s.cars;car++){
        const auto p=odakyu::plan(car);
        const auto role=roleOf(s,car);
        Doors doors;
        Seating seats;
        auto shell=buildCar(s,role,{.seats=&seats,.separateChairs=true,.doors=&doors,.carIndex=car,.separateInterior=true});
        checkMesh(shell);
        checkMesh(doors[0]);
        assert(seats.size()==size_t(counts[car]) && !doors[1].triangles());
        total+=int(seats.size());
        for(int i=0;i<counts[car];i++){
            const auto& seat=seats[i];
            const double d=car==6?s.length(car)+seat.position.x:-seat.position.x;
            const bool observation=i<16 && p.end();
            const double row=(d-(observation?odakyu::observation:p.first))/odakyu::pitch;
            assert(std::abs(std::round(row)-row)<1.e-5 && row>-.001 && row<(observation?4:p.rows)-.99);
            assert(std::abs(seat.position.y)<s.halfWidth()-.205);
            assert((std::cos(seat.facing)<0)==(observation && car==6));
            if(observation && i<4){
                const double sign=car==6?-1:1;
                V eye{seat.position.x+.034*sign,seat.position.y,2.429};
                V track{eye.x+sign*61.,0.,0.};
                assert((car==6?obstruction(s,shell,track,eye):obstruction(s,shell,eye,track))==Count);
            }
        }
        auto wheels=axles(s,role);
        assert(std::abs(.5*(wheels[0]+wheels[1])+(car?2.857:4.358))<1.e-5);
        assert(std::abs(s.length(car)+.5*(wheels[2]+wheels[3])-(car==6?4.358:2.857))<1.e-5);
        assert(doorGroups(s,role,car)==1);
        const double gate=entryCenter(s,role,0,car);
        assert(std::abs(gate+gates[car])<1.e-5);
        const V slide=doorPosition(s,1.,0,role,car);
        assert(slide.y>.105 && std::abs(slide.x)>(car==3?1.015:.957));
        assert((slide.x>0)==(!car || car==4 || car==5));
        for(double edge:{-.346,0.,.346})for(double h:{1.484,2.463}){
            V a{gate+edge-.001,1.24,h},b{gate+edge+.001,1.648,h};
            assert(obstruction(s,shell,a,b)==Count);
            assert(obstruction(s,doors[0],a,b)!=Count);
        }
        if(p.end())assert(shell.lamps.size()==2);
    }
    assert(total==400);
}

static void checkRapit(){
    auto s=ridePreset(Series::Rapit);
    assert(s.kansai() && !preset(s.series).kansai() && s.cars==6 && s.speedKmh==120);
    assert(std::abs(s.trainLength()-125.5)<1.e-6 && estimate(s).capacity==252);
    constexpr int counts[]={44,60,46,48,31,23};
    int total=0,locks=0;
    for(bool super:{false,true}){
        checkMesh(kansai::lid(super));
        checkMesh(kansai::chair(super));
    }
    for(int car=0;car<s.cars;car++){
        const auto p=kansai::plan(car);
        const auto role=roleOf(s,car);
        locks+=p.rows*2;
        Seating seats;
        Doors doors;
        auto shell=buildCar(s,role,{.seats=&seats,.separateChairs=true,.doors=&doors,.carIndex=car,.separateInterior=true});
        checkMesh(shell);
        checkMesh(doors[0]);
        assert(seats.size()==size_t(counts[car]) && !doors[1].triangles());
        total+=int(seats.size());
        for(auto& seat:seats){
            const double d=p.turns()?s.length(car)+seat.position.x:-seat.position.x;
            const double row=(d-p.start)/p.pitch();
            assert(std::abs(std::round(row)-row)<1.e-5 && row>-.001 && row<p.rows-.99);
            assert(std::abs(seat.position.y)<s.halfWidth()-.29 && !seat.facing);
            if(car==2 && row>10.9)assert(seat.position.y<0);
        }
        auto wheels=axles(s,role);
        assert(std::abs(.5*(wheels[0]+wheels[1])+(car?3.146:4.59))<1.e-5);
        assert(std::abs(s.length(car)+.5*(wheels[2]+wheels[3])-(car==5?4.59:3.146))<1.e-5);
        assert(doorGroups(s,role,car)==1);
        const double gate=entryCenter(s,role,0,car);
        assert(std::abs(gate+(car%2?1.29:s.length(car)-1.29))<.04);
        const V slide=doorPosition(s,1.,0,role,car);
        assert(slide.y>.105 && std::abs(slide.x)>1.02 && (slide.x>0)==(car%2==0));
        for(double edge:{-.342,0.,.342})for(double h:{1.484,2.456}){
            V a{gate+edge-.001,1.22,h},b{gate+edge+.001,1.651,h};
            assert(obstruction(s,shell,a,b)==Count);
            assert((obstruction(s,doors[0],a,b)==Count)==(h>2. && edge==0.));
        }
        if(p.cab()){
            assert(shell.lamps.size()==(p.turns()?2:4));
            if(car==0){
                const auto eye=driverEye(s,false,true);
                assert(obstruction(s,shell,eye,{eye.x+82.,0.,0.})==Count);
            }
        }
    }
    assert(total==252 && locks==138);
    // Regress the exposed black air duct on either side of the prow.
    const express::Hull hull(s);
    for(int cm:{s.minNose(),s.noseCm,s.maxNose()}){
        s.noseCm=cm;
        auto head=buildCar(s,Car::Lead);
        for(auto mat:{Console,Iron,Seal}){
            for(auto v:head.meshes.at(mat).vertices){
                if(v.z<1.284 || v.z>2.193 || v.x<-2.58 || std::abs(v.y)>1.16)continue;
                assert(v.x<hull.point(v.y*1.65/s.halfWidth(),v.z).x+.003);
            }
        }
    }
}
static void checkSunrise(){
    const Spec s=ridePreset(Series::Sunrise);
    assert(s.seto() && s.cars==7 && std::abs(s.trainLength()-149.84)<1.e-5);
    assert(!preset(Series::Sunrise).seto() && preset(Series::Sunrise).cars==3);
    assert(s.halfWidth()==1.4675 && s.speedKmh==130);
    constexpr int counts[]={21,26,20,14,30,26,21};
    int places=0;
    for(int car=0;car<s.cars;++car){
        const auto role=roleOf(s,car);
        const auto plan=seto::plan(car);
        int beds=0;
        for(auto r:plan){
            assert(r.at>1. && r.at<s.length(car)-1.);
            assert(r.floor>=seto::lower && r.floor<3.);
            if(r.kind==seto::Kind::Lounge)assert(car==2 && !r.guests());
            if(r.kind==seto::Kind::Twin)assert(car==3 && r.guests()==2);
            if(r.kind==seto::Kind::Nobi)assert(car==4 && r.number<14);
            beds+=r.guests();
        }
        Seating seats;
        Doors doors;
        auto shell=buildCar(s,role,{.seats=&seats,.doors=&doors,.carIndex=car});
        checkMesh(shell);checkMesh(doors[0]);
        assert(counts[car]==beds && seats.size()==size_t(beds));
        places+=beds;
        for(auto& seat:seats){
            auto p=seat.position;
            assert(p.x<0 && p.x>-s.length(car) && std::abs(p.y)<s.halfWidth());
            assert(p.z>seto::lower && p.z<3.15);
        }
        const double x=entryCenter(s,role,0,car);
        assert(doorGroups(s,role,car)==1 && !doors[1].triangles());
        const auto slide=doorPosition(s,1.,0,role,car);
        assert(std::abs(slide.x)>seto::opening(car) && slide.y>.08 && (slide.x>0)==(car==0));
        for(double z:{1.61,2.501}){
            for(double edge:{-.34,0.,.34}){
                const double at=x+edge*seto::opening(car);
                V a{at-.001,1.234,z},b{at+.001,1.652,z};
                assert(obstruction(s,shell,a,b)==Count);
                if(z<2. || edge==0.)assert((obstruction(s,doors[0],a,b)==Count)==(z>2.));
            }
        }
        if(!car || car==6)assert(shell.lamps.size()==(car?2:4));
        if(!car){
            const auto eye=driverEye(s,false,true);
            assert(obstruction(s,shell,eye,{eye.x+82,0.,0.})==Count);
        }
    }
    assert(places==158 && estimate(s).capacity==places);
}
static void checkGangways(){
    for(int i=0;i<fleetSize;i++){
        const Spec s=ridePreset(Series(i));
        if(s.freight())continue;
        for(Car role:{Car::Lead,Car::Coach,Car::Tail}){
            if(s.locomotive() && role==Car::Lead)continue;
            if(s.cars==2 && role==Car::Coach)continue;
            // Check a closed saloon clear of the two open decks and any helper.
            const int coach=s.heritage()?std::max(1,s.cars-3):1;
            const double width=s.swallow()||s.vintageCoaches()||s.imperial()?swallow::half:s.hitoyoshi()?hito::half:s.ginga()?1.4:s.yamaguchi()?yama::half:s.halfWidth();
            const auto shell=buildCar(s,role,{.oneWay=true,.carIndex=coach});
            // The LSE cab and air conditioners sit above the gangway roof.
            double h=s.lse()?lse::arch:shellHeight(s,role);
            for(bool front:{true,false}){
                if((front && role==Car::Lead) || (!front && role==Car::Tail))continue;
                double end=front?0:-s.length(role==Car::Coach?coach:0);
                auto through=[&](double y,double z){
                    return obstruction(s,shell,{end-.107,y,z},{end+.107,y,z})==Count;
                };
                // A high camera used to see through the shoulders. Neither
                // the inner lining nor the outside rubber may seal the aisle.
                for(int side:{-1,1}){
                    assert(!through(side*width*.965,2.19));
                    // The VSE's barrel vault curves lower at the shoulders.
                    assert(!through(side*width*.851,h-(s.vse()?.461:.303)));
                    assert(!through(side*.119,h-.127));
                    if(!s.locomotive() && !s.splitLevel())
                        assert(through(side*.291,2.17));
                }
            }
        }
    }
}
static void checkRideAlignment(){
    Corridor path;
    path.outing=path.shortRide=path.cityRenderer=true;
    path.distance=1280;
    path.tracks=2;
    path.terrain.resize(9);
    path.terrain[3].structure=path.terrain[4].structure=1;
    // Back-to-back curves across a river. In the tightest part of the
    // bend, extending a track normal 1.2 km would invert the water.
    for(int s=0;s<=1280;s+=40)
        path.bends.push_back(float(std::abs(s-640)<500?.319*std::sin((s-640)*pi/500.):0));
    path.prepare();
    checkArticulation(path,Series::VSE);
    checkArticulation(path,Series::LSE);
    checkRunningGear(path);
    Corridor back=path;
    back.returning=true;
    back.prepare();
    const auto end=path.point(1280);
    auto s=ridePreset(Series::N700S);
    for(int i=0;i<=1280;++i){
        assert((path.point(i)+back.point(1280-i)-end).norm()<1.e-6);
        assert(std::abs((path.point(i)-path.point(i-1)).norm()-1)<.00001);
        auto first=carriage(i,0,s,0,&path);
        auto next=carriage(i+1,0,s,0,&path);
        auto previous=carriage(i-1,0,s,0,&path);
        assert((next.forward-first.forward).norm()<.0022);
        assert((previous.forward+next.forward-first.forward*2.).norm()<.0001);
        if(i%10)continue;
        for(int k=1;k<s.cars;k++){
            const auto other=carriage(i,k,s,0,&path);
            const auto span=s.length(k-1);
            const auto gap=(first.point({-span,0,0})-other.origin).norm();
            assert(gap>.54 && gap<.56);
            // The outside corners travel farther than the centreline.
            // The two fairing halves overlap even on the tightest bend.
            for(double side:{-s.halfWidth(),s.halfWidth()})for(double z:{.68,3.72}){
                auto space=(first.point({-span,side,z})-other.point({0,side,z})).norm();
                assert(space>.43 && space<.337+.389);
            }
            first=other;
        }
    }
    for(int part:{3,4}){
        const auto bridge=buildCorridor(path,part);
        const auto& water=bridge.meshes.at(Water);
        auto vertex=[&](size_t i){
            const auto a=water.vertices[water.indices[i]];
            return V{a.x,a.y,a.z};
        };
        for(size_t i=0;i<water.indices.size();i+=3)
            assert((vertex(i+1)-vertex(i)).cross(vertex(i+2)-vertex(i)).z>0.);
    }
}
static void checkInstruments(){
    Spec express=preset(Series::N700S);
    express.speedKmh=120;
    assert(dialRange(express)==400);
    assert(std::abs(speedAngle(200/3.6,express))<1.e-6);
    assert(speedAngle(285/3.6,express)<0);
    assert(speedAngle(410/3.6,express)==speedAngle(400/3.6,express));
    for(auto cab:{express,ridePreset(Series::N700S)}){
        Model parked;
        buildWiper(parked,cab,-1.);
        for(int i=0;i<=12;i++){
            Model sweep;
            buildWiper(sweep,cab,i/6.-1.);
            checkMesh(sweep);
            for(auto& [key,mesh]:sweep.meshes){
                assert(mesh.indices==parked.meshes.at(key).indices);
                for(auto v:mesh.vertices){
                    double t=-v.x/cab.nose();
                    assert(std::abs(v.y)<1.1 && t>.53 && t<.815);
                }
            }
        }
    }
    Spec city=preset(Series::E235);
    assert(dialRange(city)==200);
    assert(speedAngle(-1,city)==speedAngle(0,city));
    assert(std::abs(speedAngle(100/3.6,city))<1.e-6);
    for(auto type:{Series::Zero,Series::Bullet100,Series::Bullet200}){
        auto spec=preset(type);
        checkMesh(buildPointer(spec));
        assert(linearSpeedometer(spec) && dialRange(spec)==300);
        for(int k=0;k<=300;k++){
            double v=k/3.6;
            assert(speedAngle(v,spec)==0);
            auto lead=pointerPosition(spec,v),rear=pointerPosition(spec,v,true);
            assert(std::abs(lead.x+rear.x+spec.length())<1.e-8);
            assert(std::abs(lead.y+rear.y)<1.e-8 && lead.z==rear.z);
            assert(std::abs(lead.y-(.22+.27-.54*k/300.))<1.e-8);
        }
        assert(pointerPosition(spec,-2.).y==pointerPosition(spec,0).y);
        assert(pointerPosition(spec,101.).y==pointerPosition(spec,300./3.6).y);
        for(auto role:{Car::Lead,Car::Tail}){
            auto cab=buildCar(spec,role);
            const auto& face=cab.meshes.at(Panel).vertices;
            int ends=0;
            for(auto v:face){
                assert(v.u>=0 && v.u<=1 && v.v>=0 && v.v<=1);
                if(v.v<433./512. || v.u>.3)continue;
                assert(v.u==0 || std::abs(v.u-300./1024.)<.00001);
                auto p=pointerPosition(spec,v.u==0?0:300./3.6,role==Car::Tail);
                assert(std::abs(std::abs(p.y-v.y)-.03)<1.e-5);
                assert(std::abs(std::hypot(p.x-v.x,p.z-v.z)-std::hypot(.003,.078))<1.e-5);
                ends++;
            }
            assert(ends==4);
        }
    }
    for(auto spec:{express,city,preset(Series::E233)}){
        auto cab=buildCar(spec,Car::Lead);
        const auto& face=cab.meshes.at(Panel).vertices;
        assert(face.size()>=48*4+12);
        for(auto v:face)assert(v.u>=0 && v.u<=1 && v.v>=0 && v.v<=1);
        assert((face.front().v<.5f)==(spec.series==Series::N700S));
        V center{};
        for(int i=0;i<48*4;++i)center=center+V{face[i].x,face[i].y,face[i].z};
        // Each lower or raised instrument panel takes its needle with it.
        assert((center*(1./192.)-speedDial(spec)-V{.006,0,0}).norm()<.0001);
    }
    for(auto type:{Series::E233,Series::E235,Series::Ginza,Series::GinzaRetro,Series::Osaka}){
        auto s=ridePreset(type);
        auto handle=masterHandle(s);
        checkMesh(handle);
        for(auto length:{s.minNose(),s.noseCm,s.maxNose()}){
            s.noseCm=length;
            for(bool rear:{false,true}){
                auto car=rear?Car::Tail:Car::Lead;
                auto deck=buildCar(s,car,{.movingHandle=true});
                assert(deck.triangles()+handle.triangles()==buildCar(s,car).triangles());
                auto dial=pointerPosition(s,0,rear);
                V centre{};
                int rim=0;
                for(auto v:deck.meshes.at(Panel).vertices){
                    if(v.u<.75)continue;
                    centre=centre+V{v.x,v.y,v.z};
                    rim++;
                }
                assert(rim==192);
                assert((centre*(1./rim)-dial-V{rear?-.006:.006,0,0}).norm()<.0001);
                for(double a:{-1.35,-.2,0.,.3,1.3}){
                    auto lever=handleFrame(s,{.acceleration=a,.door=0},rear);
                    assert(std::abs(lever.forward.cross(lever.left).z-lever.up.z)<1.e-8);
                    auto grip=lever.point({0,0,.128});
                    const double gap=(dial.x-grip.x)*(rear?-1.:1.);
                    assert(gap>.20 && gap<.34 && grip.z>2.32 && grip.z<dial.z);
                    if(a!=0)assert((gap-.27)*a>0);
                    if(a==0)assert(std::abs(gap-.27)<1.e-8);
                }
            }
        }
    }
    for(auto type:{Series::JNR103,Series::JNR201,Series::JR205,Series::KiHa40,Series::DD51}){
        auto spec=preset(type);
        assert(!linearSpeedometer(spec));
        auto cab=buildCar(spec,Car::Lead);
        std::array<int,5> tiles{};
        int speedPoints=0,cardPoints=0;
        V sum{};
        for(auto v:cab.meshes.at(Panel).vertices){
            double u=v.u*1024.,t=v.v*512.;
            if(t>=203 && t<=235)cardPoints++;
            if(t>=241 && t<=310){
                auto id=int((u-256.)/72.);
                assert(u>=256 && id>=0 && id<5);
                tiles[id]++;
            }
            if(t>311 && std::abs(u-418)<96){
                speedPoints++;
                sum=sum+V{v.x,v.y,v.z};
            }
        }
        assert(speedPoints==192);
        assert((sum*(1./192.)-speedDial(spec)-V{.0063,0,0}).norm()<.0001);
        assert(cardPoints==(type==Series::KiHa40?0:16));
        assert(tiles[0]==192 && tiles[1]==(type==Series::JR205?0:192));
        assert(tiles[2]==(type==Series::JNR201?192:0));
        assert(tiles[3]==(type==Series::JNR103 || type==Series::JNR201?192:0));
        assert(tiles[4]==(spec.commuter()?0:192));
    }
    for(int i=0;i<fleetSize;i++){
        auto s=ridePreset(Series(i));
        if(!s.twinLevers() && !s.powerDesk() && !s.expressDesk())continue;
        const bool pair=s.twinLevers();
        for(int length:{s.minNose(),s.noseCm,s.maxNose()}){
            s.noseCm=length;
            assert(s.rearNoseCm()==(s.series==Series::E956?2200:s.locomotive() && pair?260:length));
            for(bool rear:{false,true}){
                Car role=rear?Car::Tail:Car::Lead;
                auto cab=buildCar(s,role,{.movingHandle=true});
                auto total=cab.triangles();
                int count=controllerCount(s,role);
                assert(count==((s.nanatsu() || s.hauledGoods()) && rear?0:pair?2:1));
                for(int j=0;j<count;j++){
                    const auto grip=masterHandle(s,j);
                    checkMesh(grip);
                    total+=grip.triangles();
                    auto throttle=handleFrame(s,{.acceleration=1.,.door=0.},rear,j);
                    auto brake=handleFrame(s,{.acceleration=-1.,.door=0.},rear,j);
                    assert((throttle.origin-brake.origin).norm()<1.e-8);
                    double facing=rear?-1.:1.;
                    if(s.olderDesk() && s.rotaryHandle(j)){
                        assert(throttle.up.z==1 && brake.up.z==1);
                        assert((throttle.forward.y*facing<-.71)==(j==0));
                        assert((brake.forward.y*facing>.62)==(j==1));
                        continue;
                    }
                    assert((throttle.up.x*facing<0)==(j==0));
                    if(!s.conventional() && j==1){
                        assert(brake.left.x*facing>.72 && throttle.left.x==0);
                        assert(brake.up.z==1. && brake.origin.y*facing>.59);
                    }else assert((brake.up.x*facing>0)==(!pair || j==1));
                }
                assert(total==buildCar(s,role).triangles());
                if(!s.powerDesk())continue;
                // The rear pointer used to sit 1.15 m in front of the M250
                // dial because it inherited a locomotive trailer length.
                for(bool through:{false,true}){
                    if(!drivingCab(s,role,through))continue;
                    auto unit=buildCar(s,role,{.oneWay=through});
                    V center{};
                    V secondCenter{};
                    int second=0;
                    int n=0;
                    for(auto v:unit.meshes.at(Panel).vertices){
                        if(v.v*512.<=311 || std::abs(v.u*1024.-418.)>96)continue;
                        if(s.momotaro() && v.x<-9.1){
                            secondCenter=secondCenter+V{v.x,v.y,v.z};
                            second++;
                            continue;
                        }
                        center=center+V{v.x,v.y,v.z};
                        n++;
                    }
                    if(s.momotaro()){
                        assert(second==192);
                        auto p=pointerPosition(s,0);
                        assert((secondCenter*(1./second)-V{-18.2063-p.x,-p.y,p.z}).norm()<.0001);
                    }
                    assert(n==192);
                    assert((center*(1./n)-pointerPosition(s,0,rear)-V{rear?-.0063:.0063,0,0}).norm()<.0001);
                }
            }
        }
    }
    // All three raked displays face the same driver, but the outer
    // screens wrap around the seat. Changing nose length must move
    // all of the controls and the speed pointer with the seated eye.
    int modern=0;
    for(int i=0;i<fleetSize;i++){
        auto s=ridePreset(Series(i));
        if(s.conventional() || linearSpeedometer(s))continue;
        modern++;
        for(int length:{s.minNose(),s.noseCm,s.maxNose()}){
            s.noseCm=length;
            Model desk;
            bulletDesk(desk,s);
            checkMesh(desk);
            auto lead=pointerPosition(s,0.),tail=pointerPosition(s,0.,true);
            auto eye=driverEye(s,false,true);
            assert(std::abs(lead.x-eye.x-1.227)<1.e-6);
            // The rear Kodama cab is farther into the taper, leaving
            // space for the play desk. Preserve the eye-to-dial distance.
            auto behind=driverEye(s,true,true);
            assert(std::abs(tail.x+s.length()+behind.x+1.227)<1.e-6);
            if(!s.kodama())
                assert(std::abs(lead.x+tail.x+s.length()-(s.rearNose()-s.nose()))<1.e-6);
            std::array<int,3> screens{};
            int dial=0;
            V center{};
            for(auto& v:desk.meshes.at(Panel).vertices){
                if(v.u>=.75){
                    center=center+V{v.x,v.y,v.z};
                    dial++;
                }else if(v.v<146./512.){
                    screens[int(v.u*4)]++;
                    assert(v.nx<-.72 && v.nz>.04 && v.z<2.9+deskRise(s) && v.x>eye.x);
                    assert(v.u<.25?v.ny<-.03:v.ny>.03);
                }
            }
            assert(dial==192 && screens[0]==4 && screens[1]==4 && screens[2]==4);
            auto nominal=lead+V{.006,meterOffset(s)-lead.y,0.};
            assert((center*(1./dial)-nominal).norm()<.0001);
        }
    }
    assert(modern==22);
    Model card;
    card.decal(Crown,{0,0,1},{0,0,0},{0,1,0},{0,1,1},0,0,1,1);
    auto& pts=card.meshes.at(Crown).vertices;
    assert(pts[0].u==0&&pts[0].v==0&&pts[1].u==0&&pts[1].v==1);
    assert(pts[2].u==1&&pts[2].v==1&&pts[3].u==1&&pts[3].v==0);
}
static void checkVerticalLook(){
    for(View view:{View::Walk,View::Driver,View::Seat,View::Chase,View::Fly,View::Design}){
        Journey j;
        j.onboard=view==View::Driver || view==View::Seat;
        j.change(view);
        assert(j.view==view);
        auto pitch=[&]{
            auto camera=j.camera();
            return (camera.target-camera.eye).unit().z;
        };
        double start=pitch();
        j.look(0,.04);
        assert(pitch()>start);
        j.look(0,-.08);
        assert(pitch()<start);
        j.look(0,.04);
        assert(std::abs(pitch()-start)<1.e-8);
        if(view==View::Chase || view==View::Design){
            j.look(0,2.);
            assert(j.camera().eye.z>=platform);
            double limit=pitch();
            j.look(0,-.02);
            assert(pitch()<limit);
        }
    }
}
static void checkCameraRide(){
    Corridor path;
    path.distance=5000;
    path.seed=29;
    path.terrain.resize(33,{120,.54,0,62,234});
    path.terrain[8].structure=2;
    path.prepare();
    auto dot=[](V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;};
    for(int i=0;i<fleetSize;i++)for(auto view:{View::Driver,View::Seat,View::Walk}){
        Journey j;
        j.train=preset(Series(i));
        j.line=&path;
        j.onboard=true;
        j.foot={j.train.door(),0,platform};
        j.run={22,950,0,0,false,false};
        j.change(view);
        V start,aim;
        for(int sample=0;sample<170;++sample){
            j.tick(sample%2==0?.0111:.0168,{});
            j.run.position=950.+sample*8.46;
            path.base=int(j.run.position/160.)*160;
            const auto cam=j.camera();
            auto f=j.car(j.interiorCar());
            auto rel=[&](V d){return V{dot(d,f.forward),dot(d,f.left),dot(d,f.up)};};
            V p=rel(cam.eye-f.origin),look=rel(cam.target-cam.eye);
            if(!sample){start=p;aim=look;}
            assert((p-start).norm()<1.e-7 && (look-aim).norm()<1.e-7 && (cam.up-f.up).norm()<1.e-8);
        }
    }
    path.base=0;
    for(auto view:{View::Chase,View::Fly}){
        Journey j;
        j.onboard=true;
        j.line=&path;
        j.run.position=1000;
        j.change(view);
        j.look(.73,-.24);
        auto prev=j.camera();
        for(int i=1;i<1400;i++){
            j.run.position=1000.+.5*i;
            auto next=j.camera();
            assert((next.eye-prev.eye).norm()<.78 && std::abs(next.fov-prev.fov)<.086);
            prev=next;
        }
    }
    // Check the curved lining itself. A rectangular camera clamp can
    // put the fly camera outside the arch, looking straight at concrete.
    for(int tracks:{1,2}){
        path.tracks=tracks;
        Journey j;
        j.onboard=true;
        j.line=&path;
        j.run.position=1000;
        j.change(View::Fly);
        for(int x=1060;x<1580;x++){
            j.run.position=x;
            const auto cam=j.camera();
            const auto toward=(j.car(0).point({-11.,0,1.8})-cam.eye).unit();
            assert(dot(toward,cam.target-cam.eye)>.99999);
            const double s=x+j.drone.x;
            if(s<1280 || s>1440)continue;
            const auto tube=track(s,&path);
            const auto p=cam.eye-tube.origin;
            const double offset=dot(p,tube.left)-(tracks==2?6.:0.);
            const double r=tracks==2?11.93:5.94;
            const double ceiling=2.92+6.05*std::sqrt(1.-offset*offset/(r*r));
            assert(ceiling>dot(p,tube.up)+.55);
        }
    }
}
static void checkTrainworks(){
    size_t triangles=0;
    for(int i=0;i<int(Fixture::Total);i++){
        auto group=buildFixture(Fixture(i));
        checkMesh(group);
        triangles+=group.triangles();
    }
    Corridor path;
    path.provingGround=true;
    path.distance=18000;
    path.terrain.resize(114,{132,.51,0,32,67});
    path.prepare();
    for(int d=-130;d<2400;d+=5)assert((path.point(d)-V{double(d),0,0}).norm()<1.e-6);
    for(int id:{-1,0,1,2,3,112})checkMesh(buildCorridor(path,id));
    for(int i=0;i<fleetSize;++i){
        auto design=preset(Series(i));
        auto trial=[&](double dt){
            Journey test;
            test.line=&path;
            test.train=design;
            test.onboard=true;
            test.change(View::Driver);
            test.tick(.25,{});
            assert(!test.trial.elapsed);
            test.run.automatic=true;
            test.run.open=false;
            while(test.time<1800&&!test.trial.finished)test.tick(dt,{});
            auto result=test.trial;
            assert(result.finished&&test.atPlatform()&&result.peak>=55);
            assert(result.sixty>0&&result.sixty<result.kilometre&&result.kilometre<result.elapsed);
            assert(result.braking>90&&result.braking<200&&result.sampled==Trial::sections);
            assert(!result.trace[0]&&!result.trace.back());
            for(int a=1;a<result.sampled;a++)assert(result.trace[a]>0&&result.trace[a]<=result.peak+.5);
            test.tick(.25,{});
            assert(test.trial.elapsed==result.elapsed);
            return result;
        };
        auto timed=trial(.25);
        if(i%8==0){
            auto low=trial(1./57.);
            assert(low.trace==timed.trace&&low.sixty==timed.sixty&&low.elapsed==timed.elapsed);
        }
        for(Car role:{Car::Lead,Car::Coach,Car::Tail}){
            Model trucks;
            auto body=buildCar(design,role,{.trucks=&trucks});
            checkMesh(body);
            if(trucks.triangles())checkMesh(trucks);
            checkRunningGear(design,role,body,trucks);
            assert(body.triangles()+trucks.triangles()==buildCar(design,role).triangles());
            for(auto& [key,mesh]:body.meshes)for(auto v:mesh.vertices)
                assert(v.z+2.32<9.45);
        }
        for(auto foot:{V{4.76,5.88,platform},V{-106.,-2.86,-.04},V{29.4,.7,-.04},V{19.,4.09,.615}}){
            Journey j;
            j.line=&path;
            j.train=design;
            j.foot=foot;
            j.run.door=0;
            j.run.open=false;
            j.action();
            for(int k=0;k<610&&(!j.onboard||j.foot.y>.01);k++){
                auto before=j.foot;
                j.tick(.1,{});
                assert((j.foot-before).norm()<.405);
            }
            assert(j.onboard&&j.run.door>.999&&j.foot.y<.05&&j.run.position==0);
        }
    }
    std::cout<<"Assembly hall, cranes, lift clearance, ramp and boarding passed ("<<triangles<<" triangles)\n";
}
static void checkCrossing(){
    for(int i=0;i<4;i++)checkMesh(buildHarbour(i));
    for(bool ferry:{false,true}){
        auto ship=buildVessel(ferry);
        checkMesh(ship);
        for(auto& [key,mesh]:ship.meshes)for(auto v:mesh.vertices)
            assert(std::abs(v.x)<57 && std::abs(v.y)<12 && v.z<33 && v.z>-5);
    }
    for(bool reverse:{false,true}){
        Corridor line;
        line.returning=reverse;
        line.distance=72000.;
        line.terrain.resize(451);
        for(int i=0;i<450;i++){
            double d=line.chainage(i*160.+80);
            line.terrain[i].structure=d>=30240&&d<44800?inlandSea:0;
        }
        line.prepare();
        const double sea=line.point(36000).z-bridgeElevation(36000);
        Journey ride;
        ride.line=&line;ride.onboard=true;ride.run.position=line.chainage(39430);
        assert(ride.lookout({-218,237,16},-.61,-.109,74));
        assert(!ride.lookout({0,945,11},0.,0.,51));
        assert(ride.lookout({0,940,285},0.,0.,51));
        for(int d=39430;reverse?d>=30200:d<=44850;d+=reverse?-5:5){
            ride.run.position=line.chainage(d);
            auto previous=ride.drone;
            ride.fly(.05,0,0,0);
            assert((previous-ride.drone).norm()<3.);
        }
        assert(ride.drone.y<=79 && ride.drone.z<=86);
        for(int d=30240;d<44800;d+=5){
            auto a=line.point(line.chainage(d)),b=line.point(line.chainage(d+5));
            assert(std::abs((b-a).norm()-5)<.00001);
            assert(std::abs(a.z-sea-bridgeElevation(d))<.0001);
            assert(std::abs(b.z-a.z)<=.05001);
            if(d>=37300&&d<=40570)assert(a.z-sea>69.);
        }
        for(int n:{1,2}){
            line.tracks=n;
            for(int sector=47;sector<70;sector++){
                line.base=line.chainage(sector*640.);
                auto group=buildCrossing(line,sector);
                checkMesh(group);
                assert(group.meshes.count(Highway)&&group.meshes.count(Enamel));
                for(auto& part:group.meshes)for(auto v:part.second.vertices)
                    assert(std::abs(v.x)<1360&&v.z-sea<200);
            }
            int id=int(line.chainage(39200.)/160);
            line.base=id*160.;
            auto rail=buildCorridor(line,id);
            checkMesh(rail);
            assert(rail.meshes.count(DeckLamp)&&!rail.meshes.count(Grass));
        }
    }
}
static void checkMarsh(){
    auto c11=preset(Series::C11);
    for(int centimetres:{c11.noseCm-60,c11.noseCm,c11.noseCm+60}){
        c11.noseCm=centimetres;
        auto tank=buildSteam(c11);
        checkMesh(tank);
        assert(tank.meshes.contains(Carmine));
        // The crest lies between the lamp bracket and the coupler.
        for(const auto& v:tank.meshes.at(Carmine).vertices)
            assert(v.x<-.59&&v.x>-.76&&v.z>1.75&&v.z<2.89&&std::abs(v.y)<.38);
        checkGear(c11);
    }
    for(bool back:{true,false}){
        Corridor line;
        line.wetland=true;
        line.returning=back;
        line.distance=48100.;
        line.terrain.resize(302);
        line.prepare();
        for(int tracks:{1,2}){
            line.tracks=tracks;
            // A 32 m span can extend into its neighbour. Check the
            // assembled crossing in physical chainage order.
            std::array<int,6> girders{};
            std::array<int,48> strips{};
            for(int k=int((back?line.distance-1392.:1200.)/160);
                    k<=int((back?line.distance-1200.:1392.)/160);k++){
                line.base=160*k;
                auto section=buildCorridor(line,k);
                auto mark=[&](Surface mat,double z,int spacing,auto& result){
                    if(!section.meshes.contains(mat))return;
                    for(auto a:section.meshes.at(mat).vertices){
                        if(std::abs(a.z-z)>.002)continue;
                        const double fromBank=a.x-line.point(line.chainage(1200.)).x;
                        const double distance=back?-fromBank:fromBank;
                        const int span=int(std::round(distance/spacing));
                        if(span>=0&&span<int(result.size())&&std::abs(distance-span*spacing)<.055)
                            ++result[span];
                    }
                };
                mark(River,-5.41,4,strips);
                mark(Girder,-2.33,32,girders);
            }
            for(auto n:strips)assert(n>=2);
            for(auto n:girders)assert(n>=2*tracks);
            for(double x:{0.,1212.,1296.,1386.,16500.,24120.,48000.}){
                int k=int(line.chainage(x)/160);
                line.base=160*k;
                auto area=buildCorridor(line,k);
                checkMesh(area);
                if(x>1200&&x<1392){
                    assert(area.meshes.contains(River));
                }else assert(area.meshes.contains(Snow));
                assert(!area.meshes.contains(Tea)&&!area.meshes.contains(Grass));
            }
            line.base=0;
            double y=line.point(line.chainage(1200.)).y;
            for(double x=1200;x<=1392;x+=4){
                V p=line.point(line.chainage(x));
                assert(std::abs(p.y-y)<.002&&std::abs(p.z)<.0001);
            }
        }
    }
    std::cout<<"Winter line, C11 plates, animated motion and river in both directions passed\n";
}
static void checkCorridor(){
    Corridor path;
    path.distance=5000;
    path.seed=29;
    path.terrain.resize(33,{120,.54,0,62,234});
    path.terrain[8].structure=2;
    path.terrain[17].structure=1;
    path.prepare();
    auto a=path.point(2530);
    path.prepare();
    assert((path.point(2530)-a).norm()<1.e-7);
    for(int d=0;d<5000;d+=5){
        auto delta=path.point(d+5)-path.point(d);
        assert(std::abs(delta.norm()-5)<1.e-7 && std::abs(delta.z)<=.0551);
    }
    path.base=2400;
    assert((path.point(2530)+V{2400,0,0}-a).norm()<1.e-6);
    path.base=0;
    {
        auto mill=buildSteelworks(1);
        checkMesh(mill);
        auto extended=buildSteelworks(2);
        checkMesh(extended);
        assert(extended.triangles()>mill.triangles());
        for(const auto& surface:extended.meshes)
            for(auto v:surface.second.vertices){
                assert(std::abs(v.x)<80 && v.y<=-23 && v.y>=-117);
                assert(v.z>=-1 && v.z<49);
            }
        for(int assembly=1;assembly<=6;++assembly)checkMesh(buildSteelworks(1,assembly));
    }
    auto quiet=buildCorridor(path,0);
    checkMesh(quiet);
    assert(quiet.meshes.count(Paving) && quiet.meshes.count(Crown));
    path.departure=6;
    path.industry[0]=2;
    path.tracks=2;
    auto built=buildCorridor(path,0);
    assert(built.triangles()>quiet.triangles());
    checkMesh(built);
    for(int id:{-1,1,8,17,31})checkMesh(buildCorridor(path,id));
    path.cityRenderer=true;
    path.terrain[16].tea=path.terrain[17].tea=true;
    auto crop=buildCorridor(path,16);
    checkMesh(crop);
    assert(crop.meshes.count(Tea) && crop.meshes.count(Furrow));
    {
        auto fastener=buildFastening();
        checkMesh(fastener);
        for(auto& [part,data]:fastener.meshes)
            for(auto p:data.vertices)assert(p.z<-.07 && p.z>-.2 && std::abs(p.y)<.96);
        assert(crop.meshes.count(RailCrown) && crop.meshes.count(RailWeb));
        assert(crop.meshes.count(Roadbed) && crop.meshes.count(Sleeper));
        Model single;
        railHead(single,Frame{},Frame{{4,0,0}},.75);
        for(auto p:single.meshes.at(RailCrown).vertices)assert(p.y>=.7174 && p.y<=.7826 && p.z<=0);
        assert(250*tieSpacing==160.);
    }
    {
        auto single=buildCorridor(path,17);
        assert(!single.meshes.count(Tea)); // No crops through the viaduct
        const auto banks=single.meshes.at(Bank).vertices.size();
        assert(banks>0);
        path.terrain[16].structure=path.terrain[18].structure=1;
        for(int segment:{16,17,18}){
            auto bridge=buildCorridor(path,segment);
            checkMesh(bridge);
            assert(bridge.meshes.count(Water));
            if(segment==17)assert(!bridge.meshes.count(Bank));
            else assert(bridge.meshes.at(Bank).vertices.size()*2==banks);
        }
        path.terrain[16].structure=path.terrain[18].structure=0;
    }
    for(int lanes:{1,2}){
        path.tracks=lanes;
        auto bore=buildCorridor(path,8);
        checkMesh(bore);
        assert(bore.meshes.count(Headwall) && bore.meshes.count(StripLamp) && bore.meshes.count(Pine));
        assert(bore.meshes.at(PortalName).vertices.size()==8);
        auto& shell=bore.meshes.at(Lining);
        assert(shell.vertices.size()==16*30*4);
        for(const auto& v:shell.vertices){
            assert(v.u>=16. && v.u<=144.);
            assert(std::abs(v.nx*v.nx+v.ny*v.ny+v.nz*v.nz-1.)<.001);
        }
        path.terrain[7].structure=path.terrain[9].structure=2;
        auto deep=buildCorridor(path,8);checkMesh(deep);
        assert(deep.meshes.at(Lining).vertices.size()==20*30*4);
        assert(!deep.meshes.count(Pine));
        assert(!deep.meshes.count(PortalName));
        path.terrain[7].structure=path.terrain[9].structure=0;
    }
    const auto& hedge=crop.meshes.at(Tea);
    for(size_t i=0;i<hedge.indices.size();i+=3){
        auto p=[&](size_t j){
            auto v=hedge.vertices[hedge.indices[i+j]];
            return V{v.x,v.y,v.z};
        };
        assert((p(1)-p(0)).cross(p(2)-p(0)).norm()>1.e-6);
    }
    path.cityRenderer=false;
    for(bool alternate:{true,false}){
        checkMesh(buildRoadCar(alternate));
        checkMesh(buildTraveller(alternate));
    }
    Journey j;
    j.train=preset(Series::N700S);
    j.line=&path;
    j.onboard=true;
    j.change(View::Walk);
    j.foot={-j.train.length(),0,platform};
    j.tick(.2,{-1,0});
    assert(j.walkCar==1);
    j.tick(.25,{1,0});
    assert(j.walkCar==0);
    int places=0;
    for(int i=0;i<j.train.cars;i++){
        bool rear=i==j.train.cars-1;
        j.walkCar=i;j.foot={rear?-7.:-18.,0,platform};
        j.tick(.04,{});
        assert(std::abs(j.foot.y-(rear?-.255:.255))<.15);
        Seating seats;
        buildCar(j.train,rear?Car::Tail:i?Car::Coach:Car::Lead,{.seats=&seats});
        assert(seats.size()==((rear||!i)?36:70));
        places+=int(seats.size());
        for(auto& s:seats)assert(std::abs(s.position.y-j.foot.y)>.40);
    }
    assert(places==estimate(j.train).capacity);
    j.walkCar=0;
    j.change(View::Fly);
    auto initial=j.camera().eye;
    j.fly(.1,1,1,1);
    assert(j.interiorCar()==-1 && j.camera().eye.z>initial.z && (j.camera().eye-initial).norm()>1);
    for(int i=0;i<600;++i)j.fly(.1,0.,1.,-1.);
    assert(j.drone.z>=1. && std::abs(j.drone.y)<=79 && j.onboard);
    auto stopped=j.run.position;
    assert(!j.lookout({0,100,1},1.,.4,18));
    assert(j.lookout({25,51,6},-1.95,.08,43));
    assert(j.view==View::Fly && j.camera().fov==43 && j.run.position==stopped);
    j.change(View::Fly);
    assert(j.camera().fov==59);
    assert((initial-j.camera().eye).norm()<.001);
    j.change(View::Chase);
    j.run.position=1300;
    auto cam=j.camera();
    assert(std::abs(cam.eye.y-path.point(1316).y)<6.);
    assert(!j.stepOut());
    j.run.automatic=true;
    path.authority=1894;
    for(int i=0;i<700;i++)j.tick(.1,{});
    assert(j.run.speed==0 && j.run.position>1892 && j.run.position<=1894);
    assert(j.run.automatic && !j.atPlatform() && !j.stepOut());
    for(int i=0;i<100;i++)j.tick(.1,{0,0,true});
    assert(j.run.speed==0 && j.run.position<=1894);
    path.authority=-1;
    for(int i=0;i<30;i++)j.tick(.1,{});
    assert(j.run.speed>1.);
    for(int i=0;i<3500 && j.run.automatic;++i)j.tick(.1,{});
    assert(j.run.position>4998&&j.atPlatform()&&j.stepOut());
    for(int i=0;i<40;++i)j.tick(.1,{});
    assert(!j.onboard&&j.foot.y>3.6);
    j.action();
    for(int i=0;i<40;++i)j.tick(.1,{});
    assert(j.onboard);
}
static void checkApproach(){
    Corridor path;
    path.distance=515000;
    for(int id=0;id<fleetSize;id++){
        Journey j;
        j.train=preset(Series(id));
        j.line=&path;
        j.onboard=true;
        j.change(View::Driver);
        const int load=j.train.freight()?estimate(j.train).capacity:0;
        j.run={15,path.distance-210,0,0,false,false};
        path.authority=path.distance-5;
        assert(!j.stop.begin(j.train,j.run,load,&path));
        path.authority=-1;
        assert(j.stop.begin(j.train,j.run,load,&path));
        const double ideal=j.stop.guide(j.run);
        assert(ideal>.3&&ideal<.9);
        const double first=j.stop.guide(j.run,0,true);
        assert(first>ideal+.09&&first<1.);
        j.stop.running=true;
        j.stop.lever=first;
        while(j.stop.entryKph<0&&!j.stop.finished)j.tick(.016,{});
        assert(std::abs(j.stop.entryKph-30.)<.04);
        j.stop.lever=j.stop.guide(j.run);
        assert(j.stop.lever<first);
        while(!j.stop.finished&&j.stop.time<60)j.tick(.016,{});
        assert(j.stop.finished&&!j.stop.rescued&&std::abs(j.stop.target-j.run.position)<.01);
        j.stop.reset(j.run);
        j.tick(.25,{});
        assert(j.run.position==path.distance-210);
        auto test=[&](double dt,double brake){
            j.stop.reset(j.run);
            j.stop.running=true;
            j.stop.lever=brake;
            const auto predicted=j.stop.projection(j.run,brake);
            double last=j.run.position;
            for(int k=0;k<5000&&!j.stop.finished;k++){
                j.tick(dt,{});
                assert(j.run.position>=last&&j.run.position<=path.distance);
                last=j.run.position;
                if(!j.stop.rescued)
                    assert(std::abs(j.stop.projection(j.run,brake)-predicted)<.0001);
            }
            assert(j.stop.finished&&!j.run.speed);
            const double final=last-j.stop.target;
            if(!j.stop.rescued)assert(std::abs(final-predicted)<.0001);
            j.tick(.25,{0,0,true,false});
            assert(j.run.position==last);
            return final;
        };
        const double small=test(.017,ideal);
        assert(std::abs(small)<.045&&!j.stop.rescued);
        assert(test(.247,ideal)==small);
        assert(test(.25,0)<1.&&j.stop.rescued);
        assert(test(.25,1.)<-3&&!j.stop.rescued);
        j.stop.reset(j.run);
        j.stop.running=true;
        j.stop.lever=.7;
        for(int n=0;n<20;n++)j.tick(.1,{});
        j.stop.lever=.24;
        j.tick(.09,{});
        j.stop.lever=j.stop.guide(j.run);
        for(int n=0;n<400&&!j.stop.finished;n++)j.tick(.1,{});
        assert(j.atPlatform()&&std::abs(j.run.position-j.stop.target)<.06);
    }
    std::cout<<"All models, variable pressure, prediction, stop protection, retry and timing passed\n";
}
int main(){
    checkShortRides();
    checkRideAlignment();
    checkGangways();
    checkSunrise();
    checkRapit();
    checkGse();
    checkVse();
    checkLse();
    checkShimakaze();
    checkHinotori();
    checkNarita();
    checkAzusa();
    checkWhiteSonic();
    checkSkyliner();
    checkS51();
    checkLaview();
    checkSpacia();
    checkSaphir();
    checkShiki();
    checkMizukaze();
    checkSevenStars();
    checkKokuden();
    checkGinza();
    checkOsaka400();
    checkKiha();
    checkParcels();
    checkKoki();
    checkCouplers();
    checkKintaro();
    checkAichi();
    checkYamaguchi();
    checkKushiro();
    checkGinga();
    checkMax();
    checkMaxPair();
    checkHito();
    checkSwallow();
    checkUmekoji();
    checkInstruments();
    checkCabSightlines();
    checkCorridor();
    checkRouteScenery();
    checkCrossing();
    checkMarsh();
    checkTrainworks();
    checkApproach();
    checkVerticalLook();
    checkCameraRide();
    checkCompany();
    checkFleet();
    Spec s;
    for(int car=2;car<=4;car++)for(int paint=0;paint<7;paint++){
        Spec a{2,Finish(paint),600+100*paint,car,60+paint*70};
        assert(decode(encode(a),s)&&s==a);
    }
    auto original=s;
    for(auto data:{"{}","null","{\"version\":1,\"paint\":7,\"noseCm\":650,\"cars\":2,\"speedKmh\":320}",
        "{\"version\":2,\"paint\":0,\"noseCm\":720,\"cars\":2,\"speedKmh\":320}",
        "{\"version\":1,\"paint\":0,\"noseCm\":720,\"cars\":2,\"cars\":2}",
        "{\"version\":1,\"paint\":0,\"noseCm\":800,\"cars\":2,\"speedKmh\":300.0}",
        "{\"version\":1,\"paint\":0,\"noseCm\":800,\"cars\":2,\"speedKmh\":300}x"})
        assert(!decode(data,s)&&s==original);
    LocalDesigner ai;
    auto a=ai.interpret("Make a blue bullet train with a really long nose.",{});
    assert(a && a.spec.noseCm==1450 && a.spec.paint==Finish::Blue);
    auto b=ai.interpret("A purpel train with 4 cars at 500 km/h",a.spec);
    assert(b && b.spec.paint==Finish::Violet && b.spec.cars==4 && b.spec.speedKmh==500);
    assert(!ai.interpret("9999 cars",{}));assert(!ai.interpret("______",{}));
    assert(!ai.interpret("no blue",{}));assert(!ai.interpret("1 km/h",{}));
    std::vector<uint32_t> drawing(200*60,0xffffff);
    assert(!ai.sketch(drawing,200,60,{}));
    for(int x=4;x<196;x++)for(int y=8+std::max(0,x-93)/4;y<46;y++) drawing[y*200+x]=0x1166cc;
    auto pic=ai.sketch(drawing,200,60,{});
    assert(pic && pic.spec.paint==Finish::Blue && pic.spec.noseCm>950);
    SketchPad pad;
    auto outline=[&](int nose){
        pad.clear();pad.draw(40,40);pad.draw(712-nose,40);pad.draw(712,142);
        pad.draw(712,200);pad.draw(40,200);pad.draw(40,40);pad.lift();
        return pad.read({});
    };
    auto shortNose=outline(154),longNose=outline(385);
    assert(shortNose && longNose && longNose.spec.noseCm>shortNose.spec.noseCm+270);
    assert(longNose.spec.paint==Finish::Blue);
    Studio edit;assert(edit.begin());assert(edit.preview(longNose));edit.undo();
    assert(edit.game.train==Spec{});edit.redo();assert(edit.game.train==longNose.spec);
    edit.finish(false);assert(edit.game.train==Spec{});
    assert(edit.begin());auto bad=a;bad.spec.cars=100;assert(!edit.preview(bad));
    edit.preview(a);edit.finish(true);assert(edit.game.train==a.spec);
    std::cout<<"Sketch predictions "<<shortNose.spec.noseCm<<" and "<<longNose.spec.noseCm<<" cm\n";
    Studio showroom;
    assert(showroom.begin());
    showroom.select(Series::D51);
    assert(showroom.game.displayMotion().position==170 && showroom.game.run.position==0);
    assert((showroom.game.car(0).origin-showroom.game.camera().eye).norm()<20);
    showroom.finish(true);
    assert(showroom.game.displayMotion().position==0 && showroom.game.run.open);
    std::cout<<"Designs, malformed saves, text and sketch OK\n";
    for(int len:{600,1080,1450}){
        Journey j;j.train.noseCm=len;
        j.tick(.2,{0,0,true});assert(j.run.position==0);
        j.action();
        for(int i=0;i<480;i++)j.tick(1./60,{});
        assert(j.onboard&&j.foot.y<.1);j.action();assert(j.view==View::Driver);
        j.tick(.2,{0,0,true});assert(!j.run.open&&j.run.speed==0);
        for(int i=0;i<600;i++)j.tick(1./60,{0,0,true});
        assert(j.run.speed>7 && j.run.speed<16 && j.run.door==0);
        j.doors();assert(!j.run.open);
        for(int i=0;i<1000;i++)j.tick(1./60,{0,0,false,true});
        assert(j.run.speed==0);
        j.run.automatic=true;
        for(int i=0;i<7200;i++)j.tick(1./60,{});
        std::cout<<"Stopped at "<<j.run.position<<" m, "<<j.run.speed<<" m/s\n";
        assert(j.run.position>endOfLine-2 && j.run.speed==0);
        j.home();assert(!j.onboard&&j.train.noseCm==len);
    }
    Journey walk;walk.foot={walk.train.door(),2.8,platform};walk.yaw=-pi/2;
    for(int i=0;i<60;i++)walk.tick(1./60,{1});
    assert(walk.onboard);
    for(int i=0;i<60;i++)walk.tick(1./60,{-1});
    assert(!walk.onboard);
    for(V start:{V{-9,8.29,platform},V{-17,7.08,platform},V{-93,5.3,platform},V{9,4.2,platform}}){
        Journey board;board.foot=start;board.action();
        for(int i=0;i<2400;i++)board.tick(1./60,{});
        assert(board.onboard && board.foot.y<.1);
    }
    Journey interrupted;interrupted.action();interrupted.tick(.24,{});interrupted.action();
    auto stopped=interrupted.foot;interrupted.tick(.24,{});assert((interrupted.foot-stopped).norm()<.00001);
    interrupted.foot={interrupted.train.door(),1.8,platform};interrupted.doors();
    assert(interrupted.run.open);interrupted.action();
    for(int i=0;i<100;i++)interrupted.tick(1./60,{});
    assert(interrupted.onboard);
    Journey closed;closed.doors();
    for(int i=0;i<80;i++)closed.tick(1./60,{});
    closed.foot={closed.train.door(),2.05,platform};closed.yaw=-pi/2;
    for(int i=0;i<80;i++)closed.tick(1./60,{1});
    assert(!closed.onboard && closed.run.position==0);
    std::cout<<"Interrupted boarding, obstacles, closed door and threshold sensor OK\n";
    Motion m;m.open=false;m.door=0;
    Spec slow;slow.speedKmh=60;
    for(int i=0;i<3600;i++)m.advance(slow,{0,0,true},1./120);
    assert(m.speed>16 && m.speed<17.5);
    auto start=std::chrono::steady_clock::now();
    size_t triangles=0;
    for(auto kind:{Car::Lead,Car::Coach,Car::Tail}){
        auto model=buildCar({},kind);checkMesh(model);triangles+=model.triangles();
    }
    for(int segment=-1;segment<=8;segment++){
        auto model=buildLandscape(segment);checkMesh(model);triangles+=model.triangles();
    }
    auto station=buildStation();checkMesh(station);triangles+=station.triangles();
    auto one=buildLandscape(2),two=buildLandscape(2);
    for(auto& entry:one.meshes) {
        auto& p=entry.second;auto& q=two.meshes.at(entry.first);
        assert(p.indices==q.indices && p.vertices.size()==q.vertices.size());
        assert(!std::memcmp(p.vertices.data(),q.vertices.data(),p.vertices.size()*sizeof(Vertex)));
    }
    auto normal=buildCar({},Car::Lead);
    Spec longer;longer.noseCm=1450;
    auto other=buildCar(longer,Car::Lead);
    assert(normal.meshes[Paint].vertices[400].x!=other.meshes[Paint].vertices[400].x);
    std::cout<<triangles<<" triangles, generation and validation in "<<std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count()<<" ms\n";
}
