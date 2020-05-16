// Fill out your copyright notice in the Description page of Project Settings.


#include "Human.h"

#include "Region.h"
#include "SHLevel.h"
#include "StaticNamesList.h"
#include "../Species/SpeciesComponent.h"
#include "../Species/Symbiote.h"
#include "../Base/SHGameStateBase.h"
#include "Engine/Engine.h"
#include "UObject/ConstructorHelpers.h"
#include "StaticNamesList.h"
#include "Engine/Texture2D.h"

UHuman::UHuman()
{
}

UHuman::~UHuman()
{
}

void UHuman::InitializeHuman(ASHGameStateBase* GameState)
{
    PersonName = GenerateName();

	Portrait = GetSpritePortrait(GameState);

    Job = EJob::Misc;
    Health = GameState->Randomizer.FRandRange(0.6f, 1.0f);
    Suspicion = GameState->Randomizer.FRandRange(0.0f, 0.8f);
    Susceptibility = GameState->Randomizer.FRandRange(0.2f, 0.9f);
    SymbioteCapacity = GameState->Randomizer.RandRange(5, 100);
    bIsDead = false;

    float resisterChance = FMath::RandRange(0.0f, 1.0f);
    if (resisterChance > 0.99f) {
        bResister = true;
    }
}

void UHuman::Step(float StepTime)
{
    // Process all living symbiotes
    for (auto sym : Symbiotes) {
        if (sym != nullptr) {
            sym->Step(StepTime);
        }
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
        // we could use the Infest function for this action.
        // It wouldn't need to be passed through as a command either, because
        // it would happen automatically in a way that should be programmatically correct.
        bIsDead = true;
        return false;
    }
}

void UHuman::RemoveSymbiote(USymbiote* symbiote)
{
    //Find the symbiote in the list and remove it.
    DeadSymbiotes.Add(symbiote);
}

float UHuman::Assess(USpeciesComponent* assessing_species)
{
    // Get an assessment percentage
    float assessment_percentage = 0.0f;
    if (AssessmentData.bIsAssessed == true) assessment_percentage += 0.2f;
    if (AssessmentData.bJobAssessed == true) assessment_percentage += 0.2f;
    if (AssessmentData.bResisterAssessed == true) assessment_percentage += 0.2f;
    if (AssessmentData.bSusceptibilityAssessed == true) assessment_percentage += 0.2f;
    if (AssessmentData.bSuspicionAssessed == true) assessment_percentage += 0.2f;

    if (assessment_percentage == 1.0f) return assessment_percentage;

    // Get the game state so we can access the random stream.
    ASHGameStateBase* gs = GetRegion()->OwningLevel->GetWorld()->GetGameState<ASHGameStateBase>();

    // get a random value from the randomizer
    float random_value = gs->Randomizer.FRandRange(-0.05, 0.15);

    float efficiency = assessing_species->GetEfficiency();
    float species_health = assessing_species->GetHealth();

    float resister_bonus = (bResister ? 0.10f : 0.0f);
    

    // Preliminary assessment, if the Human has not yet been assessed.
    if (AssessmentData.bIsAssessed == false) {
        AssessmentData.bIsAssessed = (efficiency + species_health - Health + random_value) > (1.0f - Susceptibility * 1.5f);

        // If we succeed, we confirm the assessment and add to our success percentage.
        if (AssessmentData.bIsAssessed == true) {
            assessment_percentage += 0.2f;
        }
    }

    // If our base assessment succeeded, we continue to assess other variables
    if(AssessmentData.bIsAssessed == true) {
        // For each variable, we check to see whether or not the assessment has succeeded
        // If not, we perform a few calculations to see if we perform a successful assessment
        // If the assessment succeeds, we added to our assessment percentage.

        // Assess job
        if (AssessmentData.bJobAssessed == false) {
            AssessmentData.bJobAssessed = (efficiency + species_health - Health) > (1.0f - Susceptibility * 1.0f + resister_bonus);

            // If we succeed, we confirm the assessment and add to our success percentage.
            if (AssessmentData.bJobAssessed == true) {
                assessment_percentage += 0.2f;
            }
        }

        // Assess resister
        if (AssessmentData.bResisterAssessed == false) {
            AssessmentData.bResisterAssessed = (efficiency + species_health - Health) > (1.0f - Susceptibility * 0.8f + resister_bonus + random_value);

            // If we succeed, we confirm the assessment and add to our success percentage.
            if (AssessmentData.bResisterAssessed == true) {
                assessment_percentage += 0.2f;
            }
        }

        // Assess susceptibility
        if (AssessmentData.bSusceptibilityAssessed == false) {
            AssessmentData.bSusceptibilityAssessed = (efficiency + species_health - Health + random_value) > (1.0f - Susceptibility * 1.2f + resister_bonus);

            // If we succeed, we confirm the assessment and add to our success percentage.
            if (AssessmentData.bSusceptibilityAssessed == true) {
                assessment_percentage += 0.2f;
            }
        }

        // Assess suspicion
        if (AssessmentData.bSuspicionAssessed == false) {
            AssessmentData.bSuspicionAssessed = (efficiency + species_health - Health) > (1.0f - Susceptibility * 1.0f + resister_bonus);

            // If we succeed, we confirm the assessment and add to our success percentage.
            if (AssessmentData.bSuspicionAssessed == true) {
                assessment_percentage += 0.2f;
            }
        }

    }

    // In case of odd results, clamp between 0 and 1.
    FMath::Clamp<float>(assessment_percentage, 0.0f, 1.0f);

    // Return the result of our assessment
    return assessment_percentage;
} // END Assess()


