#include "AOEnemyShooter.h"

#include "AIController.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"

AAOEnemyShooter::AAOEnemyShooter()
{
	PrimaryActorTick.bCanEverTick = false;
	AIControllerClass = AAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
	GetCharacterMovement()->MaxWalkSpeed = 320.0f;
}

void AAOEnemyShooter::BeginPlay()
{
	Super::BeginPlay();

	Health = MaxHealth;
	GetWorldTimerManager().SetTimer(CombatTimerHandle, this, &AAOEnemyShooter::CombatTick, FireInterval, true);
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

void AAOEnemyShooter::CombatTick()
{
	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);
	if (!PlayerPawn)
	{
		return;
	}

	const float DistanceToPlayer = FVector::Dist(GetActorLocation(), PlayerPawn->GetActorLocation());

	if (AAIController* AIController = Cast<AAIController>(GetController()))
	{
		if (DistanceToPlayer > DesiredRange)
		{
			AIController->MoveToActor(PlayerPawn, DesiredRange * 0.8f);
		}
		else
		{
			AIController->StopMovement();
		}
	}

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
}
