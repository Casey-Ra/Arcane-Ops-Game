#include "ArcaneOpsGameMode.h"

#include "AOCombatDirector.h"
#include "AOPlayerCharacter.h"
#include "EngineUtils.h"
#include "Engine/World.h"

AArcaneOpsGameMode::AArcaneOpsGameMode()
{
	DefaultPawnClass = AAOPlayerCharacter::StaticClass();
}

void AArcaneOpsGameMode::StartPlay()
{
	Super::StartPlay();

	for (TActorIterator<AAOCombatDirector> It(GetWorld()); It; ++It)
	{
		return;
	}

	GetWorld()->SpawnActor<AAOCombatDirector>(AAOCombatDirector::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator);
}
