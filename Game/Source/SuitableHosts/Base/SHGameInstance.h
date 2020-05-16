// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "SHGameInstance.generated.h"

/**
 * 
 */
UCLASS()
class SUITABLEHOSTS_API USHGameInstance : public UGameInstance
{
	GENERATED_BODY()
public:
    UPROPERTY(BlueprintReadWrite, Category = "Gameplay Settings")
        int32 RandomSeed = 0;
    UPROPERTY(BlueprintReadWrite, Category = "Gameplay Settings")
        int32 OpponentCount = 1;
    UPROPERTY(BlueprintReadWrite, Category = "Gameplay Settings")
        int32 LevelWidth = 2;
    UPROPERTY(BlueprintReadWrite, Category = "Gameplay Settings")
        int32 LevelHeight = 2;
};
