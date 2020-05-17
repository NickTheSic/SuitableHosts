// Fill out your copyright notice in the Description page of Project Settings.


#include "SHPlayerPawn.h"
#include "../RTSCameraComponent/RTSCameraComp.h"

#include "SHGameStateBase.h"
#include "SHPlayerController.h"

#include "../Level/Human.h"
#include "../Level/Region.h"
#include "../Mutations/MutationComponent.h"
#include "../Mutations/MutationManagerComponent.h"
#include "../Species/SpeciesComponent.h"

#include "Blueprint/UserWidget.h" 
#include "UObject/ConstructorHelpers.h"

// Commands
#include "../Commands/AbsorbCommand.h"
#include "../Commands/AssessCommand.h"
#include "../Commands/ExamineCommand.h"
#include "../Commands/InfestCommand.h"
#include "../Commands/StartEnableMutationCommand.h"
#include "../Commands/StartDisableMutationCommand.h"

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


	// Get our mutation manager UI.
	static ConstructorHelpers::FClassFinder<UUserWidget> MutationManagerWidgetBP(TEXT("/Game/UI/MutationManagerW"));

	if (MutationManagerWidgetBP.Succeeded()) {
		MutationManagerWidgetClass = MutationManagerWidgetBP.Class;
	}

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

	if (MutationManagerWidgetClass) {
		MutationManagerWidget = CreateWidget<UUserWidget>(GetGameInstance(), MutationManagerWidgetClass);
	}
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

	PlayerInputComponent->BindAction("Toggle Pause Game", IE_Pressed, GetWorld()->GetGameState<ASHGameStateBase>(), &ASHGameStateBase::TogglePausePlay);
	PlayerInputComponent->BindAction("MutationMenu", IE_Pressed, this, &ASHPlayerPawn::ToggleMutationMenu);

	CameraComp->SetupPlayerInputComponent(PlayerInputComponent);
}

void ASHPlayerPawn::SetCameraViewTarget(AActor * target)
{
	CameraComp->SetLookOffset(target->GetActorLocation());
}

void ASHPlayerPawn::ToggleMutationMenu()
{
	if (MutationManagerWidget->IsInViewport() == false) {
		MutationManagerWidget->AddToViewport();
		GetController<ASHPlayerController>()->GetSHGameState()->PlayState = EPlayState::Paused;
	}
	else {
		MutationManagerWidget->RemoveFromViewport();
		GetController<ASHPlayerController>()->GetSHGameState()->PlayState = EPlayState::Playing;
	}
}

void ASHPlayerPawn::Mutate(UMutationComponent* mutation, bool mutation_is_enabled)
{
	if (GetMutationManagerComponent()->CanMutate() == true) {
		Command* command;

		if (mutation_is_enabled == false) {
			command = new StartEnableMutationCommand(mutation);
		}
		else {
			command = new StartDisableMutationCommand(mutation);
		}
		command->execute(this, GetController<ASHPlayerController>()->GetSHGameState()->GetGameTick());
	}

}

void ASHPlayerPawn::Absorb(ARegion* source_region, ARegion* target_region)
{
	if (target_region->ControllingSpecies != nullptr) {
		Command* command = new AbsorbCommand(source_region, target_region);
		command->execute(this, GetController<ASHPlayerController>()->GetSHGameState()->GetGameTick());
	}
}

