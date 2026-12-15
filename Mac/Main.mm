#import "RailScene.h"
#import <GameController/GameController.h>
#import <AVFoundation/AVFoundation.h>
#include "Studio.h"
#include "SketchPad.h"
#include "Sound.h"
#include <atomic>
#include <memory>
using namespace rail;

#import "Widgets.h"
#import "CompanyPanel.h"

static NSString* fileFor(int slot){
    if(getenv("RAIL_SMOKE"))return [NSString stringWithFormat:@"BuildLocal/test-slot-%d.json",slot];
    NSURL* base=[NSFileManager.defaultManager URLsForDirectory:NSApplicationSupportDirectory inDomains:NSUserDomainMask].firstObject;
    NSString* dir=[base.path stringByAppendingPathComponent:@"kaitrain2"];
    [NSFileManager.defaultManager createDirectoryAtPath:dir withIntermediateDirectories:YES attributes:nil error:nil];
    return [dir stringByAppendingPathComponent:[NSString stringWithFormat:@"train-%d.json",slot]];
}
static NSString* companyFile(){
    return getenv("RAIL_SMOKE")?@"BuildLocal/company-smoke.txt":
        [fileFor(1).stringByDeletingLastPathComponent stringByAppendingPathComponent:@"company-v2.txt"];
}
// Read earlier purchases and slot files in place. Save only under the new name.
static NSString* readableSave(NSString* path){
    if(getenv("RAIL_SMOKE") || [NSFileManager.defaultManager fileExistsAtPath:path])return path;
    NSString* base=path.stringByDeletingLastPathComponent.stringByDeletingLastPathComponent;
    return [[base stringByAppendingPathComponent:@"DreamRail"] stringByAppendingPathComponent:path.lastPathComponent];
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
- (void)saveCompany;
- (void)command:(int)tag;
@end
@implementation Player {
    Play _studio;
    CompanyPanel* _office;
    NSButton *_officeButton,*_try,*_save;
    NSString* _issue;
    double _saveAt,_uiAt;
    BOOL _readOnly,_designOrder;
    RailScene* _rail;
    Group _tab;
    Series _highlight;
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
    _badge=panel(self,NSMakeRect(24,717,328,68));_badge.autoresizingMask=NSViewMaxXMargin|NSViewMinYMargin;
    _name=label(_badge,NSMakeRect(18,37,296,18),@"k a i t r a i n 2    /    AOBANE",12,0x72dfc0);
    _info=label(_badge,NSMakeRect(18,10,296,25),@"",18);
    _officeButton=button(self,Office,@"Company   B",NSMakeRect(1280,735,136,46),self,YES);
    _officeButton.autoresizingMask=NSViewMinXMargin|NSViewMinYMargin;
    _bar=panel(self,NSMakeRect(720-434,24,868,112));_bar.autoresizingMask=NSViewMinXMargin|NSViewMaxXMargin|NSViewMaxYMargin;
    _hint=label(_bar,NSMakeRect(18,73,836,21),@"",15);
    _action=button(_bar,1,@"Board",NSMakeRect(14,14,132,46),self,YES);
    _create=button(_bar,2,@"Choose train",NSMakeRect(155,14,145,46),self);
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
    _try=button(_studioPanel,32,@"Try train",NSMakeRect(333,16,167,40),self,YES);
    button(_studioPanel,20,@"Cancel",NSMakeRect(534,16,116,40),self);
    _save=button(_studioPanel,21,@"Save & build",NSMakeRect(660,16,190,40),self,YES);
    if(!showDesigner){
        for(NSView* item in _studioPanel.subviews){
            if(item==_tip || item.tag==29 || item.tag==30 || item.tag==31)
                [item setFrameOrigin:NSMakePoint(item.frame.origin.x,item.frame.origin.y-103)];
            else if(item!=_try && item.tag!=20)item.hidden=YES;
        }
        [_try setFrame:NSMakeRect(660,14,190,40)];
        [_studioPanel setFrameSize:NSMakeSize(868,116)];
    }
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
    label(_gallery,NSMakeRect(20,449,252,31),@"Choose a train",23);
    label(_gallery,NSMakeRect(242,453,487,20),[NSString stringWithFormat:@"%d models    ·    Select a train to see it at full size.",fleetSize],14,0x87eacc);
    button(_gallery,33,@"Back",NSMakeRect(752,446,110,36),self);
    for(int i=0;i<int(Group::Count);i++){
        auto tab=button(_gallery,70+i,@(groups[i]),NSMakeRect(19+i*142,399,133,36),self);
        tab.font=[NSFont systemFontOfSize:14 weight:NSFontWeightSemibold];
    }
    // Size the rows for the whole tab, including trains appended to the
    // catalogue out of group order. Keep the last row above the panel edge.
    std::array<int,int(Group::Count)> totals{},placed{};
    for(int i=0;i<fleetSize;i++)totals[int(group(Series(i)))]++;
    for(int i=0;i<fleetSize;i++){
        const int category=int(group(Series(i)));
        const int count=totals[category],n=placed[category]++;
        const int rows=(count+6)/7;
        const int columns=std::max(4,(count+rows-1)/rows);
        const int gap=columns>5?7:10;
        const int width=(842+gap)/columns-gap;
        const int height=std::min(165,(371+gap)/rows-gap);
        const int left=(880-((width+gap)*columns-gap))/2;
        const int top=204+((height+gap)*rows-gap)/2;
        auto& profile=fleet[i];
        NSString* name=[@(profile.title) stringByReplacingOccurrencesOfString:@"   " withString:@" "];
        NSRect tile=NSMakeRect(left+(width+gap)*(n%columns),top-height-(height+gap)*(n/columns),width,height);
        NSButton *card=button(_gallery,100+i,name,tile,self);
        NSString* file=[NSString stringWithFormat:@"Art/Fleet/%s.jpg",profile.code];
        card.image=[[NSImage alloc]initWithContentsOfURL:[NSBundle.mainBundle.resourceURL URLByAppendingPathComponent:file]];
        card.imagePosition=NSImageAbove;card.imageScaling=NSImageScaleProportionallyDown;
        for(int size=14;size>=10;size--){
            card.font=[NSFont systemFontOfSize:size weight:NSFontWeightSemibold];
            if([name sizeWithAttributes:@{NSFontAttributeName:card.font}].width<=width-9)break;
        }
        card.layer.masksToBounds=YES;
        card.toolTip=[NSString stringWithFormat:@"%d cars   ·   %d km/h",profile.cars,profile.speed];
        if(getenv("RAIL_SMOKE")){
            assert(card.image!=nil);
            assert(NSContainsRect(NSMakeRect(16,13,848,379),card.frame));
            assert(tile.size.height>=44 && tile.size.width>=44);
        }
    }
    _gallery.hidden=YES;
    _office=[[CompanyPanel alloc]initWithParent:self];
    [self startAudio];
    if(!getenv("RAIL_SMOKE") || getenv("RAIL_VERIFY_COMPANY")){
        [self loadSlot];_studio.message.clear();
        NSString* source=readableSave(companyFile());
        if(!getenv("RAIL_SMOKE") && ![NSFileManager.defaultManager fileExistsAtPath:source])
            source=readableSave([companyFile().stringByDeletingLastPathComponent stringByAppendingPathComponent:@"company-v1.txt"]);
        if([NSFileManager.defaultManager fileExistsAtPath:source]){
            NSData* data=[NSData dataWithContentsOfFile:source];
            if(!data || !_studio.company.load({(const char*)data.bytes,data.length},_studio.game.train)){
                _issue=@"Company save could not be read. Autosave is off to protect the original.";
                _readOnly=YES;
            }
        }
    }
    if((getenv("RAIL_SMOKE") && !getenv("RAIL_VERIFY_COMPANY")) || [NSProcessInfo.processInfo.arguments containsObject:@"--models"])_studio.explore();
    [self refresh];
    return self;
}
- (void)saveCompany{
    if(_readOnly || !_office)return;
    auto data=_studio.company.save(_studio.draft());
    if(![[@(data.c_str()) dataUsingEncoding:NSUTF8StringEncoding] writeToFile:companyFile() atomically:YES])
        _issue=@"Autosave failed. Check your disk space.";
    else _issue=nil;
    _saveAt=CACurrentMediaTime()+5;
}
- (void)refresh {
    auto& j=_studio.game;auto& s=j.train;
    _bar.hidden=_studio.editing()||_studio.office;
    _badge.hidden=_studio.office;
    _officeButton.hidden=_studio.editing()||_studio.office||_studio.visiting();
    _try.title=_designOrder?@"Use train":@"Try train";
    _save.title=_designOrder?@"Save design":@"Save & build";
    [_office show:_studio issue:_issue];
    _studioPanel.hidden=!_studio.editing()||!_sheet.hidden||!_gallery.hidden;
    _choose.title=[NSString stringWithFormat:@"%s  ▾",s.type().title];
    _name.stringValue=[NSString stringWithFormat:@"kaitrain2    /    %s",s.type().title];
    if(!_gallery.hidden)for(int i=0;i<int(Group::Count);i++){
        auto tab=(NSButton*)[_gallery viewWithTag:70+i];
        tab.layer.backgroundColor=color(Group(i)==_tab?0x70e8c6:0x293946).CGColor;
        tab.contentTintColor=color(Group(i)==_tab?0x092820:0xffffff);
    }
    if(!_gallery.hidden)for(int i=0;i<fleetSize;i++){
        auto card=[_gallery viewWithTag:100+i];
        card.hidden=group(Series(i))!=_tab;
        auto layer=card.layer;
        layer.borderColor=color(0x70e8c6).CGColor;
        layer.borderWidth=int(_highlight)==i?3:0;
    }
    _mixer->series=s.series;
    [_rail displayWorld:_studio];
    _paint.title=@(names[int(s.paint)]);
    _nose.title=[NSString stringWithFormat:@"%s  %.2f m",s.steam()?"Boiler":s.conventional()?"Cab":"Nose",s.nose()];
    _cars.title=[NSString stringWithFormat:@"%d cars",s.cars];
    _speed.title=[NSString stringWithFormat:@"%d km/h",s.speedKmh];
    _file.title=[NSString stringWithFormat:@"My trains   %d / 3",_slot];
    auto q=estimate(s);
    _tip.stringValue=_studio.message.empty()?[NSString stringWithFormat:@"%d %s   ·   %@ to build   ·   %@ per trip",q.capacity,s.freight()?"tonnes":"riders",yen(q.build),yen(q.running())]:@(_studio.message.c_str());
}
- (void)loadSlot {
    auto bytes=[NSData dataWithContentsOfFile:readableSave(fileFor(_slot))];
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
    auto& c=_studio.company;
    if(!showDesigner && _studio.editing() && tag>=10 && tag<=25 && tag!=20)return;
    if(!_studio.editing() && (tag==Office || _studio.office)){
        if(tag==Office)_studio.manage();
        else if(tag==Platform)_studio.explore();
        else if(tag==Factory){
            _designOrder=true;_studio.begin();_description.stringValue=@"";
            if(!showDesigner){[self command:31];return;}
        }else if(tag==Purchase){
            _studio.purchase();
        }else if(tag==Cheaper || tag==Dearer)c.setFare(c.fare+(tag==Cheaper?-50:50));
        else if(tag>=Pause && tag<=Express)c.rate=tag-Pause;
        else if(tag>=Follow && tag<Follow+c.count)_studio.follow(tag-Follow);
        else if(tag==Survey || tag==Survey+1)_studio.inspect(tag-Survey);
        else if(tag>=Ride && tag<Ride+c.count)_studio.visit(tag-Ride,false);
        else if(tag>=Drive && tag<Drive+c.count)_studio.visit(tag-Drive,true);
        [self saveCompany];[self refresh];[self.window makeFirstResponder:self];return;
    }
    if(_studio.editing()!=(tag>=10))return;
    if(!_studio.editing())_designOrder=false;
    if(_studio.visiting()){
        switch(tag){
            case 1:_studio.view(j.view==View::Walk?View::Driver:View::Walk);break;
            case 2:_studio.view(View::Driver);break;
            case 3:_studio.visit((_studio.active+1)%c.count,false);break;
            case 4:_studio.view(View::Seat);break;
            case 5:_studio.view(j.view==View::Chase?View::Trackside:View::Chase);break;
            case 6:if(!_studio.manual)_studio.view(View::Driver);else _studio.control(false);break;
            case 7:_studio.manage();break;
        }
        [self refresh];return;
    }
    if(!_sheet.hidden && (tag<23 || tag>25))return;
    if(!_gallery.hidden){
        if(tag>=70 && tag<70+int(Group::Count)){
            _tab=Group(tag-70);
            if(group(_highlight)!=_tab){
                for(int i=0;i<fleetSize;i++)if(group(Series(i))==_tab){_highlight=Series(i);break;}
            }
            [self refresh];return;
        }
        if(tag==29 || tag==30){
            int i=int(_highlight),step=tag==29?-1:1;
            do{i=(i+step+fleetSize)%fleetSize;}while(group(Series(i))!=_tab);
            _highlight=Series(i);[self refresh];return;
        }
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
        case 31:_fromPlatform=false;_tab=j.train.category();_highlight=j.train.series;_gallery.hidden=NO;[self.window makeFirstResponder:self];break;
        case 32:_studio.finish(true);j.home();break;
        case 1:j.action();break;
        case 2:if(j.onboard)j.change(View::Driver);
               else if(_studio.begin()){_description.stringValue=@"";[self refresh];[self.window makeFirstResponder:_description];}break;
        case 3:j.doors();break;
        case 4:j.change(View::Seat);break;
        case 5:j.change(j.view==View::Chase?View::Trackside:View::Chase);break;
        case 6:if(j.onboard)j.run.automatic=!j.run.automatic;
               else if(_studio.begin()){_description.stringValue=@"";_fromPlatform=true;_tab=j.train.category();_highlight=j.train.series;_gallery.hidden=NO;}break;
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
    if(!_studio.editing()){
        [self.window makeFirstResponder:self];
        if(tag==21 || tag==32)[self saveCompany];
    }
    [self refresh];
}
- (void)mouseDragged:(NSEvent*)e{if(!_studio.office)_studio.game.look(-e.deltaX*.004,-e.deltaY*.004);}
- (void)rightMouseDragged:(NSEvent*)e{[self mouseDragged:e];}
- (void)keyUp:(NSEvent*)e{if(e.keyCode<256)_keys[e.keyCode]=false;}
- (void)keyDown:(NSEvent*)e{
    if(e.isARepeat||e.keyCode>=256)return;
    _keys[e.keyCode]=true;
    if(_studio.editing()){
        if(!_gallery.hidden && e.keyCode==48){
            [self command:70+(int(_tab)+1)%int(Group::Count)];return;
        }
        if(e.keyCode==53)[self command:_sheet.hidden?20:24];
        if(e.keyCode==123)[self command:29];
        if(e.keyCode==124)[self command:30];
        if(e.keyCode==46)[self command:31];
        if(e.keyCode==36 && !_gallery.hidden)[self command:100+int(_highlight)];
        else if(e.keyCode==36 && !showDesigner)[self command:32];
        return;
    }
    if(_studio.office){
        auto& c=_studio.company;
        int i=_studio.focus;
        switch(e.keyCode){
            case 11:case 53:[self command:Platform];break;
            case 8:[self command:Factory];break;
            case 12:[self command:Survey];break;
            case 14:[self command:Survey+1];break;
            case 36:[self command:Purchase];break;
            case 49:[self command:c.rate?Pause:Normal];break;
            case 18:[self command:Normal];break;
            case 19:[self command:Fast];break;
            case 20:[self command:Express];break;
            case 24:[self command:Dearer];break;
            case 27:[self command:Cheaper];break;
            case 15:if(c.count)[self command:Ride+i];break;
            case 2:if(c.count)[self command:Drive+i];break;
            case 48:if(c.count)[self command:Follow+(i+1)%c.count];break;
        }
        return;
    }
    auto& j=_studio.game;
    switch(e.keyCode){
        case 11:[self command:Office];break;
        case 46:if(!j.onboard)[self command:6];break;
        case 14:[self command:1];break;case 8:[self command:2];break;
        case 31:[self command:3];break;case 15:[self command:7];break;
        case 0:if(j.view!=View::Walk)[self command:6];break;
        case 18:_studio.view(View::Driver);break;case 19:_studio.view(View::Seat);break;
        case 20:j.change(View::Chase);break;case 21:j.change(View::Trackside);break;
        case 23:case 53:_studio.view(View::Walk);break;
    }
}
- (void)recordUI:(NSString*)name {
    [self frameTick];[SCNTransaction flush];
    NSImage *image=[self snapshot];
    [image lockFocus];
    for(NSView *view in @[_badge,_bar,_sheet,_studioPanel,_gallery,_officeButton,_office.header,_office.board]){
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
    if(getenv("RAIL_VERIFY_COMPANY")){
        auto& c=_studio.company;
        assert(!_readOnly && _studio.office && c.count==3 && c.trains[0].design.series==Series::E5 && j.train.series==Series::E235);
        auto before=c.total.riders;
        [self command:Ride+1];assert(j.train.series==Series::MaxE4);
        [self command:Office];[self command:Express];
        for(int i=0;i<100;i++)_studio.tick(.1,{});
        assert(c.total.riders>before);
        NSLog(@"Restored the company on launch, rode train 2 and earned more ticket revenue");
        [self command:Factory];[self command:31];[self command:75];[self command:100+int(Series::EH500)];[self command:32];
        [self command:Follow];[self command:Purchase];
        assert(c.trains[0].replacement);
        for(int i=0;i<210;i++)_studio.tick(.1,{});
        assert(c.total.tonnes>0 && c.total.freight==c.total.tonnes*Company::freightRate);
        [self command:Pause];[self recordUI:@"CargoUI"];
        [self command:Ride];assert(j.train.freight());[self recordUI:@"CrewView"];
        NSLog(@"Freight replacement, shipment, income and crew view passed");
        return;
    }
    [self recordUI:@"StationUI"];
    [self command:6];assert(!_gallery.hidden);[self recordUI:@"FleetUI"];
    [self command:71];assert(_highlight==Series::D51);
    [self command:29];
    int lastSteam=fleetSize-1;
    while(group(Series(lastSteam))!=Group::Steam)lastSteam--;
    assert(_highlight==Series(lastSteam));
    [self command:30];assert(_highlight==Series::D51 && j.train.series==Series::E5);
    [self command:72];[self command:100+int(_highlight)];assert(j.train.series==Series::E235 && _studio.editing());
    [self command:30];assert(j.train.series==Series::E233);[self command:29];
    [self command:32];assert(j.train.series==Series::E235 && !_studio.editing());
    [self command:6];[self command:33];assert(!_studio.editing());
    for(int i=0;i<fleetSize;i++){
        [self command:6];[self command:70+int(group(Series(i)))];
        NSView *model=[_gallery viewWithTag:100+i];
        assert(model && !model.hidden);
        NSPoint point=[model convertPoint:NSMakePoint(NSMidX(model.bounds),NSMidY(model.bounds)) toView:self];
        assert([_gallery hitTest:point]==model);
        if(Series(i)==Series::D51 || Series(i)==Series::Rapit || Series(i)==Series::Loop323 ||
           Series(i)==Series::Sunrise || Series(i)==Series::DD51)[self recordUI:@(groups[int(_tab)])];
        [self command:100+i];assert(j.train==preset(Series(i)));
        [self command:32];[self command:1];
        for(int k=0;k<540;k++)j.tick(1./60,{});
        assert(j.onboard);[self command:1];[self command:6];
        for(int k=0;k<480;k++)j.tick(1./60,{});
        assert(j.run.speed>2 && j.view==View::Driver);
        if(i==int(Series::D51)){
            for(int k=0;k<1040;k++)j.tick(1./60,{});
            [self command:5];[self recordUI:@"SteamChase"];
            [self command:4];[self recordUI:@"SteamSeat"];
        }
        [self command:7];
    }
    NSLog(@"All %d models selected, boarded and driven",fleetSize);
    [self command:6];[self command:100];[self command:32];
    [self command:2];[self command:100];
    if(!showDesigner){
        assert(_description.hidden && _paint.hidden && _save.hidden && !_try.hidden);
        for(int tag:{10,12,13,14,15,19,21,22})[self command:tag];
        assert(_studio.editing() && j.train==preset(Series::E5) && _sheet.hidden);
    }
    [self recordUI:@"TrainPreview"];
    [self command:32];[self command:1];
    for(int i=0;i<500;i++)j.tick(1./60,{});
    assert(j.onboard);[self command:1];[self command:6];
    for(int i=0;i<900;i++)j.tick(1./60,{});
    assert(j.run.speed>8 && j.view==View::Driver);
    [self recordUI:@"DriverUI"];
    [self command:4];assert(j.view==View::Seat);
    [self command:5];assert(j.view==View::Chase);
    [self command:7];assert(j.run.position==0 && j.train==preset(Series::E5));
    NSLog(@"Stock preview, boarding, auto, cameras and return passed");
    [self command:Office];[self command:Pause];[self recordUI:@"OfficeUI"];
    auto& c=_studio.company;
    [self command:Purchase];assert(c.open && c.cash()==105000);[self recordUI:@"NewLineUI"];
    [self command:Factory];[self command:31];[self command:100+int(Series::E235)];
    [self command:32];assert(_studio.office && j.train==preset(Series::E235));
    [self command:Purchase];[self command:Express];
    for(int i=0;i<90;i++)_studio.tick(.1,{});
    assert(c.count==1 && c.total.riders>0);
    [self command:Factory];[self command:31];[self command:100+int(Series::MaxE4)];
    [self command:32];[self command:Purchase];assert(c.count==2);
    [self command:Ride];assert(j.view==View::Seat && j.direction==-1);[self recordUI:@"CompanySeat"];
    [self command:2];assert(_studio.manual);[self recordUI:@"ReturnCab"];
    [self command:6];assert(!_studio.manual);
    [self command:7];[self command:Express];
    for(int i=0;i<20;i++)_studio.tick(.1,{});
    [self command:Pause];[self recordUI:@"CompanyUI"];
    [self command:Drive+1];assert(j.view==View::Driver);
    [self command:5];[self recordUI:@"CompanyChase"];
    [self command:Office];[self command:Express];
    int pass=0;
    while(pass<1000 && c.trains[0].run.position>c.trains[1].run.position){
        _studio.tick(.01,{});++pass;
    }
    assert(std::abs(c.trains[0].run.position-c.trains[1].run.position)<12);
    [self command:Pause];[self recordUI:@"PassingUI"];[self command:Express];
    for(;pass<1000;pass++)_studio.tick(.01,{});
    [self command:Factory];[self command:31];[self command:100];
    [self command:32];[self command:Purchase];[self command:Pause];
    assert(c.count==3);[self recordUI:@"NetworkUI"];
    [self command:Survey+1];[self recordUI:@"HinodeUI"];
    [self command:Follow];[self command:Purchase];
    assert(c.trains[0].replacement && j.train.series==Series::E235);
    [self command:Ride];[self command:5];
    for(int i=0;i<1100 && c.trains[0].replacement;i++)_studio.tick(.1,{});
    assert(!c.trains[0].replacement && j.train.series==Series::E5);
    [self recordUI:@"ReplacedTrain"];
    [self command:Office];[self saveCompany];
    auto saved=[NSData dataWithContentsOfFile:companyFile()];Company copy;Spec draft;
    assert(copy.load({(const char*)saved.bytes,saved.length},draft) && copy.cash()==c.cash() && draft==_studio.draft());
    NSLog(@"Company purchases, 3 services, window seat, return cab, handoff, train swap, autosave and reload passed");
}
- (void)frameTick{
    double now=CACurrentMediaTime(),dt=std::clamp(now-_last,0.,.1);_last=now;
    if(!self.window.isKeyWindow && !getenv("RAIL_SMOKE")){std::fill_n(_keys,256,false);_mixer->horn=false;return;}
    GCExtendedGamepad* pad=GCController.controllers.firstObject.extendedGamepad;
    auto& j=_studio.game;
    Controls input;
    if(!_studio.editing() && !_studio.office){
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
    auto& c=_studio.company;
    if(!showDesigner){design[0]=32;design[2]=31;design[5]=29;design[6]=30;}
    int office[]={Purchase,Platform,Ride+_studio.focus,Factory,Drive+_studio.focus,Cheaper,Dearer,
        Pause+(c.rate+1)%4,Follow+(_studio.focus+1)%std::max(1,c.count),0};
    if(!_studio.visiting() && !j.onboard)normal[1]=Office;
    for(int i=0;i<10;++i){
        int key=(_studio.office?office:_studio.editing()?design:normal)[i];
        if(!_gallery.hidden){
            if(i==0)key=100+int(_highlight);
            else if(i==4||i==9||i==7||i==8){
                int delta=(i==9||i==7)?-1:1;
                key=70+(int(_tab)+delta+int(Group::Count))%int(Group::Count);
            }else if(i==5||i==6)key=i==5?29:30;
        }
        if(key && pressed[i]&&!_lastPad[i])[self command:key];
        _lastPad[i]=pressed[i];
    }
    _studio.tick(dt,input);[_rail displayWorld:_studio];
    _mixer->speed=_studio.office?0:j.run.speed;
    if(_studio.office && now>=_uiAt){[_office show:_studio issue:_issue];_uiAt=now+.1;}
    if(now>=_saveAt && !getenv("RAIL_SMOKE"))[self saveCompany];
    _info.stringValue=[NSString stringWithFormat:@"%03d km/h   ·   %d m   ·   %s",int(j.run.speed*3.6+.5),int(j.run.position),names[int(j.train.paint)]];
    _hint.stringValue=@(j.hint());
    if(j.onboard && j.run.automatic && j.view!=View::Seat)_hint.stringValue=@"Auto is driving. Hold Brake to take over.";
    _action.title=j.view==View::Walk?(j.onboard?@"Drive":@"Board"):@"Walk";
    _create.title=j.onboard?@"Driver":@"Choose train";
    _windowSeat.enabled=j.onboard;
    _horn.title=j.train.steam()?@"Whistle":@"Horn";
    _windowSeat.title=j.train.freight()?@"Crew seat":j.train.splitLevel() && j.train.cars>=3?(j.deck==1?@"Lower deck":j.deck==2?@"Front car":@"Upper deck"):@"Window";
    _power.hidden=_brake.hidden=_horn.hidden=!j.onboard;
    _auto.hidden=!j.onboard && !showDesigner;
    _auto.title=!j.onboard?@"Models":j.run.automatic?@"Auto  ●":@"Auto";
    [(NSButton*)[_bar viewWithTag:3] setTitle:_studio.visiting()?@"Ride next":@"Doors"];
    [(NSButton*)[_bar viewWithTag:7] setTitle:_studio.visiting()?@"Company":@"Return"];
    if(_studio.visiting()){
        auto& t=c.trains[_studio.active];
        _auto.title=_studio.manual?@"Auto":@"Take over";
        _name.stringValue=[NSString stringWithFormat:@"LINE %d   /   TO %s   /   %d %s",_studio.active+1,stops[t.destination()],t.load,t.design.freight()?"T":"ABOARD"];
        _hint.stringValue=t.atStation()?(_studio.manual?@"Boarding   ·   Hold Power to leave after boarding":@"Boarding   ·   Your driver will depart soon"):
            (_studio.manual?@"Hold Power to drive. Auto hands back the controls.":@"Your driver is in control. Enjoy the ride.");
        if(t.design.freight() && t.atStation())_hint.stringValue=_studio.manual?@"Loading cargo   ·   Hold Power to leave":@"Loading cargo   ·   Your driver will depart soon";
        _power.hidden=_brake.hidden=!_studio.manual && j.view!=View::Driver;
    }
    _frames++;
    if(self.showsStatistics && now-_profileTime>=5){NSLog(@"Update %.1f Hz",_frames/(now-_profileTime));_profileTime=now;_frames=0;}
}
@end

@interface Delegate:NSObject<NSApplicationDelegate,NSWindowDelegate>
@property(strong) NSWindow* window;
@property(strong) Player* player;
@end
@implementation Delegate
- (void)applicationWillTerminate:(NSNotification*)notification{[_player saveCompany];}
- (BOOL)applicationShouldTerminateAfterLastWindowClosed:(NSApplication*)sender{return YES;}
- (void)applicationDidFinishLaunching:(NSNotification*)notification{
    NSMenu* menu=[NSMenu new];NSMenuItem* app=[menu addItemWithTitle:@"kaitrain2" action:nil keyEquivalent:@""];
    app.submenu=[NSMenu new];[app.submenu addItemWithTitle:@"Quit kaitrain2" action:@selector(terminate:) keyEquivalent:@"q"];
    NSMenuItem* edit=[menu addItemWithTitle:@"Edit" action:nil keyEquivalent:@""];
    edit.submenu=[NSMenu new];
    [edit.submenu addItemWithTitle:@"Copy" action:@selector(copy:) keyEquivalent:@"c"];
    [edit.submenu addItemWithTitle:@"Paste" action:@selector(paste:) keyEquivalent:@"v"];
    [edit.submenu addItemWithTitle:@"Select All" action:@selector(selectAll:) keyEquivalent:@"a"];
    NSApp.mainMenu=menu;
    _player=[[Player alloc]initWithRail:[RailScene new]];
    _player.showsStatistics=NSProcessInfo.processInfo.environment[@"RAIL_STATS"]!=nil;
    _window=[[NSWindow alloc]initWithContentRect:_player.frame styleMask:NSWindowStyleMaskTitled|NSWindowStyleMaskClosable|NSWindowStyleMaskResizable|NSWindowStyleMaskMiniaturizable backing:NSBackingStoreBuffered defer:NO];
    _window.minSize=NSMakeSize(930,580);_window.title=@"kaitrain2  ·  Aobane";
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
