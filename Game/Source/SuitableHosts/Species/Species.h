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

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	void Step();

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
