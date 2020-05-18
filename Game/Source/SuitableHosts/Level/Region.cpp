// Fill out your copyright notice in the Description page of Project Settings.


#include "Region.h"

#include "RegionTypeComponent.h"
#include "Human.h"

#include "../Base/SHGameStateBase.h"
#include "../Species/SpeciesComponent.h"
#include "../Species/Symbiote.h"

#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

// Sets default values
ARegion::ARegion()
{
	// Get all of our blueprinted types
	static ConstructorHelpers::FClassFinder<URegionTypeComponent> CityRegionBPClass(TEXT("/Game/Blueprints/RegionTypes/BP_CityRegionTypeComponent"));
	static ConstructorHelpers::FClassFinder<URegionTypeComponent> GovernmentRegionBPClass(TEXT("/Game/Blueprints/RegionTypes/BP_GovernmentRegionTypeComponent"));
	static ConstructorHelpers::FClassFinder<URegionTypeComponent> RuralRegionBPClass(TEXT("/Game/Blueprints/RegionTypes/BP_RuralRegionTypeComponent"));
	static ConstructorHelpers::FClassFinder<URegionTypeComponent> SuburbsRegionBPClass(TEXT("/Game/Blueprints/RegionTypes/BP_SuburbsRegionTypeComponent"));

	// For each region type BP we find, add it to the list of possibilities
	if (CityRegionBPClass.Succeeded() == true) {
		RegionTypes.Add(CityRegionBPClass.Class);
		CityType = CityRegionBPClass.Class;
	}
	if (GovernmentRegionBPClass.Succeeded() == true) {
		RegionTypes.Add(GovernmentRegionBPClass.Class);
		GovernmentType = GovernmentRegionBPClass.Class;
	}
	if (RuralRegionBPClass.Succeeded() == true) {
		RegionTypes.Add(RuralRegionBPClass.Class);
		RuralType = RuralRegionBPClass.Class;
	}
	if (SuburbsRegionBPClass.Succeeded() == true) {
		RegionTypes.Add(SuburbsRegionBPClass.Class);
		SuburbsType = SuburbsRegionBPClass.Class;
	}



 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	// TODO: Pick the correct region based on some passed in parameters, like its ERegionType.
	// This will, unfortunately, require an init function.

	RegionTypeComponent = CreateDefaultSubobject<URegionTypeComponent>("Region Type");
	RegionTypeComponent->PopulationMinimum = 10;
	RegionTypeComponent->PopulationMaximum = 1000;

	RegionMesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh Component");
	RootComponent = RegionMesh;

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
					success = false; // okay, this technically isn't true, but it's the required boolean state
					break;
				}
			}
			else { // If we've run out of available symbiotes, we should fail
				success = false;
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
	//TODO: Probably hafta change this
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
	// If the effort has been made to examine this region, we instantly mark it as true.
	bHasBeenExamined = true;

	// TODO: This should obviously be more elaborate. It should notify the player that the region has no species.
	// If there's no controlling species, we don't need to execute
	if (ControllingSpecies == nullptr) {
		return;
	}

	// check to see if the species has been examined by the examining species in the past
	bool preexamined = false;

	// check for oldData, if preexamined is TRUE.
	FExaminationData oldData;

	for (auto data : examining_species->ExaminationData) {
		if (data.SpeciesReference == ControllingSpecies) {
			preexamined = true;
			oldData = data;
			break;
		}
	}

	// We call Examine on the target species, return examination data, and store that data inside the examining_species
	check(examining_species && "Examining species was null");

	FExaminationData examinationData = ControllingSpecies->Examine(examining_species, oldData);

	if (preexamined == false) {
		examining_species->ExaminationData.Add(examinationData);
	}
	else {
		// if this species has examined before, we just get the old data
		oldData = examinationData;
		//TODO: update data where applicable

	}

}

void ARegion::Infest(TArray<USymbiote*> InfestingSymbiotes)
{
	// get the array of all humans in the region
	TArray<UHuman*> humans = GetHumans();

	//TODO: Fix this big dumb logic which is definitely bad.
	while (InfestingSymbiotes.Num() != 0) {

		// iterate through the collection of humans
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
	// This region's Symbiotes are getting absorbed by the absorbing_species

	// Get all the symbiotes in this region
	TArray<USymbiote*> syms = GetAllSymbiotes();

	// for each symbiote, set their controlling species to the new species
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

	// Get the game state
	ASHGameStateBase* GameState = GetWorld()->GetGameState<ASHGameStateBase>();
	
	// Determine the size of the human population
	int HumanPopulation = GameState->Randomizer.RandRange(RegionTypeComponent->PopulationMinimum, RegionTypeComponent->PopulationMaximum);

	for (int i = 0; i < HumanPopulation; i++) {
		// Create a bunch of new Humans.
		UHuman* human = NewObject<UHuman>();
		//TODO: configure the initialization to match the properties of this region
		//A struct of Initialization Properties?
		human->InitializeHuman(GameState);
		human->SetRegion(this);
		//GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Orange, human->GetPersonName());

		// Add the human to the Region.
		Humans.Add(human);
	}

}

void ARegion::Step(float StepTime)
{
	for (auto human : Humans) {
		if (human != nullptr) {
			human->Step(StepTime);
		}
	}

	FlushDeadHumans();
}

void ARegion::DetermineRegionType(ERegionType type)
{
	// decide on which region type component to attach based on our region type enum
	switch (type) {
	case ERegionType::City:
		if (CityType != nullptr) {
			RegionTypeComponent = NewObject<URegionTypeComponent>(this, CityType, "Region Type Component");
			RegionTypeComponent->RegisterComponent();
		}
		break;
	case ERegionType::Government:
		if (GovernmentType != nullptr) {
			RegionTypeComponent = NewObject<URegionTypeComponent>(this, GovernmentType, "Region Type Component");
			RegionTypeComponent->RegisterComponent();
		}
		break;
	case ERegionType::Rural:
		if (RuralType != nullptr) {
			RegionTypeComponent = NewObject<URegionTypeComponent>(this, RuralType, "Region Type Component");
			RegionTypeComponent->RegisterComponent();
		}
		break;
	case ERegionType::Suburbs:
		if (SuburbsType != nullptr) {
			RegionTypeComponent = NewObject<URegionTypeComponent>(this, SuburbsType, "Region Type Component");
			RegionTypeComponent->RegisterComponent();
		}
		break;
	default:
		if (SuburbsType != nullptr) {
			RegionTypeComponent = NewObject<URegionTypeComponent>(this, SuburbsType, "Region Type Component");
			RegionTypeComponent->RegisterComponent();
		}
		break;
	}


	//Giving it a default
	// RegionTypeComponent->RegionType = ERegionType::Suburbs;
}

void ARegion::SetStencil(bool value)
{
	// to toggle depending on whether or not the region has been selected
	RegionMesh->SetRenderCustomDepth(value);
}

void ARegion::FlushDeadHumans()
{
	while (DeadHumans.Num() != 0) {
		Humans.Remove(DeadHumans.Pop());
	}
}
