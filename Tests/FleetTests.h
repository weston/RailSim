#pragma once
#include <set>
#include "Sound.h"
#include "Engines.h"
#include "CabDetail.h"
#include "Bogie.h"
#include "Saloon.h"
#include "GranClass.h"
#include "Gunma.h"
#include "Hayabusa.h"
#include "Supreme.h"
#include "PS208.h"
#include "J21Roof.h"
#include "Morioka.h"
#include "Tsubame.h"
#include "Company.h"

static void checkOpening(const Spec& s,const Model& shell){
    auto well=wheelWell(s.series);
    assert(well.height>.34 && well.halfWidth>bogiePitch(s)*.5+.43);
    for(const auto& [key,m]:shell.meshes){
        for(size_t i=0;i<m.indices.size();i+=3){
            V p{};
            for(int j=0;j<3;j++){
                const auto& v=m.vertices.at(m.indices[i+j]);
                p=p+V{v.x,v.y,v.z}*(1./3.);
            }
            if(std::abs(p.y)<1.305)continue;
            // The rolled edge belongs on the cut, never across the opening.
            for(double x:{-s.bogieInset(),-s.length()+s.bogieInset()})
                assert(!well.clears(std::abs(p.x-x)+.0001,p.z+.0001));
        }
    }
}

static void checkRunningGear(const Spec& s,Car role,const Model& shell,const Model& trucks){
    if(s.steam() && role==Car::Lead){
        // At the works the cylinders, brake hangers and pilot stay
        // with the wheelsets while the boiler and cab descend.
        assert(shell.meshes.contains(Panel) && !trucks.meshes.contains(Panel));
        int coverBolts=0;
        for(auto& p:trucks.meshes.at(Iron).vertices){
            if(p.x>-1.424 && p.x< -1.383 && std::abs(p.y)>0.91 && std::abs(p.y)<1.45)
                coverBolts++;
            // The two posts behind the pilot steps reach 2.52 m.
            if (p.z > 2.2)
                assert(p.z <= 2.521 && std::abs(p.x+1.261)<.068 &&
                       std::abs(std::abs(p.y)-.636)<.068);
        }
        assert(coverBolts>160);
        if(s.series!=Series::C11){
            const auto layout=steamLayout(s.series);
            const auto& covers=trucks.meshes.at(Iron).vertices;
            for(double x:layout.tenderX(s))for(int k:{-1,1})
                assert(std::any_of(covers.begin(),covers.end(),[&](const Vertex& v){
                    return std::abs(v.x-x)<1.e-5 && std::abs(v.z-layout.tenderRadius)<1.e-5 &&
                           std::abs(v.y-k*1.192)<1.e-5;
                }));
        }
        return;
    }
    if(!s.conventional())checkOpening(s,shell);
    const auto gear=mechanism(s,role);
    assert(gear.size()%2==0 && gear.size()>=4);
    const auto& covers=trucks.meshes.at(Iron).vertices;
    for(size_t i=0;i<gear.size();i++){
        auto& axle=gear[i];
        assert(axle.kind==Part::Axle && axle.radius==.43);
        if(i%2 && (role!=Car::Lead || !s.locomotive() || s.series==Series::M250))
            assert(std::abs(gear[i-1].x-axle.x-bogiePitch(s))<1.e-6);
        // Hub centre is also a cap vertex on the stationary bearing.
        for(int k:{-1,1}){
            auto axis=axle.pose(17.89).origin;
            assert(std::any_of(covers.begin(),covers.end(),[&](const Vertex& v){
                return std::abs(v.x-axis.x)<1.e-5 && std::abs(v.z-axis.z)<1.e-5 &&
                    v.y*k>1.14 && v.y*k<1.22 && std::abs(v.ny)>.99;
            }));
        }
    }
}

static void checkFairingCut(){
    auto s=preset(Series::E3);
    auto profile=wheelWell(s.series);
    double run=s.length(),h=1.1;
    Model m;
    // One long quad spans both trucks, like the lower panels on a coach.
    m.decal(Paint,{0,1.6,0},{-run,1.6,0},{-run,1.6,h},{0,1.6,h},0,0,1,1);
    openWheelWells(m,s);
    checkMesh(m);
    checkOpening(s,m);
    const auto& skin=m.meshes.at(Paint);
    double area=0;
    for(size_t j=0;j<skin.indices.size();j+=3){
        auto at=[&](int k){const auto& v=skin.vertices[skin.indices[j+k]];return V{v.x,v.y,v.z};};
        area+=(at(1)-at(0)).cross(at(2)-at(0)).norm()*.5;
    }
    // Clipping preserves UVs and the exact area outside both trapezoids.
    double cut=profile.height*(2*profile.halfWidth+profile.flare*profile.height);
    assert(std::abs(area-(run*h-2*cut))<.00001);
    for(auto v:skin.vertices){
        assert(std::abs(v.v+v.x/run)<.00001 && std::abs(v.u-v.z/h)<.00001);
        assert(std::abs(v.ny)>.999);
    }
}

static void checkValveGear(const std::vector<Mechanism>& gear,int side){
    auto get=[&](Part kind)->const Mechanism&{
        for(const auto& piece:gear)if(piece.kind==kind && piece.side==side)return piece;
        assert(false && "Missing steam linkage");
        return gear.front();
    };
    const auto& main=get(Part::ConnectingRod);
    const auto& arm=get(Part::ReturnCrank);
    const auto& eccentric=get(Part::EccentricRod);
    const auto& rocker=get(Part::ExpansionLink);
    const auto& rod=get(Part::RadiusRod);
    const auto& valve=get(Part::Valve);
    const auto& unionRod=get(Part::UnionLink);
    const auto& lever=get(Part::CombinationLever);
    const auto& piston=get(Part::Piston);
    const auto& coupling=get(Part::CouplingRod);
    for(auto part:{piston,valve}){
        Model head;
        pistonRings(head,part);
        checkMesh(head);
        const bool main=part.kind==Part::Piston;
        const double y=main?0.:-.107*side;
        for(auto& [_,shell]:head.meshes)for(auto& v:shell.vertices){
            assert(std::hypot(v.y-y,v.z)<(main?piston.bore*.5:.105));
            const double offset=v.x+(main?slideCenter:valveCenter)-chestCenter;
            assert(std::abs(offset)+(main?piston.crank:.112)<.448);
        }
    }
    V bearing=rockerBearing(main.x,main.radius,side);
    double low=0.,high=-100.,back=0.,front=-100.;
    for(int step=-180;step<=180;step++){
        double distance=main.radius*step*pi/180.;
        auto pin=main.pose(distance).origin;
        pin.y=bearing.y;
        auto a=arm.pose(distance),e=eccentric.pose(distance),b=rocker.pose(distance);
        auto c=rod.pose(distance),v=valve.pose(distance);
        auto u=unionRod.pose(distance),l=lever.pose(distance),h=piston.pose(distance);
        assert((a.origin-pin).norm()<1e-8);
        assert((a.point({-main.crank,0,eccentricity})-e.origin).norm()<1e-8);
        assert((e.point({eccentric.length,0,0})-b.origin).norm()<1e-8);
        assert((b.point({rockerPin,0,0})-bearing).norm()<1e-8);
        assert((b.point({diePin,0,0})-c.origin).norm()<1e-8);
        assert((c.point({rod.length,0,0})-l.point({lever.length,0,0})).norm()<1e-8);
        assert((l.point({leverLow,0,0})-v.origin).norm()<1e-8);
        assert((u.point({unionRod.length,0,0})-l.origin).norm()<1e-8);
        assert((crossPin(h.origin,side)-u.origin).norm()<1e-8);
        assert(std::abs(v.origin.z-main.radius-valveHeight)<1e-8);
        assert(std::abs(v.origin.x-valveCenter)<.112);
        // The union link head clears the rear plate at forward dead centre.
        assert(l.origin.x+.048< -2.727 && h.origin.x< -2.94);
        assert(l.origin.z>.31 && l.up.norm()>.99);
        // A common side rod has to meet every driver, including the two
        // inner bearings on the four-axle machines.
        auto bar=coupling.pose(distance);
        int j=0;
        for(const auto& part:gear)if(part.kind==Part::Driver){
            auto p=part.pose(distance).point(side<0?V{0,-1.047,-main.crank}:V{main.crank,1.047,0});
            assert((bar.point({-coupling.length*j/(coupling.bearings-1),0,0})-p).norm()<1e-8);
            ++j;
        }
        assert(j==coupling.bearings);
        back=std::min(back,h.origin.x);
        front=std::max(front,h.origin.x);
        low=std::min(low,v.origin.x);
        high=std::max(high,v.origin.x);
    }
    assert(std::abs(front-back-2*main.crank)<1e-8);
    assert(high-low>.09 && high<valveCenter+.096 && low>valveCenter-.096);
}

static void checkSteamFace(const Spec& s,const Model& body){
    auto& atlas=body.meshes.at(Panel).vertices;
    int points=0,brake=0,reservoir=0,pressure=0;
    V sum{};
    for(auto v:atlas){
        if(v.v*512.<312.){
            bool air=v.u*1024.>328.;
            assert(std::abs(std::hypot(v.u*1024.-(air?364:292),v.v*512.-276)-34.)<.001);
            (air?reservoir:brake)++;
            continue;
        }
        const bool speed=v.y>.8;
        const double u=v.u*1024.-(speed?418:643),w=v.v*512.-410;
        assert(std::abs(std::hypot(u,w)-95.)<.001);
        if(speed){
            points++;
            sum=sum+V{v.x,v.y,v.z};
        }else pressure++;
    }
    bool early=s.bodySeries()==Series::Mogul || s.series==Series::Consolidation;
    assert(points==192 && brake==192 && reservoir==192 && pressure==(early?2:3)*192);
    assert((sum*(1./points)-speedDial(s)-V{.007,0,0}).norm()<.0001);
    assert(dialRange(s)==200);
    assert(body.meshes.contains(Hearth) && body.meshes.contains(Copper));
    assert(controllerCount(s,Car::Lead)==1 && !controllerCount(s,Car::Tail));
    auto handle=masterHandle(s);checkMesh(handle);
    auto valve=[&](double power,double doors){
        Motion run;
        run.acceleration=power;run.door=doors;
        return handleFrame(s,run,false);
    };
    const auto closed=valve(0,0),open=valve(1,0);
    assert((closed.origin-open.origin).norm()<1e-8);
    assert(closed.left.x>-.08 && open.left.x<-.9);
    assert(closed.left.x==valve(-1,0).left.x && closed.left.x==valve(1,1).left.x);
    assert(buildCar(s,Car::Lead,{.movingHandle=true}).triangles()+handle.triangles()==body.triangles());
}

static void checkDriver(const Spec& s,const Mechanism& part,int index,const Model& model){
    const bool box=s.series==Series::C57 || s.bodySeries()==Series::C58 || s.series==Series::C62 || s.bodySeries()==Series::D51;
    assert(part.centre==(box?(index==1?WheelCentre::MainBox:WheelCentre::Box)
                            :(index==1?WheelCentre::MainSpokes:WheelCentre::Spokes)));
    // Cast face, bore and tyre must have consistent winding from either
    // side. A folded quad can leave a bright slash as the wheel turns.
    for(auto& [mat,mesh]:model.meshes){
        for(size_t i=0;i<mesh.indices.size();i+=3){
            auto at=[&](int j){
                const auto& v=mesh.vertices.at(mesh.indices[i+j]);
                return V{v.x,v.y,v.z};
            };
            const auto& p=mesh.vertices[mesh.indices[i]];
            auto n=(at(1)-at(0)).cross(at(2)-at(0));
            assert(n.x*p.nx+n.y*p.ny+n.z*p.nz>1.e-10);
        }
    }
    for(int k:{-1,1}){
        // Crankpin cap at the exact vertex used by the linkage.
        auto& pins=model.meshes.at(Silver).vertices;
        assert(std::any_of(pins.begin(),pins.end(),[&](const Vertex& v){
            V pin=k>0?V{part.crank,1.126,0}:V{0,-1.126,-part.crank};
            return (pin-V{v.x,v.y,v.z}).norm()<1.e-6;
        }));
        // Cross the wheel along the axle. Test daylight through the
        // casting and the solid rib between two neighbouring openings.
        if(!box)continue;
        auto daylight=[&](double a){
            if(k<0)a+=pi/2;
            V p{part.radius*.57*std::cos(a),0,-part.radius*.57*std::sin(a)};
            for(auto& [mat,mesh]:model.meshes)for(size_t i=0;i<mesh.indices.size();i+=3){
                auto at=[&](int j){
                    const auto& v=mesh.vertices.at(mesh.indices[i+j]);
                    return V{v.x,v.y,v.z};
                };
                if(at(0).y*k<=.62)continue;
                bool left=false,right=false;
                for(int j=0;j<3;j++){
                    double dir=(at(j)-p).cross(at((j+1)%3)-p).y;
                    left|=dir< -1.e-8;right|=dir>1.e-8;
                }
                if(!(left && right))return false;
            }
            return true;
        };
        assert(daylight(.91) && daylight(-.91) && !daylight(1.36));
        // Only the main driver's larger weight reaches this part of the hole.
        assert(daylight(2.609)==(index!=1));
    }
}

