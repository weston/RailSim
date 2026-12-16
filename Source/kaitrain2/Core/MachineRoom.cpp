#include "CabDetail.h"
#include "Engines.h"
#include "NumberPlate.h"
#include "SevenStars.h"
#include <algorithm>

namespace rail {
namespace {
using enum Series;

// A second cab and a second diesel hood use the same local fittings at
// the other end of the engine. Rotate about Z, including the normals.
void otherEnd(Model& m,const Model& end,double length){
    for(auto& [key,mesh]:end.meshes){
        // The inboard cab faces a wagon. Only the outermost cab carries
        // illuminated tail markers.
        auto& out=m.meshes[key==RedLight?Carmine:key];
        uint32_t start=uint32_t(out.vertices.size());
        for(auto v:mesh.vertices){
            v.x=-float(length)-v.x;
            v.y=-v.y;
            v.nx=-v.nx;
            v.ny=-v.ny;
            out.vertices.push_back(v);
        }
        for(auto i:mesh.indices)out.indices.push_back(start+i);
    }
}
void vent(Model& m,double x,double y,double z,double w,double h,Surface trim,int count){
    const double k=y<0?-1.:1.;
    m.box(trim,{x,y,z},{w+.083,.032,h+.073});
    m.box(Shadow,{x,y+.021*k,z},{w,.027,h});
    for(int i=0;i<count;i++){
        double dz=h*((i+.5)/count-.5);
        m.quad(Alloy,{x-w*.49,y+.059*k,z+dz},{x+w*.49,y+.059*k,z+dz},
               {x+w*.49,y+.037*k,z+dz+.718*h/count},{x-w*.49,y+.037*k,z+dz+.718*h/count});
    }
    for(double end:{-.5,.5}){
        m.box(trim,{x+w*end,y+.046*k,z},{.026,.053,h});
        m.box(trim,{x,y+.038*k,z+h*end},{w,.071,.029});
    }
    if(w>1.)m.box(trim,{x,y+.064*k,z},{.023,.032,h});
}
void dieselHood(Model& m,const Spec& s,double length,bool rear){
    const double first=1.049,span=length-first,mid=-(length+first)*.5;
    m.box(Paint,{mid,0,1.987},{span,1.983,1.466});
    m.box(Alloy,{mid,0,2.76},{span,1.983,.137});
    // Rounded radiator cap and bulged cooling air intake.
    for(int k:{-1,1}){
        double y=k*.992;
        for(int j=0;j<10;j++){
            auto p=[&](int i,double x){
                double a=i*pi/20.;
                return V{x,k*(.843+.151*std::cos(a)),2.792+.143*std::sin(a)};
            };
            m.quad(Alloy,p(j,-first),p(j,-length),p(j+1,-length),p(j+1,-first));
            m.triangle(Alloy,{-first,k*.843,2.788},p(j,-first),p(j+1,-first));
        }
        m.box(Stripe,{mid,y+.004*k,2.245},{span,.019,.13});
        m.box(Alloy,{mid,y+.017*k,2.636},{span,.055,.145});
        m.box(Iron,{mid,y+.013*k,1.316},{span,.025,.041});
        double panel=std::min(1.279,span*.375);
        vent(m,-first-.401-panel*.5,y+.016*k,2.015,panel,1.213,Iron,18);
        double start=first+panel+.508;
        int count=std::max(2,int((length-start)/.637));
        double pitch=(length-start)/count;
        for(int i=0;i<count;i++){
            double x=-start-pitch*(i+.5);
            m.box(Iron,{x+pitch*.5,y+.024*k,1.978},{.011,.028,1.142});
            m.box(Paint,{x,y+.017*k,1.841},{pitch-.032,.012,.676});
            m.box(Stripe,{x,y+.024*k,2.245},{pitch-.019,.017,.13});
            for(double z:{1.601,2.399})
                m.box(Paint,{x+pitch*.48,y+.047*k,z},{.066,.035,.092});
            m.tube(Iron,{x-.226*pitch,y+.053*k,1.981},{x-.226*pitch,y+.053*k,2.073},.017,7);
        }
        // Non-slip walkway and waist-high pipe rails. The opening at
        // the end of the rail is over the shunter's three-step ladder.
        m.box(Iron,{mid,k*1.281,1.238},{span,.642,.139});
        m.box(Alloy,{mid,k*1.581,1.264},{span,.051,.084});
        m.box(Stripe,{mid,k*1.608,1.326},{span,.026,.047});
        for(int j=0;j<3;j++)m.box(Alloy,{mid,k*(1.122+j*.117),1.314},{span,.024,.013});
        for(int i=0;i<4;i++){
            double x=-1.255-(length-1.456)*i/3.;
            m.tube(Stripe,{x,k*1.52,1.301},{x,k*1.52,2.292},.022,8);
            m.tube(Alloy,{x,k*1.52,1.304},{x,k*1.52,1.406},.042,9);
        }
        m.tube(Stripe,{-1.254,k*1.52,2.292},{-length+.117,k*1.52,2.292},.024,9);
        m.tube(Stripe,{-length+.117,k*1.52,2.292},{-length+.117,k*.976,2.292},.025,9);
        // Steps down to the buffer beam and the two rails on the end.
        for(int i=0;i<4;i++)m.box(Alloy,{-.664,k*1.403,.456+i*.213},{.574,.343,.054});
        for(double x:{-.941,-.385})
            m.beam(Iron,{x,k*1.558,.393},{x,k*1.498,1.293},.061,.076);
        for(double t:{.492,1.119}){
            m.tube(Stripe,{-.362,k*t,1.302},{-.362,k*t,2.268},.024,9);
            m.tube(Iron,{-.362,k*t,1.195},{-.362,k*t,1.392},.038,10);
        }
        m.tube(Stripe,{-.362,k*.492,2.268},{-.362,k*1.119,2.268},.024);
        m.tube(Stripe,{-.362,k*1.119,2.268},{-1.255,k*1.52,2.292},.025,9);
        m.beam(Stripe,{-.362,k*1.119,1.765},{-.362,k*.77,1.358},.029,.029);
        // Rectangular headlight masks in the grey bonnet band.
        V c{-first,k*.733,2.631};
        m.box(Alloy,c,{.039,.436,.395});
        m.box(Iron,c+V{.027,0,0},{.032,.316,.288});
        m.tube(Silver,c+V{.021,0,0},c+V{.06,0,0},.134,22);
        m.tube(rear?Iron:Light,c+V{.06,0,0},c+V{.071,0,0},.107,22);
        m.tube(Seal,{-.423,k*.96,1.072},{-.249,k*.96,1.072},.099,14);
        m.tube(rear?RedLight:Carmine,{-.249,k*.96,1.072},{-.232,k*.96,1.072},.074,14);
        m.lamps.push_back(rear?Lamp{{-.232,k*.96,1.072},.074}:Lamp{c+V{.071,0,0},.107});
        m.tube(Stripe,{-first-.124,k*1.035,1.603},{-first-.124,k*1.035,2.491},.021);
        for(double z:{1.608,2.49})m.tube(Alloy,{-first-.121,y,z},{-first-.121,k*1.042,z},.029);
    }
    m.box(Alloy,{mid,0,2.867},{span,1.697,.133});
    // Shield the exhaust stack on the centreline so the crew can see
    // along either side of the hood.
    V stack{-length+.528,0,2.918};
    m.tube(Iron,stack,stack+V{0,0,.202},.159,16);
    m.tube(Alloy,stack+V{0,0,.198},stack+V{0,0,.234},.183,16);
    m.tube(Shadow,stack+V{0,0,.232},stack+V{0,0,.238},.131,16);
    m.box(Stripe,{-first+.007,0,2.245},{.028,1.982,.13});
    m.box(Alloy,{-first+.008,0,2.67},{.027,1.972,.164});
    numberPlate(m,{-first+.019,0,2.024},{1,0,0},{0,1,0},"DD51 1183",.124,Shell,Paint);
    m.box(Iron,{-.665,0,1.121},{.745,2.607,.332});
    m.box(Seal,{-.716,0,1.284},{.746,2.5,.066});
    drawgear(m,s);
    for(double y:{-.971,.971})
        m.tube(Iron,{-.921,y,1.126},{-.685,y,.548},.088,9);
}

void lockers(Model& m,const Spec& s){
    const bool twin=s.bodySeries()==EH500;
    for(int k:{-1,1}){
        for(int side:{0,1}){
            double x=twin?-(5.741+side*s.length()*.5):-5.927-side*(s.length()-11.854);
            double y=k*1.129;
            m.box(Iron,{x,k*.586,.692},{2.211,1.17,.538});
            for(double dx:{-.51,.51}){
                m.box(Alloy,{x+dx,y,.71},{.964,.103,.463});
                m.box(Iron,{x+dx,y+.056*k,.713},{.813,.021,.405});
                for(int i=0;i<6;i++)m.box(Alloy,{x+dx,y+.086*k,.563+i*.059},{.726,.032,.02});
                m.box(Stripe,{x+dx+.294,y+k*.107,.854},{.139,.013,.047});
            }
            m.beam(Iron,{x-1.111,y,.459},{x+1.135,y,.459},.072,.08);
        }
        m.box(Alloy,{-s.nose()-.475,k*1.669,1.549},{.514,.04,.182});
        m.box(Iron,{-s.nose()-.475,k*1.699,1.557},{.486,.027,.133});
        for(double z:{1.54,1.577})m.box(Silver,{-s.nose()-.475,k*1.716,z},{.353,.012,.016});
    }
}
void roofFan(Model& m,double x,double z){
    m.tube(Iron,{x,0,z-.041},{x,0,z+.09},.637,26);
    m.tube(Shadow,{x,0,z+.085},{x,0,z+.101},.591,26);
    for(int j=0;j<9;j++){
        double a=2.*pi*j/9.;
        m.beam(Iron,{x+.065*std::cos(a),.065*std::sin(a),z+.118},
               {x+.554*std::cos(a+.179),.554*std::sin(a+.179),z+.114},.138,.024);
    }
    for(int i=-7;i<=7;i++){
        double dx=i*.078,dy=std::sqrt(.374-dx*dx);
        m.beam(Alloy,{x+dx,-dy,z+.147},{x+dx,dy,z+.147},.017,.016);
    }
    m.tube(Alloy,{x,0,z+.12},{x,0,z+.154},.13,16);
}

void housing(Model& m,const Spec& s,double start,double end,bool second){
    const bool twin=s.bodySeries()==EH500,stars=s.series==SevenStars;
    const double mid=-(start+end)*.5,span=end-start,height=3.54;
    Surface side=stars?Paint:Body;
    m.box(side,{mid,0,2.377},{span,3.26,2.292});
    m.box(Alloy,{mid,0,1.191},{span+.032,3.303,.147});
    m.box(side,{mid,0,3.568},{span,3.271,.109});
    // Raised centre of the equipment roof and a continuous rain gutter.
    m.box(stars?Paint:Iron,{mid,0,3.677},{span,2.723,.25});
    for(int k:{-1,1}){
        auto at=[&](double x,double z,double d=0.){return V{-x,k*(1.632+d),z};};
        m.quad(stars?Paint:Alloy,at(start,3.612),at(end,3.612),
            {-end,k*1.35,3.803},{-start,k*1.35,3.803});
        m.box(Paint,{mid,k*1.643,height},{span,.036,.139});
        m.box(Iron,{mid,k*1.654,3.639},{span,.047,.051});
        m.box(stars?Stripe:Silver,{mid,k*1.652,1.313},{span,.022,.027});
        if(stars){
            m.box(Stripe,{mid,k*1.677,3.523},{span,.044,.024});
            m.box(Stripe,{mid,k*1.654,1.365},{span,.027,.016});
            int bays=int(span/1.27);
            double pitch=span/bays;
            for(int i=0;i<bays;i++){
                double x=-start-(i+.5)*pitch;
                vent(m,x,k*1.652,2.912,pitch-.159,.86,Paint,12);
                m.box(Iron,{x+pitch*.5,k*1.639,2.365},{.018,.023,2.012});
                m.box(Stripe,{x,k*1.65,2.34},{pitch,.021,.012});
                for(int j=0;j<5;j++){
                    double v=(j-2)*.129;
                    m.beam(Stripe,{x+v-.246,k*1.662,1.492},{x+v+.246,k*1.662,2.182},.015,.018);
                }
            }
            numberPlate(m,{mid,k*1.675,2.156},{0,double(k),0},{-double(k),0,0},"DF200-7000",.138,Stripe,Paint);
            continue;
        }
        if(twin){
            // The grey waist ends in a diagonal under each cab and
            // changes direction on the second section of the locomotive.
            double a=second?end:start,b=second?start:end,step=second?-1.:1.;
            m.quad(Paint,at(a,1.279,.012),at(a+step*1.482,1.279,.012),at(a+step*.694,3.03,.012),at(a,3.03,.012));
            m.quad(Paint,at(a,3.025,.012),at(b,3.025,.012),at(b,3.476,.012),at(a,3.476,.012));
            double x=a+step*span*.517;
            vent(m,-x,k*1.659,2.546,.974,1.089,Body,18);
            for(int j=0;j<3;j++){
                double xx=b-step*(.49+j*.871);
                m.box(Iron,at(xx,3.286,.038),{.662,.039,.231});
                m.box(Seal,at(xx,3.286,.062),{.595,.022,.179});
                m.box(Alloy,at(xx,3.309,.077),{.51,.009,.022});
            }
            if(second)m.box(Paint,at(b+.35,2.129,.012),{.702,.029,1.796});
        }else{
            // EF210's high blue band, two paired intake banks, and a
            // short row of upper windows on the grey equipment room.
            m.box(Paint,{mid,k*1.635,3.286},{span,.022,.426});
            for(double u:{.056,.151,.649,.745,.847}){
                double x=start+span*u;
                if(u<.2 || u>.839)vent(m,-x,k*1.662,2.751,.777,1.128,Body,18);
                else{
                    m.box(Alloy,at(x,3.202,.042),{.565,.055,.332});
                    m.box(Seal,at(x,3.202,.076),{.486,.028,.272});
                    m.box(Iron,at(x,3.214,.096),{.419,.013,.037});
                }
            }
            vent(m,-start-.625*span,k*1.652,1.922,span*.113,.934,Body,15);
            for(double u:{.186,.412,.691,.854}){
                double x=start+span*u;
                m.box(Alloy,at(x,2.243,.012),{.013,.021,1.856});
                m.box(Iron,at(x-.08,1.837,.024),{.036,.035,.143});
            }
        }
        const char* code=twin?(s.series==EH500?"EH500-3":"EH500-21"):"EF210-2";
        double x=twin?(second?end-.632:start+.588):start+span*.349;
        numberPlate(m,at(x,twin?2.67:2.38,.049),{0,double(k),0},{-double(k),0,0},code,twin?.116:.238,Shell,Iron,false);
        if(!twin){
            for(int i=0;i<3;i++){
                V p=at(x-.933,1.621+i*.066,.029);
                m.beam(i==0?Paint:Stripe,p,p+V{-2.218+i*.182,0,0},.019,.042);
            }
        }
    }
    if(stars){
        for(double t:{.153,.449,.671,.871})roofFan(m,-start-span*t,3.8);
        for(double k:{-1.,1.}){
            V p{mid+2.161,.719*k,3.845};
            m.box(Iron,p,{1.033,.503,.167});
            m.tube(Seal,p,p+V{0,0,.233},.172,12);
        }
    }else{
        int n=std::max(2,int(span/2.479));
        for(int i=0;i<n;i++){
            double x=-start-span*(i+.5)/n;
            m.box(Alloy,{x,0,3.819},{span/n-.067,2.393,.065});
            for(double y:{-1.052,1.052})m.box(Iron,{x,y,3.866},{span/n-.248,.061,.046});
        }
    }
}
}

void powerUnit(Model& m,const Spec& s){
    const double length=s.length(),L=s.nose(),back=L+2.43;
    m.box(Iron,{-length/2,0,1.083},{length-.242,2.79,.301});
    if(s.series==M250){
        freightBed(m,s,back,false);
        return;
    }
    if(!s.nanatsu())lockers(m,s);
    Model rear;
    if(s.series==DD51){
        dieselHood(m,s,L-2.4,false);
        dieselHood(rear,s,length-back,true);
        for(int k:{-1,1}){
            numberPlate(m,{-L-.461,k*1.661,2.067},{0,double(k),0},{-double(k),0,0},"DD51 1183",.093,Shell,Paint);
            m.box(Iron,{-L,k*1.598,1.036},{4.816,.041,.157});
        }
        for(double x:{-L+.822,-L-.687}){
            m.box(Iron,{x,0,4.074},{.658,1.374,.136});
            for(int i=-4;i<=4;i++)m.box(Alloy,{x+i*.057,0,4.146},{.019,1.274,.017});
        }
    }else{
        Spec end=s;
        if(!s.nanatsu())end.noseCm=260;
        powerCab(rear,end,true);
        buildWiper(rear,end,-1.);
        rear.box(Console,{-1.016,0,2.236},{1.109,2.759,.781});
        rear.box(Iron,{-1.126,0,2.694},{.764,2.598,.163});
        for(int k:{-1,1})rear.box(Fabric,{-1.985,k*.819,2.28},{.119,.638,.982});
        m.box(Iron,{-length+end.nose(),0,2.437},{.103,3.23,2.388});
        if(s.nanatsu()){
            stars::machinery(m,s,back,length-end.nose());
        }else if(s.bodySeries()==EH500){
            const double c=length*.5;
            housing(m,s,back,c-.384,false);
            housing(m,s,c+.384,length-end.nose(),true);
            m.box(Seal,{-c,0,2.343},{.764,2.641,2.229});
            for(int i=-4;i<=4;i++)m.box(Rubber,{-c+i*.089,0,2.422},{.043,2.893,2.291});
            for(int k:{-1,1}){
                m.box(Paint,{-c+k*.424,0,2.427},{.103,3.219,2.327});
                m.beam(Iron,{-c+.421,k*1.583,1.13},{-c-.421,k*1.583,1.13},.079,.112);
            }
        }else housing(m,s,back,length-end.nose(),false);
    }
    otherEnd(m,rear,length);
}
}
