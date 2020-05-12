// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "HumanView.generated.h"

/**
 * 
 */
UCLASS()
class SUITABLEHOSTS_API UHumanView : public UUserWidget
{
	GENERATED_BODY()
	
public:
	void Show(class UHuman* human);

	UFUNCTION()
	void Hide();

	void NativeOnInitialized();

	UPROPERTY(meta = (BindWidget))
		class UImage* Image = nullptr;

	UPROPERTY(meta = (BindWidget))
		class UButton* CloseButton = nullptr;

	UPROPERTY(meta = (BindWidget))
		class UTextBlock* Name = nullptr;

	UPROPERTY(meta = (BindWidget))
		class UTextBlock* Job = nullptr;

	UPROPERTY(meta = (BindWidget))
		class UTextBlock* Count = nullptr;

};
