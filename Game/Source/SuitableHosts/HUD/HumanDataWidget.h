// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "HumanDataWidget.generated.h"

/**
 * 
 */
UCLASS()
class SUITABLEHOSTS_API UHumanDataWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:

	void Activate(class UHuman* newHuman);
	void Deactivate();

	UFUNCTION()
		void DisplayHuman();

	//TODO: Note there is a GetParent Widget function
	//but for now I will do this since I find it easier
	UUserWidget* OwningWidget = nullptr;

	UPROPERTY(meta = (BindWidget))
		class UButton* btn_DisplayHuman = nullptr;

	UPROPERTY(meta = (BindWidget))
		class UTextBlock* Name = nullptr;

	UPROPERTY(meta = (BindWidget))
		class UTextBlock* Job = nullptr;

	UPROPERTY(meta = (BindWidget))
		class UProgressBar* Health = nullptr;

	UPROPERTY(meta = (BindWidget))
		class UProgressBar* Suspicion = nullptr;

	UPROPERTY(meta = (BindWidget))
		class UProgressBar* Susceptibility = nullptr;

protected:
	virtual bool Initialize() override;

	UHuman* CurrentHuman = nullptr;
};
