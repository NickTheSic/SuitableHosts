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

	void CallLastClickedFunction();

protected:

	uint8 lastClickedFunction = 0; //0 means no function
									// 1 and 2 are already set, gets reset to 0 after sucessful click

	UFUNCTION()
	void ShowPopulation();
	
	class ARegion* CurrentRegion = nullptr; //Active / Target
	class ARegion* TargetRegion = nullptr; //Source / Attacking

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

	UPROPERTY(meta = (BindWidget))
		class UEnemySpeciesView* EnemyViewer = nullptr;

	UFUNCTION()
		void Assess();
	UFUNCTION()
		void Infest();
	UFUNCTION()
		void Absorb();
	UFUNCTION()
		void Examine();

	bool SelectTargetRegion(class ASHPlayerController* shpc);

	UPROPERTY(meta = (BindWidget))
		class UTextBlock* PopulationValue = nullptr;

	UPROPERTY(meta = (BindWidget))
		class UTextBlock* RegionName = nullptr;
	
	UPROPERTY(meta = (BindWidget))
		class UHumanPopulationView* PopulationViewWidget = nullptr;
};
