#pragma once
// Exercise the shared renderer without Three.js or the browser bridge.
// Cross a sloping curve where a lake feeds a canal. Even with different
// local origins the bridge water must share its vertices with each bank.
static void checkWaterfront(){
    for(int tracks:{1,2})for(int returning:{0,1}){
        Corridor line;
        line.distance=1920;
        line.tracks=tracks;
        line.returning=returning;
        line.course={{132,0,0},{470,.17,.018},{800,-.16,-.013},{1330,.13,.009},{1788,0,0}};
        line.terrain.resize(13);
        const int bridge=returning?6:5;
        for(int i=bridge-1;i<=bridge+1;i++){
            auto& sample=line.terrain[i];
            sample.leftBank=sample.rightBank=i==bridge?Land::Grass:i<bridge?Land::Coast:Land::Canal;
            if(i==bridge)sample.structure=1;
        }
        line.prepare();
        const auto height=line.terrain[bridge].water;
        assert(height&&!line.terrain[bridge+2].water);
        auto patch=[&](int id){
            line.base=id*160.;
            assert(line.terrain[id].water==height);
            Model m;
            if(id==bridge){
                buildOpenBridge(m,line,id);
                // Every pier and abutment stays under the actual deck,
                // even over the single line through the Yoshino gorge.
                for(auto v:m.meshes.at(Pier).vertices){
                    auto f=track(line.base+v.x,&line);
                    const auto delta=V{v.x,v.y,v.z}-f.origin;
                    double y=delta.x*f.left.x+delta.y*f.left.y;
                    assert(y>=-6.4 && y<=(tracks==2?18.4:6.4));
                }
            }else buildWayside(m,line,id);
            checkMesh(m);
            auto& water=m.meshes.at(Water);
            for(auto& v:water.vertices){
                assert(std::abs(v.z-*height)<.00002);
                v.x+=float(line.base);
            }
            return water.vertices;
        };
        const auto crossing=patch(bridge);
        for(int i:{bridge-1,bridge+1}){
            const auto bank=patch(i);
            int joined=0;
            for(const auto& v:bank){
                for(const auto& w:crossing)
                    if(std::abs(v.x-w.x)<.00012&&std::abs(v.y-w.y)<.00012){joined++;break;}
            }
            assert(joined>=(i<bridge?30:8));
        }
    }
}
// On both railways through the gorges the valley floor comes up to
// meet a level pool, even if the tracks beside it are climbing steeply.
static void checkGorgeCrossing(){
    for(int tracks:{1,2})for(bool reverse:{false,true}){
        Corridor line;
        line.distance=1760;
        line.tracks=tracks;
        line.returning=reverse;
        line.course={{132,0,0},{380,.12,.02},{1340,-.17,.015},{1628,0,0}};
        line.terrain.resize(12);
        for(auto& cell:line.terrain)cell.leftBank=cell.rightBank=Land::Ravine;
        line.terrain[5].structure=1;
        line.prepare();
        const double pool=*line.section(5).water;
        for(int i:{4,5,6}){
            Model m;
            line.base=160.*i;
            if(i==5){
                buildOpenBridge(m,line,i);
                // No middle pier below the single-track truss.
                if(tracks==1)
                    for(auto v:m.meshes.at(Pier).vertices)assert(v.x<40||v.x>120);
            }else buildWayside(m,line,i);
            checkMesh(m);
            const auto& water=m.meshes.at(Water).vertices;
            bool wooded=false;
            for(auto v:m.meshes.at(Pine).vertices)wooded|=v.z>pool+14;
            assert(wooded);
            for(double s:{800.,960.}){
                if(s<line.base||s>line.base+160)continue;
                const auto f=track(s,&line);
                for(double y:{-49.,-34.,-23.,-16.,16.,23.,34.,49.}){
                    const V edge=f.point({0,y+(y>0&&tracks==2?12.:0.),0});
                    bool joined=false;
                    for(auto v:water){
                        if(std::hypot(v.x-edge.x,v.y-edge.y)>.00004)continue;
                        assert(std::abs(v.z-pool)<.00002);
                        joined=true;
                    }
                    assert(joined);
                }
            }
        }
    }
}

// A front face cutting across the abutment can look fine from the
// cab and shimmer in Outside. Measure the end of each slab in the mesh.
static void checkSeaWalkway(){
    Corridor line;
    line.distance=1920;
    line.tracks=2;
    line.openSpacing=4.4;
    line.approachLength=240.;
    line.course={{132,0,0},{1788,0,0}};
    line.terrain.resize(13);
    line.terrain[5].structure=doubleDeck;
    line.prepare();
    line.base=800.;
    Model m;
    buildOpenBridge(m,line,5);
    for(double x:{0.,160.})for(int side:{-1,1}){
        const auto middle=line.roadside(line.base+x).point({0,6,0});
        auto strip=[&](Surface surface){
            double inner=100.,outer=0.;
            for(const auto& v:m.meshes.at(surface).vertices){
                const double d=side*(v.y-middle.y),z=v.z-middle.z;
                if(std::abs(v.x-middle.x)>.001||d<9.||z>-.3||z<-1.)continue;
                inner=std::min(inner,d);
                outer=std::max(outer,d);
            }
            assert(inner<outer);
            return std::pair{inner,outer};
        };
        const auto [inside,outside]=strip(Catwalk);
        assert(outside-inside>1.5);
        assert(std::abs(inside-strip(Pier).second)<.001);
        assert(std::abs(outside-strip(Enamel).first)<.001);
    }
}

