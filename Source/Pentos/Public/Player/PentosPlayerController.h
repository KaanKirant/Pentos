// Copyright Kaan Kirant.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "PentosPlayerController.generated.h"

class UInv_HUDWidget;
class UInv_InventoryComponent;
class IInteractInterface;
class APentosCharacter;
class UInputAction;
class UInputMappingContext;
struct FInputActionValue;

/**
 * 
 */
UCLASS()
class PENTOS_API APentosPlayerController : public APlayerController
{
	GENERATED_BODY()
public:
	APentosPlayerController();
	virtual void PlayerTick(float DeltaTime) override;
	
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void ToggleInventory();
	
	void ChangeDefaultToStation();
	void ChangeStationToDefault();
protected:
	virtual void BeginPlay() override;
	virtual void OnRep_Pawn() override;
	virtual void SetupInputComponent() override;
	
	void AddMappingContext();
	void ChangeMappingContext(UInputMappingContext* ContextToRemove, UInputMappingContext* ContextToAdd);
	void PerformTraceLine();
private:
	void PrimaryInteract();
	void CreateHUDWidget();
	void TraceForItem();
	
	TWeakObjectPtr<UInv_InventoryComponent> InventoryComponent;
	
	UPROPERTY(EditAnywhere, Category="Input")
	TObjectPtr<UInputMappingContext> PentosContext;

	UPROPERTY(EditAnywhere, Category="Input")
	TObjectPtr<UInputMappingContext> PentosStationContext;

	UPROPERTY(EditAnywhere, Category="Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditAnywhere, Category="Input")
	TObjectPtr<UInputAction> LookAction;

	//UPROPERTY(EditAnywhere, Category="Input")
	//TObjectPtr<UInputAction> InteractAction;
	
	// From Inventory Plugin
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	TObjectPtr<UInputAction> PrimaryInteractAction;
	
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	TObjectPtr<UInputAction> ToggleInventoryAction;
	
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	TSubclassOf<UInv_HUDWidget> HUDWidgetClass;
	
	UPROPERTY()
	TObjectPtr<UInv_HUDWidget> HUDWidget;
	
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	double TraceLength;
	
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	TEnumAsByte<ECollisionChannel> ItemTraceChannel;
	
	TWeakObjectPtr<AActor> ThisActor;
	TWeakObjectPtr<AActor> LastActor;
	// End

	UPROPERTY(EditAnywhere)
	TObjectPtr<APentosCharacter> PlayerCharacter;

	//TScriptInterface<IInteractInterface> LastActor;
	//TScriptInterface<IInteractInterface> ThisActor;
	
	void Move(const FInputActionValue& InputActionValue);
	void Look(const FInputActionValue& InputActionValue);

	//void TryToInteract();
	
	//UFUNCTION(Server, Reliable)
	//void ServerInteract(AActor* ActorToInteract);
	
	UFUNCTION(Client, Reliable)
	void ClientChangeMappingContext(UInputMappingContext* ContextToRemove, UInputMappingContext* ContextToAdd);
	
};
