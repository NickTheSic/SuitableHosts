// Fill out your copyright notice in the Description page of Project Settings.


#include "GrowthRateMutationComponent.h"

#include "../MutationManagerComponent.h"
#include "../../Species/SpeciesComponent.h"
#include "../../Base/SHPlayerPawn.h"

void UGrowthRateMutationComponent::FinishEnable()
{
    Super::FinishEnable();

    ASHPlayerPawn* player = Cast<ASHPlayerPawn>(OwningComponent->GetOwner());
    USpeciesComponent* species = player->GetSpecies();

	//TODO: Growth Rate!
    species->SetSymbioteLifespan(species->GetSymbioteLifespan() + GrowthRateChange);
}

void UGrowthRateMutationComponent::FinishDisable()
{
    Super::FinishDisable();

    ASHPlayerPawn* player = Cast<ASHPlayerPawn>(OwningComponent->GetOwner());
    USpeciesComponent* species = player->GetSpecies();

	//TODO: Growth Rate!
    species->SetSymbioteLifespan(species->GetSymbioteLifespan() - GrowthRateChange);
}
