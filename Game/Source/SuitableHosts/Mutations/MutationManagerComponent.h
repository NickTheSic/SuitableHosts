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

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Mutation Properties")
		TArray<TSubclassOf<UMutationComponent>> MutationBlueprints;

	UPROPERTY(VisibleAnywhere, Category = "Mutations")
		TArray<UMutationComponent*> Mutations;

	UFUNCTION(BlueprintCallable, Category = "Mutation Functions")
		UMutationComponent* GetMutationByName(FString mutation_name);

	UPROPERTY(VisibleAnywhere, Category = "Player Properties")
		bool bCanMutate = true;

	UFUNCTION(BlueprintCallable, Category = "Player Functions|Mutation")
		bool CanMutate();

	void Step(float StepTime);

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	virtual void InitializeComponent() override;
		
};