// Between the Rokko high line and Himeji, the street below the viaduct
// and the canal retain each other. At the middle of the canal there is
// just one face, from the street to the lower lip of the quay.
static void checkRetainingWall(){
    for(bool back:{false,true}){
        Corridor line;
        line.distance=1600;
        line.tracks=2;
        line.returning=back;
        line.course={{132,0,0},{1468,0,0}};
        line.terrain.resize(11);
        for(int i=0;i<=10;i++){
            auto& cell=line.terrain[i];
            cell.leftBank=cell.rightBank=(i<5)!=back?Land::Elevated:Land::Canal;
        }
        line.prepare();
        int faces=0;
        for(int cell:{4,5}){
            line.base=cell*160.;
            Model model;
            buildWayside(model,line,cell);
            checkMesh(model);
            for(auto material:{Bank,Pier}){
                const auto& vertices=model.meshes[material].vertices;
                for(size_t i=0;i<vertices.size();i+=4){
                    double low=0,high=-100;
                    bool inside=true;
                    for(int j=0;j<4;j++){
                        const auto& v=vertices[i+j];
                        if(std::abs(v.x+line.base-800.)>.001||v.y> -16.||v.y< -23.)inside=false;
                        low=std::min(low,double(v.z));
                        high=std::max(high,double(v.z));
                    }
                    if(!inside)continue;
                    ++faces;
                    assert(std::abs(low+9.94)<.001 && std::abs(high+4.74)<.001);
                }
            }
        }
        assert(faces==1);
    }
}

// Look at the generated wire edges, including both streaming seams.
// A mast must reach the narrowest bank and stay off the running lines.
static void checkContactWire(){
    for(int tracks:{1,2})for(bool reverse:{false,true}){
        Corridor line;
        line.distance=1920;
        line.tracks=tracks;
        line.returning=reverse;
        line.course={{132,0,0},{1788,0,0}};
        line.terrain.resize(13);
        line.prepare();
        line.base=800.;
        for(auto kind:{Contact::Truss,Contact::Bracket,Contact::Express,Contact::Open}){
            if(tracks==1 && (kind==Contact::Express||kind==Contact::Truss))continue;
            for(auto& cell:line.terrain)cell.contact=kind;
            line.terrain[4].structure=2;
            line.terrain[6].contact=Contact::Open;
            Model model;
            buildLineEquipment(model,line,5);
            if(kind==Contact::Open){assert(model.meshes.empty());continue;}
            checkMesh(model);
            assert(model.triangles()<6000);
            for(int k=0;k<tracks;k++){
                const double y=k*12.;
                auto near=[&](double x,double z){
                    for(const auto& v:model.meshes.at(Iron).vertices)
                        if(std::abs(v.x-x)<.03 && std::abs(v.y-y)<.03 && std::abs(v.z-z)<.03)return true;
                    return false;
                };
                assert(near(0,5.3)&&near(0,5.77));
                assert(near(160,5.3)&&near(160,6.64));
                bool supported=false;
                for(const auto& v:model.meshes.at(Concrete).vertices){
                    if(v.z>-.9)continue;
                    assert(std::abs(v.y-y)>=4.);
                    assert(v.y>=-5.1 && v.y<=(tracks==1?5.1:17.1));
                    if(v.x>159&&std::abs(v.y-y)<5.1)supported=true;
                }
                assert(supported);
            }
        }
        // The main line ends at the last free mast, 40 m clear of a
        // tunnel without wire fittings. Check entry and exit at once.
        for(auto& cell:line.terrain){cell.structure=2;cell.contact=Contact::Open;}
        line.terrain[5].structure=0;
        line.terrain[5].contact=Contact::Bracket;
        Model last;
        buildLineEquipment(last,line,5);
        checkMesh(last);
        for(const auto& [_,mesh]:last.meshes)
            for(auto v:mesh.vertices)assert(v.x>39.5 && v.x<120.5);
        // A non-electrified bore retains the lining and lighting. There
        // must be no isolated contact wire or dangling roof hardware.
        for(auto& cell:line.terrain){cell.structure=2;cell.contact=Contact::Open;}
        Model tunnel;
        buildTunnel(tunnel,line,5);
        checkMesh(tunnel);
        assert(tunnel.meshes.count(Lining));
        for(const auto& [_,mesh]:tunnel.meshes)
            for(const auto& v:mesh.vertices)
                if(v.z>4.55&&v.z<6.92)
                    for(int k=0;k<tracks;k++)assert(std::abs(v.y-k*12.)>1.32);
    }
}

