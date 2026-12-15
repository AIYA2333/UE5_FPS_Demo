// Fill out your copyright notice in the Description page of Project Settings.


#include "Skill/PlayerSkill/ScanForEnemySkill.h"

#include "AsyncTreeDifferences.h"
#include "DrawDebugHelpers.h"
#include "Character/MyPlayer.h"
#include "NavigationSystem.h"
#include "NavigationPath.h"
#include "Kismet/GameplayStatics.h"

bool UScanForEnemySkill::ActivateSkill(AActor* OwnerActor)
{
	OwnerActor_Timer = OwnerActor;
	UE_LOG(LogTemp, Warning, TEXT("UseScanSkill"));
	if (!Super::ActivateSkill(OwnerActor)) return false;
	
	AMyPlayer* Player = Cast<AMyPlayer>(OwnerActor);
	if (!Player || !GetWorld()) return false;
	
	FVector StartLoc = Player->GetActorLocation();
	FVector ForwardVec = Player->GetActorForwardVector();
	float CosHalfAngle = FMath::Cos(FMath::DegreesToRadians(ScanAngle / 2.f));
	
	//清空上次扫描记录
	Player->ScannedEnemiesInfo.Empty();
	ScannedEnemies.Empty();
	
	//获取导航系统
	UNavigationSystemV1* NavSys = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld());
	
	//获取所有敌人
	TArray<AActor*> AllActors;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AActor::StaticClass(), AllActors);

	float BestPathLength = TNumericLimits<float>::Max();
	TArray<FVector> BestPathPoints;
	
	float BestDist = TNumericLimits<float>::Max();
	AActor* BestEnemy = nullptr;
	
	
	
	for (AActor* Actor : AllActors)
	{
		//判断是否有指定的GameplayTag
		if (!Actor->ActorHasTag(EnemyTagName)) continue;
		FVector DirToEnemy = Actor->GetActorLocation() - StartLoc;
		float Distance = DirToEnemy.Size();
		
		//距离判定
		if (Distance > ScanRadius) continue;
		DirToEnemy.Normalize();
		
		//夹角判定
		if (FVector::DotProduct(ForwardVec, DirToEnemy) >= CosHalfAngle)
		{
			//保存敌人信息
			ScannedEnemies.Add(Actor);
			
			FScanResultInfo Info;
			Info.EnemyActor = Actor;
			Info.EnemyName = Actor->GetName();
			Info.Distance = Distance;
			
			if (NavSys)
			{
				UNavigationPath* NavPath = NavSys->FindPathToActorSynchronously(GetWorld(), StartLoc, Actor);
				if (NavPath && NavPath->IsValid() && NavPath->PathPoints.Num() > 1)
				{
					//将算出来的所有拐点，两两相连，画出绕过墙壁的折线
					const TArray<FVector>& PathPoints = NavPath->PathPoints;
					
					//把路径存进结构体中
					Info.PathPoints = PathPoints;
					
					float PathLen = 0.f;
					for (int32 i = 0; i < PathPoints.Num() - 1; ++i)
					{
						PathLen += FVector::Dist(PathPoints[i], PathPoints[i + 1]);
						DrawDebugLine(GetWorld(), PathPoints[i], PathPoints[i + 1], FColor::Green, false, 5.f,0,3.f);
					}
					if (PathLen > 0.f && PathLen < BestPathLength)
					{
						BestPathLength = PathLen;
						BestPathPoints = PathPoints;   // TArray 拷贝，小数据量可接受
						BestEnemy = Actor;
					}
				}
				else
				{
					DrawDebugLine(GetWorld(), StartLoc, Actor->GetActorLocation(), FColor::Orange, false, 5.f,0,3.f);
				}
			}
			Player->ScannedEnemiesInfo.Add(Info);
		}
	}
	
	if (BestEnemy && BestPathPoints.Num() > 1)
	{
		Player->NearestEnemyPathPoints = BestPathPoints;
		Player->NearestEnemy = BestEnemy;
		Player->NearestEnemyPathLength = BestPathLength;
		Player->LockedEnemyActor = BestEnemy;   // ★ 同步写入追踪目标

		// 用一条醒目的线单独标出「最近路径」，调试时一眼能看出选对了
		for (int32 i = 0; i < BestPathPoints.Num() - 1; ++i)
		{
			DrawDebugLine(GetWorld(), BestPathPoints[i], BestPathPoints[i + 1],
						  FColor::Magenta, false, 5.f, 0, 8.f);
		}

		UE_LOG(LogTemp, Warning, TEXT("最近敌人=%s 路径长度=%.1f 拐点数=%d"),
			   *BestEnemy->GetName(), BestPathLength, BestPathPoints.Num());
	}
	else
	{
		Player->NearestEnemyPathPoints.Empty();
		Player->NearestEnemy = nullptr;
		Player->NearestEnemyPathLength = 0.f;
	}
	
	
	//画扫描范围
	DrawDebugCone(
		GetWorld(),
		StartLoc, ForwardVec, ScanRadius,
		FMath::DegreesToRadians(ScanAngle / 2.f),
		FMath::DegreesToRadians(ScanAngle / 2.f),
		12,
		FColor::Cyan, false, CurrentCooldown
		);
	
	//打印结果
	if (ScannedEnemies.Num() > 0)
	{
		FString Msg = FString::Printf(TEXT("扫描到敌人，数量：%d"), ScannedEnemies.Num());
		GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Green, Msg);
	}
	else
	{
		GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Green, TEXT("未扫描到敌人"));
	}
	
	Player->OnScanDataUpdated.Broadcast();
	FTimerHandle MyTimerHandle;
	GetWorld()->GetTimerManager().SetTimer(MyTimerHandle, this, &UScanForEnemySkill::OnTimerFinished, 
		CurrentCooldown,  // 冷却结束后执行
		false  // false表示只执行一次，true表示循环
	);
	return true;
}

void UScanForEnemySkill::OnTimerFinished()
{
	if (AMyPlayer* Player = Cast<AMyPlayer>(OwnerActor_Timer))
	{
		Player->NearestEnemyPathPoints.Empty();
		Player->NearestEnemy = nullptr;
		Player->NearestEnemyPathLength = 0.f;
		Player->LockedEnemyActor = nullptr;
		UE_LOG(LogTemp, Warning, TEXT("清空拐点数组"));
	}
}
