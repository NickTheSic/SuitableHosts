// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SHLevel.generated.h"

class ASHPlayerPawn;
class ASHGameStateBase;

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

	ASHGameStateBase* GameState;

		UPROPERTY(VisibleAnywhere, Category = "Level Properties")
		TArray<class ARegion*> Regions;
	UPROPERTY(VisibleAnywhere, Category = "Level Properties")
		class UObjectPool* SymbiotePool;
	UPROPERTY(VisibleAnywhere, Category = "Level Properties")
		UObjectPool* SymbioteDeathPool;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Level Properties")
		int32 Day;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Level Properties|Environmental")
		ESeason Season = ESeason::Summer;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Level Properties|Environmental")
		float Temperature;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Level Properties|Environmental")
		float SolarRadiation;
	UPROPERTY(VisibleAnywhere, Category = "Level Properties|Environmental")
		float BaseAirQuality;
	UPROPERTY(VisibleAnywhere, Category = "Level Properties|Environmental")
		float BaseWaterQuality;
	UPROPERTY(EditAnywhere, Category = "Level Properties|Level Size")
		unsigned int LevelSizeX;
	UPROPERTY(EditAnywhere, Category = "Level Properties|Level Size")
		unsigned int LevelSizeY;
	UPROPERTY(EditAnywhere, Category = "Level Properties")
		float RegionPlacedSize = 9000.0f;
	UPROPERTY(VisibleAnywhere, Category = "Level Properties")
		TArray<ASHPlayerPawn*> OpponentPawns;

	UFUNCTION(BlueprintCallable, Category = "Level Functions")
		TArray<ARegion*> GetRegions() { return Regions; }
	UFUNCTION(BlueprintCallable, Category = "Level Functions")
		ESeason GetSeason();

	void GoToNextSeason();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	void SetupRegions();

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	void Step(float StepTime);

private:
	void FlushDeadSymbiotes();

	float DayLength = 60.0f; // A day is 60 seconds of real time in length
	int MonthLength = 30; // A month is 30 game days long.

};
