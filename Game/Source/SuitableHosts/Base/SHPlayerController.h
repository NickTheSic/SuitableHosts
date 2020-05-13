// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "SHPlayerController.generated.h"

class USpeciesComponent;
class ASHGameStateBase;
class ASHPlayerPawn;
class UMutationComponent;
class ARegion;

/**
 * 
 */
UCLASS()
class SUITABLEHOSTS_API ASHPlayerController : public APlayerController
{
	GENERATED_BODY()
public:
    ASHPlayerController();

    void MouseClick();
	void AltMouseClick();


	UPROPERTY(EditAnywhere, Category = "Config")
	TSubclassOf<class URegionView> Regiontemp;
	URegionView* RegionWidget = nullptr;

    UFUNCTION(BlueprintCallable, Category = "Player Functions")
        USpeciesComponent* GetPlayerSpecies();

    UFUNCTION(BlueprintCallable, Category = "Player Functions")
        ASHPlayerPawn* GetSHPawn();


    /////////////////////
    // Player Commands
    //////////////////
    UFUNCTION(BlueprintCallable, Category = "Player Functions|Mutation")
        void Mutate(UMutationComponent* mutation, bool mutation_is_enabled);

    UFUNCTION(BlueprintCallable, Category = "Player Functions|Absorb")
        void Absorb(ARegion* source_region, ARegion* target_region);

    // The actual execution of Absorb, to be called by the AbsorbCommand
    void PerformAbsorb(ARegion* source_region, ARegion* target_region);

    UFUNCTION(BlueprintCallable, Category = "Player Functions|Absorb")
        void Assess(ARegion* region);

    // The actual execution of Assess, to be called by the AssessCommand
    void PerformAssess(ARegion* region);

    UFUNCTION(BlueprintCallable, Category = "Player Functions|Absorb")
        void Infest(ARegion* source_region, ARegion* target_region, int count = 0);

    // The actual execution of Infest, to be called by the InfestCommand
    void PerformInfest(ARegion* source_region, ARegion* target_region, int count = 0);

protected:
	void SetupInputComponent() override;
	virtual void BeginPlay() override;

private:
    ASHGameStateBase* GetSHGameState();
};
