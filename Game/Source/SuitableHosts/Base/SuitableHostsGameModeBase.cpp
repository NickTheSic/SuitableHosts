// Copyright 1998-2019 Epic Games, Inc. All Rights Reserved.


#include "SuitableHostsGameModeBase.h"
#include "SHGameStateBase.h"

#include "SHPlayerController.h"
#include "../Species/Species.h"

void ASuitableHostsGameModeBase::PostLogin(APlayerController* NewPlayer) {
    Super::PostLogin(NewPlayer);
    Cast<ASHPlayerController>(NewPlayer)->Species = NewObject<ASpecies>();
}

ASHGameStateBase* ASuitableHostsGameModeBase::GetSHGameState() {
    return Cast<ASHGameStateBase>(GameState);
}