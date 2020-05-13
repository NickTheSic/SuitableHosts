// Fill out your copyright notice in the Description page of Project Settings.


#include "SHPlayerPawn.h"
#include "../RTSCameraComponent/RTSCameraComp.h"

#include "../Species/SpeciesComponent.h"
#include "../Mutations/MutationManagerComponent.h"

#include "UObject/ConstructorHelpers.h"

	//NB:
	// There is a LOT of commented junk in this class. It comes from experimenting with a bunch of possible solutions to a specific problem:
	// If you create a Blueprint of a component, how can you load it as a component to another object using C++?
	// There is a way of browsing the asset library, which I may explore later, but if you know specifically what the blueprint is,
	// This solution will suffice.

// Sets default values
ASHPlayerPawn::ASHPlayerPawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	CameraComp = CreateDefaultSubobject<URTSCameraComp>("Camera Component");

	Species = CreateDefaultSubobject<USpeciesComponent>("Species Component");


	// Get the MutationManagerComponent blueprint that we'll be using.
	static ConstructorHelpers::FClassFinder<UMutationManagerComponent> MutationBPClass(TEXT("/Game/Blueprints/Mutations/BP_MutationManagerComponent"));

	if (MutationBPClass.Succeeded()) {
		MutationManagerComponentClass = MutationBPClass.Class;
		// MutationManagerComponent = NewObject<UMutationManagerComponent>(this, MutationManagerComponentClass, "Mutation Manager", RF_DefaultSubObject);
		// MutationManagerComponent = CreateDefaultSubobject<UMutationManagerComponent>("Mutation Manager", UMutationManagerComponent::StaticClass(), MutationManagerComponentClass.GetDefaultObject(), true, false, false);
		// MutationManagerComponent->RegisterComponent();
		//MutationManagerComponent = MutationManagerComponentClass->GetDefaultObject<UMutationManagerComponent>();
	}
	/** Utility function for templates below /
	UObject CreateDefaultSubobject(FName SubobjectFName, UClass* ReturnType, UClass* ClassToCreateByDefault, bool bIsRequired, bool bIsTransient); */
	// MutationManagerComponent = CreateDefaultSubobject("Mutation Component", MutationManagerComponentClass);

}

void ASHPlayerPawn::Step(float StepTime)
{
	MutationManagerComponent->Step(StepTime);
}

// Called when the game starts or when spawned
void ASHPlayerPawn::BeginPlay()
{
	Super::BeginPlay();
	//MutationManagerComponent = NewObject<UMutationManagerComponent>(MutationManagerComponentClass);
	//MutationManagerComponent->RegisterComponent();
}

void ASHPlayerPawn::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	// static const FString BPClassPath = TEXT("Blueprint'/Game/Blueprints/Mutations/BP_MutationManagerComponent.BP_MutationManagerComponent_C'");
	// static const FString BPClassPath = TEXT("Blueprint'/Game/Characters/Base/Blueprints/BP_AICharacterBase.BP_AICharacterBase_C'");

	// const TSubclassOf<UActorComponent> BPSubClass = Cast<UClass>(StaticLoadObject(UObject::StaticClass(), nullptr, *BPClassPath));

	// This does not work
	// MutationManagerComponent = MutationManagerComponentClass->GetDefaultObject<UMutationManagerComponent>();
	// MutationManagerComponent->RegisterComponent();

	MutationManagerComponent = NewObject<UMutationManagerComponent>(this, MutationManagerComponentClass, "Mutation Manager");
	MutationManagerComponent->RegisterComponent();

	//if (BPSubClass)
	//{
	//	MutationManagerComponent = NewObject<UMutationManagerComponent>(this, BPSubClass, "Mutation Manager");
	//	MutationManagerComponent->RegisterComponent();
	//}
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
