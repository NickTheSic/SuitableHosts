// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "HumanPopulationView.generated.h"

/**
 * 
 */
UCLASS()
class SUITABLEHOSTS_API UHumanPopulationView : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct()  override;

	void NativeOnInitialized() override;

	void ActivateRegion(class ARegion* newRegion);

	UFUNCTION()
	void DeactivateRegion();

	void ActivateHumanView(class UHuman* human);

protected:
	
	ARegion* ActiveRegion = nullptr;

	UPROPERTY(meta = (BindWidget))
	class UScrollBox* HumanList = nullptr;

	UPROPERTY(meta = (BindWidget))
	class UButton* CloseButton = nullptr;

	UPROPERTY(meta = (BindWidget))
		class UHumanView* HumanViewer = nullptr;

	UPROPERTY(EditAnywhere, Category = "Config")
		TSubclassOf<class UHumanDataWidget> HumanDatRef;

	TArray<UHumanDataWidget*> HumanDataWidgets;
};
