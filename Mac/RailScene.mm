#import "RailScene.h"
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
    if(s==Board){
        texture(m.diffuse,@"Aobane.png");texture(m.emission,@"Aobane.png");m.emission.intensity=.29;
    }
    if(s==Needles) {
        texture(m.diffuse,@"fir_tree_01_twig_diff_1k.jpg");
        SCNMaterialProperty* mask=[SCNMaterialProperty materialPropertyWithContents:asset(@"fir_tree_01_twig_alpha_1k.jpg")];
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
@implementation RailScene {
    NSMutableArray<SCNMaterial*>* _materials;
    NSMutableArray<SCNNode*>* _cars;
    SCNNode *_door,*_axle,*_needle;
    NSMutableArray<SCNNode*>* _sections;
    int _nose,_count;
    Series _series;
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
    _materials=[NSMutableArray array];_cars=[NSMutableArray array];_sections=[NSMutableArray array];
    for(int k=0;k<Count;k++)[_materials addObject:surface(Surface(k),Spec{})];
    for(int i=-1;i<=8;i++)@autoreleasepool{
        SCNNode *section=[self node:buildLandscape(i)];
        [_sections addObject:section];[_scene.rootNode addChildNode:section];
    }
    [_scene.rootNode addChildNode:[self node:buildStation()]];
    _axle=[self node:buildAxle()];_needle=[self node:buildPointer()];
    [self rebuild:Spec{}];
    return self;
}
- (void)rebuild:(const Spec&)s {
    for(auto materialID:livery)_materials[materialID].diffuse.contents=tint(material(materialID,s).rgb);
    if(_count==s.cars && _nose==s.noseCm && _series==s.series)return;
    _series=s.series;
    _count=s.cars;_nose=s.noseCm;
    for(SCNNode *car in _cars)[car removeFromParentNode];[_cars removeAllObjects];
    [_door removeFromParentNode];[_needle removeFromParentNode];
    _door=[self node:buildDoor(s)];
    SCNNode* coach=nil;
    for(int i=0;i<_count;i++) {
        auto role=!i?Car::Lead:i==_count-1?Car::Tail:Car::Coach;
        SCNNode* car;
        if(role==Car::Coach && coach)car=coach.clone;
        else {
            car=[self node:buildCar(s,role)];
            for(double x:axles(s)){
                SCNNode* wheel=_axle.clone;wheel.name=@"Wheel";wheel.position=pos({x,0,.43});[car addChildNode:wheel];
            }
            if(role==Car::Coach)coach=car;
        }
        if(!i){[car addChildNode:_door];[car addChildNode:_needle];}
        [_cars addObject:car];[_scene.rootNode addChildNode:car];
    }
}
- (void)update:(const Journey&)j {
    [SCNTransaction begin];SCNTransaction.animationDuration=0;
    for(int index=0;index<_count;++index){
        SCNNode* car=_cars[index];car.simdTransform=frameMatrix(carriage(j.run.position,index,j.train));
        for(SCNNode* part in car.childNodes) {
            if([part.name isEqual:@"Wheel"])part.eulerAngles=SCNVector3Make(-j.run.position/.43,0,0);
            if([part.name isEqual:@"Glass"])part.hidden=index==j.interiorCar();
        }
    }
    for(int i=0;i<(int)_sections.count;i++)_sections[i].hidden=std::abs((i-1)*160.+80-j.run.position)>810;
    _needle.position=pos(speedDial(j.train));
    _needle.eulerAngles=SCNVector3Make(0,0,speedAngle(j.run.speed));
    _door.position=pos(doorPosition(j.train,j.run.door));
    auto cam=j.camera();_camera.position=pos(cam.eye);[_camera lookAt:pos(cam.target)];_camera.camera.fieldOfView=cam.fov;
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
