// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/EnemyAIController.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BehaviorTree.h"
#include "Character/MyEnemy.h"

AEnemyAIController::AEnemyAIController()
{
	
}

void AEnemyAIController::BeginPlay()
{
	Super::BeginPlay();

	if (!AIPerception)
	{
		AIPerception = FindComponentByClass<UAIPerceptionComponent>();
		
		if (AIPerception)
		{
			UE_LOG(LogTemp, Warning, TEXT("查找感知组件成功"));
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("查找感知组件失败"));
		}
	}

	if (AIPerception)
	{
		//绑定感知回调
		AIPerception->OnTargetPerceptionUpdated.AddDynamic(this, 
			&AEnemyAIController::OnTargetPerceptionUpdated);
		AIPerception->RequestStimuliListenerUpdate();
	}
	
	//运行行为树
	if (BehaviorTreeAsset)
	{
		RunBehaviorTree(BehaviorTreeAsset);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("蓝图中未指定行为树！！！"));
	}
	
	if (AMyEnemy* MyEnemy = Cast<AMyEnemy>(GetPawn()))
	{
		PatrolPoints = MyEnemy->ConfigPatrolPoints;
	}
}

void AEnemyAIController::OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{
	//视觉感知
	SightSeePlayer(Actor, Stimulus);
}

void AEnemyAIController::SightSeePlayer(AActor* Actor, FAIStimulus Stimulus)
{
	//视觉感知逻辑
	UBlackboardComponent* BB = GetBlackboardComponent();
	if (!BB) return;
	if (Actor->ActorHasTag(FName("Player")) && Stimulus.WasSuccessfullySensed())
	{
		UE_LOG(LogTemp, Warning, TEXT("发现玩家！"));
		
		BB->SetValueAsBool(FName("IsSeeingPlayer"), true);
		BB->SetValueAsObject(FName("TargetActor"), Actor);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("丢失玩家！"));
		BB->SetValueAsBool(FName("IsSeeingPlayer"), false);
		BB->SetValueAsObject(FName("TargetActor"), nullptr);
	}
}
