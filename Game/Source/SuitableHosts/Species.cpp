// Fill out your copyright notice in the Description page of Project Settings.


#include "Species.h"

// Sets default values
ASpecies::ASpecies()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ASpecies::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ASpecies::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

