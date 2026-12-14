#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/HUD.h"
#include "GameFramework/Pawn.h"
#include "RailGameMode.generated.h"

class UCameraComponent;
class UMaterialInstanceDynamic;
class UProceduralMeshComponent;
class USoundWaveProcedural;
class UAudioComponent;
struct FRailState;

UCLASS()
class KAITRAIN2_API ARailGameMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    ARailGameMode();
};

UCLASS()
class KAITRAIN2_API ARailPawn : public APawn
{
    GENERATED_BODY()
public:
    ARailPawn();
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    virtual void EndPlay(const EEndPlayReason::Type Reason) override;
    void Command(int32 Action);
private:
    friend class ARailHUD;
    TSharedPtr<FRailState> State;
    UPROPERTY() TObjectPtr<UCameraComponent> Lens;
    UPROPERTY() TArray<TObjectPtr<UMaterialInstanceDynamic>> Surfaces;
    UPROPERTY() TArray<TObjectPtr<UProceduralMeshComponent>> Cars;
    UPROPERTY() TArray<TObjectPtr<UProceduralMeshComponent>> Wheels;
    UPROPERTY() TArray<TObjectPtr<UProceduralMeshComponent>> DoorPanels;
    UPROPERTY() TObjectPtr<UProceduralMeshComponent> Needle;
    UPROPERTY() TObjectPtr<USoundWaveProcedural> Wave;
    UPROPERTY() TObjectPtr<UAudioComponent> Audio;
    void Rebuild();
    void UpdateScene();
    void Slot(bool Save);
    void CompanyFile(bool Save);
    void Services();
    void Lighting();
};

UCLASS()
class KAITRAIN2_API ARailHUD : public AHUD
{
    GENERATED_BODY()
public:
    virtual void DrawHUD() override;
};
