// Fill out your copyright notice in the Description page of Project Settings.


#include "DemoGameMode.h"

#include "Character/MyPlayer.h"

ADemoGameMode::ADemoGameMode()
{
	//构造函数，C++中默认初始值
	DefaultPawnClass = AMyPlayer::StaticClass();
}

void ADemoGameMode::BeginPlay()
{
	Super::BeginPlay();
}
