// Fill out your copyright notice in the Description page of Project Settings.


#include "SHPlayerController.h"
#include "Engine/Engine.h"

#include "SuitableHostsGameModeBase.h"
#include "SHGameStateBase.h"
#include "SHPlayerPawn.h"

#include "../HUD/HumanPopulationView.h"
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
	HPV = CreateWidget<UHumanPopulationView>(GetGameInstance(), HPVtemp);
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

