// Fill out your copyright notice in the Description page of Project Settings.


#include "SHLevel.h"

#include "Region.h"
#include "../Base/ObjectPool.h"
#include "../Base/SHPlayerController.h"
#include "../Base/SHPlayerPawn.h"
#include "../Level/Human.h"
#include "../Species/Symbiote.h"

#include "../Base/SuitableHostsGameModeBase.h"
#include "../Base/SHGameStateBase.h"
#include "Engine/World.h" 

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

	// Create a pool of a million Symbiotes (yup).
	SymbiotePool = NewObject<UObjectPool>();
	for (int i = 0; i < 1000000; i++) {
		SymbiotePool->ReturnObjectToPool(NewObject<USymbiote>());
	}

	// This is the pool that all dead symbiotes will enter. To be flushed at the end of Step!
	SymbioteDeathPool = NewObject<UObjectPool>();

	Randomizer = FRandomStream(RandomSeed);

	// TODO: Flesh this out.
	// And come up with some decent randomization.
	// Thoughts: Pick a tile space somewhere in the center of the grid
	// Label it "core"
	// Distance from core determines level of urbanization
	// For randomness, round distance down or up arbitrarily
	// make sure certain tiles can only have specific neighbours
	// e.g. Farmland / Countryside cannot border Government or Business.
	for (unsigned int i = 0; i < LevelSizeX * LevelSizeY; i++) {
		ARegion* region = Cast<ARegion>(GetWorld()->SpawnActor(ARegion::StaticClass()));

		region->DetermineRegionType();
		region->SetOwner(this);
		region->OwningLevel = this;

		Regions.Add(region);
	}

	// Once all Regions are created, decide which region the Player will own.
	int PlayerControlledRegion = Randomizer.FRandRange(0, (LevelSizeX * LevelSizeY) - 1);

	ASHPlayerController* controller = Cast<ASHPlayerController>(GetWorld()->GetFirstPlayerController());

	Regions[PlayerControlledRegion]->ControllingSpecies = controller->Species;
	for (auto human : Regions[PlayerControlledRegion]->GetHumans()) {
		USymbiote* sym = Cast<USymbiote>(SymbiotePool->GetObjectFromPool());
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
}

void ASHLevel::FlushDeadSymbiotes()
{
	while (SymbioteDeathPool->Num() > 0) {
		SymbiotePool->ReturnObjectToPool(SymbioteDeathPool->GetObjectFromPool());
	}
}
