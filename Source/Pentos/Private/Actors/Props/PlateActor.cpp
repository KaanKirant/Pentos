// Copyright Kaan Kirant.


#include "Actors/Props/PlateActor.h"

#include "Components/WidgetComponent.h"

APlateActor::APlateActor()
{
	PrimaryActorTick.bCanEverTick = false;
}

void APlateActor::BeginPlay()
{
	Super::BeginPlay();
}

void APlateActor::ActivateInteractMessage()
{
	Super::ActivateInteractMessage();
}

void APlateActor::DeactivateInteractMessage()
{
	Super::DeactivateInteractMessage();
}

void APlateActor::HighlightActor()
{
	Super::HighlightActor();
}

void APlateActor::UnHighlightActor()
{
	Super::UnHighlightActor();
}

void APlateActor::Interact(ACharacter* InteractInstigator)
{
	Super::Interact(InteractInstigator);
}