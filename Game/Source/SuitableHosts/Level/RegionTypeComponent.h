// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"

#include "SHLevel.h"

#include "RegionTypeComponent.generated.h"

UENUM(BlueprintType)
enum class ERegionType : uint8 {
	Suburbs UMETA(DisplayName = "Suburbs"),
	Rural UMETA(DisplayName = "Rural"),
	Business UMETA(DisplayName = "City"),
	Government UMETA(DisplayName = "Government"),
};


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent, IsBlueprintBase="true") )
class SUITABLEHOSTS_API URegionTypeComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	URegionTypeComponent();

	UPROPERTY(EditAnywhere, Category = "Region Type Properties|Meshes")
		class UStaticMeshComponent* SummerMesh;
	UPROPERTY(EditAnywhere, Category = "Region Type Properties|Meshes")
		class UStaticMeshComponent* FallMesh;
	UPROPERTY(EditAnywhere, Category = "Region Type Properties|Meshes")
		class UStaticMeshComponent* WinterMesh;
	UPROPERTY(EditAnywhere, Category = "Region Type Properties")
		ERegionType RegionType;
	UPROPERTY(EditAnywhere, Category = "Region Type Properties", meta =(ClampMin = "1", ClampMax = "99"))
		int32 PopulationMinimum = 1;
	UPROPERTY(EditAnywhere, Category = "Region Type Properties", meta = (ClampMin = "100", ClampMax = "500"))
		int32 PopulationMaximum = 500;
	UPROPERTY(EditAnywhere, Category = "Region Type Properties", meta = (ClampMin = "1", ClampMax = "1000"))
		int32 AssessmentCost = 50;
	UPROPERTY(EditAnywhere, Category = "Region Type Properties", meta = (ClampMin = "1", ClampMax = "1000"))
		int32 ExaminationCost = 100;
	UPROPERTY(EditAnywhere, Category = "Region Type Properties", meta=( ClampMin = "-1.0", ClampMax = "1.0"))
		float AirQualityOffset = 0.0f;
	UPROPERTY(EditAnywhere, Category = "Region Type Properties", meta=( ClampMin = "-1.0", ClampMax = "1.0"))
		float WaterQualityOffset = 0.0f;
	UPROPERTY(EditAnywhere, Category = "Region Type Properties", meta = (ClampMin = "-1.0", ClampMax = "1.0"))
		float AirArgonOffset = 0.0f;
	UPROPERTY(EditAnywhere, Category = "Region Type Properties", meta = (ClampMin = "-3.0", ClampMax = "3.0"))
		float TemperatureOffset = 0.0f;


	UStaticMeshComponent* GetSeasonalMesh(ESeason season);

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