static void checkGear(Spec s){
    auto gear=mechanism(s,Car::Lead);
    int drivers=0;
    for(auto& part:gear){
        auto model=part.mesh();
        checkMesh(model);
        if(part.kind==Part::Driver)checkDriver(s,part,drivers++,model);
        if(part.kind==Part::Axle && s.steam())assert(part.centre==WheelCentre::Spokes);
        for(int tick=-24;tick<=24;tick++){
            double distance=151.91+tick*.145;
            Frame pose=part.pose(distance);
            assert(std::abs(pose.forward.norm()-1)<1e-8 && std::isfinite(pose.origin.norm()));
            assert(pose.origin.x<0 && pose.origin.x>-s.length());
            if(part.kind==Part::ConnectingRod){
                // Each end must meet its pin through a complete revolution.
                bool crosshead=false,crank=false;
                for(const auto& other:gear){
                    if(other.kind==Part::Piston && other.side==part.side){
                        auto guide=other.pose(distance).origin;
                        crosshead=(pose.point({part.length,0,0})-guide).norm()<1e-8;
                        assert(std::abs(guide.z-part.radius)<1e-8);
                    }
                    if(other.kind==Part::Driver && other.x==part.x){
                        double a=part.side<0?rail::pi/2:0.;
                        double r=part.crank;
                        auto pin=other.pose(distance).point({r*std::cos(a),part.side*1.184,-r*std::sin(a)});
                        crank=(pin-pose.origin).norm()<1e-8;
                    }
                }
                assert(crosshead && crank);
            }
        }
    }
    if(s.steam()){
        const int counts[]={4,3,3,3,3,3,4};
        assert(drivers==counts[int(s.bodySeries())-int(Series::D51)]);
        constexpr int dimensions[][3]={{1400,550,660},{1750,520,660},{1520,450,610},{1750,500,660},
                                        {1520,480,610},{1600,470,610},{1250,508,610}};
        auto sizes=dimensions[int(s.bodySeries())-int(Series::D51)];
        Model cover,cutaway,closed;
        auto layout=steamLayout(s.series);
        steamCylinders(closed,layout,nullptr);
        steamCylinders(cutaway,layout,&cover);
        checkMesh(closed);checkMesh(cutaway);checkMesh(cover);
        assert(cover.triangles()+cutaway.triangles()>closed.triangles());
        int sides=0;
        for(auto& [_,shell]:cover.meshes)for(auto& v:shell.vertices){
            assert(v.x> -2.563 && v.x< -1.535 && std::abs(v.y)>1.17);
            sides|=v.y>0.?1:2;
        }
        assert(sides==3);
        for(auto& p:gear)if(p.kind!=Part::Axle){
            assert(std::abs(2000*p.radius-sizes[0])<1.e-8);
            assert(std::abs(1000*p.bore-sizes[1])<1.e-8);
            assert(std::abs(2000*p.crank-sizes[2])<1.e-8);
        }
        for(int side:{-1,1})checkValveGear(gear,side);
    }else{
        assert(!drivers);
        if(s.locomotive()){
            size_t expected=s.bodySeries()==Series::EH500?8:s.series==Series::M250?4:6;
            assert(gear.size()==expected);
            for(size_t i=0;i<expected;i++){
                assert(gear[i].kind==Part::Axle);
                assert(std::abs(gear[i].x+gear[expected-1-i].x+s.length())<.00001);
            }
        }
    }
}
// Check the winding as well as the normal. A mirrored strip with the old
// winding looks like a hard reflection seam on half of the windscreen.
static void checkCommuterFront(){
    for(auto series:{Series::E233,Series::E235,Series::Chuo})for(bool rear:{false,true}){
        auto spec=preset(series);
        Model model;buildNose(model,spec,rear);
        checkMesh(model);
        assert(model.triangles()<16000);
        auto& glass=model.meshes.at(Glazing);
        int sides=0;
        for(size_t i=0;i<glass.indices.size();i+=3){
            auto point=[&](int k){
                auto v=glass.vertices.at(glass.indices.at(i+k));
                return V{v.x,v.y,v.z};
            };
            auto a=point(0);
            if(std::abs(a.y)>1.39)continue;
            auto normal=(point(1)-a).cross(point(2)-a).unit();
            assert(normal.x>.90 && glass.vertices.at(glass.indices[i]).nx>.90);
            sides|=a.y>0.?1:2;
        }
        assert(sides==3);
        int emitters=series==Series::E233?4:2;
        auto& lamps=model.meshes.at(rear?RedLight:Light);
        int faces=0;
        for(auto& v:lamps.vertices)if(std::abs(v.y)>.84){
            assert(v.nx>.87 && v.z>3.4 && v.z<3.65);
            faces++;
        }
        assert(faces==emitters*24*3);
        auto& steel=model.meshes.at(Iron);
        assert(std::any_of(steel.vertices.begin(),steel.vertices.end(),[](const Vertex& v){return v.x>.44 && v.z<.85;}));
    }
}

static void checkBlades(Spec spec){
    const auto path=windscreen(spec);
    assert((path.rake>0.)==spec.classic());
    if(spec.series==Series::E6 || spec.series==Series::E7 ||
       spec.series==Series::E3 || spec.series==Series::E8)assert(path.pair);
    if(spec.category()==Group::Local){
        auto board=headboard(spec);
        for(auto p:{board.center,board.run})
            assert(p.x>-.35 && p.x<.22 && p.z>1.498 && p.z<spec.roof());
        assert(board.width>.6 && board.runWidth>.28);
        assert(path.pair && path.bottom>2. && path.top<3.31 && path.top>path.bottom+.67);
        assert(path.offset>path.reach && path.offset+path.reach<1.396);
    }else if(spec.locomotive()){
        assert(path.pair && path.offset>path.reach && path.bottom>2.3 && path.top<3.7);
    }else if(spec.conventional()){
        if(path.pair)assert(path.offset>path.reach && path.offset+path.reach<1.4);
        else assert(path.offset==0 && path.reach>.48 && path.reach<1.29);
        assert(path.bottom>1.94 && path.top<spec.roof() && path.top-path.bottom>.39);
    }else{
        assert(path.bottom>.46 && path.top<.93 && path.top>path.bottom+.083);
        assert(path.reach>.28 && path.reach<1.21);
    }
    Model parked;
    buildWiper(parked,spec,-1.);
    assert(path.parkRight==(spec.series==Series::Doctor || spec.bodySeries()==Series::Bullet700 ||
        spec.bodySeries()==Series::MaxE4 || spec.series==Series::Bullet800 || spec.nanatsu() || spec.osaka400()));
    for(int pose=0;pose<=12;pose++){
        Model sweep;
        buildWiper(sweep,spec,pose/6.-1.);
        checkMesh(sweep);
        if(spec.classic()){
            // Recover positions in the flat plane of each old cab pane,
            // just as the rain shader does. The two arms must park low
            // and wipe up through the middle of their respective panes.
            assert(path.pair && path.offset>path.reach);
            double highest=0.;
            for(const auto& v:sweep.meshes.at(Rubber).vertices){
                double x=(std::abs(v.y)-path.offset)/path.reach;
                double y=(-v.x/spec.nose()-std::abs(v.y)*path.rake-path.bottom)/(path.top-path.bottom);
                assert(std::hypot(x,y)<1.064 && std::abs(v.y)<1.22);
                highest=std::max(highest,y);
                if(pose==6)assert(std::abs(x)<.026);
            }
            if(pose==0 || pose==12)assert(highest<.197);
            if(pose==6)assert(highest>.92);
        }
        assert(parked.meshes.size()==sweep.meshes.size());
        for(const auto& [key,mesh]:sweep.meshes){
            // Morph targets share their index and vertex layout on the GPU.
            const auto& rest=parked.meshes.at(key);
            assert(mesh.indices==rest.indices && mesh.vertices.size()==rest.vertices.size());
            for(auto& v:mesh.vertices){
                assert(v.z>1.65 && v.z<4.53 && std::abs(v.y)<1.46);
                if(spec.osaka400()){
                    if(key==Iron && v.z>2.73){
                        if(pose==0)assert(std::abs(v.y)<.22);
                        if(pose==12)assert(std::abs(v.y)>.861);
                    }
                }else if(spec.nanatsu()){
                    if(key==Iron && pose==0 && v.z<2.83)assert(std::abs(v.y)<.38);
                    if(key==Iron && pose==12 && v.z<2.83)assert(std::abs(v.y)>1.086);
                }else{
                    if(path.parkRight && pose==0)assert(v.y>.34 && v.y<.84);
                    if(path.parkRight && pose==12 && key==Iron)assert(v.y<-.31 && v.y>-.84);
                }
                if(spec.locomotive())assert(v.x<.124 && v.x>-spec.nose());
                else if(spec.category()==Group::Local)assert(v.x<.11 && v.x>-.38);
                else if(spec.conventional())assert(v.x<.128 && v.x>-spec.nose());
                else assert(v.x<-.39*spec.nose() && v.x>-.943*spec.nose());
            }
        }
    }
}

static void checkExpress(Spec spec){
    for(bool rear:{false,true}){
        Model m;
        buildNose(m,spec,rear,true);
        checkMesh(m);
        assert(m.meshes.contains(rear?RedLight:Light));
        assert(!m.meshes.contains(rear?Light:RedLight));
        assert(m.triangles()<24500);
        int sides=0;
        const auto& glass=m.meshes.at(Glazing);
        for(size_t i=0;i<glass.indices.size();i+=3){
            auto at=[&](size_t k){
                const auto v=glass.vertices.at(glass.indices.at(i+k));
                return V{v.x,v.y,v.z};
            };
            const auto p=at(0);
            V normal=(at(1)-p).cross(at(2)-p);
            if(spec.series==Series::ShikiShima && p.z>spec.roof()-.127){
                assert(normal.z>0.);
                continue;
            }
            if(std::abs(p.y)>1.647)continue;
            // Both halves must face the same way under two-sided lighting.
            assert(normal.x>0.);
            sides|=p.y>0.?1:2;
        }
        assert(sides==3);
    }
}

// Intersect a horizontal ray through the liner with the actual nose
// triangles. Measure in finished car coordinates like openWheelWells.
static double noseWidthAt(const Spec& s,const Model& skin,double x,double z){
    double width=0;
    for(auto& [surface,part]:skin.meshes){
        if(surface!=Paint && surface!=Body && surface!=Stripe && surface!=Safflower && surface!=Zinc)continue;
        for(size_t i=0;i<part.indices.size();i+=3){
            auto& a=part.vertices[part.indices[i]];
            auto& b=part.vertices[part.indices[i+1]];
            auto& c=part.vertices[part.indices[i+2]];
            const double det=(b.x-a.x)*(c.z-a.z)-(c.x-a.x)*(b.z-a.z);
            if(std::abs(det)<1.e-8)continue;
            double u=((x-a.x)*(c.z-a.z)-(z-a.z)*(c.x-a.x))/det;
            double v=((z-a.z)*(b.x-a.x)-(x-a.x)*(b.z-a.z))/det;
            if(u<-.0001 || v<-.0001 || u+v>1.0001)continue;
            width=std::max(width,a.y+u*(b.y-a.y)+v*(c.y-a.y));
        }
    }
    return width*s.halfWidth()/1.65;
}

static void checkWheelHousing(const Spec& s,const Model& nose){
    Model liner;
    openWheelWells(liner,s,true);
    const auto& shade=liner.meshes.at(Shadow);
    for(size_t i=0;i<shade.vertices.size();i+=4){
        for(size_t j=0;j<4;j++){
            const auto& a=shade.vertices[i+j];
            const auto& b=shade.vertices[i+(j+1)%4];
            if(a.y<=0 || a.x< -s.length()*.5)continue;
            for(double f:{0.,.5}){
                const double x=std::lerp(a.x,b.x,f),y=std::lerp(a.y,b.y,f);
                if(x< -s.nose() || y<=0.)continue;
                assert(noseWidthAt(s,nose,x,std::lerp(a.z,b.z,f))>y+.01);
            }
        }
    }
}

static void checkLampPositions(const Spec& s,const Model& car,Car role,bool oneWay=false){
    const bool rear=role==Car::Tail;
    // The last flat wagon carries two passive discs. The M250 has a
    // second powered cab. Don't light the inboard end of a locomotive.
    if(role==Car::Coach || (oneWay && rear && s.freight() && s.series!=Series::M250)){
        assert(car.lamps.empty());
        return;
    }
    assert(!car.lamps.empty() && car.lamps.size()<=24);
    const auto& mesh=car.meshes.at(rear?RedLight:Light);
    auto vertex=[&](size_t index){
        const auto& v=mesh.vertices[mesh.indices[index]];
        return V{v.x,v.y,v.z};
    };
    for(const auto& lamp:car.lamps){
        assert(lamp.radius>.01 && lamp.radius<.21 && std::abs(lamp.normal.norm()-1.)<1.e-6);
        const auto p=lamp.center;
        assert(std::abs(p.y)<=s.halfWidth()+.05 && p.z>.63 && p.z<4.73);
        // Include flat marker strips as well as domed lenses. The area
        // test finds a point inside the two triangles of a flat strip.
        bool touches=false;
        for(size_t i=0;i<mesh.indices.size() && !touches;i+=3){
            const V a=vertex(i)-p,b=vertex(i+1)-p,c=vertex(i+2)-p;
            const double area=(b-a).cross(c-a).norm();
            if(area>1.e-9 && a.cross(b).norm()+b.cross(c).norm()+c.cross(a).norm()<=area+1.e-6)
                touches=true;
        }
        assert(touches);
        if(s.conventional() && std::abs(lamp.normal.x)>.25)
            assert(rear?lamp.normal.x<0:lamp.normal.x>0);
    }
}

static void checkProjectors(const Mesh& light,bool litRim){
    // Each lens is a fan from the rim to its centre. A reversed normal
    // pushes the centre behind the dark socket on one or both sides.
    // The 500 also lights a surrounding quad per segment at the front.
    const size_t stride=litRim?7:3,fan=20*stride;
    assert(!light.vertices.empty() && light.vertices.size()%fan==0);
    for(size_t base=0;base<light.vertices.size();base+=fan){
        auto point=[&](size_t index){
            auto& v=light.vertices[base+index];
            return V{v.x,v.y,v.z};
        };
        V centre=point(stride-1),rim;
        for(size_t i=stride-1;i<fan;i+=stride){
            assert((point(i)-centre).norm()<.00001);
            rim=rim+point(i-2)*.05;
        }
        const V out=centre-rim;
        assert(out.norm()>.021 && out.norm()<.025);
        assert(.4*out.x+rim.y*out.y+(rim.z-1.38)*out.z>.001);
    }
}

