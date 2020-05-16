// Copyright 1998-2019 Epic Games, Inc. All Rights Reserved.


#include "SuitableHostsGameModeBase.h"
#include "SHGameStateBase.h"

#include "SHPlayerPawn.h"
#include "SHPlayerController.h"
#include "../Species/SpeciesComponent.h"
#include "../Mutations/MutationManagerComponent.h"

void ASuitableHostsGameModeBase::PostLogin(APlayerController* NewPlayer) {
    Super::PostLogin(NewPlayer);

    // Get the pawn owned by the player.
    ASHPlayerController* controller = Cast<ASHPlayerController>(NewPlayer);

    if (controller != nullptr) {
        ASHPlayerPawn* pawn = Cast<ASHPlayerPawn>(controller->GetPawn());
    }
}

ASHGameStateBase* ASuitableHostsGameModeBase::GetSHGameState() {
    return Cast<ASHGameStateBase>(GameState);
}