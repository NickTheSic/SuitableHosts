// Fill out your copyright notice in the Description page of Project Settings.


#include "SHLevel.h"

#include "Region.h"
#include "../Base/ObjectPool.h"
#include "../Base/SHPlayerController.h"
#include "../Base/SHPlayerPawn.h"
#include "../Level/Human.h"
#include "../Mutations/MutationComponent.h"
#include "../Mutations/MutationManagerComponent.h"
#include "../Species/Symbiote.h"
#include "../Species/SpeciesComponent.h"

#include "../Base/SuitableHostsGameModeBase.h"
#include "../Base/SHGameStateBase.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h" 
#include "Engine/Engine.h"

#include "../StaticVariables.h" 

// Sets default values
ASHLevel::ASHLevel()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	//TODO: Turn these on once we're done testing.
	//LevelSizeX = GetGameInstance<USHGameInstance>()->LevelSizeX;
	//LevelSizeY = GetGameInstance<USHGameInstance>()->LevelSizeY;
}

ESeason ASHLevel::GetSeason()
{
	return Season;
}

FString ASHLevel::GetSeasonAsString()
{
	switch (Season) {
	case ESeason::Summer:
		return "Summer";
	case ESeason::Fall:
		return "Fall";
		break;
	case ESeason::Winter:
		return "Winter";
		break;
	default:
		return "Summer";
	}
}

FString ASHLevel::GetTemperatureAsString()
{
	FString workingstring = FString::Printf(TEXT("%.1f"), Temperature);

	return workingstring + FString(L"°C");
}

void ASHLevel::GoToNextSeason()
{
	//TODO: for each season, be sure to update the region's mesh accordingly
	switch (Season) {
	case ESeason::Summer:
		Season = ESeason::Fall;
		break;
	case ESeason::Fall:
		Season = ESeason::Winter;
		break;
	case ESeason::Winter:
		Season = ESeason::Summer;
		break;
	default:
		Season = ESeason::Summer;
	}
}

