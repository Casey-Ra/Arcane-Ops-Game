#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AOEnemyShooter.generated.h"

class UStaticMeshComponent;
class UTextRenderComponent;

UCLASS()
class ARCANEOPS_API AAOEnemyShooter : public ACharacter
{
	GENERATED_BODY()

public:
	AAOEnemyShooter();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;

private:
	UPROPERTY(VisibleAnywhere, Category = "Prototype Visuals")
	UStaticMeshComponent* PrototypeBody;

	UPROPERTY(VisibleAnywhere, Category = "Prototype Visuals")
	UTextRenderComponent* PrototypeLabel;

	UPROPERTY(EditDefaultsOnly, Category = "Stats")
	float MaxHealth = 75.0f;

	UPROPERTY(VisibleAnywhere, Category = "Stats")
	float Health = 75.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	float Damage = 12.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	float FireInterval = 0.75f;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	float Range = 4500.0f;

	UPROPERTY(EditDefaultsOnly, Category = "AI")
	float DesiredRange = 1250.0f;

	FTimerHandle CombatTimerHandle;

	void UpdateMovement();
	void CombatTick();
	void FireAtPlayer(APawn* PlayerPawn);
};
