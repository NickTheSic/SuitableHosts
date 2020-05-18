// Fill out your copyright notice in the Description page of Project Settings.


#include "HumanPopulationView.h"
#include "HumanDataWidget.h"
#include "../Level/Region.h"
#include "Blueprint/WidgetTree.h"
#include "Components/ScrollBox.h"
#include "Components/Button.h"
#include "Engine/Engine.h"
#include "HumanView.h"

void UHumanPopulationView::NativeConstruct()
{
	Super::NativeConstruct();
	//TODO Loop through the HumanDataWidgetButtons and activate them
	//Only for the amount of humans in the region

	if (ActiveRegion == nullptr) return;

	for (int i = 0; i < ActiveRegion->GetHumanNum(); i++)
	{
		//TODO: This is accessing out of bounds memory and shitting the bed.
		if (HumanDataWidgets.IsValidIndex(i) == true) {
			UHumanDataWidget* hdw = HumanDataWidgets[i];
				if (hdw != nullptr)
				{
					hdw->Activate(ActiveRegion->GetHumanAtIndex(i));
						if (HumanList)
							HumanList->AddChild(hdw);
				}
		}
	}
}

void UHumanPopulationView::NativeDestruct()
{
	//TODO Deactivate all the buttons
	if (HumanList != nullptr)
	{
		int32 count = HumanList->GetChildrenCount();
		for (int i = 0; i < count; i++)
		{
			UHumanDataWidget* hdw = Cast<UHumanDataWidget>(HumanList->GetChildAt(0));
			if(hdw != nullptr)
				hdw->Deactivate();

			HumanList->RemoveChild(0);
		}
	}

	Super::NativeDestruct();
}

void UHumanPopulationView::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	if (HumanList && HumanList->GetChildrenCount() < 10)
	{
		for (int i = 0; i < 1000; i++)
		{
			UHumanDataWidget* hdw = WidgetTree->ConstructWidget<UHumanDataWidget>(HumanDatRef);
			hdw->OwningWidget = this;
			HumanDataWidgets.Add(hdw);
		}
	}

	if (CloseButton && !CloseButton->OnClicked.IsBound())
	{
		CloseButton->OnClicked.AddDynamic(this, &UHumanPopulationView::DeactivateRegion);
	}

	if (HumanViewer)
	{
		HumanViewer->RemoveFromParent();
		HumanViewer->RemoveFromViewport();
	}

}

void UHumanPopulationView::ActivateRegion(ARegion * newRegion)
{
	if (newRegion != nullptr)
	{
		ActiveRegion = newRegion;

		if (!IsInViewport())
			AddToViewport();
	}
}

void UHumanPopulationView::DeactivateRegion()
{
	ActiveRegion = nullptr;

	if (IsInViewport())
		RemoveFromViewport();

	if (HumanViewer)
		HumanViewer->Hide();
}

void UHumanPopulationView::ActivateHumanView(UHuman * human)
{
	HumanViewer->Show(human);
}
