// Fill out your copyright notice in the Description page of Project Settings.


#include "Human.h"

#include "Region.h"
#include "SHLevel.h"
#include "StaticNamesList.h"
#include "../Species/SpeciesComponent.h"
#include "../Species/Symbiote.h"
#include "../Base/SHGameStateBase.h"
#include "Engine/Engine.h"

UHuman::UHuman()
{
    ASHGameStateBase* gs = Cast<ASHGameStateBase>(GetWorld()->GetAuthGameMode()->GameState);

    //TODO: Move this all to an init function.
    PersonName = GenerateName();
    Portrait = nullptr;
    Job = EJob::Misc;
    Health = 1.0f; //FMath::RandRange(0.6f, 1.0f);
    Suspicion = gs->GetRandomizer().FRandRange(0.0f, 0.8f);
    Susceptibility = gs->GetRandomizer().FRandRange(0.2f, 0.9f);
    SymbioteCapacity = 40; // FMath::RandRange(5, 100);
    bIsDead = false;

    float resisterChance = FMath::RandRange(0.0f, 1.0f);
    if (resisterChance > 0.99f) {
        bResister = true;
    }
}

UHuman::~UHuman()
{
}

void UHuman::Step(float StepTime)
{
    // Process all living symbiotes
    for (auto sym : Symbiotes) {
        sym->Step(StepTime);
    }

    // Remove all dead symbiotes
    for (auto sym : DeadSymbiotes) {
        Symbiotes.Remove(sym);
    }

    DeadSymbiotes.Empty();

    // Add all newly spawned Symbiotes.
    for (auto sym : SpawnedSymbiotes) {
        Symbiotes.Add(sym);
    }

    SpawnedSymbiotes.Empty();

    // GEngine->AddOnScreenDebugMessage(-1, StepTime, FColor::Red, GetPersonName() + " has " + FString::FromInt((int32)Symbiotes.Num()) + " symbiotes.");

    // Lastly, if the human has been killed, we process it.
    if (bIsDead == true) {
        Die();
    }

}

void UHuman::Die()
{
    // Kill all the symbiotes living inside this human.
    for (auto sym : Symbiotes) {
        sym->Die();
    }

    // Kill all newly spawned Symbiotes.
    for (auto sym : SpawnedSymbiotes) {
        sym->Die();
    }

    Region->AddDeadHuman(this);

    // Kill the human
    GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, GetPersonName() + " has died.");
}

void UHuman::SetHealth(float value)
{
    Health = value;
    if (Health <= 0.0f) {

        bIsDead = true;
    }
}

bool UHuman::AddSymbiote(USymbiote* symbiote)
{
    if (Symbiotes.Num() + SpawnedSymbiotes.Num() < SymbioteCapacity) {
        SpawnedSymbiotes.Add(symbiote);
        return true;
    }
    else {
        // TODO: Instead of killing the person, check the rest of the region
        // If a human has not been infested, give it half the symbiotes in this human
        // If all humans have been infested, THEN kill this human
        bIsDead = true;
        return false;
    }
}

void UHuman::RemoveSymbiote(USymbiote* symbiote)
{
    //Find the symbiote in the list and remove it.
    DeadSymbiotes.Add(symbiote);
}

void UHuman::Assess(USpeciesComponent* assessing_species)
{
    // Get the game state so we can access the random stream.
    ASHGameStateBase* gs = Cast<ASHGameStateBase>(GetWorld()->GetAuthGameMode()->GameState);

    //TODO: This!
    // bool primary_assessment;

    // relevant variables for assessment success:
    // species efficiency
    // species 'influence'
    // human health
    // human susceptibility
    
    // relevant variables for side effects:
    // human suspicion
    // species detectability
}

FString UHuman::GenerateName()
{
	// Find a first name from the static list, then append a last name to it.
	FString name = FIRST_NAMES[FMath::Rand() % FIRSTSIZE];
	name.Append(" ");
	name.Append(LAST_NAMES[FMath::Rand() % LASTSIZE]);

	return name;
}
