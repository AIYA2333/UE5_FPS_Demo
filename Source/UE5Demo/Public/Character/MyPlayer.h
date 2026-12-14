// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/CharacterBase.h"
#include "InputActionValue.h"
#include "Weapon/WeaponBase.h"
#include "Skill/MySkillBase.h"
#include "MyPlayer.generated.h"


class UCameraComponent;

class UInputAction;
class UInputMappingContext;
class UInputActionValue;
class AWeaponBase;

//存取扫描技能扫描结果
USTRUCT(BlueprintType)
struct FScanResultInfo
{
	GENERATED_BODY()
	
	//敌人名字
	UPROPERTY(BlueprintReadOnly, Category = "Scan")
	FString EnemyName;
	//距离
	UPROPERTY(BlueprintReadOnly, Category = "Scan")
	float Distance;
	//敌人本体
	UPROPERTY(BlueprintReadOnly, Category = "Scan")
	AActor* EnemyActor;
	//绕墙的路径点
	UPROPERTY(BlueprintReadOnly, Category = "Scan")
	TArray<FVector> PathPoints;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnScanDataUpdated);

UCLASS()
class UE5DEMO_API AMyPlayer : public ACharacterBase
{
	GENERATED_BODY()
	
public:
	AMyPlayer();
	
	// 已有的扫描结果数组
	UPROPERTY(BlueprintReadOnly, Category = "Scan")
	TArray<FScanResultInfo> ScannedEnemiesInfo;
	
	UPROPERTY(BlueprintAssignable, Category = "Scan")
	FOnScanDataUpdated OnScanDataUpdated;
	
	// ★ 新增：最近敌人的完整路径
	UPROPERTY(BlueprintReadWrite, Category = "Scan")
	TArray<FVector> NearestEnemyPathPoints;

	// ★ 新增：飞行器追踪用（画线仍然用上面的路径点数组）
	UPROPERTY(BlueprintReadWrite, Category = "Scan")
	TObjectPtr<AActor> LockedEnemyActor = nullptr;
	
	// ★ 新增：最近敌人 Actor（可选，方便时间球知道打谁）
	UPROPERTY(BlueprintReadWrite, Category = "Scan")
	TWeakObjectPtr<AActor> NearestEnemy;

	UPROPERTY(BlueprintReadWrite, Category = "Scan")
	float NearestEnemyPathLength = 0.f;
	

	
	
protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera")
	UCameraComponent* PlayerCamera;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "EnhancedInput")
	TObjectPtr<UInputAction> LookAction;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "EnhancedInput")
	TObjectPtr<UInputAction> MoveAction;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "EnhancedInput")
	TObjectPtr<UInputAction> JumpAction;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "EnhancedInput")
	TObjectPtr<UInputAction> FireAction;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "EnhancedInput")
	TObjectPtr<UInputAction> ScanSkillAction;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "EnhancedInput")
	TObjectPtr<UInputAction> TimeStopSkillAction;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "EnhancedInput")
	TObjectPtr<UInputMappingContext> LookMappingContext;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "EnhancedInput")
	TObjectPtr<UInputMappingContext> MoveMappingContext;
	
	
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "PlayerAimOffset")
	float Player_Anim_AimYaw = 0.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "PlayerAimOffset")
	float Player_Anim_AimPitch = 0.f;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "PlayerAnim")
	bool IsWalking = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Test")
	float Player_Vector_X = 0.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Test")
	float Player_Vector_Y = 0.f;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	AWeaponBase* CurrentWeapon;
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<AWeaponBase> WeaponClass;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon Settings")
	FVector WeaponLocationOffset = FVector(0.0f, 0.0f, 0.0f);
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon Settings")
	FRotator WeaponRotationOffset = FRotator(0.0f, 0.0f, 0.0f);
	
	UPROPERTY(EditDefaultsOnly, Category = "Skill")
	TSubclassOf<UMySkillBase> ScanSkillClass;
	UPROPERTY(EditDefaultsOnly, Category = "Skill")
	TSubclassOf<UMySkillBase> TimeStopSkillClass;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill") 
	UMySkillBase* CurrentScanSkill;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill")
	UMySkillBase* CurrentTimeStopSkill;
	
	UFUNCTION(BlueprintCallable, Category = "Combat")
	void Fire();
	void Look(const FInputActionValue& Value);
	void Move(const FInputActionValue& Value);
	void StopMove(const FInputActionValue& Value);
	void StartJump(const FInputActionValue& Value);
	void StopJumpComplete(const FInputActionValue& Value);
	void UseScanSkill();
	void UseTimeStopSkill();
	
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	virtual void BeginPlay() override;
	
};
