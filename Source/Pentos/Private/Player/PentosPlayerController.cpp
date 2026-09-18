// Copyright Kaan Kirant.


#include "Player/PentosPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "Actors/Props/BaseWorkStation.h"
#include "Character/PentosCharacter.h"
#include "Interaction/InteractInterface.h"
#include "Camera/CameraComponent.h"

APentosPlayerController::APentosPlayerController()
{
	bReplicates = true;
	SetReplicateMovement(false);
}

void APentosPlayerController::PlayerTick(float DeltaTime)
{
	Super::PlayerTick(DeltaTime);
	if (PlayerCharacter)
		PerformTraceLine();
}

void APentosPlayerController::AddMappingContext()
{
	check(PentosContext);
	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	
	check(Subsystem);
	Subsystem->AddMappingContext(PentosContext, 0);
}

void APentosPlayerController::ChangeMappingContext(UInputMappingContext* ContextToRemove, UInputMappingContext* ContextToAdd)
{
	check(PentosContext);
	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	
	check(Subsystem);
	Subsystem->RemoveMappingContext(ContextToRemove);
	Subsystem->AddMappingContext(ContextToAdd, 0);
}

void APentosPlayerController::ClientChangeMappingContext_Implementation(UInputMappingContext* ContextToRemove,
	UInputMappingContext* ContextToAdd)
{
	ChangeMappingContext(ContextToRemove, ContextToAdd);
}

void APentosPlayerController::ChangeDefaultToStation()
{
	if (IsLocalController())
	{
		ChangeMappingContext(PentosContext, PentosStationContext);   // host path, no RPC needed
	}
	else
	{
		ClientChangeMappingContext(PentosContext, PentosStationContext);
	}
}

void APentosPlayerController::ChangeStationToDefault()
{
	if (IsLocalController())
	{
		ChangeMappingContext(PentosStationContext, PentosContext);
	}
	else
	{
		ClientChangeMappingContext(PentosStationContext, PentosContext);
	}
}

void APentosPlayerController::BeginPlay()
{
	Super::BeginPlay();
	if (GetLocalPlayer())
	{
		if (APawn* ControlledPawn = GetPawn<APawn>())
		{
			PlayerCharacter = Cast<APentosCharacter>(ControlledPawn);
		}
		AddMappingContext();
	}
}

void APentosPlayerController::OnRep_Pawn()
{
	Super::OnRep_Pawn();
	if (APawn* ControlledPawn = GetPawn<APawn>())
	{
		PlayerCharacter = Cast<APentosCharacter>(ControlledPawn);
	}
	AddMappingContext();
}

void APentosPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(InputComponent);

	EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &APentosPlayerController::Move);
	EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &APentosPlayerController::Look);
	EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Triggered, this, &APentosPlayerController::TryToInteract);
	
}

void APentosPlayerController::Move(const FInputActionValue& InputActionValue)
{
	const FVector2D InputAxisVector = InputActionValue.Get<FVector2D>();
	const FRotator Rotation = GetControlRotation();
	const FRotator YawRotation(0.f, Rotation.Yaw, 0.f);

	const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector RightDirection = FRotationMatrix(Rotation).GetUnitAxis(EAxis::Y);

	if (APawn* ControlledPawn = GetPawn<APawn>())
	{
		ControlledPawn->AddMovementInput(ForwardDirection, InputAxisVector.Y);
		ControlledPawn->AddMovementInput(RightDirection, InputAxisVector.X);
	}
}

void APentosPlayerController::Look(const FInputActionValue& InputActionValue)
{
	const FVector2D LookingVector = InputActionValue.Get<FVector2D>();
	if (APawn* ControlledPawn = GetPawn<APawn>())
	{
		ControlledPawn->AddControllerYawInput(LookingVector.X);
		ControlledPawn->AddControllerPitchInput(LookingVector.Y);
	}
}

void APentosPlayerController::TryToInteract()
{
	UE_LOG(LogTemp, Warning, TEXT("TryToInteract() called on %s | Authority: %s"),
	*GetName(), HasAuthority() ? TEXT("Server") : TEXT("Client"));
	if (PlayerCharacter->CurrentStation != nullptr)
	{
		AActor* ActorToInteract = Cast<AActor>(PlayerCharacter->CurrentStation);
		ServerInteract(ActorToInteract);
		return;
	}
	if (IsLocalController() && ThisActor)
	{
		if (AActor* ActorToInteract = Cast<AActor>(ThisActor.GetObject()))
		{
			ServerInteract(ActorToInteract);	
		}
	}
}

void APentosPlayerController::ServerInteract_Implementation(AActor* ActorToInteract)
{
	UE_LOG(LogTemp, Warning, TEXT("ServerInteract_Implementation() executed on %s | Authority: %s"),
	*GetName(), HasAuthority() ? TEXT("Server") : TEXT("Client"));
	if (!ActorToInteract) return;
	
	PlayerCharacter = Cast<APentosCharacter>(GetPawn());
	if (!PlayerCharacter) return;

	if (PlayerCharacter->CurrentStation != nullptr)
	{
		PlayerCharacter->CurrentStation->Interact(PlayerCharacter);
		UE_LOG(LogTemp, Warning, TEXT("PlayerCharacter->CurrentStation->Interact executed on %s | Authority: %s"),
		*GetName(), HasAuthority() ? TEXT("Server") : TEXT("Client"));
		return;
	}
	
	if (IInteractInterface* Interactable = Cast<IInteractInterface>(ActorToInteract))
	{
		Interactable->Interact(PlayerCharacter); //Reference for optimization?
	}
}

void APentosPlayerController::PerformTraceLine()
{
	const FVector Start = PlayerCharacter->GetCamera()->GetComponentLocation();
	const FVector End = Start + PlayerCharacter->GetCamera()->GetForwardVector() * 500.f;
	
	FHitResult HitResult;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(PlayerCharacter);
	bool bHit = GetWorld()->LineTraceSingleByChannel(HitResult, Start, End, ECC_Visibility, Params, FCollisionResponseParams());
	if (!bHit || !HitResult.GetActor())
	{
		if (ThisActor)
		{
			ThisActor->UnHighlightActor();
			ThisActor->DeactivateInteractMessage();
		}

		ThisActor = nullptr;
		return;
	}

	if (!HitResult.GetActor()->Implements<UInteractInterface>())
	{
		if (ThisActor)
		{
			ThisActor->UnHighlightActor();
			ThisActor->DeactivateInteractMessage();
		}

		ThisActor = nullptr;
		return;
	}

	LastActor = ThisActor;
	ThisActor.SetObject(HitResult.GetActor());
	ThisActor.SetInterface(Cast<IInteractInterface>(HitResult.GetActor()));
	
	if (LastActor.GetObject() != ThisActor.GetObject())
	{
		if (LastActor)
		{
			LastActor->UnHighlightActor();
			LastActor->DeactivateInteractMessage();
		}
		if (ThisActor)
		{
			ThisActor->HighlightActor();
			ThisActor->ActivateInteractMessage();
		}
	}
}
