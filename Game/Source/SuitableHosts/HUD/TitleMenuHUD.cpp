// Fill out your copyright notice in the Description page of Project Settings.


#include "TitleMenuHUD.h"
#include "Blueprint/UserWidget.h"
#include "UObject/ConstructorHelpers.h"


ATitleMenuHUD::ATitleMenuHUD() {
	static ConstructorHelpers::FClassFinder<UUserWidget> MasterWidget(TEXT("/Game/UI/TitleScreen/MenuMasterWidget"));

	if (MasterWidget.Succeeded()) {
		MainWidgetClass = MasterWidget.Class;
	}
}


void ATitleMenuHUD::BeginPlay()
{
	MainWidget = CreateWidget<UUserWidget>(GetGameInstance(), MainWidgetClass);
	MainWidget->AddToViewport();
}
