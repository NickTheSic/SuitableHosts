// Fill out your copyright notice in the Description page of Project Settings.


#include "HumanView.h"
#include "../Level/Human.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"


void UHumanView::Show(UHuman* human)
{
	if (Name)
		Name->SetText(FText::FromString(human->GetPersonName()));

	if (Job)
		Job->SetText(FText::FromString(human->GetJobString()));

	if (Image)
		//TODO Set Image

		//Set other information here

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
