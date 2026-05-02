#include "AOPlayerCharacter.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "DrawDebugHelpers.h"
#include "Engine/Engine.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/SpringArmComponent.h"
#include "Kismet/GameplayStatics.h"
#include "UObject/ConstructorHelpers.h"

AAOPlayerCharacter::AAOPlayerCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	GetCapsuleComponent()->InitCapsuleSize(42.0f, 96.0f);

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 540.0f, 0.0f);
	GetCharacterMovement()->MaxWalkSpeed = NormalWalkSpeed;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 360.0f;
	CameraBoom->SocketOffset = FVector(0.0f, 70.0f, 65.0f);
	CameraBoom->bUsePawnControlRotation = true;

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));

	PrototypeBody = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PrototypeBody"));
	PrototypeBody->SetupAttachment(RootComponent);
	PrototypeBody->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	PrototypeBody->SetRelativeLocation(FVector(0.0f, 0.0f, 5.0f));
	PrototypeBody->SetRelativeScale3D(FVector(0.55f, 0.35f, 1.55f));

	PrototypeRifle = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PrototypeRifle"));
	PrototypeRifle->SetupAttachment(RootComponent);
	PrototypeRifle->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	PrototypeRifle->SetRelativeLocation(FVector(45.0f, 32.0f, 35.0f));
	PrototypeRifle->SetRelativeScale3D(FVector(0.8f, 0.08f, 0.08f));

	if (CubeMesh.Succeeded())
	{
		PrototypeBody->SetStaticMesh(CubeMesh.Object);
		PrototypeRifle->SetStaticMesh(CubeMesh.Object);
	}

	HorizontalRecoilPattern = {0.0f, 0.08f, -0.06f, 0.1f, -0.11f, 0.06f, -0.04f};
}

void AAOPlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	Health = MaxHealth;
	Armor = MaxArmor;
	Focus = MaxFocus;
	AmmoInMagazine = MagazineSize;
}

void AAOPlayerCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	Focus = FMath::Min(MaxFocus, Focus + FocusRegenPerSecond * DeltaSeconds);

	if (bIsAiming && Controller)
	{
		const FRotator ControlYaw(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
		SetActorRotation(ControlYaw);
	}

	UpdateDebugStatus();
}

void AAOPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &AAOPlayerCharacter::MoveForward);
	PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &AAOPlayerCharacter::MoveRight);
	PlayerInputComponent->BindAxis(TEXT("Turn"), this, &AAOPlayerCharacter::Turn);
	PlayerInputComponent->BindAxis(TEXT("LookUp"), this, &AAOPlayerCharacter::LookUp);

	PlayerInputComponent->BindAction(TEXT("Fire"), IE_Pressed, this, &AAOPlayerCharacter::StartFire);
	PlayerInputComponent->BindAction(TEXT("Fire"), IE_Released, this, &AAOPlayerCharacter::StopFire);
	PlayerInputComponent->BindAction(TEXT("Aim"), IE_Pressed, this, &AAOPlayerCharacter::StartAim);
	PlayerInputComponent->BindAction(TEXT("Aim"), IE_Released, this, &AAOPlayerCharacter::StopAim);
	PlayerInputComponent->BindAction(TEXT("Reload"), IE_Pressed, this, &AAOPlayerCharacter::Reload);
	PlayerInputComponent->BindAction(TEXT("WardShield"), IE_Pressed, this, &AAOPlayerCharacter::ActivateWardShield);
	PlayerInputComponent->BindAction(TEXT("PhaseStep"), IE_Pressed, this, &AAOPlayerCharacter::PhaseStep);
	PlayerInputComponent->BindAction(TEXT("Mend"), IE_Pressed, this, &AAOPlayerCharacter::CastMend);
	PlayerInputComponent->BindAction(TEXT("ArcLance"), IE_Pressed, this, &AAOPlayerCharacter::CastArcLance);
}

float AAOPlayerCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	float RemainingDamage = DamageAmount;

	if (bShieldActive && IsDamageFromFront(DamageCauser))
	{
		const float FocusCost = RemainingDamage * ShieldFocusCostPerDamageBlocked;
		if (Focus >= FocusCost)
		{
			Focus -= FocusCost;
			return 0.0f;
		}

		DeactivateWardShield();
	}

	if (Armor > 0.0f)
	{
		const float ArmorDamage = FMath::Min(Armor, RemainingDamage * 0.65f);
		Armor -= ArmorDamage;
		RemainingDamage -= ArmorDamage;
	}

	Health = FMath::Max(0.0f, Health - RemainingDamage);

	if (Health <= 0.0f)
	{
		Die();
	}

	return RemainingDamage;
}

