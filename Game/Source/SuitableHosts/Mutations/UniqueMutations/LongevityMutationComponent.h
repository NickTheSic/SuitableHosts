// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "../MutationComponent.h"
#include "LongevityMutationComponent.generated.h"

/**
 * 
 */
UCLASS()
class SUITABLEHOSTS_API ULongevityMutationComponent : public UMutationComponent
{
    GENERATED_BODY()


public:
    virtual void FinishEnable() override;
    virtual void FinishDisable() override;

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Mutation Properties|Affects", meta = (Tooltip = "Longevity affects the lifespan of individual Symbiotes."))
        float LongevityChange;

protected:
};