static void checkStreamliner(Spec spec){
    double outerLamp=0.;
    for(bool rear:{false,true}){
        if(rear)spec.noseCm=spec.rearNoseCm();
        Model m;
        buildNose(m,spec,rear,true);
        checkMesh(m);
        checkWheelHousing(spec,m);
        assert(m.triangles()<35000);
        assert(m.meshes.contains(rear?RedLight:Light));
        assert(!m.meshes.contains(rear?Light:RedLight));
        for(auto& [key,mesh]:m.meshes){
            // The silver skirt on the 700s merges under two blue ribbons.
            // Catch a longitudinal fold as the pinstripe begins. Include
            // the diagonals of the quads as well as their outer edges.
            if((spec.bodySeries()==Series::N700S || spec.bodySeries()==Series::Bullet700 || spec.series==Series::Doctor) &&
               (key==Paint || key==Stripe || key==Zinc)){
                for(size_t j=0;j<mesh.indices.size();j++){
                    auto& a=mesh.vertices[mesh.indices[j]];
                    auto& b=mesh.vertices[mesh.indices[j%3==2?j-2:j+1]];
                    double t=-a.x/spec.nose();
                    if(t>=.46 && t<=.60 && std::abs(std::abs(a.x-b.x)/spec.nose()-.01)<.000001)
                        assert(std::abs(a.z-b.z)<.45);
                }
            }
            for(auto& vertex:mesh.vertices){
                assert(std::abs(vertex.y)<1.766);
                assert(vertex.x<=.3 && vertex.x>=-spec.nose()-.031);
                assert(vertex.z>.073 && vertex.z<=spec.roof()+.15);
            }
        }
        auto& light=m.meshes.at(rear?RedLight:Light);
        if(!spec.classic() && spec.series!=Series::Bullet300 && !(spec.series==Series::Bullet800 && rear))
            checkProjectors(light,spec.bodySeries()==Series::Jet500 && !rear);
        if(spec.bodySeries()==Series::N700S){
            assert(m.lamps.size()==size_t(rear?2:4));
            for(auto& lamp:m.lamps){
                double t=-lamp.center.x/spec.nose();
                assert(.14<t && t<.219);
                assert(std::abs(lamp.center.y)>.98 && std::abs(lamp.center.y)<1.43);
                assert(lamp.center.z>1.54 && lamp.center.z<2.04);
            }
        }
        if(spec.bodySeries()==Series::E5){
            // U38 lights four white projectors over the cab and uses
            // the smaller outboard apertures only as red tail markers.
            assert(m.lamps.size()==size_t(rear?2:4));
            for(auto& lamp:m.lamps){
                double t=-lamp.center.x/spec.nose();
                assert(.617<t && t<.688);
                if(rear)assert(std::abs(lamp.center.y)>outerLamp+.06);
                else outerLamp=std::max(outerLamp,std::abs(lamp.center.y));
            }
            double first=spec.nose(),last=0.,high=0.;
            for(auto& p:m.meshes.at(Glazing).vertices){
                first=std::min(first,-double(p.x));
                last=std::max(last,-double(p.x));
                high=std::max(high,double(p.z));
            }
            assert(first<.5*spec.nose() && last>.61*spec.nose());
            assert(high>3.29 && high<spec.roof()-.26);
            for(auto& lens:light.vertices)assert(lens.z>high+.024);
        }
        if(spec.series==Series::Bullet800){
            assert(m.lamps.size()==size_t(rear?2:6));
            for(auto& l:m.lamps){
                auto t=-l.center.x/spec.nose();
                if(rear)assert(t<.075 && std::abs(l.center.z-.776)<.001);
                else assert(t>.217 && t<.446 && l.center.z>1.286);
            }
            if(rear)for(auto v:light.vertices)assert(std::abs(v.z-.776)<.015);
        }
        if(spec.series==Series::E3){
            // On the 2000 subseries the markers are on the inside.
            assert(m.lamps.size()==size_t(rear?2:4));
            for(auto& l:m.lamps){
                double t=-l.center.x/spec.nose();
                assert(t>.284 && t<.37 && std::abs(l.center.y)>.12);
                assert((std::abs(l.center.y)<.302)==rear);
            }
            float red=1.f,gold=0.f;
            for(auto& v:m.meshes.at(Safflower).vertices){
                red=std::min(red,v.u);
                gold=std::max(gold,v.u);
            }
            assert(red==0.f && gold==1.f);
        }
        if(spec.series==Series::E8){
            assert(m.lamps.size()==size_t(rear?6:4));
            for(auto& l:m.lamps){
                double t=-l.center.x/spec.nose();
                if(rear)assert(t>.741 && t<.79 && l.center.z>3.4 && std::abs(l.center.y)<.4);
                else assert(t>.47 && t<.69 && std::abs(l.center.y)>.885 && l.center.z<3.);
            }
        }
        if(spec.series==Series::E7){
            assert(m.lamps.size()==size_t(rear?2:6));
            for(auto& l:m.lamps){
                const auto t=-l.center.x/spec.nose();
                assert(t>.201 && t<.352 && l.center.z>1.49 && l.center.z<2.15);
            }
            // Look head-on at the nose. Blue paint reaches the very
            // front below the line of the two lamp clusters.
            double foremost=-1.;
            for(const auto& v:m.meshes.at(Paint).vertices)if(v.z<1.1)
                foremost=std::max(foremost,double(v.x));
            assert(foremost>-.001);
            for(const auto& v:m.meshes.at(Body).vertices)if(v.x>-.257)assert(v.z<.906);
        }
        if(spec.classic()){
            int lamps[2][2]{};
            const bool snow=spec.series==Series::Bullet200;
            for(const auto& lamp:m.lamps){
                auto p=lamp.center;
                assert(std::abs(p.y)>.976 && std::abs(p.y)<1.124);
                assert(lamp.normal.x>.21 && lamp.normal.y*p.y>0.);
                lamps[p.y>0][p.z>(snow?1.73:1.843)]++;
            }
            for(auto& side:lamps)assert(side[0]==1 && side[1]==1);
            double widest=0.;
            for(const auto& v:m.meshes.at(Glazing).vertices){
                assert(v.z>2.576 && v.z<3.626);
                widest=std::max(widest,std::abs(double(v.y)));
            }
            assert(widest>1.61);
            // The snowplough has a projecting front lip. Both pilots
            // extend below the rail scraper fixing bolts.
            double lead=-100.,lowest=1.;
            for(const auto& v:m.meshes.at(Paint).vertices)if(v.z<.85){
                lead=std::max(lead,v.x/spec.nose());
                lowest=std::min(lowest,double(v.z));
            }
            assert(lowest<.172 && (snow?lead>-.036:lead<-.063));
        }
        if(spec.series==Series::Bullet100){
            // V9 has horizontal lamps on both cheeks. The outside
            // reflectors become the rear markers at the other end.
            assert(m.lamps.size()==size_t(rear?4:8));
            double leading=0.,trailing=0.;
            for(const auto& lamp:m.lamps){
                const auto p=lamp.center;
                assert(std::abs(p.z-1.652)<.012 && std::abs(p.y)>.64);
                assert(lamp.normal.x>.071 && p.y*lamp.normal.y>0.);
                double u=-p.x/spec.nose();
                assert(u>.18 && u<.32);
                if(!leading || u<leading)leading=u;
                trailing=std::max(trailing,u);
            }
            assert(trailing-leading>.095);
            const auto& glass=m.meshes.at(Glazing);
            double high=0.,low=4.,half=0.;
            for(const auto& v:glass.vertices){
                high=std::max(high,double(v.z));low=std::min(low,double(v.z));
                half=std::max(half,std::abs(double(v.y)));
            }
            assert(low>2.641 && high<3.56 && half>1.498);
        }
        if(spec.bodySeries()==Series::MaxE4 || spec.series==Series::E2){
            const bool max=spec.bodySeries()==Series::MaxE4;
            const double middle=max?1.18:1.16,depth=max?.107:.062;
            const auto& stripe=m.meshes.at(Stripe);
            double bottom=4.,top=0.;
            // Both sides have to meet right at the leading edge.
            // A collapsed or inverted seam leaves a notch head-on.
            for(size_t i=0;i<stripe.indices.size();i+=3){
                auto point=[&](size_t j){
                    auto& v=stripe.vertices.at(stripe.indices.at(i+j));
                    return V{v.x,v.y,v.z};
                };
                auto a=point(0),b=point(1),c=point(2);
                if(std::max({a.x,b.x,c.x})<-.0001)continue;
                assert((b-a).cross(c-a).x>0.);
                for(auto p:{a,b,c})if(p.x>-.0001){
                    bottom=std::min(bottom,p.z);
                    top=std::max(top,p.z);
                }
            }
            assert(std::abs(top-bottom-depth)<.0001 && std::abs((top+bottom)*.5-middle)<.0001);
            assert(m.lamps.size()==size_t(rear?2:4));
            for(auto lamp:m.lamps){
                const auto p=lamp.center;
                if(max)assert(std::abs(p.y)>.89 && std::abs(p.y)<1.37 && p.z>2. && p.z<2.39);
                else assert(std::abs(p.y)<.42 && p.z>3.33 && p.z<3.67);
            }
        }
        if(spec.series==Series::Doctor || spec.bodySeries()==Series::Bullet700){
            const auto& glass=m.meshes.at(Glazing);
            double high=0.,low=4.,half=0.;
            for(const auto& v:glass.vertices){
                high=std::max(high,double(v.z));low=std::min(low,double(v.z));
                half=std::max(half,std::abs(double(v.y)));
            }
            assert(half>.94 && high-low<.84 && low>2.5);
            assert(light.vertices.size()==size_t(rear?120:240));
            for(const auto& p:light.vertices){
                const double y=std::abs(p.y);
                if(!rear)outerLamp=std::max(outerLamp,y);
                else assert(y>outerLamp+.03);
            }
        }
        double low=1.,high=-1.;
        for(auto& v:light.vertices){
            low=std::min<double>(low,v.y);high=std::max<double>(high,v.y);
            if(spec.bodySeries()==Series::E5 || spec.series==Series::E2)assert(v.z>3.217);
            if(spec.series==Series::E956)assert(rear?v.z>1.91:v.z<1.422);
        }
        assert(low<-.15 && high>.15);
    }
}

static void checkSlidingDoors(const Spec& s){
    assert(s.commuter());
    for(Car role:{Car::Lead,Car::Coach,Car::Tail}){
        Doors groups;
        auto fixed=buildCar(s,role,{.doors=&groups});
        assert(doorGroups(s,role)==2);
        checkMesh(fixed);
        auto total=fixed.triangles();
        std::array<std::vector<double>,2> centers;
        for(int j=0;j<2;j++){
            checkMesh(groups[j]);
            total+=groups[j].triangles();
            for(const auto& [key,part]:groups[j].meshes){
                for(const auto& p:part.vertices){
                    assert(p.y>s.halfWidth()-.09 && p.y<s.halfWidth()+.06);
                    if(key==Glazing)centers[j].push_back(p.x);
                }
            }
            std::sort(centers[j].begin(),centers[j].end());
        }
        assert(total==buildCar(s,role).triangles());
        assert(!centers[0].empty() && centers[0].size()==centers[1].size());
        int openings=0;
        for(size_t i=0;i<centers[0].size();i++){
            // The aft pane must slide aft, even on the reversed end.
            double delta=centers[1][i]-centers[0][i];
            assert(delta>.62 && delta<.67);
            if(!i || centers[0][i]-centers[0][i-1]>1.)openings++;
        }
        assert(openings==(s.bodySeries()==Series::Ginza || s.osakaLoop()?3:4));
    }
    double last=0.;
    for(int i=0;i<=20;i++){
        auto a=doorPosition(s,i/20.,0),b=doorPosition(s,i/20.,1);
        assert(a.x==-b.x && a.y==b.y && b.x>=last);
        assert(b.x==0. || b.y<-.09);
        last=b.x;
    }
    assert(last>.66 && last<.7);
}

// Check clearances all the way across each opening, including the
// double-decker landings and the luggage racks on 3+2 coaches.
static void checkPassengerDoors(const Spec& s){
    for(auto role:{Car::Lead,Car::Coach,Car::Tail}){
        Doors leaves;
        Seating seats;
        auto fixed=buildCar(s,role,{.seats=&seats,.doors=&leaves});
        const bool deck=s.maxSeries() || (s.splitLevel() && role==Car::Coach);
        const bool express=s.bodySeries()==Series::N700S || s.series==Series::Bullet300 || s.bodySeries()==Series::Bullet700;
        const bool longCab=role!=Car::Coach && s.noseCm==s.maxNose();
        int count=s.conventional() || deck || (express && !longCab)?2:1;
        assert(doorGroups(s,role)==count);
        size_t all=fixed.triangles();
        for(int j=0;j<count;j++){
            const auto& leaf=leaves[j];
            checkMesh(leaf);
            all+=leaf.triangles();
            const double center=entryCenter(s,role,j);
            const double side=(role==Car::Tail)!=(j==1)?1.:-1.;
            double min=0,max=-s.length();
            for(const auto& [key,mesh]:leaf.meshes)for(auto& v:mesh.vertices){
                assert(v.y>=s.halfWidth()-.089 && v.y<=s.halfWidth()+.055);
                min=std::min(min,double(v.x));
                max=std::max(max,double(v.x));
            }
            assert(std::abs((min+max)*.5-center)<.002 && max-min>1.22 && max-min<1.35);
            double prior=-1;
            for(int k=0;k<=40;++k){
                V p=doorPosition(s,k/40.,j,role);
                assert(side*p.x>=prior && p.y>=0. && p.y<.12 && p.z==0.);
                assert(p.x==0. || p.y>.10);
                assert(min+p.x>-s.length() && max+p.x<0.);
                prior=side*p.x;
            }
            assert(prior>max-min);
            if(!deck && !express)continue;
            for(const auto& [key,mesh]:fixed.meshes){
                for(size_t i=0;i<mesh.indices.size();i+=3){
                    V lo{1,2,5},hi{-s.length(),-2,0};
                    for(int k=0;k<3;k++){
                        auto v=mesh.vertices[mesh.indices[i+k]];
                        lo={std::min(lo.x,double(v.x)),std::min(lo.y,double(v.y)),std::min(lo.z,double(v.z))};
                        hi={std::max(hi.x,double(v.x)),std::max(hi.y,double(v.y)),std::max(hi.z,double(v.z))};
                    }
                    assert(hi.x<center-.54 || lo.x>center+.54 || lo.y>1.38 || hi.y< -1.38 ||
                           hi.z<platform+.023 || lo.z>3.08);
                }
            }
        }
        assert(all==buildCar(s,role).triangles());
        if(s.bodySeries()==Series::Bullet700 && role==Car::Coach){
            assert(seats.size()==85);
            const auto row=saloon(s,0.);
            for(int i=0;i<17;i++){
                int left=0,right=0;
                for(auto& seat:seats){
                    auto p=seat.position;
                    if(std::abs(p.x+row.first+i*1.04)>.001)continue;
                    if(p.y<0)left++;else right++;
                }
                assert(left==3 && right==2);
            }
        }
        if(deck && s.series!=Series::Sunrise){
            assert(int(seats.size())==splitRows(s,role==Car::Coach?0.:s.nose())*8);
            for(auto& p:seats)assert(p.position.x< -deckEnd && p.position.x>deckEnd-s.length());
        }
    }
}
static void checkInspectionCars(){
    const auto s=ridePreset(Series::Doctor);
    assert(s.cars==7 && hasTestPanels(s));
    const int panes[]={7,4,7,6,6,6,11};
    const auto shell=buildCar(s,Car::Coach,{.collector=false,.separatePanels=true});
    std::set<TrialPanel> layouts;
    for(int i=1;i<=5;i++){
        const auto type=trialPanel(s,i);
        assert(layouts.insert(type).second);
        const auto panel=trialPanels(s,type);
        const auto car=buildCar(s,Car::Coach,{.collector=false,.carIndex=i});
        assert(shell.triangles()+panel.triangles()==car.triangles());
        int windows=0,dome=0,white=0,sensors=0,arms=0;
        for(const auto& [surface,mesh]:panel.meshes)for(const auto& v:mesh.vertices){
            assert(v.x<0 && v.x>-s.length() && std::abs(v.y)<1.8 && v.z>.27 && v.z<5.);
            if(surface==Glazing && v.u<0)windows++;
            if(surface==Glazing && v.z>s.roof()){
                assert(v.u>=0 && (i==2?v.x>-6:v.x < -19));
                dome++;
            }
            if(surface==Shell && v.z>s.roof())white++;
            if(v.z<.58)sensors++;
            if(surface==Seal && v.z>s.roof()+.77)arms++;
        }
        assert(windows==panes[i]*2*16*4);
        assert(dome==((i==2 || i==4)?4:0));
        assert((white>0)==(i==3) && (sensors>0)==(i==3));
        assert((arms>0)==collectorOn(s,i));
    }
    for(int i:{0,6}){
        Doors doors;
        auto cab=buildCar(s,roleOf(s,i),{.doors=&doors});
        int panesPlusFixedDoor=0;
        for(const auto& v:cab.meshes.at(Glazing).vertices)if(v.u<0.)panesPlusFixedDoor++;
        assert(panesPlusFixedDoor==(panes[i]*2+1)*16*4);
    }
}

