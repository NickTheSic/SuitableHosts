// Fill out your copyright notice in the Description page of Project Settings.


#include "SHPlayerController.h"
#include "Engine/Engine.h"
#include "SHPlayerPawn.h"

#include "../Level/Region.h"
#include "../HUD/HumanPopulationView.h"

ASHPlayerController::ASHPlayerController() 
{
	bShowMouseCursor = true;
	bEnableClickEvents = true;
}


void ASHPlayerController::BeginPlay()
{
	HPV = CreateWidget<UHumanPopulationView>(GetGameInstance(), HPVtemp);
}

void ASHPlayerController::MouseClick()
{
    FHitResult result;
    GetHitResultUnderCursor(ECollisionChannel::ECC_Visibility, false, result);

    //Do stuff you need with the result
	if (result.GetActor() != nullptr)
	{
		GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Blue, "You clicked - " + result.Actor->GetActorLabel());

		if (ASHPlayerPawn* pawn = Cast<ASHPlayerPawn>(GetPawn()))
		{
			pawn->SetCameraViewTarget(result.GetActor());
		}

		if (ARegion* reg = Cast<ARegion>(result.GetActor()))
		{

			HPV->ActivateRegion(reg);
			//Activate the Region Display HUD
			//Pass in the Region that was clicked to the HUD
			//The hud will then display all the information it needs to display
			////That Hud has the option to view the population
			////It will have already generated a list of 1000 HumanDataWidgets
			////It will just loop through the active humans and show the ones that are available
		}
	}
}

void ASHPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	InputComponent->BindAction("MouseClick", IE_Pressed, this, &ASHPlayerController::MouseClick);
}

