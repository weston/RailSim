#include "Engines.h"
#include "NumberPlate.h"
#include "CabDetail.h"
#include <algorithm>

namespace rail {
void freightCollector(Model& m,double center,bool single){
    const double x=-center;
    // The M250 has a compact single arm. The twin electric locomotives
    // carry a pair of jointed diamonds over a common roof bus.
    m.box(Alloy,{x,0,3.821},{2.12,1.615,.079});
    for(int k:{-1,1}){
        for(double dx:{-.682,.682}){
            V p{x+dx,k*.565,3.852};
            m.tube(Iron,p,p+V{0,0,.269},.059,10);
            for(int i=0;i<5;i++)m.tube(Linen,p+V{0,0,.011+.048*i},p+V{0,0,.036+.048*i},.093,10);
        }
        m.box(Iron,{x,k*.565,4.146},{1.868,.114,.133});
        m.box(Alloy,{x,k*.565,4.209},{1.851,.16,.03});
        m.tube(Iron,{x+k*.619,-.637,4.181},{x+k*.619,.637,4.181},.068,10);
        for(int side:{-1,1}){
            if(single && side<0)continue;
            V a{x+side*.287,k*.469,4.202},b{x+side*1.463,k*.388,4.707},c{x,k*.275,5.184};
            m.beam(Iron,a,b,.067,.078);
            m.tube(Alloy,b,c,.034,9);
            m.tube(Iron,a-V{side*.372,0,0},b-V{side*.018,0,.079},.016,7);
            m.tube(Alloy,b-V{0,.053,0},b+V{0,.053,0},.069,10);
            m.tube(Iron,c-V{0,.057,0},c+V{0,.057,0},.052,9);
            m.tube(Iron,b,b-V{0,k*.396,0},.022,7);
            if(k>0)m.beam(Alloy,b,c-V{0,.549,0},.021,.025);
        }
        for(double dx:{-.099,.099}){
            m.tube(Alloy,{x+dx,0,5.21},{x+dx,k*.751,5.21},.026,8);
            m.box(Seal,{x+dx,k*.38,5.247},{.058,.764,.026});
            m.tube(single?Alloy:Rust,{x+dx,.748*k,5.209},{x+dx,k*1.019,5.09},.023,8);
            m.tube(Alloy,{x+dx,k*1.019,5.09},{x+dx,k*1.106,4.994},.019,8);
        }
        m.tube(Iron,{x-.157,k*.479,5.184},{x+.157,k*.479,5.184},.038);
    }
    m.tube(Iron,{x,-.651,5.181},{x,.651,5.181},.025,8);
    if(!single){
        // Insulated bus and ceramic standoffs run toward the middle of
        // each half rather than protruding beyond the equipment roof.
        const double side=center<10.?-1.:1.;
        for(double dx:{.991,1.547,2.886}){
            auto at=V{x+side*dx,.794,3.838};
            m.tube(Iron,at,at+V{0,0,.416},.046,9);
            for(int n=0;n<6;n++)
                m.tube(Linen,at+V{0,0,.042+n*.058},at+V{0,0,.076+n*.058},.104,10);
        }
        m.tube(Iron,{x+side*.631,.756,4.178},{x+side*1.024,.794,4.247},.024,8);
        m.tube(Iron,{x+side*.977,.794,4.247},{x+side*2.899,.794,4.247},.024,8);
        m.box(Alloy,{x+side*1.945,0,4.014},{1.029,.996,.261});
        for(int n=0;n<6;n++)m.box(Iron,{x+side*(1.651+.126*n),0,4.149},{.047,.842,.029});
    }
}
namespace {

// Exposed brake deck of the last flatcar. The end frame faces positive X
// during construction. The complete wagon turns around with the tail.
void brakeDeck(Model& m,const Spec& s){
    drawgear(m,s);
    m.box(Iron,{-.114,0,1.036},{.258,2.741,.267});
    m.box(Alloy,{-.477,0,1.212},{.881,2.731,.031});
    for(int i=0;i<15;i++)
        m.box(Iron,{-.082-i*.054,0,1.229},{.013,2.644,.011});
    m.box(Rubber,{.018,0,1.076},{.021,1.631,.204});
    numberPlate(m,{.035,0,1.066},{1,0,0},{0,1,0},"107-28",.11,Shell,Iron,false);
    // Bent yellow rail with broad corner radii, brackets and gussets.
    auto bar=[&](V a,V b){m.tube(Yellow,a,b,.024,8);};
    bar({-.166,-1.148,2.334},{-.166,1.148,2.334});
    for(double side:{-1.,1.}){
        double y=side*1.244;
        auto bend=[&](double t){
            return V{-.166,side*(1.148+.096*std::sin(t)),2.238+.096*std::cos(t)};
        };
        for(int i=0;i<5;i++)bar(bend(.1*pi*i),bend(.1*pi*(i+1)));
        for(double dy:{side*.362,y}){
            V bottom{-.166,dy,1.217};
            bar(bottom,{-.166,dy,dy==y?2.25:2.334});
            m.tube(Iron,bottom,bottom+V{0,0,.146},.044,9);
            m.box(Alloy,bottom+V{0,0,.025},{.213,.122,.037});
        }
        // Corner steps open outwards to the track. No plate hides the hoses.
        for(double dx:{-.144,-.794})
            m.beam(Iron,{dx,y,1.057},{dx,1.457*side,.476},.057,.045);
        for(double z:{.492,.771}){
            m.box(Alloy,{-.472,1.457*side,z},{.703,.193,.042});
            m.box(Yellow,{-.472,1.553*side,z},{.71,.021,.041});
        }
        const double disk=1.007*side;
        m.box(Alloy,{-.074,disk,1.232},{.086,.092,.467});
        m.tube(Iron,{-.107,disk,1.463},{-.012,disk,1.463},.196,28);
        m.tube(Shell,{-.017,disk,1.463},{.003,disk,1.463},.19,28);
        m.tube(Carmine,{0,disk,1.463},{.009,disk,1.463},.17,28);
        for(double dz:{-.157,.157})
            m.tube(Alloy,{.008,disk,1.463+dz},{.013,disk,1.463+dz},.009,6);
        for(double z:{.989,1.095})for(double dy:{.892,1.196})
            m.tube(Alloy,{.007,dy*side,z},{.035,dy*side,z},.019,6);
    }
    // Hand wheel on the inward side of the rail, with an exposed shaft.
    m.box(Iron,{-.175,.358,1.991},{.117,.224,.321});
    m.tube(Alloy,{-.387,.357,1.992},{-.085,.357,1.992},.05);
    m.tube(Seal,{-.201,.351,1.228},{-.201,.351,1.902},.045);
    V hub{-.362,.357,1.992};
    auto rim=[&](int i){
        return hub+V{0,.216*std::sin(i*pi/10),.216*std::cos(i*pi/10)};
    };
    for(int i=0;i<20;i++)m.tube(Yellow,rim(i),rim(i+1),.018,6);
    for(int i=0;i<5;i++)m.tube(Yellow,hub,rim(i*4),.013,6);
    m.tube(Iron,rim(0),rim(0)-V{.124,0,0},.022,8);
}

void bay(Model& m,const Spec& s,double start,double end){
    double span=end-start,x=-(start+end)*.5;
    m.box(Body,{x,0,2.417},{span,3.228,2.399});
    m.box(Alloy,{x,0,3.642},{span,3.236,.083});
    m.box(Iron,{x,0,3.738},{span,2.67,.138});
    for(int k:{-1,1}){
        // The two shades meet on a continuous descending curve that
        // starts at the cab sill and rises towards the rear bulkhead.
        double y=k*1.626;
        for(int i=0;i<16;i++){
            auto q=[&](int j,bool top){
                double t=j/16.;
                double z=top?3.585:1.654+1.498*t*t*(3.-2.*t);
                return V{-start-t*span,y,z};
            };
            m.quad(Paint,q(i,false),q(i+1,false),q(i+1,true),q(i,true));
        }
        for(double v:{.312,.356,.677,.808}){
            double dx=start+v*span;
            m.box(Body,{-dx,y+.011*k,2.401},{.018,.015,2.365});
        }
        for(double z:{1.745,2.916}){
            m.box(Iron,{-end+.551,y+.026*k,z},{.672,.043,.578});
            for(int i=0;i<9;i++)
                m.box(Body,{-end+.551,y+.056*k,z-.238+i*.059},{.619,.031,.026});
        }
        m.box(Alloy,{x,y,1.253},{span,.055,.136});
        numberPlate(m,{x-.12,y+.036*k,2.196},{0,double(k),0},{-double(k),0,0},"M250",.224,Shell,Body,false);
        for(int i=0;i<3;i++)
            m.beam(Shell,{x-.718+.183*i,y+.051*k,1.718},{x-.247+.183*i,y+.051*k,1.983},.021,.076);
    }
    m.box(Iron,{-end+.074,0,3.717},{.169,2.776,.327});
    m.box(Shadow,{-end+.105,0,2.384},{.278,1.065,2.172});
    for(double t:{.25,.62}){
        m.box(Iron,{-start-t*span,0,.718},{1.59,2.413,.501});
        m.box(Alloy,{-start-t*span,0,.761},{1.49,2.431,.255});
    }
    m.box(Alloy,{-s.nose()-.043,0,.899},{2.871,2.562,.108});
}

void container(Model& m,double cx,double size,bool parcel,int i,bool exposed){
    const Surface color=parcel?Blue:i==2?Shell:i==1?Roof:Carmine;
    const Surface frame=parcel?Body:i==2?Zinc:color;
    double half=size*.5;
    m.box(color,{cx,0,2.409},{size,2.438,2.382});
    // Corrugated sheeting with stepped returns. Keep only the outward
    // faces, so a stack of five boxes costs less than separate battens.
    for(int k:{-1,1}){
        auto p=[&](double dx,double height,double gap){return V{cx+dx,k*(1.22+gap),height};};
        const int ribs=int(size/(parcel?.196:.22));
        double pitch=(size-.282)/ribs;
        for(int j=0;j<ribs;j++){
            double x=-half+.141+(j+.5)*pitch;
            for(int side:{-1,0,1}){
                double a=x+pitch*(side<0?-.407:side>0?.214:-.214);
                double b=x+pitch*(side>0?.407:side<0?-.214:.214);
                double u=side<0?0.:.033,v=side>0?0.:.033;
                m.quad(color,p(a,1.27,u),p(b,1.27,v),p(b,3.543,v),p(a,3.543,u));
            }
        }
        for(double z:{1.273,3.548})m.box(frame,p(0,z,0.),{size+.057,.099,.115});
        for(double dx:{half-.051,-half+.051}){
            m.box(frame,p(dx,2.402,0.),{.116,.139,2.402});
            for(double z:{1.278,3.534}){
                m.box(Alloy,p(dx,z,.043),{.112,.064,.11});
                m.box(Iron,p(dx,z,.078),{.057,.019,.037});
            }
        }
        if(parcel){
            m.box(Shell,p(0,2.891,.034),{size-.219,.026,.213});
            m.box(Body,p(0,2.671,.035),{size-.219,.027,.217});
            for(int j=-1;j<2;j++){
                m.beam(Stripe,p(-.766+j*.55,1.531,.047),p(.662+j*.55,2.657,.047),.024,.158);
            }
            m.box(Zinc,p(0,1.361,.029),{size-.216,.062,.069});
        }else{
            // Split side-loading doors with latch bars and inspection seals.
            m.box(Shadow,p(0,2.409,.046),{.044,.046,2.187});
            for(double dx:{-.296,.296}){
                m.tube(Alloy,p(dx,1.302,.064),p(dx,3.474,.064),.022,7);
                for(double z:{1.457,1.978,3.355})m.box(frame,p(dx,z,.084),{.117,.035,.068});
                m.beam(Alloy,p(dx,1.794,.091),p(dx*1.812,1.738,.092),.029,.046);
            }
            for(double dx:{half-.134,-half+.134}){
                for(double z:{1.643,2.43,3.174})m.box(Iron,p(dx,z,.057),{.129,.041,.074});
            }
        }
        // Tare card, small hazard diamond, striped lift points and ID.
        double dx=half-.537;
        m.box(Shell,p(dx,3.163,.049),{.534,.028,.259});
        for(int j=0;j<4;j++)m.box(Iron,p(dx,3.085+j*.054,.067),{.431-j*.044,.009,.023});
        m.quad(Yellow,p(dx,2.891,.048),p(dx+.11,2.781,.048),p(dx,2.671,.048),p(dx-.11,2.781,.048));
        for(double x:{-.197*size,.197*size}){
            m.box(Iron,p(x,1.276,.063),{.298,.017,.063});
            m.box(Yellow,p(x+.181,1.276,.063),{.049,.021,.093});
        }
        if(!parcel){
            Surface ink=i==2?Blue:Shell;
            numberPlate(m,p(-.257*size,2.979,.052),{0,double(k),0},{-double(k),0,0},
                         i==0?"19D":i==1?"20D":i==2?"20E":i==3?"19F":"19D",.166,ink,color,false);
        }
        // End doors and roof ribs are visible from the upper orbit.
        for(double y:{-.941,-.267,.267,.941}){
            double x=cx+k*(half+.031);
            m.tube(Alloy,{x,y,1.302},{x,y,3.494},.024,8);
            for(double z:{1.422,3.282})m.box(frame,{x,y,z},{.057,.088,.071});
        }
        for(double y:{-.564,.564})
            m.box(frame,{cx+k*(half+.013),y,2.407},{.029,1.063,2.072});
    }
    for(double dx=-half+.27;dx<half-.11;dx+=.289)
        m.box(frame,{cx+dx,0,3.613},{.077,2.271,.031});
    if(!exposed)return;
    // The outward-facing doors warrant their own seals and locks. Avoid
    // repeating hidden hardware between adjacent containers.
    const double x=cx+half;
    m.box(Rubber,{x+.032,0,2.409},{.027,.058,2.231});
    for(double z:{1.27,3.547})m.box(frame,{x+.011,0,z},{.073,2.418,.102});
    for(double side:{-1.,1.}){
        m.box(Rubber,{x+.012,1.123*side,2.4},{.032,.033,2.252});
        m.box(frame,{x+.044,1.177*side,2.4},{.076,.092,2.252});
        for(double z:{1.419,2.387,3.352}){
            m.box(Alloy,{x+.063,1.068*side,z},{.035,.246,.065});
            m.tube(Iron,{x+.092,1.121*side,z-.063},{x+.092,1.121*side,z+.063},.029,8);
        }
        for(double y:{.267*side,.941*side}){
            m.tube(Alloy,{x+.057,y,1.306},{x+.057,y,3.514},.025,8);
            for(double z:{1.374,2.428,3.399})
                m.box(Iron,{x+.081,y,z},{.036,.113,.065});
            double far=y+(std::abs(y)<.3?.283:-.283)*side;
            double z=std::abs(y)<.3?1.862:1.716;
            m.beam(Alloy,{x+.071,y,z},{x+.126,far,z-.025},.03,.041);
            m.box(Yellow,{x+.12,far,z-.033},{.055,.066,.113});
        }
        for(double dy:{.187,.386,.635,.831})
            m.box(color,{x+.048,side*dy,2.36},{.023,.115,.497});
    }
    const auto ink=i==2?Blue:Shell;
    numberPlate(m,{x+.046,.582,3.097},{1,0,0},{0,1,0},i==2?"20E":"20D",.144,ink,frame,false);
    numberPlate(m,{x+.046,.582,2.927},{1,0,0},{0,1,0},"18452",.091,ink,frame,false);
    m.box(Shell,{x+.05,-.605,3.041},{.024,.422,.312});
    for(int j=0;j<5;j++)
        m.box(Iron,{x+.066,-.605,3.143-j*.045},{.009,.352-.016*j,j?.018:.032});
}
}

void freightBed(Model& m,const Spec& s,double start,bool trailer){
    const bool parcel=s.series==Series::M250;
    const double end=s.length();
    bool motor=parcel && start>0.;
    if(motor){
        const double finish=end-10.718;
        bay(m,s,start,finish);
        start=finish;
    }
    double span=end-start,x=-(start+end)*.5;
    m.box(Iron,{x,0,1.099},{span,2.56,.151});
    m.box(Alloy,{x,0,1.181},{span,2.721,.041});
    if(!trailer){
        m.box(Iron,{-end-.195,0,.761},{.689,.245,.211});
        m.box(Alloy,{-end-.341,0,.793},{.345,.41,.24});
    }else{
        m.box(Iron,{-end+.051,0,.869},{.442,.354,.329});
        m.box(Seal,{-end-.032,0,.819},{.299,.52,.303});
    }
    const bool last=trailer && !start;
    if(last)brakeDeck(m,s);
    else if(!start){
        m.box(Iron,{-.066,0,.853},{.372,.44,.328});
        m.box(Seal,{.023,0,.821},{.206,.562,.316});
    }
    if(!motor)for(double t:{.41,.67}){
        double cx=-start-span*t;
        m.tube(Iron,{cx,-1.06,.724},{cx,1.06,.724},.237,14);
        for(double y:{-.761,.761})
            m.tube(Alloy,{cx,y,.724},{cx,y+.057,.724},.249,12);
    }
    int count=parcel?(motor?1:2):std::clamp(int(span/3.827),1,5);
    const double first=start+(last?.98:.233);
    double pitch=(end-.233-first)/count;
    // Give each service its own load order. Keep a light or slate end
    // behind the two red reflector discs on the trailing wagon.
    const int order=s.series==Series::EF210?0:s.series==Series::EH500?1:3;
    for(int i=0;i<count;i++){
        int index=(i+order)%5;
        if(last)index=(i+(s.series==Series::EH500?1:2))%5;
        container(m,-first-(i+.5)*pitch,pitch-.162,parcel,index,last&&!i);
    }
    for(int k:{-1,1}){
        double y=k*1.334;
        m.box(Iron,{x,y,1.093},{span,.102,.176});
        m.box(Alloy,{x,y,.962},{span,.116,.066});
        double from=motor?start+.346:std::max(start+.36,4.927),to=end-4.94;
        m.box(Iron,{-(from+to)*.5,y,.569},{to-from,.094,.093});
        int slots=std::max(2,int((to-from)/1.083));
        double step=(to-from)/slots;
        for(int i=0;i<=slots;i++){
            double cx=-from-i*step;
            m.box(Iron,{cx,y,.746},{.321,.102,.417});
            for(int d:{-1,1}){
                for(double z:{.611,.909})
                    m.beam(Iron,{cx+d*.131,y,.754},{cx+d*.265,y,z},.089,.164);
            }
        }
        for(double pos:{from,to})m.beam(Iron,{-pos,y,.534},{-pos+(pos==from?.54:-.54),y,.974},.119,.162);
        for(int i=0;i<count;i++){
            double x=-first-(i+.5)*pitch;
            for(double side:{-.467,.467})m.box(Yellow,{x+side*pitch,k*1.361,1.156},{.15,.092,.089});
        }
        m.box(Shell,{-end+.648,k*1.396,1.087},{.806,.019,.116});
    }
}
}
