#import "RailScene.h"
#include "Engines.h"
#include <algorithm>
#include <simd/simd.h>
using namespace rail;
static SCNVector3 pos(V v){return SCNVector3Make(-v.y,v.z,-v.x);}
static simd_float4 vec(V v,float w=0){return simd_make_float4(-v.y,v.z,-v.x,w);}
static simd_float4x4 frameMatrix(Frame f) {
    return simd_matrix(-vec(f.left),vec(f.up),-vec(f.forward),vec(f.origin,1));
}
static NSColor* tint(unsigned hex,CGFloat a=1){
    return [NSColor colorWithSRGBRed:(hex>>16)/255. green:((hex>>8)&255)/255. blue:(hex&255)/255. alpha:a];
}
static NSURL* asset(NSString* file){
    return [[NSBundle.mainBundle.resourceURL URLByAppendingPathComponent:@"Art"] URLByAppendingPathComponent:file];
}
static void texture(SCNMaterialProperty* channel,NSString* path){
    channel.contents=asset(path); channel.wrapS=SCNWrapModeRepeat; channel.wrapT=SCNWrapModeRepeat;
    channel.maxAnisotropy=8;channel.mipFilter=SCNFilterModeLinear;
}
static SCNMaterial* surface(Surface s,const Spec& paint) {
    PBR p=material(s,paint);
    SCNMaterial* m=[SCNMaterial material];
    m.name=@(p.name);m.lightingModelName=SCNLightingModelPhysicallyBased;m.doubleSided=YES;
    m.diffuse.contents=tint(p.rgb);m.metalness.contents=@(p.metal);m.roughness.contents=@(p.rough);
    if(p.glow>0){m.emission.contents=tint(p.rgb);m.emission.intensity=p.glow;}
    if(p.alpha<1){m.diffuse.contents=tint(p.rgb,.58);m.transparency=.43;m.blendMode=SCNBlendModeAlpha;m.writesToDepthBuffer=NO;m.transparencyMode=SCNTransparencyModeSingleLayer;}
    if(s==Board || s==Midori || s==Hinode || s==Panel || s==Fixtures){
        NSString* sign=[@(p.name) stringByAppendingString:@".png"];
        texture(m.diffuse,sign);texture(m.emission,sign);m.emission.intensity=.29;
    }
    if(s==Needles || s==Crown || s==Meadow) {
        NSString* atlas=s==Needles?@"fir_tree_01_twig":s==Crown?@"leaves":@"grass_medium_01";
        texture(m.diffuse,[atlas stringByAppendingString:@"_diff_1k.jpg"]);
        SCNMaterialProperty* mask=[SCNMaterialProperty materialPropertyWithContents:asset([atlas stringByAppendingString:@"_alpha_1k.jpg"])];
        [m setValue:mask forKey:@"branchMask"];
        m.shaderModifiers=@{SCNShaderModifierEntryPointSurface:
            @"#pragma arguments\ntexture2d<float> branchMask;\n#pragma body\n"
             "constexpr sampler needleSampler(filter::linear, mip_filter::linear);\n"
             "if (branchMask.sample(needleSampler, _surface.diffuseTexcoord).r < 0.28) discard_fragment();"};
    }
    if(*p.map){
        NSString* prefix=@(p.map);
        texture(m.diffuse,[prefix stringByAppendingString:@"_diff_1k.jpg"]);
        texture(m.normal,[prefix stringByAppendingString:@"_nor_gl_1k.jpg"]);
        texture(m.roughness,[prefix stringByAppendingString:@"_rough_1k.jpg"]);
    }
    return m;
}
@interface RollingStock:NSObject {
@public
    NSMutableArray<SCNNode*>* cars;
    SCNNode *needle,*rearNeedle;
    Spec spec;
    std::vector<std::vector<Mechanism>> gear;
    SCNParticleSystem* vapor;
}
@end
@implementation RollingStock
@end

