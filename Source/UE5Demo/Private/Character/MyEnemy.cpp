// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/MyEnemy.h"

AMyEnemy::AMyEnemy()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AMyEnemy::BeginPlay()
{
	Super::BeginPlay();
	CurrentHP = MaxHP;
}

float AMyEnemy::TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent,
	class AController* EventInstigator, AActor* DamageCauser)
{
	float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
	if (CurrentHP > 0.f)
	{
		CurrentHP -= ActualDamage;
		
		//打印到屏幕上
		GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Red, FString::Printf(TEXT("敌人受伤！剩余血量: %f"), CurrentHP));
		
		//判断是否死亡
		if (CurrentHP <= 0.f)
		{
			OnDeath();
			
			//0.1秒后销毁自己
			SetLifeSpan(0.1f);
		}
	}
	return ActualDamage;
}
