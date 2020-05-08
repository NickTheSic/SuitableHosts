// Fill out your copyright notice in the Description page of Project Settings.


#include "MutationComponent.h"

#include "Mutation.h"

// Sets default values for this component's properties
UMutationComponent::UMutationComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

}


void UMutationComponent::Step()
{
	for (auto mutation : Mutations) {
		mutation->Step();
	}
}

// Called when the game starts
void UMutationComponent::BeginPlay()
{
	Super::BeginPlay();

	// Create all of our mutations here?
	
}


// Called every frame
void UMutationComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

