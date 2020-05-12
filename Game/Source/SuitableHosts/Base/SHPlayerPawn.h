// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "SHPlayerPawn.generated.h"

class USpeciesComponent;
class UMutationManagerComponent;

UCLASS()
class SUITABLEHOSTS_API ASHPlayerPawn : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	ASHPlayerPawn();

	void Step(float StepTime);

	UPROPERTY(VisibleAnywhere, Category = "Player Properties")
		USpeciesComponent* Species;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Player Properties")
		TSubclassOf<UMutationManagerComponent> MutationManagerComponentClass;

	UPROPERTY(VisibleAnywhere, Category = "Player Properties")
		UMutationManagerComponent* MutationManagerComponent;

	UFUNCTION(BlueprintCallable, Category = "Player Functions")
		UMutationManagerComponent* GetMutationManagerComponent() { return MutationManagerComponent; }

	UFUNCTION(BlueprintCallable, Category = "Player Functions")
		USpeciesComponent* GetSpecies() { return Species; }

protected:

	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	virtual void PostInitializeComponents() override;

	UPROPERTY(VisibleAnywhere, Category = "Player Properties")
		class URTSCameraComp* CameraComp = nullptr;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	void SetCameraViewTarget(AActor* target);

};
