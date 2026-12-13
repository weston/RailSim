#pragma once
#import <AppKit/AppKit.h>
#include "Play.h"

enum OfficeAction {
    Office=40,Factory,Platform,Purchase,Cheaper,Dearer,Pause,Normal,Fast,Express,
    Follow=50,Ride=53,Drive=56,Survey=59
};
NSString* yen(rail::Yen amount);
@interface CompanyPanel:NSObject
@property(readonly) NSView *header,*board;
- (instancetype)initWithParent:(NSView*)parent;
- (void)show:(const rail::Play&)play issue:(NSString*)issue;
@end