void UHuman::Infest(USymbiote* symbiote)
{
    // check to see if the human is already infested
    // if so, add the symbiote without any effort
    if (Symbiotes.Num() != 0) {
        AddSymbiote(symbiote);
        return;
    }

    // set up a random variable
    float random = 0.0f;

    // set up a resister bonus (also randomized)
    float resisterbonus = 0.15f;

    // get the game state
    ASHGameStateBase* gs = GetWorld()->GetGameState<ASHGameStateBase>();

    // and if we get it, set up a random range
    if (gs != nullptr) {
        random = gs->Randomizer.FRandRange(-0.1, 0.1);
    }

    if (bResister == true && gs != nullptr) {
        resisterbonus += gs->Randomizer.FRandRange(0.01, 0.1);
    }

    //TODO: Make sure this makes sense.
    // otherwise, test for success
    // if success, Add, if not, kill the symbiote.
    bool success = (symbiote->GetControllingSpecies()->GetEfficiency() + random) > (Health - Susceptibility + resisterbonus);

    if (success) {
        AddSymbiote(symbiote);
    }

    return;
}

UTexture2D * UHuman::GetSpritePortrait(ASHGameStateBase* GameState)
{
	FString filename = "Texture2D'/Game/HUD_Elements/HumanProfiles/PNGs/";
	const char* randomFile = ART_NAMES[(int)GameState->Randomizer.FRandRange(0, ARTSIZE)];
	unsigned int Number = (int)GameState->Randomizer.FRandRange(1, 3.9f);
	filename.Append(randomFile);
	filename.Append(FString::FromInt(Number));
	filename.Append(".");
	filename.Append(randomFile); //Needed since this makes the full filename
	filename.Append(FString::FromInt(Number));
	filename.Append("'");
	UTexture2D* sprite = Cast< UTexture2D>(StaticLoadObject(UTexture2D::StaticClass(), NULL, *filename));

	return sprite;
}

FString UHuman::GenerateName()
{
	// Find a first name from the static list, then append a last name to it.
	FString name = FIRST_NAMES[FMath::Rand() % FIRSTSIZE];
	name.Append(" ");
	name.Append(LAST_NAMES[FMath::Rand() % LASTSIZE]);

	return name;
}