void AAOPlayerCharacter::MoveForward(float Value)
{
	if (Controller && !FMath::IsNearlyZero(Value))
	{
		const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
		AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X), Value);
	}
}

void AAOPlayerCharacter::MoveRight(float Value)
{
	if (Controller && !FMath::IsNearlyZero(Value))
	{
		const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
		AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y), Value);
	}
}

void AAOPlayerCharacter::Turn(float Value)
{
	AddControllerYawInput(Value);
}

void AAOPlayerCharacter::LookUp(float Value)
{
	AddControllerPitchInput(Value);
}

void AAOPlayerCharacter::StartFire()
{
	if (bIsReloading)
	{
		return;
	}

	bIsFiring = true;
	FireShot();
	GetWorldTimerManager().SetTimer(FireTimerHandle, this, &AAOPlayerCharacter::FireShot, FireInterval, true);
}

void AAOPlayerCharacter::StopFire()
{
	bIsFiring = false;
	GetWorldTimerManager().ClearTimer(FireTimerHandle);
	RecoilPatternIndex = 0;
}

void AAOPlayerCharacter::FireShot()
{
	if (bIsReloading || AmmoInMagazine <= 0)
	{
		Reload();
		return;
	}

	AmmoInMagazine--;

	const FVector Start = GetAimOrigin();
	const FVector Direction = GetAimDirection();
	const FVector End = Start + Direction * WeaponRange;

	FHitResult Hit;
	FCollisionQueryParams Params(SCENE_QUERY_STAT(ArcaneOpsGunTrace), true, this);

	if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params))
	{
		AActor* HitActor = Hit.GetActor();
		if (HitActor)
		{
			UGameplayStatics::ApplyPointDamage(HitActor, RifleDamage, Direction, Hit, GetController(), this, nullptr);
			AddUltimateCharge(RifleDamage * 0.18f);
		}
	}

	DrawDebugLine(GetWorld(), Start, Hit.bBlockingHit ? Hit.ImpactPoint : End, FColor::Yellow, false, 0.08f, 0, 2.0f);

	const float RecoilMultiplier = bIsAiming ? 1.0f : HipRecoilMultiplier;
	const float HorizontalRecoil = HorizontalRecoilPattern.Num() == 0
		? 0.0f
		: HorizontalRecoilPattern[FMath::Min(RecoilPatternIndex, HorizontalRecoilPattern.Num() - 1)];

	AddControllerPitchInput(-VerticalRecoilPerShot * RecoilMultiplier);
	AddControllerYawInput(HorizontalRecoil * RecoilMultiplier);
	RecoilPatternIndex++;
}

void AAOPlayerCharacter::Reload()
{
	if (bIsReloading || AmmoInMagazine >= MagazineSize)
	{
		return;
	}

	bIsReloading = true;
	GetWorldTimerManager().SetTimer(ReloadTimerHandle, this, &AAOPlayerCharacter::FinishReload, ReloadDuration, false);
}

void AAOPlayerCharacter::FinishReload()
{
	AmmoInMagazine = MagazineSize;
	bIsReloading = false;
}

void AAOPlayerCharacter::StartAim()
{
	bIsAiming = true;
	GetCharacterMovement()->bOrientRotationToMovement = false;
	GetCharacterMovement()->MaxWalkSpeed = AimWalkSpeed;
}

void AAOPlayerCharacter::StopAim()
{
	bIsAiming = false;
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->MaxWalkSpeed = NormalWalkSpeed;
}

void AAOPlayerCharacter::ActivateWardShield()
{
	if (bShieldActive || !IsReady(LastShieldTime, ShieldCooldown) || Focus < ShieldFocusCost)
	{
		return;
	}

	Focus -= ShieldFocusCost;
	LastShieldTime = GetWorld()->GetTimeSeconds();
	bShieldActive = true;
	GetWorldTimerManager().SetTimer(ShieldTimerHandle, this, &AAOPlayerCharacter::DeactivateWardShield, ShieldDuration, false);
}

void AAOPlayerCharacter::DeactivateWardShield()
{
	bShieldActive = false;
	GetWorldTimerManager().ClearTimer(ShieldTimerHandle);
}

