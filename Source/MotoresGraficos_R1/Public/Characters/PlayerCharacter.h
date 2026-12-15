// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "PlayerCharacter.generated.h"

class UInputMappingContext;
class UInputAction;
struct FInputActionValue;
class UAnimMontage;
class ADoorActor;
class UUserWidget;

UCLASS()
class MOTORESGRAFICOS_R1_API APlayerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	APlayerCharacter();

	void SetCurrentDoor(ADoorActor* Door);
	bool CanUsePortal() const;
	void StartPortalCooldown();

	// Handles damage received by the player.
	virtual float TakeDamage(
		float DamageAmount,
		const FDamageEvent& DamageEvent,
		AController* EventInstigator,
		AActor* DamageCauser) override;

protected:
	virtual void BeginPlay() override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual void Tick(float DeltaTime) override; 

	// Handles character movement relative to the camera direction.
	void Move(const FInputActionValue& Value);

	// Handles camera rotation using mouse input.
	void Look(const FInputActionValue& Value);

	// Starts and stops the shooting animation montage.
	void StartShooting();
	void StopShooting();
	
	// Input mapping context used by the player.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputMappingContext* PlayerMappingContext { nullptr };

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* MoveAction { nullptr };

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* LookAction { nullptr };

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* JumpAction { nullptr };

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* ShootAction { nullptr };

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	UInputAction* InteractAction { nullptr };
	
	// Animation montage played while shooting.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
	UAnimMontage* ShootMontage { nullptr };

	// Horizontal movement speed used by the Animation Blueprint.
	UPROPERTY(BlueprintReadOnly, Category = "Animation")
	float Speed { 0.f };
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Health")
	float MaxHealth = 100.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Health")
	float Health = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon")
	float WeaponDamage = 25.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon")
	float FireRate = 0.15f;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI")
	TSubclassOf<UUserWidget> CrosshairWidgetClass;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI")
	TSubclassOf<UUserWidget> PlayerHUDWidgetClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Portal")
	float PortalCooldown = 0.5f;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon")
	int32 InitialAmmo = 120;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon")
	int32 CurrentAmmo = 120;
	
	UPROPERTY()
	UUserWidget* CrosshairWidget = nullptr;

	UPROPERTY()
	UUserWidget* PlayerHUDWidget = nullptr;
	
	UPROPERTY()
	ADoorActor* CurrentDoor = nullptr;

	bool bIsShooting = false;
	
	bool bCanShoot = true;
	FTimerHandle FireRateTimer;
	
	bool bCanUsePortal = true;
	FTimerHandle PortalCooldownTimer;

	void Interact();
	void ResetFireRate();
};
