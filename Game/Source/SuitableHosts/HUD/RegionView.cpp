// Fill out your copyright notice in the Description page of Project Settings.


#include "RegionView.h"
#include "../Level/Region.h"
#include "HumanPopulationView.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"
#include "../Base/SHPlayerController.h"
#include "../Base/SHPlayerPawn.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/Engine.h"
#include "../Species/SpeciesComponent.h"
#include "EnemySpeciesView.h"

void URegionView::ShowRegionInfo(ARegion * region)
{
	if (region == nullptr) return;

	CurrentRegion = region;

	// Show the outline stencil for the current region.
	CurrentRegion->SetStencil(true);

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

void URegionView::Assess()
{
	lastClickedFunction = 3;
	if (ASHPlayerController* shpc = Cast<ASHPlayerController>(UGameplayStatics::GetPlayerController(GetGameInstance(),0) ))
	{
		if (CurrentRegion)
			shpc->GetPawn<ASHPlayerPawn>()->Assess(CurrentRegion);
	}
}

void URegionView::Infest()
{
	lastClickedFunction = 2;
	if (ASHPlayerController* shpc = Cast<ASHPlayerController>(UGameplayStatics::GetPlayerController(GetGameInstance(),0)))
	{
		if (SelectTargetRegion(shpc))
		{
			if (CurrentRegion && TargetRegion)
			{
				shpc->GetPawn<ASHPlayerPawn>()->Infest(CurrentRegion, TargetRegion);
				//GEngine->AddOnScreenDebugMessage(1, 2, FColor::Green, "NOT Infesting, commented out line");
			}
			shpc->SetSelectingAltTarget(false);
			lastClickedFunction = 0;
		}
	}
}

void URegionView::Absorb()
{
	lastClickedFunction = 1;
	if (ASHPlayerController* shpc = Cast<ASHPlayerController>(UGameplayStatics::GetPlayerController(GetGameInstance(),0)))
	{
		if (SelectTargetRegion(shpc))
		{
			if (CurrentRegion && TargetRegion)
			{
				shpc->GetPawn<ASHPlayerPawn>()->Absorb(CurrentRegion, TargetRegion);
				GEngine->AddOnScreenDebugMessage(1, 2, FColor::Green, "Absorbing");
			}
			shpc->SetSelectingAltTarget(false);
			lastClickedFunction = 0;
		}
	}
}

void URegionView::Examine()
{
	lastClickedFunction = 4;
	if (ASHPlayerController* shpc = Cast<ASHPlayerController>(UGameplayStatics::GetPlayerController(GetGameInstance(), 0)))
	{
		if (CurrentRegion != nullptr)
		{
			shpc->GetPawn<ASHPlayerPawn>()->Examine(CurrentRegion);

			check(CurrentRegion->ControllingSpecies && "The controlling species is null");
			if (CurrentRegion->ControllingSpecies != shpc->GetPlayerSpecies())
			{
				EnemyViewer->Show(CurrentRegion->ControllingSpecies);
			}
		}
	}
}

bool URegionView::SelectTargetRegion(ASHPlayerController* shpc)
{
	//Some how get a mouse click from the player controller
	if (TargetRegion == nullptr)
	{
		shpc->SetSelectingAltTarget(true);
		RemoveFromViewport();
		return false;
	}
	return true;
}

void URegionView::Hide()
{
	if (PopulationViewWidget != nullptr)
		PopulationViewWidget->DeactivateRegion();

	if (EnemyViewer)
	{
		EnemyViewer->Hide();
	}

	// Clear the stencil for the current region.
	if (CurrentRegion != nullptr) {
		CurrentRegion->SetStencil(false);
	}

	CurrentRegion = nullptr;

	if (ASHPlayerController* shpc = Cast<ASHPlayerController>(UGameplayStatics::GetPlayerController(GetGameInstance(), 0)))
	{
		//We want to stop selecting an alt target when we aren't in the menu
		shpc->SetSelectingAltTarget(false);
	}

	lastClickedFunction = 0;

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

	if (AssessBtn)	
		AssessBtn->OnClicked.AddDynamic(this, &URegionView::Assess);

	if (InfestBtn)	
		InfestBtn->OnClicked.AddDynamic(this, &URegionView::Infest);

	if (AbsorbBtn)	
		AbsorbBtn->OnClicked.AddDynamic(this, &URegionView::Absorb);

	if (ExamineBtn)
		ExamineBtn->OnClicked.AddDynamic(this, &URegionView::Examine);

	if (PopulationViewWidget)
	{
		PopulationViewWidget->RemoveFromParent();
		PopulationViewWidget->RemoveFromViewport();
	}

	if (EnemyViewer)
	{
		EnemyViewer->RemoveFromParent();
		EnemyViewer->RemoveFromViewport();
	}

}

void URegionView::CallLastClickedFunction()
{
	if (lastClickedFunction == 0) return;
	else if (lastClickedFunction == 1) Absorb();
	else if (lastClickedFunction == 2) Infest();
	else return;
}
