// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "Symbiote.generated.h"

/**
 * 
 */

class UHuman;
class ASpecies;

UCLASS()
class SUITABLEHOSTS_API USymbiote : public UObject
{
    GENERATED_BODY()
public:
    USymbiote();
    ~USymbiote();

    void Step(float StepTime);

    USymbiote* Spawn();

    void Die();

    UFUNCTION(BlueprintCallable, Category = "Symbiote Functions")
        UHuman* GetHumanHost() { return HumanHost; }

    UFUNCTION(BlueprintCallable, Category = "Symbiote Functions")
        float GetRemainingLifeSpan() { return RemainingLifespan; }

    UFUNCTION(BlueprintCallable, Category = "Symbiote Functions")
        float GetRemainingTimeUntilSpawn() { return RemainingTimeUntilSpawn; }

    UFUNCTION(BlueprintCallable, Category = "Symbiote Functions")
        float GetHealth() { return Health; }


    ASpecies* ControllingSpecies;
    UHuman* HumanHost;
    float RemainingLifespan;
    float RemainingTimeUntilSpawn;
    float Health; // percentage normalized from 0 to 1

private:
    class UObjectPool* SourcePool;
};
