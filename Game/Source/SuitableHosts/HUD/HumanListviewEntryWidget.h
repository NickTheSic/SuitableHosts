// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Blueprint/IUserObjectListEntry.h" 
#include "HumanListviewEntryWidget.generated.h"

/**
 * 
 */
UCLASS()
class SUITABLEHOSTS_API UHumanListviewEntryWidget : public UUserWidget, public IUserObjectListEntry
{
    GENERATED_BODY()

public:
    UHumanListviewEntryWidget(const FObjectInitializer& ObjectInitializer);

    UPROPERTY(meta = (BindWidget))
        class UTextBlock* TextBlock;

    UPROPERTY(meta = (BindWidget))
        class UBorder* Border;
	
protected:
    virtual bool Initialize() override;
};