// Fill out your copyright notice in the Description page of Project Settings.


#include "AITask/BTTask_FindPatrolPoint.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "AIController.h"
#include "NavigationSystem.h"
#include "AI/EnemyAIController.h"

UBTTask_FindPatrolPoint::UBTTask_FindPatrolPoint()
{

	NodeName = TEXT("Find Patrol Point");
	PatrolLocationKey.SelectedKeyName = "PatrolLocation";
}

EBTNodeResult::Type UBTTask_FindPatrolPoint::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	//获取AI控制器和Pawn
	AEnemyAIController* AICon = Cast<AEnemyAIController>(OwnerComp.GetAIOwner());
	//安全检查
	if (!AICon || AICon->PatrolPoints.Num() == 0) return EBTNodeResult::Failed;
	
	int32 CurrentIndex = AICon->CurrentPatrolPointIndex;
	int32 Direction = AICon->PatrolDirection;
	
	//更新索引
	CurrentIndex += Direction;
	
	//如果到了最后一个点就反向走
	if (CurrentIndex >= AICon->PatrolPoints.Num() - 1)
	{
		CurrentIndex = AICon->PatrolPoints.Num() - 1;
		Direction = -1;    //掉头
	}
	//到第一个点，再反向
	else if (CurrentIndex <= 0)
	{
		CurrentIndex = 0;
		Direction = 1; //掉头
	}
	
	//把更新后的状态存回AIController
	AICon->CurrentPatrolPointIndex = CurrentIndex;
	AICon->PatrolDirection = Direction;
	
	//写入黑板
	AActor* NextPoint = AICon->PatrolPoints[CurrentIndex];
	if (NextPoint && OwnerComp.GetBlackboardComponent())
	{
		OwnerComp.GetBlackboardComponent()->SetValueAsVector(PatrolLocationKey.SelectedKeyName,
			NextPoint->GetActorLocation());
		return EBTNodeResult::Succeeded;
	}
	return EBTNodeResult::Failed;
}
