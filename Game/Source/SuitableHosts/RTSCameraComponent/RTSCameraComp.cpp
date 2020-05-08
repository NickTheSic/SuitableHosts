// Fill out your copyright notice in the Description page of Project Settings.


#include "RTSCameraComp.h"
#include "GameFramework/Actor.h"
#include "Components/InputComponent.h"

void URTSCameraComp::Zoom(float val)
{
	if (val == 0) return;

	DistanceFromTarget -= val * SpeedModifier; //Negative since Moving towards the target the distance gets smaller
	HeightFromTarget -= val * SpeedModifier * Ratio;

	bNeedsChange = true;
}

void URTSCameraComp::SmoothRotateRight(float val)
{
	if (val == 0) return;

	CurrentAngle += val * SpeedModifier; //Using the default val so it is smooth movement

	bNeedsChange = true;
}

void URTSCameraComp::JumpRotateRight()
{
	CurrentAngle += -JumpAngle;

	bNeedsChange = true;
}
void URTSCameraComp::JumpRotateLeft()
{
	CurrentAngle -= -JumpAngle;

	bNeedsChange = true;
}

void URTSCameraComp::MoveForward(float val)
{
	if (val == 0) return;

	LookOffset += GetFacingDirection().GetSafeNormal() * val * SpeedModifier;
	LookOffset.Z = 0;

	bNeedsChange = true;
}

void URTSCameraComp::MoveRight(float val)
{
	if (val == 0) return;

	FVector Facing = GetFacingDirection().GetSafeNormal();
	LookOffset += Facing.CrossProduct(Facing, FVector::DownVector) * val * SpeedModifier;
	LookOffset.Z = 0;

	bNeedsChange = true;
}

void URTSCameraComp::Reset()
{
	LookOffset = FVector(0, 0, 0);
	CurrentAngle = 0.0f;
	DistanceFromTarget = 720.0f; //Should make a const
	HeightFromTarget = 300.0f; //Should make Const

	bNeedsChange = true;
}

void URTSCameraComp::SetTargetActor(AActor * target)
{	
	TargetActor = target;
}

AActor * URTSCameraComp::GetTargetActor()
{
	check(TargetActor == nullptr);

	return TargetActor;
}

FVector URTSCameraComp::GetFacingDirection()
{
	if (TargetActor == nullptr)
	{
		return (FVector(0,0,0) + LookOffset) - GetRotatedLocation();
	}

	return (TargetActor->GetActorLocation() + LookOffset)- GetRotatedLocation();
}

FVector URTSCameraComp::GetLookPosition()
{
	if (TargetActor == nullptr)
	{
		return (FVector(0, 0, 0) + LookOffset) - (LookOffset + GetRotatedLocation());
	}

	return (TargetActor->GetActorLocation() + LookOffset) - (LookOffset + GetRotatedLocation());
}

FVector URTSCameraComp::GetRotatedLocation()
{
	float x, y, z;
	x = (DistanceFromTarget * FMath::Cos(CurrentAngle * 0.01745329252)) + LookOffset.X;
	y = (DistanceFromTarget * FMath::Sin(CurrentAngle * 0.01745329252)) + LookOffset.Y;
	z = HeightFromTarget;
	return FVector(x,y,z);
}

void URTSCameraComp::UpdateOwnerPosition(AActor * owner)
{
	if (bNeedsChange == false) return;

	owner->SetActorLocation(GetRotatedLocation() - GetLookPosition());
	owner->SetActorRotation(GetFacingDirection().Rotation());

	bNeedsChange = false;
}

void URTSCameraComp::UpdateOwnerPosition()
{
	if (bNeedsChange == false) return;

	UpdateOwnerPosition(GetOwner());
}

void URTSCameraComp::SetupPlayerInputComponent(UInputComponent * PlayerInputComponent)
{
	//These are the bindings that I setup
	PlayerInputComponent->BindAxis("MoveRight", this, &URTSCameraComp::MoveRight);
	PlayerInputComponent->BindAxis("MoveForward", this, &URTSCameraComp::MoveForward);
	PlayerInputComponent->BindAxis("Zoom", this, &URTSCameraComp::Zoom);

	//This will smoothly rotate the camera
	PlayerInputComponent->BindAxis("Rotate", this, &URTSCameraComp::SmoothRotateRight);

	//These will jump the camera to the next position
	PlayerInputComponent->BindAction("RotateRight", IE_Pressed, this, &URTSCameraComp::JumpRotateRight);
	PlayerInputComponent->BindAction("RotateLeft", IE_Pressed, this, &URTSCameraComp::JumpRotateLeft);
	PlayerInputComponent->BindAction("Reset", IE_Pressed, this, &URTSCameraComp::Reset);
}
