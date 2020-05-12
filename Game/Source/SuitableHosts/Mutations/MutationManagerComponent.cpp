// Fill out your copyright notice in the Description page of Project Settings.


#include "MutationManagerComponent.h"

#include "MutationComponent.h"
#include "UniqueMutations/LongevityMutationComponent.h"

#include "UObject/ConstructorHelpers.h"

// Sets default values for this component's properties
UMutationManagerComponent::UMutationManagerComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	ULongevityMutationComponent* mutation;
	mutation = CreateDefaultSubobject<ULongevityMutationComponent>("LongevityMutation");
	mutation->MutationName = "Longevity";
	mutation->LongevityChange = 5.0f;
	mutation->OwningComponent = this;

	Mutations.Add(mutation);

	//TODO: Initialize our array of Mutations here, I guess?
	//for (auto mutation_bp : MutationBlueprints) {
	//	UMutationComponent* mutation = NewObject<UMutationComponent>(this, mutation_bp->StaticClass(), NAME_None, RF_NoFlags, mutation_bp);
	//	mutation->RegisterComponent();
	//	Mutations.Add(mutation);
	//}
}


UMutationComponent* UMutationManagerComponent::GetMutationByName(FString mutation_name)
{
	for (auto mutation : Mutations) {
		
		if (mutation->GetMutationName() == mutation_name) {
			return mutation;
		}
	}

	return nullptr;
}

bool UMutationManagerComponent::CanMutate()
{
	return bCanMutate;
}

void UMutationManagerComponent::Step(float StepTime)
{
	for (auto mutation : Mutations) {
		mutation->Step(StepTime);
	}
	//GEngine->AddOnScreenDebugMessage(-1, StepTime, FColor::Red, "step");
}

// Called when the game starts
void UMutationManagerComponent::BeginPlay()
{
	Super::BeginPlay();
	GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, "Begin");
}

void UMutationManagerComponent::InitializeComponent()
{
	// Create all of our mutations here?
	//for (auto mutation_bp : MutationBlueprints) {
	//	UMutationComponent* mutation = NewObject<UMutationComponent>(this, mutation_bp->StaticClass(), NAME_None, RF_NoFlags, mutation_bp);
	//	mutation->RegisterComponent();
	//	Mutations.Add(mutation);
	//}

}