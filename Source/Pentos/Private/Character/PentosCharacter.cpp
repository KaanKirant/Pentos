// Copyright Kaan Kirant.

#include "Character/PentosCharacter.h"

#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Net/UnrealNetwork.h"
#include "Player/PentosPlayerController.h"
#include "UI/HUD/PentosHUD.h"

APentosCharacter::APentosCharacter()
{
	bReplicates = true;
	SetReplicateMovement(true);
	SetNetUpdateFrequency(100.f);
	SetMinNetUpdateFrequency(33.f);
	
	SpringArm = CreateDefaultSubobject<USpringArmComponent>("SpringArm");
	SpringArm->SetupAttachment(GetMesh(),TEXT("VB head_root"));
	//SpringArm->SetupAttachment(GetMesh());
	SpringArm->TargetArmLength = 0.f;
	SpringArm->bUsePawnControlRotation = true;
	
	Camera = CreateDefaultSubobject<UCameraComponent>("Camera");
	Camera->SetupAttachment(SpringArm);
}

void APentosCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME_CONDITION(APentosCharacter, CurrentStation, COND_OwnerOnly);
}

void APentosCharacter::BeginPlay()
{
	Super::BeginPlay();
}

void APentosCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	if (const APentosPlayerController* AuraPlayerController = Cast<APentosPlayerController>(GetController()))
	{
		if (APentosHUD* AuraHUD = Cast<APentosHUD>(AuraPlayerController->GetHUD()))
		{
			AuraHUD->InitOverlay();
		}
	}
}