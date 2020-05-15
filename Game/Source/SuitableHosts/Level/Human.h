// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "Human.generated.h"

/**
 * 
 */

class USpeciesComponent;
class ASHGameStateBase;

UENUM(BlueprintType)
enum class EJob : uint8 {
    Agent UMETA(DisplayName="Government Agent"),
    Doctor UMETA(DisplayName = "Doctor"),
    Broadcaster UMETA(DisplayName = "Broadcaster"),
    Misc UMETA(DisplayName = "Any Old Job")
};

USTRUCT(BlueprintType)
struct FHumanAssessmentData {
    GENERATED_BODY()
        FHumanAssessmentData() {};

    UPROPERTY(VisibleAnywhere, Category = "Assessment Data")
        bool bIsAssessed = false; // The success of this should expose the name and health of the Human
    UPROPERTY(VisibleAnywhere, Category = "Assessment Data")
        bool bJobAssessed = false;
    UPROPERTY(VisibleAnywhere, Category = "Assessment Data")
        bool bSuspicionAssessed = false;
    UPROPERTY(VisibleAnywhere, Category = "Assessment Data")
        bool bSusceptibilityAssessed = false;
    UPROPERTY(VisibleAnywhere, Category = "Assessment Data")
        bool bResisterAssessed = false;
};

class ARegion;

UCLASS()
class SUITABLEHOSTS_API UHuman : public UObject
{
    GENERATED_BODY()
public:
	UHuman();
	~UHuman();

    void InitializeHuman(ASHGameStateBase* GameState);

    void Step(float StepTime);
    void Die();

protected:
    // You should never need to directly initialize an AHuman in the editor, so there's no need exposing these variables to it.
    // But for some reason that I can't conceive of yet, we may want subclasses of AHuman, so protected is a good choice.

	FString PersonName; // Arguably, this could be of type FName, just to make it a little faster, yeah?
    class UTexture2D* Portrait;
    TArray<class USymbiote*> Symbiotes;
    EJob Job;
    float Health;
    float Suspicion;
    float Susceptibility;
    bool bAssessed = false;
    bool bDoNotInfest = false;
    bool bPrioritizeInfestation = false;
    ARegion* Region;

    //TODO: Make sure this is better in multiplayer.
    FHumanAssessmentData AssessmentData; // This is sufficient for single player, but not beyond that...

    // in "thousands"
    uint8 SymbioteCapacity; // NB: uint32 is not supported by Blueprint, but uint8 is, so naturally, 0-255 (which is sufficient for this variable's purposes)
    bool bResister;

public:
    UFUNCTION(BlueprintCallable)
        FString GetPersonName() { return PersonName; }
    UFUNCTION(BlueprintCallable)
		UTexture2D* GetPortrait() { return Portrait; }
    UFUNCTION(BlueprintCallable)
        TArray<USymbiote*> GetSymbiotes() { return Symbiotes; }
    UFUNCTION(BlueprintCallable)
        TEnumAsByte<EJob> GetJob() { return Job; }
	UFUNCTION()
		FString GetJobString() { FString str = UEnum::GetValueAsString<EJob>(Job); str.RemoveAt(0, 6); return str; }
    UFUNCTION(BlueprintCallable)
        float GetHealth() { return Health; }
    UFUNCTION(BlueprintCallable)
        float GetSuspicion() { return Suspicion; }
    UFUNCTION(BlueprintCallable)
        float GetSusceptibility() { return Susceptibility; }
    UFUNCTION(BlueprintCallable)
        uint8 GetSymbioteCapacity() { return SymbioteCapacity; }
    UFUNCTION(BlueprintCallable)
        ARegion* GetRegion() { return Region; }
    UFUNCTION(BlueprintCallable)
        bool IsResister() { return bResister; }
    UFUNCTION(BlueprintCallable)
        FHumanAssessmentData GetAssessmentData() { return AssessmentData; }

    void SetHealth(float value);
    void SetRegion(ARegion* region) { Region = region; }


    bool AddSymbiote(USymbiote* symbiote);
    void RemoveSymbiote(USymbiote* symbiote);

    float Assess(USpeciesComponent* assessing_species);
    void Infest(USymbiote* symbiote);

private:
    bool bIsDead;
	UTexture2D* GetSpritePortrait(ASHGameStateBase* GameState);
    FString GenerateName();
    TArray<USymbiote*> SpawnedSymbiotes;
    TArray<USymbiote*> DeadSymbiotes;
};
