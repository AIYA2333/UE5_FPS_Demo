// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/CharacterBase.h"

#include "GameFramework/CharacterMovementComponent.h"

// Sets default values
ACharacterBase::ACharacterBase()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	//初始化默认值
	MaxHP = 100.f;
	CurrentHP = MaxHP;
	AttackPower = 30.f;
	MoveSpeed = 600.f;
}

// Called when the game starts or when spawned
void ACharacterBase::BeginPlay()
{
	Super::BeginPlay();
	
	//初始化生命值
	CurrentHP = MaxHP;
	
	//设置移动速度
	GetCharacterMovement()->MaxWalkSpeed = MoveSpeed;
}

// Called every frame
void ACharacterBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void ACharacterBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

//造成伤害方法
float ACharacterBase::TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent,
	class AController* EventInstigator, AActor* DamageCauser)
{
	float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
	CurrentHP -= DamageAmount;
	CurrentHP = FMath::Clamp(CurrentHP, 0.f, MaxHP);
	
	if (CurrentHP <= 0.f)
	{
		CharacterDie();
	}
	return ActualDamage;
}

//角色死亡方法
void ACharacterBase::CharacterDie()
{
	//子类可重写，玩家显示GameOver页面，敌人播放死亡动画
	Destroy();
}
