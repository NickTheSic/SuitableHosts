// Fill out your copyright notice in the Description page of Project Settings.


#include "Mutation.h"

#include "../Base/SuitableHostsGameModeBase.h"
#include "../Base/SHGameStateBase.h"

#include "GameFramework/GameModeBase.h" 

#include "../Commands/CommandQueue.h"
#include "../Commands/StartEnableMutationCommand.h"
#include "MutationComponent.h"



UMutation::UMutation() {
    State = EMutationState::Disabled;
    EnableTimeCurrent = 0;
    DisableTimeCurrent = 0;
}

UMutation::~UMutation()
{
}

void UMutation::StartEnable()
{

    ASuitableHostsGameModeBase* gamemode = Cast<ASuitableHostsGameModeBase>(GetWorld()->GetAuthGameMode());
    ASHGameStateBase* gamestate = gamemode->GetSHGameState();

    State = EMutationState::Enabling;
    Command* commandresult = new StartEnableMutationCommand(this);
    commandresult->execute(*OwningComponent->GetOwner(), gamestate->GetGameTick());
    GetCommandQueue()->Push(commandresult);
    EnableTimeCurrent = 0;
}

void UMutation::StartDisable()
{
    //TODO: affiliate with a command.
    State = EMutationState::Disabling;
    DisableTimeCurrent = 0;
}

void UMutation::FinishEnable()
{
    State = EMutationState::Enabled;
}

void UMutation::FinishDisable()
{
    State = EMutationState::Disabled;
}

void UMutation::Step()
{
    // Figure out if we're in the process of enabling or disabling a mutation, and if so, increment the time.
    switch (State) {
    case EMutationState::Enabling:
        EnableTimeCurrent++;
        if (EnableTimeCurrent >= EnableTimeTotal) {
            FinishEnable();
        }
        break;
    case EMutationState::Disabling:
        DisableTimeCurrent++;
        if (DisableTimeCurrent >= DisableTimeTotal) {
            FinishEnable();
        }
        break;
    }
}

FCommandQueue* UMutation::GetCommandQueue()
{
    ASuitableHostsGameModeBase* gamemode = Cast<ASuitableHostsGameModeBase>(GetWorld()->GetAuthGameMode());
    ASHGameStateBase* gamestate = gamemode->GetSHGameState();
    return gamestate->CommandQueue;
}
