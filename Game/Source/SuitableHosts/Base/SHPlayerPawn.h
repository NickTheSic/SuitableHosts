// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "SHPlayerPawn.generated.h"

class USpeciesComponent;
class UMutationComponent;
class UMutationManagerComponent;
class UUserWidget;
class ARegion;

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

	UPROPERTY(EditAnywhere, Category = "Player Properties")
		UMutationManagerComponent* MutationManagerComponent;

	UUserWidget* MutationManagerWidget;

	TSubclassOf<UUserWidget> MutationManagerWidgetClass;

	UFUNCTION(BlueprintCallable, Category = "Player Functions")
		UMutationManagerComponent* GetMutationManagerComponent() { return MutationManagerComponent; }

	UFUNCTION(BlueprintCallable, Category = "Player Functions")
		USpeciesComponent* GetSpecies() { return Species; }

protected:

	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	virtual void PostInitializeComponents() override;

	UPROPERTY(EditAnywhere, Category = "Player Properties")
		class URTSCameraComp* CameraComp = nullptr;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	void SetCameraViewTarget(AActor* target);

	void ToggleMutationMenu();

	/////////////////////
	// Player Commands
	//////////////////

	UFUNCTION(BlueprintCallable, Category = "Player Functions|Mutation")
		void Mutate(UMutationComponent* mutation, bool mutation_is_enabled);

	UFUNCTION(BlueprintCallable, Category = "Player Functions|Absorb")
		void Absorb(ARegion* source_region, ARegion* target_region);

	// The actual execution of Absorb, to be called by the AbsorbCommand
	void PerformAbsorb(ARegion* source_region, ARegion* target_region);

	UFUNCTION(BlueprintCallable, Category = "Player Functions|Absorb")
		void Assess(ARegion* region);

	// The actual execution of Assess, to be called by the AssessCommand
	void PerformAssess(ARegion* region);

	UFUNCTION(BlueprintCallable, Category = "Player Functions|Absorb")
		void Infest(ARegion* source_region, ARegion* target_region, int count = 0);

	// The actual execution of Infest, to be called by the InfestCommand
	void PerformInfest(ARegion* source_region, ARegion* target_region, int count = 0);

	void Examine(ARegion* region);

	// The actual execution of Examine, to be called by the ExamineCommand
	void PerformExamine(ARegion* region);

};
