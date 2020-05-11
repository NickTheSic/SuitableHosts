// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "../Level/Region.h"
#include "Species.generated.h"

UCLASS()
class SUITABLEHOSTS_API ASpecies : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ASpecies();
	void Step(float StepTime); // I...don't know if the species itself needs to step at all. I honestly don't think it does.

	FString SpeciesName;
	TArray<class USymbiote*> SymbiotePopulation;

	// Regions you are currently performing some action on (Assess, Detect, Infest, Absorb).
	TArray<class ARegion*> ActiveRegions;
	class UMutationComponent* MutationComponent;
	float Health = 1.0f;
	float Lifespan = 4.0f;
	float BirthRate = 1.5f; // Dumb oversight on my part, but worth noting: this has to be at least half the Lifespan to get 2 offspring for every 1 parent.
	float RadiationUpperLimit;
	float RadiationLowerLimit;
	float RadiationSensitivity;
	float AirQualityUpperLimit;
	float AirQualityLowerLimit;
	float AirQualitySensitivity;
	float AirPressureUpperLimit;
	float AirPressureLowerLimit;
	float AirPressureSensitivity;
	float ArgonLowerLimit;
	float ArgonUpperLimit;
	float ArgonSensitivity;
	TMap<EWaterImpurities, float> WaterImpuritySensitivity;
	float Aggression;
	float Detectability;
	float Toxicity = 0.05f; // the amount of damage we do to a human if we do something wrong, like overspawn

	bool bIsDormant = false;

	UFUNCTION(BlueprintCallable, Category = "Species Functions")
		UMutationComponent* GetMutationComponent() { return MutationComponent; }

	UFUNCTION(BlueprintCallable, Category = "Species Functions")
		float GetHealth() { return Health; }
	UFUNCTION(BlueprintCallable, Category = "Species Functions")
		int GetSymbiotePopulationCount() { return SymbiotePopulation.Num(); }
	UFUNCTION(BlueprintCallable, Category = "Species Functions")
		float GetEfficiency();
	UFUNCTION(BlueprintCallable, Category = "Species Functions")
		float GetSymbioteLifespan() { return Lifespan; }
	UFUNCTION(BlueprintCallable, Category = "Species Functions")
		float GetBirthRate() { return BirthRate; }

	UFUNCTION(BlueprintCallable, Category = "Species Functions")
		float GetToxicity() { return Toxicity; }
	UFUNCTION(BlueprintCallable, Category = "Symbiote Functions")
		bool GetIsDormant() { return bIsDormant; }


	UFUNCTION(BlueprintCallable, Category = "Symbiote Functions")
		void SetIsDormant(bool state) { bIsDormant = state; }

	void AddSymbioteToPopulation(USymbiote* symbiote) { SymbiotePopulation.Add(symbiote); }
	void RemoveSymbioteFromPopulation(USymbiote* symbiote) { SymbiotePopulation.Remove(symbiote); }
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;


public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
