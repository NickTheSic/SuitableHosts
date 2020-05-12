// Fill out your copyright notice in the Description page of Project Settings.


#include "SHPlayerPawn.h"
#include "../RTSCameraComponent/RTSCameraComp.h"

#include "../Species/SpeciesComponent.h"
#include "../Mutations/MutationManagerComponent.h"

#include "UObject/ConstructorHelpers.h"

// Sets default values
ASHPlayerPawn::ASHPlayerPawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	CameraComp = CreateDefaultSubobject<URTSCameraComp>("Camera Component");

	Species = CreateDefaultSubobject<USpeciesComponent>("Species Component");

	// Get the MutationManagerComponent blueprint that we'll be using.
	//static ConstructorHelpers::FClassFinder<UMutationManagerComponent> MutationBPClass(TEXT("/Game/Blueprints/Mutations/BP_MutationManagerComponent"));
	//if (MutationBPClass.Succeeded()) {
	//	MutationManagerComponentClass = MutationBPClass.Class;
	//	MutationManagerComponent = MutationManagerComponentClass->GetDefaultObject<UMutationManagerComponent>();
	//}
	MutationManagerComponent = CreateDefaultSubobject <UMutationManagerComponent>("Mutation Component");

}

void ASHPlayerPawn::Step(float StepTime)
{
	MutationManagerComponent->Step(StepTime);
}

// Called when the game starts or when spawned
void ASHPlayerPawn::BeginPlay()
{
	Super::BeginPlay();
}

void ASHPlayerPawn::PostInitializeComponents()
{
	Super::PostInitializeComponents();
	//MutationManagerComponent->RegisterComponent();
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
