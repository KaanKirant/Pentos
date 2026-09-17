// Copyright Kaan Kirant.


#include "Components/WidgetComponent.h"
#include "Pentos/Pentos.h"
#include "Actors/Props/BaseWorkStation.h"

// Sets default values
ABaseWorkStation::ABaseWorkStation()
{
	PrimaryActorTick.bCanEverTick = false;
	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	SetRootComponent(StaticMesh);

	InteractWidget = CreateDefaultSubobject<UWidgetComponent>("InteractWidget");
	InteractWidget->SetupAttachment(GetRootComponent());
	InteractWidget->SetVisibility(false);
}

void ABaseWorkStation::BeginPlay()
{
	Super::BeginPlay();
	
}

void ABaseWorkStation::ActivateInteractMessage()
{
	if (InteractWidget)
		InteractWidget->SetVisibility(true);
}

void ABaseWorkStation::DeactivateInteractMessage()
{
	if (InteractWidget)
		InteractWidget->SetVisibility(false);
}

void ABaseWorkStation::HighlightActor()
{
	StaticMesh->SetRenderCustomDepth(true);
	StaticMesh->SetCustomDepthStencilValue(CUSTOM_DEPTH_RED);
}

void ABaseWorkStation::UnHighlightActor()
{
	StaticMesh->SetRenderCustomDepth(false);
}

void ABaseWorkStation::Interact(ACharacter* InteractInstigator)
{
	
}