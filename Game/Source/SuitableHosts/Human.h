// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "Human.generated.h"

/**
 * 
 */

UENUM()
enum class EJob {
    Agent, Doctor, Broadcaster, Resister, Misc
};

UCLASS()
class SUITABLEHOSTS_API UHuman : public UObject
{
    GENERATED_BODY()
	UHuman();
	~UHuman();

    void Step();

    class UTexture* Portrait;
    float Health;
    FString Name;
    unsigned int SymbioteCapacity;
    float Suspicion;
    float Susceptibility;

};
