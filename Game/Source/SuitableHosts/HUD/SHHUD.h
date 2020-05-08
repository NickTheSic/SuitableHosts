// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "SHHUD.generated.h"

/**
 * 
 */
UCLASS()
class SUITABLEHOSTS_API ASHHUD : public AHUD
{
	GENERATED_BODY()
public:
	ASHHUD();

	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, Category = "Main Player HUD Widget")
		TSubclassOf<class UUserWidget> MainWidgetClass;

	UPROPERTY()
		class UUserWidget* MainWidget;
};