// A short winter ticket keeps the gaps beside the rails open. At each
// metre, the same side of the same sleeper shows through on the return.
static void checkWinterTrack(){
    using Key=std::pair<int,int>;
    std::map<Key,double> heights;
    for(bool back:{false,true}){
        Corridor line;
        line.distance=2560;
        line.wetland=true;
        line.tracks=1;
        line.returning=back;
        line.riverStart=1184;
        line.course={{132.,0,0},{2428.,0,0}};
        line.terrain.resize(17);
        line.prepare();
        const int id=back?12:3;
        line.base=id*160.;
        Model part;
        buildWetland(part,line,id);
        int covered=0,exposed=0;
        for(const auto& v:part.meshes.at(Snow).vertices){
            if(std::abs(v.y)>.90||v.z<-.3)continue;
            assert(std::abs(v.y)<.57 && v.z<-.14 && v.z>-.25);
            if(std::abs(v.y)>.5)continue;
            const Key key{int(std::round(line.chainage(line.base+v.x))),
                          (v.y>0)!=back?1:-1};
            if(back)assert(std::abs(heights.at(key)-v.z)<.0001);
            else heights[key]=v.z;
            if(v.z>-.18)++covered;
            if(v.z<-.20)++exposed;
        }
        assert(heights.size()==322 && covered>100 && exposed>100);
    }
}

// The ice apron meets the water below the snow and stays at the same
// physical station on the return, including on a longer ticket.
static void checkWinterBanks(){
    for(int length:{2560,3840,10240})for(int side:{-1,1}){
        std::map<int,double> outbound;
        for(bool back:{false,true}){
            Corridor line;
            line.distance=length;
            line.wetland=true;
            line.tracks=1;
            line.returning=back;
            const double centre=length*.5;
            line.riverStart=centre-96.;
            line.course={{132.,0,0},{centre-520.,.12,0},{centre-175.,0,0},
                         {centre+175.,0,0},{centre+480.,-.21,0},{length-132.,0,0}};
            const int cells=length/160;
            line.terrain.resize(cells+1);
            for(int i=0;i<=cells;++i)
                line.terrain[i].leftBank=i<2||i>=cells-2?Land::Street:Land::Grass;
            line.prepare();
            const double bank=centre-side*96.;
            const int id=int(line.chainage(bank+side*2.)/160);
            line.base=id*160.;
            const auto start=line.point(line.chainage(bank));
            Model m;
            buildWetland(m,line,id);
            checkMesh(m);
            const double sign=back?-1.:1.;
            std::map<int,double> edge;
            for(const auto& v:m.meshes.at(Ice).vertices){
                if(v.z>-5.5)continue;
                const double depth=sign*side*(v.x-start.x);
                const int y=int(std::round(sign*(v.y-start.y)));
                assert(depth>3 && depth<24);
                edge[y]=depth;
            }
            // Every patch of water is level. At the station road and the
            // raised crossing the upper channels end before the dry lip.
            for(const int k:{id,2,cells-3}){
                Model part;
                line.base=k*160.;
                buildWetland(part,line,k);
                const auto& river=part.meshes.at(River);
                const auto& vertices=river.vertices;
                assert(!vertices.empty() && vertices.size()%4==0);
                for(size_t i=0;i<vertices.size();i+=4){
                    double z=vertices[i].z;
                    assert(std::abs(z+5.41)<.0001||std::abs(z+2.41)<.0001);
                    for(int n=1;n<4;n++)assert(vertices[i+n].z==z);
                }
            }
            assert(edge.size()>150 && edge.contains(0));
            assert(edge.at(30)>edge.at(0)+3);
            if(!back)outbound=edge;
            else{
                assert(outbound.size()==edge.size());
                for(auto [y,x]:edge)assert(std::abs(outbound.at(y)-x)<.0001);
            }
        }
    }
}

// Replaying the same tangent with the legacy mesh must give exactly the
// same triangles, including normals on the separately capped hedge ends.
static void checkTeaRows(){
    Corridor path;
    path.distance=1600;
    path.base=4*160;
    path.tracks=2;
    path.terrain.resize(11);
    path.terrain[4].leftBank=path.terrain[4].rightBank=Land::Farm;
    path.terrain[4].tea=true;
    path.course={{132,0,0},{1468,0,0}};
    path.prepare();
    const auto indexed=buildCorridor(path,4);
    checkMesh(indexed);
    path.course.clear();
    path.bends={0,0}; // Keep the legacy segment on the same straight track.
    path.prepare();
    const auto legacy=buildCorridor(path,4);
    const auto& before=legacy.meshes.at(Tea);
    const auto& after=indexed.meshes.at(Tea);
    assert(after.indices.size()==before.indices.size());
    assert(after.vertices.size()*2<before.vertices.size());
    for(size_t i=0;i<after.indices.size();++i){
        auto a=before.vertices[before.indices[i]],b=after.vertices[after.indices[i]];
        assert(a.x==b.x && a.y==b.y && a.z==b.z);
        assert(a.nx==b.nx && a.ny==b.ny && a.nz==b.nz);
    }
}

