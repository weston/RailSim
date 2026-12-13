#pragma once
#import <AppKit/AppKit.h>
#import <SceneKit/SceneKit.h>
#import <Metal/Metal.h>
#include "Geometry.h"

@interface RailScene : NSObject
@property(nonatomic,readonly) SCNScene* scene;
@property(nonatomic,readonly) SCNNode* camera;
- (void)rebuild:(const rail::Spec&)spec;
- (void)update:(const rail::Journey&)journey;
- (void)capture:(NSString*)folder;
@end
