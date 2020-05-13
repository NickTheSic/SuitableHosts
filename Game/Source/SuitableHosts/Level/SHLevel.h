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

	UPROPERTY(VisibleAnywhere, Category = "Level Properties")
		class UObjectPool* SymbiotePool;

	UPROPERTY(VisibleAnywhere, Category = "Level Properties")
		UObjectPool* SymbioteDeathPool;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Level Properties|Environmental")
		ESeason Season;
	
	UPROPERTY(VisibleAnywhere, Category = "Level Properties")
		unsigned int Day;
	
	//TODO: Time of Day?


	UPROPERTY(VisibleAnywhere, Category = "Level Properties|Environmental")
		unsigned int Temperature;
	
	UPROPERTY(VisibleAnywhere, Category = "Level Properties|Environmental")
		float SolarRadiation;

	UPROPERTY(VisibleAnywhere, Category = "Level Properties|Environmental")
		float BaseAirQuality;

	UPROPERTY(VisibleAnywhere, Category = "Level Properties|Environmental")
		float BaseWaterQuality;

	UPROPERTY(EditAnywhere, Category = "Level Properties|Level Size")
		unsigned int LevelSizeX;
	UPROPERTY(EditAnywhere, Category = "Level Properties|Level Size")
		unsigned int LevelSizeY;

	UPROPERTY(VisibleAnywhere, Category = "Level Properties")
		int32 RandomSeed = 0;

	UFUNCTION(BlueprintCallable, Category = "Level Functions")
		TArray<ARegion*> GetRegions() { return Regions; }
	UFUNCTION(BlueprintCallable, Category = "Level Functions")
		ESeason GetSeason();
	UFUNCTION(BlueprintCallable, Category = "Level Functions")
		int GetRandomSeed() { return RandomSeed; }
	UFUNCTION(BlueprintCallable, Category = "Level Functions")
		void SetRandomSeed(int32 value) { RandomSeed = value; }

	FRandomStream* GetRandomizer() { return &Randomizer; } // I wanted this to be const, but maybe that's not a good idea?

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

	//TODO: Pointer? So I can pass this around.
	FRandomStream Randomizer;

};