void ASHPlayerPawn::PerformAbsorb(ARegion* source_region, ARegion* target_region)
{
	USpeciesComponent* species_to_absorb = target_region->ControllingSpecies;

	if (species_to_absorb != nullptr) {

		ASHPlayerPawn* target_species_owner = Cast<ASHPlayerPawn>(species_to_absorb->GetOwner());

		// NB: The initial compatibility tests should _NOT_ have any randomization.


		// the result we intend to return
		float FinalCompatibility = 0.0f;

		// gives me a base fraction: the default weight of each Mutation for Compatibility.	
		float BaseCompatibilityWeight = 1.0f / target_species_owner->MutationManagerComponent->Mutations.Num();
		
		// loop through each mutation and figure out if our states match; if so, add to our Final Compatibility
		for (auto m : MutationManagerComponent->Mutations) {
			UMutationComponent* target_species_m = target_species_owner->MutationManagerComponent->GetMutationByName(m->MutationName);
			// if opponent has a matching mutation (GetMutationByName()->IsEnabled()) for both:
			if (target_species_m->bIsEnabled == m->bIsEnabled) {
				// Both are enabled.

				// Adjust the compatibility by its weight
				float compatibility_adjustment = BaseCompatibilityWeight * target_species_m->CompatibilityWeight;

				// add it to the final compatibility
				FinalCompatibility += compatibility_adjustment;
			}
		}

		// Check to see if we've reached the Compatibility Minimum.
		if (FinalCompatibility > Species->CompatibilityMinimum) {
			// finish the absorption
			target_region->Absorb(Species);
			return;
		}

		///
		// If we're still here, compare the symbiote counts
		///
		FinalCompatibility += (source_region->GetTotalSymbioteCount() / target_region->GetTotalSymbioteCount()) - 1.0f;
		// the anything over 1 helps the Source

		if (FinalCompatibility > Species->CompatibilityMinimum) {
			target_region->Absorb(Species);
			return;
		}

		///
		// If we're STILL still here, compare efficiencies.
		///
		FinalCompatibility += source_region->ControllingSpecies->GetEfficiency() - target_region->ControllingSpecies->GetEfficiency();

		if (FinalCompatibility > Species->CompatibilityMinimum) {
			target_region->Absorb(Species);
			return;
		}

		// One last shot
		FinalCompatibility += GetWorld()->GetGameState<ASHGameStateBase>()->Randomizer.FRandRange(-0.1f, 0.1f);

		if (FinalCompatibility > Species->CompatibilityMinimum) {
			target_region->Absorb(Species);
			return;
		}

		//TODO: Tell the player the assess has failed.
		// WHAT ARE THE CONSEQUENCES OF FAILURE.

	} // END (species_to_absorb != nullptr)
}

void ASHPlayerPawn::Assess(ARegion* region)
{
	Command* command = new AssessCommand(region);
	command->execute(this, GetController<ASHPlayerController>()->GetSHGameState()->GetGameTick());
}

// TODO: Get rid of this function and tell the command to perform this action directly?
// would mean converting ExecutingObject from a UObject to a PlayerPawn.
void ASHPlayerPawn::PerformAssess(ARegion* region)
{
	// Regions can be reassessed, so this can just happen
	region->Assess(Species);
}

void ASHPlayerPawn::Infest(ARegion* source_region, ARegion* target_region, int count)
{
	if (source_region && target_region) {
		Command* command = new InfestCommand(source_region, target_region, count);
		command->execute(this, GetController<ASHPlayerController>()->GetSHGameState()->GetGameTick());
	}
}

void ASHPlayerPawn::PerformInfest(ARegion* source_region, ARegion* target_region, int count)
{
	// TODO: check to make sure that the region is uncontrolled before infesting! Otherwise, we
	// need to implement some sort of 'failure' command
	if (source_region && target_region) {
		target_region->Infest(source_region->GetAvailableSymbiotes(count));
		target_region->ControllingSpecies = Species;
	}
}

void ASHPlayerPawn::Examine(ARegion* region)
{
	Command* command = new ExamineCommand(region);
	command->execute(this, GetController<ASHPlayerController>()->GetSHGameState()->GetGameTick());
}

// TODO: Similar to Assess: Get rid of this function and tell the command to perform this action directly?
// would mean converting ExecutingObject from a UObject to a PlayerPawn.
void ASHPlayerPawn::PerformExamine(ARegion* region)
{
	region->Examine(Species);
}
