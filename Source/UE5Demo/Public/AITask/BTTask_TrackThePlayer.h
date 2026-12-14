// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_TrackThePlayer.generated.h"

/**
 * 
 */
UCLASS()
class UE5DEMO_API UBTTask_TrackThePlayer : public UBTTaskNode
{
	GENERATED_BODY()
	
public:
	UBTTask_TrackThePlayer();
	
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	virtual void TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;
	
};
