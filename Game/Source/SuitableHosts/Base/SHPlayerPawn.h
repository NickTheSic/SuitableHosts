// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "SHPlayerPawn.generated.h"

UCLASS()
class SUITABLEHOSTS_API ASHPlayerPawn : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	ASHPlayerPawn();

	class ASpecies* Species;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	class URTSCameraComp* CameraComp = nullptr;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	void SetCameraViewTarget(AActor* target);

};
