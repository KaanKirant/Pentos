// Copyright Kaan Kirant.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interaction/InteractInterface.h"
#include "BaseWorkStation.generated.h"

class UWidgetComponent;

UCLASS()
class PENTOS_API ABaseWorkStation : public AActor, public IInteractInterface
{
	GENERATED_BODY()
	
public:	
	ABaseWorkStation();

	UPROPERTY(EditAnywhere)
	UStaticMeshComponent* StaticMesh;

	UPROPERTY(VisibleAnywhere)
	UWidgetComponent* InteractWidget;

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
