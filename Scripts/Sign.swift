// Rasterize original station wayfinding artwork with macOS text layout.
import AppKit
let station=CommandLine.arguments.dropFirst().first ?? "Aobane"
let east=station=="Hinode", test=station=="Aobane"
let w=2048, h=576
let bmp=NSBitmapImageRep(bitmapDataPlanes:nil,pixelsWide:w,pixelsHigh:h,bitsPerSample:8,
                          samplesPerPixel:4,hasAlpha:true,isPlanar:false,colorSpaceName:.deviceRGB,
                          bytesPerRow:0,bitsPerPixel:0)!
let context=NSGraphicsContext(bitmapImageRep:bmp)!
NSGraphicsContext.current=context
func ink(_ hex:Int) -> NSColor {
    NSColor(srgbRed:CGFloat(hex >> 16)/255,green:CGFloat(hex >> 8 & 255)/255,blue:CGFloat(hex & 255)/255,alpha:1)
}
func rect(_ x:Int,_ y:Int,_ width:Int,_ height:Int,_ c:Int) {
    ink(c).setFill()
    NSBezierPath(rect:NSRect(x:x,y:y,width:width,height:height)).fill()
}
func text(_ value:String,_ x:Int,_ y:Int,_ size:CGFloat,_ c:Int,_ bold:Bool=true) {
    let font=NSFont.systemFont(ofSize:size,weight:bold ? .bold:.medium)
    (value as NSString).draw(at:NSPoint(x:x,y:y),withAttributes:[.font:font,.foregroundColor:ink(c)])
}
let white=0xf7f8f1,blue=0x102736,sea=east ? 0xc35229:0x008e80
rect(0,0,w,h,blue)
rect(0,0,w,112,sea)
rect(40,150,370,388,white)
text(test ? "1":"M",test ? 127:82,149,312,blue)
text(east ? "日  出":"青  羽",476,259,207,white)
text(east ? "Hinode":"Aobane",489,138,115,white,false)
rect(1170,166,4,340,0x577283)
text("みどり線",1248,347,94,white)
text("Midori Line",1249,237,69,white,false)
text(east ? "←":"→",1736,225,188,white)
text(east ? "DR   02":"DR   01",60,17,61,white)
text(east ? "ひので":"あおばね",507,20,55,white)
text(test ? "Test line":"Local",1689,22,53,white,false)
context.flushGraphics()
try bmp.representation(using:.png,properties:[:])!.write(to:URL(fileURLWithPath:"Art/\(station).png"))
