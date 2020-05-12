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
	
	UFUNCTION()
	void Hide();

	void NativeOnInitialized() override;

protected:

	UFUNCTION()
	void ShowPopulation();
	
	class ARegion* CurrentRegion = nullptr;

	UPROPERTY(meta = (BindWidget))
		class UButton* PopulationBtn = nullptr;

	UPROPERTY(meta = (BindWidget))
		class UButton* CloseButton = nullptr;

	UPROPERTY(meta = (BindWidget))
		class UTextBlock* PopulationValue = nullptr;
	
	UPROPERTY(meta = (BindWidget))
		class UHumanPopulationView* PopulationViewWidget = nullptr;
};
