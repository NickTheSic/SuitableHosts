// Copyright 1998-2019 Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "SuitableHostsGameModeBase.generated.h"

/**
 * 
 */
UCLASS()
class SUITABLEHOSTS_API ASuitableHostsGameModeBase : public AGameModeBase
{
	GENERATED_BODY()
public:

    virtual void PostLogin(APlayerController* NewPlayer) override;

    class ASHGameStateBase* GetSHGameState();
};