void AAOPlayerCharacter::PhaseStep()
{
	if (!IsReady(LastPhaseStepTime, PhaseStepCooldown) || Focus < PhaseStepFocusCost)
	{
		return;
	}

	Focus -= PhaseStepFocusCost;
	LastPhaseStepTime = GetWorld()->GetTimeSeconds();

	FVector StepDirection = GetAimDirection();
	StepDirection.Z = 0.0f;
	StepDirection.Normalize();

	const FVector TargetLocation = GetActorLocation() + StepDirection * PhaseStepDistance;
	SetActorLocation(TargetLocation, true);
}

void AAOPlayerCharacter::CastMend()
{
	if (!IsReady(LastMendTime, MendCooldown) || Focus < MendFocusCost || Health >= MaxHealth)
	{
		return;
	}

	Focus -= MendFocusCost;
	LastMendTime = GetWorld()->GetTimeSeconds();
	RemainingMendTicks = MendTickCount;
	GetWorldTimerManager().SetTimer(MendTimerHandle, this, &AAOPlayerCharacter::ApplyMendTick, 0.35f, true);
}

void AAOPlayerCharacter::ApplyMendTick()
{
	Health = FMath::Min(MaxHealth, Health + MendHealthPerTick);
	RemainingMendTicks--;

	if (RemainingMendTicks <= 0 || Health >= MaxHealth)
	{
		GetWorldTimerManager().ClearTimer(MendTimerHandle);
	}
}

void AAOPlayerCharacter::CastArcLance()
{
	if (UltimateCharge < MaxUltimateCharge)
	{
		return;
	}

	UltimateCharge = 0.0f;

	const FVector Start = GetAimOrigin();
	const FVector Direction = GetAimDirection();
	const FVector End = Start + Direction * ArcLanceRange;

	TArray<FHitResult> Hits;
	FCollisionShape Shape = FCollisionShape::MakeSphere(ArcLanceRadius);
	FCollisionQueryParams Params(SCENE_QUERY_STAT(ArcaneOpsArcLance), true, this);

	GetWorld()->SweepMultiByChannel(Hits, Start, End, FQuat::Identity, ECC_Visibility, Shape, Params);
	DrawDebugLine(GetWorld(), Start, End, FColor::Cyan, false, 0.2f, 0, 4.0f);

	TSet<AActor*> DamagedActors;
	for (const FHitResult& Hit : Hits)
	{
		AActor* HitActor = Hit.GetActor();
		if (HitActor && !DamagedActors.Contains(HitActor))
		{
			DamagedActors.Add(HitActor);
			UGameplayStatics::ApplyPointDamage(HitActor, ArcLanceDamage, Direction, Hit, GetController(), this, nullptr);
		}
	}
}

void AAOPlayerCharacter::AddUltimateCharge(float Amount)
{
	UltimateCharge = FMath::Min(MaxUltimateCharge, UltimateCharge + Amount);
}

void AAOPlayerCharacter::UpdateDebugStatus() const
{
	if (!GEngine || !IsLocallyControlled())
	{
		return;
	}

	const FString ShieldStatus = bShieldActive ? TEXT("ON") : TEXT("OFF");
	const FString Status = FString::Printf(
		TEXT("HP %.0f/%.0f | Armor %.0f/%.0f | Focus %.0f/%.0f | Ammo %d/%d | Ult %.0f%% | Shield %s"),
		Health,
		MaxHealth,
		Armor,
		MaxArmor,
		Focus,
		MaxFocus,
		AmmoInMagazine,
		MagazineSize,
		(UltimateCharge / MaxUltimateCharge) * 100.0f,
		*ShieldStatus);

	GEngine->AddOnScreenDebugMessage(1, 0.0f, FColor::Green, Status);
}

void AAOPlayerCharacter::Die()
{
	StopFire();
	DisableInput(Cast<APlayerController>(GetController()));
}

bool AAOPlayerCharacter::IsReady(float LastUseTime, float Cooldown) const
{
	return GetWorld() && GetWorld()->GetTimeSeconds() - LastUseTime >= Cooldown;
}

bool AAOPlayerCharacter::IsDamageFromFront(AActor* DamageCauser) const
{
	if (!DamageCauser)
	{
		return true;
	}

	const FVector ToCauser = (DamageCauser->GetActorLocation() - GetActorLocation()).GetSafeNormal();
	return FVector::DotProduct(GetActorForwardVector(), ToCauser) > 0.15f;
}

FVector AAOPlayerCharacter::GetAimOrigin() const
{
	return FollowCamera ? FollowCamera->GetComponentLocation() : GetActorLocation();
}

FVector AAOPlayerCharacter::GetAimDirection() const
{
	return FollowCamera ? FollowCamera->GetForwardVector() : GetActorForwardVector();
}
