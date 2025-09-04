// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/NBNotifyText.h"
#include "Components/TextBlock.h"

void UNBNotifyText::SetNotifyText(const FString& NewText)
{
	if (IsValid(NotifyTextBlock) == true)
	{
		NotifyTextBlock->SetText(FText::FromString(NewText));
	}
}