static void checkFirstHikari(){
    auto s=ridePreset(Series::Zero);
    constexpr int places[]={75,100,100,110,40,110,64,68,40,100,100,80};
    assert(firstHikari(s) && estimate(s).capacity==987 && bulletSeats(s)==987);
    int entrances=0;
    for(int i=0;i<12;i++){
        const bool first=i==6 || i==7,cafe=i==4 || i==8;
        const Car role=roleOf(s,i);
        assert(first==greenCar(s,i) && cafe==buffetCar(s,i));
        const auto layout=rowPlan(s,i);
        Seating seats;
        Doors doors;
        auto fixed=buildCar(s,role,{.seats=&seats,.separateChairs=true,
             .collector=false,.doors=&doors,.carIndex=i});
        checkMesh(fixed);
        assert(seats.size()==size_t(places[i]) && layout.places()==places[i]);
        assert(layout.rows==places[i]/(first?4:5) && layout.omitted==0);
        int glazed=0;
        for(auto& v:fixed.meshes.at(Glazing).vertices)if(v.u<0.)glazed++;
        const int gates=first?1:2;
        assert(gates==doorGroups(s,role,i));
        assert(glazed==((layout.rows+1)/2*2+(cafe?5:0)+gates)*16*4);
        for(int j=0;j<gates;j++){
            entrances++;
            const double x=entryCenter(s,role,j,i);
            if(cafe)assert(std::abs(x+(j?21.08:11.16))<.001);
            if(first)assert(std::abs(x+1.6)<.001);
            checkMesh(doors[j]);
            for(auto& [id,mesh]:doors[j].meshes)
                for(auto& v:mesh.vertices)assert(std::abs(v.x-x)<.671);
            for(auto seat:seats)assert(std::abs(seat.position.x-x)>1.156);
            const double direction=(role==Car::Tail)!=(j==1)?1.:-1.;
            assert(direction*doorPosition(s,1.,j,role,i).x>1.34);
        }
        if(role==Car::Coach){
            Doors leaves;
            Seating anchors;
            auto chassis=buildCar(s,role,{.seats=&anchors,.separateChairs=true,
                .collector=false,.doors=&leaves,.carIndex=i,.separatePanels=true});
            if(cafe){
                assert(chassis.triangles()==fixed.triangles());
                bool food=false,window=false;
                for(const auto& v:chassis.meshes.at(Carmine).vertices){
                    food|=v.y>.38 && std::abs(v.z-2.362)<.001;
                    window|=v.y<-1.12 && std::abs(v.z-2.211)<.001;
                }
                assert(food && window);
                assert(saloonPanels(s,i,nullptr).meshes.empty());
            }else{
                assert(anchors.empty());
                auto panels=saloonPanels(s,i,&anchors);
                assert(chassis.triangles()+panels.triangles()==fixed.triangles());
            }
            assert(anchors.size()==seats.size());
            for(size_t j=0;j<seats.size();j++)assert((seats[j].position-anchors[j].position).norm()<.0001);
        }
    }
    assert(entrances==22 && !firstHikari(preset(Series::Zero)));
    checkMesh(buffetPointer());
    assert(buffetSpeed(0).up.y>.7 && buffetSpeed(125/3.6).up.z>.999 && buffetSpeed(210/3.6).up.y<-.5);
    assert((buffetSpeed(250/3.6).origin-buffetSpeed(300/3.6).origin).norm()<.0001);
    Model arm;
    auto tail=buildCar(s,Car::Tail,{.pantograph=&arm,.carIndex=11});
    assert(tail.triangles()+arm.triangles()==buildCar(s,Car::Tail,{.carIndex=11}).triangles());
    for(auto& v:arm.meshes.at(Seal).vertices)assert(v.x> -6 && v.x<0);
}

static void checkSeries500(Series id){
    const auto s=ridePreset(id);
    const bool w=id==Series::Nozomi500;
    assert(!preset(id).set500() && s.kodama()!=w && s.nozomi500()==w);
    assert(s.cars==(w?16:8) && s.speedKmh==(w?300:285));
    assert(std::abs(s.trainLength()-(w?403.85:203.85))<1.e-8 && estimate(s).capacity==(w?1324:557));
    constexpr int v9[]={53,100,78,78,74,68,51,55};
    constexpr int w9[]={53,100,90,100,95,100,75,68,64,68,63,100,95,100,90,63};
    auto counts=w?w9:v9;
    double offset=0.;
    for(int i=0;i<s.cars;i++){
        const auto role=roleOf(s,i);
        const auto layout=rowPlan(s,i);
        const auto x=s.length(i);
        const bool coach=role==Car::Coach;
        assert(x==(coach?24.45:26.65) && std::abs(s.carOffset(i)-offset)<1.e-8);
        const bool green=w && i>=7 && i<=9;
        assert(doorGroups(s,role,i)==(coach && !green?2:1));
        assert(collectorOn(s,i)==(w?(i==4 || i==12):(i==1 || i==6)));
        assert(layout.places()==counts[i] && layout.pitch>=(w && i==15?.737:.8));
        assert(layout.paired==(w?green:i>=3 && i<=5));
        assert(layout.green==green);
        if(w && collectorOn(s,i)){
            auto wing=coachArm(s,i);
            checkMesh(wing);
            for(auto v:wing.meshes.at(Seal).vertices)
                if(v.z>5.28)assert(std::abs(v.x+x-3.679)<.107);
            // The telescoping column stays beneath the wing, centred
            // on its contact strips along the length of the car.
            const auto& mast=wing.meshes.at(Zinc);
            assert(!mast.vertices.empty());
            for(auto v:mast.vertices){
                assert(std::abs(v.x+x-3.679)<.254 && std::abs(v.y)<.16);
                assert(v.z>4.39 && v.z<5.19);
            }
        }
        for(int d=-300;d<=1800;d+=11){
            const auto frame=carriage(d,i,s);
            if(i+1<s.cars){
                const auto next=carriage(d,i+1,s);
                const auto gap=(frame.point({-x,0,0})-next.origin).norm();
                assert(gap>.537 && gap<.563);
            }
        }
        auto chair=chair500(style500(s,i));
        checkMesh(chair);
        double radius=0;
        for(auto& [_,mesh]:chair.meshes)for(auto v:mesh.vertices){
            assert(std::abs(v.x)<layout.pitch*.5);
            radius=std::max(radius,double(std::abs(v.y)));
        }
        Seating places;
        Doors leaves;
        const auto shell=buildCar(s,role,{.seats=&places,.separateChairs=true,
            .collector=collectorOn(s,i),.doors=&leaves,.carIndex=i});
        checkMesh(shell);
        assert(int(places.size())==counts[i]);
        for(size_t j=1;j<places.size();++j){
            const auto d=places[j].position-places[j-1].position;
            if(std::abs(d.x)<.01)assert(std::abs(d.y)>2.*radius*s.halfWidth()/1.65);
        }
        for(int j=0;j<doorGroups(s,role,i);j++){
            const double gate=entryCenter(s,role,j,i);
            assert(gate<0 && gate>-x);
            if(!i)assert(std::abs(gate-s.door())<1.e-6);
            for(auto p:places){
                assert(p.position.x<0 && p.position.x>-x && std::abs(p.position.y)<1.34);
                assert(std::abs(gate-p.position.x)>1.145);
            }
            checkMesh(leaves[j]);
            for(auto v:leaves[j].meshes.at(Glazing).vertices)assert(std::abs(v.x-gate)<.674);
        }
        const auto gear=mechanism(s,role);
        assert(gear.size()==4 && std::abs(gear[0].x+gear[3].x+x)<1.e-8);
        if(coach){
            Seating shared;
            checkMesh(saloonPanels(s,i,&shared));
            assert(places.size()==shared.size());
            for(size_t j=0;j<shared.size();j++)assert((shared[j].position-places[j].position).norm()<1.e-8);
        }
        offset+=x+.55;
    }
    assert(std::abs(offset-.55-s.trainLength())<1.e-8);
    if(w){
        assert(!juniorCar(s,7) && !juniorCar(s,15));
        return;
    }
    assert(juniorCar(s,7) && !juniorCar(s,0));
    const auto eye=juniorEye(s);
    const auto rear=driverEye(s,true,true);
    assert(eye.x>-s.length()-rear.x+1. && eye.z<2.49 && eye.y<-.51);
    const auto fixed=buildCar(s,Car::Tail,{.separateChairs=true,.carIndex=7});
    const auto active=buildCar(s,Car::Tail,{.separateChairs=true,.carIndex=7,.animateJunior=true});
    size_t total=active.triangles();
    for(int j=0;j<juniorParts;++j){
        auto moving=juniorPart(j);
        total+=moving.triangles();
        checkMesh(moving);
        for(int kmh=0;kmh<=s.speedKmh;kmh++){
            const auto f=juniorPose(s,j,kmh);
            assert(f.origin.x<eye.x-.612 && f.origin.x>eye.x-1.12);
            assert(std::abs(f.origin.y-eye.y)<.4);
            assert((f.forward.cross(f.left)-f.up).norm()<1.e-8);
            if(j==5){
                const auto zero=juniorPose(s,j,0.);
                assert(std::abs(f.origin.y-zero.origin.y-.025*std::round(kmh/30.)*s.halfWidth()/1.65)<1.e-8);
            }else if(j>=2){
                // Only the wanted facet faces the seat. Check the carry
                // from 9 to 10 and 99 to 100 as well as both speed limits.
                int digit=kmh/(j==2?100:j==3?10:1)%10;
                const double a=pi*digit/5.;
                V normal=f.forward*(-std::cos(a))+f.up*std::sin(a);
                assert(normal.x>.99999);
            }
        }
    }
    assert(total==fixed.triangles());
}

static void checkMiniShinkansen(){
    const auto tray=platformStep();
    checkMesh(tray);
    constexpr int l63[]={23,67,60,68,64,60,52};
    constexpr int l3[]={20,67,60,68,64,64,56};
    constexpr int z8[]={22,32,58,58,66,58,30};
    constexpr int g7[]={26,36,66,62,62,58,42};
    for(auto id:{Series::E3,Series::E6,Series::E8,Series::Tsubasa400}){
        assert(!preset(id).mini());
        const auto s=ridePreset(id);
        const int capacity=s.l3()?399:id==Series::E3?394:id==Series::E6?324:352;
        const auto counts=s.l3()?l3:id==Series::E3?l63:id==Series::E6?z8:g7;
        if(s.l3())assert(std::abs(s.trainLength()-148.65)<1.e-6 && s.speedKmh==240);
        assert(s.mini() && bulletSeats(s)==capacity && estimate(s).capacity==capacity);
        for(int i=0;i<7;i++){
            const auto plan=rowPlan(s,i);
            const auto role=roleOf(s,i);
            assert(plan.mini && plan.green==!i && plan.places()==counts[i]);
            assert(plan.pitch>=.806 && plan.start>0 && plan.back()<s.length(i));
            const auto chair=s.l3()?tsubasaChair(i):miniChair(id,plan.green);
            checkMesh(chair);
            for(auto& [_,surface]:chair.meshes)for(auto v:surface.vertices){
                // The seat back, folded tray and footrest are all clear
                // of the next row and fit two abreast beside the aisle.
                assert(std::abs(v.y)<(s.l3() && !i?.333:.292) && std::abs(v.x)<plan.pitch*.5);
            }
            Seating seats;
            Doors doors;
            Model arm;
            const bool power=i==1 || i==(s.l3() || id==Series::E3?3:5);
            assert(collectorOn(s,i)==power && doorGroups(s,role,i)==1);
            const auto fixed=buildCar(s,role,{.seats=&seats,.separateChairs=true,.collector=power,
                .doors=&doors,.pantograph=&arm,.carIndex=i});
            checkMesh(fixed);
            checkMesh(doors[0]);
            int panes=0;
            for(auto v:fixed.meshes.at(Glazing).vertices)if(v.u<0.)panes++;
            assert(panes==(2*plan.rows+1)*16*4);
            const int spaces=id==Series::E8 && i==1?2:0;
            assert(int(seats.size())+spaces==counts[i]);
            assert(!doors[1].triangles());
            const double gate=entryCenter(s,role,0,i);
            if(!i)assert(std::abs(gate-s.door())<1.e-6);
            const auto retracted=stepPosition(s,i,0);
            const auto out=stepPosition(s,i,1);
            assert(retracted.x==gate && std::abs(retracted.y-s.halfWidth())<.02);
            assert(out.y>1.74 && out.y<1.75);
            for(auto& [_,batch]:tray.meshes)for(auto v:batch.vertices){
                assert(v.x+gate<0 && v.x+gate>-s.length());
                assert(v.y+retracted.y<s.halfWidth()+.026);
                assert(v.y+out.y<1.76 && v.z>1.15 && v.z<1.254);
            }
            double y=retracted.y;
            for(int frame=0;frame<=100;frame++){
                const auto foot=stepPosition(s,i,frame*.01);
                const auto panel=doorPosition(s,frame*.01,0,role,i);
                assert(foot.x==gate && foot.y>=y && foot.y<=out.y);
                assert(panel.x==0 || foot.y==out.y);
                y=foot.y;
            }
            for(auto& [_,mesh]:doors[0].meshes)for(auto v:mesh.vertices)assert(std::abs(v.x-gate)<.681);
            for(auto seat:seats){
                assert(std::abs(seat.position.x-gate)>1.06 && std::abs(seat.position.y)<1.19);
                assert(std::cos(seat.facing)>.999);
            }
            if(role==Car::Coach){
                Seating anchors;
                const auto panels=saloonPanels(s,i,&anchors);
                assert(seats.size()==anchors.size());
                for(size_t j=0;j<seats.size();j++)assert((seats[j].position-anchors[j].position).norm()<1e-6);
                const auto common=buildCar(s,role,{.collector=power,.doors=&doors,.pantograph=&arm,
                                                   .carIndex=i,.separatePanels=true});
                assert(common.triangles()+panels.triangles()==fixed.triangles());
                assert(saloonDoor(s,i,0).triangles()==doors[0].triangles());
                if(power){
                    auto second=coachArm(s,i);
                    checkMesh(second);
                    assert(arm.triangles()==second.triangles());
                    for(auto v:arm.meshes.at(Seal).vertices)if(v.z>5.28){
                        if(s.l3())assert(std::abs(v.x+s.length(i)-4.11)<.39);
                        else assert(i==1?v.x<-18.:v.x>-5.);
                    }
                }
            }
        }
    }
}

