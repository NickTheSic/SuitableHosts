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

	if (nHAD.bIsAssessed == true)
	{
		if (Name != nullptr)
			Name->SetText(FText::FromString(newHuman->GetPersonName()));
		if (Health != nullptr)
			Health->SetPercent(newHuman->GetHealth());
	}
	else
	{
		if (Name != nullptr)
			Name->SetText(FText::FromString("Unknown"));
		if (Health != nullptr)
			Health->SetPercent(0.0f);
	}

	if (nHAD.bJobAssessed == true)
	{
		if (Job)
			Job->SetText(FText::FromString(newHuman->GetJobString()));
	}
	else 
	{ 
		if (Job)
		Job->SetText(FText::FromString("Unknown")); 
	}

	if (nHAD.bSuspicionAssessed == true)
	{
		if (Suspicion != nullptr)
		Suspicion->SetPercent(newHuman->GetSuspicion());
	}
	else
	{
		if (Suspicion != nullptr)
		Suspicion->SetPercent(0.0f);
	}

	if (nHAD.bSusceptibilityAssessed == true)
	{
		if (Susceptibility != nullptr)
		Susceptibility->SetPercent(newHuman->GetSusceptibility());
	}
	else
	{
		if (Susceptibility != nullptr)
		Susceptibility->SetPercent(0.0f);
	}
}

void UHumanDataWidget::Deactivate()
{
}

void UHumanDataWidget::DisplayHuman()
{
	if (CurrentHuman != nullptr)
	{
		//Activate the Menu to display the human and pass in the human
		OwningWidget->ActivateHumanView(CurrentHuman);
	}
}

void UHumanDataWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (btn_DisplayHuman != nullptr)
	{
		btn_DisplayHuman->OnClicked.AddDynamic(this, &UHumanDataWidget::DisplayHuman);
	}
}
