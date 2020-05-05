// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "Symbiote.generated.h"

/**
 * 
 */
UCLASS()
class SUITABLEHOSTS_API USymbiote : public UObject
{
    GENERATED_BODY()
public:
    USymbiote();
    ~USymbiote();

    void Step();

    float RemainingLifespan;
    float Health;

};
