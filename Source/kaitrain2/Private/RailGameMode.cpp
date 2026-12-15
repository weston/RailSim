#include "RailGameMode.h"
#include "../Core/Geometry.h"
#include "../Core/Play.h"
#include "../Core/Engines.h"
#include "../Core/SketchPad.h"
#include "../Core/Sound.h"
#include "Camera/CameraComponent.h"
#include "Components/AudioComponent.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Components/SkyAtmosphereComponent.h"
#include "Components/SkyLightComponent.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "HAL/FileManager.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Math/RotationMatrix.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "ProceduralMeshComponent.h"
#include "Sound/SoundWaveProcedural.h"
#include "Async/Async.h"

IMPLEMENT_PRIMARY_GAME_MODULE(FDefaultGameModuleImpl, kaitrain2, "kaitrain2");

struct FRailState
{
    rail::Play Studio;
    TArray<rail::Mechanism> Gear;
    TArray<UProceduralMeshComponent*> Handles, BuffetDials;
    struct FServiceMeshes
    {
        int32 Inside=-1;
        rail::Spec Built;
        TArray<UProceduralMeshComponent*> Bodies, Axles, DoorPanels, Handles, BuffetDials;
        TArray<rail::Mechanism> Gear;
        UProceduralMeshComponent *Dial=nullptr,*RearDial=nullptr;
    };
    // Registered components are owned by this pawn for its entire lifetime.
    FServiceMeshes Fleet[rail::maxServices];
    int32 Lines=0, Districts[2]={};
    float SaveTimer=0;
    bool ReadOnly=false, SaveFailed=false;
    rail::Sound Mixer;
    rail::Series ActiveSeries=rail::Series::Count;
    int32 GlassHiddenIn=-1;
    rail::SketchPad Pad;
    bool Drawing=false;
    FString Prompt;
    int32 Selected=1, Cars=0, Nose=0;
    bool Horn=false;
    TArray<TFuture<rail::Model>> Sections;
};

namespace {
FVector ToUE(rail::V P) {return FVector(P.x*100.,-P.y*100.,P.z*100.);}
void MoveBuffetDials(const TArray<UProceduralMeshComponent*>& Dials,double Speed)
{
    if(Dials.IsEmpty())return;
    const auto Pose=rail::buffetSpeed(Speed);
    const FQuat Turn(FVector::ForwardVector,std::atan2(Pose.up.y,Pose.up.z));
    for(auto* Dial:Dials)Dial->SetRelativeLocationAndRotation(ToUE(Pose.origin),Turn);
}
void MoveHandles(const TArray<UProceduralMeshComponent*>& Handles,const rail::Spec& S,const rail::Motion& Run)
{
    const int32 Count=rail::controllerCount(S,rail::Car::Lead);
    if(!Count)return;
    for(int32 I=0;I<Handles.Num();I++){
        const auto Pose=rail::handleFrame(S,Run,I>=Count,I%Count);
        Handles[I]->SetRelativeLocationAndRotation(ToUE(Pose.origin),ToUE(Pose.forward).Rotation());
    }
}
template<typename T> void MoveDoors(const T& Panels,const rail::Spec& S,double Fraction)
{
    int32 Index=0;
    for(int32 I=0;I<S.cars;I++)
    {
        auto Role=rail::roleOf(S,I);
        for(int32 J=0;J<rail::doorGroups(S,Role,I) && Index<Panels.Num();J++)
            Panels[Index++]->SetRelativeLocation(ToUE(rail::doorPosition(S,Fraction,J,Role,I)));
        if(S.mini() && Index<Panels.Num())
            Panels[Index++]->SetRelativeLocation(ToUE(rail::stepPosition(S,I,Fraction)));
    }
}
template<typename T> void MoveGear(const T& Parts,const TArray<rail::Mechanism>& Gear,double Distance)
{
    for(int32 I=0;I<Parts.Num();I++)
    {
        auto Pose=Gear[I].pose(Distance);
        FQuat Rotation(FVector::RightVector,std::atan2(-Pose.forward.z,Pose.forward.x));
        Parts[I]->SetRelativeLocationAndRotation(ToUE(Pose.origin),Rotation);
    }
}
FLinearColor ToColor(unsigned Hex)
{
    return FLinearColor::FromSRGBColor(FColor(uint8(Hex>>16),uint8(Hex>>8),uint8(Hex),255));
}
using FSurfaces=TArray<TObjectPtr<UMaterialInstanceDynamic>>;
UProceduralMeshComponent* RenderModel(ARailPawn* Owner, USceneComponent* Parent,
    const rail::Model& Model,const FSurfaces& Materials)
{
    auto* Part=NewObject<UProceduralMeshComponent>(Owner);
    Part->SetupAttachment(Parent);
    Part->SetMobility(EComponentMobility::Movable);
    Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Part->SetCanEverAffectNavigation(false);
    Part->RegisterComponent();
    for(const auto& Pair:Model.meshes)
    {
        int32 Id=Pair.first;
        const auto& Data=Pair.second;
        TArray<FVector> Points,Normals;
        TArray<FVector2D> UV;
        TArray<FProcMeshTangent> Tangents;
        TArray<int32> Indices;
        Points.Reserve(int32(Data.vertices.size()));Normals.Reserve(Points.Max());
        UV.Reserve(Points.Max());Tangents.Reserve(Points.Max());
        for(auto Vertex:Data.vertices)
        {
            Points.Add(ToUE({Vertex.x,Vertex.y,Vertex.z}));
            Normals.Emplace(Vertex.nx,-Vertex.ny,Vertex.nz);
            UV.Emplace(Vertex.u,Vertex.v);
        }
        for(int32 I=0;I<Points.Num();++I)
        {
            FVector T=(I%4==0 && Points.IsValidIndex(I+1))?Points[I+1]-Points[I]:FVector::ForwardVector;
            if(I%4 && (Points.Num()%4)==0) T=Points[I-I%4+1]-Points[I-I%4];
            T=FVector::VectorPlaneProject(T,Normals[I]).GetSafeNormal();
            if(T.IsNearlyZero()) T=FVector::RightVector;
            Tangents.Emplace(T,false);
        }
        Indices.Reserve(int32(Data.indices.size()));
        for(uint32 I:Data.indices)Indices.Add(int32(I));
        Part->CreateMeshSection_LinearColor(Id,Points,Indices,Normals,UV,TArray<FLinearColor>{},Tangents,false,false);
        if(Materials[Id])Part->SetMaterial(Id,Materials[Id]);
    }
    return Part;
}
template<typename T> T* ScenePart(ARailPawn* Owner)
{
    auto* Part=NewObject<T>(Owner);
    Part->SetupAttachment(Owner->GetRootComponent());
    Part->SetMobility(EComponentMobility::Movable);
    Part->RegisterComponent();
    return Part;
}
}