// Called when the game starts or when spawned
void ASHLevel::BeginPlay()
{
	Super::BeginPlay();


	// Get our game state and store it in the level
	GameState = Cast<ASHGameStateBase>(GetWorld()->GetAuthGameMode()->GameState);

	// Tell the gamestate that this is the level currently running
	GameState->ActiveLevel = this;

	// This is the pool that all dead symbiotes will enter. To be flushed at the end of Step!
	SymbioteDeathPool = NewObject<UObjectPool>();

	// Create a very large pool of a Symbiotes.
	SymbiotePool = NewObject<UObjectPool>();
	for (int i = 0; i < 500000; i++) {
		USymbiote* s = NewObject<USymbiote>();
		s->SetSourcePool(SymbiotePool);
		s->SetDeathPool(SymbioteDeathPool);
		SymbiotePool->ReturnObjectToPool(s);
	}

	// Set the temperature
	SetDailyTemperature();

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

		// set the owning level right away
		region->OwningLevel = this;
		region->SetOwner(this);

		// determine the region randomly
		int rt_int = GameState->Randomizer.RandRange(0, 3);
		ERegionType rt_e = ERegionType::Suburbs;
		switch (rt_int) {
		case 0:
			rt_e = ERegionType::City;
			region->RegionName = "City";
			break;
		case 1:
			rt_e = ERegionType::Government;
			region->RegionName = "Government";
			break;
		case 2:
			rt_e = ERegionType::Rural;
			region->RegionName = "Rural";
			break;
		case 3:
			rt_e = ERegionType::Suburbs;
			region->RegionName = "Suburbs";
			break;
		default:
			rt_e = ERegionType::Suburbs;
			region->RegionName = "Suburbs";
			break;
		}
		region->RegionName.AppendInt(i);

		// uses the type to register a component
		region->DetermineRegionType(rt_e);

		UStaticMeshComponent* meshcomp = region->RegionTypeComponent->GetSeasonalMesh(Season);

		UStaticMesh* mesh = meshcomp->GetStaticMesh();

		region->RegionMesh->SetStaticMesh(mesh);

		//Sorting in this loop-Might as well
		for (unsigned int s = 0; s < i; s++)
		{
			if (region->GetRegionType() > Regions[s]->GetRegionType())
			{
				nIndex++;
			}
		}
		Regions.Insert(region, nIndex);
		//Reset it for the next value
		nIndex = 0;
	} // End FOR loop creating Regions

	// do some additional setup
	SetupRegions();

	// Once all Regions are created, decide which region the Player will own.
	int PlayerControlledRegion = GameState->Randomizer.RandRange(0, (LevelSizeX * LevelSizeY) - 1);

	// Get our speices from the controller
	ASHPlayerController* controller = Cast<ASHPlayerController>(GetWorld()->GetFirstPlayerController());
	ASHPlayerPawn* pawn = controller->GetPawn<ASHPlayerPawn>();
	USpeciesComponent* species = pawn->Species;

	//TODO: Make this relationship less janky.
	// Set the species controlling the given region
	Regions[PlayerControlledRegion]->ControllingSpecies = species;
	species->ActiveRegions.Add(Regions[PlayerControlledRegion]);
	species->SpeciesName = "Player Species";

	// For each human in that region, we add a symbiote just to get the ball rolling.
	for (auto human : Regions[PlayerControlledRegion]->GetHumans()) {
		USymbiote* sym = Cast<USymbiote>(SymbiotePool->GetObjectFromPool());
		if (sym != nullptr) {
			sym->Init(species, human, species->GetSymbioteLifespan(), species->GetBirthRate(), species->GetHealth());
			human->AddSymbiote(sym);
		}
	}

	//
	// Once the player's region has been populated, populate a few more regions for AI species.
	//

	// First, make sure we don't have too many opponents
	if (Regions.Num() < GameState->OpponentCount + 1) {
		GameState->OpponentCount = Regions.Num() - 1;
	}

	// Loop through to create all our opponent pawns and give them regions
	for (int i = 0; i < GameState->OpponentCount; i++) {
		// Create a pawn and add it to the list of opponents
		ASHPlayerPawn* enemypawn = GetWorld()->SpawnActor<ASHPlayerPawn>(ASHPlayerPawn::StaticClass());
		enemypawn->Species->SpeciesName = "Opponent Species";
		enemypawn->Species->SpeciesName.AppendInt(i);
		enemypawn->Species->BirthRate = 3.0f; // TODO: change this later. This just keeps the species from overflowing since there's no real ai

		// enable random mutations for the ai
		
		for (int j = 0; j < enemypawn->MutationManagerComponent->Mutations.Num(); j++) {
			UMutationComponent* mutation = enemypawn->MutationManagerComponent->Mutations[j];
			//TODO: remove these for actual play. Again, this is just for testing.
			if (mutation->MutationName != "Longevity I" && mutation->MutationName != "Growth Rate I") {
				float rand_mutation_chance = GameState->Randomizer.FRandRange(0.0f, 1.0f);
				if (rand_mutation_chance > 0.5) {
					mutation->FinishEnable();
					// Set the weight of this compatibility in Absorption Compatibility tests
					mutation->CompatibilityWeight = GameState->Randomizer.FRandRange(0.8f, 1.2f);
				}
			}
		}

		OpponentPawns.Add(enemypawn);

		// give the pawn a starting region
		do {
			// pick a region at random
			int AIControlledRegion = GameState->Randomizer.RandRange(0, (LevelSizeX * LevelSizeY) - 1);

			// if that region is uncontrolled, use it and leave the loop
			if (Regions[AIControlledRegion]->ControllingSpecies == nullptr) {
				Regions[AIControlledRegion]->ControllingSpecies = enemypawn->Species;
				enemypawn->Species->ActiveRegions.Add(Regions[AIControlledRegion]);

				//TODO: Hey look, it's code copy pasting! This should be functionalized.
				// For each human in that region, we add a symbiote just to get the ball rolling.
				for (auto human : Regions[AIControlledRegion]->GetHumans()) {
					USymbiote* sym = Cast<USymbiote>(SymbiotePool->GetObjectFromPool());
					if (sym != nullptr) {
						sym->Init(species, human, species->GetSymbioteLifespan(), species->GetBirthRate(), species->GetHealth());
						human->AddSymbiote(sym);
					}
				}
				break;
			}
		} while (true);
	}
} // End BeginPlay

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
			// GEngine->AddOnScreenDebugMessage(-1, change, FColor::Black, "GameTick count: " + FString::FromInt(GameState->GameTick));

			// Step through (hopefully) all of our logic
			Step(change);

			FlushDeadSymbiotes();

			//
			// Calculate the passage of days/seasons in our simulation
			//

			TimeOfDay++;

			if (TimeOfDay >= DayLength) {
				IncrementDay();
			}

		} // end while loop for tick overflow

	}
}

