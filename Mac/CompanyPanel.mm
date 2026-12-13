#import "CompanyPanel.h"
#import "Widgets.h"
using namespace rail;

NSString* yen(Yen amount){
    static NSNumberFormatter* number;
    if(!number){
        number=[NSNumberFormatter new];number.numberStyle=NSNumberFormatterDecimalStyle;
        number.locale=[NSLocale localeWithLocaleIdentifier:@"en_US"];
    }
    return [@"¥" stringByAppendingString:[number stringFromNumber:@(amount)]];
}
namespace {
constexpr unsigned mint=0x80ecd0, muted=0xa1b8c8;
NSView* block(NSView* parent,NSRect rect,unsigned rgb,int radius){
    NSView* v=[[NSView alloc]initWithFrame:rect];
    v.wantsLayer=YES;v.layer.backgroundColor=color(rgb).CGColor;v.layer.cornerRadius=radius;
    [parent addSubview:v];return v;
}
}
@implementation CompanyPanel {
    NSTextField *_cash,*_day,*_profit,*_breakdown,*_riders,*_advice,*_estimate,*_plan,*_fare;
    NSTextField *_town[2],*_queue[2],*_load[3],*_income[3],*_destination[3];
    NSView *_row[3],*_dot[3],*_stroke[3];
    NSButton *_inspect[2],*_order,*_rate[4],*_selectTrain[3],*_lower,*_raise;
    NSImageView* _card;
    Series _lastSeries;
}
- (instancetype)initWithParent:(NSView*)parent{
    if(!(self=[super init]))return nil;
    _lastSeries=Series::Count;
    _header=panel(parent,NSMakeRect(282,706,876,84));
    _header.autoresizingMask=NSViewMinXMargin|NSViewMaxXMargin|NSViewMinYMargin;
    label(_header,NSMakeRect(21,50,160,19),@"MIDORI RAILWAY",13,mint);
    _cash=label(_header,NSMakeRect(19,14,179,33),@"",25);
    _day=label(_header,NSMakeRect(206,49,205,20),@"",14,muted);
    _profit=label(_header,NSMakeRect(206,15,190,30),@"",22,mint);
    _riders=label(_header,NSMakeRect(391,48,224,21),@"",15);
    _breakdown=label(_header,NSMakeRect(391,19,247,20),@"",14,muted);
    for(int i=0;i<4;i++){
        _rate[i]=button(_header,Pause+i,(@[@"Ⅱ",@"1×",@"4×",@"12×"])[i],NSMakeRect(634+i*56,21,50,42),parent);
        _rate[i].toolTip=i?@"Simulation speed":@"Pause services";
    }
    _board=panel(parent,NSMakeRect(282,20,876,227));
    _board.autoresizingMask=NSViewMinXMargin|NSViewMaxXMargin|NSViewMaxYMargin;
    for(int i=0;i<2;i++){
        int x=i?456:19;
        _town[i]=label(_board,NSMakeRect(x,0,181,25),@(stops[i]),19);
        _queue[i]=label(_board,NSMakeRect(x,0,181,19),@"",14,mint);
        _inspect[i]=button(_board,Survey+i,@"View",NSMakeRect(i?454:138,0,60,37),parent);
        _inspect[i].font=[NSFont systemFontOfSize:13 weight:NSFontWeightSemibold];
        _inspect[i].toolTip=@"See this station and its growing neighborhood";
        if(i)_town[i].alignment=_queue[i].alignment=NSTextAlignmentRight;
    }
    for(int i=0;i<3;i++){
        _stroke[i]=block(_board,NSMakeRect(205,0,242,3),0x486170,1);
        _dot[i]=block(_board,NSMakeRect(205,0,17,7),mint,3);
    }
    _lower=button(_board,Cheaper,@"–",NSMakeRect(658,0,41,40),parent);
    _raise=button(_board,Dearer,@"+",NSMakeRect(816,0,41,40),parent);
    _fare=label(_board,NSMakeRect(702,0,110,24),@"",16);_fare.alignment=NSTextAlignmentCenter;
    _advice=label(_board,NSMakeRect(20,14,837,21),@"",15,mint);
    _card=[[NSImageView alloc]initWithFrame:NSMakeRect(17,53,96,55)];
    _card.wantsLayer=YES;_card.layer.cornerRadius=8;_card.layer.masksToBounds=YES;
    [_board addSubview:_card];
    _plan=label(_board,NSMakeRect(126,81,325,25),@"",17);
    _estimate=label(_board,NSMakeRect(126,56,348,20),@"",13,muted);
    button(_board,Platform,@"Test track",NSMakeRect(471,57,102,45),parent);
    button(_board,Factory,@"Factory",NSMakeRect(582,57,94,45),parent);
    _order=button(_board,Purchase,@"",NSMakeRect(685,57,172,45),parent,YES);
    for(int i=0;i<maxServices;i++){
        auto row=_row[i]=block(_board,NSMakeRect(17,0,842,47),0x162a3a,10);
        _selectTrain[i]=button(row,Follow+i,@"",NSMakeRect(5,4,133,39),parent);
        _selectTrain[i].toolTip=@"Follow this service from above";
        _destination[i]=label(row,NSMakeRect(151,12,174,22),@"",15);
        _load[i]=label(row,NSMakeRect(320,12,155,22),@"",15,muted);
        _income[i]=label(row,NSMakeRect(473,12,177,22),@"",14,mint);
        button(row,Ride+i,@"Ride",NSMakeRect(654,4,86,39),parent);
        button(row,Drive+i,@"Drive",NSMakeRect(748,4,88,39),parent);
    }
    return self;
}
- (void)show:(const Play&)play issue:(NSString*)issue{
    _board.hidden=_header.hidden=!play.office;
    if(!play.office)return;
    auto& c=play.company;
    auto& draft=play.game.train;
    auto quote=estimate(draft);
    _cash.stringValue=yen(c.cash());
    _day.stringValue=[NSString stringWithFormat:@"Day %d   ·   Profit",c.day()];
    _profit.stringValue=yen(c.today.profit());
    bool goods=draft.freight() || c.today.tonnes;
    for(int i=0;i<c.count;i++)goods=goods||c.trains[i].design.freight();
    _riders.stringValue=goods?[NSString stringWithFormat:@"%lld riders   ·   %lld t today",(long long)c.today.riders,(long long)c.today.tonnes]:
        [NSString stringWithFormat:@"%lld passengers today",(long long)c.today.riders];
    _breakdown.stringValue=[NSString stringWithFormat:@"%@ in    %@ out",yen(c.today.sales()),yen(c.today.operations)];
    for(int i=0;i<4;i++){
        _rate[i].layer.backgroundColor=color(i==c.rate?mint:0x293946).CGColor;
        _rate[i].contentTintColor=color(i==c.rate?0x092820:0xffffff);
    }
    CGFloat h=184+55*c.count;
    [_board setFrameSize:NSMakeSize(876,h)];
    for(int i=0;i<2;i++){
        auto& t=c.towns[i];CGFloat x=i?456:19;
        [_town[i] setFrameOrigin:NSMakePoint(x,h-39)];
        [_queue[i] setFrameOrigin:NSMakePoint(x,h-61)];
        _town[i].stringValue=@(stops[i]);
        [_inspect[i] setFrameOrigin:NSMakePoint(i?454:138,h-56)];
        _inspect[i].title=play.survey==i?@"Back":@"View";
        _queue[i].stringValue=goods?[NSString stringWithFormat:@"%d  ·  %d t",t.waiting,t.goods]:[NSString stringWithFormat:@"%d waiting",t.waiting];
        _queue[i].toolTip=@"Passengers waiting and tonnes ready for shipment";
    }
    [_lower setFrameOrigin:NSMakePoint(658,h-57)];[_raise setFrameOrigin:NSMakePoint(816,h-57)];
    [_fare setFrameOrigin:NSMakePoint(702,h-50)];
    _fare.stringValue=[NSString stringWithFormat:@"Fare  %@",yen(c.fare)];
    _lower.enabled=c.fare>250;_raise.enabled=c.fare<600;
    for(int i=0;i<maxServices;i++){
        _row[i].hidden=_dot[i].hidden=i>=c.count;
        _stroke[i].hidden=i>0 && i>=c.count;
        CGFloat y=h-39+(std::max(c.count,1)-1)*5-i*10;
        [_stroke[i] setFrameOrigin:NSMakePoint(205,y)];
        _stroke[i].layer.backgroundColor=color(c.open?0x537288:0x324453).CGColor;
        if(i>=c.count)continue;
        auto& t=c.trains[i];
        auto& s=t.design;
        [_dot[i] setFrameOrigin:NSMakePoint(205+225*t.run.position/endOfLine,y-2)];
        _dot[i].layer.backgroundColor=color(colors[int(s.paint)]).CGColor;
        [_row[i] setFrameOrigin:NSMakePoint(17,116+(c.count-i-1)*55)];
        _selectTrain[i].title=[NSString stringWithFormat:@"%d    %s",i+1,s.type().code];
        _selectTrain[i].layer.borderWidth=i==play.focus && play.survey<0?2:0;
        _selectTrain[i].layer.borderColor=color(mint).CGColor;
        _destination[i].stringValue=t.replacement?@"Swap booked":t.atStation()?(s.freight()?@"Loading":@"Boarding"):[NSString stringWithFormat:@"→ %s   %d km/h",stops[t.destination()],int(t.run.speed*3.6)];
        _load[i].stringValue=[NSString stringWithFormat:@"%d / %d %s",t.load,estimate(s).capacity,s.freight()?"t":"aboard"];
        _income[i].stringValue=[NSString stringWithFormat:@"%@ profit",yen(t.total.profit())];
    }
    if(_lastSeries!=draft.series){
        _lastSeries=draft.series;
        NSString* path=[NSString stringWithFormat:@"Art/Fleet/%s.jpg",draft.type().code];
        _card.image=[[NSImage alloc]initWithContentsOfURL:[NSBundle.mainBundle.resourceURL URLByAppendingPathComponent:path]];
    }
    _plan.stringValue=c.open?[NSString stringWithFormat:@"%s   ·   %s   ·   %d cars",draft.type().code,names[int(draft.paint)],draft.cars]:@"Aobane to Hinode   ·   1.28 km";
    _estimate.stringValue=c.open?[NSString stringWithFormat:@"%d %s  ·  %@ per trip%@",quote.capacity,draft.freight()?"tonnes":"riders",yen(quote.running()),c.count<maxServices&&c.count?@"  ·  + track":@""]:@"New line   ·   Two stations   ·   Driver included";
    bool full=c.count>=maxServices;
    auto cost=play.quote();
    _order.enabled=cost>0 && c.cash()>=cost;
    auto& current=c.trains[play.focus];
    _order.layer.backgroundColor=color(_order.enabled?0x70e8c6:0x31485a).CGColor;
    _order.contentTintColor=color(_order.enabled?0x092820:0xc6d6dc);
    if(full){
        _order.title=cost?[NSString stringWithFormat:@"Swap %d   %@",play.focus+1,yen(cost)]:
            current.replacement?@"Swap booked":@"In service";
        _order.toolTip=@"Trade in this train after the next arrival. Its design goes back to the factory.";
    }else _order.title=[NSString stringWithFormat:@"%@  %@",c.open?@"Build":@"Buy line",yen(cost)];
    if(!full)_order.toolTip=c.open?@"Manufacture this design and start passenger service":@"Purchase the track and both platforms";
    if(play.survey>=0 && !issue){
        auto& town=c.towns[play.survey];
        int targets[]={200,650,1500};
        _advice.stringValue=town.level()==3?@"This town has three new neighborhoods. Watch for bigger crowds!":
            [NSString stringWithFormat:@"%s   ·   %lld arrivals and tonnes   ·   %lld more for a new neighborhood.",
            stops[play.survey],(long long)town.traffic(),(long long)(targets[town.level()]-town.traffic())];
        return;
    }
    if(full && !issue){
        if(current.replacement)_advice.stringValue=[NSString stringWithFormat:@"Train %d will switch to your %s design at the next stop.",play.focus+1,current.replacement->type().code];
        else if(!cost)_advice.stringValue=@"All tracks are in use. Pick a train number and change the factory design to swap trains.";
        else if(cost>c.cash())_advice.stringValue=[NSString stringWithFormat:@"Earn %@ more to replace train %d. Try 12× to speed up the trip.",yen(cost-c.cash()),play.focus+1];
        else _advice.stringValue=[NSString stringWithFormat:@"Swap train %d at its next stop. The old design returns to the factory.",play.focus+1];
        return;
    }
    _advice.stringValue=issue?:(!full && cost>c.cash()?[NSString stringWithFormat:@"Earn %@ more for this train and track. Try 12× to speed up the trip.",yen(cost-c.cash())]:@(c.advice()));
}
@end
