// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "SkillData.h"

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "MySkillBase.generated.h"

class AActor;

/**
 * 
 */
//声明带一个float参数的动态多播委托
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSkillCooldownStarted,float,InCooldownValue);


UCLASS(Blueprintable)
class UE5DEMO_API UMySkillBase : public UObject
{
	GENERATED_BODY()
	
public:
	
	// 暴露一个行句柄，蓝图里可以直接下拉选择 DataTable 和对应的行
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "SkillConfig")
	FDataTableRowHandle SkillDataRow;
	UPROPERTY(BlueprintReadOnly, Category = "SkillConfig")
	FSkillDataRow CurrentSkillData;
	
	virtual void InitializeSkill();
	
	//当前冷却剩余时间
	float CurrentCooldown;
	//技能最大冷却时间
	float MaxCooldown;
	
	//触发技能（纯虚函数，子类必须实现具体的技能逻辑）
	//返回值bool代表是否释放成功
	UFUNCTION(BlueprintCallable, Category = "Skill")
	virtual bool ActivateSkill(AActor* OwnerActor);
	
	//检查是否可以释放技能
	UFUNCTION(BlueprintPure, Category = "Skill")
	bool CanActivate() const {return CurrentCooldown <= 0.f;}
	
	
	UPROPERTY(BlueprintAssignable, Category = "Skill")
	FOnSkillCooldownStarted OnSkillCooldownStarted;
	
protected:
	//开始冷却
	void StartCooldown();
	
	//声明计时器句柄
	FTimerHandle CooldownTimerHandle;
	
	//冷却结束
	void OnCooldownFinished();
};
