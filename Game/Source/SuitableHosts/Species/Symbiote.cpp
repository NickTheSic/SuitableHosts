// Fill out your copyright notice in the Description page of Project Settings.


#include "Symbiote.h"

#include "Species.h"
#include "../Level/Human.h"

USymbiote::USymbiote()
{
    RemainingLifespan = 60.0f;
    RemainingTimeUntilSpawn = 55.0f;
}

USymbiote::~USymbiote()
{
}

void USymbiote::Step(float StepTime)
{
    //TODO: Check to see if the Symbiote is outside of any of the safe ranges for environmental hazards, and if so, kill it.

    // If we're Dormant, we die at a quarter of the speed
    RemainingLifespan -= (ControllingSpecies->GetIsDormant() == false ? StepTime / Health : StepTime * 0.25f / Health);

    if (RemainingLifespan <= 0.0f) {
        Die();
    }

    // If death and spawning happen on the same frame, Spawn anyway.
    if (ControllingSpecies->GetIsDormant() == false) {
        RemainingTimeUntilSpawn -= StepTime;

        if (RemainingTimeUntilSpawn <= 0.0f) {
            
             USymbiote* offspring = Spawn();

            // If the human host has room for more symbiotes, we add a new one
            bool success = HumanHost->AddSymbiote(offspring);

            if (success == false) {
                // If the host has no room, we hurt it.
                HumanHost->SetHealth(HumanHost->GetHealth() - ControllingSpecies->GetToxicity());
            }

            // Reset the Spawning to the current Species-wide BirthRate.
            RemainingTimeUntilSpawn = ControllingSpecies->GetBirthRate();
        }
    }
}

USymbiote* USymbiote::Spawn()
{
    ////TODO: Get a symbiote from the pool
    //return SymbiotePool->GetSymbiote();

    return nullptr;
}

void USymbiote::Die()
{
    //TODO: Return to pool
}