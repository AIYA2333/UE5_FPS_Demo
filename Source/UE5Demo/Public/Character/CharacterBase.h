// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "CharacterBase.generated.h"

UCLASS()
class UE5DEMO_API ACharacterBase : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ACharacterBase();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
	//最大生命值
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Character|Attributes")
	float MaxHP;
	
	//当前生命值
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Character|Attribute")
	float CurrentHP;
	
	//攻击力
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Character|Attribute")
	float AttackPower;

	//移动速度
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Character|Attribute")
	float MoveSpeed;
	
	//——————————方法——————————
	
	//角色受到伤害
	UFUNCTION(BlueprintCallable, Category = "CharacterFunction")
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;
	
	//角色死亡
	UFUNCTION(BlueprintCallable, Category = "CharacterFunction")
	virtual void CharacterDie();
};
