// Fill out your copyright notice in the Description page of Project Settings.


#include "Region.h"

#include "RegionTypeComponent.h"
#include "Human.h"

#include "Components/StaticMeshComponent.h"

// Sets default values
ARegion::ARegion()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// TODO: Pick the correct region based on some passed in parameters, like its ERegionType.
	// I think I need ConstructorHelpers to make sure I can find the existing region as a blueprint
	// Holy fuck how do I pass parameters to a constructor in unreal holy fuck lol

	RegionTypeComponent = CreateDefaultSubobject<URegionTypeComponent>("Region Type");
	RegionTypeComponent->PopulationMinimum = 10;
	RegionTypeComponent->PopulationMaximum = 1000;

	RegionMesh = CreateDefaultSubobject<UStaticMesh>("Mesh");

}

// Called when the game starts or when spawned
void ARegion::BeginPlay()
{
	Super::BeginPlay();
	int HumanPopulation = FMath::RandRange(RegionTypeComponent->PopulationMinimum, RegionTypeComponent->PopulationMaximum);

	for (int i = 0; i < HumanPopulation; i++) {
		//UHuman* human = NewObject<UHuman>();
		UHuman* human = Cast<UHuman>(GetWorld()->SpawnActor(UHuman::StaticClass()));
		Humans.Add(human);
	}
	
}

// Called every frame
void ARegion::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ARegion::Step()
{
	for (auto human : Humans) {
		human->Step();
	}
}

void ARegion::DetermineRegionType()
{
}