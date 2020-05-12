// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "SHPlayerController.generated.h"

class USpeciesComponent;
class ASHGameStateBase;
class ASHPlayerPawn;
class UMutationComponent;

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


	UPROPERTY(EditAnywhere, Category = "Config")
	TSubclassOf<class URegionView> Regiontemp;
	URegionView* RegionWidget = nullptr;

    UFUNCTION(BlueprintCallable, Category = "Player Functions")
        USpeciesComponent* GetPlayerSpecies();

    UFUNCTION(BlueprintCallable, Category = "Player Functions")
        ASHPlayerPawn* GetSHPawn();

    UFUNCTION(BlueprintCallable, Category = "Player Functions|Mutation")
        void Mutate(UMutationComponent* mutation, bool mutation_is_enabled);

protected:
	void SetupInputComponent() override;
	virtual void BeginPlay() override;

private:
    ASHGameStateBase* GetSHGameState();
};
