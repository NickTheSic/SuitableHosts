// Fill out your copyright notice in the Description page of Project Settings.


#include "SHPlayerController.h"
#include "Engine/Engine.h"

#include "SuitableHostsGameModeBase.h"
#include "SHGameStateBase.h"
#include "SHPlayerPawn.h"

#include "../HUD/RegionView.h"
#include "../Level/Region.h"
#include "../Mutations/MutationComponent.h"
#include "../Mutations/MutationManagerComponent.h"
#include "../Species/SpeciesComponent.h"

// Commands
#include "../Commands/StartEnableMutationCommand.h"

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
    FHitResult result;
    GetHitResultUnderCursor(ECollisionChannel::ECC_Visibility, false, result);

    //Do stuff you need with the result
	if (result.GetActor() != nullptr)
	{
		//GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Blue, "You clicked - " + result.Actor->GetActorLabel());

		if (ASHPlayerPawn* pawn = Cast<ASHPlayerPawn>(GetPawn()))
		{
			pawn->SetCameraViewTarget(result.GetActor());
		}

		if (ARegion* reg = Cast<ARegion>(result.GetActor()))
		{
			//Make sure the old one is closed before opening a new one
			if (RegionWidget)
			{
				RegionWidget->Hide();

				RegionWidget->ShowRegionInfo(reg);
			}
		}
	}
}

bool ASHPlayerController::CanMutate(UMutationComponent* mutation, bool enabling_mutation)
{
	if (bCanMutate == false) {
		return true;
	}
	return false;
}

USpeciesComponent* ASHPlayerController::GetPlayerSpecies()
{
	return Cast<ASHPlayerPawn>(GetPawn())->Species;
}

void ASHPlayerController::Mutate(UMutationComponent* mutation, bool enabling_mutation)
{
	if (CanMutate(mutation, enabling_mutation) == true) {
		StartEnableMutationCommand* command = new StartEnableMutationCommand(mutation);
		command->execute(GetPlayerSpecies(), GetSHGameState()->GetGameTick());
	}

}

void ASHPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	InputComponent->BindAction("MouseClick", IE_Pressed, this, &ASHPlayerController::MouseClick);
	//InputComponent->BindAction("Mutate", IE_Pressed, this, &ASHPlayerController::DummyMutation);
}

