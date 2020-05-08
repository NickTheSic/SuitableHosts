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
	TArray<class ASymbiote*> SymbiotePopulation;
	class UMutationComponent* MutationComponent;
	float Health;
	float Lifespan;
	float BirthRate;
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

	bool bIsDormant;


	UFUNCTION(BlueprintCallable, Category = "Symbiote Functions")
		void SetIsDormant(bool state) { bIsDormant = state; }

	UFUNCTION(BlueprintCallable, Category = "Species Functions")
		float GetSymbiotePopulation() { return SymbiotePopulation.Num(); }
	UFUNCTION(BlueprintCallable, Category = "Species Functions")
		float GetEfficiency();
	UFUNCTION(BlueprintCallable, Category = "Species Functions")
		float GetBirthRate() { return BirthRate; }

	UFUNCTION(BlueprintCallable, Category = "Species Functions")
		float GetToxicity() { return Toxicity; }
	UFUNCTION(BlueprintCallable, Category = "Symbiote Functions")
		bool GetIsDormant() { return bIsDormant; }

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;


public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
