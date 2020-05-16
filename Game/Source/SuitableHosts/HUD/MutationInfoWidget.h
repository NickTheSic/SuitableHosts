// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MutationInfoWidget.generated.h"

class UButton;
class UHorizontalBox;
class UTextBlock;
class UVerticalBox;
class UMutationComponent;

/**
 * 
 */
UCLASS()
class SUITABLEHOSTS_API UMutationInfoWidget : public UUserWidget
{
	GENERATED_BODY()
public:



    // Tabbed to indicate the heierarchy
    UVerticalBox* TopBox;
        UHorizontalBox* OverviewBox;
            UTexture* MutationIcon;
            UTextBlock* MutationName;
        UHorizontalBox* DetailsBox;
            UVerticalBox* DescriptionBox;
                UTextBlock* DescriptionHeaderText;
                UTextBlock* DescriptionContentText;
            UVerticalBox* EffectsBox;
                UTextBlock* EffectsHeaderText;
                UTextBlock* EffectsContentText;
        UHorizontalBox* CostActionBox;
            UTextBlock* CostDescription;
            UButton* MutateButton;
                UTextBlock* MutateButtonText;


    // The mutation this component will be using
    UMutationComponent* AssociatedMutation;
};
