// Fill out your copyright notice in the Description page of Project Settings.


#include "SHLevel.h"

#include "Region.h"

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

	// TODO: Flesh this out.
	// And come up with some decent randomization.
	// Thoughts: Pick a tile space somewhere in the center of the grid
	// Label it "core"
	// Distance from core determines level of urbanization
	// For randomness, round distance down or up arbitrarily
	// make sure certain tiles can only have specific neighbours
	//e.g. Farmland / Countryside cannot border Government or Business.
	for (unsigned int i = 0; i < LevelSizeX * LevelSizeY; i++) {
		ARegion* region = Cast<ARegion>(GetWorld()->SpawnActor(ARegion::StaticClass()));

		region->DetermineRegionType();
		region->SetOwner(this);

		Regions.Add(region);
	}

}

// Called every frame
void ASHLevel::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	Step();
}

void ASHLevel::Step()
{
}