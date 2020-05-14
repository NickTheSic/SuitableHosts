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
    virtual void BeginPlay() override;

    virtual void PostInitializeComponents() override;

    UPROPERTY(VisibleAnywhere, Category = "Gameplay Properties")
        int32 RandomSeed = 0;

    UPROPERTY(VisibleAnywhere, Category = "Gameplay Properties")
        int32 OpponentCount = 1;

    UPROPERTY(VisibleAnywhere, Category = "Step Properties")
        unsigned int GameTick; // How many ticks have passed in the Level. Commands store this to time their firing.
    UPROPERTY(VisibleAnywhere, Category = "Step Properties")
        float GameTime; // The amount of time that has passed in the Level. An accumulation of DeltaTime.
    UPROPERTY(VisibleAnywhere, Category = "Step Properties")
        float GameSpeed; // How fast the game is. Multiplied against BaseStepLength to determine tick rate.
    UPROPERTY(VisibleAnywhere, Category = "Step Properties")
        float TickOverflow; // How much time is left over from previous ticks. We subtract from this to figure out how many steps need to be done.
    
    const float BaseStepLength = 1.0f / 30.0f; // A step is 1/30th of a second (which is currently half the frame rate
    
    class ASHLevel* ActiveLevel;
    
    UPROPERTY(VisibleAnywhere, Category = "Gameplay Properties")
        EPlayState PlayState;

    struct FCommandQueue* CommandQueue;

    UFUNCTION(BlueprintCallable, Category = "Level Functions")
        ASHLevel* GetActiveLevel() { return ActiveLevel; }

    //UFUNCTION(BlueprintCallable, Category = "Level Functions")
        unsigned int GetGameTick() { return GameTick; }

    UFUNCTION(BlueprintCallable, Category = "Level Functions")
        float GetGameTime() { return GameTime; }

    UFUNCTION(BlueprintCallable, Category = "Level Functions")
        float GetGameSpeed() { return GameSpeed; }

    UFUNCTION(BlueprintCallable, Category = "Level Functions")
        void IncreaseGameSpeed();

    UFUNCTION(BlueprintCallable, Category = "Level Functions")
        void DecreaseGameSpeed();

    UFUNCTION(BlueprintCallable, Category = "Level Functions")
        void TogglePausePlay();

    UFUNCTION(BlueprintCallable, Category = "Level Functions|Randomization")
        int GetRandomSeed() { return RandomSeed; }
    UFUNCTION(BlueprintCallable, Category = "Level Functions|Randomization")
        void SetRandomSeed(int32 value) { RandomSeed = value; }

    //TODO: Pointer? So I can pass this around.
    FRandomStream Randomizer;
};
