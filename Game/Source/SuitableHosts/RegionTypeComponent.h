// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"

#include "SHLevel.h"

#include "RegionTypeComponent.generated.h"

UENUM()
enum class ERegionType {
	Suburbs, Farmland, Rural, Business
};


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class SUITABLEHOSTS_API URegionTypeComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	URegionTypeComponent();

	TArray<class UStaticMeshComponent*> SeasonalMeshes;
	FString TypeName;
	ERegionType RegionType;

	UStaticMeshComponent* GetSeasonalMesh(ESeason season);

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
