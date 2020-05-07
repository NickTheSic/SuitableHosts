// Fill out your copyright notice in the Description page of Project Settings.


#include "HumanListviewEntryWidget.h"



#include "Components/TextBlock.h"
#include "Components/Border.h" 

UHumanListviewEntryWidget::UHumanListviewEntryWidget(const FObjectInitializer& ObjectInitializer) :
    UUserWidget(ObjectInitializer) {

    // "A border is a container widget that can contain one child widget, providing an opportunity to surround it with a background image and adjustable padding."
    Border = CreateDefaultSubobject<UBorder>("Border");
    Border->AddChild(TextBlock);

    TextBlock = CreateDefaultSubobject<UTextBlock>("Text block");
    TextBlock->SetText(FText::FromString(TEXT("Eat my ass.")));

}

bool UHumanListviewEntryWidget::Initialize() {
    bool success = Super::Initialize();
    if (!success) {
        return false;
    }

    return true;
}