static void checkTsubame(){
    auto s=ridePreset(Series::Bullet800);
    constexpr int places[]={46,80,72,72,66,56};
    constexpr Surface cloth[]={MossFabric,VioletFabric,RedFabric,MossFabric,RedFabric,VioletFabric};
    assert(s.tsubame() && s.noseCm==950 && bulletSeats(s)==392 && estimate(s).capacity==392);
    assert(!preset(s.series).tsubame());
    int entrances=0;
    for(int i=0;i<s.cars;++i){
        auto role=roleOf(s,i);
        const auto layout=rowPlan(s,i);
        Seating seats;
        Doors leaves;
        Model arm;
        const auto shell=buildCar(s,role,{.seats=&seats,.separateChairs=true,.collector=collectorOn(s,i),
            .doors=&leaves,.pantograph=&arm,.carIndex=i});
        checkMesh(shell);
        assert(layout.swivel && int(seats.size())==places[i] && layout.places()==places[i]);
        assert(aftOnly(s,i)==(i==0 || i==5));
        assert(doorGroups(s,role,i)==(role==Car::Coach?2:1));
        int glazed=0;
        for(auto v:shell.meshes.at(Glazing).vertices)if(v.u<0.)glazed++;
        assert(glazed==(2*layout.rows+doorGroups(s,role,i))*16*4);
        for(int j=0;j<doorGroups(s,role,i);j++){
            checkMesh(leaves[j]);
            const double x=entryCenter(s,role,j,i);
            if(!i)assert(std::abs(x-s.door())<1e-6);
            for(auto& pair:leaves[j].meshes)for(auto v:pair.second.vertices)assert(std::abs(v.x-x)<.681);
            for(auto seat:seats){
                assert(std::abs(seat.position.x-x)>1.15 && std::cos(seat.facing)>.999);
                assert(std::abs(std::abs(std::abs(seat.position.y)-pairPivot)-placeOffset)<.001);
            }
            entrances++;
        }
        assert(collectorOn(s,i)==(i==1 || i==4));
        if(collectorOn(s,i)){
            checkMesh(arm);
            for(auto v:arm.meshes.at(Seal).vertices)if(v.z>5.28)assert(i==1?v.x<-20.:v.x>-5.);
        }
        auto seat=tsubameSeat(i,layout.pitch);
        checkMesh(seat);
        assert(seat.meshes.contains(cloth[i]));
        // Swept volume of a rotating pair against the walls and the
        // entire stationary row. This covers all intermediate angles.
        double radius=0.,depth=0.;
        for(auto& item:seat.meshes)for(auto v:item.second.vertices){
            radius=std::max(radius,std::hypot(v.x,placeOffset+std::abs(v.y)));
            depth=std::max(depth,std::abs(double(v.x)));
        }
        assert(radius+depth<layout.pitch && radius+pairPivot<1.52);
        assert(radius<layout.pitch*.5+.196-.042);
    }
    assert(entrances==10);
    for(int i=0;i<=64;++i){
        const auto even=turntable(0,i/64.),odd=turntable(1,i/64.);
        assert(i<32?odd.forward.x==1.:even.forward.x==-1.);
        for(auto f:{even,odd})assert((f.forward.cross(f.left)-f.up).norm()<1.e-8);
    }
    assert(turntable(0,NAN).forward.x==1.);
}

static void checkKamome(){
    const auto s=ridePreset(Series::Kamome);
    constexpr int places[]={40,76,42,86,86,61};
    constexpr Surface weave[]={CharcoalWeave,RiverWeave,IvoryWeave,GoldWeave,GoldWeave,GoldWeave};
    assert(s.kamome() && s.speedKmh==260 && s.noseCm==768);
    assert(!preset(s.series).kamome() && s.bodySeries()==Series::N700S);
    assert(std::abs(s.trainLength()-154.7)<1e-8 && bulletSeats(s)==391);
    for(int i=0;i<6;i++){
        Seating seats;
        Doors doors;
        const auto role=i==0?Car::Lead:i==5?Car::Tail:Car::Coach;
        auto body=buildCar(s,role,{.seats=&seats,.separateChairs=true,.doors=&doors,.carIndex=i});
        checkMesh(body);
        const auto layout=rowPlan(s,i);
        assert(collectorOn(s,i)==(i==1 || i==4));
        assert(layout.paired==(i<3) && layout.places()==places[i]);
        assert(int(seats.size())==places[i] && doorGroups(s,role,i)==2);
        assert(layout.back()<s.length(i)-aftLanding(s,i));
        assert(layout.start>(role==Car::Coach?0.:s.nose())+2.23+gateOffset(s,i));
        auto seat=kamomeSeat(i);
        checkMesh(seat);
        assert(seat.meshes.contains(weave[i]));
        for(int j=0;j<2;j++){
            const double x=entryCenter(s,role,j,i);
            for(auto& place:seats)assert(std::abs(place.position.x-x)>1.19 && std::abs(place.facing)<.0001);
            checkMesh(doors[j]);
            if(role==Car::Coach)assert(doors[j].triangles()==saloonDoor(s,i,j).triangles());
        }
        if(i==2){
            for(int j=40;j<42;j++)assert(seats[j].position.y<-1.2);
            assert(placesKamome(i,10,12)==1);
        }
    }
}
static void checkRailStar(){
    const auto s=ridePreset(Series::RailStar);
    assert(s.railStar() && !preset(s.series).railStar() && s.bodySeries()==Series::Bullet700);
    assert(s.tareTonnes()==349. && s.installedKW()==24*275. && s.speedKmh==285);
    assert(estimate(s).capacity==571 && std::abs(s.trainLength()-204.7)<.0001);
    constexpr int counts[]={65,100,80,80,72,72,50,52};
    for(int i=0;i<8;i++){
        const auto plan=rowPlan(s,i);
        assert(plan.paired==(i>=3) && plan.places()==counts[i]);
        assert(!plan.green && collectorOn(s,i)==(i==1 || i==6));
        Seating seats;
        Doors doors;
        auto body=buildCar(s,roleOf(s,i),{.seats=&seats,.separateChairs=true,.doors=&doors,.carIndex=i});
        checkMesh(body);
        checkMesh(doors[0]);
        checkMesh(doors[1]);
        assert(int(seats.size())==counts[i]);
        int opposing=0;
        for(const auto& a:seats){
            if(std::cos(a.facing)<0)opposing++;
            for(int j=0;j<2;j++)
                assert(std::abs(a.position.x-entryCenter(s,roleOf(s,i),j,i))>1.12);
        }
        assert(opposing==(i==7?8:0));
    }
    for(bool paired:{false,true}){
        auto sections=railStarChair(paired);
        for(auto& section:sections)checkMesh(section);
        checkMesh(fixedRailStarChair(paired));
    }
}
static void checkK47(){
    const auto s=ridePreset(Series::Bullet200);
    assert(s.k47() && !preset(s.series).k47() && s.installedKW()==9200);
    assert(s.halfWidth()==1.69 && s.roof()==4. && std::abs(s.trainLength()-250.3)<1e-8);
    assert(estimate(s).capacity==700);
    constexpr int places[]={50,80,70,80,95,80,58,80,52,55};
    for(int i=0;i<10;i++){
        auto role=roleOf(s,i);
        auto p=rowPlan(s,i);
        assert(p.green==(i==8) && p.places()==places[i]);
        assert(doorGroups(s,role,i)==(i==8?1:2));
        assert(collectorOn(s,i)==(i==1 || i==3 || i==7 || i==9));
        for(const auto& part:mechanism(s,role,i))if(part.kind==Part::Axle)assert(part.radius==.455);
        Doors doors;
        Seating seats;
        auto car=buildCar(s,role,{.seats=&seats,.separateChairs=true,.doors=&doors,.carIndex=i});
        checkMesh(car);
        assert(seats.size()==size_t(places[i]));
        for(int j=0;j<doorGroups(s,role,i);j++){
            checkMesh(doors[j]);
            for(const auto& seat:seats)assert(std::abs(seat.position.x-entryCenter(s,role,j,i))>1.208);
        }
    }
    for(int i=0;i<3;i++){
        const bool green=i==0;
        const auto pieces=seat200(green,i==1);
        checkMesh(fixed200Seat(green,i==1));
        for(const auto& m:pieces)checkMesh(m);
        for(double t:{0.,.5,1.}){
            auto poses=comfortFrames(green,t);
            for(size_t j=0;j<3;j++)for(const auto& [key,mesh]:pieces[j].meshes)
                for(auto v:mesh.vertices){
                    auto p=poses[j].point({v.x,v.y,v.z});
                    assert(std::abs(p.x)<(green?.565:.488) && std::abs(p.y)<(green?.316:.255));
                }
        }
    }
}

static void checkSupreme(Series series){
    const auto s=ridePreset(series);
    constexpr int places[]={65,100,85,100,90,100,75,68,64,68,63,100,90,100,80,75};
    assert(s.tokaidoSeats() && !preset(series).tokaidoSeats());
    if(series==Series::Bullet700){
        assert(s.c37() && !s.supreme() && s.noseCm==920 && s.halfWidth()==1.69);
        checkMesh(booth700());
    }else if(series==Series::Bullet300){
        assert(s.j21() && s.noseCm==666 && s.halfWidth()==1.69);
        assert(s.installedKW()==12000. && s.tareTonnes()==637.);
        checkMesh(kiosk300());
        checkMesh(j21roof::lip(s));
        checkMesh(j21roof::well(s));
        auto pieces=j21roof::links();
        for(const auto& mesh:pieces)checkMesh(mesh);
        double last=4.18;
        for(int k=0;k<=60;k++){
            auto f=j21roof::pose(s,k/60.);
            const V head=f.back().point({});
            for(int j:{0,2}){
                assert((f[j].point({1.857,0,0})-f[j+1].point({})).norm()<1e-8);
                assert((f[j+1].point({1.449,0,0})-head).norm()<1e-8);
            }
            assert(head.z>last && head.z<=5.17201 && std::abs(head.x+j21roof::position)<1e-8);
            last=head.z;
        }
        assert(last>5.17199);
    }else assert(s.supreme() && s.noseCm==768);
    assert(std::abs(s.trainLength()-(s.j21()?402.1:404.7))<1.e-8 && estimate(s).capacity==1323);
    int windows=0,first=0;
    for(int i=0;i<s.cars;i++){
        const auto role=roleOf(s,i);
        const auto p=rowPlan(s,i);
        assert(p.green==(i>=7 && i<=9));
        Seating seats;
        Doors doors;
        auto body=buildCar(s,role,{.seats=&seats,.separateChairs=true,.doors=&doors,.carIndex=i});
        checkMesh(body);
        assert(seats.size()==size_t(places[i]) && p.places()==places[i]);
        if(p.green)first+=p.places();
        int panes=0;
        for(auto v:body.meshes.at(Glazing).vertices)if(v.u<0.)panes++;
        assert(doorGroups(s,role,i)==2 && panes==(2*p.rows+2)*16*4);
        windows+=2*p.rows;
        for(int j=0;j<2;j++){
            checkMesh(doors[j]);
            const double x=entryCenter(s,role,j,i);
            for(const auto& seat:seats){
                assert(std::abs(seat.position.x-x)>1.19);
                assert(std::abs(seat.facing)<.0001);
            }
        }
    }
    assert(first==200 && windows==550);
    for(bool green:{true,false}){
        const auto chair=s.j21()?seat300(green):s.c37()?seat700(green):comfortSeat(green);
        for(auto& piece:chair)checkMesh(piece);
        checkMesh(s.j21()?fixed300Seat(green):fixedComfortSeat(green,s.c37()));
        double last=0.;
        for(int i=0;i<=12;i++){
            auto f=comfortFrames(green,i/12.);
            assert(f[0].forward.x==1 && f[2].forward.z>=last);
            assert(f[1].forward.z<=f[2].forward.z);
            last=f[2].forward.z;
            for(int j=0;j<3;j++)for(auto& [key,mesh]:chair[j].meshes)
                for(auto& v:mesh.vertices){
                    auto a=f[j].point({v.x,v.y,v.z});
                    assert(std::abs(a.x)<(green?.544:.475) && std::abs(a.y)<(green?.319:.2551));
                }
        }
        assert(last>(green?.26:.19));
    }
}
static void checkHayabusa(Series id){
    const auto s=ridePreset(id);
    constexpr int places[]={29,98,85,98,59,98,85,98,55,18};
    assert(s.hayabusa() && !preset(id).hayabusa());
    assert(material(Stripe,s).rgb==(id==Series::H5?0x993cc3:0xd61067));
    assert(s.cars==10 && bulletSeats(s)==723 && estimate(s).capacity==723);
    assert(std::abs(s.trainLength()-253.)<1e-8);
    int entrances=0;
    for(int i=0;i<s.cars;i++){
        const auto role=roleOf(s,i);
        const auto layout=rowPlan(s,i);
        if(i>0)assert(std::abs(s.carOffset(i)-s.carOffset(i-1)-s.length(i-1)-.55)<1e-8);
        Seating seats;
        Doors doors;
        auto car=buildCar(s,role,{.seats=&seats,.separateChairs=true,.doors=&doors,.carIndex=i});
        checkMesh(car);
        const Surface runner=i==9?StraitCarpet:i==8?DriftIceCarpet:SnowflakeCarpet;
        assert(car.meshes.contains(runner)==(id==Series::H5));
        assert(seats.size()==size_t(places[i]) && layout.places()==places[i]);
        assert(layout.suite==(i==9) && layout.green==(i==8));
        int glazed=0;
        for(auto v:car.meshes.at(Glazing).vertices)if(v.u<0.)glazed++;
        assert(glazed==(2*layout.rows+doorGroups(s,role,i))*16*4);
        for(int j=0;j<doorGroups(s,role,i);j++){
            checkMesh(doors[j]);
            const double x=entryCenter(s,role,j,i);
            for(auto& seat:seats)assert(std::abs(seat.position.x-x)>1.153);
            entrances++;
        }
    }
    assert(entrances==18);
    for(auto& part:buildRecliner(true))checkMesh(part);
    for(bool green:{true,false})checkMesh(hayabusaSeat(green));
}

static void checkKagayaki(){
    const auto s=ridePreset(Series::E7);
    constexpr int places[]={50,100,85,100,85,90,58,100,85,100,63,18};
    assert(kagayakiSet(s) && s.cars==12 && bulletSeats(s)==934 && estimate(s).capacity==934);
    int entrances=0;
    for(int i=0;i<s.cars;++i){
        const auto role=roleOf(s,i);
        const auto layout=rowPlan(s,i);
        Seating seats;
        Doors leaves;
        auto car=buildCar(s,role,{.seats=&seats,.separateChairs=true,.doors=&leaves,.carIndex=i});
        checkMesh(car);
        assert(seats.size()==size_t(places[i]) && layout.places()==places[i]);
        assert(layout.suite==(i==11) && layout.green==(i==10));
        assert(collectorOn(s,i)==(i==2 || i==6));
        int glazed=0;
        for(auto v:car.meshes.at(Glazing).vertices)if(v.u<0.)glazed++;
        assert(glazed==(2*layout.rows+doorGroups(s,role,i))*16*4);
        for(int j=0;j<doorGroups(s,role,i);j++){
            checkMesh(leaves[j]);
            const double x=entryCenter(s,role,j,i);
            for(auto& seat:seats)assert(std::abs(seat.position.x-x)>1.153);
            entrances++;
        }
        if(layout.suite)for(int a=0;a<18;a++){
            auto p=seats[a].position;
            assert(std::abs(p.x+s.length()-layout.start-(a/3+.5)*1.3)<1e-6);
            assert(std::abs(p.y+.361)>.728 && std::cos(seats[a].facing)<-.999);
        }
    }
    assert(entrances==23 && !kagayakiSet(preset(Series::E7)));
    const auto parts=buildRecliner();
    for(auto& part:parts)checkMesh(part);
    double last=-2;
    for(int j=-1;j<=21;++j){
        const auto frame=reclinerFrames(j*.05);
        assert(frame[2].forward.z>=last && frame[0].origin.norm()==0.);
        last=frame[2].forward.z;
        for(int i=0;i<4;++i){
            auto f=frame[i];
            assert((f.forward.cross(f.left)-f.up).norm()<1e-9);
            for(auto& pair:parts[i].meshes)for(auto& v:pair.second.vertices){
                auto p=f.point({v.x,v.y,v.z});
                assert(p.x>-.641 && p.x<.657 && std::abs(p.y)<.379 && p.z>-.524);
                if(i==2)assert(p.x>-.582);
            }
        }
    }
    assert(std::abs(last-std::sqrt(.5))<1e-7);
    assert(reclinerFrames(NAN)[2].forward.z==reclinerFrames(0.)[2].forward.z);
}

