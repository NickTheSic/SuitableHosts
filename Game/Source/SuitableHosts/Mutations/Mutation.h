// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "Mutation.generated.h"

/**
 * 
 */

UENUM()
enum class EMutationState : uint8 {
    Enabled,
    Disabled,
    Enabling,
    Disabling,
};

UCLASS()
class SUITABLEHOSTS_API UMutation : public UObject
{
	GENERATED_BODY()
	
public:
    UMutation();
    virtual ~UMutation();
    virtual void StartEnable();
    virtual void StartDisable();
    virtual void FinishEnable();
    virtual void FinishDisable();

    virtual void Step();

    class UMutationComponent* OwningComponent;

    FString MutationName;
    FString Description;
    EMutationState State;
    unsigned int EnableCost;
    unsigned int DisableCost;
    float EnableTimeTotal;
    float DisableTimeTotal;
    float EnableTimeCurrent;
    float DisableTimeCurrent;

private:
    struct FCommandQueue* GetCommandQueue();
};
