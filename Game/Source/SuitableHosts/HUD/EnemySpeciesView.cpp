// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemySpeciesView.h"
#include "../Species/SpeciesComponent.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/ScrollBox.h"
#include "Components/ProgressBar.h"

void UEnemySpeciesView::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (CloseButton)
	{
		CloseButton->OnClicked.AddDynamic(this, &UEnemySpeciesView::Hide);
	}

}

void UEnemySpeciesView::Hide()
{
	if (IsInViewport())
		RemoveFromViewport();
}

void UEnemySpeciesView::Show(USpeciesComponent* species)
{

	if (species == nullptr) return;
 
	if (Health)
	{
		Health->SetPercent(species->Health);
	}

	if (GrowthRate)
	{
		FString str = "Growth Rate: ";
		str.Append(FString::SanitizeFloat(species->BirthRate));
		GrowthRate->SetText(FText::FromString(str));
	}

	if (LifeSpan)
	{
		FString str = "Life Span: ";
		str.Append(FString::SanitizeFloat(species->SymbioteLifespan));
		LifeSpan->SetText(FText::FromString(str));
	}

	if (Compatibility)
	{
		Compatibility->SetPercent(species->CompatibilityMinimum);
	}

	if (Aggression)
	{
		FString str = "Aggression: ";
		str.Append(FString::SanitizeFloat(species->Aggression));
		Aggression->SetText(FText::FromString(str));
	}

	if (Toxicity)
	{
		FString str = "Toxicity: ";
		str.Append(FString::SanitizeFloat(species->Toxicity));
		Toxicity->SetText(FText::FromString(str));
	}

	if (Dormancy)
	{
		FString str = (species->GetIsDormant()) ? "Is Dormant" : "Not Dormant";
		Dormancy->SetText(FText::FromString(str));
	}

	if (Mutations && Mutations->GetChildrenCount() < 1)
	{
		//for (int i = Mutations->GetChildrenCount(); i < spec; i++)
		UTextBlock* tb = NewObject<UTextBlock>(this, UTextBlock::StaticClass());
		tb->SetText(FText::FromString("No known Mutations"));
		Mutations->AddChild(tb);
	}

	if (Regions && Regions->GetChildrenCount() < 1)
	{
		//for (int i = Regions->GetChildrenCount(); i < species regions; i++)
		UTextBlock* tb = NewObject<UTextBlock>(this, UTextBlock::StaticClass());
		tb->SetText(FText::FromString("Unknown Regions"));
		Regions->AddChild(tb);
	}
	if (!IsInViewport())
		AddToViewport();
}
