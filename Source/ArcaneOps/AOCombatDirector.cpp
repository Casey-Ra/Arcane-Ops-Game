#include "AOCombatDirector.h"

#include "AOEnemyShooter.h"
#include "Engine/World.h"

AAOCombatDirector::AAOCombatDirector()
{
	PrimaryActorTick.bCanEverTick = false;
	EnemyClass = AAOEnemyShooter::StaticClass();
}

void AAOCombatDirector::BeginPlay()
{
	Super::BeginPlay();
	SpawnInitialWave();
}

void AAOCombatDirector::SpawnInitialWave()
{
	if (!EnemyClass)
	{
		return;
	}

	for (int32 Index = 0; Index < InitialEnemyCount; ++Index)
	{
		const float Angle = (2.0f * PI * Index) / FMath::Max(1, InitialEnemyCount);
		const FVector Offset(FMath::Cos(Angle) * SpawnRadius, FMath::Sin(Angle) * SpawnRadius, 80.0f);
		const FVector SpawnLocation = GetActorLocation() + Offset;
		const FRotator SpawnRotation = (GetActorLocation() - SpawnLocation).Rotation();

		GetWorld()->SpawnActor<AAOEnemyShooter>(EnemyClass, SpawnLocation, SpawnRotation);
	}
}
