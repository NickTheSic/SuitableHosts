// Fill out your copyright notice in the Description page of Project Settings.


#include "RegionTypeComponent.h"

#include "Region.h"
#include "SHLevel.h"


#include "Components/StaticMeshComponent.h"

// Sets default values for this component's properties
URegionTypeComponent::URegionTypeComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// Each region should have a mesh for each season that the RegionType can cycle through.
	SummerMesh = CreateDefaultSubobject<UStaticMeshComponent>("Summer Mesh");
	FallMesh = CreateDefaultSubobject<UStaticMeshComponent>("Fall Mesh");
	WinterMesh = CreateDefaultSubobject<UStaticMeshComponent>("Winter Mesh");
}

//TODO: Strip the season from this. Code internally figures out what season we're in!
UStaticMeshComponent* URegionTypeComponent::GetSeasonalMesh(ESeason season)
{
	// Figure out what season it is and return the appropriate mesh.
	ARegion* region = Cast<ARegion>(GetOwner());
	if (region != nullptr) {
		ASHLevel* level = Cast<ASHLevel>(region->OwningLevel);
		if (level != nullptr) {
			ESeason season = level->GetSeason();

			switch (season) {
			case ESeason::Winter:
				if (WinterMesh != nullptr) {
					return WinterMesh;
				}
			case ESeason::Summer:
				if (SummerMesh != nullptr) {
					return SummerMesh;
				}
			case ESeason::Fall:
				if (FallMesh != nullptr) {
					return FallMesh;
				}
			default:
				// If no other mesh is assigned, double-check the summermesh, which should be defaulted
				if (SummerMesh != nullptr) {
					return SummerMesh;
				}
				else {
					// and if all else fails, return a null pointer
					return nullptr;
				}
			}
		}
	}

	// If we get here somehow, just for safety...
	return nullptr;
}

// Called when the game starts
void URegionTypeComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}