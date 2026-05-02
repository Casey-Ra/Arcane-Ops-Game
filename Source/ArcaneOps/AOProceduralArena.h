#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AOProceduralArena.generated.h"

UCLASS()
class ARCANEOPS_API AAOProceduralArena : public AActor
{
	GENERATED_BODY()

public:
	AAOProceduralArena();

protected:
	virtual void BeginPlay() override;
};
