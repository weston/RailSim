#include "NumberPlate.h"

namespace rail {
namespace {
// Pairs of grid coordinates in a six-by-ten unit type case. A slash
// lifts the tool to start a new contour. 'A' is the top of a letter.
std::string_view strokes(char c){
    switch(c){
        case '0':return "01105061695A1A0901";
        case '1':return "073A30/1060";
        case '2':return "08091A5A6967010060";
        case '3':return "0A6A35556461501001";
        case '4':return "505A0363";
        case '5':return "6A0A06566561501001";
        case '6':return "695A2A080110506164551504";
        case '7':return "0A6A20";
        case '8':return "1506091A5A6966551504011050616455";
        case '9':return "01104062695A1A0906155566";
        case 'B':return "000A4A69664505/054563615000";
        case 'c':return "6556160501105061";
        case 'C':return "685A2A0901105062";
        case 'D':return "000A4A68624000";
        case 'E':return "6A0A0060/0555";
        case 'F':return "6A0A00/0555";
        case 'G':return "685A2A09011050626535";
        case 'H':return "000A/0565/606A";
        case 'I':return "0A6A/3A30/0060";
        case 'J':return "1A6A61501002";
        case 'K':return "000A/6A0550";
        case 'L':return "0A0060";
        case '/':return "006A";
        case 'M':return "000A356A60";
        case 'N':return "000A606A";
        case 'O':return "02081A5A6862501002";
        case 'U':return "0A011050616A";
        case 'V':return "0A306A";
        case 'W':return "0A1036506A";
        case 'X':return "006A/0A60";
        case 'Y':return "0A356A/3530";
        case 'Z':return "0A6A0060";
        case 'S':return "696A1A090615556461501001";
        case 'T':return "0A6A/3A30";
        case 'A':return "002A4A60/1454";
        case 'R':return "000A5A69665505/3560";
        case 'P':return "000A5A69665505";
        case ':':return "3736/3433";
        case '.':return "3130";
        case '-':return "0565";
        default:return "";
    }
}
}
void numberPlate(Model& m,V center,V normal,V right,std::string_view text,double height,
                 Surface type,Surface face,bool frame){
    const double scale=height/10.,half=.5*text.size()*9.44*scale;
    auto p=[&](double x,double z,double forward){return center+right*x+V{0,0,z}+normal*forward;};
    if(frame){
        auto plate=[&](Surface surface,double gap,double raised){
            double w=half+gap*scale,h=height*.5+gap*scale;
            m.quad(surface,p(-w,-h,raised),p(w,-h,raised),p(w,h,raised),p(-w,h,raised));
        };
        plate(Iron,3.05,.001);
        plate(type,2.67,.005);
        plate(face,1.89,.008);
        for(int side:{-1,1}){
            V a=p(side*(half+scale),0.,.009);
            m.tube(Alloy,a,a+normal*.009,scale*.619,6);
        }
    }
    auto digit=[](char c){return c=='A'?10:c-'0';};
    double x=-half+1.72*scale;
    for(char c:text){
        auto path=strokes(c);
        V last;
        bool pen=false;
        for(size_t i=0;i<path.size();){
            if(path[i]=='/'){pen=false;i++;continue;}
            V end=p(x+digit(path[i])*scale,(digit(path[i+1])-5)*scale,frame?.014:.007);
            if(pen){
                V d=(end-last).unit()*(scale*.394);
                m.beam(type,last-d,end+d,scale*1.284,scale*1.284);
            }
            last=end;pen=true;i+=2;
        }
        x+=9.44*scale;
    }
}
}
