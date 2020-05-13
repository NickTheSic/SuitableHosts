// Fill out your copyright notice in the Description page of Project Settings.


#include "Region.h"

#include "RegionTypeComponent.h"
#include "Human.h"

#include "../Base/SHGameStateBase.h"

#include "Components/StaticMeshComponent.h"

// Sets default values
ARegion::ARegion()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// TODO: Pick the correct region based on some passed in parameters, like its ERegionType.
	// This will, unfortunately, require an init function.

	RegionTypeComponent = CreateDefaultSubobject<URegionTypeComponent>("Region Type");
	RegionTypeComponent->PopulationMinimum = 10;
	RegionTypeComponent->PopulationMaximum = 1000;

	RegionMesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");

}

uint8 ARegion::GetRegionType()
{
	//Let's hope that this converts it to a uint8 val we can use
	//if (RegionTypeComponent)
		//return (uint8)(RegionTypeComponent->RegionType);
	return 9;// (uint8)(RegionTypeComponent->RegionType);
}

void ARegion::Assess(USpeciesComponent* assessing_species)
{
	// Start with a percentage of 0
	float temp_assessment_percentage = 0.0f;

	// any attempt at assessment should flag this as true
	bHasBeenAssessed = true;

	// get the array of all humans in the region
	TArray<UHuman*> humans = GetHumans();

	// for each human, perform an assessment.
	for (auto human : humans) {
		if (human != nullptr) {
			temp_assessment_percentage += human->Assess(assessing_species);
		}
	}

	// the final assessment is the sum of temporary assessments divided by the number of humans
	// unless we fuck up, this should be a nice value between 0 and 1.0f
	AssessmentPercentage = temp_assessment_percentage / (float)humans.Num();

	// so, just in case, we clamp it :)
	FMath::Clamp<float>(AssessmentPercentage, 0.0f, 1.0f);
}

// Called when the game starts or when spawned
void ARegion::BeginPlay()
{
	Super::BeginPlay();

	// Create an array for dead humans
	DeadHumans = TArray<UHuman*>();

	ASHGameStateBase* GameState = GetWorld()->GetGameState<ASHGameStateBase>();
	
	// int HumanPopulation = FMath::RandRange(RegionTypeComponent->PopulationMinimum, RegionTypeComponent->PopulationMaximum);
	int HumanPopulation = GameState->GetRandomizer().RandRange(RegionTypeComponent->PopulationMinimum, RegionTypeComponent->PopulationMaximum);

	for (int i = 0; i < HumanPopulation; i++) {
		// Create a bunch of new Humans.
		UHuman* human = NewObject<UHuman>();
		human->InitializeHuman(GameState);
		human->SetRegion(this);
		//GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Orange, human->GetPersonName());

		//TODO: make sure humans spawned have parameters that are more in line with their Region.
		// Essentially, an init.

		// Add the human to the Region.
		Humans.Add(human);
	}

}

// Called every frame
void ARegion::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ARegion::Step(float StepTime)
{
	for (auto human : Humans) {
		human->Step(StepTime);
	}

	FlushDeadHumans();
}

void ARegion::DetermineRegionType()
{
	//Giving it a default
	RegionTypeComponent->RegionType = ERegionType::Suburbs;
}

void ARegion::FlushDeadHumans()
{
	while (DeadHumans.Num() != 0) {
		Humans.Remove(DeadHumans.Pop());
	}
}