@implementation RailScene {
    NSMutableArray<SCNMaterial*>* _materials;
    RollingStock* _prototype;
    NSMutableArray<RollingStock*>* _fleet;
    SCNNode* _axle;
    SCNNode* _plainAxle;
    NSMutableArray<SCNNode*>* _sections;
    SCNNode* _track[maxServices][lineSections];
    int _lines,_districts[2];
}
- (SCNNode*)node:(const Model&)model {
    SCNNode* node=[SCNNode node];
    for(auto& pair:model.meshes) {
        auto& mesh=pair.second;
        if(mesh.vertices.empty())continue;
        NSMutableData *data=[NSMutableData dataWithLength:mesh.vertices.size()*sizeof(Vertex)];
        Vertex* write=(Vertex*)data.mutableBytes;
        for(Vertex v:mesh.vertices)*write++={-v.y,v.z,-v.x,-v.ny,v.nz,-v.nx,v.u,v.v};
        auto make=[&](SCNGeometrySourceSemantic semantic,int count,int offset){
            return [SCNGeometrySource geometrySourceWithData:data semantic:semantic vectorCount:mesh.vertices.size()
                floatComponents:YES componentsPerVector:count bytesPerComponent:4 dataOffset:offset dataStride:sizeof(Vertex)];
        };
        NSArray *sources=@[make(SCNGeometrySourceSemanticVertex,3,0),make(SCNGeometrySourceSemanticNormal,3,12),
                           make(SCNGeometrySourceSemanticTexcoord,2,24)];
        NSData* indices=[NSData dataWithBytes:mesh.indices.data() length:mesh.indices.size()*4];
        SCNGeometryElement* element=[SCNGeometryElement geometryElementWithData:indices primitiveType:SCNGeometryPrimitiveTypeTriangles
            primitiveCount:mesh.indices.size()/3 bytesPerIndex:4];
        SCNGeometry* geometry=[SCNGeometry geometryWithSources:sources elements:@[element]];
        geometry.firstMaterial=_materials[pair.first];
        SCNNode *part=[SCNNode nodeWithGeometry:geometry];
        if(pair.first==Glazing){part.name=@"Glass";part.castsShadow=NO;part.renderingOrder=12;}
        [node addChildNode:part];
    }
    return node;
}
- (instancetype)init {
    if(!(self=[super init]))return nil;
    _scene=[SCNScene scene];_camera=[SCNNode node];_camera.camera=[SCNCamera camera];
    SCNCamera *lens=_camera.camera;
    lens.zNear=.035;lens.zFar=1800;lens.projectionDirection=SCNCameraProjectionDirectionHorizontal;
    lens.wantsHDR=YES;lens.wantsExposureAdaptation=NO;lens.exposureOffset=-.6;
    lens.bloomIntensity=.16;lens.bloomThreshold=1.22;lens.bloomBlurRadius=6;
    lens.screenSpaceAmbientOcclusionIntensity=.63;lens.screenSpaceAmbientOcclusionRadius=.43;
    lens.screenSpaceAmbientOcclusionBias=.024;
    [_scene.rootNode addChildNode:_camera];
    _scene.background.contents=asset(@"sky.hdr");
    _scene.lightingEnvironment.contents=asset(@"sky.hdr");_scene.lightingEnvironment.intensity=1.05;
    _scene.fogStartDistance=95;_scene.fogEndDistance=760;_scene.fogColor=tint(0xc5d6e3);
    SCNNode *sun=[SCNNode node];sun.light=[SCNLight light];sun.light.type=SCNLightTypeDirectional;
    sun.light.intensity=1450;sun.light.temperature=5250;sun.light.castsShadow=YES;
    sun.light.shadowMode=SCNShadowModeForward;sun.light.shadowMapSize=CGSizeMake(4096,4096);
    sun.light.shadowRadius=3;sun.light.shadowSampleCount=12;sun.light.shadowBias=.018;
    sun.light.shadowCascadeCount=3;sun.light.maximumShadowDistance=126;
    sun.light.automaticallyAdjustsShadowProjection=YES;sun.position=pos({50,26,55});[sun lookAt:pos({})];
    [_scene.rootNode addChildNode:sun];
    _materials=[NSMutableArray array];_fleet=[NSMutableArray array];_sections=[NSMutableArray array];
    for(int k=0;k<Count;k++)[_materials addObject:surface(Surface(k),Spec{})];
    for(int i=-1;i<=8;i++)@autoreleasepool{
        SCNNode *section=[self node:buildLandscape(i)];
        [_sections addObject:section];[_scene.rootNode addChildNode:section];
    }
    [_scene.rootNode addChildNode:[self node:buildStation()]];
    _axle=[self node:buildAxle()];
    _plainAxle=[self node:buildAxle(WheelCentre::Plain)];
    [self rebuild:Spec{}];
    return self;
}
- (RollingStock*)assemble:(const Spec&)s {
    RollingStock* train=[RollingStock new];
    train->spec=s;train->cars=[NSMutableArray array];
    train->gear.resize(s.cars);
    train->needle=[self node:buildPointer(s)];
    train->rearNeedle=[train->needle clone];
    train->needle.position=pos(pointerPosition(s,0));
    train->rearNeedle.position=pos(pointerPosition(s,0,true));
    SCNNode* coaches[2]={nil,nil};
    for(int i=0;i<s.cars;i++) {
        auto role=!i?Car::Lead:i==s.cars-1?Car::Tail:Car::Coach;
        const bool collector=collectorOn(s,i);
        SCNNode* car;
        train->gear[i]=mechanism(s,role,i);
        if(role==Car::Coach && coaches[collector] && !rowByCar(s) && !s.eastI() && !yamanote(s))car=coaches[collector].clone;
        else {
            Doors doors;
            car=[self node:buildCar(s,role,{.collector=collector,.doors=&doors,.movingHandle=true,
                                         .carIndex=i,.separatePanels=hasTestPanels(s)})];
            for(int j=0;j<controllerCount(s,role);j++){
                SCNNode* handle=[self node:masterHandle(s,j)];
                handle.name=j==0?@"MasterHandle":@"BrakeHandle";
                handle.simdTransform=frameMatrix(handleFrame(s,Motion{},role==Car::Tail,j));
                [car addChildNode:handle];
            }
            for(int j=0;j<doorGroups(s,role,i);j++){
                SCNNode* panel=[self node:doors[j]];
                panel.name=@"Door";[car addChildNode:panel];
            }
            if(s.mini()){
                SCNNode* step=[self node:platformStep()];
                step.name=@"PlatformStep";
                step.position=pos(stepPosition(s,i,0));
                [car addChildNode:step];
            }
            if(buffetCar(s,i)){
                SCNNode* dial=[self node:buffetPointer()];
                dial.name=@"BuffetDial";
                dial.simdTransform=frameMatrix(buffetSpeed(0));
                [car addChildNode:dial];
            }
            for(auto& piece:train->gear[i]){
                SCNNode* wheel;
                if(piece.kind==Part::Axle && piece.radius==.43)
                    wheel=piece.centre==WheelCentre::Disc?_axle.clone:_plainAxle.clone;
                else wheel=[self node:piece.mesh()];
                wheel.name=@"Wheel";[car addChildNode:wheel];
            }
            if(s.steam() && !i){
                SCNNode* stack=[SCNNode node];stack.position=pos({-2.28,0,4.23});
                SCNParticleSystem* puff=[SCNParticleSystem particleSystem];
                NSImage* cloud=[[NSImage alloc]initWithSize:NSMakeSize(64,64)];
                [cloud lockFocus];
                NSGradient* falloff=[[NSGradient alloc]initWithStartingColor:NSColor.whiteColor endingColor:[NSColor.whiteColor colorWithAlphaComponent:0]];
                [falloff drawFromCenter:NSMakePoint(32,32) radius:0 toCenter:NSMakePoint(32,32) radius:32 options:0];
                [cloud unlockFocus];puff.particleImage=cloud;
                puff.loops=YES;puff.emissionDuration=1;puff.birthRate=17;puff.particleLifeSpan=1.68;
                puff.particleVelocity=3.5;puff.particleVelocityVariation=.81;puff.spreadingAngle=17;
                puff.emittingDirection=SCNVector3Make(0,1,0);puff.particleSize=1.65;puff.particleSizeVariation=.71;
                puff.particleColor=[tint(0xc2c3bf) colorWithAlphaComponent:.245];
                puff.blendMode=SCNParticleBlendModeAlpha;puff.local=NO;
                [stack addParticleSystem:puff];[car addChildNode:stack];train->vapor=puff;
            }
            if(role==Car::Coach)coaches[collector]=hasTestPanels(s)?car.clone:car;
        }
        if(hasTestPanels(s) && role==Car::Coach)
            [car addChildNode:[self node:trialPanels(s,trialPanel(s,i))]];
        if(!i)[car addChildNode:train->needle];
        if(role==Car::Tail)[car addChildNode:train->rearNeedle];
        [train->cars addObject:car];[_scene.rootNode addChildNode:car];
    }
    return train;
}
- (void)rebuild:(const Spec&)s {
    if(_prototype && _prototype->spec==s)return;
    for(auto materialID:livery)_materials[materialID].diffuse.contents=tint(material(materialID,s).rgb);
    if(_prototype){
        auto& old=_prototype->spec;
        if(old.cars==s.cars && old.noseCm==s.noseCm && old.series==s.series){old=s;return;}
        for(SCNNode *car in _prototype->cars)[car removeFromParentNode];
    }
    _prototype=[self assemble:s];
}
- (void)moveTrain:(RollingStock*)train motion:(const Motion&)run offset:(double)offset inside:(int)inside {
    for(int index=0;index<train->spec.cars;++index){
        SCNNode* car=train->cars[index];
        car.simdTransform=frameMatrix(carriage(run.position,index,train->spec,offset));
        size_t partIndex=0;
        int doorIndex=0;
        for(SCNNode* part in car.childNodes) {
            if([part.name isEqual:@"Wheel"])part.simdTransform=frameMatrix(train->gear[index][partIndex++].pose(run.position));
            if([part.name isEqual:@"Door"])
                part.position=pos(doorPosition(train->spec,run.door,doorIndex++,roleOf(train->spec,index),index));
            if([part.name isEqual:@"PlatformStep"])
                part.position=pos(stepPosition(train->spec,index,run.door));
            if([part.name isEqual:@"MasterHandle"])
                part.simdTransform=frameMatrix(handleFrame(train->spec,run,index!=0));
            if([part.name isEqual:@"BrakeHandle"])
                part.simdTransform=frameMatrix(handleFrame(train->spec,run,index!=0,1));
            if([part.name isEqual:@"BuffetDial"])
                part.simdTransform=frameMatrix(buffetSpeed(run.speed));
            if([part.name isEqual:@"Glass"])part.hidden=index==inside;
        }
    }
    if(train->vapor){
        double phase=run.position*4/steamLayout(train->spec.series).radius;
        train->vapor.birthRate=12+std::min(1.,run.speed*.84)*(32+19*std::cos(phase));
    }
    if(linearSpeedometer(train->spec)){
        train->needle.position=pos(pointerPosition(train->spec,run.speed));
        train->rearNeedle.position=pos(pointerPosition(train->spec,run.speed,true));
    }
    train->needle.eulerAngles=SCNVector3Make(0,0,speedAngle(run.speed,train->spec));
    train->rearNeedle.eulerAngles=SCNVector3Make(0,rail::pi,-speedAngle(run.speed,train->spec));
}
- (void)look:(Camera)cam {
    for(int i=0;i<(int)_sections.count;i++)_sections[i].hidden=std::abs((i-1)*160.+80-cam.eye.x)>810;
    _camera.position=pos(cam.eye);[_camera lookAt:pos(cam.target) up:pos(cam.up) localFront:SCNVector3Make(0,0,-1)];_camera.camera.fieldOfView=cam.fov;
}
- (void)update:(const Journey&)j {
    [SCNTransaction begin];SCNTransaction.animationDuration=0;
    [self moveTrain:_prototype motion:j.displayMotion() offset:j.offset inside:j.interiorCar()];
    [self look:j.camera()];
    [SCNTransaction commit];
}
- (void)displayWorld:(const Play&)play {
    [SCNTransaction begin];SCNTransaction.animationDuration=0;
    auto& c=play.company;
    auto& j=play.workshop();
    [self rebuild:j.train];
    [self moveTrain:_prototype motion:j.displayMotion() offset:0 inside:play.office||play.visiting()?-1:j.interiorCar()];
    for(int i=0;i<2;i++)while(_districts[i]<=c.towns[i].level())
        [_scene.rootNode addChildNode:[self node:buildDistrict(i,_districts[i]++)]];
    while(_lines<c.slots()){
        for(int section=0;section<lineSections;section++){
            _track[_lines][section]=[self node:buildServiceSection(_lines,section)];
            [_scene.rootNode addChildNode:_track[_lines][section]];
        }
        ++_lines;
    }
    auto camera=play.camera();
    for(int i=0;i<_lines;i++)for(int k=0;k<lineSections;k++)
        _track[i][k].hidden=std::abs(60+360*k-camera.eye.x)>950;
    for(int i=0;i<c.count;i++){
        auto& t=c.trains[i];
        if(i==(int)_fleet.count || _fleet[i]->spec!=t.design){
            // Freeze this order's finish. Subsequent edits only tint the prototype.
            auto original=_materials;_materials=[original mutableCopy];
            for(auto id:livery)_materials[id]=surface(id,t.design);
            if(i<(int)_fleet.count)
                for(SCNNode* car in _fleet[i]->cars)[car removeFromParentNode];
            _fleet[i]=[self assemble:t.design];
            _materials=original;
        }
        bool distant=std::abs(t.run.position-50-camera.eye.x)>820;
        for(SCNNode* car in _fleet[i]->cars)car.hidden=distant;
        if(!distant)[self moveTrain:_fleet[i] motion:c.displayMotion(i) offset:serviceOffset(i) inside:play.active==i?play.game.interiorCar():-1];
    }
    [self look:camera];
    [SCNTransaction commit];
}
- (void)capture:(NSString*)folder {
    SCNRenderer* renderer=[SCNRenderer rendererWithDevice:MTLCreateSystemDefaultDevice() options:nil];
    renderer.scene=_scene;renderer.pointOfView=_camera;
    [[NSFileManager defaultManager] createDirectoryAtPath:folder withIntermediateDirectories:YES attributes:nil error:nil];
    Journey j;
    auto shot=[&](NSString *name){
        [self update:j];[SCNTransaction flush];
        NSImage* result;
        double start=CACurrentMediaTime();
        for(int i=0;i<3;i++) @autoreleasepool {
            result=[renderer snapshotAtTime:j.time+i*.016 withSize:CGSizeMake(1600,900) antialiasingMode:SCNAntialiasingModeMultisampling4X];
        }
        NSData* data=[[[NSBitmapImageRep alloc]initWithData:result.TIFFRepresentation] representationUsingType:NSBitmapImageFileTypePNG properties:@{}];
        NSString *file=[folder stringByAppendingPathComponent:[name stringByAppendingPathExtension:@"png"]];
        if(![data writeToFile:file atomically:YES])abort();
        NSLog(@"%@ • three snapshots plus PNG %.0f ms",name,1000*(CACurrentMediaTime()-start));
    };
    if(getenv("RAIL_FLEET")){
        for(int i=0;i<fleetSize;i++)@autoreleasepool{
            if(const char* select=getenv("RAIL_ONLY");select && std::string_view(select)!=fleet[i].code)continue;
            j=Journey{};j.train=preset(Series(i));j.run.open=false;j.run.door=0;
            [self rebuild:j.train];
            // Scout a fixed spot between overhead gantries on the test line.
            j.run.position=170;
            j.change(View::Chase);
            auto name=@(j.train.type().code);
            [self update:j];
            Frame f=carriage(j.run.position,0,j.train);
            bool flat=j.train.conventional();
            _camera.position=pos(f.point({flat?7.:10.,flat?7.9:8.72,flat?2.59:2.27}));
            [_camera lookAt:pos(f.point({flat?-3.2:-5.6,0,1.85}))];
            _camera.camera.fieldOfView=flat?53:47;
            if(j.train.locomotive()){
                _camera.position=pos(f.point({6.85,14.31,2.96}));
                [_camera lookAt:pos(f.point({-7.15,0,1.982})) up:SCNVector3Make(0,1,0) localFront:SCNVector3Make(0,0,-1)];
                _camera.camera.fieldOfView=56;
            }
            [SCNTransaction flush];
            if(getenv("RAIL_CARDS")){
                NSImage* card=[renderer snapshotAtTime:i withSize:CGSizeMake(512,288) antialiasingMode:SCNAntialiasingModeMultisampling4X];
                NSData* jpeg=[[[NSBitmapImageRep alloc]initWithData:card.TIFFRepresentation] representationUsingType:NSBitmapImageFileTypeJPEG properties:@{NSImageCompressionFactor:@.92}];
                if(![jpeg writeToFile:[folder stringByAppendingPathComponent:[name stringByAppendingPathExtension:@"jpg"]] atomically:YES])abort();
                continue;
            }
            NSImage* result=[renderer snapshotAtTime:i withSize:CGSizeMake(1440,810) antialiasingMode:SCNAntialiasingModeMultisampling4X];
            NSData* data=[[[NSBitmapImageRep alloc]initWithData:result.TIFFRepresentation] representationUsingType:NSBitmapImageFileTypePNG properties:@{}];
            if(![data writeToFile:[folder stringByAppendingPathComponent:[name stringByAppendingPathExtension:@"png"]] atomically:YES])abort();
            j.onboard=true;j.change(View::Driver);shot([name stringByAppendingString:@"-cab"]);
            if(j.train.splitLevel()){
                j.change(View::Seat);shot([name stringByAppendingString:@"-upper"]);
                j.change(View::Seat);shot([name stringByAppendingString:@"-lower"]);
            }
            if(j.train.commuter()){j.change(View::Walk);j.look(rail::pi,0);shot([name stringByAppendingString:@"-aisle"]);}
        }
        return;
    }
    shot(@"platform");j.change(View::Design);shot(@"design");
    j.change(View::Walk);j.action();
    for(int t=0;t<420;t++)j.tick(1./60,{});
    j.action();j.run.automatic=true;
    while(j.run.position<186 && j.time<60)j.tick(1./60,{});
    shot(@"cab");
    j.change(View::Walk);j.look(rail::pi,0);shot(@"aisle");
    j.change(View::Trackside);shot(@"trackside");j.change(View::Seat);shot(@"seat");j.change(View::Chase);shot(@"line");
    j.train.paint=Finish::Blue;j.train.noseCm=1450;[self rebuild:j.train];shot(@"custom");
}
@end
