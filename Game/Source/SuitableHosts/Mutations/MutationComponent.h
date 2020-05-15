// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MutationComponent.generated.h"

/**
 * 
 */

class USpeciesComponent;
class UTexture;

UENUM()
enum class EMutationState : uint8 {
    Enabled,
    Disabled,
    Enabling,
    Disabling,
};

UCLASS(Blueprintable, ClassGroup = (Custom), meta = (ShortTooltip="A MutationComponent is the base class for unique Mutations. Only its children should be blueprinted."))
class SUITABLEHOSTS_API UMutationComponent : public UActorComponent
{
	GENERATED_BODY()
	
public:
    UMutationComponent();
    virtual ~UMutationComponent();

    // The purpose of this function is to enable mutation at the beginning of play. This should be inaccessible to the editor.
    void InitialEnable();

    UFUNCTION(BlueprintCallable, Category = "Mutation Functions|Events")
        virtual void StartEnable();
    UFUNCTION(BlueprintCallable, Category = "Mutation Functions|Events")
        virtual void StartDisable();

    //TODO: If I would like to implement a BlueprintNativeEvent (or BlueprintImplementableEvent??) version of these functions,
    // I should create a child of MutationComponent called something like BlueprintableMutationComponent,
    // and make sure that the function versions in that class are NOT virtual.

    // The Finish methods are the ones that need to be overwritten by derived classes! They are the ones actually responsible for performing the mutation on the species!
    UFUNCTION(BlueprintCallable, Category = "Mutation Functions|Events")
        virtual void FinishEnable();
    UFUNCTION(BlueprintCallable, Category = "Mutation Functions|Events")
        virtual void FinishDisable();

    virtual void Step(float StepTime);

    UPROPERTY(VisibleAnywhere, Category = "Mutation Properties")
        class UMutationManagerComponent* OwningComponent;

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Mutation Properties|UI Elements")
        FString MutationName;
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Mutation Properties|UI Elements")
        FString Description;
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Mutation Properties|UI Elements")
        UTexture* Icon;
    //TODO: UProperty?
    EMutationState State = EMutationState::Disabled;
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Mutation Properties|Costs", meta = (ClampMin = "0"))
        int32 EnableCost;
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Mutation Properties|Costs", meta = (ClampMin = "0"))
        int32 DisableCost;
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Mutation Properties|Costs", meta = (ClampMin = "0"))
        float EnableTimeTotal;
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Mutation Properties|Costs", meta = (ClampMin = "0"))
        float DisableTimeTotal;
    UPROPERTY(VisibleAnywhere, Category = "Mutation Properties|Costs")
        float EnableTimeCurrent = 0.0f;
    UPROPERTY(VisibleAnywhere, Category = "Mutation Properties|Costs")
        float DisableTimeCurrent = 0.0f;
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Mutation Properties", meta = (ClampMin = "0.0", Tooltip = "A weight of 1 is standard. 2 is double, 0.5 is half."))
        float CompatibilityWeight = 1.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Mutation Properties")
        bool bIsEnabled = false;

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
    UFUNCTION(BlueprintCallable, Category = "Mutation Functions")
        bool GetIsEnabled() { return bIsEnabled; }


    USpeciesComponent* Species;
protected:

private:
    struct FCommandQueue* GetCommandQueue();
};
