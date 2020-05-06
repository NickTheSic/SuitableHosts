// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "SHGameStateBase.generated.h"

/**
 * 
 */

UENUM()
enum class EPlayState {
    Playing, Paused
};

UCLASS()
class SUITABLEHOSTS_API ASHGameStateBase : public AGameStateBase
{
    GENERATED_BODY()
public:
    unsigned int GameTick;
    float GameTime;
    unsigned int GameSpeed;
    class ASHLevel* ActiveLevel;
    EPlayState PlayState;
    //TArray<class Command*> CommandQueue;
};
