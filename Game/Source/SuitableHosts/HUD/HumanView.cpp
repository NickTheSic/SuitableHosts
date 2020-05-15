// Fill out your copyright notice in the Description page of Project Settings.


#include "HumanView.h"
#include "../Level/Human.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"
#include "Styling/SlateBrush.h"


void UHumanView::Show(UHuman* human)
{
	FHumanAssessmentData nHAD = human->GetAssessmentData();

	if (nHAD.bIsAssessed)
	{
		Name->SetText(FText::FromString(human->GetPersonName()));
	}
	else
	{
		Name->SetText(FText::FromString("Unknown"));
	}

	if (nHAD.bJobAssessed)
	{
		Job->SetText(FText::FromString(human->GetJobString()));
	}
	else 
	{
		Job->SetText(FText::FromString("Unknown"));
	}

	if (Image)
	{
		if (UTexture2D* port = human->GetPortrait())
			Image->SetBrushFromTexture(port);
	}

	AddToViewport();
}


void UHumanView::Hide()
{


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
