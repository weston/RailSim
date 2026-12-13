#pragma once
#import <AppKit/AppKit.h>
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