// The same easement serves geometry, bogies and the overhead line. A
// ten-car passing train may occupy both the straight and the fan at once.
static void checkRunningLines(){
    for(bool reverse:{false,true}){
        Corridor line;
        line.distance=1600;
        line.tracks=2;
        line.approachLength=240.;
        line.openSpacing=4.4;
        line.returning=reverse;
        line.course={{132,0,0},{320,-.16,.01},{670,.17,-.012},{1100,-.14,.014},{1468,0,0}};
        line.terrain.resize(11);
        line.prepare();
        // Check the shared bogies and individual wheel contacts through
        // the station approaches on both articulated formations.
        checkArticulation(line,Series::VSE);
        checkArticulation(line,Series::LSE);
        V last;
        for(int i=0;i<=1600;i++){
            const auto f=track(i,&line), g=line.otherTrack(i,f);
            const double d=std::min(i,1600-i),gap=line.trackSpacing(i);
            assert(gap>=4.4&&gap<=12.);
            assert(gap==line.trackSpacing(1600-i));
            if(d<=132)assert(gap==12.);
            if(d>=372)assert(gap==4.4);
            assert((g.origin-f.point({0,gap,0})).norm()<1.e-8);
            assert((line.roadside(i).point({0,6,0})-(g.origin+f.origin)*.5).norm()<1.e-8);
            assert(std::abs(g.left.norm()-1)<1.e-7&&std::abs(g.forward.norm()-1)<1.e-7);
            if(i)assert((g.forward-last).norm()<.003);
            last=g.forward;
        }
        // Check the ends and midpoints of every body against the opposite
        // railway. Use two nominally abreast cars on the tight approaches.
        for(int series=0;series<fleetSize;series++){
            const auto spec=ridePreset(Series(series));
            const double length=spec.length();
            for(double s=0;s<=line.distance;s+=5.){
                const auto player=carriage(s,0,spec,0,&line);
                const auto peer=carriage(s,0,spec,0,&line,false,true);
                for(double x:{0.,-.5*length,-length}){
                    const auto left=track(s+x,&line).left;
                    const auto margin=peer.point({x,-spec.halfWidth(),0})-player.point({x,spec.halfWidth(),0});
                    assert(margin.x*left.x+margin.y*left.y>.5);
                }
            }
        }
        // The 500 Series has longer end cars. On the airport express the
        // bogie under the cab sits further in than the one at the gangway.
        // Walk from the lead coupler through both changes of spacing and
        // check the midpoint and direction of every pair independently.
        for(const auto& train:{ridePreset(Series::E233),ridePreset(Series::Jet500),ridePreset(Series::Rapit),
                               ridePreset(Series::GSE),ridePreset(Series::VSE),ridePreset(Series::LSE)}){
            for(bool adjacent:{false,true})for(int direction:{1,-1}){
                for(double head:{238.,345.,1255.,1362.}){
                    double nose=head;
                    for(int i=0;i<train.cars;i++){
                        const auto body=carriage(head,i,train,0.,&line,direction<0,adjacent);
                        const double length=train.length(i);
                        auto axle=[&](double fromNose){
                            const double at=nose-direction*fromNose;
                            const auto rail=track(at,&line);
                            return adjacent?line.otherTrack(at,rail).origin:rail.origin;
                        };
                        const double front=train.truckInset(i,false),rear=length-train.truckInset(i,true);
                        const auto a=axle(front),b=axle(rear);
                        assert((body.point({-(front+rear)*.5,0,0})-(a+b)*.5).norm()<1.e-6);
                        assert((body.forward-(a-b).unit()).norm()<1.e-6);
                        // A passing bogie follows its own sleepers, even
                        // with a different bearing on the player's line.
                        for(int j=0;j<(train.articulated()&&i?1:2);j++){
                            const double x=train.articulated()?jacobs::pivot(train,i,j):passengerTruck(train,i,j).x;
                            const auto pivot=train.articulated()?
                                jacobs::suspension(train,i,j,head,body,&line,direction<0,adjacent):
                                steerTruck(train,i,x,head,body,&line,direction<0,adjacent);
                            const double at=nose+direction*x;
                            auto rail=track(at,&line);
                            if(adjacent)rail=line.otherTrack(at,rail);
                            assert((body.point(pivot.forward)-body.origin-rail.forward*direction).norm()<1.e-6);
                            assert((body.point(pivot.left)-body.origin-rail.left*direction).norm()<1.e-6);
                        }
                        nose-=direction*(length+train.gap());
                    }
                }
            }
        }
        // Both ends of the coupled Max must sample the same railway.
        const auto pair=ridePreset(Series::MaxTwin);
        for(bool back:{false,true})for(double at:{80.,236.,1345.,1520.}){
            const double head=at+(back?-1.:1.)*pair.carOffset(8);
            const auto a=carriage(head,7,pair,0.,&line,back,true);
            const auto b=carriage(head,8,pair,0.,&line,back,true);
            const V tip=a.point({-pair.length(7)+maxRecess,0,1.092});
            assert((tip-b.point({-maxRecess,0,1.092})).norm()<1.e-6);
            assert((tip-line.otherTrack(at,track(at,&line)).origin).norm()<1.2);
        }
        // A short platform may put the transition in a tunnel or on a
        // bridge. Check real wire vertices on both rails over the fan.
        line.course={{132,0,0},{1468,0,0}};
        line.prepare();
        for(auto& cell:line.terrain)cell.contact=Contact::Truss;
        // Follow the six rail heads on a straight section. Each track
        // shares the outer rail, leaving 1067 mm and 1435 mm clear.
        line.panels=true;
        line.terrain[5].bed=Bed::DualGauge;
        line.base=800.;
        const auto shared=buildCorridor(line,5,true);
        const auto& crowns=shared.meshes.at(RailCrown).vertices;
        for(int trackId:{0,1}){
            const double centre=trackId?4.4:0., sign=trackId?-1.:1.;
            for(double gauge:{0.,1.067+.065,1.435+.065}){
                const double y=centre+sign*(gauge-.75);
                for(double edge:{-.023,.023}){
                    assert(std::any_of(crowns.begin(),crowns.end(),[&](const auto& v){
                        return std::abs(v.x-80.)<.001&&std::abs(v.y-y-edge)<.0001&&std::abs(v.z)<.0001;
                    }));
                }
            }
        }
        line.base=160.;
        Model deck;
        formationDeck(deck,line,1);
        for(int i=0;i<160;i+=8)
            for(int side:{-1,1})parapet(deck,line,side,160+i,false);
        checkMesh(deck);
        // Follow both edges of the deck and both inside walls through
        // the taper. No holes in the slab and no walls over the poles.
        const auto& surface=deck.meshes.at(Concrete).vertices;
        for(int i=0;i<=160;i+=8)for(int side:{-1,1}){
            const double offset=side>0?line.trackSpacing(160+i):0.;
            auto present=[&](double y,double z){
                return std::any_of(surface.begin(),surface.end(),[&](const auto& v){
                    return std::abs(v.x-i)<.001&&std::abs(v.y-offset-side*y)<.001&&std::abs(v.z-z)<.001;
                });
            };
            assert(present(5.22,-.76)&&present(5.11,.44));
        }
        for(int code:{0,2}){
            line.terrain[1].structure=code;
            Model m;
            if(code)buildTunnel(m,line,1);
            else buildLineEquipment(m,line,1);
            checkMesh(m);
            const auto& wire=m.meshes.at(Iron).vertices;
            for(int i=0;i<=160;i+=code?8:5){
                for(double y:{0.,line.trackSpacing(160+i)}){
                    bool found=false;
                    for(const auto& v:wire)
                        if(std::abs(v.x-i)<.03&&std::abs(v.y-y)<.03&&std::abs(v.z-5.3)<.03){
                            found=true;
                            break;
                        }
                    assert(found);
                }
            }
        }
    }
    const auto regular=buildFastening(), shared=buildFastening(true);
    checkMesh(shared);
    for(auto surface:{Iron,Seal,Rust,Alloy}){
        const auto& a=regular.meshes.at(surface);
        const auto& b=shared.meshes.at(surface);
        assert(3*a.vertices.size()==2*b.vertices.size());
        assert(3*a.indices.size()==2*b.indices.size());
    }
    for(auto bed:{Bed::Ballast,Bed::Direct,Bed::FlatSlab,Bed::FrameSlab,Bed::Timber,Bed::DualGauge}){
        Model piece;
        supportTie(piece,Frame{},bed);
        if(slab(bed))trackPanel(piece,Frame{},bed==Bed::FrameSlab);
        checkMesh(piece);
        assert(piece.meshes.size()==2&&piece.meshes.count(Iron));
        for(const auto& [_,mesh]:piece.meshes)for(const auto& v:mesh.vertices){
            assert(v.z<=-.17&&v.z>-.44);
            assert(std::abs(v.y)<1.31);
            assert(v.nx*v.nx+v.ny*v.ny+v.nz*v.nz>.99);
        }
    }
}

