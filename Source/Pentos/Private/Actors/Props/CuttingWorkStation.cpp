// Copyright Kaan Kirant.

#include "Camera/CameraComponent.h"
#include "Character/PentosCharacter.h"
#include "Player/PentosPlayerController.h"
#include "Actors/Props/CuttingWorkStation.h"


ACuttingWorkStation::ACuttingWorkStation()
{
	StationCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("StationCamera"));
	StationCamera->SetupAttachment(RootComponent);

	PlayerStandPoint = CreateDefaultSubobject<USceneComponent>(TEXT("PlayerStandPoint"));
	PlayerStandPoint->SetupAttachment(RootComponent);
}

void ACuttingWorkStation::Interact(ACharacter* InteractInstigator)
{
	Super::Interact(InteractInstigator);
	
	if (APentosCharacter* PlayerCharacter = Cast<APentosCharacter>(InteractInstigator))
	{
		if (APlayerController* PC = Cast<APlayerController>(PlayerCharacter->GetController()))
		{
			if (PlayerCharacter->CurrentStation == this)
			{
				// If the current station the player is at is this than exit.
				PC->SetViewTargetWithBlend(PlayerCharacter, 0.5f);
				bIsBeingUsed = false;
				PlayerCharacter->CurrentStation = nullptr;
				APentosPlayerController* PentosPlayerController = Cast<APentosPlayerController>(PlayerCharacter->GetController());
				PentosPlayerController->ChangeStationToDefault();
			}
			else
			{
				if (!bIsBeingUsed) 
				{
					// 1. ZOOM IN: Switch from Player to the Station's Camera
					// 0.5f is the time it takes to "blend" (smooth move)
					PC->SetViewTargetWithBlend(this, 0.5f);
					bIsBeingUsed = true;
					PlayerCharacter->CurrentStation = this;
					// 2. IMPORTANT: Stop the player from walking away while cutting
					APentosPlayerController* PentosPlayerController = Cast<APentosPlayerController>(PlayerCharacter->GetController());
					PentosPlayerController->ChangeDefaultToStation();
					PlayerCharacter->SetActorLocation(PlayerStandPoint->GetComponentLocation());
					PC->SetControlRotation(PlayerStandPoint->GetComponentRotation());
				}
			}
		}
	}
}
