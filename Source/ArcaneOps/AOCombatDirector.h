#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AOCombatDirector.generated.h"

class AAOEnemyShooter;

UCLASS()
class ARCANEOPS_API AAOCombatDirector : public AActor
{
	GENERATED_BODY()

public:
	AAOCombatDirector();

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY(EditAnywhere, Category = "Wave")
	TSubclassOf<AAOEnemyShooter> EnemyClass;

	UPROPERTY(EditAnywhere, Category = "Wave")
	int32 InitialEnemyCount = 3;

	UPROPERTY(EditAnywhere, Category = "Wave")
	float SpawnRadius = 1400.0f;

	void SpawnInitialWave();
};
