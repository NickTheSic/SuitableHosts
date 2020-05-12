// Fill out your copyright notice in the Description page of Project Settings.


#include "SHPlayerPawn.h"
#include "../RTSCameraComponent/RTSCameraComp.h"

#include "../Species/SpeciesComponent.h"
#include "Components/StaticMeshComponent.h"

#include "UObject/ConstructorHelpers.h"

// Sets default values
ASHPlayerPawn::ASHPlayerPawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	CameraComp = CreateDefaultSubobject<URTSCameraComp>("Camera Component");

	// Get the SpeciesComponent blueprint that we'll be using.
	static ConstructorHelpers::FClassFinder<USpeciesComponent> SpeciesBPClass(TEXT("/Game/Blueprints/BP_SpeciesComponent"));
	SpeciesClass = SpeciesBPClass.Class;
}

// Called when the game starts or when spawned
void ASHPlayerPawn::BeginPlay()
{
	Super::BeginPlay();
}

// Called every frame
void ASHPlayerPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	CameraComp->UpdateOwnerPosition(this);

}

// Called to bind functionality to input
void ASHPlayerPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	CameraComp->SetupPlayerInputComponent(PlayerInputComponent);
}

void ASHPlayerPawn::SetCameraViewTarget(AActor * target)
{
	CameraComp->SetLookOffset(target->GetActorLocation());
}
