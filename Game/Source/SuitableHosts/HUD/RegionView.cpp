// Fill out your copyright notice in the Description page of Project Settings.


#include "RegionView.h"
#include "../Level/Region.h"
#include "HumanPopulationView.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"

void URegionView::ShowRegionInfo(ARegion * region)
{
	if (region == nullptr) return;

	CurrentRegion = region;

	if (PopulationValue)
	{
		PopulationValue->SetText(FText::FromString(FString::FromInt(region->GetHumanNum())));
	}

	//The rest of the needed region info here

	AddToViewport();

	//Remove it from viewport since it seems to show up anyway
	PopulationViewWidget->DeactivateRegion();
}

void URegionView::ShowPopulation()
{
	if (CurrentRegion == nullptr) return;

	//Population ViewWidget Show here
	if (PopulationViewWidget)
	{
		PopulationViewWidget->ActivateRegion(CurrentRegion);
	}
}

void URegionView::Hide()
{
	if (PopulationViewWidget != nullptr)
		PopulationViewWidget->DeactivateRegion();

	CurrentRegion = nullptr;

	if (IsInViewport())
		RemoveFromViewport();
}

void URegionView::NativeOnInitialized()
{
	if (PopulationBtn)
	{
		PopulationBtn->OnClicked.AddDynamic(this, &URegionView::ShowPopulation);
	}

	if (CloseButton)
	{
		CloseButton->OnClicked.AddDynamic(this, &URegionView::Hide);
	}

	if (PopulationViewWidget)
	{
		PopulationViewWidget->RemoveFromParent();
		PopulationViewWidget->RemoveFromViewport();
	}

}
