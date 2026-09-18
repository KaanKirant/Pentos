// Copyright Kaan Kirant.

#pragma once

#include "CoreMinimal.h"
#include "Actors/Props/BaseWorkStation.h"
#include "CuttingWorkStation.generated.h"

/**
 * 
 */

class APentosCharacter;
UCLASS()
class PENTOS_API ACuttingWorkStation : public ABaseWorkStation
{
	GENERATED_BODY()
public:
	ACuttingWorkStation();
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	
	UPROPERTY(EditAnywhere)
	USceneComponent* PlayerStandPoint;
	
	virtual void Interact(ACharacter* InteractInstigator) override;

private:
	UPROPERTY(VisibleAnywhere)
	class UCameraComponent* StationCamera;
	
	UPROPERTY(ReplicatedUsing = OnRep_OccupyingPlayer)
	TObjectPtr<APentosCharacter> OccupyingPlayer;
	
	UFUNCTION()
	void OnRep_OccupyingPlayer(APentosCharacter* OldOccupyingPlayer);
	
	void SetOccupant(APentosCharacter* PlayerCharacter);
	
	UPROPERTY(Replicated)
	bool bIsBeingUsed = false;
};
