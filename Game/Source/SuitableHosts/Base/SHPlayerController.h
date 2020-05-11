// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "SHPlayerController.generated.h"

class ASpecies;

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

	//Main HUD
	//TEST TODO REMove
	UPROPERTY(EditAnywhere, Category = "Config")
	TSubclassOf<class UHumanPopulationView> HPVtemp;
	UHumanPopulationView* HPV = nullptr;

    UFUNCTION(BlueprintCallable, Category = "Player Functions")
        ASpecies* GetSpecies() { return Species; }
    
    ASpecies* Species;

protected:
	void SetupInputComponent() override;
	virtual void BeginPlay() override;
};
