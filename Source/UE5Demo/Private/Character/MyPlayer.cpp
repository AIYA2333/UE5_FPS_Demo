// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/MyPlayer.h"

#include "DiffResults.h"
#include "Camera/CameraComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "Weapon/WeaponBase.h"
#include "Kismet/GameplayStatics.h"
#include "DrawDebugHelpers.h"
#include "Engine/World.h"

AMyPlayer::AMyPlayer()
{
	//创建摄像机组件
	PlayerCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("PlayerCamera"));
	PlayerCamera->SetupAttachment(GetMesh(), FName("head"));
	//设置摄像机位置
	PlayerCamera->SetRelativeLocation(FVector(0.f, 10.f, 30.f));
	PlayerCamera->SetRelativeRotation(FRotator(0.f, 0.f, 90.f));
	
	//设置摄像机旋转,让摄像机使用Pawn的控制旋转（使用鼠标控制视角）
	PlayerCamera->bUsePawnControlRotation = true;
	//禁用控制器的Pitch和Roll旋转对角色本身的影响
	//保留Yaw旋转，让角色随视角水平转动
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = true;
	bUseControllerRotationRoll = false;
}

void AMyPlayer::BeginPlay()
{
	Super::BeginPlay();
	
	//检查是否设置了武器类
	if (WeaponClass)
	{
		FActorSpawnParameters Params;
		Params.Owner = this;
		Params.Instigator = this;
		
		//生成武器
		CurrentWeapon = GetWorld()->SpawnActor<AWeaponBase>(WeaponClass, GetActorTransform(), Params);
		
		//挂载到角色的右手插槽上
		if (CurrentWeapon && GetMesh())
		{
			CurrentWeapon->AttachToComponent(GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale, FName("HandGrip_R"));
			
			CurrentWeapon->SetActorRelativeLocation(WeaponLocationOffset);
			CurrentWeapon->SetActorRelativeRotation(WeaponRotationOffset);
		}
	}
	
	if (ScanSkillClass)
	{
		CurrentScanSkill = NewObject<UMySkillBase>(this, ScanSkillClass);
		CurrentScanSkill->InitializeSkill();
	}
	if (TimeStopSkillClass)
	{
		CurrentTimeStopSkill = NewObject<UMySkillBase>(this, TimeStopSkillClass);
		CurrentTimeStopSkill->InitializeSkill();
	}
	
	//将映射上下文添加到本地玩家子系统，使输入生效
	if (APlayerController* PC = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(LookMappingContext, 0);
			Subsystem->AddMappingContext(MoveMappingContext, 0);
		}
		
		if (APlayerCameraManager* CamMgr = PC->PlayerCameraManager)
		{
			CamMgr->ViewPitchMin = -60.f;
			CamMgr->ViewPitchMax = 70.f;
		}
	}
}

void AMyPlayer::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	
	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInput->BindAction(LookAction, ETriggerEvent::Triggered, this, &AMyPlayer::Look);
		EnhancedInput->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AMyPlayer::Move);
		EnhancedInput->BindAction(MoveAction, ETriggerEvent::Completed, this, &AMyPlayer::StopMove);
		
		EnhancedInput->BindAction(JumpAction, ETriggerEvent::Started, this, &AMyPlayer::StartJump);
		EnhancedInput->BindAction(JumpAction, ETriggerEvent::Completed, this, &AMyPlayer::StopJumpComplete);
		
		EnhancedInput->BindAction(FireAction, ETriggerEvent::Started, this, &AMyPlayer::Fire);
		
		EnhancedInput->BindAction(ScanSkillAction, ETriggerEvent::Started, this, &AMyPlayer::UseScanSkill);
		EnhancedInput->BindAction(TimeStopSkillAction, ETriggerEvent::Started, this, &AMyPlayer::UseTimeStopSkill);
	}
}

void AMyPlayer::Fire()
{
	if (!GetController()) return;
	
	//获取摄像机位置和方向
	FVector CamLoc;
	FRotator CamRot;
	GetController()->GetPlayerViewPoint(CamLoc, CamRot);
	
	//计算终点(射程10000)
	FVector EndLoc = CamLoc + (CamRot.Vector() * 10000.f);
	
	//忽略自己
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);
	
	//发射射线(使用Visibility通道)
	FHitResult HitResult;
	bool bHit = GetWorld()->LineTraceSingleByChannel
	(HitResult, CamLoc, EndLoc, ECC_Visibility, QueryParams);
	
	//画一条红线（持续2秒）
	DrawDebugLine(GetWorld(), CamLoc, EndLoc, FColor::Red, false, 2.f, 0.f, 1.5f);
	
	//如果打中了
	if (bHit && HitResult.GetActor())
	{
		//应用伤害
		UGameplayStatics::ApplyDamage(HitResult.GetActor(), 20.f, GetController(), this,
			UDamageType::StaticClass());
		
		//打中的地方画个黄球
		DrawDebugSphere(GetWorld(), HitResult.ImpactPoint, 10.f, 12, 
			FColor::Yellow, false, 2.f);
	}
}

void AMyPlayer::Look(const FInputActionValue& Value)
{
	FVector2D LookAxisValue = Value.Get<FVector2D>();
	if (Controller)
	{
		AddControllerYawInput(LookAxisValue.X);
		AddControllerPitchInput(LookAxisValue.Y);
		
		/*Player_Anim_AimPitch = GetControlRotation().Pitch;
		Player_Anim_AimYaw = 0.f;*/
		FRotator DeltaRot = GetControlRotation();
		DeltaRot.Normalize();
		
		
		Player_Anim_AimPitch = DeltaRot.Pitch;
		Player_Anim_AimYaw = DeltaRot.Yaw;
	}
	
}

void AMyPlayer::Move(const FInputActionValue& Value)
{
	
	
	FVector2D MovementVector = Value.Get<FVector2D>();
	if (GetController())
	{
		AddMovementInput(GetActorRightVector(), MovementVector.X);
		AddMovementInput(GetActorForwardVector(), MovementVector.Y);
		Player_Vector_X = MovementVector.X;
		Player_Vector_Y = MovementVector.Y;
		IsWalking = true;
	}
}

void AMyPlayer::StopMove(const FInputActionValue& Value)
{
	if (GetController())
	{
		IsWalking = false;
	}
}

void AMyPlayer::StartJump(const FInputActionValue& Value)
{
	Jump();
}

void AMyPlayer::StopJumpComplete(const FInputActionValue& Value)
{
	StopJumping();
}

void AMyPlayer::UseScanSkill()
{
	//使用寻路技能
	if (CurrentScanSkill && CurrentScanSkill->CanActivate())
	{
		CurrentScanSkill->ActivateSkill(this);
	}
}

void AMyPlayer::UseTimeStopSkill()
{
	//使用时停飞行器技能
	UE_LOG(LogTemp, Warning, TEXT("释放时停技能"));
	if (CurrentTimeStopSkill && CurrentTimeStopSkill->CanActivate())
	{
		CurrentTimeStopSkill->ActivateSkill(this);
	}
}


