// Fill out your copyright notice in the Description page of Project Settings.


#include "SHHUD.h"
#include "Blueprint/UserWidget.h"
#include "UObject/ConstructorHelpers.h"

ASHHUD::ASHHUD() {
	static ConstructorHelpers::FClassFinder<UUserWidget> MasterWidget(TEXT("/Game/UI/MasterWidget"));

	if (MasterWidget.Succeeded()) {
		MainWidgetClass = MasterWidget.Class;
	}
}

void ASHHUD::BeginPlay()
{
	MainWidget = CreateWidget<UUserWidget>(GetGameInstance(), MainWidgetClass);
	MainWidget->AddToViewport();
}
