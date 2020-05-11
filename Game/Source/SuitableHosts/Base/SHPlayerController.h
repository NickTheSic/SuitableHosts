// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "SHPlayerController.generated.h"

class ASpecies;
class ASHGameStateBase;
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

	//Main HUD
	//TEST TODO REMove
	UPROPERTY(EditAnywhere, Category = "Config")
	TSubclassOf<class UHumanPopulationView> HPVtemp;
	UHumanPopulationView* HPV = nullptr;


    UPROPERTY(VisibleAnywhere, Category = "Player Properties")
        bool bCanMutate = true;

    UFUNCTION(BlueprintCallable, Category = "Player Functions|Mutation")
        bool CanMutate(UMutationComponent* mutation, bool enabling_mutation = true);

    UFUNCTION(BlueprintCallable, Category = "Player Functions")
        ASpecies* GetSpecies() { return Species; }
    
    UPROPERTY(VisibleAnywhere, Category = "Player Properties")
    ASpecies* Species;

    UFUNCTION(BlueprintCallable, Category = "Player Functions|Mutation")
        void Mutate(UMutationComponent* mutation, bool enabling_mutation = true);

protected:
	void SetupInputComponent() override;
	virtual void BeginPlay() override;

private:
    ASHGameStateBase* GetSHGameState();
};
