// Fill out your copyright notice in the Description page of Project Settings.


#include "LongevityMutationComponent.h"

#include "../MutationManagerComponent.h"
#include "../../Species/SpeciesComponent.h"
#include "../../Base/SHPlayerPawn.h"

void ULongevityMutationComponent::FinishEnable()
{
    Super::FinishEnable();

    ASHPlayerPawn* player = Cast<ASHPlayerPawn>(OwningComponent->GetOwner());
    USpeciesComponent* species = player->GetSpecies();

    species->SetSymbioteLifespan(species->GetSymbioteLifespan() + LongevityChange);
}

void ULongevityMutationComponent::FinishDisable()
{
    Super::FinishDisable();

    ASHPlayerPawn* player = Cast<ASHPlayerPawn>(OwningComponent->GetOwner());
    USpeciesComponent* species = player->GetSpecies();

    species->SetSymbioteLifespan(species->GetSymbioteLifespan() - LongevityChange);
}
