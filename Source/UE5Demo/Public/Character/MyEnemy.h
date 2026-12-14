// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Character/CharacterBase.h"
#include "MyEnemy.generated.h"

/**
 * 
 */
UCLASS()
class UE5DEMO_API AMyEnemy : public ACharacterBase
{
	GENERATED_BODY()
	
public:
	AMyEnemy();
	
	// 专门用来在关卡里配置的路线
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI Patrol")
	TArray<AActor*> ConfigPatrolPoints;
	
protected:
	virtual void BeginPlay() override;
	
	// 重写引擎自带的 TakeDamage 函数
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;

	// 留给蓝图的死亡事件（方便以后做死亡特效、掉落物等）
	UFUNCTION(BlueprintImplementableEvent, Category = "Health")
	void OnDeath();
};
