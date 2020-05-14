// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "TitleMenuHUD.generated.h"

/**
 * 
 */
UCLASS()
class SUITABLEHOSTS_API ATitleMenuHUD : public AHUD
{
	GENERATED_BODY()
		ATitleMenuHUD();

	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, Category = "Main Title Menu HUD Widget")
		TSubclassOf<class UUserWidget> MainWidgetClass;

	UPROPERTY()
		class UUserWidget* MainWidget;
};
