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

	//if (CurrentHuman->GetAssesmentData().bIsActive)
	{
		if (Name)
		{
			Name->SetText(FText::FromString(newHuman->GetPersonName()));
		}
		if (Job)
		{
			Job->SetText(FText::FromString(newHuman->GetJobString()));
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
	}
	//else
	//{
	//	if (Name)
	//	{
	//		Name->SetText(FText::FromString("Unknown"));
	//	}
	//	if (Job)
	//	{
	//		Job->SetText(FText::FromString("Unknown"));
	//	}
	//	if (Health)
	//	{
	//		Health->SetPercent(0.0);
	//	}
	//	if (Suspicion)
	//	{
	//		Suspicion->SetPercent(0.0);
	//	}
	//	if (Susceptibility)
	//	{
	//		Susceptibility->SetPercent(0.0);
	//	}
	//}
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
