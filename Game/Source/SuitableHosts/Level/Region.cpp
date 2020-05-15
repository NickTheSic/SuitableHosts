// Fill out your copyright notice in the Description page of Project Settings.


#include "Region.h"

#include "RegionTypeComponent.h"
#include "Human.h"

#include "../Base/SHGameStateBase.h"
#include "../Species/Symbiote.h"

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

int ARegion::GetTotalSymbioteCount()
{
	int total = 0;

	for (auto human : Humans) {
		total += human->GetSymbiotes().Num();
	}

	return total;

}

int ARegion::GetDisposableSymbioteCount()
{
	// Default to zero
	int disposable = 0;

	// Get the symbiote count for each human and, if it's greater than 0, subtract 1, since 1 always has to remain inside a host
	for (auto human : Humans) {
		int sym_count = human->GetSymbiotes().Num();

		// If there's more than 0 results, subtract 1 and add the result to the output total.
		if (sym_count > 0) {
			sym_count--;
			disposable += sym_count;
		}
	}

	return disposable;
}

TArray<USymbiote*> ARegion::GetAvailableSymbiotes(int count)
{
	int total = count;

	// If a count has not been entered, or the count is greater than the available symbiotes,
	// just use _all_ of the available symbiotes.
	if (total == 0 || total > GetDisposableSymbioteCount()) {
		total = GetDisposableSymbioteCount();
	}

	TArray<USymbiote*> available_symbiotes;

	TArray<UHuman*> HumanCandidates;

	for (auto human : Humans) {
		if (human->GetSymbiotes().Num() > 1) {
			HumanCandidates.Add(human);
		}
	}

	// We're gonna hang out in our loop and pull one symbiote from the array at a time.
	// I'm sure there's a more efficient way to do this with calculations of some kind
	// but this way is, at least, the safest and quickest to code I can think of in
	// my ever decreasing amount of time, which should not be wasted on writing
	// extensive comments that say nothing. heavens, no.
	while (true) {
		// assume failure first
		bool success = false;
		for (auto human : HumanCandidates) {
			// get the symbiote count
			if (human->GetSymbiotes().Num() > 1) {

				// If there's more than one Symbiote, we pop one off the top of the list
				available_symbiotes.Add( human->GetSymbiotes().Pop() );

				// being in here means we have succeeded
				success = true;

				// if the amount of available symbiotes is now at or above (somehow) our total,
				// we can break and do whatever other processing this event may require
				if (available_symbiotes.Num() >= total) {
					break;
				}
			}
		}
		if (success == false) {
			break;
		}
	}

	return available_symbiotes;
}

TArray<USymbiote*> ARegion::GetAllSymbiotes()
{
	TArray<USymbiote*> total_symbiotes;

	// For every human, we add its array of symbiotes to the list 
	for (auto human : Humans) {
		//NB:  This operator overloading is equivalent to TArray::Append()
		total_symbiotes += human->GetSymbiotes();
	}

	return total_symbiotes;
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

void ARegion::Examine(USpeciesComponent* examining_species)
{
	//TODO: Similar to Assess.
}

void ARegion::Infest(TArray<USymbiote*> InfestingSymbiotes)
{
	// get the array of all humans in the region
	TArray<UHuman*> humans = GetHumans();

	while (InfestingSymbiotes.Num() != 0) {

		// iterate through the collectin of humans
		for (auto human : humans) {

			// doublecheck that we actually have any symbiotes left
			if (InfestingSymbiotes.Num() != 0) {
				// attempt to add an available symbiote to every human.
				human->Infest(InfestingSymbiotes.Pop());
			}
			else {
				break;
			}
		}
	}
}

void ARegion::Absorb(USpeciesComponent* absorbing_species)
{
	//TODO: whatever this work is
	TArray<USymbiote*> syms = GetAllSymbiotes();

	for (auto s : syms) {
		s->SetControllingSpecies(absorbing_species);
	}
}

// Called when the game starts or when spawned
void ARegion::BeginPlay()
{
	Super::BeginPlay();

	// Create an array for dead humans
	DeadHumans = TArray<UHuman*>();

	ASHGameStateBase* GameState = GetWorld()->GetGameState<ASHGameStateBase>();
	
	// int HumanPopulation = FMath::RandRange(RegionTypeComponent->PopulationMinimum, RegionTypeComponent->PopulationMaximum);
	int HumanPopulation = GameState->Randomizer.RandRange(RegionTypeComponent->PopulationMinimum, RegionTypeComponent->PopulationMaximum);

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