// The local tracks split from the outside lines after the platform.
// Inspect actual rail and wire vertices at both ends of the route.
static void checkLocalLines(){
    for(bool reverse:{false,true}){
        Corridor line;
        line.distance=1600;
        line.tracks=2;
        line.localPair=true;
        line.returning=reverse;
        line.course={{132,0,0},{1468,0,0}};
        line.terrain.resize(11);
        for(auto& cell:line.terrain)cell.contact=Contact::Truss;
        line.prepare();
        for(int id:{0,9}){
            Model m;
            buildLocalLines(m,line,id,false);
            assert(m.meshes.empty());
        }
        for(int id:{1,8}){
            line.base=160.*id;
            Model part;
            buildLocalLines(part,line,id,false);
            buildLineEquipment(part,line,id);
            checkMesh(part);
            const auto& heads=part.meshes.at(RailCrown).vertices;
            const auto& wires=part.meshes.at(Iron).vertices;
            double prev=0;
            for(int i=0;i<=160;i++){
                const double x=id==1?i:160-i,s=line.base+x;
                const double gap=line.localOffset(s);
                assert(gap==line.localOffset(line.distance-s));
                assert(gap>=prev&&gap-prev<.051);
                if(i==0)assert(gap==0.);
                if(i>=120)assert(gap==4.);
                prev=gap;
                if(i%20||i==0||i==160)continue;
                for(double y:{gap,12.-gap}){
                    for(int d:{-1,1}){
                        const double edge=y+d*(.75+.023);
                        assert(std::any_of(heads.begin(),heads.end(),[&](const auto& v){
                            return std::abs(v.x-x)<.05&&std::abs(v.y-edge)<.002&&std::abs(v.z)<.005;
                        }));
                    }
                    assert(std::any_of(wires.begin(),wires.end(),[&](const auto& v){
                        return std::abs(v.x-x)<.03&&std::abs(v.y-y)<.03&&std::abs(v.z-5.3)<.03;
                    }));
                }
            }
        }
    }
}

