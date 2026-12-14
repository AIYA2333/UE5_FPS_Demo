#pragma once
#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "SkillData.generated.h"

USTRUCT(BlueprintType)
struct FSkillDataRow : public FTableRowBase
{
	GENERATED_BODY()
	
public:
	//技能名字
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill")
	FString SkillName;
	
	//技能CD
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill")
	float CooldownTime;
	
	//技能图标
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill")
	UTexture2D* SkillIcon;
};
