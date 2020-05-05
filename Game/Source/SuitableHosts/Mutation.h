// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "Mutation.generated.h"

/**
 * 
 */
UCLASS()
class SUITABLEHOSTS_API UMutation : public UObject
{
	GENERATED_BODY()
	
public:
    UMutation();
    void Enable();
    void Disable();

    FString MutationName;
    FString Description;
    unsigned int EnableCost;
    unsigned int DisableCost;
    float EnableTime;
    float DisableTime;
};
