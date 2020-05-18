// Fill out your copyright notice in the Description page of Project Settings.


#include "Symbiote.h"

#include "SpeciesComponent.h"

#include "../Base/ObjectPool.h"
#include "../Base/SHGameStateBase.h"
#include "../Level/Human.h"
#include "../Level/SHLevel.h"

#include "Engine/World.h" 

USymbiote::USymbiote()
{
    bIsDead = true;
}

USymbiote::~USymbiote()
{
}

void USymbiote::Step(float StepTime)
{
    //TODO: Check to see if the Symbiote is outside of any of the safe ranges for environmental hazards, and if so, kill it.

    // If we're dead, we shouldn't be updating!
    // Hell, this function shouldn't even be getting called!
    if (bIsDead == false) {

        // if for some reason we wind up here with this being the case, die
        if (ControllingSpecies == nullptr) {
            Die();
            return;
        }

        // If we're Dormant, we die at a quarter of the speed
        RemainingLifespan -= (ControllingSpecies->GetIsDormant() == false ? StepTime / Health : StepTime * 0.25f / Health);


        // If death and spawning happen on the same frame, Spawn anyway.
        if (ControllingSpecies->GetIsDormant() == false) {
            RemainingTimeUntilSpawn -= StepTime / Health;

            if (RemainingTimeUntilSpawn <= 0.0f) {

                USymbiote* offspring = Spawn();

                //TODO: Make sure I actually have enough Symbiotes. Just in case the pool is too small.
                if (offspring != nullptr) {

                    // Initialize stats
                    offspring->Init(ControllingSpecies, HumanHost, ControllingSpecies->GetSymbioteLifespan(), ControllingSpecies->GetBirthRate(), ControllingSpecies->GetHealth());

                    // GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Green, TEXT("A Symbiote has been spawned."));

                    // If the human host has room for more symbiotes, we add a new one
                    bool success = HumanHost->AddSymbiote(offspring);

                    // Reset the Spawning to the current Species-wide BirthRate.
                    RemainingTimeUntilSpawn = ControllingSpecies->GetBirthRate();

                    // This should be the absolute last thing that happens here, because it can kill Symbiotes!
                    if (success == false) {
                        // If the host has no room, we hurt it.
                        HumanHost->SetHealth(HumanHost->GetHealth() - ControllingSpecies->GetToxicity());
                    }

                }
            }
        }
    } // end if bIsDead == false

    if (RemainingLifespan <= 0.0f) {
        Die();
    }
}

//TODO: consider moving all the logic using this into here, because why not?
USymbiote* USymbiote::Spawn()
{
    USymbiote* sym = nullptr;


    // get a symbiote from the pool
    if (SourcePool != nullptr) {
        sym = Cast<USymbiote>(SourcePool->GetObjectFromPool());
    }

    // return the initialized symbiote
    return sym;
}

void USymbiote::Init(USpeciesComponent* species, UHuman* human, float lifespan, float birthrate, float health)
{
    ControllingSpecies = species;
    species->AddSymbioteToPopulation(this);
    HumanHost = human;
    RemainingLifespan = lifespan;
    RemainingTimeUntilSpawn = birthrate;
    Health = health;
    bIsDead = false;
}

// Clear all data for this Symbiote instance and return it to the DeathPool.
void USymbiote::Die()
{
    // GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("A Symbiote has died."));

    ControllingSpecies = nullptr;
    if (HumanHost != nullptr) {
        HumanHost->RemoveSymbiote(this);
    }

    HumanHost = nullptr;
    RemainingLifespan = 0.0f;
    RemainingTimeUntilSpawn = 0.0f;
    Health = 0.0f;

    DeathPool->ReturnObjectToPool(this);
    bIsDead = true;
}