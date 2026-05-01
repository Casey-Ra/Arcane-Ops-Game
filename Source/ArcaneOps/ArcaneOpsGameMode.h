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

	virtual void StartPlay() override;
};
