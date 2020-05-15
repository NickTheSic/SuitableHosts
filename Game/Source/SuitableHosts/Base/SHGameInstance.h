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
    int32 RandomSeed = 0;
    int32 OpponentCount = 1;
    int32 LevelWidth = 2;
    int32 LevelHeight = 2;
};
