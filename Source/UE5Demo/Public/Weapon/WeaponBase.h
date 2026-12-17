// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WeaponBase.generated.h"

UCLASS()
class UE5DEMO_API AWeaponBase : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWeaponBase();
	
	//获取枪口位置
	UFUNCTION(BlueprintPure, Category = "Weapon")
	FVector GetMuzzleLocation() const;
	
	//获取左手握持位置
	UFUNCTION(BlueprintPure, Category = "Weapon")
	FVector GetLeftHandGripLocation() const;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	//武器的骨骼网格体
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USkeletalMeshComponent* WeaponMesh;
	
	//枪口插槽名称（在枪的骨骼上建好的Socket名字，比如“Muzzle"）
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
	FName MuzzleSocketName;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
