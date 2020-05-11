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
    State = EMutationState::Disabled;
    EnableTimeCurrent = 0;
    DisableTimeCurrent = 0;
}

UMutationComponent::~UMutationComponent()
{
}

void UMutationComponent::StartEnable()
{
    State = EMutationState::Enabling;
    EnableTimeCurrent = 0;
}

void UMutationComponent::StartDisable()
{
    //TODO: affiliate with a command.
    State = EMutationState::Disabling;
    DisableTimeCurrent = 0;
}

void UMutationComponent::FinishEnable()
{
    State = EMutationState::Enabled;
    GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Green, "Mutation complete.");
}

void UMutationComponent::FinishDisable()
{
    State = EMutationState::Disabled;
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
