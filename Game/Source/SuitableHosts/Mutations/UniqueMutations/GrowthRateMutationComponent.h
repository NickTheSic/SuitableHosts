// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "../MutationComponent.h"
#include "GrowthRateMutationComponent.generated.h"

/**
 * 
 */
UCLASS()
class SUITABLEHOSTS_API UGrowthRateMutationComponent : public UMutationComponent
{
    GENERATED_BODY()


public:
    virtual void FinishEnable() override;
    virtual void FinishDisable() override;

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Mutation Properties|Affects", meta = (Tooltip = "GrowthRate affects how long it takes for a Symbiote to spawn new offspring."))
        float GrowthRateChange;

protected:
};
