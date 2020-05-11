// Fill out your copyright notice in the Description page of Project Settings.


#include "HumanPopulationView.h"
#include "HumanDataWidget.h"
#include "../Level/Region.h"
#include "Blueprint/WidgetTree.h"
#include "Components/ScrollBox.h"
#include "Components/Button.h"
#include "Engine/Engine.h"

void UHumanPopulationView::NativeConstruct()
{
	Super::Construct();
	//TODO Loop through the HumanDataWidgetButtons and activate them
	//Only for the amount of humans in the region

	if (ActiveRegion == nullptr) return;

	for (int i = 0; i < ActiveRegion->GetHumanNum(); i++)
	{
		UHumanDataWidget* hdw = Cast<UHumanDataWidget>(HumanList->GetChildAt(i));
		if (hdw)
		{
			hdw->Activate(ActiveRegion->GetHumanAtIndex(i));
		}
	}
}

void UHumanPopulationView::NativeDestruct()
{
	//TODO Deactivate all the buttons

	if (HumanList != nullptr)
	{
		for (int i = 0; i < 1000; i++)
		{
			if (i > HumanList->GetChildrenCount()) break;
	
			UHumanDataWidget* hdw = Cast<UHumanDataWidget>(HumanList->GetChildAt(i));
			hdw->Deactivate();
		}
	}

	Super::Destruct();
}

void UHumanPopulationView::NativeOnInitialized()
{
	if (HumanList && HumanList->GetChildrenCount() < 10)
	{
		for (int i = 0; i < 1000; i++)
		{
			UHumanDataWidget* hdw = WidgetTree->ConstructWidget<UHumanDataWidget>(HumanDatRef);
			//hdw->Deactivate();
			HumanList->AddChild(hdw);
		}
	}

	if (CloseButton && !CloseButton->OnClicked.IsBound())
	{
		CloseButton->OnClicked.AddDynamic(this, &UHumanPopulationView::DeactivateRegion);
	}
}

void UHumanPopulationView::ActivateRegion(ARegion * newRegion)
{
	if (newRegion != nullptr)
	{
		ActiveRegion = newRegion;

		//TODO If not in viewport check
		AddToViewport();
	}
}

void UHumanPopulationView::DeactivateRegion()
{
	ActiveRegion = nullptr;

	//TODO If in viewport check
	RemoveFromViewport();
}