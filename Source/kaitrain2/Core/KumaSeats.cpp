#include "Hito.h"
#include "NumberPlate.h"
#include "CoachWindow.h"

namespace rail::hito {
namespace {
constexpr double outer=.784;
Surface textile(Plan p,int j){
    if(p.leading())return j<5?IndigoWeave:GoldWeave;
    if(p.buffet())return j<7?RiverWeave:PlumWeave;
    return j<6?GoldWeave:CocoaWeave;
}
void bench(Model& m,Plan p,int j,int side,int facing,Seating* seats){
    Surface cloth=textile(p,j),wood=p.wood();
    auto point=[&](double dx,double dy,double z){
        return V{-p.seat(j)+facing*dx,side*(outer+dy),z};
    };
    V base=point(0,0,1.612);
    m.box(PersimmonWood,point(-.023,0,1.389),{.279,.681,.293});
    m.box(wood,point(.002,0,1.532),{.489,.91,.077});
    m.box(wood,point(-.256,0,1.928),{.052,.912,.895});
    upholster(m,cloth,base,{.226,.438,.08},{.059,.051,.052},false);
    for(int i=0;i<3;i++){
        V c=point(-.153-.008*i,0,1.783+.227*i);
        upholster(m,cloth,c,{.078,.436,.117},{.051,.037,.048},false);
        for(int h:{-1,1}){
            V a=c+V{.078*facing,.225*h,0};
            m.tube(cloth,a,a+V{facing*.008,0,0},.012,8);
        }
    }
    upholster(m,wood,point(-.206,0,2.363),{.084,.476,.038},{.026,.036,.027},false);
    m.box(wood,point(-.174,-.446,1.967),{.189,.051,.767});
    m.box(wood,point(.024,-.446,1.654),{.37,.056,.221});
    m.box(wood,point(.181,-.447,1.758),{.061,.061,.223});
    upholster(m,wood,point(.009,-.451,1.857),{.236,.039,.036},{.032,.016,.019},false);
    m.tube(Bronze,point(-.169,-.473,2.043),point(-.169,-.488,2.043),.021,8);
    m.box(Stripe,point(-.166,-.478,2.289),{.102,.013,.046});
    if(!seats)return;
    for(double y:{-.221,.221})seats->push_back({point(.026,y,1.692),facing>0?0.:pi});
}
void table(Model& m,Plan p,double d,int k,bool full){
    V c{-d,k*.856,1.928};
    double breadth=full?.224:.143;
    m.tube(Iron,c-up*.706,c-up*.052,.051,10);
    m.tube(Bronze,c-up*.709,c-up*.683,.126,12);
    upholster(m,p.wood(),c,{breadth,.386,.042},{.039,.049,.018},false);
    for(int side:{-1,1}){
        V a=c+V{.004,k*.181*side,.043};
        m.tube(Bronze,a,a+up*.002,.054,14);
        m.tube(p.wood(),a+up*.002,a+up*.004,.048,14);
    }
}
// Paired seats face their own shared table. Single rows line up on
// either side of the display cabinets and preserve the odd seat numbers.
void row(Model& m,Plan p,int side,Seating* seats){
    int count=p.leading()?10:p.buffet() && side>0?13:11;
    for(int j=0;j<count;j++){
        bool solo=p.leading()?(j==2 || j==7):j==4 || j==7 || j==10;
        bool reverse=p.leading()?(j==1 || j==4 || j==6 || j==7 || j==9)
                                :(j==1 || j==3 || j==6 || j==9 || j==10 || j==12);
        int facing=reverse?1:-1;
        bench(m,p,j,side,facing,seats);
        if((!reverse || solo) && !(solo && j==7 && p.leading())){
            double d=p.seat(j)-facing*(solo?.389:p.pitch()*.5);
            table(m,p,d,side,!solo);
        }else if(solo)table(m,p,p.seat(j)-.396,side,false);
    }
}
void crown(Model& m,double d,int side,Surface color){
    // Arched filigree strips suspend the 86 monogram under the
    // clerestory. Keep the cutouts open between the bands.
    double y=.272*side;
    auto f=[&](double u,double v){return V{-d+u,y,3.424+v};};
    for(double dz:{-.106,.102})m.box(color,f(0,dz),{1.032,.019,.018});
    for(double dir:{-1.,1.}){
        V a=f(.039*dir,.068);
        for(int i=1;i<=9;i++){
            double u=i/9.;
            V b=f(dir*(.038+.387*u),.062*std::cos(2.*pi*u));
            m.beam(color,a,b,.017,.017);
            a=b;
        }
        m.beam(color,f(.482*dir,-.101),f(.482*dir,.1),.018,.018);
    }
    m.tube(color,f(0,0)-V{0,.011,0},f(0,0)+V{0,.013,0},.095,12);
    numberPlate(m,f(0,0)-V{0,.017*side,0},{0,-double(side),0},{double(side),0,0},"86",.063,
                color==PersimmonWood?Stripe:PersimmonWood,color,false);
}
void lights(Model& m,Plan p){
    double first=p.bay()-.066;
    int count=p.buffet()?12:p.leading()?10:11;
    for(int i=0;i<count;i++){
        double d=first+i*1.006;
        for(int k:{-1,1}){
            crown(m,d,k,p.buffet()?Bronze:PersimmonWood);
            if(i%2==1)continue;
            V c{-d,k*.745,3.424};
            m.tube(PersimmonWood,c,c+up*.199,.17,16);
            m.tube(Bronze,c-up*.035,c+up*.016,.196,20);
            m.tube(Linen,c-up*.063,c-up*.029,.161,20);
            m.tube(StripLamp,c-up*.078,c-up*.059,.126,18);
        }
    }
    for(int k:{-1,1}){
        double span=count*1.006;
        double d=first+span*.5-.5;
        m.box(p.wood(),{-d,k*1.192,3.172},{span,.172,.198});
        m.box(Bronze,{-d,k*1.096,3.109},{span,.024,.021});
        for(double y:{.834,.966,1.082})m.tube(Bronze,{-d+span*.5,k*y,3.082},{-d-span*.5,k*y,3.082},.016,7);
        for(int i=0;i<count;i+=2){
            V top{-first-i-.158,k*.872,3.066};
            m.beam(Bronze,top,top+V{0,k*.294,.201},.032,.036);
            m.box(p.wood(),top+V{0,k*.172,0},{.067,.412,.047});
        }
    }
}
void vestibule(Model& m,Plan p,int k){
    const double d=p.leading()?14.866:3.341,dir=p.leading()?1.:-1.;
    auto at=[&](double off,double y,double z){return V{-d-dir*off,k*y,z};};
    const double breadth=k>0?.531:.946;
    m.box(p.wood(),at(0.,1.285-breadth*.5,2.239),{.077,breadth,2.038});
    m.box(p.wood(),at(0.,.112,3.294),{.121,.384,.507});
    if(k<0){
        m.box(p.wood(),at(.681,.384,2.257),{1.392,.076,2.098});
        m.box(PersimmonWood,at(.665,.339,2.285),{.978,.031,1.876});
        m.box(Bronze,at(.988,.311,2.076),{.04,.026,.263});
        numberPlate(m,at(.627,.306,2.655),{0,1,0},{-1,0,0},"WC",.117,Linen,PersimmonWood);
    }else{
        m.tube(Bronze,at(.097,1.128,2.082),at(1.526,1.128,2.082),.023);
        for(double dx:{.097,1.494})m.tube(Bronze,at(dx,1.124,2.082),at(dx,1.26,2.082),.019);
    }
}

void books(Model& m,Plan p,double d,int k){
    V normal{1,0,0};
    auto point=[&](double dx,double y,double z){return V{-d+dx,k*y,z};};
    m.box(p.wood(),point(0.,.814,2.758),{.112,.896,.693});
    for(double z:{2.434,2.713,3.09})m.box(PersimmonWood,point(.039,.814,z),{.214,.925,.043});
    for(double y:{.354,.798,1.258})m.box(p.wood(),point(.039,y,2.763),{.208,.04,.7});
    for(int j:{-1,1}){
        V n=normal*j,r{0,double(j),0};
        for(double z:{2.475,2.757})for(int i=0;i<17;i++){
            constexpr Surface palette[]={RiverWeave,CabSlate,Fabric,PlumWeave,GoldWeave,Linen,IndigoWeave};
            if(i==8)continue;
            double h=.132+(i*17%11)*.006;
            V c=point(.087*j,.402+.051*i,z+h*.5);
            m.box(palette[(18+i*k+j)%7],c,{.092,.043,h});
            m.box(Bronze,c+n*.048-up*.041,{.005,.039,.009});
        }
        numberPlate(m,point(.156*j,.796,3.143),n,r,"SL LIBRARY",.048,Stripe,p.wood());
    }
}
}
void interior(Model& m,Plan p,Seating* seats){
    double end=p.buffet()?17.037:p.leading()?15.831:15.343;
    double start=p.leading()?3.824:p.buffet()?1.446:3.381;
    for(double d=start;d+.273<end;d+=.305){
        m.box(PersimmonWood,{-d,0,floor+.001},{.039,2.516,.008});
        if(p.buffet())m.box(CamphorWood,{-d-.164,0,floor+.003},{.26,2.544,.011});
    }
    for(int k:{-1,1}){
        row(m,p,k,seats);
        if(!p.buffet())vestibule(m,p,k);
        if(p.buffet() && k==1)books(m,p,p.seat(4)+.562,k);
        if(p.leading() || p.rear()){
            double d=p.leading()?.469:19.003;
            V c{-d,k*.532,3.362};
            m.tube(Bronze,c,c+up*.168,.058,12);
            m.tube(StripLamp,c-up*.011,c,.052,12);
        }
    }
    lights(m,p);
}
}
