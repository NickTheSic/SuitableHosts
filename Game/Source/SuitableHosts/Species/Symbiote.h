// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "Symbiote.generated.h"

/**
 * 
 */

class UHuman;
class USpeciesComponent;
class UObjectPool;

UCLASS()
class SUITABLEHOSTS_API USymbiote : public UObject
{
    GENERATED_BODY()
public:
    USymbiote();
    ~USymbiote();

    void Step(float StepTime);

    USymbiote* Spawn();

    void Init(USpeciesComponent* species, UHuman* human, float lifespan, float birthrate, float health);

    void Die();

    UFUNCTION(BlueprintCallable, Category = "Symbiote Functions")
        USpeciesComponent* GetControllingSpecies() { return ControllingSpecies; }

    UFUNCTION(BlueprintCallable, Category = "Symbiote Functions")
        UHuman* GetHumanHost() { return HumanHost; }

    UFUNCTION(BlueprintCallable, Category = "Symbiote Functions")
        float GetRemainingLifeSpan() { return RemainingLifespan; }

    UFUNCTION(BlueprintCallable, Category = "Symbiote Functions")
        float GetRemainingTimeUntilSpawn() { return RemainingTimeUntilSpawn; }

    UFUNCTION(BlueprintCallable, Category = "Symbiote Functions")
        float GetHealth() { return Health; }


    UFUNCTION(BlueprintCallable, Category = "Symbiote Functions")
        void SetControllingSpecies(USpeciesComponent* species) { ControllingSpecies = species; }

    UFUNCTION(BlueprintCallable, Category = "Symbiote Functions")
        void SetHumanHost(UHuman* host) { HumanHost = host; }

    UFUNCTION(BlueprintCallable, Category = "Symbiote Functions")
        void SetLifespan(float lifespan) { RemainingLifespan = lifespan; }

    UFUNCTION(BlueprintCallable, Category = "Symbiote Functions")
        void SetSpawnTime(float spawntime) { RemainingTimeUntilSpawn = spawntime; }

    UFUNCTION(BlueprintCallable, Category = "Symbiote Functions")
        void SetHealth(float health) { Health = health; }

    void SetSourcePool(UObjectPool* pool) { SourcePool = pool; }
    void SetDeathPool(UObjectPool* pool) { DeathPool = pool; }

protected:
    USpeciesComponent* ControllingSpecies;
    UHuman* HumanHost;
    float RemainingLifespan;
    float RemainingTimeUntilSpawn;
    float Health; // percentage normalized from 0 to 1
    bool bIsDead;

private:
    class UObjectPool* SourcePool;
    class UObjectPool* DeathPool;
};
