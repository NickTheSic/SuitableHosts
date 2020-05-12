// Fill out your copyright notice in the Description page of Project Settings.

#include "HumanDataWidget.h"
#include "../Level/Human.h"

#include "Components/TextBlock.h"
#include "Components/Button.h"
#include "Components/ProgressBar.h"

void UHumanDataWidget::Activate(UHuman* newHuman)
{
	if (newHuman == nullptr)
		return;

	CurrentHuman = newHuman;

	if (Name)
	{
		Name->SetText( FText::FromString( newHuman->GetPersonName() ));
	}
	if (Job)
	{
		Job->SetText( FText::FromString( newHuman->GetJobString()) );
	}
	if (Health)
	{
		Health->SetPercent(newHuman->GetHealth());
	}
	if (Suspicion)
	{
		Suspicion->SetPercent(newHuman->GetSuspicion());
	}
	if (Susceptibility)
	{
		Susceptibility->SetPercent(newHuman->GetSusceptibility());
	}

	//bIsEnabled = true;
	//AddToViewport();
}

void UHumanDataWidget::Deactivate()
{
	//bIsEnabled = false; 
	//RemoveFromViewport();
}

void UHumanDataWidget::DisplayHuman()
{
	if (CurrentHuman)
	{
		//Activate the Menu to display the human and pass in the human
	}
}

bool UHumanDataWidget::Initialize()
{
	Super::Initialize();

	if (btn_DisplayHuman)
	{
		btn_DisplayHuman->OnClicked.AddDynamic(this, &UHumanDataWidget::DisplayHuman);
	}

	return true;
}
