// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_FindPatrolPoint.generated.h"

/**
 * 
 */
UCLASS()
class UE5DEMO_API UBTTask_FindPatrolPoint : public UBTTaskNode
{
	GENERATED_BODY()
	
public: 
	UBTTask_FindPatrolPoint();
	
	//重写执行任务的函数
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	
	
protected:
	//暴露给蓝图，让策划可以在行为树里选要把点存到哪个黑板键
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector PatrolLocationKey;
};
