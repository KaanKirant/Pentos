// Copyright Kaan Kirant.

#pragma once

#include "CoreMinimal.h"
#include "Actors/Props/BaseWorkStation.h"
#include "CuttingWorkStation.generated.h"

/**
 * 
 */
UCLASS()
class PENTOS_API ACuttingWorkStation : public ABaseWorkStation
{
	GENERATED_BODY()
public:
	ACuttingWorkStation();
	
	UPROPERTY(EditAnywhere)
	USceneComponent* PlayerStandPoint;
	
	virtual void Interact(ACharacter* InteractInstigator) override;

private:
	UPROPERTY(VisibleAnywhere)
	class UCameraComponent* StationCamera;

	bool bIsBeingUsed = false;
};