void ASHLevel::Step(float StepTime)
{
	//TODO: Set up a command queue to process commands? This might not be necessary. Depends on how smooth certain operations are.

	for (auto region : Regions) {
		region->Step(StepTime);
	}

	ASHPlayerPawn* p = GetWorld()->GetFirstPlayerController()->GetPawn<ASHPlayerPawn>();
	p->Step(StepTime);

	for (auto pawn : OpponentPawns) {
		pawn->Step(StepTime);
	}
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

void ASHLevel::IncrementDay()
{
	TimeOfDay -= DayLength;
	Day++;
	DayOfMonth++;

	if (DayOfMonth >= MonthLength) {
		DayOfMonth = 0;
		GoToNextSeason();
	}

	// Set the weather each day
	SetDailyTemperature();

}

void ASHLevel::SetDailyTemperature()
{
	switch (Season) {
	case ESeason::Summer:
		Temperature = Cast<ASHGameStateBase>(GetWorld()->GetAuthGameMode()->GameState)->Randomizer.FRandRange(16.0f, 25.0f);
		break;
	case ESeason::Fall:
		Temperature = Cast<ASHGameStateBase>(GetWorld()->GetAuthGameMode()->GameState)->Randomizer.FRandRange(5.0f, 18.0f);
		break;
	case ESeason::Winter:
		Temperature = Cast<ASHGameStateBase>(GetWorld()->GetAuthGameMode()->GameState)->Randomizer.FRandRange(-10.0f, 5.0f);
		break;
	default:
		Temperature = Cast<ASHGameStateBase>(GetWorld()->GetAuthGameMode()->GameState)->Randomizer.FRandRange(16.0f, 25.0f);
	}
}

void ASHLevel::SetupRegions()
{
	if (Regions.Num() == 0) return;

	int CoreY = GameState->Randomizer.RandRange(0, LevelSizeY);
	int CoreX = GameState->Randomizer.RandRange(0, LevelSizeX);

	for (unsigned int xp = 0; xp < LevelSizeX; xp++)
	{
		for (unsigned int yp = 0; yp < LevelSizeY; yp++)
		{
			//Place at the x and y pos, then add the core. 
			int nXMod = LevelSizeX * RegionPlacedSize;
			int nYMod = LevelSizeY * RegionPlacedSize;
			int nyPos = (yp * RegionPlacedSize) + (CoreY * RegionPlacedSize);
			int nxPos = (xp * RegionPlacedSize) + (CoreX * RegionPlacedSize);

			//TODO REmove this, it's purpose is seeing where the Core is
			int ZPos = (xp == CoreX && yp == CoreY) ? 1000 : 0;

			FVector newLocation(nxPos%nXMod, nyPos%nYMod, ZPos);

			if (Regions[yp*LevelSizeX + xp] == nullptr)
				continue;

			Regions[yp*LevelSizeX + xp]->SetActorLocation(newLocation);
		}
	}
}
