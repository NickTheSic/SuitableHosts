// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MutationInfoWidget.generated.h"

class UButton;
class UHorizontalBox;
class UImage;
class UTextBlock;
class UVerticalBox;

class UMutationComponent;

/**
 * 
 */
UCLASS(Blueprintable, BlueprintType)
class SUITABLEHOSTS_API UMutationInfoWidget : public UUserWidget
{
	GENERATED_BODY()
public:

    UMutationInfoWidget(const FObjectInitializer& ObjectInitializer);

    virtual void NativeConstruct() override;

    virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

    UFUNCTION(BlueprintCallable)
        void ChangeDisplayedMutation(UMutationComponent* mutation);

    void NativeOnInitialized();

    UFUNCTION()
    void Mutate();


    // Tabbed to indicate the hierarchy

        UVerticalBox* TopBox = nullptr;
            UPROPERTY(meta = (BindWidget))
            UTextBlock* MutationName = nullptr;
            UPROPERTY(meta = (BindWidget))
            UTextBlock* DescriptionText = nullptr;
            UPROPERTY(meta = (BindWidget))
            UTextBlock* CostDescription = nullptr;
            UPROPERTY(meta = (BindWidget))
            UButton* MutateButton = nullptr;
            UPROPERTY(meta = (BindWidget))
                UTextBlock* MutateButtonText = nullptr;

    // The mutation this component will be using
    UMutationComponent* AssociatedMutation;
};
