// Copyright Kaan Kirant.

#include "Actors/Props/CuttingWorkStation.h"
#include "Camera/CameraComponent.h"
#include "Net/UnrealNetwork.h"
#include "Character/PentosCharacter.h"
#include "Player/PentosPlayerController.h"

ACuttingWorkStation::ACuttingWorkStation()
{
	StationCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("StationCamera"));
	StationCamera->SetupAttachment(RootComponent);

	PlayerStandPoint = CreateDefaultSubobject<USceneComponent>(TEXT("PlayerStandPoint"));
	PlayerStandPoint->SetupAttachment(RootComponent);
}

void ACuttingWorkStation::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ACuttingWorkStation, bIsBeingUsed);
	DOREPLIFETIME(ACuttingWorkStation, OccupyingPlayer);
}

void ACuttingWorkStation::Interact(ACharacter* InteractInstigator)
{
	Super::Interact(InteractInstigator);
	UE_LOG(LogTemp, Warning, TEXT("ACuttingWorkStation::Interact executed on %s | Authority: %s"),
	*GetName(), HasAuthority() ? TEXT("Server") : TEXT("Client"));
	
	if (!HasAuthority()) return;
	APentosCharacter* PC = Cast<APentosCharacter>(InteractInstigator);
	if (!PC) return;
	
	APentosCharacter* OldOccupyingPlayer = OccupyingPlayer;

	if (OccupyingPlayer == PC)        
	{ 
		bIsBeingUsed = false;
		PC->CurrentStation = nullptr;
		SetOccupant(nullptr);
		// RepNotifies are not called on the server automatically.
		OnRep_OccupyingPlayer(OldOccupyingPlayer);
	}
	else if (OccupyingPlayer == nullptr) 
	{ 
		bIsBeingUsed = true;
		PC->CurrentStation = this;
		SetOccupant(PC);
		// Only run the server-side placement when the occupant actually changed.
		OnRep_OccupyingPlayer(OldOccupyingPlayer);
	}
}

void ACuttingWorkStation::OnRep_OccupyingPlayer(APentosCharacter* OldOccupyingPlayer)
{
	// Entering — no locality guard: SetViewTargetWithBlend forwards to the
	// remote client itself, and ChangeDefaultToStation now does the same
	// for the mapping context via its own Client RPC.
	if (OccupyingPlayer)
	{
		if (APlayerController* PC = Cast<APlayerController>(OccupyingPlayer->GetController()))
		{
			const FRotator StandRotation = PlayerStandPoint->GetComponentRotation();

			// This function is called by replication on every client.  The server is
			// the only authority allowed to place the replicated character; otherwise
			// an autonomous proxy can fight its movement prediction with this teleport.
			if (HasAuthority())
			{
				OccupyingPlayer->TeleportTo(PlayerStandPoint->GetComponentLocation(), StandRotation);
				OccupyingPlayer->SetActorRotation(StandRotation);
				OccupyingPlayer->ForceNetUpdate();

				// SetControlRotation on the server does not update a remote player's
				// local controller.  ClientSetRotation keeps the camera/control yaw and
				// the replicated character transform in agreement.
				PC->SetControlRotation(StandRotation);
				PC->ClientSetRotation(StandRotation, true);
			}
			
			PC->SetViewTargetWithBlend(this, 0.5f);

			if (APentosPlayerController* PentosPC = Cast<APentosPlayerController>(PC))
			{
				PentosPC->ChangeDefaultToStation();
			}
			
		}
	}
	else if (OldOccupyingPlayer)
	{
		if (APlayerController* PC = Cast<APlayerController>(OldOccupyingPlayer->GetController()))
		{
			PC->SetViewTargetWithBlend(OldOccupyingPlayer, 0.5f);

			if (APentosPlayerController* PentosPC = Cast<APentosPlayerController>(PC))
			{
				PentosPC->ChangeStationToDefault();
			}
		}
	}
}

void ACuttingWorkStation::SetOccupant(APentosCharacter* PlayerCharacter)
{
	OccupyingPlayer = PlayerCharacter;
}
