// Fill out your copyright notice in the Description page of Project Settings.


#include "SensitivityMutationComponent.h"

#include "../MutationManagerComponent.h"
#include "../../Species/SpeciesComponent.h"
#include "../../Base/SHPlayerPawn.h"

void USensitivityMutationComponent::FinishEnable()
{
    Super::FinishEnable();

    ASHPlayerPawn* player = Cast<ASHPlayerPawn>(OwningComponent->GetOwner());
    USpeciesComponent* species = player->GetSpecies();

    //TODO: This
    //species->SetSymbioteLifespan(species->GetSymbioteLifespan() + LongevityChange);
}

void USensitivityMutationComponent::FinishDisable()
{
    Super::FinishDisable();

    ASHPlayerPawn* player = Cast<ASHPlayerPawn>(OwningComponent->GetOwner());
    USpeciesComponent* species = player->GetSpecies();

    //TODO: This
    //species->SetSymbioteLifespan(species->GetSymbioteLifespan() - LongevityChange);
}
