// Fill out your copyright notice in the Description page of Project Settings.


#include "MutationComponent.h"

#include "../Base/SuitableHostsGameModeBase.h"
#include "../Base/SHGameStateBase.h"

#include "GameFramework/GameModeBase.h" 


#include "MutationComponent.h"
#include "MutationManagerComponent.h"

#include "../Commands/CommandQueue.h"
#include "../Commands/StartEnableMutationCommand.h"



UMutationComponent::UMutationComponent() {
}

UMutationComponent::~UMutationComponent()
{
}

void UMutationComponent::StartEnable()
{
    State = EMutationState::Enabling;
    OwningComponent->bCanMutate = false;
    EnableTimeCurrent = 0;
}

void UMutationComponent::StartDisable()
{
    //TODO: affiliate with a command.
    State = EMutationState::Disabling;
    OwningComponent->bCanMutate = false;
    DisableTimeCurrent = 0;
}

void UMutationComponent::FinishEnable()
{
    State = EMutationState::Enabled;
    bIsEnabled = true;
    if (OwningComponent != nullptr) {
        OwningComponent->bCanMutate = true;
    }
    GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Green, "Enable Mutation complete.");
}

void UMutationComponent::FinishDisable()
{
    State = EMutationState::Disabled;
    bIsEnabled = false;
    if (OwningComponent != nullptr) {
        OwningComponent->bCanMutate = true;
    }
    GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Green, "Disable Mutation complete.");
}

void UMutationComponent::Step(float StepTime)
{
    // Figure out if we're in the process of enabling or disabling a mutation, and if so, increment the time.
    switch (State) {
    case EMutationState::Enabling:
        EnableTimeCurrent += StepTime;
        if (EnableTimeCurrent >= EnableTimeTotal) {
            FinishEnable();
        }
        break;
    case EMutationState::Disabling:
        DisableTimeCurrent += StepTime;
        if (DisableTimeCurrent >= DisableTimeTotal) {
            FinishDisable();
        }
        break;
    }
}

FCommandQueue* UMutationComponent::GetCommandQueue()
{
    ASuitableHostsGameModeBase* gamemode = Cast<ASuitableHostsGameModeBase>(GetWorld()->GetAuthGameMode());
    ASHGameStateBase* gamestate = gamemode->GetSHGameState();
    return gamestate->CommandQueue;
}
