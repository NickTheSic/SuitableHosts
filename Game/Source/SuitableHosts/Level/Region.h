// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "RegionTypeComponent.h"

#include "Region.generated.h"

class USymbiote;

UENUM(BlueprintType)
enum class EWaterImpurities : uint8 {
	Calcium UMETA(DisplayName = "Calcium"),
	Iron UMETA(DisplayName = "Iron"),
	Magnesium UMETA(DisplayName = "Magnesium"),
	Chloride UMETA(DisplayName = "Chloride"),
	Sulfur UMETA(DisplayName = "Sulfur"),
	Silver UMETA(DisplayName = "Silver"),
};

UCLASS()
class SUITABLEHOSTS_API ARegion : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ARegion();


	UPROPERTY(VisibleAnywhere, Category = "Region Properties")
		FString RegionName;

	// this should only be a few degrees
	UPROPERTY(VisibleAnywhere, Category = "Region Properties|Environmental")
		float LocalTemperatureOffset;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Region Properties")
		float AssessmentPercentage = 0.0f; // normalized

	// one of the major region types
	UPROPERTY(VisibleAnywhere, Category = "Region Properties")
		class URegionTypeComponent* RegionTypeComponent;

	// the mesh associated with this region; should be determined at startup
	// and based on the RegionType and season.
	UPROPERTY(VisibleAnywhere, Category = "Region Properties")
		class UStaticMeshComponent* RegionMesh;

	UPROPERTY(VisibleAnywhere, Category = "Region Properties")
		TArray<class UHuman*> Humans;

	UPROPERTY(VisibleAnywhere, Category = "Region Properties|Environmental")
		uint8 WaterImpurities;

	UPROPERTY(VisibleAnywhere, Category = "Region Properties", meta = (Tooltip = "An Assessed region has had its humans examined by a player."))
		bool bHasBeenAssessed;

	UPROPERTY(VisibleAnywhere, Category = "Region Properties", meta = (Tooltip = "An Eaxmined region has been searched for other aliens."))
		bool bHasBeenExamined;

	class ASHLevel* OwningLevel;

	UPROPERTY(VisibleAnywhere, Category = "Region Properties")
		class USpeciesComponent* ControllingSpecies;


	UFUNCTION(BlueprintCallable, Category = "Region Functions")
		URegionTypeComponent* GetRegionTypeComponent() { return RegionTypeComponent; }
	UFUNCTION(BlueprintCallable, Category = "Region Functions")
		TArray<UHuman*> GetHumans() { return Humans; }
	UFUNCTION(BlueprintCallable, Category = "Region Functions")
		int GetTotalSymbioteCount();
	UFUNCTION(BlueprintCallable, Category = "Region Functions")
		int GetDisposableSymbioteCount();
	UFUNCTION(BlueprintCallable, Category = "Region Functins")
		float GetAssessmentPercentage() { return AssessmentPercentage; }

	TArray<USymbiote*> GetAvailableSymbiotes(int count = 0);
	TArray<USymbiote*> GetAllSymbiotes();

	int32 GetHumanNum() { return Humans.Num(); }
	UHuman* GetHumanAtIndex(int32 index) { if (index > 0 && index < Humans.Num()) return Humans[index]; return Humans[0]; }

	uint8 GetRegionType();

	void AddDeadHuman(UHuman* dead_human) { DeadHumans.Add(dead_human); }

	void Assess(USpeciesComponent* assessing_species);

	void Examine(USpeciesComponent* examining_species);

	void Infest(TArray<USymbiote*> InfestingSymbiotes);

	void Absorb(USpeciesComponent* absorbing_species);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	

	void Step(float StepTime);

	void DetermineRegionType(ERegionType type);

	void SetStencil(bool value);

private:
	void FlushDeadHumans();
	TArray<UHuman*> DeadHumans;
	TArray<TSubclassOf<URegionTypeComponent>> RegionTypes;
	TSubclassOf<URegionTypeComponent> CityType;
	TSubclassOf<URegionTypeComponent> GovernmentType;
	TSubclassOf<URegionTypeComponent> RuralType;
	TSubclassOf<URegionTypeComponent> SuburbsType;

};
