// Fill out your copyright notice in the Description page of Project Settings.


#include "SHPlayerController.h"
#include "Engine/Engine.h"

#include "SuitableHostsGameModeBase.h"
#include "SHGameStateBase.h"
#include "SHPlayerPawn.h"

#include "../HUD/RegionView.h"
#include "../Level/Region.h"
#include "../Level/Human.h"
#include "../Mutations/MutationComponent.h"
#include "../Mutations/MutationManagerComponent.h"
#include "../Species/SpeciesComponent.h"

// Commands
#include "../Commands/AbsorbCommand.h"
#include "../Commands/AssessCommand.h"
#include "../Commands/InfestCommand.h"
#include "../Commands/StartEnableMutationCommand.h"
#include "../Commands/StartDisableMutationCommand.h"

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

void ASHPlayerController::AltMouseClick()
{
	FHitResult result;
	GetHitResultUnderCursor(ECollisionChannel::ECC_Visibility, false, result);

	//Do stuff you need with the result
	if (result.GetActor() != nullptr)
	{

		if (ASHPlayerPawn* pawn = Cast<ASHPlayerPawn>(GetPawn()))
		{
			pawn->SetCameraViewTarget(result.GetActor());
		}

		if (ARegion* reg = Cast<ARegion>(result.GetActor()))
		{
			//Make sure the old one is closed before opening a new one
			if (RegionWidget)
			{

				RegionWidget->SetTargetRegion(reg);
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

void ASHPlayerController::Mutate(UMutationComponent* mutation, bool mutation_is_enabled)
{
	if (GetSHPawn()->GetMutationManagerComponent()->CanMutate() == true) {
		Command* command;
		
		if (mutation_is_enabled == false) {
			command = new StartEnableMutationCommand(mutation);
		}
		else {
			command = new StartDisableMutationCommand(mutation);
		}
		command->execute(this, GetSHGameState()->GetGameTick());
	}

}

void ASHPlayerController::Absorb(ARegion* source_region, ARegion* target_region)
{
	if (target_region->ControllingSpecies != nullptr) {
		Command* command = new AbsorbCommand(source_region, target_region);
		command->execute(this, GetSHGameState()->GetGameTick());
	}
}

void ASHPlayerController::PerformAbsorb(ARegion* source_region, ARegion* target_region)
{

}

void ASHPlayerController::Assess(ARegion* region)
{
		Command* command = new AssessCommand(region);
		command->execute(this, GetSHGameState()->GetGameTick());
}

void ASHPlayerController::PerformAssess(ARegion* region)
{
	// Regions can be reassessed, so this can just happen
	region->Assess(GetPlayerSpecies());
}

void ASHPlayerController::Infest(ARegion* source_region, ARegion* target_region, int count)
{
	Command* command = new InfestCommand(source_region, target_region, count);
	command->execute(this, GetSHGameState()->GetGameTick());
}

void ASHPlayerController::PerformInfest(ARegion* source_region, ARegion* target_region, int count)
{
	// int avail_sym_count = source_region->GetDisposableSymbioteCount();

	// TODO: check to make sure that the region is uncontrolled before infesting! Otherwise, we
	// need to implement some sort of 'failure' command
	target_region->Infest(source_region->GetAvailableSymbiotes(count));
	target_region->ControllingSpecies = GetPlayerSpecies();
}

void ASHPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	InputComponent->BindAction("MouseClick", IE_Pressed, this, &ASHPlayerController::MouseClick);
	InputComponent->BindAction("AltMouseClick", IE_Pressed, this, &ASHPlayerController::AltMouseClick);
	//InputComponent->BindAction("Mutate", IE_Pressed, this, &ASHPlayerController::DummyMutation);
}

