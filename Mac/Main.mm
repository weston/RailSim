#import "RailScene.h"
#import <GameController/GameController.h>
#import <AVFoundation/AVFoundation.h>
#include "Studio.h"
#include "SketchPad.h"
#include "Sound.h"
#include <atomic>
#include <memory>
using namespace rail;

static NSColor* color(unsigned hex,CGFloat a=1){
    return [NSColor colorWithSRGBRed:(hex>>16)/255. green:((hex>>8)&255)/255. blue:(hex&255)/255. alpha:a];
}
static NSTextField* label(NSView* parent,NSRect rect,NSString* text,double size,unsigned rgb=0xf5f9fc){
    NSTextField* field=[NSTextField labelWithString:text];
    field.font=[NSFont systemFontOfSize:size weight:NSFontWeightMedium];field.textColor=color(rgb);
    field.frame=rect;[parent addSubview:field];return field;
}
static NSView* panel(NSView* parent,NSRect frame){
    NSView* v=[[NSView alloc]initWithFrame:frame];v.wantsLayer=YES;
    v.layer.backgroundColor=color(0x0a1824,.94).CGColor;v.layer.cornerRadius=18;
    v.layer.borderColor=color(0xffffff,.13).CGColor;v.layer.borderWidth=1;
    [parent addSubview:v];return v;
}
static NSButton* button(NSView* parent,int tag,NSString* title,NSRect rect,id target,BOOL primary=NO) {
    NSButton* b=[NSButton buttonWithTitle:title target:target action:@selector(press:)];
    b.bordered=NO;b.wantsLayer=YES;b.layer.cornerRadius=10;b.tag=tag;b.frame=rect;
    b.layer.backgroundColor=color(primary?0x70e8c6:0x293946).CGColor;
    b.contentTintColor=color(primary?0x092820:0xffffff); b.font=[NSFont systemFontOfSize:15 weight:NSFontWeightSemibold];
    [parent addSubview:b];return b;
}
static NSString* fileFor(int slot){
    if(getenv("RAIL_SMOKE"))return [NSString stringWithFormat:@"BuildLocal/test-slot-%d.json",slot];
    NSURL* base=[NSFileManager.defaultManager URLsForDirectory:NSApplicationSupportDirectory inDomains:NSUserDomainMask].firstObject;
    NSString* dir=[base.path stringByAppendingPathComponent:@"DreamRail"];
    [NSFileManager.defaultManager createDirectoryAtPath:dir withIntermediateDirectories:YES attributes:nil error:nil];
    return [dir stringByAppendingPathComponent:[NSString stringWithFormat:@"train-%d.json",slot]];
}
@interface DrawingPad:NSView {
@public
    SketchPad ink;
}
@end
@implementation DrawingPad
- (BOOL)isFlipped{return YES;}
- (void)drawRect:(NSRect)dirty{
    [NSColor.whiteColor setFill];NSRectFill(self.bounds);
    if(ink.lines.empty()){
        [@"Draw the side of your train. Put the nose on the right  →"
            drawAtPoint:NSMakePoint(120,119) withAttributes:@{NSFontAttributeName:[NSFont systemFontOfSize:21],NSForegroundColorAttributeName:color(0x738799)}];
    }
    NSBezierPath* path=[NSBezierPath bezierPath];path.lineCapStyle=NSLineCapStyleRound;path.lineWidth=6;
    for(const auto& line:ink.lines){
        [path moveToPoint:NSMakePoint(line.x0,line.y0)];
        [path lineToPoint:NSMakePoint(line.x1,line.y1)];
    }
    [color(colors[int(ink.brush)]) setStroke];[path stroke];
}
- (void)mouseDown:(NSEvent*)e {ink.lift();[self mouseDragged:e];}
- (void)mouseDragged:(NSEvent*)e {
    NSPoint p=[self convertPoint:e.locationInWindow fromView:nil];ink.draw(int(p.x),int(p.y));self.needsDisplay=YES;
}
- (void)mouseUp:(NSEvent*)e {ink.lift();}
@end
struct Mixer {std::atomic<Series> series{Series::E5};std::atomic<double> speed{0};std::atomic<bool> horn{false};Sound engine;};
@interface Player : SCNView <NSTextFieldDelegate>
- (instancetype)initWithRail:(RailScene*)scene;
- (void)frameTick;
- (void)command:(int)tag;
@end
@implementation Player {
    Studio _studio;
    RailScene* _rail;
    bool _keys[256],_lastPad[10],_fromPlatform;
    double _last,_profileTime;
    int _frames,_slot;
    DrawingPad* _pad;
    NSView *_sheet,*_gallery;
    NSButton* _choose;
    NSView *_bar,*_studioPanel,*_badge;
    NSTextField *_info,*_hint,*_description,*_tip,*_name;
    NSButton *_power,*_brake,*_horn,*_windowSeat,*_create,*_action,*_auto,*_paint,*_nose,*_cars,*_speed,*_file;
    AVAudioEngine* _audio;
    std::shared_ptr<Mixer> _mixer;
}
- (BOOL)acceptsFirstResponder{return YES;}
- (void)startAudio{
    _audio=[AVAudioEngine new];_mixer=std::make_shared<Mixer>();
    auto mixer=_mixer;
    AVAudioFormat* format=[[AVAudioFormat alloc]initStandardFormatWithSampleRate:48000 channels:1];
    AVAudioSourceNode* node=[[AVAudioSourceNode alloc]initWithFormat:format renderBlock:^OSStatus(BOOL*,const AudioTimeStamp*,AVAudioFrameCount count,AudioBufferList* buffers){
        float* output=(float*)buffers->mBuffers[0].mData;
        double speed=mixer->speed.load();auto series=mixer->series.load();bool horn=mixer->horn.load();
        for(unsigned i=0;i<count;++i)output[i]=mixer->engine.sample(48000,speed,horn,series);
        return noErr;
    }];
    [_audio attachNode:node];[_audio connect:node to:_audio.mainMixerNode format:format];
    NSError* error=nil;if(![_audio startAndReturnError:&error])NSLog(@"Audio unavailable %@",error);
}
- (instancetype)initWithRail:(RailScene*)scene {
    if(!(self=[super initWithFrame:NSMakeRect(0,0,1440,810) options:@{SCNPreferredRenderingAPIKey:@(SCNRenderingAPIMetal)}]))return nil;
    _rail=scene;self.scene=scene.scene;self.pointOfView=scene.camera;self.preferredFramesPerSecond=60;
    self.antialiasingMode=SCNAntialiasingModeMultisampling2X;self.playing=YES;
    self.autoresizingMask=NSViewWidthSizable|NSViewHeightSizable;
    _slot=std::clamp(int([NSUserDefaults.standardUserDefaults integerForKey:@"slot"]),1,3);
    _badge=panel(self,NSMakeRect(24,717,280,68));_badge.autoresizingMask=NSViewMaxXMargin|NSViewMinYMargin;
    _name=label(_badge,NSMakeRect(18,37,248,18),@"D R E A M R A I L    /    AOBANE",12,0x72dfc0);
    _info=label(_badge,NSMakeRect(18,10,248,25),@"",18);
    _bar=panel(self,NSMakeRect(720-434,24,868,112));_bar.autoresizingMask=NSViewMinXMargin|NSViewMaxXMargin|NSViewMaxYMargin;
    _hint=label(_bar,NSMakeRect(18,73,836,21),@"",15);
    _action=button(_bar,1,@"Board",NSMakeRect(14,14,132,46),self,YES);
    _create=button(_bar,2,@"Create a train",NSMakeRect(155,14,145,46),self);
    button(_bar,3,@"Doors",NSMakeRect(309,14,90,46),self);
    _windowSeat=button(_bar,4,@"Window",NSMakeRect(408,14,104,46),self);
    button(_bar,5,@"Outside",NSMakeRect(521,14,104,46),self);
    _auto=button(_bar,6,@"Auto",NSMakeRect(634,14,100,46),self);
    button(_bar,7,@"Return",NSMakeRect(743,14,111,46),self);
    _power=button(_bar,26,@"Power ↑",NSMakeRect(558,67,93,34),self,YES);
    _brake=button(_bar,27,@"Brake ↓",NSMakeRect(659,67,94,34),self);
    _horn=button(_bar,28,@"Horn",NSMakeRect(761,67,93,34),self);
    _brake.layer.backgroundColor=color(0x9e402f).CGColor;
    _studioPanel=panel(self,NSMakeRect(720-434,24,868,220));
    _studioPanel.autoresizingMask=_bar.autoresizingMask;
    button(_studioPanel,29,@"‹",NSMakeRect(18,169,39,37),self);
    _choose=button(_studioPanel,31,@"Models",NSMakeRect(64,169,211,37),self,YES);
    button(_studioPanel,30,@"›",NSMakeRect(282,169,39,37),self);
    _tip=label(_studioPanel,NSMakeRect(338,177,512,21),@"",14,0x87eacc);
    _description=[[NSTextField alloc]initWithFrame:NSMakeRect(18,121,474,37)];
    _description.placeholderString=@"A blue bullet train with a really long nose";
    _description.font=[NSFont systemFontOfSize:18];_description.bezelStyle=NSTextFieldRoundedBezel;
    _description.target=self;_description.action=@selector(press:);_description.tag=10;_description.delegate=self;
    [_studioPanel addSubview:_description];
    button(_studioPanel,10,@"Preview",NSMakeRect(502,121,105,38),self);
    button(_studioPanel,11,@"Photo…",NSMakeRect(617,121,103,38),self);
    button(_studioPanel,22,@"Draw",NSMakeRect(730,121,120,38),self,YES);
    _paint=button(_studioPanel,12,@"",NSMakeRect(18,69,137,40),self);
    _nose=button(_studioPanel,13,@"",NSMakeRect(165,69,158,40),self);
    _cars=button(_studioPanel,14,@"",NSMakeRect(333,69,118,40),self);
    _speed=button(_studioPanel,15,@"",NSMakeRect(461,69,131,40),self);
    button(_studioPanel,16,@"Undo",NSMakeRect(602,69,118,40),self);
    button(_studioPanel,17,@"Redo",NSMakeRect(730,69,120,40),self);
    _file=button(_studioPanel,18,@"",NSMakeRect(18,16,147,40),self);
    button(_studioPanel,19,@"Load train",NSMakeRect(175,16,125,40),self);
    button(_studioPanel,32,@"Try train",NSMakeRect(333,16,167,40),self,YES);
    button(_studioPanel,20,@"Cancel",NSMakeRect(534,16,116,40),self);
    button(_studioPanel,21,@"Save & build",NSMakeRect(660,16,190,40),self,YES);
    _studioPanel.hidden=YES;
    _sheet=panel(self,NSMakeRect(320,214,800,382));
    _sheet.autoresizingMask=NSViewMinXMargin|NSViewMaxXMargin|NSViewMinYMargin|NSViewMaxYMargin;
    label(_sheet,NSMakeRect(18,341,756,25),@"Draw one train facing right",18);
    _pad=[[DrawingPad alloc]initWithFrame:NSMakeRect(16,57,768,274)];[_sheet addSubview:_pad];
    button(_sheet,23,@"Clear",NSMakeRect(16,10,100,37),self);
    button(_sheet,24,@"Back",NSMakeRect(482,10,103,37),self);
    button(_sheet,25,@"Preview my train",NSMakeRect(595,10,189,37),self,YES);
    _sheet.hidden=YES;
    _gallery=panel(self,NSMakeRect(280,157,880,496));
    _gallery.autoresizingMask=_sheet.autoresizingMask;
    label(_gallery,NSMakeRect(22,444,420,34),@"Choose a train",24);
    label(_gallery,NSMakeRect(231,449,495,23),@"Pick a model to see it on the platform.",15,0x87eacc);
    button(_gallery,33,@"Back",NSMakeRect(752,445,110,36),self);
    for(int i=0;i<fleetSize;i++){
        int row=i<8?i/4:2, col=i<8?i%4:i-8;
        int width=row==2?160:202;
        auto& profile=fleet[i];
        NSButton *card=button(_gallery,100+i,@(profile.title),NSMakeRect(20+(width+10)*col,302-142*row,width,132),self);
        NSString* file=[NSString stringWithFormat:@"Art/Fleet/%s.jpg",profile.code];
        card.image=[[NSImage alloc]initWithContentsOfURL:[NSBundle.mainBundle.resourceURL URLByAppendingPathComponent:file]];
        card.imagePosition=NSImageAbove;card.imageScaling=NSImageScaleProportionallyDown;
        card.font=[NSFont systemFontOfSize:14 weight:NSFontWeightSemibold];
        card.layer.masksToBounds=YES;
        card.toolTip=[NSString stringWithFormat:@"%d cars   ·   %d km/h",profile.cars,profile.speed];
        if(getenv("RAIL_SMOKE"))assert(card.image!=nil);
    }
    _gallery.hidden=YES;
    [self startAudio];if(!getenv("RAIL_SMOKE"))[self loadSlot];[self refresh];[_rail update:_studio.game];
    return self;
}
- (void)refresh {
    auto& j=_studio.game;auto& s=j.train;
    _bar.hidden=_studio.editing();_studioPanel.hidden=!_studio.editing()||!_sheet.hidden||!_gallery.hidden;
    _choose.title=[NSString stringWithFormat:@"%s  ▾",s.type().title];
    _name.stringValue=[NSString stringWithFormat:@"DREAMRAIL    /    %s",s.type().title];
    if(!_gallery.hidden)for(int i=0;i<fleetSize;i++){
        auto layer=[_gallery viewWithTag:100+i].layer;
        layer.borderColor=color(0x70e8c6).CGColor;
        layer.borderWidth=int(s.series)==i?3:0;
    }
    _mixer->series=s.series;
    [_rail rebuild:s];[_rail update:j];
    _paint.title=@(names[int(s.paint)]);
    _nose.title=[NSString stringWithFormat:@"%s  %.2f m",s.conventional()?"Cab":"Nose",s.nose()];
    _cars.title=[NSString stringWithFormat:@"%d cars",s.cars];
    _speed.title=[NSString stringWithFormat:@"%d km/h",s.speedKmh];
    _file.title=[NSString stringWithFormat:@"My trains   %d / 3",_slot];
    _tip.stringValue=_studio.message.empty()?@"Choose a model, draw or type a change.":@(_studio.message.c_str());
}
- (void)loadSlot {
    auto bytes=[NSData dataWithContentsOfFile:fileFor(_slot)];
    Spec s;
    if(bytes && bytes.length<=512 && decode({(const char*)bytes.bytes,bytes.length},s)){
        if(_studio.editing())_studio.preview({s,{}});
        else _studio.game.train=s;
    }else _studio.message=bytes?"This save is damaged. Try another slot.":"This slot is empty.";
}
- (void)drawing {
    NSOpenPanel* open=[NSOpenPanel openPanel];open.allowsMultipleSelection=NO;
    if([open runModal]!=NSModalResponseOK)return;
    NSImage* source=[[NSImage alloc]initWithContentsOfURL:open.URL];
    if(!source || source.size.width<1 || source.size.height<1){_studio.message="Choose a PNG or JPEG of your train.";return;}
    double ratio=std::min(1024./source.size.width,768./source.size.height);
    int w=std::max(1,int(source.size.width*ratio)),h=std::max(1,int(source.size.height*ratio));
    std::vector<uint32_t> image(w*h,0xffffff);
    CGColorSpaceRef profile=CGColorSpaceCreateDeviceRGB();
    CGContextRef ctx=CGBitmapContextCreate(image.data(),w,h,8,4*w,profile,uint32_t(kCGImageAlphaNoneSkipFirst)|uint32_t(kCGBitmapByteOrder32Little));
    CGColorSpaceRelease(profile);
    if(!ctx){_studio.message="Could not open this drawing.";return;}
    CGContextDrawImage(ctx,CGRectMake(0,0,w,h),[source CGImageForProposedRect:nullptr context:nil hints:nil]);
    CGContextRelease(ctx);
    _studio.preview(LocalDesigner{}.sketch(image,w,h,_studio.game.train));
}
- (void)press:(id)sender{[self command:(int)[sender tag]];}
- (void)command:(int)tag {
    auto& j=_studio.game;
    if(_studio.editing()!=(tag>=10))return;
    if(!_sheet.hidden && (tag<23 || tag>25))return;
    if(!_gallery.hidden){
        if(tag>=100 && tag<100+fleetSize){
            _studio.select(Series(tag-100));_description.stringValue=@"";
        }else if(tag==33 || tag==20){
            if(_fromPlatform)_studio.finish(false);
        }else return;
        _gallery.hidden=YES;[self.window makeFirstResponder:self];[self refresh];return;
    }
    switch(tag){
        case 22:_pad->ink.clear();_pad->ink.brush=j.train.paint==Finish::Pearl?Finish::Blue:j.train.paint;
                _pad.needsDisplay=YES;_sheet.hidden=NO;[self.window makeFirstResponder:self];break;
        case 23:_pad->ink.clear();_pad.needsDisplay=YES;break;
        case 24:_sheet.hidden=YES;break;
        case 25:_studio.preview(_pad->ink.read(j.train));_sheet.hidden=YES;break;
        case 29:case 30:_studio.next(tag==29?-1:1);_description.stringValue=@"";[self.window makeFirstResponder:self];break;
        case 31:_fromPlatform=false;_gallery.hidden=NO;[self.window makeFirstResponder:self];break;
        case 32:_studio.finish(true);j.home();break;
        case 1:j.action();break;
        case 2:if(j.onboard)j.change(View::Driver);
               else if(_studio.begin()){_description.stringValue=@"";[self refresh];[self.window makeFirstResponder:_description];}break;
        case 3:j.doors();break;
        case 4:j.change(View::Seat);break;
        case 5:j.change(j.view==View::Chase?View::Trackside:View::Chase);break;
        case 6:if(j.onboard)j.run.automatic=!j.run.automatic;
               else if(_studio.begin()){_description.stringValue=@"";_fromPlatform=true;_gallery.hidden=NO;}break;
        case 7:j.home();break;
        case 10:_studio.preview(LocalDesigner{}.interpret(_description.stringValue.UTF8String,j.train));break;
        case 11:[self drawing];break;
        case 12:case 13:case 14:case 15:_studio.cycle(tag-12);break;
        case 16:_studio.undo();break;
        case 17:_studio.redo();break;
        case 18:_slot=_slot%3+1;_studio.message="Load a train or save here.";break;
        case 19:[self loadSlot];break;
        case 20:_studio.finish(false);break;
        case 21:{
            std::string value=encode(j.train);
            if(value.empty()||![@(value.c_str()) writeToFile:fileFor(_slot) atomically:YES encoding:NSUTF8StringEncoding error:nil]){
                _studio.message="Could not save. Choose another slot.";break;
            }
            if(!getenv("RAIL_SMOKE"))[NSUserDefaults.standardUserDefaults setInteger:_slot forKey:@"slot"];
            _studio.finish(true);break;
        }
    }
    if(!_studio.editing())[self.window makeFirstResponder:self];
    [self refresh];
}
- (void)mouseDragged:(NSEvent*)e{_studio.game.look(-e.deltaX*.004,-e.deltaY*.004);}
- (void)rightMouseDragged:(NSEvent*)e{[self mouseDragged:e];}
- (void)keyUp:(NSEvent*)e{if(e.keyCode<256)_keys[e.keyCode]=false;}
- (void)keyDown:(NSEvent*)e{
    if(e.isARepeat||e.keyCode>=256)return;
    _keys[e.keyCode]=true;
    if(_studio.editing()){
        if(e.keyCode==53)[self command:_sheet.hidden?20:24];
        if(e.keyCode==123)[self command:29];
        if(e.keyCode==124)[self command:30];
        if(e.keyCode==46)[self command:31];
        return;
    }
    auto& j=_studio.game;
    switch(e.keyCode){
        case 46:if(!j.onboard)[self command:6];break;
        case 14:[self command:1];break;case 8:[self command:2];break;
        case 31:[self command:3];break;case 15:[self command:7];break;
        case 0:if(j.view!=View::Walk)[self command:6];break;
        case 18:j.change(View::Driver);break;case 19:j.change(View::Seat);break;
        case 20:j.change(View::Chase);break;case 21:j.change(View::Trackside);break;
        case 23:case 53:j.change(View::Walk);break;
    }
}
- (void)recordUI:(NSString*)name {
    [self frameTick];[SCNTransaction flush];
    NSImage *image=[self snapshot];
    [image lockFocus];
    for(NSView *view in @[_badge,_bar,_sheet,_studioPanel,_gallery]){
        if(view.hidden)continue;
        NSBitmapImageRep* copy=[view bitmapImageRepForCachingDisplayInRect:view.bounds];
        [view cacheDisplayInRect:view.bounds toBitmapImageRep:copy];[copy drawInRect:view.frame];
    }
    [image unlockFocus];
    NSBitmapImageRep *bitmap=[[NSBitmapImageRep alloc]initWithData:image.TIFFRepresentation];
    [[bitmap representationUsingType:NSBitmapImageFileTypePNG properties:@{}]
        writeToFile:[NSString stringWithFormat:@"BuildLocal/%@.png",name] atomically:YES];
}
- (void)smoke {
    auto& j=_studio.game;
    [self recordUI:@"StationUI"];
    [self command:6];assert(!_gallery.hidden);[self recordUI:@"FleetUI"];
    [self command:100+int(Series::E235)];assert(j.train.series==Series::E235 && _studio.editing());
    [self command:30];assert(j.train.series==Series::E233);[self command:29];
    [self command:32];assert(j.train.series==Series::E235 && !_studio.editing());
    [self command:6];[self command:33];assert(!_studio.editing());
    for(int i=0;i<fleetSize;i++){
        [self command:6];[self command:100+i];[self command:21];
        [self command:2];[self command:30];[self command:19];assert(j.train==preset(Series(i)));
        [self command:32];[self command:1];
        for(int k=0;k<540;k++)j.tick(1./60,{});
        assert(j.onboard);[self command:1];[self command:6];
        for(int k=0;k<480;k++)j.tick(1./60,{});
        assert(j.run.speed>2 && j.view==View::Driver);
        [self command:7];
    }
    NSLog(@"All %d models saved, loaded, boarded and driven",fleetSize);
    [self command:6];[self command:100];[self command:32];
    [self command:2];
    [self command:22];_pad->ink.draw(35,25);_pad->ink.draw(403,25);_pad->ink.draw(714,174);
    _pad->ink.draw(35,174);_pad->ink.draw(35,25);[self command:25];
    assert(_studio.message.empty() && _sheet.hidden);
    _description.stringValue=@"A blue bullet train with a really long nose";
    [self command:10];
    assert(_studio.editing() && j.train.noseCm==1450);
    [self recordUI:@"CreatorUI"];
    [self command:16];[self command:17];
    [self command:21];[self command:2];[self command:12];[self command:19];
    assert(j.train.paint==Finish::Blue);[self command:21];[self command:1];
    for(int i=0;i<500;i++)j.tick(1./60,{});
    assert(j.onboard);[self command:1];[self command:6];
    for(int i=0;i<900;i++)j.tick(1./60,{});
    assert(j.run.speed>8 && j.view==View::Driver);
    [self recordUI:@"DriverUI"];
    [self command:4];assert(j.view==View::Seat);
    [self command:5];assert(j.view==View::Chase);
    [self command:7];assert(j.run.position==0 && j.train.paint==Finish::Blue);
    NSLog(@"Studio, disk round-trip, boarding, auto, cameras and return passed");
}
- (void)frameTick{
    double now=CACurrentMediaTime(),dt=std::clamp(now-_last,0.,.1);_last=now;
    if(!self.window.isKeyWindow){std::fill_n(_keys,256,false);_mixer->horn=false;return;}
    GCExtendedGamepad* pad=GCController.controllers.firstObject.extendedGamepad;
    auto& j=_studio.game;
    Controls input;
    if(!_studio.editing()){
        input.forward=int(_keys[13])-int(_keys[1])+pad.leftThumbstick.yAxis.value;
        input.side=int(_keys[2])-int(_keys[0])+pad.leftThumbstick.xAxis.value;
        input.power=_power.highlighted || _keys[126] || pad.rightTrigger.value>.2;
        input.brake=_brake.highlighted || _keys[125] || _keys[49] || pad.leftTrigger.value>.2;
        _mixer->horn=_horn.highlighted || _keys[4]||pad.leftShoulder.pressed;
        j.look(-dt*1.9*pad.rightThumbstick.xAxis.value,dt*1.9*pad.rightThumbstick.yAxis.value);
    } else {_mixer->horn=false;std::fill_n(_keys,256,false);}
    bool pressed[]={bool(pad.buttonA.pressed),bool(pad.buttonB.pressed),bool(pad.buttonX.pressed),
        bool(pad.buttonY.pressed),bool(pad.rightShoulder.pressed),bool(pad.dpad.left.pressed),
        bool(pad.dpad.right.pressed),bool(pad.dpad.up.pressed),bool(pad.dpad.down.pressed),bool(pad.leftShoulder.pressed)};
    int normal[]={1,7,3,2,5,4,2,6,1,0},design[]={21,20,16,32,30,12,13,14,15,29};
    for(int i=0;i<10;++i){
        int key=(_studio.editing()?design:normal)[i];
        if(!_gallery.hidden){
            if(i==0)key=100+int(j.train.series);
            else if(i==4||i==9||i==5||i==6){
                if(pressed[i]&&!_lastPad[i]){_studio.next(i==5||i==9?-1:1);[self refresh];}
                key=0;
            }
        }
        if(key && pressed[i]&&!_lastPad[i])[self command:key];
        _lastPad[i]=pressed[i];
    }
    j.tick(dt,input);_mixer->speed=j.run.speed;[_rail update:j];
    _info.stringValue=[NSString stringWithFormat:@"%03d km/h   ·   %d m   ·   %s",int(j.run.speed*3.6+.5),int(j.run.position),names[int(j.train.paint)]];
    _hint.stringValue=@(j.hint());
    if(j.onboard && j.run.automatic && j.view!=View::Seat)_hint.stringValue=@"Auto is driving. Hold Brake to take over.";
    _action.title=j.view==View::Walk?(j.onboard?@"Drive":@"Board"):@"Walk";
    _create.title=j.onboard?@"Driver":@"Create a train";
    _windowSeat.enabled=j.onboard;
    _windowSeat.title=j.train.splitLevel() && j.train.cars>=3?(j.deck==1?@"Lower deck":j.deck==2?@"Front car":@"Upper deck"):@"Window";
    _power.hidden=_brake.hidden=_horn.hidden=!j.onboard;
    _auto.title=!j.onboard?@"Models":j.run.automatic?@"Auto  ●":@"Auto";
    _frames++;
    if(self.showsStatistics && now-_profileTime>=5){NSLog(@"Update %.1f Hz",_frames/(now-_profileTime));_profileTime=now;_frames=0;}
}
@end

