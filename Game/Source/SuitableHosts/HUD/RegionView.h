// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RegionView.generated.h"

/**
 * 
 */
UCLASS()
class SUITABLEHOSTS_API URegionView : public UUserWidget
{
	GENERATED_BODY()

public:
	void ShowRegionInfo(class ARegion* region);
	void SetTargetRegion(class ARegion* target) { TargetRegion = target; }
	
	UFUNCTION()
	void Hide();

	void NativeOnInitialized() override;

protected:

	UFUNCTION()
	void ShowPopulation();
	
	class ARegion* CurrentRegion = nullptr;
	class ARegion* TargetRegion = nullptr;

	UPROPERTY(meta = (BindWidget))
		class UButton* PopulationBtn = nullptr;

	UPROPERTY(meta = (BindWidget))
		class UButton* CloseButton = nullptr;

	UPROPERTY(meta = (BindWidget))
		class UButton* AssessBtn = nullptr;

	UPROPERTY(meta = (BindWidget))
		class UButton* InfestBtn = nullptr;

	UPROPERTY(meta = (BindWidget))
		class UButton* AbsorbBtn = nullptr;

	UPROPERTY(meta = (BindWidget))
		class UButton* ExamineBtn = nullptr;

	UFUNCTION()
		void Assess();
	UFUNCTION()
		void Infest();
	UFUNCTION()
		void Absorb();
	UFUNCTION()
		void Examine();

	void SelectTargetRegion();

	UPROPERTY(meta = (BindWidget))
		class UTextBlock* PopulationValue = nullptr;
	
	UPROPERTY(meta = (BindWidget))
		class UHumanPopulationView* PopulationViewWidget = nullptr;
};
