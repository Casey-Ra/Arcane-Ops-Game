#include "ArcaneOpsGameMode.h"

#include "AOCombatDirector.h"
#include "AOPlayerCharacter.h"
#include "AOProceduralArena.h"
#include "EngineUtils.h"
#include "Engine/World.h"
#include "GameFramework/PlayerStart.h"

AArcaneOpsGameMode::AArcaneOpsGameMode()
{
	DefaultPawnClass = AAOPlayerCharacter::StaticClass();
}

void AArcaneOpsGameMode::InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage)
{
	Super::InitGame(MapName, Options, ErrorMessage);

	if (!bSpawnProceduralArena)
	{
		return;
	}

	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	bool bHasArena = false;
	for (TActorIterator<AAOProceduralArena> It(World); It; ++It)
	{
		bHasArena = true;
		break;
	}

	if (!bHasArena)
	{
		FActorSpawnParameters Params;
		Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		World->SpawnActor<AAOProceduralArena>(AAOProceduralArena::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator, Params);
	}

	bool bHasPlayerStart = false;
	for (TActorIterator<APlayerStart> It(World); It; ++It)
	{
		bHasPlayerStart = true;
		break;
	}

	if (!bHasPlayerStart)
	{
		FActorSpawnParameters Params;
		Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		World->SpawnActor<APlayerStart>(APlayerStart::StaticClass(), FVector(0.0f, -1500.0f, 96.0f), FRotator(0.0f, 90.0f, 0.0f), Params);
	}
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
