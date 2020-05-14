// Fill out your copyright notice in the Description page of Project Settings.


#include "SpeciesComponent.h"

#include "UObject/ConstructorHelpers.h"
#include "GameFramework/Actor.h"

// Sets default values for this component's properties
USpeciesComponent::USpeciesComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	//// Get the MutationManagerComponent blueprint that we'll be using.
	//static ConstructorHelpers::FClassFinder<UMutationManagerComponent> MutationBPClass(TEXT("/Game/Blueprints/Mutations/BP_MutationManagerComponent"));
	//if (MutationBPClass.Succeeded()) {
	//	MutationManagerComponentClass = MutationBPClass.Class;
	//	MutationManagerComponent = MutationManagerComponentClass->GetDefaultObject<UMutationManagerComponent>();
	//	MutationManagerComponent->RegisterComponent();
	//}

	FEnvironmentAffect RadiationSensitivity("Radiation", "The effect of solar radiation on the species.");
	FEnvironmentAffect TemperatureSensitivity("Temperature", "The effect of temperature on the species.");
	FEnvironmentAffect AirQualitySensitivity("Air Quality", "The effect of air quality on the species.");
	FEnvironmentAffect AirPressureSensitivity("Air Pressure", "The effect of air pressure (in kPA) on the species.");
	FEnvironmentAffect ArgonSensitivity("Argon", "The effect of atmospheric argon (in PPM) on the species.");

	EnvironmentAffects.Add(RadiationSensitivity);
	EnvironmentAffects.Add(AirQualitySensitivity);
	EnvironmentAffects.Add(AirPressureSensitivity);
	EnvironmentAffects.Add(ArgonSensitivity);
}

void USpeciesComponent::Step(float StepTime)
{
	//MutationManagerComponent->Step(StepTime);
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

FEnvironmentAffect* USpeciesComponent::GetEnvironmentAffectByName(FString name)
{
	FEnvironmentAffect* outputref = nullptr;

	for (auto affect : EnvironmentAffects) {
		if (affect.Name == name) {
			outputref = &affect;
			break;
		}
	}

	return outputref;
}

void USpeciesComponent::SetSymbioteLifespan(float value)
{
	SymbioteLifespan = value;
}

void USpeciesComponent::SetBirthRate(float value)
{
	BirthRate = value;
}

// Called when the game starts
void USpeciesComponent::BeginPlay()
{
	Super::BeginPlay();

}


// Called every frame
void USpeciesComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