// A seven-car Komachi waits on the same physical loop from either
// approach. Check the rail crowns, second wire and all fourteen bogies.
static void checkShidonai(){
    const auto train=ridePreset(Series::E6);
    assert(train.cars==7&&train.trainLength()<240.);
    for(bool reverse:{false,true}){
        Corridor line;
        line.distance=2240;
        line.loop=1360;
        line.returning=reverse;
        line.course={{132,0,0},{2108,0,0}};
        line.terrain.resize(15);
        for(auto& cell:line.terrain)cell.contact=Contact::Bracket;
        line.prepare();
        const double centre=line.chainage(line.loop);
        const double sign=reverse?-1.:1.;
        for(int j=0;j<14;j++){
            line.base=j*160.;
            Model part;
            buildLocalLines(part,line,j,false);
            if(std::abs(line.base+80.-centre)>=320.){
                assert(part.meshes.empty());
                continue;
            }
            buildLineEquipment(part,line,j);
            checkMesh(part);
            const auto& heads=part.meshes.at(RailCrown).vertices;
            const auto& wires=part.meshes.at(Iron).vertices;
            for(int i=20;i<160;i+=20){
                const double s=line.base+i,d=std::abs(s-centre);
                const double gap=line.trackSpacing(s);
                if(d>=240.){assert(gap==0.);continue;}
                if(d<=120.)assert(gap==4.4*sign);
                assert(gap*sign>0.&&gap*sign<=4.4);
                for(double y:{gap-.773,gap+.773})assert(std::any_of(heads.begin(),heads.end(),[&](const auto& v){
                    return std::abs(v.x-i)<.05&&std::abs(v.y-y)<.002&&std::abs(v.z)<.005;
                }));
                assert(std::any_of(wires.begin(),wires.end(),[&](const auto& v){
                    return std::abs(v.x-i)<.03&&std::abs(v.y-gap)<.03&&std::abs(v.z-5.3)<.03;
                }));
            }
        }
        line.base=0;
        line.course={{132,0,0},{1130,.21,-.011},{1460,-.16,-.002},{2108,0,0}};
        line.prepare();
        const double length=train.length(),front=centre-sign*train.trainLength()*.5;
        for(int j=0;j<train.cars;j++){
            const auto car=carriage(front,j,train,0.,&line,!reverse,true);
            const double s=front+sign*(train.carOffset(j)+length*.5);
            for(double x:{train.bogieInset(),length-train.bogieInset()}){
                const auto seat=line.localTrack(s+sign*(x-length*.5),false);
                assert((car.point({-x,0,0})-seat.origin).norm()<.1);
            }
        }
    }
}