static void checkYamabiko(){
    auto s=ridePreset(Series::E2);
    constexpr int places[]={54,100,85,100,75,100,85,100,51,64};
    constexpr int panes[]={6,10,9,10,8,10,9,10,13,7};
    assert(s.cars==10 && bulletSeats(s)==814 && estimate(s).capacity==814);
    int entrances=0;
    for(int i=0;i<s.cars;i++){
        const Car role=roleOf(s,i);
        const bool green=i==8;
        const auto layout=rowPlan(s,i);
        Seating seats;
        Doors leaves;
        auto fixed=buildCar(s,role,{.seats=&seats,.separateChairs=true,.collector=false,.doors=&leaves,.carIndex=i});
        assert(seats.size()==size_t(places[i]) && layout.places()==places[i]);
        checkMesh(fixed);
        assert(doorGroups(s,role,i)==(green?1:2));
        assert(collectorOn(s,i)==(i==3 || i==5));
        int glazed=0;
        for(auto& v:fixed.meshes.at(Glazing).vertices)if(v.u<0.)glazed++;
        assert(glazed==(2*panes[i]+doorGroups(s,role,i))*16*4);
        for(int j=0;j<doorGroups(s,role,i);j++){
            entrances++;
            checkMesh(leaves[j]);
            const double x=entryCenter(s,role,j,i);
            for(auto& [material,part]:leaves[j].meshes)
                for(auto& p:part.vertices)assert(std::abs(p.x-x)<.681);
            auto direction=(role==Car::Tail)!=(green || j==1)?1.:-1.;
            assert(doorPosition(s,1.,j,role,i).x*direction>1.32);
            for(auto& seat:seats)assert(std::abs(seat.position.x-x)>1.15);
        }
        if(role==Car::Coach){
            Doors doors;
            auto chassis=buildCar(s,role,{.collector=false,.doors=&doors,.carIndex=i,.separatePanels=true});
            Seating anchors;
            auto panel=saloonPanels(s,i,&anchors);
            assert(anchors.size()==seats.size());
            assert(chassis.triangles()+panel.triangles()==fixed.triangles());
            for(size_t j=0;j<anchors.size();j++){
                auto p=anchors[j].position;
                assert((p-seats[j].position).norm()<.0001);
                assert(std::abs(p.y-(green?0.:.255))>.53);
            }
            for(int j=0;j<doorGroups(s,role,i);j++)assert(doors[j].triangles()==leaves[j].triangles());
        }
    }
    assert(entrances==19);
    assert(!yamabiko(preset(Series::E2)));
}

static void checkGrandHikari(){
    auto s=ridePreset(Series::Bullet100);
    constexpr int counts[]={65,100,90,100,80,100,80,0,80,72,73,100,90,100,90,65};
    assert(grandHikariSet(s) && !grandHikariSet(preset(s.series)));
    int tickets=0,entries=0,green=0;
    for(int i=0;i<s.cars;i++){
        const bool deck=i>=6 && i<=9;
        Car role=roleOf(s,i);
        assert(hasDecks(s,role,i)==deck);
        assert(collectorOn(s,i)==(i==3 || i==5 || i==11 || i==13));
        Doors leaves;
        Seating seats;
        Model car=buildCar(s,role,{.seats=&seats,.separateChairs=true,.collector=collectorOn(s,i),.doors=&leaves,.carIndex=i});
        checkMesh(car);
        assert(int(seats.size())==counts[i]);
        tickets+=int(seats.size());
        for(const auto& seat:seats)if(deck){
            if(seat.position.z>2.)green++;
            assert(seat.position.x<-deckEnd && seat.position.x>deckEnd-s.length());
            assert(std::abs(seat.position.y)>.61);
        }
        int n=doorGroups(s,role,i);
        assert(n==(deck?1:2));
        entries+=n;
        for(int j=0;j<n;j++){
            const auto x=entryCenter(s,role,j,i);
            if(deck)assert(x==-s.length()+1.15 && doorPosition(s,1.,j,role,i).x>1.32);
            checkMesh(leaves[j]);
            for(const auto& [surface,mesh]:leaves[j].meshes)
                for(const auto& v:mesh.vertices)assert(std::abs(v.x-x)<.692);
        }
        if(!deck || role!=Car::Coach)continue;
        int upper=0,lower=0;
        for(auto v:car.meshes.at(Glazing).vertices){
            if(v.z>2.9 && v.x<-deckEnd && v.x>deckEnd-s.length())upper++;
            if(v.z<1.95)lower++;
        }
        if(i==7){
            assert(upper==2*8*64 && !lower);
            assert(car.meshes.at(Carmine).vertices.size()>800);
        }else{
            assert(upper==2*7*64 && lower==2*hikariRows(i)*64);
            assert(!car.meshes.at(Blue).vertices.empty());
        }
    }
    assert(tickets==1285 && green==116 && entries==28);
    assert(estimate(s).capacity==tickets && bulletSeats(s)==tickets);
}

static void checkChuo(){
    const auto s=ridePreset(Series::Chuo);
    assert(chuo(s) && !chuo(preset(s.series)) && estimate(s).capacity==1739);
    constexpr int seated[]={39,54,54,86,94,48,54,54,54,54,54,39};
    int places=0,entries=0;
    for(int i=0;i<s.cars;++i){
        const auto role=roleOf(s,i);
        bool split=i==3 || i==4,collector=collectorOn(s,i);
        assert(collector==(i==1 || i==6 || i==9));
        assert(hasDecks(s,role,i)==split && pairedDoors(s,i));
        Model arm,trucks;
        Seating seats;
        Doors groups;
        auto coach=buildCar(s,role,{.seats=&seats,.trucks=&trucks,.collector=collector,.doors=&groups,
                                    .pantograph=&arm,.carIndex=i});
        checkMesh(coach);
        checkRunningGear(s,role,coach,trucks);
        assert(int(seats.size())==seated[i]);
        places+=int(seats.size());
        int upper=0,lower=0;
        for(auto& seat:seats){
            const auto p=seat.position;
            assert(p.x<0 && p.x>-s.length() && std::abs(p.y)<s.halfWidth());
            if(p.z>2.)upper++;
            if(p.z<1.4)lower++;
        }
        assert(upper==(split?40:0) && lower==(split?38:0));
        if(collector){
            bool folded=false;
            for(const auto& v:arm.meshes.at(Seal).vertices)
                if(v.x>-7. && v.z>3.9)folded=true;
            assert(folded==(i==1));
        }else assert(arm.meshes.empty());
        for(int j=0;j<(split?2:4);j++){
            double x=entryCenter(s,role,j,i);
            for(auto& seat:seats)assert(std::abs(x-seat.position.x)>.74);
            for(int group=0;group<2;group++){
                checkMesh(groups[group]);
                const auto shift=doorPosition(s,1.,group,role,i);
                bool filled=false;
                for(const auto& v:groups[group].meshes.at(Glazing).vertices){
                    if(std::abs(v.x-x)>.66)continue;
                    filled=true;
                    assert(std::abs(v.x+shift.x-x)>.65);
                }
                assert(filled);
            }
            ++entries;
        }
    }
    assert(places==684 && entries==44);
    // One pair turns while the next rests. Check the swept length against
    // the adjacent backs, stair handrails and luggage unit. The slight
    // slide towards the aisle keeps the upholstery off the curved glass.
    const auto chair=rapidSeat();
    checkMesh(chair);
    const double width=s.halfWidth()/1.65;
    double depth=0.,sweep=0.;
    for(auto& [_,mesh]:chair.meshes)for(const auto& v:mesh.vertices){
        depth=std::max(depth,std::abs(double(v.x)));
        for(int k:{-1,1})for(int i=0;i<=48;i++){
            const auto f=turntable(0,i/96.);
            auto p=f.point({v.x,(v.y+k*.269)*width,v.z});
            const double center=rapidPivot*width-.098*std::abs(f.forward.y);
            double t=std::max(0.,(greenUpper+.483+v.z-3.08)/1.01);
            assert(center+std::abs(p.y)<width*(1.65-t*(.417+.102*t*t)-.01));
            sweep=std::max(sweep,std::abs(p.x));
        }
    }
    assert(sweep+depth<rapidPitch && sweep<.595);
}

static void checkShonan(){
    const auto s=ridePreset(Series::E233);
    assert(shonan(s) && !shonan(preset(s.series)) && estimate(s).capacity==1412);
    constexpr int seated[]={40,60,54,90,90,54,54,54,60,40};
    int places=0,entries=0;
    for(int i=0;i<s.cars;++i){
        Car role=roleOf(s,i);
        bool split=i==3 || i==4,collector=collectorOn(s,i);
        assert(collector==(i==2 || i==6 || i==8));
        assert(hasDecks(s,role,i)==split && pairedDoors(s,i)!=split);
        Model arm,trucks;
        Seating seats;
        Doors groups;
        auto coach=buildCar(s,role,{.seats=&seats,.trucks=&trucks,.collector=collector,.doors=&groups,
                                    .pantograph=&arm,.carIndex=i});
        checkMesh(coach);
        checkRunningGear(s,role,coach,trucks);
        assert(int(seats.size())==seated[i]);
        places+=int(seats.size());
        int upper=0,lower=0,pairs=0;
        for(auto& seat:seats){
            const auto p=seat.position;
            assert(p.x<0 && p.x>-s.length() && std::abs(p.y)<s.halfWidth());
            if(p.z>2.)upper++;
            if(p.z<1.4)lower++;
            if(std::abs(std::sin(seat.facing))<.001)pairs++;
        }
        assert(pairs==(split?90:role!=Car::Coach?32:(i==1 || i==8)?48:0));
        assert(upper==(split?36:0) && lower==(split?34:0));
        if(split){
            bool curved=false;
            for(const auto& v:coach.meshes.at(Glazing).vertices)
                if(v.z>3.8 && std::abs(v.y)<1.28 && std::abs(v.nz)>.2)curved=true;
            assert(curved);
            // The floor and seat bases must remain inside the inward
            // taper of the lower skirt, even on the underside.
            for(auto surface:{Carpet,CabSlate,Linen,Shell,Plaster})
                for(auto& v:coach.meshes.at(surface).vertices){
                    if(v.x>-5 || v.x<-15 || v.z>.782)continue;
                    double shell=1.478+(v.z-.342)*.172/.44;
                    assert(std::abs(v.y)*1.65/s.halfWidth()<shell-.005);
                }
        }
        if(collector){
            bool folded=false;
            for(const auto& v:arm.meshes.at(Seal).vertices)
                if(v.x>-7. && v.z>3.9)folded=true;
            assert(folded==(i==6));
        }else assert(arm.meshes.empty());
        for(int j=0;j<(split?2:4);j++){
            double x=entryCenter(s,role,j,i);
            for(auto& seat:seats)assert(std::abs(x-seat.position.x)>(split?.655:.74));
            for(int group=0;group<2;group++){
                if(split && j!=group)continue;
                checkMesh(groups[group]);
                const auto shift=doorPosition(s,1.,group,role,i);
                bool filled=false;
                for(const auto& v:groups[group].meshes.at(Glazing).vertices){
                    if(std::abs(v.x-x)>.66)continue;
                    filled=true;
                    assert(std::abs(v.x+shift.x-x)>(split?greenOpening*.5:.66));
                }
                assert(filled);
            }
            ++entries;
        }
    }
    assert(places==596 && entries==36);
}

static void checkLoop323(){
    const Spec s=ridePreset(Series::Loop323);
    assert(ls01(s) && !ls01(preset(s.series)) && s.cars==8 && estimate(s).capacity==1197);
    assert(std::abs(s.trainLength()-159.99)<.0001 && s.speedKmh==100);
    int places=0,openings=0;
    size_t twin=0;
    for(int car=0;car<8;car++){
        const auto role=roleOf(s,car);
        const bool active=collectorOn(s,car);
        const bool cab=role!=Car::Coach;
        assert(s.length(car)==(cab?19.57:19.5));
        assert(controllerCount(s,role)==(cab?2:0));
        Doors doors;
        Model arm;
        Seating seats;
        const auto body=buildCar(s,role,{.seats=&seats,.collector=active,.doors=&doors,
                                        .pantograph=&arm,.carIndex=car});
        checkMesh(body);
        assert(body.lamps.size()==(car==0?4:car==7?2:0));
        assert(seats.size()==(car==0?43:car==7?35:49));
        places+=int(seats.size());
        if(active){
            checkMesh(arm);
            if(car==1)twin=arm.triangles();
            else assert(arm.triangles()>0 && arm.triangles()<twin);
        }else assert(arm.meshes.empty());
        if(car==3)assert(body.meshes.at(Carmine).vertices.size()>400);
        assert(localEntries(s,car)==3);
        for(int gate=0;gate<3;gate++){
            const double x=entryCenter(s,role,gate,car);
            for(auto seat:seats){
                assert(std::abs(seat.position.x-x)>.934);
                if(car==7 && gate==1)assert(std::abs(seat.position.x-x)>1.39);
                assert(std::abs(std::cos(seat.facing))<1.e-6);
            }
            // Keep the opening free of grab rails and dividers all the way
            // up to the header. The opposite doors are part of the car.
            for(auto& [material,part]:body.meshes)for(auto v:part.vertices)
                if(v.y>.885 && v.z>1.33 && v.z<2.999)assert(std::abs(v.x-x)>.618);
            for(int group=0;group<2;group++){
                const auto& pane=doors[group].meshes.at(Glazing);
                double center=x+(group?.325:-.325);
                bool found=false;
                for(auto v:pane.vertices)if(std::abs(v.x-x)<.65){
                    found=true;
                    assert(std::abs(v.x-center)<.226 && v.y>1.42);
                    assert(std::abs(v.x+doorPosition(s,1.,group,role,car).x-x)>.748);
                }
                assert(found);
            }
            openings++;
        }
    }
    assert(places==372 && openings==24);
}

