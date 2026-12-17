#include "Skill/PlayerSkill/TimeStopAircraftSkill.h"
#include "Skill/AirCraftProjectile.h"

#include "Engine/World.h"
#include "Engine/OverlapResult.h"
#include "TimerManager.h"
#include "Components/StaticMeshComponent.h"
#include "Character/MyPlayer.h"
#include "GameFramework/Actor.h"
#include "GameFramework/Character.h"
#include "GameFramework/Pawn.h"

UTimeStopAircraftSkill::UTimeStopAircraftSkill()
{
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Sphere(
		TEXT("/Engine/BasicShapes/Sphere.Sphere"));

	if (Sphere.Succeeded())
	{
		FieldSphereMesh = Sphere.Object;
	}

	static ConstructorHelpers::FObjectFinder<UMaterialInterface> Trans(
		TEXT("/Game/Material/MI_TimeStopSkill.MI_TimeStopSkill"));

	if (Trans.Succeeded())
	{
		FieldSphereMaterial = Trans.Object;
	}
}

void UTimeStopAircraftSkill::TimeAreaSlow(const FVector& Center,float Radius,
	float Duration,float SlowScale)
{
	UWorld* World = GetWorld();
	if (!World) return;

	CurRadius = Radius;
	CurSlowScale = SlowScale;

	ClearFieldVisual();

	FieldVisual = NewObject<UStaticMeshComponent>(this);

	if (FieldVisual && FieldSphereMesh)
	{
		FieldVisual->SetStaticMesh(FieldSphereMesh);

		if (FieldSphereMaterial)
		{
			FieldVisual->SetMaterial(0, FieldSphereMaterial);
		}

		FieldVisual->SetWorldLocation(Center);
		FieldVisual->SetWorldScale3D(FVector(Radius / 50.f));
		FieldVisual->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		FieldVisual->SetHiddenInGame(false);
		FieldVisual->RegisterComponent();
	}

	World->GetTimerManager().ClearTimer(ScanTimer);
	World->GetTimerManager().SetTimer(ScanTimer,this,&UTimeStopAircraftSkill::ScanAndTimeSlow,
		0.1f,true);

	World->GetTimerManager().ClearTimer(LifeTimer);
	World->GetTimerManager().SetTimer(LifeTimer,this,&UTimeStopAircraftSkill::RestoreAllSlow,
		Duration,false);
}

void UTimeStopAircraftSkill::ScanAndTimeSlow()
{
	UWorld* World = GetWorld();

	if (!World || !FieldVisual)
	{
		return;
	}

	const FVector Center = FieldVisual->GetComponentLocation();

	TArray<FOverlapResult> Hits;
	FCollisionShape Shape = FCollisionShape::MakeSphere(CurRadius);

	FCollisionObjectQueryParams ObjParams;
	ObjParams.AddObjectTypesToQuery(ECC_Pawn);

	World->OverlapMultiByObjectType(Hits,Center,FQuat::Identity,ObjParams,Shape);

	for (const FOverlapResult& R : Hits)
	{
		AActor* Target = R.GetActor();

		ACharacter* C = Cast<ACharacter>(Target);
		if (!C) continue;

		if (!Target->ActorHasTag(FName(TEXT("Enemy")))) continue;

		if (!SlowedActors.Contains(Target))
		{
			SlowedActors.Add(Target);
			Target->CustomTimeDilation = CurSlowScale;
		}
	}
}

void UTimeStopAircraftSkill::RestoreAllSlow()
{
	for (const TWeakObjectPtr<AActor>& A : SlowedActors)
	{
		if (A.IsValid()) 
			A->CustomTimeDilation = 1.f;
	}

	SlowedActors.Empty();

	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(ScanTimer);
	}

	ClearFieldVisual();
}

void UTimeStopAircraftSkill::ClearFieldVisual()
{
	if (FieldVisual)
	{
		FieldVisual->DestroyComponent();
		FieldVisual = nullptr;
	}
}


bool UTimeStopAircraftSkill::ActivateSkill(AActor* OwnerActor)
{
	if (!Super::ActivateSkill(OwnerActor)) return false;
	
	AMyPlayer* Player = Cast<AMyPlayer>(OwnerActor);
	if (!Player || !GetWorld()) return false;

	UWorld* World = OwnerActor->GetWorld();

	if (!World || !ProjectileClass)
	{
		return false;
	}

	const FVector SpawnLoc = OwnerActor->GetActorLocation()
		+ OwnerActor->GetActorForwardVector() * 100.f
		+ FVector(0.f, 0.f, 50.f);

	const FRotator SpawnRot = OwnerActor->GetActorRotation();

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = OwnerActor;
	SpawnParams.Instigator = Cast<APawn>(OwnerActor);
	SpawnParams.SpawnCollisionHandlingOverride =
		ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	AAirCraftProjectile* Flyer = World->SpawnActor<AAirCraftProjectile>(
		ProjectileClass,
		SpawnLoc,
		SpawnRot,
		SpawnParams);

	if (!Flyer)
	{
		return false;
	}

	Flyer->SetOwner(OwnerActor);
	Flyer->SetActorRotation(SpawnRot);
	// 只做一件事：朝玩家正前方发射，之后直线飞 + 撞墙反弹
	Flyer->InitDirection(OwnerActor->GetActorForwardVector());

	// 命中敌人时，在命中点展开时停球
	TWeakObjectPtr<UTimeStopAircraftSkill> WeakThis(this);
	Flyer->SetOnEnemyHitCallback(
	[WeakThis](const FVector& HitLoc, AActor* /*Proj*/)
	{
		if (UTimeStopAircraftSkill* Skill = WeakThis.Get())
		{
			Skill->TimeAreaSlow(HitLoc, Skill->FieldRadius,
								 Skill->FieldDuration, Skill->SlowScaleValue);
		}
	});

	return true;
}