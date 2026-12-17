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

	void TimeAreaSlow(const FVector& Center, float Radius, float Duration, float SlowScale);

private:
	void ScanAndTimeSlow(); //扫描并施加时间减速
	void RestoreAllSlow(); //恢复所有减速
	void ClearFieldVisual();   //清理领域球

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
	TArray<TWeakObjectPtr<AActor>> SlowedActors;

	UPROPERTY()
	UStaticMesh* FieldSphereMesh = nullptr;

	FTimerHandle ScanTimer;
	FTimerHandle LifeTimer;

	float CurRadius = 0.f;
	float CurSlowScale = 0.3f;
};
