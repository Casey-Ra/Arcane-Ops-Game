#include "AOEnemyShooter.h"

#include "AIController.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "DrawDebugHelpers.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "UObject/ConstructorHelpers.h"

AAOEnemyShooter::AAOEnemyShooter()
{
	PrimaryActorTick.bCanEverTick = true;
	AIControllerClass = AAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
	GetCharacterMovement()->MaxWalkSpeed = 320.0f;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));

	PrototypeBody = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PrototypeBody"));
	PrototypeBody->SetupAttachment(RootComponent);
	PrototypeBody->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	PrototypeBody->SetRelativeLocation(FVector(0.0f, 0.0f, 5.0f));
	PrototypeBody->SetRelativeScale3D(FVector(0.5f, 0.5f, 1.4f));

	if (CubeMesh.Succeeded())
	{
		PrototypeBody->SetStaticMesh(CubeMesh.Object);
	}

	PrototypeLabel = CreateDefaultSubobject<UTextRenderComponent>(TEXT("PrototypeLabel"));
	PrototypeLabel->SetupAttachment(RootComponent);
	PrototypeLabel->SetRelativeLocation(FVector(0.0f, 0.0f, 145.0f));
	PrototypeLabel->SetText(FText::FromString(TEXT("ENEMY")));
	PrototypeLabel->SetTextRenderColor(FColor::Red);
	PrototypeLabel->SetHorizontalAlignment(EHTA_Center);
	PrototypeLabel->SetWorldSize(42.0f);
}

void AAOEnemyShooter::BeginPlay()
{
	Super::BeginPlay();

	Health = MaxHealth;
	GetWorldTimerManager().SetTimer(CombatTimerHandle, this, &AAOEnemyShooter::CombatTick, FireInterval, true);
}

void AAOEnemyShooter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	UpdateMovement();
}

float AAOEnemyShooter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	Health = FMath::Max(0.0f, Health - DamageAmount);

	if (Health <= 0.0f)
	{
		Destroy();
	}

	return DamageAmount;
}

void AAOEnemyShooter::UpdateMovement()
{
	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);
	if (!PlayerPawn)
	{
		return;
	}

	const float DistanceToPlayer = FVector::Dist(GetActorLocation(), PlayerPawn->GetActorLocation());

	if (DistanceToPlayer > DesiredRange)
	{
		FVector Direction = PlayerPawn->GetActorLocation() - GetActorLocation();
		Direction.Z = 0.0f;

		if (!Direction.IsNearlyZero())
		{
			const FRotator FacingRotation = Direction.Rotation();
			SetActorRotation(FRotator(0.0f, FacingRotation.Yaw, 0.0f));
			AddMovementInput(Direction.GetSafeNormal());
		}
	}
}

void AAOEnemyShooter::CombatTick()
{
	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);
	if (!PlayerPawn)
	{
		return;
	}

	const float DistanceToPlayer = FVector::Dist(GetActorLocation(), PlayerPawn->GetActorLocation());

	if (DistanceToPlayer <= Range)
	{
		FireAtPlayer(PlayerPawn);
	}
}

void AAOEnemyShooter::FireAtPlayer(APawn* PlayerPawn)
{
	const FVector Start = GetActorLocation() + FVector(0.0f, 0.0f, 75.0f);
	const FVector Target = PlayerPawn->GetActorLocation() + FVector(0.0f, 0.0f, 55.0f);
	const FVector Direction = (Target - Start).GetSafeNormal();
	const FVector End = Start + Direction * Range;

	FHitResult Hit;
	FCollisionQueryParams Params(SCENE_QUERY_STAT(ArcaneOpsEnemyTrace), true, this);

	if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params) && Hit.GetActor() == PlayerPawn)
	{
		UGameplayStatics::ApplyPointDamage(PlayerPawn, Damage, Direction, Hit, GetController(), this, nullptr);
	}

	DrawDebugLine(GetWorld(), Start, Hit.bBlockingHit ? Hit.ImpactPoint : End, FColor::Red, false, 0.12f, 0, 1.5f);
}
