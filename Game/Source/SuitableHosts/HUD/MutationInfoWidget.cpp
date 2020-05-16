// Fill out your copyright notice in the Description page of Project Settings.


#include "MutationInfoWidget.h"

#include "../Mutations/MutationComponent.h"
#include "../Mutations/MutationManagerComponent.h"

// Widget headers
#include "Components/Image.h"
#include "Components/HorizontalBox.h"
#include "Components/VerticalBox.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"

UMutationInfoWidget::UMutationInfoWidget(const FObjectInitializer& ObjectInitializer) : UUserWidget(ObjectInitializer) {

}

void UMutationInfoWidget::NativeConstruct()
{

    //TopBox->AddChild(MutationName);
    //TopBox->AddChild(DescriptionText);
    //TopBox->AddChild(CostActionBox);
    //CostActionBox->AddChild(CostDescription);
    //CostActionBox->AddChild(MutateButton);
    //MutateButton->SetContent(MutateButtonText);

    Super::NativeConstruct();
}

void UMutationInfoWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);

    // assuming this does what it says on the box
    if (IsInViewport()) {


        if (AssociatedMutation != nullptr) {

            if (AssociatedMutation->State == EMutationState::Disabling || AssociatedMutation->State == EMutationState::Enabling) {
                // if we're in the process of mutating, we should not be able to click
                MutateButton->SetIsEnabled(false);
            }
            else {
                MutateButton->SetIsEnabled(true);
            }

            FString cost;

            if (AssociatedMutation->bIsEnabled == false) {
                // Enable.
                cost = "Cost: " + FString::SanitizeFloat(AssociatedMutation->EnableCost) + " Time: " + FString::SanitizeFloat(AssociatedMutation->EnableTimeTotal);
                MutateButtonText->SetText(FText::FromString("Enable Mutation"));
            }
            else {
                // Disable.
                cost = "Cost: " + FString::SanitizeFloat(AssociatedMutation->DisableCost) + " Time: " + FString::SanitizeFloat(AssociatedMutation->DisableTimeTotal);
                FText::FromString("Disable Mutation");
            }
        }
    }
}

void UMutationInfoWidget::ChangeDisplayedMutation(UMutationComponent* mutation)
{
    AssociatedMutation = mutation;

    if (AssociatedMutation == nullptr) {
        return;
    }

    MutationName->SetText(FText::FromString(mutation->MutationName));
    DescriptionText->SetText(FText::FromString(mutation->Description));
    
    FString cost;

    if (mutation->bIsEnabled == false) {
        // Enable.
        cost = "Cost: " + FString::SanitizeFloat(mutation->EnableCost, 0) + " Symbiotes | Time: " + FString::SanitizeFloat(mutation->EnableTimeTotal) + "s";
        MutateButtonText->SetText(FText::FromString("Enable Mutation"));
    }
    else {
        // Disable.
        cost = "Cost: " + FString::SanitizeFloat(mutation->DisableCost, 0) + " Symbiotes | Time: " + FString::SanitizeFloat(mutation->DisableTimeTotal) + "s";
        MutateButtonText->SetText(FText::FromString("Disable Mutation"));
    }

    CostDescription->SetText(FText::FromString(cost));

}

void UMutationInfoWidget::NativeOnInitialized()
{
    Super::NativeOnInitialized();

    if(MutateButton != nullptr) {
        MutateButton->OnClicked.AddDynamic(this, &UMutationInfoWidget::Mutate);
    }
}

void UMutationInfoWidget::Mutate()
{
    if (AssociatedMutation == nullptr) return;

    if (AssociatedMutation->State == EMutationState::Disabled || AssociatedMutation->State == EMutationState::Enabled) {

        // if enabled disable, otherwise, enable
        if (AssociatedMutation->bIsEnabled) {
            AssociatedMutation->StartDisable();
        }
        else {
            AssociatedMutation->StartEnable();
        }
    }
}