#import "RailScene.h"
#include <algorithm>
using namespace rail;

void profileScene(RailScene* stage){
    id<MTLDevice> device=MTLCreateSystemDefaultDevice();
    id<MTLCommandQueue> queue=device.newCommandQueue;
    SCNRenderer* renderer=[SCNRenderer rendererWithDevice:device options:nil];
    renderer.scene=stage.scene;renderer.pointOfView=stage.camera;
    auto attachment=[&](MTLPixelFormat format) {
        MTLTextureDescriptor* texture=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:format width:2560 height:1440 mipmapped:NO];
        texture.storageMode=MTLStorageModePrivate;texture.usage=MTLTextureUsageRenderTarget|MTLTextureUsageShaderRead;
        return [device newTextureWithDescriptor:texture];
    };
    MTLRenderPassDescriptor* pass=[MTLRenderPassDescriptor renderPassDescriptor];
    auto color=pass.colorAttachments[0];color.texture=attachment(MTLPixelFormatBGRA8Unorm_sRGB);
    color.loadAction=MTLLoadActionClear;color.storeAction=MTLStoreActionStore;
    pass.depthAttachment.texture=attachment(MTLPixelFormatDepth32Float_Stencil8);
    pass.stencilAttachment.texture=pass.depthAttachment.texture;
    pass.depthAttachment.loadAction=MTLLoadActionClear;pass.depthAttachment.clearDepth=1.;
    pass.stencilAttachment.loadAction=MTLLoadActionClear;
    Play play;auto& game=play.game;int index=0;
    bool mixed=getenv("RAIL_MIXED")!=nullptr;
    if(mixed){game.train=preset(Series::D51);[stage rebuild:game.train];}
    for(auto view:{View::Walk,View::Driver,View::Chase,View::Design}){
        std::vector<double> gpu,wall;
        bool company=view==View::Design;
        if(company){
            game.home();play.company.connect();play.company.rate=3;
            auto lineup=mixed?std::array{Series::D51,Series::E8,Series::EH500}:
                std::array{Series::E235,Series::MaxE4,Series::E5};
            for(auto id:lineup){
                for(int k=0;k<500 && play.company.cash()<play.company.price(preset(id));k++)play.tick(.1,{});
                if(!play.company.order(preset(id)))abort();
                for(int j=0;j<100;j++)play.tick(.1,{});
            }
            play.company.rate=1;
        }else if(view!=View::Walk){
            game.onboard=true;game.foot={game.train.door(),0,platform};
            game.run={30,270,0,0,false,true}; game.change(view);
        }
        for(int i=0;i<100;i++)@autoreleasepool{
            auto start=CACurrentMediaTime();
            if(company){play.tick(1./60,{});[stage displayWorld:play];}
            else {game.tick(1./60,{});[stage update:game];}
            [SCNTransaction flush];id<MTLCommandBuffer> buffer=[queue commandBuffer];
            [renderer renderAtTime:index++/60. viewport:CGRectMake(0,0,2560,1440) commandBuffer:buffer passDescriptor:pass];
            [buffer commit];[buffer waitUntilCompleted];
            if(buffer.error){NSLog(@"%@",buffer.error);abort();}
            if(i<10)continue;
            gpu.push_back((buffer.GPUEndTime-buffer.GPUStartTime)*1000);
            wall.push_back((CACurrentMediaTime()-start)*1000);
        }
        std::sort(gpu.begin(),gpu.end());std::sort(wall.begin(),wall.end());
        NSLog(@"%s %s 2560x1440 GPU p50 %.2f p95 %.2f ms, serial frame p50 %.2f p95 %.2f ms",
              device.name.UTF8String,company?(mixed?"Mixed fleet":"Company"):view==View::Walk?"Platform":view==View::Driver?"Cab":"Chase",gpu[45],gpu[85],wall[45],wall[85]);
    }
}
