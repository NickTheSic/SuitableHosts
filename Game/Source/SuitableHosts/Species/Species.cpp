// Fill out your copyright notice in the Description page of Project Settings.


#include "Species.h"

#include "../Mutations/MutationManagerComponent.h"

// Sets default values
ASpecies::ASpecies()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.

	// I don't think the Species itself needs to tick ever.
	PrimaryActorTick.bCanEverTick = false;
	MutationManagerComponent = CreateDefaultSubobject<UMutationManagerComponent>("Mutation Manager");
}

void ASpecies::Step(float StepTime)
{
	MutationManagerComponent->Step(StepTime);
}

float ASpecies::GetEfficiency()
{

	//TODO: Figure out how to calculate this properly.
	// This is a calculation that takes every hazard into consideration.
	float BaseEfficiency = 1.0f;

	/*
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
	*/

    return BaseEfficiency;
}

// Called when the game starts or when spawned
void ASpecies::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ASpecies::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

