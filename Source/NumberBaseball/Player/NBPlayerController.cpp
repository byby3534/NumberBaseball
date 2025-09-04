// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/NBPlayerController.h"

#include "UI/NBChatInput.h"
#include "UI/NBNotifyText.h"
#include "Kismet/KismetSystemLibrary.h"
#include "EngineUtils.h"
#include "NumberBaseball.h"
#include "Kismet/GameplayStatics.h"
#include "Game/NBGameModeBase.h"

void ANBPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (IsLocalController() == false)
	{
		return;
	}

	// UI모드로 설정
	FInputModeUIOnly InputModeUIOnly;
	SetInputMode(InputModeUIOnly);

	// 뷰포트 추가

	// 1. 채팅 위젯 추가
	if (IsValid(ChatInputWidgetClass) == true)
	{
		ChatInputWidgetInstance = CreateWidget<UNBChatInput>(this, ChatInputWidgetClass);
		if (IsValid(ChatInputWidgetInstance) == true)
		{
			ChatInputWidgetInstance->AddToViewport();
		}
	}

	// 2. 알림 위젯 추가
	if (IsValid(NotifiyTextWidgetClass) == true)
	{
		NotifiyTextWidgetInstance = CreateWidget<UNBNotifyText>(this, NotifiyTextWidgetClass);
		if (IsValid(NotifiyTextWidgetInstance) == true)
		{
			NotifiyTextWidgetInstance->AddToViewport();
		}
	}
}

void ANBPlayerController::SetChatMessageString(const FString& InChatMessageString)
{
	ChatMessageString = InChatMessageString;

	if (IsLocalController() == true)
	{
		ServerRPCPrintChatMessageString(InChatMessageString);
	}
}

void ANBPlayerController::PrintChatMessageString(const FString& InChatMessageString)
{
	// UKismetSystemLibrary::PrintString(this, ChatMessageString, true, true, FLinearColor::Red, 5.0f);

	NBFunctionLibrary::MyPrintString(this, InChatMessageString, 10.0f);
}

void ANBPlayerController::Client_RecieveNotifyString_Implementation(const FString& InNotifyString)
{
	if (IsValid(NotifiyTextWidgetInstance) == true)
	{
		NotifiyTextWidgetInstance->SetNotifyText(InNotifyString);
	}
}

// 서버에서 이 함수를 호출하여 사용하는 함수
void ANBPlayerController::ClientRPCPrintChatMessageString_Implementation(const FString& InChatMessageString)
{
	PrintChatMessageString(InChatMessageString);
}

// 클라이언트->서버
void ANBPlayerController::ServerRPCPrintChatMessageString_Implementation(const FString& InChatMessageString)
{
	/*for (TActorIterator<ANBPlayerController> It(GetWorld()); It; ++It)
	{
		ANBPlayerController* NBPlayerController = *It;
		if (IsValid(NBPlayerController) == true)
		{
			NBPlayerController->ClientRPCPrintChatMessageString(InChatMessageString);
		}
	}*/

	AGameModeBase* GM = UGameplayStatics::GetGameMode(this);
	if (IsValid(GM) == true)
	{
		ANBGameModeBase* NBGameModeBase = Cast<ANBGameModeBase>(GM);
		if (IsValid(NBGameModeBase) == true)
		{
			NBGameModeBase->PrintDebugMessageString(this, InChatMessageString);
		}
	}
}