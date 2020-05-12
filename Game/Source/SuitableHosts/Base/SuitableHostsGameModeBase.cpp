// Copyright 1998-2019 Epic Games, Inc. All Rights Reserved.


#include "SuitableHostsGameModeBase.h"
#include "SHGameStateBase.h"

#include "SHPlayerPawn.h"
#include "SHPlayerController.h"
#include "../Species/SpeciesComponent.h"

void ASuitableHostsGameModeBase::PostLogin(APlayerController* NewPlayer) {
    Super::PostLogin(NewPlayer);
    //Cast<ASHPlayerController>(NewPlayer)->Species = NewObject<USpeciesComponent>();
    ASHPlayerController* controller = Cast<ASHPlayerController>(NewPlayer);
    ASHPlayerPawn* pawn = Cast<ASHPlayerPawn>(controller->GetPawn());
    pawn->Species = pawn->SpeciesClass->GetDefaultObject<USpeciesComponent>();
    pawn->Species->RegisterComponent();
}

ASHGameStateBase* ASuitableHostsGameModeBase::GetSHGameState() {
    return Cast<ASHGameStateBase>(GameState);
}