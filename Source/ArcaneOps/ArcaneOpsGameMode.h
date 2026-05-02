#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "ArcaneOpsGameMode.generated.h"

UCLASS()
class ARCANEOPS_API AArcaneOpsGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AArcaneOpsGameMode();

	virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;
	virtual void StartPlay() override;

protected:
	/** Spawns floor/walls/cover at runtime when no arena actor is already in the map. */
	UPROPERTY(EditAnywhere, Category = "Arcane")
	bool bSpawnProceduralArena = true;
};
