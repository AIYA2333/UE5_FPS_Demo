// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "Perception/AIPerceptionTypes.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "EnemyAIController.generated.h"

//前向声明，减少头文件交叉包含
class UAIPerceptionComponent;
class UAISenseConfig_Sight;

UCLASS()
class UE5DEMO_API AEnemyAIController : public AAIController
{
	GENERATED_BODY()
	
public:
	AEnemyAIController();
	
	//路径点数组
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Patrol")
	TArray<AActor*> PatrolPoints;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Patrol")
	int32 CurrentPatrolPointIndex = -1;
	
	//正向ABC，反向CBA
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Patrol")
	int32 PatrolDirection = 1;
	
	//查找AI感知组件
	UPROPERTY(VisibleAnywhere, Category = "AI")
	TObjectPtr<UAIPerceptionComponent> AIPerception;
	
protected:
	virtual void BeginPlay() override;
	
	//蓝图指定行为树
	UPROPERTY(EditDefaultsOnly, Category = "AI")
	class UBehaviorTree* BehaviorTreeAsset;
	
	UFUNCTION()
	void OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus);
	
	UFUNCTION()
	void SightSeePlayer(AActor* Actor, FAIStimulus Stimulus);
};
