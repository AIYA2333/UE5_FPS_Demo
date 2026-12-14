// Fill out your copyright notice in the Description page of Project Settings.


#include "Skill/MySkillBase.h"

void UMySkillBase::InitializeSkill()
{
	if (SkillDataRow.IsNull()) return;
	
	FSkillDataRow* RowData = SkillDataRow.DataTable->FindRow<FSkillDataRow>(
		SkillDataRow.RowName,
		TEXT("SkillInit"),
		false);
	
	if (RowData)
	{
		CurrentSkillData = *RowData;
		MaxCooldown = CurrentSkillData.CooldownTime;
	}
}

bool UMySkillBase::ActivateSkill(AActor* OwnerActor)
{
	if (!CanActivate()) return false;
	UE_LOG(LogTemp, Warning, TEXT("UseSkill"));
	//通过CD检查，开始冷却
	StartCooldown();
	return true;
}

void UMySkillBase::ApplyAreaSlow(AActor* OwnerActor, const FVector& Center, float Radius, float Duration,
	float SlowScale)
{
}

void UMySkillBase::StartCooldown()
{
	if (CurrentCooldown == 0.f)
	{
		CurrentCooldown = CurrentSkillData.CooldownTime;
		
		UWorld* World = GetWorld();
		if (World)
		{
			World->GetTimerManager().SetTimer(
				CooldownTimerHandle, 
				this, 
				&UMySkillBase::OnCooldownFinished, 
				CurrentSkillData.CooldownTime, 
				false
			);
			OnSkillCooldownStarted.Broadcast(CurrentSkillData.CooldownTime);
		}
	}
	
}

void UMySkillBase::OnCooldownFinished()
{
	CurrentCooldown = 0.f;
	UE_LOG(LogTemp, Warning, TEXT("CooldownFinished"));
}
