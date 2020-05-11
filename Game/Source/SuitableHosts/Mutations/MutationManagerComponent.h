// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MutationManagerComponent.generated.h"

class UMutationComponent;
class UStaticMeshComponent;

UCLASS(Blueprintable, ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class SUITABLEHOSTS_API UMutationManagerComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UMutationManagerComponent();

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Mutation Properties")
		TArray<TSubclassOf<UMutationComponent>> MutationBlueprints;

	TArray<UMutationComponent*> Mutations;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Mutation Properties")
		TArray<TSubclassOf<UStaticMeshComponent>> Asses;

	UFUNCTION(BlueprintCallable, Category = "Mutation Functions")
		UMutationComponent* GetMutationByName(FString mutation_name);


	void Step(float StepTime);

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
