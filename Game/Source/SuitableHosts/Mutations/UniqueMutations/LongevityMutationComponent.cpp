// Fill out your copyright notice in the Description page of Project Settings.


#include "LongevityMutationComponent.h"

#include "../MutationManagerComponent.h"
#include "../../Species/SpeciesComponent.h"

void ULongevityMutationComponent::FinishEnable()
{
    Super::FinishEnable();

    USpeciesComponent* species = Cast<USpeciesComponent>(OwningComponent->GetOwner());

    species->SetSymbioteLifespan(species->GetSymbioteLifespan() + LongevityChange);
}

void ULongevityMutationComponent::FinishDisable()
{
    Super::FinishDisable();

    USpeciesComponent* species = Cast<USpeciesComponent>(OwningComponent->GetOwner());

    species->SetSymbioteLifespan(species->GetSymbioteLifespan() - LongevityChange);
}