ARailGameMode::ARailGameMode()
{
    DefaultPawnClass=ARailPawn::StaticClass();
    HUDClass=ARailHUD::StaticClass();
}
ARailPawn::ARailPawn()
{
    PrimaryActorTick.bCanEverTick=true;
    RootComponent=CreateDefaultSubobject<USceneComponent>(TEXT("Origin"));
    Lens=CreateDefaultSubobject<UCameraComponent>(TEXT("Eyes"));
    Lens->SetupAttachment(RootComponent);
    Audio=CreateDefaultSubobject<UAudioComponent>(TEXT("Rolling"));
    Audio->SetupAttachment(Lens);
    Audio->bAutoActivate=false;
}
void ARailPawn::Lighting()
{
    auto* Sun=ScenePart<UDirectionalLightComponent>(this);
    Sun->SetWorldRotation(FRotator(-32,141,0));
    Sun->SetAtmosphereSunLight(true);
    Sun->SetIntensity(58000.f);
    Sun->SetLightColor(FLinearColor(1.f,.91f,.78f));
    ScenePart<USkyAtmosphereComponent>(this);
    auto* Mist=ScenePart<UExponentialHeightFogComponent>(this);
    Mist->SetFogDensity(.012f);
    Mist->SetVolumetricFog(true);
    auto* Sky=ScenePart<USkyLightComponent>(this);
    Sky->SetRealTimeCaptureEnabled(true);
    Sky->RecaptureSky();
}
void ARailPawn::BeginPlay()
{
    Super::BeginPlay();
    SetActorTransform(FTransform::Identity);
    State=MakeShared<FRailState>();
    Slot(false);
    CompanyFile(false);
    Lighting();
    for(int32 I=0;I<rail::Count;I++)
    {
        auto P=rail::material(rail::Surface(I),State->Studio.game.train);
        FString Name=I==rail::Glazing?TEXT("M_Glass"):TEXT("M_Rail");
        if(I==rail::Board || I==rail::Midori || I==rail::Hinode || I==rail::Panel || I==rail::Fixtures)
            Name=FString(TEXT("M_"))+UTF8_TO_TCHAR(P.name);
        if(I==rail::Needles)Name=TEXT("M_Needles");
        if(I==rail::Crown)Name=TEXT("M_Crown");
        if(I==rail::Meadow)Name=TEXT("M_Meadow");
        if(*P.map)Name=FString(TEXT("M_"))+UTF8_TO_TCHAR(P.map);
        FString Path=FString::Printf(TEXT("/Game/RailMaterials/%s.%s"),*Name,*Name);
        auto* Base=LoadObject<UMaterialInterface>(nullptr,*Path);
        auto* Mat=Base?UMaterialInstanceDynamic::Create(Base,this):nullptr;
        Surfaces.Add(Mat);
        if(Mat)
        {
            Mat->SetVectorParameterValue(TEXT("Tint"),ToColor(P.rgb));
            Mat->SetVectorParameterValue(TEXT("Emission"),ToColor(P.rgb)*P.glow);
            Mat->SetScalarParameterValue(TEXT("Metallic"),P.metal);
            Mat->SetScalarParameterValue(TEXT("Roughness"),P.rough);
        }
    }
    if(!Surfaces[rail::Paint])UE_LOG(LogTemp,Error,TEXT("Generate kaitrain2 materials using Scripts/unreal.py first."));
    RenderModel(this,RootComponent,rail::buildStation(),Surfaces);
    for(int32 I=-1;I<2;++I)RenderModel(this,RootComponent,rail::buildLandscape(I),Surfaces);
    for(int32 I=2;I<=8;++I)State->Sections.Add(Async(EAsyncExecution::ThreadPool,[I](){return rail::buildLandscape(I);}));
    Rebuild();
    UpdateScene();
    Wave=NewObject<USoundWaveProcedural>(this);
    Wave->SetSampleRate(48000);Wave->NumChannels=1;Wave->Duration=INDEFINITELY_LOOPING_DURATION;
    Audio->SetSound(Wave);Audio->Play();
}
void ARailPawn::EndPlay(const EEndPlayReason::Type Reason)
{
    if(State)
    {
        CompanyFile(true);
        for(auto& Task:State->Sections)Task.Wait();
    }
    Audio->Stop();
    Super::EndPlay(Reason);
}
void ARailPawn::Rebuild()
{
    auto& S=State->Studio.workshop().train;
    for(auto Id:rail::livery)if(Surfaces[Id])
        Surfaces[Id]->SetVectorParameterValue(TEXT("Tint"),ToColor(rail::material(Id,S).rgb));
    if(State->Cars==S.cars && State->Nose==S.noseCm && State->ActiveSeries==S.series)return;
    State->ActiveSeries=S.series;
    State->GlassHiddenIn=-1;
    State->Cars=S.cars;State->Nose=S.noseCm;
    for(auto& Panel:DoorPanels)Panel->DestroyComponent();
    DoorPanels.Reset();
    for(auto* Handle:State->Handles)Handle->DestroyComponent();
    State->Handles.Reset();
    for(auto* Dial:State->BuffetDials)Dial->DestroyComponent();
    State->BuffetDials.Reset();
    if(Needle)Needle->DestroyComponent();
    for(auto& W:Wheels)W->DestroyComponent();
    for(auto& C:Cars)C->DestroyComponent();
    Cars.Reset();Wheels.Reset();State->Gear.Reset();
    for(int32 I=0;I<S.cars;++I)
    {
        auto Kind=I==0?rail::Car::Lead:I==S.cars-1?rail::Car::Tail:rail::Car::Coach;
        rail::Doors Panels;
        auto Body=rail::buildCar(S,Kind,{.collector=rail::collectorOn(S,I),.doors=&Panels,.movingHandle=true,.carIndex=I});
        auto* Car=RenderModel(this,RootComponent,Body,Surfaces);
        Cars.Add(Car);
        if(rail::buffetCar(S,I))State->BuffetDials.Add(RenderModel(this,Car,rail::buffetPointer(),Surfaces));
        for(int J=0;J<rail::controllerCount(S,Kind);J++)
            State->Handles.Add(RenderModel(this,Car,rail::masterHandle(S,J),Surfaces));
        for(int J=0;J<rail::doorGroups(S,Kind,I);J++)
            DoorPanels.Add(RenderModel(this,Car,Panels[J],Surfaces));
        if(S.mini())DoorPanels.Add(RenderModel(this,Car,rail::platformStep(),Surfaces));
        for(const auto& Piece:rail::mechanism(S,Kind,I))
        {
            State->Gear.Add(Piece);
            Wheels.Add(RenderModel(this,Car,Piece.mesh(),Surfaces));
        }
    }
    Needle=RenderModel(this,Cars[0],rail::buildPointer(S),Surfaces);
}
void ARailPawn::Services()
{
    const auto& Play=State->Studio;
    const auto& Company=Play.company;
    for(int32 Town=0;Town<2;Town++)
        while(State->Districts[Town]<=Company.towns[Town].level())
            RenderModel(this,RootComponent,rail::buildDistrict(Town,State->Districts[Town]++),Surfaces);
    while(State->Lines<Company.slots())
    {
        for(int32 Section=0;Section<rail::lineSections;Section++)
            RenderModel(this,RootComponent,rail::buildServiceSection(State->Lines,Section),Surfaces);
        State->Lines++;
    }
    for(int32 Index=0;Index<Company.count;Index++)
    {
        const auto& Train=Company.trains[Index];
        const auto& S=Train.design;
        auto& Parts=State->Fleet[Index];
        if(!Parts.Bodies.IsEmpty() && Parts.Built!=S)
        {
            for(auto* Panel:Parts.DoorPanels)Panel->DestroyComponent();
            for(auto* Handle:Parts.Handles)Handle->DestroyComponent();
            for(auto* Dial:Parts.BuffetDials)Dial->DestroyComponent();
            Parts.Dial->DestroyComponent();Parts.RearDial->DestroyComponent();
            for(auto* Wheel:Parts.Axles)Wheel->DestroyComponent();
            for(auto* Car:Parts.Bodies)Car->DestroyComponent();
            Parts=FRailState::FServiceMeshes{};
        }
        if(Parts.Bodies.IsEmpty())
        {
            Parts.Built=S;
            FSurfaces Finish=Surfaces;
            auto* Base=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/RailMaterials/M_Rail.M_Rail"));
            if(Base)for(auto Id:rail::livery)
            {
                auto* Mat=UMaterialInstanceDynamic::Create(Base,this);
                auto P=rail::material(Id,S);
                Mat->SetVectorParameterValue(TEXT("Tint"),ToColor(P.rgb));
                Mat->SetScalarParameterValue(TEXT("Metallic"),P.metal);
                Mat->SetScalarParameterValue(TEXT("Roughness"),P.rough);
                Finish[Id]=Mat;
            }
            for(int32 I=0;I<S.cars;I++)
            {
                auto Kind=I==0?rail::Car::Lead:I==S.cars-1?rail::Car::Tail:rail::Car::Coach;
                rail::Doors Panels;
                auto Body=rail::buildCar(S,Kind,{.collector=rail::collectorOn(S,I),.doors=&Panels,.movingHandle=true,.carIndex=I});
                auto* Car=RenderModel(this,RootComponent,Body,Finish);
                Parts.Bodies.Add(Car);
                if(rail::buffetCar(S,I))Parts.BuffetDials.Add(RenderModel(this,Car,rail::buffetPointer(),Finish));
                for(int J=0;J<rail::controllerCount(S,Kind);J++)
                    Parts.Handles.Add(RenderModel(this,Car,rail::masterHandle(S,J),Finish));
                for(int J=0;J<rail::doorGroups(S,Kind,I);J++)
                    Parts.DoorPanels.Add(RenderModel(this,Car,Panels[J],Finish));
                if(S.mini())Parts.DoorPanels.Add(RenderModel(this,Car,rail::platformStep(),Finish));
                for(const auto& Piece:rail::mechanism(S,Kind,I))
                {
                    Parts.Gear.Add(Piece);
                    Parts.Axles.Add(RenderModel(this,Car,Piece.mesh(),Finish));
                }
            }
            Parts.Dial=RenderModel(this,Parts.Bodies[0],rail::buildPointer(S),Finish);
            Parts.RearDial=RenderModel(this,Parts.Bodies.Last(),rail::buildPointer(S),Finish);
        }
        const auto Shown=Play.company.displayMotion(Index);
        for(int32 I=0;I<S.cars;I++)
        {
            auto Pose=rail::carriage(Shown.position,I,S,rail::serviceOffset(Index));
            Parts.Bodies[I]->SetWorldLocationAndRotation(ToUE(Pose.origin),ToUE(Pose.forward).Rotation());
        }
        int32 Interior=Play.active==Index?Play.game.interiorCar():-1;
        if(Interior!=Parts.Inside)
        {
            if(Parts.Bodies.IsValidIndex(Parts.Inside))Parts.Bodies[Parts.Inside]->SetMeshSectionVisible(rail::Glazing,true);
            if(Parts.Bodies.IsValidIndex(Interior))Parts.Bodies[Interior]->SetMeshSectionVisible(rail::Glazing,false);
            Parts.Inside=Interior;
        }
        MoveGear(Parts.Axles,Parts.Gear,Shown.position);
        MoveDoors(Parts.DoorPanels,S,Train.run.door);
        MoveHandles(Parts.Handles,S,Shown);
        MoveBuffetDials(Parts.BuffetDials,Shown.speed);
        auto Dial=rail::pointerPosition(S,Train.run.speed);
        FQuat Angle(FVector::ForwardVector,rail::speedAngle(Train.run.speed,S));
        Parts.Dial->SetRelativeLocationAndRotation(ToUE(Dial),Angle);
        Dial=rail::pointerPosition(S,Train.run.speed,true);
        Parts.RearDial->SetRelativeLocationAndRotation(ToUE(Dial),
            FQuat(FVector::UpVector,rail::pi)*Angle);
    }
}
void ARailPawn::UpdateScene()
{
    Services();
    auto& J=State->Studio.workshop();
    const auto Shown=J.displayMotion();
    for(int32 I=0;I<Cars.Num();++I)
    {
        auto F=rail::carriage(Shown.position,I,J.train);
        Cars[I]->SetWorldLocationAndRotation(ToUE(F.origin),ToUE(F.forward).Rotation());
    }
    int32 Inside=State->Studio.office || State->Studio.visiting()?-1:J.interiorCar();
    if(State->GlassHiddenIn!=Inside)
    {
        if(Cars.IsValidIndex(State->GlassHiddenIn))Cars[State->GlassHiddenIn]->SetMeshSectionVisible(rail::Glazing,true);
        State->GlassHiddenIn=Inside;
        if(Cars.IsValidIndex(State->GlassHiddenIn))Cars[State->GlassHiddenIn]->SetMeshSectionVisible(rail::Glazing,false);
    }
    MoveGear(Wheels,State->Gear,Shown.position);
    Needle->SetRelativeLocationAndRotation(ToUE(rail::pointerPosition(J.train,Shown.speed)),FQuat(FVector::ForwardVector,rail::speedAngle(Shown.speed,J.train)));
    MoveDoors(DoorPanels,J.train,Shown.door);
    MoveHandles(State->Handles,J.train,Shown);
    MoveBuffetDials(State->BuffetDials,Shown.speed);
    auto View=State->Studio.camera();
    Lens->SetWorldLocationAndRotation(ToUE(View.eye),FRotationMatrix::MakeFromXZ(
        ToUE(View.target-View.eye),ToUE(View.up)).Rotator());
    Lens->SetFieldOfView(float(View.fov));
}
void ARailPawn::CompanyFile(bool Save)
{
    const FString Dir=FPaths::ProjectSavedDir()/TEXT("Trains");
    FString File=Dir/TEXT("company-v2.txt");
    if(!Save && !IFileManager::Get().FileExists(*File))File=Dir/TEXT("company-v1.txt");
    auto& Play=State->Studio;
    if(Save)
    {
        if(State->ReadOnly)return;
        IFileManager::Get().MakeDirectory(*Dir,true);
        FString Temp=File+TEXT(".tmp");
        auto Data=Play.company.save(Play.draft());
        State->SaveFailed=!FFileHelper::SaveStringToFile(UTF8_TO_TCHAR(Data.c_str()),*Temp,FFileHelper::EEncodingOptions::ForceUTF8WithoutBOM)
            || !IFileManager::Get().Move(*File,*Temp,true);
        State->SaveTimer=0;
    }
    else if(IFileManager::Get().FileExists(*File))
    {
        FString Data;
        State->ReadOnly=IFileManager::Get().FileSize(*File)>8192 || !FFileHelper::LoadFileToString(Data,*File)
            || !Play.company.load(TCHAR_TO_UTF8(*Data),Play.game.train);
    }
}
void ARailPawn::Slot(bool Save)
{
    auto& Studio=State->Studio;
    const FString Dir=FPaths::ProjectSavedDir()/TEXT("Trains");
    const FString File=Dir/FString::Printf(TEXT("train-%d.json"),State->Selected);
    if(Save)
    {
        IFileManager::Get().MakeDirectory(*Dir,true);
        FString Temp=File+TEXT(".tmp");
        auto Json=rail::encode(Studio.game.train);
        if(!Json.empty() && FFileHelper::SaveStringToFile(UTF8_TO_TCHAR(Json.c_str()),*Temp,FFileHelper::EEncodingOptions::ForceUTF8WithoutBOM)
            && IFileManager::Get().Move(*File,*Temp,true))
            Studio.finish(true);
        else Studio.message="Save failed. Try a different slot.";
        return;
    }
    FString Json;rail::Spec Spec;
    if(IFileManager::Get().FileSize(*File)<=512 && FFileHelper::LoadFileToString(Json,*File) && rail::decode(TCHAR_TO_UTF8(*Json),Spec))
    {
        if(Studio.editing())Studio.preview({Spec,{}});
        else Studio.game.train=Spec;
    }
    else Studio.message="No valid train in this slot.";
}
void ARailPawn::Command(int32 Action)
{
    auto& Studio=State->Studio;
    auto& J=Studio.game;
    if(Studio.editing()!=(Action>=10))return;
    if(!rail::showDesigner && Action>=10 && Action<=21 && Action!=20)return;
    if(Studio.visiting())
    {
        switch(Action)
        {
            case 1:Studio.view(J.view==rail::View::Walk?rail::View::Driver:rail::View::Walk);break;
            case 2:Studio.view(rail::View::Driver);break;
            case 3:Studio.visit((Studio.active+1)%Studio.company.count,false);break;
            case 4:Studio.view(rail::View::Seat);break;
            case 5:Studio.view(rail::View::Chase);break;
            case 6:if(Studio.manual)Studio.control(false);else Studio.view(rail::View::Driver);break;
            case 7:Studio.manage();break;
            case 8:Studio.view(rail::View::Trackside);break;
            case 9:Studio.view(rail::View::Walk);break;
        }
        return;
    }
    switch(Action)
    {
        case 1:J.action();break;
        case 2:if(J.onboard && !Studio.office)J.change(rail::View::Driver);else if(Studio.begin())State->Prompt.Empty();break;
        case 3:J.doors();break;
        case 4:J.change(rail::View::Seat);break;
        case 5:J.change(rail::View::Chase);break;
        case 6:if(J.onboard)J.run.automatic=!J.run.automatic;break;
        case 7:J.home();break;
        case 8:J.change(rail::View::Trackside);break;
        case 9:J.change(rail::View::Walk);break;
        case 10:Studio.preview(rail::LocalDesigner{}.interpret(TCHAR_TO_UTF8(*State->Prompt),J.train));break;
        case 12:case 13:case 14:case 15:Studio.cycle(Action-12);break;
        case 16:Studio.undo();break;
        case 17:Studio.redo();break;
        case 18:State->Selected=State->Selected%3+1;break;
        case 19:Slot(false);break;
        case 20:Studio.finish(false);break;
        case 22:case 23:Studio.next(Action==22?-1:1);State->Prompt.Empty();break;
        case 24:Studio.finish(true);J.home();break;
        case 21:Slot(true);break;
    }
    Rebuild();
}
void ARailPawn::Tick(float Dt)
{
    Super::Tick(Dt);
    auto* PC=Cast<APlayerController>(GetController());
    if(!PC || !State)return;
    if(!State->Sections.IsEmpty() && State->Sections[0].IsReady())
    {
        RenderModel(this,RootComponent,State->Sections[0].Get(),Surfaces);
        State->Sections.RemoveAt(0);
    }
    auto Hit=[PC](FKey Key){return PC->WasInputKeyJustPressed(Key);};
    auto Down=[PC](FKey Key){return PC->IsInputKeyDown(Key);};
    auto Axis=[PC](FKey Key){return PC->GetInputAnalogKeyState(Key);};
    auto& J=State->Studio.game;
    rail::Controls Input;
    State->Horn=false;
    auto& Play=State->Studio;
    auto& Company=Play.company;
    if(Play.office)
    {
        if(Hit(EKeys::B)||Hit(EKeys::Gamepad_FaceButton_Right))Play.explore();
        else if(Hit(EKeys::C)||Hit(EKeys::Gamepad_FaceButton_Top))Command(2);
        else if(Hit(EKeys::Enter)||Hit(EKeys::Gamepad_FaceButton_Bottom))
        {
            if(Play.purchase())Rebuild();
            CompanyFile(true);
        }
        else if(Hit(EKeys::D)||Hit(EKeys::Gamepad_RightShoulder))Play.visit(Play.focus,true);
        else if(Hit(EKeys::R)||Hit(EKeys::Gamepad_FaceButton_Left))Play.visit(Play.focus,false);
        else if((Hit(EKeys::Tab)||Hit(EKeys::Gamepad_DPad_Down)) && Company.count)Play.follow((Play.focus+1)%Company.count);
        else if(Hit(EKeys::Q))Play.inspect(0);
        else if(Hit(EKeys::E))Play.inspect(1);
        else if(Hit(EKeys::Left)||Hit(EKeys::Gamepad_DPad_Left))Company.setFare(Company.fare-50);
        else if(Hit(EKeys::Right)||Hit(EKeys::Gamepad_DPad_Right))Company.setFare(Company.fare+50);
        else if(Hit(EKeys::SpaceBar))Company.rate=Company.rate?0:1;
        else if(Hit(EKeys::Gamepad_DPad_Up))Company.rate=(Company.rate+1)%4;
        else if(Hit(EKeys::One))Company.rate=1;
        else if(Hit(EKeys::Two))Company.rate=2;
        else if(Hit(EKeys::Three))Company.rate=3;
    }
    else if(Play.editing() && !rail::showDesigner)
    {
        if(Hit(EKeys::Escape)||Hit(EKeys::Gamepad_FaceButton_Right))Command(20);
        else if(Hit(EKeys::Enter)||Hit(EKeys::F10)||Hit(EKeys::Gamepad_FaceButton_Bottom))Command(24);
        else if(Hit(EKeys::Left)||Hit(EKeys::Gamepad_LeftShoulder)||Hit(EKeys::Gamepad_DPad_Left))Command(22);
        else if(Hit(EKeys::Right)||Hit(EKeys::Gamepad_RightShoulder)||Hit(EKeys::Gamepad_DPad_Right))Command(23);
        else if(Hit(EKeys::F11)||Hit(EKeys::F12)||Hit(EKeys::Gamepad_DPad_Up)||Hit(EKeys::Gamepad_DPad_Down))
        {
            const int32 Step=Hit(EKeys::F11)||Hit(EKeys::Gamepad_DPad_Up)?-1:1;
            int32 Index=(int32(J.train.category())+int32(rail::Group::Count)+Step)%int32(rail::Group::Count);
            for(int32 I=0;I<rail::fleetSize;++I)if(int32(rail::group(rail::Series(I)))==Index)
            {
                Play.select(rail::Series(I));Rebuild();break;
            }
        }
    }
    else if(Play.editing())
    {
        if(Hit(EKeys::Tab) || (State->Drawing && (Hit(EKeys::Escape)||Hit(EKeys::Enter))))
        {
            if(State->Drawing && Hit(EKeys::Enter))
            {
                State->Studio.preview(State->Pad.read(J.train));
                Rebuild();
            }
            State->Drawing=!State->Drawing;
            PC->SetShowMouseCursor(State->Drawing);
            if(State->Drawing)
            {
                State->Pad.clear();
                State->Pad.brush=J.train.paint==rail::Finish::Pearl?rail::Finish::Blue:J.train.paint;
                PC->SetInputMode(FInputModeGameAndUI().SetHideCursorDuringCapture(false));
            }
            else PC->SetInputMode(FInputModeGameOnly());
            return;
        }
        if(State->Drawing)
        {
            float X=0,Y=0;
            int32 W=0,H=0;PC->GetViewportSize(W,H);
            float Scale=FMath::Clamp(W/1440.f,.65f,2.f);
            if(Hit(EKeys::BackSpace))State->Pad.clear();
            if(Down(EKeys::LeftMouseButton) && PC->GetMousePosition(X,Y))
                State->Pad.draw(int((X-W*.5f)/Scale)+rail::SketchPad::width/2,int((Y-H*.5f)/Scale)+rail::SketchPad::height/2);
            else State->Pad.lift();
            Play.tick(Dt,{});UpdateScene();
            if((State->SaveTimer+=Dt)>=5.f && !State->ReadOnly)CompanyFile(true);
            return;
        }
        auto& P=State->Prompt;
        if(Hit(EKeys::BackSpace) && !P.IsEmpty())P.LeftChopInline(1);
        if(P.Len()<160)
        {
            for(TCHAR Ch='A';Ch<='Z';++Ch)
                if(Hit(FKey(FName(*FString::Chr(Ch)))))P.AppendChar(FChar::ToLower(Ch));
            const FKey Digits[]={EKeys::Zero,EKeys::One,EKeys::Two,EKeys::Three,EKeys::Four,EKeys::Five,EKeys::Six,EKeys::Seven,EKeys::Eight,EKeys::Nine};
            for(int32 I=0;I<10;I++)if(Hit(Digits[I]))P.AppendChar(TCHAR('0'+I));
            if(Hit(EKeys::SpaceBar))P.AppendChar(' ');
        }
        const FKey Edits[]={EKeys::F1,EKeys::F2,EKeys::F3,EKeys::F4,EKeys::F5,EKeys::F6,EKeys::F7,EKeys::F8,EKeys::Escape,EKeys::F9};
        for(int32 I=0;I<10;++I)if(Hit(Edits[I]))Command(12+I);
        if(Hit(EKeys::Enter))Command(10);
        if(Hit(EKeys::Left)||Hit(EKeys::Gamepad_LeftShoulder))Command(22);
        if(Hit(EKeys::Right)||Hit(EKeys::Gamepad_RightShoulder))Command(23);
        if(Hit(EKeys::F11)||Hit(EKeys::F12))
        {
            int32 Index=(int32(J.train.category())+int32(rail::Group::Count)+(Hit(EKeys::F11)?-1:1))%int32(rail::Group::Count);
            for(int32 I=0;I<rail::fleetSize;++I)if(int32(rail::group(rail::Series(I)))==Index)
            {
                Play.select(rail::Series(I));State->Prompt.Empty();Rebuild();break;
            }
        }
        if(Hit(EKeys::F10)||Hit(EKeys::Gamepad_FaceButton_Top))Command(24);
        if(Hit(EKeys::Gamepad_FaceButton_Bottom))Command(21);
        if(Hit(EKeys::Gamepad_FaceButton_Right))Command(20);
        if(Hit(EKeys::Gamepad_DPad_Left))Command(12);
        if(Hit(EKeys::Gamepad_DPad_Right))Command(13);
        if(Hit(EKeys::Gamepad_DPad_Up))Command(14);
        if(Hit(EKeys::Gamepad_DPad_Down))Command(15);
    }
    else
    {
        Input.forward=int(Down(EKeys::W))-int(Down(EKeys::S))+Axis(EKeys::Gamepad_LeftY);
        Input.side=int(Down(EKeys::D))-int(Down(EKeys::A))+Axis(EKeys::Gamepad_LeftX);
        Input.power=Down(EKeys::Up)||Axis(EKeys::Gamepad_RightTriggerAxis)>.2f;
        Input.brake=Down(EKeys::Down)||Down(EKeys::SpaceBar)||Axis(EKeys::Gamepad_LeftTriggerAxis)>.2f;
        State->Horn=Down(EKeys::H)||Down(EKeys::Gamepad_LeftShoulder);
        if(Hit(EKeys::E)||Hit(EKeys::Gamepad_FaceButton_Bottom))Command(1);
        if(Hit(EKeys::C)||Hit(EKeys::Gamepad_FaceButton_Top))Command(2);
        if(Hit(EKeys::O)||Hit(EKeys::Gamepad_FaceButton_Left))Command(3);
        if(Hit(EKeys::One))Play.view(rail::View::Driver);
        if(Hit(EKeys::Two)||Hit(EKeys::Gamepad_DPad_Left))Command(4);
        if(Hit(EKeys::Three)||Hit(EKeys::Gamepad_RightShoulder))Command(5);
        if(Hit(EKeys::Four)||Hit(EKeys::Gamepad_DPad_Right))Command(8);
        if(Hit(EKeys::Five))Command(9);
        if((J.view!=rail::View::Walk && Hit(EKeys::A))||Hit(EKeys::Gamepad_DPad_Up))Command(6);
        if(Hit(EKeys::B) || (!J.onboard && Hit(EKeys::Gamepad_FaceButton_Right)))Play.manage();
        else if(Hit(EKeys::R)||Hit(EKeys::Gamepad_FaceButton_Right))Command(7);
        float X=0,Y=0;PC->GetInputMouseDelta(X,Y);
        J.look(-X*.003-Dt*1.9*Axis(EKeys::Gamepad_RightX),Y*.003+Dt*1.9*Axis(EKeys::Gamepad_RightY));
    }
    Play.tick(Dt,Input);UpdateScene();
    if((State->SaveTimer+=Dt)>=5.f && !State->ReadOnly)CompanyFile(true);
    for(int32 Block=0;Block<5 && Wave->GetAvailableAudioByteCount()<9600;Block++)
    {
        int16 Buffer[1024];
        for(auto& Sample:Buffer)Sample=int16(30000*State->Mixer.sample(48000,Play.office?0.:J.run.speed,State->Horn,J.train.series));
        Wave->QueueAudio(reinterpret_cast<const uint8*>(Buffer),sizeof(Buffer));
    }
}
void ARailHUD::DrawHUD()
{
    Super::DrawHUD();
    auto* Driver=Cast<ARailPawn>(GetOwningPawn());
    if(!Driver||!Driver->State || !Canvas)return;
    auto& S=*Driver->State;auto& J=S.Studio.game;
    float Scale=FMath::Clamp(Canvas->SizeX/1440.f,.65f,2.f);
    FLinearColor Ink(.006f,.016f,.025f,.91f),Mint(.21f,.91f,.69f);
    auto Line=[&](const FString& Text,float X,float Y,FLinearColor Tint,float Size){
        DrawText(Text,Tint,X,Y,GEngine->GetMediumFont(),Scale*Size);
    };
    if(S.Studio.office)
    {
        const auto& C=S.Studio.company;
        const auto Q=rail::estimate(J.train);
        auto White=FLinearColor::White;
        float Top=Canvas->SizeY-(221+C.count*31)*Scale;
        DrawRect(Ink,24,24,1050*Scale,84*Scale);
        Line(FString::Printf(TEXT("MIDORI RAILWAY      %lld yen      Day %d      %dx      %lld riders   %lld t today"),
            (long long)C.cash(),C.day(),C.speeds[C.rate],(long long)C.today.riders,(long long)C.today.tonnes),40,24+9*Scale,Mint,1.36f);
        Line(FString::Printf(TEXT("Sales %lld     Running costs %lld     Profit %lld      Space Pause     1 / 2 / 3 Speed"),
            (long long)C.today.sales(),(long long)C.today.operations,(long long)C.today.profit()),40,24+47*Scale,White,1.05f);
        DrawRect(Ink,24,Top,1100*Scale,(202+C.count*31)*Scale);
        auto Row=[&](const FString& Text,FLinearColor Color){Line(Text,40,Top+12*Scale,Color,1.1f);Top+=31*Scale;};
        Row(FString::Printf(TEXT("Q  Aobane   %d waiting   %d t      E  Hinode   %d waiting   %d t      Left / Right   Fare %d"),
            C.towns[0].waiting,C.towns[0].goods,C.towns[1].waiting,C.towns[1].goods,C.fare),Mint);
        for(int32 I=0;I<C.count;I++)
        {
            auto& T=C.trains[I];
            Row(FString::Printf(TEXT("%s %d   %s       To %s     %d km/h      %d / %d %s      %lld profit"),
                S.Studio.focus==I?TEXT(">"):TEXT(" "),I+1,UTF8_TO_TCHAR(T.design.type().code),UTF8_TO_TCHAR(rail::stops[T.destination()]),
                int(T.run.speed*3.6),T.load,rail::estimate(T.design).capacity,T.design.freight()?TEXT("t"):TEXT("aboard"),(long long)T.total.profit()),I==S.Studio.focus?Mint:White);
        }
        Row(FString::Printf(TEXT("Factory     %s      %d cars      %d %s      %lld yen per trip"),UTF8_TO_TCHAR(J.train.type().title),
            J.train.cars,Q.capacity,J.train.freight()?TEXT("tonnes"):TEXT("riders"),(long long)Q.running()),White);
        FString Offer=TEXT("Enter    Buy line with stations for 80000 yen");
        if(C.count==rail::maxServices)
        {
            if(C.trains[S.Studio.focus].replacement)Offer=TEXT("Swap booked for the next stop");
            else if(!S.Studio.quote())Offer=TEXT("In service. Choose a different train to swap.");
            else Offer=FString::Printf(TEXT("Enter   Swap train %d at next stop for %lld yen"),S.Studio.focus+1,(long long)S.Studio.quote());
        }
        else if(C.open)Offer=FString::Printf(TEXT("Enter    Build and run for %lld yen%s"),(long long)C.price(J.train),
            C.count?TEXT(" including track"):TEXT(""));
        Row(Offer+TEXT("       C   Factory      B   Test track"),Mint);
        Row(TEXT("Tab   Follow next train        R   Ride        D   Drive        B   Back to company during a ride"),White);
        Row(S.ReadOnly?TEXT("Save unreadable. Autosave disabled."):S.SaveFailed?TEXT("Company save failed."):UTF8_TO_TCHAR(C.advice()),Mint);
        return;
    }
    DrawRect(Ink,24,24,340*Scale,78*Scale);
    Line(TEXT("k a i t r a i n 2     /    AOBANE"),24+15*Scale,24+9*Scale,Mint,1.f);
    Line(FString::Printf(TEXT("%03d km/h     %d m     %s"),int(J.run.speed*3.6+.5),int(J.run.position),J.run.automatic?TEXT("AUTO"):TEXT("")),
        24+15*Scale,24+33*Scale,FLinearColor::White,1.44f);
    if(S.Drawing)
    {
        float W=rail::SketchPad::width*Scale,H=rail::SketchPad::height*Scale;
        float Left=(Canvas->SizeX-W)*.5f,Top=(Canvas->SizeY-H)*.5f;
        DrawRect(Ink,Left-12,Top-48,W+24,H+106);
        DrawRect(FLinearColor::White,Left,Top,W,H);
        Line(TEXT("Draw the side of one train with its nose on the right"),Left,Top-36,Mint,1.2f);
        for(auto L:S.Pad.lines)
            DrawLine(Left+L.x0*Scale,Top+L.y0*Scale,Left+L.x1*Scale,Top+L.y1*Scale,ToColor(L.color),6*Scale);
        Line(TEXT("Enter   Preview       Backspace   Clear       Tab   Back"),Left,Top+H+9,Mint,1.2f);
        return;
    }
    if(!S.Studio.editing())
    {
        float Y=Canvas->SizeY-100*Scale;
        DrawRect(Ink,24,Y,797*Scale,78*Scale);
        if(S.Studio.visiting())
        {
            auto& T=S.Studio.company.trains[S.Studio.active];
            Line(FString::Printf(TEXT("To %s     %d %s      %s      A   Switch driver"),UTF8_TO_TCHAR(rail::stops[T.destination()]),T.load,T.design.freight()?TEXT("t"):TEXT("aboard"),
                S.Studio.manual?TEXT("Hold Up to drive"):TEXT("Auto")),40,Y+9*Scale,FLinearColor::White,1.18f);
            Line(TEXT("1 Cab     2 Ride     3 Chase     4 Trackside     5 Walk     O Next train     B Company"),40,Y+44*Scale,Mint,1.f);
            return;
        }
        Line(UTF8_TO_TCHAR(J.hint()),24+16*Scale,Y+9*Scale,FLinearColor::White,1.27f);
        Line(TEXT("O   Doors       1   Drive       2   Passenger       3   Chase       4   Trackside       5   Walk       R   Return     B   Company"),
            24+16*Scale,Y+44*Scale,Mint,.99f);
        return;
    }
    if(!rail::showDesigner)
    {
        float Top=Canvas->SizeY-164*Scale;
        DrawRect(Ink,24,Top,948*Scale,138*Scale);
        auto Q=rail::estimate(J.train);
        Line(FString::Printf(TEXT("<  %s  >     %s    %d cars    %d km/h"),
            UTF8_TO_TCHAR(J.train.type().title),UTF8_TO_TCHAR(rail::groups[int(J.train.category())]),
            J.train.cars,J.train.speedKmh),40,Top+16*Scale,Mint,1.19f);
        Line(FString::Printf(TEXT("%d %s    %lld yen to build    %lld yen per trip"),
            Q.capacity,J.train.freight()?TEXT("tonnes"):TEXT("riders"),(long long)Q.build,(long long)Q.running()),
            40,Top+57*Scale,FLinearColor::White,1.06f);
        Line(TEXT("Arrows   Train      F11/F12   Group      Enter   Choose      Esc   Cancel"),40,Top+96*Scale,Mint,1.06f);
        return;
    }
    float Y=Canvas->SizeY-218*Scale;
    DrawRect(Ink,24,Y,1054*Scale,192*Scale);
    Line(FString::Printf(TEXT("<  %s  >     %s     %.1f m     %d cars     %d km/h     Slot %d"),
        UTF8_TO_TCHAR(J.train.type().title),
        UTF8_TO_TCHAR(rail::names[int(J.train.paint)]),J.train.nose(),J.train.cars,J.train.speedKmh,S.Selected),
        40,Y+16*Scale,Mint,1.19f);
    Line(S.Prompt.IsEmpty()?FString(TEXT("Try a blue bullet train with a really long nose")):S.Prompt.Right(64)+TEXT("_"),
        40,Y+53*Scale,FLinearColor::White,1.36f);
    Line(TEXT("Tab  Draw     Enter  Preview     F1  Paint     F2  Nose     F3  Cars     F4  Speed     F5  Undo     F6  Redo"),
        40,Y+98*Scale,FLinearColor::White,1.06f);
    Line(TEXT("Arrows  Model    F7  Slot    F8  Load    Esc  Cancel    F9  Save and build    F10  Try    F11/F12  Group"),40,Y+126*Scale,FLinearColor::White,1.06f);
    auto Q=rail::estimate(J.train);
    auto Info=FString::Printf(TEXT("%d %s     %lld yen to build     %lld yen per trip"),Q.capacity,J.train.freight()?TEXT("tonnes"):TEXT("riders"),(long long)Q.build,(long long)Q.running());
    Line(S.Studio.message.empty()?Info:FString(UTF8_TO_TCHAR(S.Studio.message.c_str())),40,Y+158*Scale,Mint,1.f);
}
