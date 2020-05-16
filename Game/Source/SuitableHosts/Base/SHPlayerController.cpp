// Fill out your copyright notice in the Description page of Project Settings.


#include "SHPlayerController.h"
#include "Engine/Engine.h"

#include "SuitableHostsGameModeBase.h"
#include "SHGameStateBase.h"
#include "SHPlayerPawn.h"

#include "../HUD/RegionView.h"
#include "../Level/Region.h"


ASHPlayerController::ASHPlayerController() 
{
	bShowMouseCursor = true;
	bEnableClickEvents = true;
}


void ASHPlayerController::BeginPlay()
{
	if (Regiontemp)
		RegionWidget = CreateWidget<URegionView>(GetGameInstance(), Regiontemp);
}

ASHGameStateBase* ASHPlayerController::GetSHGameState()
{
	return Cast<ASHGameStateBase>(GetWorld()->GetAuthGameMode<ASuitableHostsGameModeBase>()->GameState);
}

void ASHPlayerController::MouseClick()
{
	if (RegionWidget == nullptr) return;

	if (RegionWidget->IsInViewport()) 
		return;

	if (SelectingAltFlag == false)
		RegularClick();
	else
		AltMouseClick();
  
}

void ASHPlayerController::RegularClick()
{
	if (RegionWidget->IsInViewport())
		return;

	FHitResult result;
	GetHitResultUnderCursor(ECollisionChannel::ECC_Visibility, false, result);

	//Do stuff you need with the result
	if (result.GetActor() != nullptr)
	{
		// TODO: Remove this line from release build. If memory serves, this is crashy.
#if WITH_EDITOR
		GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Blue, "You Regular clicked - " + result.Actor->GetActorLabel());
#endif

		if (ARegion* reg = Cast<ARegion>(result.GetActor()))
		{
			//We only want to focus on a Region
			if (ASHPlayerPawn* pawn = Cast<ASHPlayerPawn>(GetPawn()))
			{
				pawn->SetCameraViewTarget(result.GetActor());
			}

			//Make sure the old one is closed before opening a new one
			if (RegionWidget)
			{
				RegionWidget->Hide();
				RegionWidget->ShowRegionInfo(reg);
			}
		}
	}
}

void ASHPlayerController::AltMouseClick()
{
	if (RegionWidget->IsInViewport())
		return;
#if WITH_EDITOR
	GEngine->AddOnScreenDebugMessage(1, 2, FColor::Green, "Alt Clicked");
#endif
	FHitResult result;
	GetHitResultUnderCursor(ECollisionChannel::ECC_Visibility, false, result);

	//Do stuff you need with the result
	if (result.GetActor() != nullptr)
	{
		if (ARegion* reg = Cast<ARegion>(result.GetActor()))
		{
			//Make sure the old one is closed before opening a new one
			if (RegionWidget)
			{
				RegionWidget->SetTargetRegion(reg);
				RegionWidget->AddToViewport();
				RegionWidget->CallLastClickedFunction();
				RegionWidget->SetTargetRegion(nullptr);
			}
		}
	}
}

USpeciesComponent* ASHPlayerController::GetPlayerSpecies()
{
	return Cast<ASHPlayerPawn>(GetPawn())->Species;
}

ASHPlayerPawn* ASHPlayerController::GetSHPawn()
{
	return Cast<ASHPlayerPawn>(GetPawn());
}

void ASHPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	InputComponent->BindAction("MouseClick", IE_Pressed, this, &ASHPlayerController::MouseClick);
	//InputComponent->BindAction("AltMouseClick", IE_Pressed, this, &ASHPlayerController::AltMouseClick);
	//InputComponent->BindAction("Mutate", IE_Pressed, this, &ASHPlayerController::DummyMutation);
}

