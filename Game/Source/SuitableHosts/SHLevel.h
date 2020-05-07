// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SHLevel.generated.h"

UENUM(BlueprintType)
enum class ESeason : uint8 {
	Summer UMETA(DisplayName = "Summer"),
	Fall UMETA(DisplayName = "Fall"),
	Winter UMETA(DisplayName = "Winter"),
};

UCLASS()
class SUITABLEHOSTS_API ASHLevel : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ASHLevel();

	class ASHGameStateBase* GameState;

	UPROPERTY(VisibleAnywhere, Category = "Level Properties")
		TArray<class ARegion*> Regions;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Level Properties")
		ESeason Season;
	
	UPROPERTY(VisibleAnywhere, Category = "Level Properties")
		unsigned int Day;
	
	UPROPERTY(VisibleAnywhere, Category = "Level Properties")
		float SolarRadiation;

	UPROPERTY(VisibleAnywhere, Category = "Level Properties")
		float BaseAirQuality;

	UPROPERTY(VisibleAnywhere, Category = "Level Properties")
		float BaseWaterQuality;

	UPROPERTY(EditAnywhere, Category = "Level Properties|Level Size")
		unsigned int LevelSizeX;
	UPROPERTY(EditAnywhere, Category = "Level Properties|Level Size")
		unsigned int LevelSizeY;

	UFUNCTION(BlueprintCallable, Category = "Level Functions")
		TArray<ARegion*> GetRegions() { return Regions; }

	UFUNCTION(BlueprintCallable, Category = "Level Functions")
		ESeason GetSeason();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	void Step();

};
