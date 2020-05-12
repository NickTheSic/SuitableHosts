// Fill out your copyright notice in the Description page of Project Settings.


#include "HumanView.h"
#include "../Level/Human.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"


void UHumanView::Show(UHuman* human)
{


	AddToViewport();
}


void UHumanView::Hide()
{


	RemoveFromViewport();
}

void UHumanView::OnNativeInitialized()
{
	Super::NativeOnInitialized();

	if (CloseButton)
	{
		CloseButton->OnClicked.AddDynamic(this, &UHumanView::Hide);
	}
}
