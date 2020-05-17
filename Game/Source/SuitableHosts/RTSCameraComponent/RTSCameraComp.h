// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Camera/CameraComponent.h"
#include "RTSCameraComp.generated.h"

/**
 * 
 */
UCLASS()
class SUITABLEHOSTS_API URTSCameraComp : public UCameraComponent
{
	GENERATED_BODY()

public:
	//Variables
	UPROPERTY(EditAnywhere, Category = "RTS Camera")
		FVector LookOffset = FVector(0, 0, 0);

	UPROPERTY(EditAnywhere, Category = "RTS Camera")
		float JumpAngle = 45; //The value that we want to move around by

	UPROPERTY(EditAnywhere, Category = "RTS Camera")
		float SpeedModifier = 50;

	UPROPERTY(EditAnywhere, Category = "RTS Camera")
		float DistanceFromTarget = 8000.0f; //Distance from the "Center" of the look area

	UPROPERTY(EditAnywhere, Category = "RTS Camera")
		float CurrentAngle = 0;

	UPROPERTY(EditAnywhere, Category = "RTS Camera")
		float HeightFromTarget = 3500.0f; //An semi arbitrary height so we look down on the level

	UPROPERTY(EditAnywhere, Category = "RTS Camera")
		float MaxAngle = 270.0f;

	UPROPERTY(EditAnywhere, Category = "RTS Camera")
		float MinAngle = 0.0f;

private:
	float Ratio = HeightFromTarget / DistanceFromTarget;

	bool bNeedsChange = true;

protected:
	void BeginPlay() override;

public:
	//Control Methods
	void Zoom(float val);
	void SmoothRotateRight(float val); //Moves smoothly
	void JumpRotateRight(); //Jumps in the direction
	void JumpRotateLeft(); 
	void MoveForward(float val);
	void MoveRight(float val); 
	void Reset();

	void SetLookOffset(FVector pos);

	FVector GetFacingDirection();
	FVector GetLookPosition();
	FVector GetRotatedLocation();

	void UpdateOwnerPosition(AActor* owner);
	void UpdateOwnerPosition();

	void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent);
};