@interface Delegate:NSObject<NSApplicationDelegate,NSWindowDelegate>
@property(strong) NSWindow* window;
@property(strong) Player* player;
@end
@implementation Delegate
- (BOOL)applicationShouldTerminateAfterLastWindowClosed:(NSApplication*)sender{return YES;}
- (void)applicationDidFinishLaunching:(NSNotification*)notification{
    NSMenu* menu=[NSMenu new];NSMenuItem* app=[menu addItemWithTitle:@"DreamRail" action:nil keyEquivalent:@""];
    app.submenu=[NSMenu new];[app.submenu addItemWithTitle:@"Quit DreamRail" action:@selector(terminate:) keyEquivalent:@"q"];
    NSMenuItem* edit=[menu addItemWithTitle:@"Edit" action:nil keyEquivalent:@""];
    edit.submenu=[NSMenu new];
    [edit.submenu addItemWithTitle:@"Copy" action:@selector(copy:) keyEquivalent:@"c"];
    [edit.submenu addItemWithTitle:@"Paste" action:@selector(paste:) keyEquivalent:@"v"];
    [edit.submenu addItemWithTitle:@"Select All" action:@selector(selectAll:) keyEquivalent:@"a"];
    NSApp.mainMenu=menu;
    _player=[[Player alloc]initWithRail:[RailScene new]];
    _player.showsStatistics=NSProcessInfo.processInfo.environment[@"RAIL_STATS"]!=nil;
    _window=[[NSWindow alloc]initWithContentRect:_player.frame styleMask:NSWindowStyleMaskTitled|NSWindowStyleMaskClosable|NSWindowStyleMaskResizable|NSWindowStyleMaskMiniaturizable backing:NSBackingStoreBuffered defer:NO];
    _window.minSize=NSMakeSize(930,580);_window.title=@"DreamRail  ·  Aobane";
    _window.contentView=_player;_window.releasedWhenClosed=NO;
    [_window center];[_window makeKeyAndOrderFront:nil];[_window makeFirstResponder:_player];[NSApp activateIgnoringOtherApps:YES];
    if([NSProcessInfo.processInfo.arguments containsObject:@"--models"])[_player command:6];
    NSTimer* timer=[NSTimer timerWithTimeInterval:1./60 repeats:YES block:^(NSTimer*){[self.player frameTick];}];
    [NSRunLoop.mainRunLoop addTimer:timer forMode:NSRunLoopCommonModes];
    if(getenv("RAIL_SMOKE"))dispatch_after(dispatch_time(DISPATCH_TIME_NOW,2*NSEC_PER_SEC),dispatch_get_main_queue(),^{
        [self.player smoke];[NSApp terminate:nil];
    });
}
@end
void profileScene(RailScene*);
int main(int argc,char** argv){@autoreleasepool{
    [NSApplication sharedApplication];
    if(argc>1 && !strcmp(argv[1],"--profile")){profileScene([RailScene new]);return 0;}
    if(argc>2 && !strcmp(argv[1],"--capture")){[[RailScene new]capture:@(argv[2])];return 0;}
    Delegate* delegate=[Delegate new];NSApp.delegate=delegate;[NSApp setActivationPolicy:NSApplicationActivationPolicyRegular];
    [NSApp run];return 0;
}}
