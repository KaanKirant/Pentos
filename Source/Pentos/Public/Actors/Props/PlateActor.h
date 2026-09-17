// Copyright Kaan Kirant.

#pragma once

#include "CoreMinimal.h"
#include "Actors/Item/Item.h"
#include "GameFramework/Actor.h"
#include "Interaction/InteractInterface.h"
#include "PlateActor.generated.h"

class UWidgetComponent;
class AItem;

UCLASS()
class PENTOS_API APlateActor : public AItem
{
	GENERATED_BODY()
	
public:	
	APlateActor();

	UPROPERTY(EditAnywhere)
	TArray<AItem*> PlateItems;

	UPROPERTY(EditAnywhere)
	bool IsClean = true;

	/** Interact Interface */
	virtual void ActivateInteractMessage() override;
	virtual void DeactivateInteractMessage() override;
	virtual void HighlightActor() override;
	virtual void UnHighlightActor() override;
	virtual void Interact(ACharacter* InteractInstigator) override;
	/** End Interact Interface */
	
protected:
	virtual void BeginPlay() override;
};
