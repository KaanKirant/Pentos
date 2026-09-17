// Copyright Kaan Kirant.

#pragma once

#include "CoreMinimal.h"
#include "Components/Image.h"
#include "GameFramework/Actor.h"
#include "Interaction/InteractInterface.h"
#include "Item.generated.h"

class UWidgetComponent;

UCLASS()
class PENTOS_API AItem : public AActor, public IInteractInterface
{
	GENERATED_BODY()
	
public:	
	AItem();
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

	UPROPERTY(VisibleAnywhere)
	UWidgetComponent* InteractWidget;

	/** Interact Interface */
	virtual void ActivateInteractMessage() override;
	virtual void DeactivateInteractMessage() override;
	virtual void HighlightActor() override;
	virtual void UnHighlightActor() override;
	virtual void Interact(ACharacter* InteractInstigator) override;
	/** End Interact Interface */
	
	UPROPERTY(EditAnywhere)
	UStaticMeshComponent* ItemStaticMesh;

	UPROPERTY(EditAnywhere)
	UImage* ItemImage;

	UPROPERTY(EditAnywhere)
	FName ItemName;
protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY(Replicated)
	bool IsPicked = false;

	UPROPERTY(ReplicatedUsing=OnRep_AttachedActor)
	AActor* AttachedActor;

	UFUNCTION()
	void OnRep_AttachedActor();

	UPROPERTY(ReplicatedUsing=OnRep_AttachedCharacter)
	ACharacter* AttachedCharacter;

	UFUNCTION()
	void OnRep_AttachedCharacter();
};