static void checkYamanote(){
    const auto s=ridePreset(Series::E235);
    assert(yamanote(s) && estimate(s).capacity==1724 && !yamanote(preset(s.series)));
    int places=0,doors=0;
    for(int i=0;i<s.cars;i++){
        const auto role=roleOf(s,i);
        const bool collector=collectorOn(s,i);
        assert(collector==(i==2 || i==5 || i==8));
        Model arm;
        Seating seats;
        Doors groups;
        auto m=buildCar(s,role,{.seats=&seats,.collector=collector,.doors=&groups,.pantograph=&arm,.carIndex=i});
        checkMesh(m);
        assert(int(seats.size())==(i==9?48:role==Car::Coach?51:39));
        places+=int(seats.size());
        if(collector){
            checkMesh(arm);
            assert(arm.triangles()==coachArm(s,i).triangles());
            bool folded=false;
            for(const auto& v:arm.meshes.at(Seal).vertices)
                if(v.x>-7 && v.z>3.9)folded=true;
            assert(folded==(i==5));
        }else assert(arm.meshes.empty());
        for(int j=0;j<4;j++){
            double x=entryCenter(s,role,j,i);
            for(const auto& seat:seats)assert(std::abs(x-seat.position.x)>.764);
            if(role==Car::Coach && j==3)assert(std::abs(x+(i==9?16.57:17.515))<.001);
            for(int group=0;group<2;group++){
                bool filled=false;
                for(const auto& v:groups[group].meshes.at(Glazing).vertices){
                    if(std::abs(v.x-x)>.66)continue;
                    filled=true;
                    assert(std::abs(v.x+doorPosition(s,1.,group,role,i).x-x)>.66);
                }
                assert(filled);
            }
            doors++;
        }
    }
    assert(places==534 && doors==44);
}

static void checkRoofGear(){
    checkShonan();
    checkChuo();
    checkYamanote();
    checkLoop323();
    checkGrandHikari();
    checkFirstHikari();
    checkMiniShinkansen();
    checkSeries500(Series::Jet500);
    checkSeries500(Series::Nozomi500);
    checkTsubame();
    checkKagayaki();
    checkSupreme(Series::N700S);
    checkSupreme(Series::Bullet700);
    checkSupreme(Series::Bullet300);
    checkRailStar();
    checkK47();
    checkHayabusa(Series::E5);
    checkHayabusa(Series::H5);
    checkKamome();
    checkYamabiko();
    checkInspectionCars();
    {
        const auto s=ridePreset(Series::E956);
        Doors doors;
        const auto shell=buildCar(s,Car::Coach,{.doors=&doors,.separatePanels=true});
        const int panes[]={24,22,22,2,22,22,12,14};
        // The fixed door opposite the platform retains its own pane.
        for(const auto& v:shell.meshes.at(Glazing).vertices)assert(v.x>-2.23 && v.y<0.);
        for(int car=1;car+1<s.cars;car++){
            const auto part=trialPanels(s,trialPanel(s,car));
            const auto built=buildCar(s,Car::Coach,{.doors=&doors,.carIndex=car});
            assert(shell.triangles()+part.triangles()==built.triangles());
            const auto& glass=part.meshes.at(Glazing);
            assert(glass.indices.size()==size_t(2*panes[car-1]*16*6));
            for(const auto& v:glass.vertices)
                assert(v.x<-2.23 && -v.x<s.length()-.2 && v.u==-1 && v.z>2.07 && v.z<3.21);
        }
    }
    for(int i=0;i<fleetSize;i++){
        auto s=ridePreset(Series(i));
        if(s.locomotive())continue;
        const bool overhead=!s.metro() && s.series!=Series::KiHa40 && s.series!=Series::Mizukaze;
        if(s.cars>3){
            Model arm;
            const int coach=s.maxSet()?5:s.yate70() || s.yate25() || s.seto() || s.vse() || s.narita() || s.spacia() || s.saphir()?2:1;
            auto shared=buildCar(s,Car::Coach,{.pantograph=&arm,.carIndex=coach});
            assert(arm.meshes.empty()!=overhead);
            assert(shared.triangles()==buildCar(s,Car::Coach,{.collector=false,.carIndex=coach}).triangles());
            assert(shared.triangles()+arm.triangles()==buildCar(s,Car::Coach,{.carIndex=coach}).triangles());
        }
        for(int count:{s.cars,2,3,4}){
            s.cars=count;
            std::set<int> live;
            for(int car=0;car<count;car++){
                auto role=roleOf(s,car);
                bool active=collectorOn(s,car);
                if(active)live.insert(car+1);
                if(count>2)assert(!active || role==Car::Coach || ((firstHikari(s) || s.k47() || ls01(s) || s.eastI() || s.skyliner()) && role==Car::Tail));
                const double h=shellHeight(s,role,car);
                Model roof;
                roofEquipment(roof,s,role,h,active,nullptr,car);
                double highest=0;
                int strips=0;
                for(auto& [surface,mesh]:roof.meshes){
                    for(auto& v:mesh.vertices){
                        assert(v.x> -s.length() && v.x<0. && std::abs(v.y)<1.5);
                        assert(std::isfinite(v.z) && v.z<=5.2881);
                        highest=std::max(highest,double(v.z));
                        if(surface==Seal && v.z>5.2879 && std::abs(v.y)>.7)strips++;
                    }
                }
                if(s.eastI() && car==1){
                    assert(active && !strips && highest>4.54 && highest<4.55);
                }else if(s.j21() && car==5){
                    assert(active && !strips && highest>4.63 && highest<4.64);
                }else if(s.hayabusa() && car==2){
                    assert(active && !strips && highest>4.8 && highest<4.92);
                }else if(active)assert(strips==((s.kansai() || s.spacia() || s.vse() || (s.shima() && car==1))?48:24) && highest>5.2879);
                else assert(!strips && highest<5.1);
            }
            assert(live.empty()!=overhead);
            if((s.series==Series::N700S || s.series==Series::Bullet700) && count==16)
                assert(live==std::set<int>({5,12}));
            if(s.maxSet())assert(live==(s.e1()?std::set<int>({6,10}):s.maxPair()?std::set<int>({4,6,12,14}):std::set<int>({4,6})));
            if(s.k47())assert(live==std::set<int>({2,4,8,10}));
            if(s.j21())assert(live==std::set<int>({6,9,12}));
            if(s.series==Series::Doctor && count==7)assert(live==std::set<int>({2,6}));
            if(s.t101())assert(live==std::set<int>({2,5,8}));
            if(s.yate70() || s.yate25())assert(live==std::set<int>({3,6,9}));
            if(ls01(s))assert(live==std::set<int>({2,5,8}));
            if(s.seto())assert(live==std::set<int>({3,5}));
            if(s.kansai())assert(live==std::set<int>({2,5}));
            if(s.shima())assert(live==std::set<int>({2,4,5}));
            if(s.hinotori())assert(live==std::set<int>({2,3,5,7}));
            if(s.narita())assert(live==std::set<int>({3,5}));
            if(s.azusa())assert(live==std::set<int>({2,4,7}));
            if(s.sonic())assert(live==std::set<int>({2,5}));
            if(s.skyliner())assert(live==std::set<int>({2,4,6,8}));
            if(s.laview())assert(live==std::set<int>({2,4,6}));
            if(s.shiki())assert(live==std::set<int>({2,3,8,9}));
            if(s.saphir())assert(live==std::set<int>({3,5,7}));
            if(s.spacia())assert(live==std::set<int>({3,5}));
            if(s.gse())assert(live==std::set<int>({2,4,6}));
            if(s.vse())assert(live==std::set<int>({3,8}));
            if(s.eastI())assert(live==std::set<int>({2,4,6}));
            if(s.lse())assert(live==std::set<int>({2,5,7,10}));
            if(firstHikari(s))assert(live==std::set<int>({2,4,6,8,10,12}));
            if((s.bodySeries()==Series::E5 || s.series==Series::E956) && count==10)
                assert(live==std::set<int>({3,7}));
        }
    }
}

static void checkPS208(){
    const auto s=ridePreset(Series::E5);
    const auto parts=ps208Links();
    for(auto& part:parts)checkMesh(part);
    const auto shell=ps208Base(s);
    for(int i:{2,6}){
        const auto rest=ps208Pose(s,i,0.);
        const double lower=(rest[1].origin-rest[0].origin).norm(),upper=(rest[2].origin-rest[1].origin).norm();
        double before=s.roof();
        for(int step=0;step<=24;++step){
            const auto poses=ps208Pose(s,i,step/24.);
            const auto a=poses[0],b=poses[1],c=poses[2];
            assert((a.point({lower,0,0})-b.origin).norm()<1.e-8);
            assert((b.point({upper,0,0})-c.origin).norm()<1.e-8);
            assert((c.up-V{0,0,1}).norm()<1.e-8);
            assert((b.origin.x>a.origin.x)==(i==2));
            Model assembly=shell;
            for(int j=0;j<3;j++)assembly.mount(parts[j],poses[j]);
            double contact=0.;
            for(auto& point:assembly.meshes.at(Seal).vertices){
                assert(point.x<0 && point.x>-s.length(1));
                contact=std::max(contact,double(point.z));
            }
            assert(before<contact && contact<5.2881);
            if(step==24)assert(contact>5.2879);
            if(!step)assert(contact<4.8);
            before=contact;
        }
    }
}

static void checkJoining(){
    assert(!canJoin(Series::N700S));
    assert(!buildJoiningCar({Series::N700S,false}).body.triangles());
    for(auto selected:{Series::E5,Series::H5,Series::Bullet200,Series::MaxE4})for(int j:{0,1}){
        const auto pair=joiningPair(selected);
        const auto end=pair[j],partner=pair[1-j];
        const auto [id,moving]=end;
        assert(moving==bool(j) && moving!=partner.moving);
        if(selected==Series::MaxE4)assert(id==selected && partner.id==selected);
        assert(canJoin(id));
        auto s=ridePreset(id);
        const auto car=buildJoiningCar(end);
        checkMesh(car.body);
        checkMesh(car.head);
        checkMesh(car.wheel);
        const bool historical=s.l3() || s.k47();
        const auto start=joiningPose(end,0.),finish=joiningPose(end,joiningSeconds);
        assert(start.left.origin.norm()==0 && start.right.origin.norm()==0);
        assert(std::abs(finish.tip.point(finish.head.origin).x)<1.e-8);
        assert(std::abs(finish.body.origin.x-finish.tip.origin.x-(moving?0.:s.length()))<1.e-8);
        assert(car.head.meshes.contains(Bronze));
        if(historical || s.maxSet()){
            // The open skins must leave a clear view of the projecting
            // knuckles and contact strips from either side.
            for(auto& [_,batch]:car.body.meshes)for(auto v:batch.vertices){
                const V p=finish.body.point({v.x,v.y,v.z});
                if(p.z>1.205 && p.z<1.861)assert((moving?-p.x:p.x)>.385);
            }
        }
        for(int i:{0,1}){
            auto& leaf=car.leaves[i];
            checkMesh(leaf);
            assert(leaf.meshes.contains(Body) && leaf.meshes.contains(historical?Iron:Paint));
            if(s.maxSet()){
                assert(leaf.meshes.contains(moving?Stripe:Safflower));
                assert(car.body.meshes.contains(moving?Stripe:Safflower));
                assert(!leaf.meshes.contains(moving?Safflower:Stripe));
            }
            auto open=i?finish.right:finish.left;
            assert(open.origin.y*(2*i-1)>.5);
            // The centreline of each leaf clears the silver head
            // before the final approach. No bodywork crosses the join.
            for(const auto& [material,surface]:leaf.meshes){
                for(const auto& v:surface.vertices){
                    auto p=open.point({v.x,v.y,v.z});
                    assert(p.x<finish.head.origin.x-.1);
                    const double z=p.z-finish.head.origin.z;
                    if(z>.822 && z<1.481)assert(p.y*(2*i-1)>.325);
                }
            }
        }
        auto contact=[](const JoiningPose& p){return p.tip.point(p.head.origin);};
        double previous=100;
        for(int step=0;step<=172;step++){
            double t=step*.05;
            auto p=joiningPose(end,t);
            auto q=joiningPose(partner,t);
            double gap=(contact(p)-contact(q)).norm();
            assert(gap<=previous+1.e-8 && gap>=joiningGap(t)-1.e-8);
            previous=gap;
            assert(std::abs(p.body.origin.x-start.body.origin.x-
                            (moving?joiningGap(0)-joiningGap(t):0.))<1.e-8);
            for(auto wheel:p.wheels){
                assert(wheel.origin.x<0 && wheel.origin.x>-s.length() && wheel.origin.z==(s.k47()?.455:.43));
                assert(std::abs(wheel.forward.norm()-1)<1.e-8);
            }
        }
        assert(previous<1.e-8);
    }
    // Two waiting points before the final, much shorter approach.
    assert(joiningGap(3.71)==joiningGap(4.2) && joiningGap(3.71)>2.);
    assert(joiningGap(6.4)==joiningGap(6.9) && joiningGap(6.4)<.4);
    assert(joiningGap(-1.)==joiningGap(0.) && joiningGap(joiningSeconds+1.)==0.);
}

static void checkSeries12(Series id){
    const auto s=ridePreset(id);
    assert(s.series12() && s.speedKmh==85);
    if(id==Series::Paleo){
        assert(s.paleo() && s.bodySeries()==Series::C58 && s.cars==5);
        assert(estimate(s).capacity==324 && std::abs(s.trainLength()-103.475)<1.e-6);
    }else{
        assert(s.takasaki() && s.bodySeries()==Series::D51 && s.cars==7);
        assert(estimate(s).capacity==512 && s.trainLength()>148.);
    }
    int total=0;
    for(int i=1;i<s.cars;i++){
        const auto plan=takasakiPlan(s,i);
        const auto role=roleOf(s,i);
        Seating seats;
        FoldingDoors panels;
        Model sash,trucks;
        auto shell=buildCar(s,role,{.seats=&seats,.trucks=&trucks,.oneWay=true,.carIndex=i,
            .separatePanels=true,.folds=&panels,.sash=&sash});
        auto labels=takasakiNumbers(s,i);
        checkMesh(shell);checkMesh(trucks);checkMesh(sash);checkMesh(labels);
        checkLampPositions(s,shell,role,true);
        const bool end=i==1 || i==s.cars-1;
        const bool counter=s.paleo() && i==4;
        assert(end==plan.generator && seats.size()==(counter?68:end?80:88));
        assert(plan.length==s.length(i));
        total+=int(seats.size());
        size_t triangles=shell.triangles()+sash.triangles()+labels.triangles()+trucks.triangles();
        for(const auto& leaf:panels){
            checkMesh(leaf);
            triangles+=leaf.triangles();
        }
        auto full=buildCar(s,role,{.oneWay=true,.carIndex=i});
        assert(triangles==full.triangles());
        assert(sash.meshes.at(Glazing).vertices.size()==size_t(plan.bays*8));
        for(const auto& v:sash.meshes.at(Glazing).vertices){
            assert(v.u==-2 && v.v>=0 && v.v<=1.);
            assert(v.z>1.98 && v.z+.445<3.04);
        }
        for(const auto& seat:seats){
            const auto p=seat.position;
            double facing=std::cos(seat.facing);
            // Face the window shelf in each bay. Both seats clear the
            // walkway and the full range of the sliding lower pane.
            const int j=int((-p.x-plan.near)/plan.pitch);
            if(counter)assert(j>=(p.y>0?2:1));
            assert(j>=0 && j<plan.bays && std::abs(p.x+plan.window(j)+facing*.469)<1.e-6);
            assert(std::abs(p.y)>.54 && std::abs(p.y)<s.halfWidth()-.295 && p.z==1.73);
        }
        for(int gate:{0,1}){
            const auto sign=gate?-1.:1.;
            V pin{-plan.gate(gate)+sign*plan.leaf,s.halfWidth()-.057,0};
            V half=pin-V{sign*plan.leaf,0,0},tip=half-V{sign*plan.leaf,0,0};
            double previous=1.;
            for(int j=0;j<=90;j++){
                const auto a=foldingPose(s,i,2*gate,j/90.),b=foldingPose(s,i,2*gate+1,j/90.);
                assert((a.point(pin)-pin).norm()<1.e-8 && (a.point(half)-b.point(half)).norm()<1.e-8);
                assert(std::abs(b.point(tip).y-pin.y)<1.e-8 && a.point(half).y<=pin.y+.0001);
                const double width=(b.point(tip)-pin).norm();
                assert(width<previous);
                previous=width;
            }
            assert(previous<.115);
        }
    }
    assert(total==estimate(s).capacity);
}

