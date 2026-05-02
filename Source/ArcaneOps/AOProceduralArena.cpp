#include "AOProceduralArena.h"

#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "NavigationSystem.h"
#include "TimerManager.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
	void ConfigureBlock(UStaticMeshComponent* Comp, UStaticMesh* Mesh, const FVector& Location, const FVector& Scale)
	{
		Comp->SetStaticMesh(Mesh);
		Comp->SetCollisionProfileName(TEXT("BlockAll"));
		Comp->SetMobility(EComponentMobility::Static);
		Comp->SetRelativeLocation(Location);
		Comp->SetRelativeScale3D(Scale);
	}
}

AAOProceduralArena::AAOProceduralArena()
{
	PrimaryActorTick.bCanEverTick = false;

	USceneComponent* Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	Root->SetMobility(EComponentMobility::Static);
	RootComponent = Root;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
	UStaticMesh* Mesh = CubeMesh.Object;
	if (!Mesh)
	{
		return;
	}

	// 100uu cube: floor 4000x4000, top at Z=0; walls around half-extent 2000.
	UStaticMeshComponent* Floor = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Floor"));
	Floor->SetupAttachment(Root);
	ConfigureBlock(Floor, Mesh, FVector(0.0f, 0.0f, -50.0f), FVector(40.0f, 40.0f, 1.0f));

	auto AddWall = [&](const FName& Name, const FVector& Loc, const FVector& Scale)
	{
		UStaticMeshComponent* Wall = CreateDefaultSubobject<UStaticMeshComponent>(Name);
		Wall->SetupAttachment(Root);
		ConfigureBlock(Wall, Mesh, Loc, Scale);
	};

	AddWall(TEXT("WallNorth"), FVector(0.0f, 2050.0f, 150.0f), FVector(40.0f, 1.0f, 3.0f));
	AddWall(TEXT("WallSouth"), FVector(0.0f, -2050.0f, 150.0f), FVector(40.0f, 1.0f, 3.0f));
	AddWall(TEXT("WallEast"), FVector(2050.0f, 0.0f, 150.0f), FVector(1.0f, 40.0f, 3.0f));
	AddWall(TEXT("WallWest"), FVector(-2050.0f, 0.0f, 150.0f), FVector(1.0f, 40.0f, 3.0f));

	auto AddCover = [&](const FName& Name, const FVector& Loc)
	{
		UStaticMeshComponent* Cover = CreateDefaultSubobject<UStaticMeshComponent>(Name);
		Cover->SetupAttachment(Root);
		ConfigureBlock(Cover, Mesh, Loc, FVector(3.0f, 3.0f, 5.0f));
	};

	AddCover(TEXT("CoverNE"), FVector(750.0f, 750.0f, 250.0f));
	AddCover(TEXT("CoverNW"), FVector(-750.0f, 750.0f, 250.0f));
	AddCover(TEXT("CoverSE"), FVector(750.0f, -750.0f, 250.0f));
	AddCover(TEXT("CoverSW"), FVector(-750.0f, -750.0f, 250.0f));
}

void AAOProceduralArena::BeginPlay()
{
	Super::BeginPlay();

	// Let primitives register, then rebuild nav for MoveTo.
	if (UWorld* World = GetWorld())
	{
		FTimerHandle Handle;
		World->GetTimerManager().SetTimer(
			Handle,
			[this]()
			{
				if (UNavigationSystemV1* NavSys = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld()))
				{
					NavSys->Build();
				}
			},
			0.1f,
			false);
	}
}
