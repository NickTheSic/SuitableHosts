// Fill out your copyright notice in the Description page of Project Settings.


#include "MutationManagerComponent.h"

#include "MutationComponent.h"

// Sets default values for this component's properties
UMutationManagerComponent::UMutationManagerComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	//TODO: Initialize our array of Mutations here, I guess?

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

void UMutationManagerComponent::Step(float StepTime)
{
	for (auto mutation : Mutations) {
		mutation->Step(StepTime);
	}
}

// Called when the game starts
void UMutationManagerComponent::BeginPlay()
{
	Super::BeginPlay();

	// Create all of our mutations here?
	for (auto mutation_bp : MutationBlueprints) {
		UMutationComponent* mutation = NewObject<UMutationComponent>(this, mutation_bp->StaticClass(), NAME_None, RF_NoFlags, mutation_bp);
		mutation->RegisterComponent();
	}
	
}


// Called every frame
void UMutationManagerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

