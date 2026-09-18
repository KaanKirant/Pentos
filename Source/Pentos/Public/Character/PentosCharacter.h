// Copyright Kaan Kirant.

#pragma once

#include "CoreMinimal.h"
#include "Actors/Order/OrderManager.h"
#include "Character/PentosCharacterBase.h"
#include "PentosCharacter.generated.h"

class ABaseWorkStation;
class USpringArmComponent;
class UCameraComponent;
/**
 * 
 */
UCLASS()
class PENTOS_API APentosCharacter : public APentosCharacterBase
{
	GENERATED_BODY()
public:
	APentosCharacter();
	virtual void BeginPlay() override;
	virtual void PossessedBy(AController* NewController) override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UPROPERTY(BlueprintReadOnly)
	AActor* CarriedItem;
	
	UPROPERTY(VisibleAnywhere)
	TArray<FOrder> OrderList;

	UPROPERTY(VisibleAnywhere, ReplicatedUsing = OnRep_CurrentStation)
	ABaseWorkStation* CurrentStation;
private:
	UPROPERTY(VisibleAnywhere)
	USpringArmComponent* SpringArm;
	
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UCameraComponent> Camera;
	
	UFUNCTION()
	void OnRep_CurrentStation() {} 
public:
	FORCEINLINE UCameraComponent* GetCamera() {return Camera;}
};
