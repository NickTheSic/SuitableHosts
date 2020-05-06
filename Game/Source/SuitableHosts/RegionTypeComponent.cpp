// Fill out your copyright notice in the Description page of Project Settings.


#include "RegionTypeComponent.h"

// Sets default values for this component's properties
URegionTypeComponent::URegionTypeComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// TODO:
	// Each region should have a mesh for each season that the RegionType can cycle through.
}


// Called when the game starts
void URegionTypeComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void URegionTypeComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

