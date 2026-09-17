// Copyright Kaan Kirant.


#include "Actors/Item/Item.h"

#include "Actors/Props/PlateActor.h"
#include "Character/PentosCharacter.h"
#include "Components/WidgetComponent.h"
#include "Net/UnrealNetwork.h"
#include "Pentos/Pentos.h"

AItem::AItem()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;
	SetReplicateMovement(true);
	ItemStaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	SetRootComponent(ItemStaticMesh);
	ItemStaticMesh->SetRenderCustomDepth(false);
	ItemStaticMesh->SetIsReplicated(true);
	ItemStaticMesh->SetMobility(EComponentMobility::Movable);

	InteractWidget = CreateDefaultSubobject<UWidgetComponent>("InteractWidget");
	InteractWidget->SetupAttachment(GetRootComponent());
	InteractWidget->SetVisibility(false);
}

void AItem::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AItem, IsPicked);
	DOREPLIFETIME(AItem, AttachedCharacter);
}

void AItem::BeginPlay()
{
	Super::BeginPlay();
}

void AItem::OnRep_AttachedActor()
{
	if (AttachedActor)
	{
		APlateActor* Plate = Cast<APlateActor>(AttachedActor);
		UE_LOG(LogTemp, Warning, TEXT("Client attaching apple to %s"), *AttachedActor->GetName());

		// Attach locally on client side (no physics or movement replication needed)
		FAttachmentTransformRules TransformRules(EAttachmentRule::SnapToTarget, false);
		AttachToComponent(Plate->ItemStaticMesh, TransformRules, FName("PlateTop"));

		SetReplicateMovement(false);
		ItemStaticMesh->SetCollisionResponseToAllChannels(ECR_Ignore);
		ItemStaticMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);	
		ItemStaticMesh->SetSimulatePhysics(false);
	}
}

void AItem::OnRep_AttachedCharacter()
{
	if (AttachedCharacter)
	{
		UE_LOG(LogTemp, Warning, TEXT("Client attaching apple to %s"), *AttachedCharacter->GetName());

		// Attach locally on client side (no physics or movement replication needed)
		FAttachmentTransformRules TransformRules(EAttachmentRule::SnapToTarget, false);
		AttachToComponent(AttachedCharacter->GetMesh(), TransformRules, FName("RightHandSocket"));

		SetReplicateMovement(false);
		ItemStaticMesh->SetCollisionResponseToAllChannels(ECR_Ignore);
		ItemStaticMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);	
		ItemStaticMesh->SetSimulatePhysics(false);
	}
}

void AItem::ActivateInteractMessage()
{
	if (IsPicked) return;
	if (InteractWidget)
		InteractWidget->SetVisibility(true);
}

void AItem::DeactivateInteractMessage()
{
	if (IsPicked) return;
	if (InteractWidget)
		InteractWidget->SetVisibility(false);
}

void AItem::HighlightActor()
{
	if (IsPicked) return;
	ItemStaticMesh->SetRenderCustomDepth(true);
	ItemStaticMesh->SetCustomDepthStencilValue(CUSTOM_DEPTH_RED);
}

void AItem::UnHighlightActor()
{
	if (IsPicked) return;
	ItemStaticMesh->SetRenderCustomDepth(false);
}

void AItem::Interact(ACharacter* InteractInstigator)
{
	if (!HasAuthority()) return;
	if (APentosCharacter* PlayerCharacter = Cast<APentosCharacter>(InteractInstigator))
	{
		if (APlateActor* PlayerPlate = Cast<APlateActor>(PlayerCharacter->CarriedItem))
		{
			UnHighlightActor();
			DeactivateInteractMessage();
			
			IsPicked = true;
			PlayerCharacter->CarriedItem = PlayerPlate;
			SetOwner(PlayerPlate);
			SetInstigator(PlayerCharacter);

			ItemStaticMesh->SetCollisionResponseToAllChannels(ECR_Ignore);
			ItemStaticMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);	
			ItemStaticMesh->SetSimulatePhysics(false);
			
			FAttachmentTransformRules TransformRules{ EAttachmentRule::SnapToTarget,false };
			AttachToComponent(PlayerPlate->ItemStaticMesh, TransformRules, FName("PlateTop"));

			AttachedActor = PlayerPlate;

			SetReplicateMovement(false);

			
			UE_LOG(LogTemp, Warning, TEXT("Apple attached to %s on %s"),
				*PlayerCharacter->GetName(),
				HasAuthority() ? TEXT("Server") : TEXT("Client"));

			return;
		}
		
		if (PlayerCharacter->CarriedItem == nullptr && !IsPicked)
		{
			UnHighlightActor();
			DeactivateInteractMessage();
			
			IsPicked = true;
			PlayerCharacter->CarriedItem = this;
			SetOwner(PlayerCharacter);
			SetInstigator(PlayerCharacter);

			ItemStaticMesh->SetCollisionResponseToAllChannels(ECR_Ignore);
			ItemStaticMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);	
			ItemStaticMesh->SetSimulatePhysics(false);
			
			FAttachmentTransformRules TransformRules{ EAttachmentRule::SnapToTarget,false };
			AttachToComponent(PlayerCharacter->GetMesh(), TransformRules, FName("RightHandSocket"));

			AttachedCharacter = PlayerCharacter;

			SetReplicateMovement(false);

			
			UE_LOG(LogTemp, Warning, TEXT("Apple attached to %s on %s"),
				*PlayerCharacter->GetName(),
				HasAuthority() ? TEXT("Server") : TEXT("Client"));
		}
	}
}