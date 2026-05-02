#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AOPlayerCharacter.generated.h"

class UCameraComponent;
class USpringArmComponent;
class UStaticMeshComponent;

UCLASS()
class ARCANEOPS_API AAOPlayerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AAOPlayerCharacter();

	virtual void Tick(float DeltaSeconds) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	virtual float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY(VisibleAnywhere, Category = "Camera")
	USpringArmComponent* CameraBoom;

	UPROPERTY(VisibleAnywhere, Category = "Camera")
	UCameraComponent* FollowCamera;

	UPROPERTY(VisibleAnywhere, Category = "Prototype Visuals")
	UStaticMeshComponent* PrototypeBody;

	UPROPERTY(VisibleAnywhere, Category = "Prototype Visuals")
	UStaticMeshComponent* PrototypeRifle;

	UPROPERTY(EditDefaultsOnly, Category = "Stats")
	float MaxHealth = 100.0f;

	UPROPERTY(VisibleAnywhere, Category = "Stats")
	float Health = 100.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Stats")
	float MaxArmor = 50.0f;

	UPROPERTY(VisibleAnywhere, Category = "Stats")
	float Armor = 50.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Magic")
	float MaxFocus = 100.0f;

	UPROPERTY(VisibleAnywhere, Category = "Magic")
	float Focus = 100.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Magic")
	float FocusRegenPerSecond = 16.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Magic")
	float MaxUltimateCharge = 100.0f;

	UPROPERTY(VisibleAnywhere, Category = "Magic")
	float UltimateCharge = 0.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	int32 MagazineSize = 30;

	UPROPERTY(VisibleAnywhere, Category = "Weapon")
	int32 AmmoInMagazine = 30;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	float RifleDamage = 18.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	float FireInterval = 0.095f;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	float ReloadDuration = 1.65f;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	float WeaponRange = 12000.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	float AimWalkSpeed = 280.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	float NormalWalkSpeed = 520.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	float VerticalRecoilPerShot = 0.22f;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	float HipRecoilMultiplier = 1.55f;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	TArray<float> HorizontalRecoilPattern;

	UPROPERTY(EditDefaultsOnly, Category = "Shield")
	float ShieldDuration = 4.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Shield")
	float ShieldCooldown = 8.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Shield")
	float ShieldFocusCost = 28.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Shield")
	float ShieldFocusCostPerDamageBlocked = 0.25f;

	UPROPERTY(EditDefaultsOnly, Category = "Phase Step")
	float PhaseStepDistance = 620.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Phase Step")
	float PhaseStepCooldown = 5.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Phase Step")
	float PhaseStepFocusCost = 22.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Mend")
	float MendCooldown = 12.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Mend")
	float MendFocusCost = 38.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Mend")
	float MendHealthPerTick = 6.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Mend")
	int32 MendTickCount = 5;

	UPROPERTY(EditDefaultsOnly, Category = "Ultimate")
	float ArcLanceDamage = 160.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Ultimate")
	float ArcLanceRadius = 95.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Ultimate")
	float ArcLanceRange = 9000.0f;

	bool bIsAiming = false;
	bool bIsFiring = false;
	bool bIsReloading = false;
	bool bShieldActive = false;
	int32 RecoilPatternIndex = 0;
	int32 RemainingMendTicks = 0;
	float LastShieldTime = -1000.0f;
	float LastPhaseStepTime = -1000.0f;
	float LastMendTime = -1000.0f;

	FTimerHandle FireTimerHandle;
	FTimerHandle ReloadTimerHandle;
	FTimerHandle ShieldTimerHandle;
	FTimerHandle MendTimerHandle;

	void MoveForward(float Value);
	void MoveRight(float Value);
	void Turn(float Value);
	void LookUp(float Value);

	void StartFire();
	void StopFire();
	void FireShot();
	void Reload();
	void FinishReload();
	void StartAim();
	void StopAim();

	void ActivateWardShield();
	void DeactivateWardShield();
	void PhaseStep();
	void CastMend();
	void ApplyMendTick();
	void CastArcLance();

	void AddUltimateCharge(float Amount);
	void UpdateDebugStatus() const;
	void Die();
	bool IsReady(float LastUseTime, float Cooldown) const;
	bool IsDamageFromFront(AActor* DamageCauser) const;
	FVector GetAimOrigin() const;
	FVector GetAimDirection() const;
};
