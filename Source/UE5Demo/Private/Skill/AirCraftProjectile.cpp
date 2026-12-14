#include "Skill/AirCraftProjectile.h"

#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "TimerManager.h"

AAirCraftProjectile::AAirCraftProjectile()
{
	PrimaryActorTick.bCanEverTick = true;

	GetCapsuleComponent()->InitCapsuleSize(20.f, 20.f);
	GetCapsuleComponent()->SetCollisionProfileName(TEXT("Pawn"));
	GetCapsuleComponent()->SetNotifyRigidBodyCollision(true);

	VisualMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("VisualMesh"));
	VisualMesh->SetupAttachment(GetCapsuleComponent());
	VisualMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	VisualMesh->SetSimulatePhysics(false);
	VisualMesh->SetRelativeLocation(FVector(0.f, 0.f, -20.f));
	VisualMesh->SetRelativeScale3D(FVector(0.4f));

	static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereObj(
		TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	if (SphereObj.Succeeded())
	{
		VisualMesh->SetStaticMesh(SphereObj.Object);
	}

	if (UCharacterMovementComponent* CMC = GetCharacterMovement())
	{
		CMC->DefaultLandMovementMode = MOVE_Flying;
		CMC->SetMovementMode(MOVE_Flying);
		CMC->GravityScale = 0.f;
		CMC->bOrientRotationToMovement = true;
		CMC->RotationRate = FRotator(0.f, 360.f, 0.f);
		CMC->MaxWalkSpeed = Speed;
	}

	AutoPossessAI = EAutoPossessAI::Disabled;
}

void AAirCraftProjectile::BeginPlay()
{
	Super::BeginPlay();

	CachedOwner = GetOwner();

	GetWorldTimerManager().SetTimer(
		LifeTimer, this, &AAirCraftProjectile::OnLifetimeExpired, LifeTime, false);
}

void AAirCraftProjectile::InitDirection(const FVector& InDir)
{
	FVector Dir = InDir;
	Dir.Z = 0.f;
	Dir = Dir.GetSafeNormal();

	if (!Dir.IsNearlyZero())
	{
		FlyDir = Dir;
		SetActorRotation(Dir.Rotation());
	}
}

void AAirCraftProjectile::SetOnEnemyHitCallback(
	TFunction<void(const FVector&, AActor*)> InCb)
{
	OnEnemyHitCb.BindLambda(
		[Captured = MoveTemp(InCb)](const FVector& Location, AActor* Projectile)
		{
			Captured(Location, Projectile);
		});
}

void AAirCraftProjectile::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (IsActorBeingDestroyed())
	{
		return;
	}

	// 1) Overlap 命中检测（近距离必中）
	TArray<AActor*> Overs;
	GetCapsuleComponent()->GetOverlappingActors(Overs);
	for (AActor* A : Overs)
	{
		if (IsEnemyActor(A))
		{
			OnEnemyHitCb.ExecuteIfBound(GetActorLocation(), this);
			Destroy();
			return;
		}
	}

	// 3) 直线飞 + 撞墙反射（原 TickFlyStraight 的内容直接内联在这里）
	if (BounceCooldown > 0.f)
	{
		BounceCooldown -= DeltaSeconds;
	}

	UCharacterMovementComponent* CMC = GetCharacterMovement();
	if (!CMC)
	{
		return;
	}

	if (FlyDir.IsNearlyZero())
	{
		FlyDir = GetActorForwardVector();
	}
	FlyDir = FlyDir.GetSafeNormal();

	// 自己推进位置，不经过 CMC / AddMovementInput
	const FVector FlyStart = GetActorLocation();
	const float Step = CMC->MaxWalkSpeed * DeltaSeconds;
	const FVector FlyEnd = FlyStart + FlyDir * Step;

	// Sweep 检测：撞墙 / 撞敌人
	FHitResult Hit;
	FCollisionQueryParams Params(SCENE_QUERY_STAT(AirCraftSweep), false, this);
	GetWorld()->SweepSingleByChannel(
		Hit,
		FlyStart,
		FlyEnd,
		GetCapsuleComponent()->GetComponentQuat(),
		ECC_Pawn,
		FCollisionShape::MakeCapsule(
			GetCapsuleComponent()->GetScaledCapsuleRadius(),
			GetCapsuleComponent()->GetScaledCapsuleHalfHeight()),
		Params);

	if (Hit.bBlockingHit && Hit.GetComponent())
	{
		if (IsEnemyActor(Hit.GetActor()))
		{
			OnEnemyHitCb.ExecuteIfBound(Hit.Location, this);
			Destroy();
			return;
		}

		const FVector N = Hit.ImpactNormal.GetSafeNormal();
		const bool bSameWall = !LastBounceNormal.IsNearlyZero()
			&& FVector::DotProduct(N, LastBounceNormal) > 0.9f;

		if (bSameWall && BounceCooldown > 0.f)
		{
			return;   // 同墙冷却内不重复反射，原地等下一帧
		}

		// 镜面反射 + 推到接触点外侧
		FlyDir = FlyDir.MirrorByVector(N).GetSafeNormal();
		SetActorLocation(Hit.Location + FlyDir * 15.f, false);
		LastBounceNormal = N;
		BounceCooldown = 0.06f;

		// 反射后朝向对齐
		SetActorRotation(FlyDir.Rotation());
		return;
	}

	// 没撞到：直接挪过去（sweep=false，避免和胶囊自碰）
	SetActorLocation(FlyEnd, false);
	SetActorRotation(FlyDir.Rotation());
}

void AAirCraftProjectile::OnLifetimeExpired()
{
	Destroy();
}

bool AAirCraftProjectile::IsEnemyActor(AActor* In) const
{
	if (!In || In == this)
	{
		return false;
	}

	if (In == CachedOwner || In == GetOwner())
	{
		return false;
	}

	if (const APawn* P = Cast<APawn>(In))
	{
		if (P->IsPlayerControlled())
		{
			return false;
		}
	}

	if (!In->ActorHasTag(FName(TEXT("Enemy"))))
	{
		return false;
	}

	return In->IsA<APawn>();
}