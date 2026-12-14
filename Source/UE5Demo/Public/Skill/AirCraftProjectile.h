#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AirCraftProjectile.generated.h"

class UStaticMeshComponent;

DECLARE_DELEGATE_TwoParams(FOnEnemyHit, const FVector&, AActor*);

UCLASS(Blueprintable)
class UE5DEMO_API AAirCraftProjectile : public ACharacter
{
	GENERATED_BODY()

public:
	AAirCraftProjectile();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	/** 只保留：设置发射方向，之后一直直线飞、撞墙反弹。 */
	void InitDirection(const FVector& InDir);

	/** 命中敌人时的回调（供技能层在命中点展开时停球）。 */
	void SetOnEnemyHitCallback(TFunction<void(const FVector&, AActor*)> InCb);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AirCraft")
	float Speed = 1500.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AirCraft")
	float LifeTime = 5.f;

	FOnEnemyHit OnEnemyHitCb;

protected:
	UPROPERTY(VisibleAnywhere, Category = "Visual")
	UStaticMeshComponent* VisualMesh = nullptr;

private:
	void OnLifetimeExpired();
	bool IsEnemyActor(AActor* In) const;

	UPROPERTY() TObjectPtr<AActor> CachedOwner = nullptr;

	FVector FlyDir = FVector::ForwardVector;
	FVector LastBounceNormal = FVector::ZeroVector;
	float BounceCooldown = 0.f;

	FTimerHandle LifeTimer;
};
