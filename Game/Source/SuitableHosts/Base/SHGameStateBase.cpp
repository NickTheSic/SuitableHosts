// Fill out your copyright notice in the Description page of Project Settings.


#include "SHGameStateBase.h"

#include "SHGameInstance.h"

#include "Engine/GameInstance.h" 

void ASHGameStateBase::BeginPlay() {
    Super::BeginPlay();
    PlayState = EPlayState::Playing;
    GameSpeed = 1.0f;
    TickOverflow = 0.0f;
}

void ASHGameStateBase::PostInitializeComponents()
{
    Super::PostInitializeComponents();
    Randomizer = FRandomStream(GetGameInstance<USHGameInstance>()->RandomSeed);
    OpponentCount = GetGameInstance<USHGameInstance>()->OpponentCount;
}

void ASHGameStateBase::IncreaseGameSpeed()
{
    if (GameSpeed >= 1 && GameSpeed < 3) {
        GameSpeed++;
    }
    else if (GameSpeed == 0.5f) {
        GameSpeed = 1.0f;
    }
    else if (GameSpeed == 0.33f) {
        GameSpeed = 0.5f;
    }
}

void ASHGameStateBase::DecreaseGameSpeed()
{
    if (GameSpeed > 1) {
        GameSpeed--;
    }
    else if (GameSpeed == 1) {
        GameSpeed = 0.5f;
    }
    else if (GameSpeed == 0.5f) {
        GameSpeed = 0.33f;
    }
}

void ASHGameStateBase::TogglePausePlay()
{
    if (PlayState == EPlayState::Playing) {
        PlayState = EPlayState::Paused;
    }
    else {
        PlayState = EPlayState::Playing;
    }
}