// On an old Hanwa ticket a long train can leave a crossing in the part
// where the two tracks converge. Check the real panel edges against
// the rail webs at both ends of the walkway or road, in both directions.
static void checkCrossings(){
    for(int tracks:{1,2})for(bool reverse:{false,true})for(bool foot:{false,true}){
        Corridor line;
        line.distance=1600;
        line.tracks=tracks;
        line.approachLength=240;
        line.openSpacing=tracks==2?4.4:0.;
        line.returning=reverse;
        line.course={{438,0,0},{630,.13,.009},{931,-.12,-.011},{1162,0,0}};
        line.terrain.resize(11);
        const int id=reverse?3:6;
        line.base=160.*id;
        auto& cell=line.terrain[id];
        cell.crossing=reverse?56:104;
        cell.footpath=foot;
        cell.leftBank=cell.rightBank=Land::Grass;
        cell.contact=Contact::Bracket;
        line.prepare();
        Model road;
        buildCrossing(road,line,id);
        checkMesh(road);
        const auto& edge=road.meshes.at(Rubber).vertices;
        assert(edge.size()==size_t(16*tracks));
        const double s=id*160.+cell.crossing;
        for(int d:{-1,1}){
            const double t=s+d*(foot?1.57:3.24);
            const auto f=track(t,&line);
            for(int k=0;k<tracks;k++)for(int sign:{-1,1})for(double gap:{.614,.831}){
                const auto p=f.point({0,k*line.trackSpacing(t)+sign*gap,-.031});
                assert(std::any_of(edge.begin(),edge.end(),[&](const auto& v){
                    return (V{v.x,v.y,v.z}-p).norm()<.0001;
                }));
            }
        }
        // Include the fences and equipment in the second pass.
        auto chunk=buildCorridor(line,id,true);
        checkMesh(chunk);
        const auto mid=track(s,&line);
        for(const auto& v:chunk.meshes.at(Zinc).vertices){
            const auto offset=V{v.x,v.y,v.z}-mid.origin;
            const double x=offset.x*mid.left.y-offset.y*mid.left.x;
            assert(std::abs(x)>(foot?1.57:3.24)||offset.z>5.);
        }
    }
}

// The near face is beside the opposite rail going out, and the
// player's rail on the way back. Include a turn across a cell seam
// while the lines are still closing up after a long departure platform.
static void checkThroughStations(){
    for(bool back:{false,true})for(auto roof:{Canopy::Castle,Canopy::Gorge,Canopy::Relay,Canopy::Temporary}){
        Corridor line;
        line.distance=2240;
        line.tracks=2;
        line.returning=back;
        line.through=ThroughStation{584,776,roof};
        line.course={{438,0,0},{571,.04,0},{799,-.09,0},{1170,.09,.017},{1802,0,0}};
        line.openSpacing=4.6;
        line.approachLength=320;
        line.prepare();
        const auto height=line.point(line.chainage(700)).z;
        int panels=0,parked=0;
        for(int s=0;s<line.distance;s+=8){
            if(!line.through->contains(line.chainage(s+4.)))continue;
            line.base=(s/160)*160.;
            Model platformBay;
            buildThroughStationBay(platformBay,line,s);
            checkMesh(platformBay);
            for(const auto& v:platformBay.meshes.at(Yellow).vertices)
                assert(std::abs(v.z-height-platform)<.0001);
            const bool relay=roof==Canopy::Relay;
            assert(platformBay.meshes.at(Yellow).indices.size()==(relay?12:6));
            assert(platformBay.meshes.count(RailCrown)==size_t(relay));
            const auto f=track(s+4.,&line);
            if(platformBay.meshes.count(Seal)){
                // The first bay of each parked car owns its wheels and
                // both windows. No body or tyre can cross the island edge.
                assert(relay);
                parked++;
                // The taper can change the offset over the length of
                // a car. Measure against both platform chords it spans.
                auto face=[&](double u){
                    return track(u,&line).point({0,back?-10.:line.trackSpacing(u)+10.,0});
                };
                const auto x=back?s+8:s,ds=back?-8:8;
                const auto a=face(x),b=face(x+ds),c=face(x+2*ds);
                auto dot=[](V p,V q){return p.x*q.x+p.y*q.y;};
                for(const auto& v:platformBay.meshes.at(Seal).vertices){
                    const auto offset=V{v.x,v.y,v.z}-b;
                    const auto tangent=dot(offset,c-a)<0.?b-a:c-b;
                    const double gap=dot(offset, V{0,0,1}.cross(tangent.unit()));
                    assert(gap>.25 && gap<3.66);
                }
            }
            for(const auto& [surface,mesh]:platformBay.meshes){
                (void)surface;
                for(const auto& v:mesh.vertices){
                    auto offset=V{v.x,v.y,v.z}-f.origin;
                    const auto side=offset.x*f.left.x+offset.y*f.left.y;
                    const auto rail=back?-side:side-line.trackSpacing(s+4.);
                    assert(rail>1.68);
                    if(offset.z>4.45)assert(rail>5.14);
                }
            }
            panels++;
        }
        assert(panels==24);
        assert(parked==(roof==Canopy::Relay?6:0));
    }
}

// At the distance where a driver first sees the station boards, a thin
// layer over a solid backing flickers. Only the rim can share the face.
static void checkSignCases(){
    Corridor line;
    line.distance=1280;
    line.course={{132,0,0},{1148,0,0}};
    line.prepare();
    for(double end:{0.,line.distance}){
        Model m;
        buildPlatform(m,end,0.,end?Hinode:Midori,&line);
        const auto& mesh=m.meshes.at(Console);
        auto rim=[&](int offset,double y,double z,double depth,double width,double height){
            const V c=track(end+offset,&line).point({0,y,z});
            for(int face:{-1,1}){
                int triangles=0;
                for(size_t i=0;i<mesh.indices.size();i+=3){
                    V mean;
                    bool front=true;
                    for(int k=0;k<3;k++){
                        const auto& v=mesh.vertices[mesh.indices[i+k]];
                        const auto p=V{v.x,v.y,v.z}-c;
                        if(std::abs(p.x-face*depth)>.005)front=false;
                        mean=mean+p*(1./3);
                    }
                    if(!front)continue;
                    assert(std::abs(mean.y)>=width || std::abs(mean.z)>=height);
                    triangles++;
                }
                assert(triangles==8);
            }
        };
        rim(-70,3.90,4.485,.079,1.454,.301); // Timetable
        rim(-61,3.52,4.466,.042,.515,.251); // Exit
        rim(-54,3.90,4.485,.079,1.125,.319); // Station name
    }
}

