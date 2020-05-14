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
    int32 RandomSeed;
    int32 OpponentCount;
    int32 LevelWidth;
    int32 LevelHeight;
};
