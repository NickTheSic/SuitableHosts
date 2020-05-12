// Fill out your copyright notice in the Description page of Project Settings.


#include "SpeciesComponent.h"

#include "../Mutations/MutationManagerComponent.h"
#include "UObject/ConstructorHelpers.h"

// Sets default values for this component's properties
USpeciesComponent::USpeciesComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// Get the SpeciesComponent blueprint that we'll be using.
	static ConstructorHelpers::FClassFinder<UMutationManagerComponent> MutationBPClass(TEXT("/Game/Blueprints/Mutations/BP_MutationManagerComponent"));
	MutationManagerComponentClass = MutationBPClass.Class;
}

void USpeciesComponent::Step(float StepTime)
{
	MutationManagerComponent->Step(StepTime);
}

float USpeciesComponent::GetEfficiency()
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

void USpeciesComponent::SetSymbioteLifespan(float value)
{
	SymbioteLifespan = value;
}

// Called when the game starts
void USpeciesComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	//MutationManagerComponentClass = MutationBPClass.Class;
	//MutationManagerComponent->Step(StepTime);

	MutationManagerComponent = MutationManagerComponentClass->GetDefaultObject<UMutationManagerComponent>();
	MutationManagerComponent->RegisterComponent();

}


// Called every frame
void USpeciesComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

