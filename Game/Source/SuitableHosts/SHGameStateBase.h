// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "SHGameStateBase.generated.h"

/**
 * 
 */

UENUM(BlueprintType)
enum class EPlayState : uint8 {
    Playing UMETA(DisplayName = "Playing"),
    Paused UMETA(DisplayName = "Paused"),
};

UCLASS()
class SUITABLEHOSTS_API ASHGameStateBase : public AGameStateBase
{
    GENERATED_BODY()
public:

    UPROPERTY(VisibleAnywhere, Category = "Step Properties")
        unsigned int GameTick;
    UPROPERTY(VisibleAnywhere, Category = "Step Properties")
        float GameTime;
    UPROPERTY(VisibleAnywhere, Category = "Step Properties")
        unsigned int GameSpeed;
    //UPROPERTY(VisibleAnywhere, Category = "Step Properties")
        const float TickDuration = 1.0f / 60.0f;
    
    class ASHLevel* ActiveLevel;
    
    UPROPERTY(VisibleAnywhere, Category = "Gameplay Properties")
        EPlayState PlayState;

    //TArray<class Command*> CommandQueue;

    UFUNCTION(BlueprintCallable, Category = "Level Functions")
        ASHLevel* GetActiveLevel() { return ActiveLevel; }
};