static void checkRouteScenery(){
    checkSignCases();
    checkThroughStations();
    checkCrossings();
    checkRunningLines();
    checkLocalLines();
    checkShidonai();
    checkTeaRows();
    checkWinterBanks();
    checkWinterTrack();
    checkContactWire();
    checkWaterfront();
    checkSeaWalkway();
    checkGorgeCrossing();
    checkRetainingWall();
    // The water in each rice paddy is level even on a falling curve.
    for(bool back:{false,true}){
        Corridor line;
        line.distance=1920;
        line.tracks=2;
        line.returning=back;
        line.course={{132,0,0},{750,.12,-.024},{1510,-.22,-.019},{1788,0,0}};
        line.terrain.resize(13);
        for(auto& sample:line.terrain)sample.leftBank=sample.rightBank=Land::Paddies;
        line.prepare();
        Model field;
        buildWayside(field,line,back?5:6);
        checkMesh(field);
        const auto& water=field.meshes.at(Water);
        assert(water.indices.size()>=120*6);
        for(size_t j=0;j<water.indices.size();j+=3){
            double z=water.vertices[water.indices[j]].z;
            for(int k=1;k<3;k++)assert(water.vertices[water.indices[j+k]].z==z);
        }
    }
    for(double metres:{1280.,10240.}){
        Corridor out;
        out.distance=metres;
        out.course={{132,0,0},{.37*metres,.22,.016},{.71*metres,-.16,-.018},{metres-132,0,0}};
        out.prepare();
        Corridor back=out;
        back.returning=true;
        back.prepare();
        for(int s=-120;s<=metres+120;++s){
            auto a=out.point(s), b=back.point(metres-s);
            assert((a+b-V{metres,0,2*a.z}).norm()<1.e-8);
            // One 2 m sample either side of each knot participates in
            // Hermite easing. All 130 m inside it must be exactly level.
            if(s<130 || s>=metres-130)assert((out.point(s+1)-a-V{1,0,0}).norm()<1.e-8);
        }
    }
    // Splitting an extended platform across the streaming grid must
    // neither omit nor duplicate a bay, a door marker or an end gate.
    for(int reach:{110,190,318,430}){
        Corridor line;
        line.distance=1920;
        line.tracks=2;
        line.halls={Hall::Branches,Hall::Ironwork};
        line.platformReach=reach;
        line.course={{442,0,0},{940,.18,.01},{1478,0,0}};
        line.prepare();
        Model whole;
        buildPlatform(whole,0.,0.,Midori,&line);
        buildPlatform(whole,line.distance,0.,Hinode,&line);
        size_t total=0;
        for(int j=-3;j<=12;j++){
            Model cell;
            buildPlatformCell(cell,line,j);
            if(cell.meshes.empty())continue;
            checkMesh(cell);
            total+=cell.triangles();
            for(const auto& part:cell.meshes)
                for(const auto& v:part.second.vertices)assert(v.x>=j*160-24 && v.x<=(j+1)*160+24);
        }
        assert(total==whole.triangles());
    }
    assert(stationHall("Kofu")==Hall::Standard);
    assert(stationHall("Shibecha")==Hall::Shelter);
    for(int direction:{-1,1}){
        Model end;
        platformEnd(end,Frame{},direction);
        checkMesh(end);
        for(const auto& part:end.meshes)
            for(const auto& v:part.second.vertices){
                assert(v.y>2.1 && v.y<6.5 && v.z<2.6);
                assert(v.x*direction>-.2 && v.x*direction<3.61);
            }
    }
    for(auto city:{"Tokyo","Osaka","Asahikawa","Sapporo","Kochi","Nagasaki"}){
        auto hall=stationHall(city);
        assert(hall!=Hall::Standard && hall!=Hall::Shelter);
        for(int bay:{0,1,13}){
            Model part;
            hallBay(part,Frame{},hall,bay);
            checkMesh(part);
            for(const auto& surface:part.meshes)
                for(const auto& v:surface.second.vertices){
                    // Inside the fences. All cross members clear even
                    // the tops of the overhead wire supports.
                    assert(v.y>-8.46 && v.y<20.46);
                    assert(v.z>8.36 || v.y<-7.56 || v.y>19.56);
                }
        }
    }
    std::cout<<"Reversed track, flat station throats, platform steps and concourses passed\n";
}
