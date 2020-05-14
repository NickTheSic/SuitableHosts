// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "../MutationComponent.h"
#include "../../Species/SpeciesComponent.h"
#include "SensitivityMutationComponent.generated.h"

/**
 * 
 */
UCLASS()
class SUITABLEHOSTS_API USensitivityMutationComponent : public UMutationComponent
{
    GENERATED_BODY()


public:
    virtual void FinishEnable() override;
    virtual void FinishDisable() override;

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Mutation Properties|Affects", meta = (Tooltip = "The environment affect chosen by this mutation can be modified to change how the species responds to certain environmental conditions."))
        FEnvironmentAffect EnvironmentAffect;

protected:
};
