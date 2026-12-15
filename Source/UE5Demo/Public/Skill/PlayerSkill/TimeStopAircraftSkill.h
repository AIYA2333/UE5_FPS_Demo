#pragma once

#include "CoreMinimal.h"
#include "Skill/MySkillBase.h"
#include "TimeStopAircraftSkill.generated.h"

class AAirCraftProjectile;
class UStaticMeshComponent;

UCLASS(Blueprintable, ClassGroup = (Skill))
class UE5DEMO_API UTimeStopAircraftSkill : public UMySkillBase
{
	GENERATED_BODY()

public:
	UTimeStopAircraftSkill();

	virtual bool ActivateSkill(AActor* OwnerActor) override;

	virtual void ApplyAreaSlow(
		AActor* OwnerActor,
		const FVector& Center,
		float Radius,
		float Duration,
		float SlowScale) override;

private:
	void ScanAndApplySlow();
	void RestoreAllSlow();
	void ClearFieldVisual();

	UPROPERTY(EditDefaultsOnly, Category = "Skill")
	TSubclassOf<AAirCraftProjectile> ProjectileClass;

	UPROPERTY(EditDefaultsOnly, Category = "Skill|TimeStop")
	float FieldRadius = 400.f;

	UPROPERTY(EditDefaultsOnly, Category = "Skill|TimeStop")
	float FieldDuration = 4.f;

	UPROPERTY(EditDefaultsOnly, Category = "Skill|TimeStop")
	float SlowScaleValue = 0.3f;

	UPROPERTY()
	UStaticMeshComponent* FieldVisual = nullptr;

	UPROPERTY()
	UMaterialInterface* FieldSphereMaterial = nullptr;

	UPROPERTY()
	TArray<AActor*> SlowedActors;

	UPROPERTY()
	UStaticMesh* FieldSphereMesh = nullptr;

	FTimerHandle ScanTimer;
	FTimerHandle LifeTimer;
	
	UFUNCTION()
	void OnTimerFinished();

	float CurRadius = 0.f;
	float CurSlowScale = 0.3f;
};
