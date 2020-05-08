// Copyright 1998-2019 Epic Games, Inc. All Rights Reserved.


#include "SuitableHostsGameModeBase.h"
#include "SHGameStateBase.h"

ASHGameStateBase* ASuitableHostsGameModeBase::GetSHGameState() {
    return Cast<ASHGameStateBase>(GameState);
}