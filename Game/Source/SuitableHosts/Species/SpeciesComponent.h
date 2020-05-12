// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SpeciesComponent.generated.h"

class UMutationManagerComponent;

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

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Species Components")
		TSubclassOf<UMutationManagerComponent> MutationManagerComponentClass;

	UPROPERTY(VisibleAnywhere, Category = "Species Components")
		UMutationManagerComponent* MutationManagerComponent;

	UPROPERTY(EditAnywhere, Category = "Species Properites")
		float Health = 1.0f;
	UPROPERTY(EditAnywhere, Category = "Species Properites")
		float SymbioteLifespan = 4.0f;
	UPROPERTY(EditAnywhere, Category = "Species Properites")
		float BirthRate = 1.5f; // Dumb oversight on my part, but worth noting: this has to be at least half the Lifespan to get 2 offspring for every 1 parent.
	UPROPERTY(EditAnywhere, Category = "Species Properites")
		float RadiationUpperLimit;
	UPROPERTY(EditAnywhere, Category = "Species Properites")
		float RadiationLowerLimit;
	UPROPERTY(EditAnywhere, Category = "Species Properites")
		float RadiationSensitivity;
	UPROPERTY(EditAnywhere, Category = "Species Properites")
		float AirQualityUpperLimit;
	UPROPERTY(EditAnywhere, Category = "Species Properites")
		float AirQualityLowerLimit;
	UPROPERTY(EditAnywhere, Category = "Species Properites")
		float AirQualitySensitivity;
	UPROPERTY(EditAnywhere, Category = "Species Properites")
		float AirPressureUpperLimit;
	UPROPERTY(EditAnywhere, Category = "Species Properites")
		float AirPressureLowerLimit;
	UPROPERTY(EditAnywhere, Category = "Species Properites")
		float AirPressureSensitivity;
	UPROPERTY(EditAnywhere, Category = "Species Properites")
		float ArgonLowerLimit;
	UPROPERTY(EditAnywhere, Category = "Species Properites")
		float ArgonUpperLimit;
	UPROPERTY(EditAnywhere, Category = "Species Properites")
		float ArgonSensitivity;
	//TODO: Uproperty?
	//TMap<EWaterImpurities, float> WaterImpuritySensitivity;
	UPROPERTY(EditAnywhere, Category = "Species Properites")
		float Aggression;
	UPROPERTY(EditAnywhere, Category = "Species Properites")
		float Detectability;
	UPROPERTY(EditAnywhere, Category = "Species Properites")
		float Toxicity = 0.05f; // the amount of damage we do to a human if we do something wrong, like overspawn

	bool bIsDormant = false;

	UFUNCTION(BlueprintCallable, Category = "Species Functions")
		UMutationManagerComponent* GetMutationManagerComponent() { return MutationManagerComponent; }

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

	UFUNCTION(BlueprintCallable, Category = "Species Functions")
		float GetToxicity() { return Toxicity; }
	UFUNCTION(BlueprintCallable, Category = "Symbiote Functions")
		bool GetIsDormant() { return bIsDormant; }


	UFUNCTION(BlueprintCallable, Category = "Symbiote Functions")
		void SetIsDormant(bool state) { bIsDormant = state; }
	UFUNCTION(BlueprintCallable, Category = "Species Functions")
		void SetSymbioteLifespan(float value);

	void AddSymbioteToPopulation(USymbiote* symbiote) { SymbiotePopulation.Add(symbiote); }
	void RemoveSymbioteFromPopulation(USymbiote* symbiote) { SymbiotePopulation.Remove(symbiote); }

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