static void checkFleet(){
    checkSeries12(Series::Gunma);
    checkSeries12(Series::Paleo);
    checkJoining();
    checkPS208();
    checkRoofGear();
    checkCommuterFront();
    checkFairingCut();
    Spec migrated;
    assert(decode(R"({"version":1,"paint":4,"noseCm":1300,"cars":4,"speedKmh":480})",migrated));
    assert(migrated.series==Series::E5 && migrated.version==2 && migrated.noseCm==1300 && migrated.paint==Finish::Pearl);
    assert(!decode(R"({"version":1,"series":1,"paint":0,"noseCm":1080,"cars":3,"speedKmh":320})",migrated));
    assert(!decode(R"({"version":2,"series":99,"paint":0,"noseCm":1080,"cars":3,"speedKmh":320})",migrated));
    assert(!decode(R"({"version":2,"series":8,"paint":0,"noseCm":1080,"cars":3,"speedKmh":320})",migrated));
    assert(!decode(R"({"version":2,"series":8,"paint":0,"noseCm":240,"cars":3,"speedKmh":320,"extra":1})",migrated));
    const char* cases[]={"Hayabusa","Komachi","Kagayaki","Nozomi","Doctor Yellow","0 series","500 series",
                         "Double-decker","Yamanote","Shonan","Narita Express","KiHa 40","Sunrise Express",
        "100 Series Shinkansen","200 Series","700 series","800 series","E8 Series Tsubasa","E3 Series","E2 Series",
        "D51 Degoichi","C62","C11","C57","C58","8620 Class","9600 Class",
        "JNR 103 Series","JNR 201 Series","JR 205 Series","Tokyo Metro 1000 Series Ginza Line","Osaka Metro 400 Series",
        "Nankai 50000 Series Rapi:t","Odakyu 70000 Series Romancecar GSE","Odakyu 50000 Series Romancecar VSE",
        "Kintetsu 80000 Series Hinotori","Kintetsu 50000 Series Shimakaze","Tobu N100 Series Spacia X",
        "Seibu 001 Series Laview","Keisei AE Series Skyliner","JR E261 Series Saphir Odoriko",
        "Seven Stars in Kyushu","Train Suite Shiki-shima","Twilight Express Mizukaze","EF210 Momotaro",
        "EH500 Kintaro","DD51 Diesel Locomotive","M250 Series Super Rail Cargo",
        "300 Series Nozomi","E1 Max","E956 ALFA-X","500W Nozomi","H5 Hayabusa","N700S-8000 Kamome",
        "E233-0 Chuo Rapid","D51 498 SL Gunma","323 Series Osaka Loop","Odakyu 7000 Series Romancecar LSE","E926 East i","Ginza Retro","EH500-21 Annaka","D51 200 Yamaguchi","C58 239 SL Ginga","58654 SL Hitoyoshi","700 Hikari Rail Star","400 Series Tsubasa","C58 363 Paleo Express","Max Toki Tanigawa","E353 Azusa","885 White Sonic"};
    static_assert(sizeof(cases)/sizeof(*cases)==fleetSize);
    Studio gallery;assert(gallery.begin());
    gallery.next(-1);assert(gallery.game.train.series==Series::WhiteSonic);
    gallery.next(1);assert(gallery.game.train==Spec{});
    std::set<size_t> unique;
    std::array<int,6> families{};
    LocalDesigner ai;
    for(int i=0;i<fleetSize;i++){
        auto id=Series(i);auto s=preset(id);assert(valid(s));Spec read;
        assert(decode(encode(s),read) && read==s);
        checkGear(s);families[int(s.category())]++;
        assert(ai.interpret(cases[i],{}).spec==s && ai.interpret(cases[i],{}));
        auto fromCode=ai.interpret(s.type().code,{});
        assert(fromCode && fromCode.spec==s);
        gallery.select(id);assert(gallery.game.train==s);
        gallery.cycle(1);assert(valid(gallery.game.train));gallery.undo();assert(gallery.game.train==s);
        for(int cm:{s.minNose(),s.noseCm,s.maxNose()}){
            auto variation=s;variation.noseCm=cm;
            assert(valid(variation) && decode(encode(variation),read) && read==variation);
            const bool express=variation.scenic() || id==Series::E259 || id==Series::Sunrise;
            if(!variation.steam())checkBlades(variation);
            if(!variation.conventional())checkStreamliner(variation);
            if(express)checkExpress(variation);
            Seating seats;
            auto body=buildCar(variation,Car::Lead,{.seats=&seats});checkMesh(body);
            checkLampPositions(variation,body,Car::Lead);
            if(body.meshes.contains(Glazing)){
                bool saloon=false;
                for(auto v:body.meshes.at(Glazing).vertices)if(v.u<0){
                    assert((v.u==-1 || v.u==-2) && v.v>=0 && v.v<=1);
                    assert(v.x< -variation.nose() && !variation.locomotive());
                    saloon=true;
                }
                assert(saloon==!variation.locomotive());
            }
            if(variation.steam())checkSteamFace(variation,body);
            if(variation.locomotive() || variation.freight())assert(seats.empty());
            for(auto& a:seats){
                // Half the 1.26 m clear opening plus an adult shoulder.
                assert(a.position.x<=variation.door()-.89 && a.position.x>-variation.length());
                assert(std::abs(a.position.y)<variation.halfWidth() && std::abs(a.position.y)>.29);
                if(variation.maxSeries()){
                    assert(a.position.x<-deckStart(variation.nose())-deckEnd && a.position.x>deckEnd-variation.length());
                    assert(std::abs(a.position.z-1.2355)<.001 || std::abs(a.position.z-2.9565)<.001);
                }else assert(a.position.z>1.7 && a.position.z<1.81);
            }
            if(cm==s.noseCm){
                size_t hash=0;
                for(auto& pair:body.meshes)for(auto& v:pair.second.vertices)
                    for(float coord:{v.x,v.y,v.z})hash=hash*16777619u+size_t(100000+coord*1000);
                unique.insert(hash);
            }
            assert(!body.meshes[Glazing].indices.empty());
            Journey j;j.train=variation;j.action();
            for(int step=0;step<540;step++)j.tick(1./60,{});
            assert(j.onboard && std::abs(j.foot.x-variation.door())<.04 && std::abs(j.foot.y)<.04);
            j.action();assert(j.view==View::Driver);
            j.tick(.1,{0,0,true});assert(j.run.speed==0 && !j.run.open);
            for(int step=0;step<420;step++)j.tick(1./60,{0,0,true});
            assert(j.run.speed>2 && j.run.door==0);
            for(auto view:{View::Driver,View::Seat,View::Chase,View::Trackside,View::Walk}){
                j.change(view);auto camera=j.camera();
                assert((camera.eye-camera.target).norm()>.5 && std::isfinite(camera.eye.norm()));
            }
            for(int step=0;step<650;step++)j.tick(1./60,{0,0,false,true});
            assert(j.run.speed==0);
            j.run.automatic=true;
            for(int step=0;step<1650;step++)j.tick(.1,{});
            assert(j.run.position>endOfLine-2 && j.run.speed==0);
            j.home();assert(j.train==variation && !j.onboard);
        }
        Seating seats(1);
        if(s.steam() || id==Series::SevenStars){
            Seating shuttle,excursion;
            assert(drivingCab(s,Car::Tail,false) && !drivingCab(s,Car::Tail,true));
            auto cab=buildCar(s,Car::Tail,{.seats=&shuttle});
            auto deck=buildCar(s,Car::Tail,{.seats=&excursion,.oneWay=true});
            checkLampPositions(s,deck,Car::Tail,true);
            checkMesh(deck);
            assert(cab.triangles()!=deck.triangles());
            assert(!excursion.empty() && shuttle.size()==excursion.size());
            for(size_t j=0;j<shuttle.size();++j)
                assert((shuttle[j].position-excursion[j].position).norm()<1e-6);
            assert(deck.meshes.contains(Glazing) && deck.meshes.contains(RedLight));
            // The steam guard rail leaves open air above it. On the sleeper
            // that space belongs to the full-height picture window.
            bool wide=false;
            for(auto v:deck.meshes.at(Glazing).vertices)
                if(v.x< -s.length()+.13 && std::abs(v.y)>1. && v.z>2.6)wide=true;
            assert(wide==(id==Series::SevenStars));
        }
        if(s.freight()){
            const bool powered=id==Series::M250;
            assert(drivingCab(s,Car::Lead,true) && !drivingCab(s,Car::Coach,true));
            assert(drivingCab(s,Car::Tail,false) && drivingCab(s,Car::Tail,true)==powered);
            auto tail=buildCar(s,Car::Tail,{.seats=&seats,.oneWay=true});
            checkMesh(tail);
            checkLampPositions(s,tail,Car::Tail,true);
            assert(seats.empty());
            assert(tail.meshes.contains(Glazing)==powered);
            assert(buildCar(s,Car::Tail).meshes.contains(Glazing));
            if(!powered){
                // Two reflector faces, no spurious driver's desk or window
                // over the brake deck. The first container clears the rail.
                bool left=false,right=false;
                for(auto& v:tail.meshes.at(Carmine).vertices)if(v.x< -s.length()){
                    left|=v.y> .8;
                    right|=v.y<-.8;
                }
                assert(left&&right);
                for(auto& [key,piece]:tail.meshes)for(auto& v:piece.vertices)
                    if(v.x< -s.length()+.916)assert(v.z<2.38);
            }
        }
        for(auto kind:{Car::Coach,Car::Tail}){
            auto shell=buildCar(s,kind,{.seats=&seats});
            checkMesh(shell);
            checkLampPositions(s,shell,kind);
            assert(seats.empty()==(s.freight() || (s.series==Series::Sunrise && kind==Car::Coach)));
            for(auto& a:seats){
                assert(a.position.x<0 && a.position.x>-s.length());
                assert(std::abs(a.position.y)>.29 && std::abs(a.position.y)<s.halfWidth());
                assert(a.position.z>1.15 && a.position.z<3);
                if(s.commuter())assert(std::sin(a.facing)*a.position.y<0.);
                else assert(std::cos(a.facing)==(kind==Car::Tail?-1.:1.));
            }
            if(!seats.empty()){
                Journey j;j.train=s;
                int car=kind==Car::Coach?1:s.cars-1;
                auto a=seats.front();
                assert(!j.sit(car,0,a.position,a.facing));
                j.onboard=true;
                assert(!j.sit(-1,0,a.position,a.facing));
                assert(!j.sit(car,0,{0,0,0},a.facing));
                assert(j.sit(car,0,a.position,a.facing));
                assert(j.interiorCar()==car && j.view==View::Seat);
                j.run.position=70;j.run.speed=22;
                assert((j.camera().eye-j.car(car).point(j.chosenEye)).norm()<.03);
                j.change(View::Walk);
                if(!s.locomotive()&&!s.splitLevel())assert(j.walkCar==car && j.foot.y==0);
                assert(j.seatCar==-1);
            }
        }
        checkMesh(buildDoor(s));
        if(s.commuter())checkSlidingDoors(s);
        else if(!s.locomotive()){
            checkPassengerDoors(s);
            if(s.fiveAcross())for(int nose:{s.minNose(),s.maxNose()}){
                auto custom=s;
                custom.noseCm=nose;
                checkPassengerDoors(custom);
            }
        }
        rail::Sound sound;
        double energy=0;
        for(int step=0;step<12000;step++){
            double sample=sound.sample(48000,35.,step>2000,s.series);
            assert(std::isfinite(sample) && std::abs(sample)<1.);
            energy+=sample*sample;
        }
        assert(energy>1.);
        if(s.splitLevel()){
            Journey ride;ride.train=s;ride.onboard=true;ride.change(View::Seat);
            auto upper=ride.camera();assert(ride.deck==1 && ride.interiorCar()==1);
            ride.change(View::Seat);auto lower=ride.camera();assert(ride.deck==2 && ride.interiorCar()==1);
            assert(upper.eye.z-lower.eye.z>1.5 && lower.eye.x<-s.length());
            ride.change(View::Seat);assert(!ride.deck && ride.interiorCar()==0);
            ride.train.cars=2;ride.change(View::Seat);assert(!ride.deck);
        }
        auto wheels=axles(s);
        assert(std::abs(wheels[0]+wheels[3]+s.length())<.001);
        for(double distance:{0.,350.,790.,1230.}){
            auto lead=carriage(distance,0,s),coach=carriage(distance,1,s);
            auto gap=(lead.point({-s.length(),0,0})-coach.origin).norm();
            assert(std::abs(gap-.55)<.01);
            assert(std::abs((track(distance+1).origin-track(distance).origin).norm()-1.)<.0001);
        }
        std::cout<<s.type().code<<"  "<<s.length()<<" m  design, mesh and ride passed\n";
    }
    assert(unique.size()==fleetSize);
    assert((families==std::array<int,6>{25,12,11,13,4,5}));
    assert(ai.interpret("Blue C62 with two cars",{}).spec.series==Series::C62);
    for(int n:{87,100,103,200,201,205,285,300,400,500}){
        auto proposal=ai.interpret("go "+std::to_string(n)+" km/h",{});
        assert(proposal && proposal.spec.series==Series::E5 && proposal.spec.speedKmh==n);
    }
    auto custom=ai.interpret("a purple yamanote with two cars",{});
    assert(custom && custom.spec.series==Series::E235 && custom.spec.paint==Finish::Violet && custom.spec.cars==2);
    gallery.finish(false);assert(gallery.game.train==Spec{});
}
