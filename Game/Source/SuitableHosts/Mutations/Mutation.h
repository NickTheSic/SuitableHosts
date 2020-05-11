// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "Mutation.generated.h"

/**
 * 
 */

class UTexture;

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

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Mutation Properties|UI Elements")
        FString MutationName;
    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Mutation Properties|UI Elements")
        FString Description;
    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Mutation Properties|UI Elements")
        UTexture* Icon;
    //TODO: UProperty?
    EMutationState State;
    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Mutation Properties|Costs", meta = (ClampMin = "0"))
        int32 EnableCost;
    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Mutation Properties|Costs", meta = (ClampMin = "0"))
        int32 DisableCost;
    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Mutation Properties|Costs", meta = (ClampMin = "0"))
        float EnableTimeTotal;
    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Mutation Properties|Costs", meta = (ClampMin = "0"))
        float DisableTimeTotal;
    UPROPERTY(VisibleAnywhere, Category = "Mutation Properties|Costs")
        float EnableTimeCurrent;
    UPROPERTY(VisibleAnywhere, Category = "Mutation Properties|Costs")
        float DisableTimeCurrent;

    UFUNCTION(BlueprintCallable, Category = "Mutation Functions")
        FString GetMutationName() { return MutationName; }
    UFUNCTION(BlueprintCallable, Category = "Mutation Functions")
        FString GetDescription() { return Description; }
    UFUNCTION(BlueprintCallable, Category = "Mutation Functions")
        int32 GetEnableCost() { return EnableCost; }
    UFUNCTION(BlueprintCallable, Category = "Mutation Functions")
        int32 GetDisableCost() { return DisableCost; }
    UFUNCTION(BlueprintCallable, Category = "Mutation Functions")
        float GetEnableTimeTotal() { return EnableTimeTotal; }
    UFUNCTION(BlueprintCallable, Category = "Mutation Functions")
        float GetDisableTimeTotal() { return DisableTimeTotal; }
    UFUNCTION(BlueprintCallable, Category = "Mutation Functions")
        float GetEnableTimeCurrent() { return EnableTimeCurrent; }
    UFUNCTION(BlueprintCallable, Category = "Mutation Functions")
        float GetDisableTimeCurrent() { return DisableTimeCurrent; }

private:
    struct FCommandQueue* GetCommandQueue();
};
