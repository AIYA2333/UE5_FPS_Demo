// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Skill/MySkillBase.h"
#include "GameplayTagContainer.h"
#include "ScanForEnemySkill.generated.h"

/**
 * 
 */
UCLASS()
class UE5DEMO_API UScanForEnemySkill : public UMySkillBase
{
	GENERATED_BODY()
	
public:
	virtual bool ActivateSkill(AActor* OwnerActor) override;
	
	//扫描半径
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "ScanSettings")
	float ScanRadius = 1000.f;
	//扫描角度
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "ScanSettings")
	float ScanAngle = 80.f;
	
	//标记敌人的GameplayTag
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "ScanSettings")
	FName EnemyTagName = FName("Enemy");
	
	//扫描到的敌人列表
	UPROPERTY(BlueprintReadOnly, Category = "ScanSettings")
	TArray<AActor*> ScannedEnemies;
	
	UFUNCTION()
	void OnTimerFinished();
	
	
private:
	UPROPERTY()
	AActor* OwnerActor_Timer;
};
