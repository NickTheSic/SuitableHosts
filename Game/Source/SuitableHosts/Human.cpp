// Fill out your copyright notice in the Description page of Project Settings.

#include "Human.h"
#include "StaticNamesList.h"

UHuman::UHuman()
{
    PersonName = GenerateName();
    Portrait = nullptr;
    ControllingSpecies = nullptr;
    Job = EJob::Misc;
    Health = FMath::RandRange(0.6f, 1.0f);
    Suspicion = FMath::RandRange(0.0f, 0.8f);
    Susceptibility = FMath::RandRange(0.2f, 0.9f);
    SymbioteCapacity = FMath::RandRange(5, 100);

    float resisterChance = FMath::RandRange(0.0f, 1.0f);
    if (resisterChance > 0.99f) {
        bResister = true;
    }
    /*
    FString PersonName; // Arguably, this could be of type FName, just to make it a little faster, yeah?
    class UTexture* Portrait;
    class ASpecies* ControllingSpecies;
    TEnumAsByte<EJob> Job;
    float Health;
    float Suspicion;
    float Susceptibility;
    uint8 SymbioteCapacity; // NB: uint32 is not supported by Blueprint, but uint8 is, so naturally, 0-255 (which is sufficient for this variable's purposes)
    bool bResister;
    */
}

UHuman::~UHuman()
{
}

void UHuman::Step()
{
}

FString UHuman::GenerateName()
{
    // Ugh, thanks to George Kriger, this is the first name that came to my head...

	FString name = FIRST_NAMES[FMath::Rand() % FIRSTSIZE];
	name.Append(" ");
	name.Append(LAST_NAMES[FMath::Rand() % LASTSIZE]);

    //TODO:
    //Random name generator!
	return name;
    //return "Fred Flintstone";
}
