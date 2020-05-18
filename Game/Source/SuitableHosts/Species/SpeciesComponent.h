// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SpeciesComponent.generated.h"

USTRUCT(BlueprintType)
struct SUITABLEHOSTS_API FExaminationData {
	GENERATED_BODY()

		FExaminationData() { SpeciesReference = nullptr; };

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Examination Data")
		USpeciesComponent* SpeciesReference;

	// Simple collection of bools.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Examination Data")
		bool bIdentified;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Examination Data")
		bool bCanObserveChanges; // Whether or not we can 'watch' the species live.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Examination Data")
		bool bHealthExamined;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Examination Data")
		bool bGrowthRateExamined;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Examination Data")
		bool bLifespanExamined;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Examination Data")
		bool bCompatibilityMinimumExamined;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Examination Data")
		bool bAggressionExamined;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Examination Data")
		bool bToxicityExamined;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Examination Data")
		bool bDormancyExamined;

	// More complicated data points
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Examination Data") //TODO: Convert this to a TMap with the String as the Key and the weight as the Value!
		TArray<FString> KnownMutations;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Examination Data")
		TArray<class ARegion*> KnownRegionsControlled;

}; // end FExaminationData

USTRUCT(BlueprintType)
struct SUITABLEHOSTS_API FEnvironmentAffect {
	GENERATED_BODY()

	FEnvironmentAffect() {};

	FEnvironmentAffect(FString name, FString desc) {
		Name = name;
		Description = desc;
	};

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Environment Affect Properties")
		FString Name;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Environment Affect Properties")
		FString Description;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Environment Affect Properties")
		float UpperLimit = 0.0f;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Environment Affect Properties")
		float LowerLimit = 1.0f;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Environment Affect Properties")
		float Sensitivity = 0.5f;
}; //  end FEnvironmentAffect


///
/// Class definition
///

UCLASS( Blueprintable, ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class SUITABLEHOSTS_API USpeciesComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	USpeciesComponent();

	void Step(float StepTime);

	FString SpeciesName;
	TArray<class USymbiote*> SymbiotePopulation;

	// Regions you are currently performing some action on (Assess, Detect, Infest, Absorb).
	TArray<class ARegion*> ActiveRegions;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Species Properties")
		TArray<FEnvironmentAffect> EnvironmentAffects;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Species Properties|Known Opponent Data", meta = (Tooltop = "This contains all the information this species knows about other species."))
		TArray<FExaminationData> ExaminationData;

	UPROPERTY(EditAnywhere, Category = "Species Properites")
		float Health = 1.0f;
	UPROPERTY(EditAnywhere, Category = "Species Properites")
		float SymbioteLifespan = 20.0f;
	UPROPERTY(EditAnywhere, Category = "Species Properites")
		float BirthRate = 15.f; // Dumb oversight on my part, but worth noting: this has to be at least half the Lifespan to get 2 offspring for every 1 parent.
	UPROPERTY(EditAnywhere, Category = "Species Properties", meta = (ClampMin = "0.0", ClampMax = "1.0", Tooltip = "This is the minimum required for an Absorption to be successful."))
		float CompatibilityMinimum = 0.8f;

	//TODO: Uproperty?
	//TMap<EWaterImpurities, float> WaterImpuritySensitivity;
	UPROPERTY(EditAnywhere, Category = "Species Properites")
		float Aggression;
	UPROPERTY(EditAnywhere, Category = "Species Properites")
		float Detectability;
	UPROPERTY(EditAnywhere, Category = "Species Properites")
		float Toxicity = 0.05f; // the amount of damage we do to a human if we do something wrong, like overspawn

	bool bIsDormant = false;

	// This is such a hack method, but I'm running out of time.
	UFUNCTION(BlueprintCallable, Category = "Species Functions")
		FString GetSpeciesStatsAsString();

	UFUNCTION(BlueprintCallable, Category = "Species Functions")
		FString GetSpeciesName() { return SpeciesName; }
	UFUNCTION(BlueprintCallable, Category = "Species Functions")
		float GetHealth() { return Health; }
	UFUNCTION(BlueprintCallable, Category = "Species Functions")
		int GetSymbiotePopulationCount() { return SymbiotePopulation.Num(); }
	UFUNCTION(BlueprintCallable, Category = "Species Functions")
		float GetEfficiency();
	UFUNCTION(BlueprintCallable, Category = "Species Functions")
		float GetSymbioteLifespan() { return SymbioteLifespan; }
	UFUNCTION(BlueprintCallable, Category = "Species Functions")
		float GetBirthRate() { return BirthRate; }
	
	FEnvironmentAffect* GetEnvironmentAffectByName(FString name);

	UFUNCTION(BlueprintCallable, Category = "Species Functions")
		float GetToxicity() { return Toxicity; }
	UFUNCTION(BlueprintCallable, Category = "Symbiote Functions")
		bool GetIsDormant() { return bIsDormant; }


	UFUNCTION(BlueprintCallable, Category = "Symbiote Functions")
		void SetIsDormant(bool state) { bIsDormant = state; }
	UFUNCTION(BlueprintCallable, Category = "Species Functions")
		void SetSymbioteLifespan(float value);
	UFUNCTION(BlueprintCallable, Category = "Species Functions")
		void SetBirthRate(float value);

	// Examine might be more appropriately named BeExamined; the Species performing this method is actually the subject of examination.
	// Which is weird, I guess, but not entirely outlandish.
	FExaminationData Examine(USpeciesComponent* examining_species, FExaminationData old_data);

	void AddSymbioteToPopulation(USymbiote* symbiote) { SymbiotePopulation.Add(symbiote); }
	void RemoveSymbioteFromPopulation(USymbiote* symbiote) { SymbiotePopulation.Remove(symbiote); }

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
};
