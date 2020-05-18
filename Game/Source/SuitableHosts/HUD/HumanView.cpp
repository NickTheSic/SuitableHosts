// Fill out your copyright notice in the Description page of Project Settings.


#include "HumanView.h"
#include "../Level/Human.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"
#include "Styling/SlateBrush.h"


void UHumanView::Show(UHuman* human)
{
	if (human == nullptr) return;

	FHumanAssessmentData nHAD = human->GetAssessmentData();

	if (nHAD.bIsAssessed)
	{
		if (Name != nullptr)
			Name->SetText(FText::FromString(human->GetPersonName()));
	}
	else
	{
		if (Name != nullptr)
			Name->SetText(FText::FromString("Unknown"));
	}

	if (nHAD.bJobAssessed)
	{
		if (Job != nullptr)
			Job->SetText(FText::FromString(human->GetJobString()));
	}
	else 
	{
		if (Job != nullptr)
			Job->SetText(FText::FromString("Unknown"));
	}

	if (Image)
	{
		if (UTexture2D* port = human->GetPortrait())
			Image->SetBrushFromTexture(port);
	}

	if (!IsInViewport())
		AddToViewport();
}


void UHumanView::Hide()
{
	if (IsInViewport())
		RemoveFromViewport();
}

void UHumanView::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (CloseButton)
	{
		CloseButton->OnClicked.AddDynamic(this, &UHumanView::Hide);
	}
}
