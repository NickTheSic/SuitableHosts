// Fill out your copyright notice in the Description page of Project Settings.

#include "HumanDataWidget.h"
#include "../Level/Human.h"
#include "HumanPopulationView.h"

#include "Components/TextBlock.h"
#include "Components/Button.h"
#include "Components/ProgressBar.h"

void UHumanDataWidget::Activate(UHuman* newHuman)
{
	if (newHuman == nullptr)
		return;

	CurrentHuman = newHuman;

	FHumanAssessmentData nHAD = newHuman->GetAssessmentData();

	if (nHAD.bIsAssessed)
	{
		Name->SetText(FText::FromString(newHuman->GetPersonName()));
		Health->SetPercent(newHuman->GetHealth());
	}
	else
	{
		Name->SetText(FText::FromString("Unknown"));
		Health->SetPercent(0.0f);
	}

	if (nHAD.bJobAssessed)
	{
		Job->SetText(FText::FromString(newHuman->GetJobString()));
	}
	else { 
		Job->SetText(FText::FromString("Unknown")); 
	}

	if (nHAD.bSuspicionAssessed)
	{
		Suspicion->SetPercent(newHuman->GetSuspicion());
	}
	else
	{
		Suspicion->SetPercent(0.0f);
	}

	if (nHAD.bSusceptibilityAssessed)
	{
		Susceptibility->SetPercent(newHuman->GetSusceptibility());
	}
	else
	{
		Susceptibility->SetPercent(0.0f);
	}
}

void UHumanDataWidget::Deactivate()
{
}

void UHumanDataWidget::DisplayHuman()
{
	if (CurrentHuman)
	{
		//Activate the Menu to display the human and pass in the human
		OwningWidget->ActivateHumanView(CurrentHuman);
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
