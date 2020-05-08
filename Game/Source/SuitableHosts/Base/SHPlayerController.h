// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "SHPlayerController.generated.h"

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
    
    class ASpecies* Species;

protected:
	void SetupInputComponent() override;
};
