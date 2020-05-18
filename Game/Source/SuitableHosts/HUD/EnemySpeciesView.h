// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "EnemySpeciesView.generated.h"

/**
 * 
 */
UCLASS()
class SUITABLEHOSTS_API UEnemySpeciesView : public UUserWidget
{
	GENERATED_BODY()

public:
	void NativeOnInitialized() override;

	UFUNCTION()
		void Hide();

	void Show(class USpeciesComponent* species);

protected:


	UPROPERTY(meta = (BindWidget))
		class UButton* CloseButton = nullptr;

	UPROPERTY(meta = (BindWidget))
		class UProgressBar* Health = nullptr;

	UPROPERTY(meta = (BindWidget))
		class UTextBlock* GrowthRate = nullptr;

	UPROPERTY(meta = (BindWidget))
		class UTextBlock* LifeSpan = nullptr;

	UPROPERTY(meta = (BindWidget))
		class UProgressBar* Compatibility = nullptr;

	UPROPERTY(meta = (BindWidget))
		class UTextBlock* Aggression = nullptr;

	UPROPERTY(meta = (BindWidget))
		class UTextBlock* Toxicity = nullptr;

	UPROPERTY(meta = (BindWidget))
		class UTextBlock* Dormancy = nullptr;

	UPROPERTY(meta = (BindWidget))
		class UScrollBox* Mutations = nullptr;

	UPROPERTY(meta = (BindWidget))
		class UScrollBox* Regions = nullptr;

};
