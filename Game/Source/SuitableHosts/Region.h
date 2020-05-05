// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Region.generated.h"

UENUM()
enum class EWaterImpurities {
	Calcium, Iron, Magnesium, Chloride, Sulfur, Silver
};

UCLASS()
class SUITABLEHOSTS_API ARegion : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ARegion();

	// this should only be a few degrees
	float LocalTemperatureOffset;

	// one of the major region types
	class RegionTypeComponent* RegionTypeComponent;

	// the mesh associated with this region; should be determined at construction
	// and based on the RegionType and season.
	class UStaticMesh* RegionMesh;

	// 0 to 1
	float AirQuality;

	// 0 to 1
	float WaterQuality;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
