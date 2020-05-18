// Fill out your copyright notice in the Description page of Project Settings.


#include "SpeciesComponent.h"

#include "../Base/SHGameStateBase.h"
#include "../Base/SHPlayerPawn.h"
#include "../Level/Region.h"
#include "../Mutations/MutationComponent.h"
#include "../Mutations/MutationManagerComponent.h"

#include "UObject/ConstructorHelpers.h"
#include "GameFramework/Actor.h"
#include "Engine/World.h"

// Sets default values for this component's properties
USpeciesComponent::USpeciesComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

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
	EnvironmentAffects.Add(TemperatureSensitivity);
	EnvironmentAffects.Add(AirPressureSensitivity);
	EnvironmentAffects.Add(ArgonSensitivity);
}

void USpeciesComponent::Step(float StepTime)
{
	//MutationManagerComponent->Step(StepTime);
}

FString USpeciesComponent::GetSpeciesStatsAsString()
{
	FString outputstring = FString();

	outputstring.Append(FString::Printf(TEXT("Lifespan: %.2f\n"), SymbioteLifespan));
	outputstring.Append(FString::Printf(TEXT("Birth Rate: %.2f\n"), BirthRate));
	outputstring.Append(FString::Printf(TEXT("Efficiency: %.1f%\n"), GetEfficiency()*100.0f));
	outputstring.Append(FString::Printf(TEXT("Detectability: %.2f\n"), Detectability));
	outputstring.Append(FString::Printf(TEXT("Aggression: %.2f\n"), Aggression));
	outputstring.Append(FString::Printf(TEXT("Toxicity: %.2f\n"), Toxicity));

	FString RegionList;

	outputstring.Append("Controlled Regions: ");

	for (int i = 0; i < ActiveRegions.Num(); i++) {
		RegionList.Append(ActiveRegions[i]->RegionName);
		if (i != ActiveRegions.Num() - 1) {
			RegionList.Append(", ");
		}
		else {
			RegionList.Append("\n");
		}
	}

	outputstring.Append(RegionList);
	

	return outputstring;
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

FExaminationData USpeciesComponent::Examine(USpeciesComponent* examining_species, FExaminationData old_data)
{
	// our output
	FExaminationData returned_data;

	//I was getting a null error in this function so I added some checks

	ASHGameStateBase* gs = nullptr;

	// get our gamestate
	if (UWorld* world = GetWorld())
		gs = world->GetGameState<ASHGameStateBase>();

	if (gs == nullptr)
		return FExaminationData(); //Hopefully never reach here

	// If we have old data, dereference it and get us a copy
	if (old_data.SpeciesReference != nullptr) {
		returned_data = old_data;
	}
	else {
		// Otherwise, construct an empty data set.
		returned_data = FExaminationData();
	}

	// These should always be true
	returned_data.SpeciesReference = this;
	returned_data.bIdentified = true;

	// TODO: oops, need to pass region reference as a parameter to this function to finish this little bit!
	//for (auto region : returned_data.KnownRegionsControlled) {
	//	if (region == target_region) {
	//		break;
	//	}
	//	returned_data.KnownRegionsControlled.Add(this);
	//}


	// the ratio of efficiency is used multiplied against the randomization.
	float examination_efficiency = examining_species->GetEfficiency() / GetEfficiency();



	//
	// Go through each data point and conduct the examination
	//

	// Start with the bools
	if(returned_data.bCanObserveChanges == false)
		returned_data.bCanObserveChanges = (gs->Randomizer.FRandRange(0.0f, 1.0f) * examination_efficiency) > 0.8f; // this one is important, so it should be hard to achieve
	if (returned_data.bHealthExamined == false)
		returned_data.bHealthExamined = (gs->Randomizer.FRandRange(0.0f, 1.0f) * examination_efficiency) > 0.5f;
	if (returned_data.bGrowthRateExamined == false)
		returned_data.bGrowthRateExamined = (gs->Randomizer.FRandRange(0.0f, 1.0f) * examination_efficiency) > 0.5f;
	if (returned_data.bLifespanExamined == false)
		returned_data.bLifespanExamined = (gs->Randomizer.FRandRange(0.0f, 1.0f) * examination_efficiency) > 0.5f;
	if (returned_data.bCompatibilityMinimumExamined == false)
		returned_data.bCompatibilityMinimumExamined = (gs->Randomizer.FRandRange(0.0f, 1.0f) * examination_efficiency) > 0.5f;
	if (returned_data.bAggressionExamined == false)
		returned_data.bAggressionExamined = (gs->Randomizer.FRandRange(0.0f, 1.0f) * examination_efficiency) > 0.5f;
	if (returned_data.bToxicityExamined == false)
		returned_data.bToxicityExamined = (gs->Randomizer.FRandRange(0.0f, 1.0f) * examination_efficiency) > 0.5f;
	if (returned_data.bDormancyExamined == false)
		returned_data.bDormancyExamined = (gs->Randomizer.FRandRange(0.0f, 1.0f) * examination_efficiency) > 0.5f;

	// process the mutations
	TArray<FString> KnownMutations = returned_data.KnownMutations;

	for (auto m : Cast<ASHPlayerPawn>(GetOwner())->MutationManagerComponent->Mutations) {
		// check to see if we know the mutations already.
		if (KnownMutations.Contains<FString>(m->MutationName) == false) {

			// if not test them against efficiency.
			if ( ( gs->Randomizer.FRandRange(0.0f, 1.0f) * examination_efficiency ) > 0.5f ) {
				// if we win, then add the mutation to the list of known mutations.
				KnownMutations.Add(m->MutationName);
			}
		}
	}

	returned_data.KnownMutations = KnownMutations;

	// return the result
	return returned_data;
} // END Examine()

// Called when the game starts
void USpeciesComponent::BeginPlay()
{
	Super::BeginPlay();

}