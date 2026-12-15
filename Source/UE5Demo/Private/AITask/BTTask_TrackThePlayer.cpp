// Fill out your copyright notice in the Description page of Project Settings.


#include "AITask/BTTask_TrackThePlayer.h"
#include "BehaviorTree/BTTaskNode.h"  
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"

UBTTask_TrackThePlayer::UBTTask_TrackThePlayer()
{
	NodeName = TEXT("Move To Player");
	bNotifyTick = true;
}

EBTNodeResult::Type UBTTask_TrackThePlayer::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* AICon = OwnerComp.GetAIOwner();
	UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();
	if (!AICon || !BB) return EBTNodeResult::Failed;
	
	UE_LOG(LogTemp, Warning, TEXT("MovePlayerLocation"));
	return EBTNodeResult::InProgress;
}

void UBTTask_TrackThePlayer::TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	AAIController* AICon =OwnerComp.GetAIOwner();
	UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();
	if (!AICon || !BB) return;
	
	const AActor* Player = Cast<AActor>(BB->GetValueAsObject(FName("TargetActor")));
	if (!Player)
	{
		FinishLatentTask(OwnerComp, EBTNodeResult::Failed);
		return;
	}
	
	//每帧更新最新位置
	const FVector Loc = Player->GetActorLocation();
	BB->SetValueAsVector(FName("PlayerLocation"), Loc);
	AICon->MoveToLocation(Loc);
}
