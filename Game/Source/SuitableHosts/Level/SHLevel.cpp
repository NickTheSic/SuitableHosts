// Fill out your copyright notice in the Description page of Project Settings.


#include "SHLevel.h"

#include "Region.h"
#include "../Base/ObjectPool.h"
#include "../Base/SHPlayerController.h"
#include "../Base/SHPlayerPawn.h"
#include "../Level/Human.h"
#include "../Species/Symbiote.h"
#include "../Species/SpeciesComponent.h"

#include "../Base/SuitableHostsGameModeBase.h"
#include "../Base/SHGameStateBase.h"
#include "Engine/World.h" 
#include "Engine/Engine.h"

#include "../StaticVariables.h" 

// Sets default values
ASHLevel::ASHLevel()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

ESeason ASHLevel::GetSeason()
{
	return Season;
}

// Called when the game starts or when spawned
void ASHLevel::BeginPlay()
{
	Super::BeginPlay();

	GameState = Cast<ASHGameStateBase>(GetWorld()->GetAuthGameMode()->GameState);

	// This is the pool that all dead symbiotes will enter. To be flushed at the end of Step!
	SymbioteDeathPool = NewObject<UObjectPool>();

	// Create a pool of a million Symbiotes (yup).
	SymbiotePool = NewObject<UObjectPool>();
	for (int i = 0; i < 500000; i++) {
		USymbiote* s = NewObject<USymbiote>();
		s->SetSourcePool(SymbiotePool);
		s->SetDeathPool(SymbioteDeathPool);
		SymbiotePool->ReturnObjectToPool(s);
	}

	Randomizer = FRandomStream(RandomSeed);

	// TODO: Flesh this out.
	// And come up with some decent randomization.
	// Thoughts: Pick a tile space somewhere in the center of the grid
	// Label it "core"
	// Distance from core determines level of urbanization
	// For randomness, round distance down or up arbitrarily
	// make sure certain tiles can only have specific neighbours
	// e.g. Farmland / Countryside cannot border Government or Business.

	int nIndex = 0;
	for (unsigned int i = 0; i < LevelSizeX * LevelSizeY; i++) {
		ARegion* region = Cast<ARegion>(GetWorld()->SpawnActor(ARegion::StaticClass()));

		if (region == nullptr) continue;

		region->DetermineRegionType();
		region->SetOwner(this);
		region->OwningLevel = this;

		//Sorting in this loop-Might as well
		for (unsigned int s = 0; s < i; s++)
		{
			if (region->GetRegionType() > Regions[s]->GetRegionType())
			{
				nIndex++;
			}
		}
		//Regions.Add(region);
		Regions.Insert(region, nIndex);
		//Reset it for the next value
		nIndex = 0;
	}
	SetupRegions();

	// Once all Regions are created, decide which region the Player will own.
	int PlayerControlledRegion = GameState->GetRandomizer().RandRange(0, (LevelSizeX * LevelSizeY) - 1);

	// Get our speices from the controller
	ASHPlayerController* controller = Cast<ASHPlayerController>(GetWorld()->GetFirstPlayerController());
	ASHPlayerPawn* pawn = controller->GetPawn<ASHPlayerPawn>();
	USpeciesComponent* species = pawn->Species;

	// Set the species controlling the given region
	Regions[PlayerControlledRegion]->ControllingSpecies = species;

	// For each human in that region, we add a symbiote just to get the ball rolling.
	for (auto human : Regions[PlayerControlledRegion]->GetHumans()) {
		USymbiote* sym = Cast<USymbiote>(SymbiotePool->GetObjectFromPool());
		sym->Init(species, human, species->GetSymbioteLifespan(), species->GetBirthRate(), species->GetHealth());
		human->AddSymbiote(sym);
	}

	// Once the player's region has been populated, populate a few more regions for AI species.

}

// Called every frame
void ASHLevel::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (GameState->PlayState == EPlayState::Playing) {

		// Accumulate game time.
		GameState->GameTime += DeltaTime;

		// Add delta to the delta remaining from our previous tick.
		GameState->TickOverflow += DeltaTime;

		float change = GameState->BaseStepLength / GameState->GameSpeed;


		// While TickOverflow is greater than our step length / game speed
		while (GameState->TickOverflow >= change) {
			// Increment Game ticks
			GameState->GameTick++;
			// remove step length / game speed from our tick overflow
			GameState->TickOverflow -= change;
			// Step through (hopefully) all of our logic
			GEngine->AddOnScreenDebugMessage(-1, change, FColor::Black, "GameTick count: " + FString::FromInt(GameState->GameTick));
			Step(change);

			FlushDeadSymbiotes();
		}

	}
}

void ASHLevel::Step(float StepTime)
{
	for (auto region : Regions) {
		region->Step(StepTime);
	}

	ASHPlayerPawn* p = GetWorld()->GetFirstPlayerController()->GetPawn<ASHPlayerPawn>();
	p->Step(StepTime);
}

void ASHLevel::FlushDeadSymbiotes()
{
	while (SymbioteDeathPool->Num() > 0) {
		// Pull a symbiote from the pool.	
		USymbiote* s = Cast<USymbiote>(SymbioteDeathPool->GetObjectFromPool());

		// Get the player controller
		ASHPlayerController* controller = Cast<ASHPlayerController>(GetWorld()->GetFirstPlayerController());
		USpeciesComponent* species = controller->GetPlayerSpecies();

		// Remove the given symbiote from the population
		species->RemoveSymbioteFromPopulation(s);

		// put the dead symbiote back into the pool of extra symbiotes.
		SymbiotePool->ReturnObjectToPool(s);
	}
}

void ASHLevel::SetupRegions()
{
	if (Regions.Num() == 0) return;

	bool* isTaken = new bool[LevelSizeX*LevelSizeY]{};

	int numPlaced = 0;

	int CoreY = GameState->GetRandomizer().RandRange(0, LevelSizeY);
	int CoreX = GameState->GetRandomizer().RandRange(0, LevelSizeX);

	for (int reg = 0; reg < Regions.Num(); reg++)
	{
		FVector newLocation(CoreX, CoreY, 0); //Start at the Core Location



		if (Regions[reg] == nullptr) continue;

		Regions[reg]->SetActorLocation(newLocation);
		numPlaced++;
	}

	delete[] isTaken;
}
