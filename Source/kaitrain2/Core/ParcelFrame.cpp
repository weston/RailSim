#include "Parcels.h"
#include "Engines.h"
#include "NumberPlate.h"
#include "CoachPanes.h"

namespace rail::parcel {
namespace {
// The powered frames have a row of through-holes below the box.
// Form the inside web and the four radiused returns as real openings.
void web(Model& m,int k,double d,double span){
    auto at=[&](int j,bool inner){
        int corner=j/4;
        double a=pi*(corner-2.)*.5+(j%4)*pi/6.;
        return V{-d+(corner==1 || corner==2?.291:-.291)+.083*std::cos(a),
                 k*(inner?1.402:1.453),.638+(corner>=2?.059:-.059)+.083*std::sin(a)};
    };
    auto edge=[&](int corner,bool in){
        return V{-d+(corner==1 || corner==2?1:-1)*span*.5,k*(in?1.402:1.453),corner>=2?.97:.317};
    };
    for(int i=0;i<16;i++){
        int j=(i+1)%16;
        auto a=at(i,false),b=at(j,false);
        m.quad(CabSlate,a,b,at(j,true),at(i,true));
        for(bool inner:{false,true}){
            auto p=edge(i/4,inner),q=edge(j/4,inner);
            auto side=inner?Iron:Zinc;
            m.triangle(side,p,at(i,inner),at(j,inner));
            if(i/4!=j/4)m.triangle(side,p,at(j,inner),q);
        }
    }
}

void deckFrame(Model& m,const Spec& s,int car){
    const bool motor=s.parcelMotor(car);
    const double len=s.length(car),x=-len*.5;
    const double width=motor?1.547:1.567;
    // Keep space between bogies for swing. End sills, air lines and
    // cast corner locks run under the 1,000 mm loading plane.
    const double start=car?0.:.418;
    m.box(Iron,{x-start*.5,0,.939},{len-start,width*2.,.095});
    m.box(Zinc,{x-start*.5,0,.993},{len-start,width*2.+.029,.014});
    for(int k:{-1,1}){
        auto pt=[&](double d,double y,double z){return V{-d,y*k,z};};
        const double a=car==0?5.388:5.087,b=len-5.061;
        m.box(CabSlate,pt((a+b)*.5,.257,.669),{b-a,.081,.524});
        m.box(Zinc,pt((a+b)*.5,width-.092,.326),{b-a,.211,.051});
        if(motor){
            double pitch=(b-a)/8;
            for(int i=0;i<8;i++)web(m,k,a+(i+.5)*pitch,pitch);
        }else{
            m.box(Zinc,pt((a+b)*.5,width-.092,.617),{b-a,.063,.542});
            m.box(Iron,pt((a+b)*.5,width-.048,.603),{b-a-.081,.029,.419});
            m.box(Zinc,pt((a+b)*.5,width-.019,.594),{b-a-.147,.038,.362});
            // T260 carries the additional monitor box.
            if(car%2==0 && k>0){
                m.box(CabSlate,pt(a+.894,width-.031,.659),{1.121,.103,.441});
                m.box(Iron,pt(a+.894,width+.021,.671),{.968,.026,.291});
                for(double d:{.495,1.27})m.box(Silver,pt(a+d,width+.046,.71),{.052,.024,.135});
            }
            for(double d:{a+.378,(a+b)*.5,b-.374}){
                m.box(Zinc,pt(d,width-.073,.623),{.059,.183,.561});
                for(double z:{.424,.814})
                    m.tube(Iron,pt(d,width+.014,z),pt(d,width+.041,z),.016,6);
            }
        }
        for(bool tail:{false,true}){
            double d=tail?b:a,sign=tail?1.:-1.;
            auto q=[&](double shift,double z){return pt(d+sign*shift,width-.095,z);};
            m.quad(Zinc,q(0,.343),q(.767,.853),q(.766,.931),q(0,.931));
            m.beam(Iron,q(0,.343),q(.767,.853),.052,.054);
            m.box(Iron,pt(d,width-.072,.638),{.045,.196,.62});
            const double edge=tail?len:start;
            m.box(Zinc,pt(.5*(edge+d),width,.92),{std::abs(d-edge),.043,.143});
            if(tail || car){
                m.box(Iron,pt(edge-sign*.126,.91,.752),{.252,.899,.311});
                m.tube(CabSlate,pt(edge-sign*.021,.982,.819),pt(edge+sign*.134,.982,.819),.045,8);
                m.tube(Rubber,pt(edge+sign*.134,.982,.819),pt(edge+sign*.302,.913,.437),.034,8);
                m.tube(Rubber,pt(edge+sign*.302,.913,.437),pt(edge+sign*.402,.818,.409),.034,8);
            }
        }
        for(int i=0;i<count(car);i++){
            double center=bay(car,i);
            for(double sign:{-1.,1.}){
                V p=pt(center+sign*(half-.084),1.399,1.);
                m.box(Iron,p,{.211,.242,.033});
                m.box(Yellow,p+V{0,k*.113,.04},{.115,.048,.131});
                m.box(CabSlate,p+V{0,k*.132,-.049},{.196,.029,.064});
            }
        }
        for(int i=0;i<5;i++)m.box(CabSlate,pt(a+.251+(b-a-.502)*.25*i,.859,.786),{.05,1.24,.231});
        for(double y:{.451,.601})m.tube(Iron,pt(a-.296,y,.61),pt(b+.443,y,.61),.034,7);
        if(!motor){
            m.tube(Iron,pt(a+.936,1.444,.929),pt(a+1.672,1.444,.929),.039,8);
            for(int j=0;j<4;j++)
                m.tube(Alloy,pt(a+.947+j*.184,1.444,.929),pt(a+1.014+j*.184,1.444,.929),.055,8);
        }
    }
    for(int i=car?0:1;i<2;i++){
        const double x=i?-len:0.,sgn=i?-1.:1.;
        m.box(Iron,{x+sgn*.094,0,.816},{.486,.265,.154});
        m.box(CabSlate,{x+sgn*.327,0,.819},{.146,.372,.217});
        m.tube(Iron,{x+sgn*.312,0,.736},{x+sgn*.312,0,.941},.084,9);
    }
    if(!motor)for(double d:{7.164,12.439}){
        m.tube(CabSlate,{-d,-1.221,.717},{-d,1.221,.717},.164,14);
        for(double y:{-.823,.808})
            m.tube(Iron,{-d,y,.717},{-d,y+.061,.717},.182,14);
    }
}

void slats(Model& m,int k,double center,double z,double w,double h){
    auto p=[&](double y,double rise){return V{-center,k*y,z+rise};};
    m.box(Iron,p(1.661,0),{w+.077,.033,h+.071});
    m.box(Seal,p(1.684,0),{w,.019,h});
    int steps=std::max(4,int(h/.064));
    for(int j=0;j<steps;j++)
        m.box(CabSlate,p(1.711,h*((j+.5)/steps-.5)),{w,.052,.021});
    for(double dx:{-.5,.5})m.box(Body,p(1.702,0)+V{dx*w,0,0},{.033,.065,h+.059});
    if(w>1.)m.box(Iron,p(1.724,0),{.041,.021,h+.043});
}

void hatch(Model& m,int k,double d){
    m.box(Iron,{-d,k*1.656,2.258},{.762,.014,2.019});
    m.box(Body,{-d,k*1.664,2.258},{.721,.018,1.977});
    m.box(Seal,{-d,k*1.677,2.698},{.481,.014,.814});
    m.box(CabSlate,{-d,k*1.685,2.698},{.413,.014,.751});
    for(int j:{-1,1}){
        V base={-d+j*.512,k*1.678,1.308};
        m.tube(Body,base,base+V{0,k*.058,0},.017,7);
        m.tube(Body,base+V{0,k*.058,0},base+V{0,k*.058,1.781},.017,7);
        m.tube(Paint,base+V{0,k*.058,1.781},base+V{0,0,1.781},.017,7);
    }
    m.box(Alloy,{-d+.208,k*1.707,2.119},{.139,.049,.024});
}

void switchgear(Model& m,int k,double a,double b,bool cab,bool far,bool even){
    const double x=-(a+b)*.5,len=b-a;
    m.box(Body,{x,k*1.582,2.298},{len,.136,2.194});
    m.box(Paint,{x,k*1.575,3.452},{len,.15,.173});
    m.box(Alloy,{x,k*1.541,1.111},{len,.218,.213});
    // Rising colour division above the two air inlets on the cab car.
    auto edge=[&](int i,double v){
        double t=i/40.,z;
        if(cab)z=2.029+.914*(.5-.5*std::cos(t*pi))+.109*std::sin(2*t*pi);
        else z=2.941+.164*std::sin((far?2.-t:t)*pi*1.24);
        return V{-a-len*t,k*1.653,v?3.478:z};
    };
    for(int j=0;j<40;j++)m.quad(Paint,edge(j,0),edge(j,1),edge(j+1,1),edge(j+1,0));
    for(int n:{-1,1}){
        const double d=x+len*.492*n;
        m.box(CabSlate,{d,k*1.66,2.361},{.012,.016,2.296});
        for(double z:{1.093,3.369})m.tube(Alloy,{d,1.659*k,z},{d,1.684*k,z},.019,6);
    }
    const V outward={0,double(k),0},right={-double(k),0,0};
    if(cab){
        hatch(m,k,b-.764);
        slats(m,k,b-2.219,1.811,1.215,.874);
        slats(m,k,a+.784,1.636,1.053,.508);
        for(double y:{a+.66,a+1.58}){
            m.box(Iron,{-y,1.659*k,2.492},{.847,.016,.72});
            m.box(Body,{-y,1.677*k,2.492},{.811,.023,.681});
            m.box(Alloy,{-y+.272,1.698*k,2.356},{.146,.024,.032});
        }
        numberPlate(m,{x+.172,1.674*k,2.464},outward,right,"KT",.353,Shell,Body,false);
        numberPlate(m,{x+.158,1.673*k,2.114},outward,right,"FREIGHT",.096,Shell,Body,false);
        numberPlate(m,{x,1.661*k,1.349},outward,right,even?"Mc250-4":"Mc250-3",.089,Shell,Body,false);
    }else{
        const double d=far?1.:-1.,first=far?a:b;
        if(!far)hatch(m,k,a+.754);
        else slats(m,k,first+d*.758,1.682,1.004,.548);
        slats(m,k,first+d*1.959,1.961,.774,1.103);
        slats(m,k,first+d*3.073,1.674,.841,.541);
        m.box(Iron,{-first-d*2.982,1.657*k,2.392},{.947,.023,.84});
        m.box(Body,{-first-d*2.982,1.682*k,2.392},{.923,.034,.799});
        m.box(Zinc,{-first-d*3.201,1.701*k,2.269},{.116,.034,.036});
        numberPlate(m,{-first-d*.644,1.672*k,2.511},outward,right,"KT",.424,Shell,Body,false);
        if(far)numberPlate(m,{-b+.541,1.661*k,1.309},outward,right,even?"M251-4":"M251-3",.088,Shell,Body,false);
    }
}

void roof(Model& m,double a,double b){
    auto p=[&](int j,double x){
        double u=pi*(j/28.-.5);
        const double y=1.65*std::sin(u),r=std::clamp((std::abs(y)-1.135)/.515,0.,1.);
        return V{-x,y,3.476+.316*std::sqrt(1.-r*r)};
    };
    auto norm=[](V v){return V{0,std::clamp((std::abs(v.y)-1.135)/.515,0.,1.)*(v.y<0?-.614:.614),(v.z-3.476)/.316}.unit();};
    for(int i=0;i<28;i++){
        auto u=p(i,a),v=p(i+1,a);
        m.smooth(i<6||i>=22?Paint:Zinc,u,v,p(i+1,b),p(i,b),norm(u),norm(v),norm(v),norm(u));
    }
    for(int k:{-1,1}){
        m.box(Alloy,{-(a+b)*.5,1.123*k,3.787},{b-a,.046,.108});
        m.tube(Seal,{-a,k*.974,3.835},{-b,k*.974,3.835},.024,8);
    }
}

void cabinet(Model& m,int k,double d){
    m.box(Body,{-d,k*.029,2.298},{.081,3.219,2.59});
    V center={-d-.049*k,0,2.319};
    m.box(CabSlate,center,{.021,.781,1.968});
    m.box(Body,center-V{.019*k,0,0},{.013,.756,1.943});
    m.box(Seal,center+V{-.035*k,0,.351},{.016,.488,.719});
    m.box(CabSlate,center+V{-.045*k,0,.351},{.018,.435,.656});
    m.box(Alloy,center+V{-.059*k,.227*k,-.194},{.032,.112,.024});
    m.box(Body,{-d,0,3.581},{.081,2.932,.271});
}

void machinery(Model& m,const Spec& s,int index,bool fixedDoor){
    const bool cab=index==0 || index==15,even=index>1;
    if(cab){
        const double a=s.nose(),d=-s.door(),b=4.074;
        m.box(Carpet,{-(b+.518)*.5,0,1.216},{b-.518,3.096,.098});
        m.box(CabSlate,{-b,0,2.371},{.067,3.109,2.348});
        m.box(Console,{-3.101,0,3.58},{2.045,3.111,.161});
        for(int k:{-1,1}){
            if(k<0 || fixedDoor)door(m,k,d);
            for(int j:{-1,1}){
                const double edge=d+j*crewHalf,last=j<0?a:b;
                double x=-(edge+last)*.5;
                m.box(Paint,{x,1.593*k,2.684},{std::abs(last-edge),.114,1.729});
                m.box(Body,{x,1.594*k,1.525},{std::abs(last-edge),.112,.636});
                m.box(Alloy,{x,1.587*k,1.106},{std::abs(last-edge),.124,.211});
                m.box(Seal,{-edge,1.623*k,2.261},{.033,.137,2.052});
                m.box(Alloy,{-edge,1.553*k,2.257},{.021,.038,2.007});
                V p={-edge-j*.132,1.723*k,1.251};
                m.tube(Body,p,p+V{0,0,.611},.015,8);
                m.tube(Paint,p+V{0,0,.611},p+V{0,0,1.839},.015,8);
                for(double z:{1.282,3.09})
                    m.tube(z>2?Paint:Body,{p.x,1.635*k,z},{p.x,1.73*k,z},.016,7);
            }
            m.box(Alloy,{-d,1.57*k,1.113},{.767,.159,.228});
            m.box(Paint,{-d,1.571*k,3.391},{.766,.157,.216});
            m.box(Seal,{-d,1.645*k,3.303},{.767,.064,.027});
            for(double x:{d,b+5.091}){
                for(int j:{-1,1})m.tube(Iron,{-x+.166*j,1.486*k,.512},{-x+.166*j,1.486*k,1.008},.019,7);
                for(double z:{.533,.826})
                    m.box(Zinc,{-x,1.516*k,z},{.382,.112,.039});
            }
            switchgear(m,k,b,9.973,true,false,even);
        }
        m.box(Alloy,{-d,1.787,1.241},{.741,.609,.043});
        roof(m,a,9.973);
        cabinet(m,1,9.949);
        m.box(Zinc,{-7.132,0,3.839},{2.347,1.534,.133});
        for(int j=-9;j<=9;j++)m.box(CabSlate,{-7.132+.103*j,0,3.913},{.043,1.39,.024});
        freightCollector(m,pan(0),true);
    }else{
        for(bool far:{false,true}){
            double a=far?14.664:0.,b=far?19.5:4.819;
            roof(m,a,b);
            for(int k:{-1,1})switchgear(m,k,a,b,false,far,even);
            cabinet(m,-1,a+.037);
            cabinet(m,1,b-.038);
        }
        freightCollector(m,pan(1),true);
        m.box(Zinc,{-2.168,0,3.84},{1.803,1.66,.125});
        for(int j=-7;j<=7;j++)m.box(Iron,{-2.168+.11*j,0,3.908},{.041,1.566,.012});
    }
}
}

void frame(Model& m,const Spec& s,int car,bool fixedDoor){
    // Both cab ends and car 15 are assembled from the near end, then
    // placed in their actual direction. Vehicle.cpp turns the tail car.
    Model pair;
    auto& shell=car==14?pair:m;
    deckFrame(shell,s,car==15?0:car);
    if(s.parcelMotor(car))machinery(shell,s,car,fixedDoor);
    if(car==14)m.mount(pair,{{-s.length(14),0,0},{-1,0,0},{0,-1,0},{0,0,1}});
}

void truck(Model& m,double cx,bool drive){
    const double hub=drive?.43:.405;
    m.tube(CabSlate,{cx,0,.501},{cx,0,.924},.279,14);
    for(int k:{-1,1}){
        auto p=[&](double x,double y,double z){return V{cx+x,y*k,z};};
        m.box(Iron,p(.0,.48,.58),{.571,.969,.195});
        m.box(CabSlate,p(0,1.031,.517),{1.907,.177,.19});
        m.box(Iron,p(0,1.124,.528),{1.654,.031,.133});
        for(double z:{.713,.785})m.tube(Rubber,p(0,1.032,z-.038),p(0,1.032,z+.036),.201,12);
        m.tube(Iron,p(0,1.032,.666),p(0,1.032,.693),.212,12);
        m.tube(Zinc,p(0,1.032,.813),p(0,1.032,.887),.21,12);
        m.tube(Iron,p(-.442,1.172,.415),p(.481,1.225,.743),.041,9);
        m.tube(Zinc,p(-.448,1.172,.413),p(.126,1.203,.616),.059,10);
        for(int j:{-1,1}){
            const double axle=j*1.05;
            m.box(Iron,p(axle,1.031,hub),{.32,.198,.219});
            m.tube(Iron,p(axle,1.112,hub),p(axle,1.176,hub),.143,14);
            m.tube(Alloy,p(axle,1.152,hub),p(axle,1.188,hub),.084,14);
            for(int n=0;n<4;n++){
                double a=.785+n*pi*.5;
                V bolt=p(axle+.104*std::cos(a),1.172,hub+.104*std::sin(a));
                m.tube(Silver,bolt,bolt+V{0,k*.016,0},.017,6);
            }
            m.box(CabSlate,p(axle,1.047,.823),{.451,.267,.069});
            m.beam(Iron,p(.391*j,1.059,.59),p(.93*j,1.059,.821),.169,.089);
            m.beam(Iron,p(.923*j,1.036,.637),p(.61*j,1.049,.477),.161,.087);
            for(int i=0;i<4;i++){
                double z=.584+i*.046;
                m.tube(Iron,p(axle,1.035,z),p(axle,1.035,z+.026),.119,10);
            }
            m.box(Iron,p(1.408*j,.579,.566),{.125,1.166,.176});
            m.tube(Iron,p(1.443*j,1.008,.454),p(1.443*j,1.008,.608),.059,9);
            if(drive && j>0){
                m.tube(Iron,p(.627,-.549,.431),p(.627,.551,.431),.231,13);
                m.tube(Alloy,p(.627,-.196,.431),p(.627,.196,.431),.244,13);
                m.box(CabSlate,p(.808,.448,.434),{.585,.201,.33});
            }
        }
    }
    if(!drive)for(double axle:{cx-1.05,cx+1.05}){
        m.tube(Alloy,{axle,-.052,hub},{axle,.052,hub},.257,22);
        m.box(Iron,{axle-.164,0.,hub+.134},{.174,.244,.162});
    }
}
}
