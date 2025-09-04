// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
class NBFunctionLibrary
{
public:
	static void MyPrintString(const AActor* InWorldContextActor, const FString& InString, float InTimeToDisplay = 1.f, FColor InColor = FColor::Cyan)
	{
		if (IsValid(GEngine) == true && IsValid(InWorldContextActor) == true)
		{
			if (InWorldContextActor->GetNetMode() == NM_Client || InWorldContextActor->GetNetMode() == NM_ListenServer)
			{
				GEngine->AddOnScreenDebugMessage(-1, InTimeToDisplay, InColor, InString);
			}
			else
			{
				UE_LOG(LogTemp, Warning, TEXT("%s"), *InString);
			}
		}
	}

	static FString GetNetModeString(const AActor* InWorldContextActor)
	{
		if (IsValid(InWorldContextActor) == true)
		{
			switch (InWorldContextActor->GetNetMode())
			{
			case NM_Standalone:
				return FString(TEXT("Standalone"));
			case NM_DedicatedServer:
				return FString(TEXT("DedicatedServer"));
			case NM_ListenServer:
				return FString(TEXT("ListenServer"));
			case NM_Client:
				return FString(TEXT("Client"));
			default:
				break;
			}
		}
		return FString(TEXT("Unknown"));
	}

	static FString GetRoleString(const AActor* InActor)
	{
		FString RoleString = TEXT("None");

		if (IsValid(InActor) == true)
		{
			FString LocalRoleString = UEnum::GetValueAsString(TEXT("Engine.ENetRole"), InActor->GetLocalRole());
			FString RemoteRoleString = UEnum::GetValueAsString(TEXT("Engine.ENetRole"), InActor->GetRemoteRole());

			RoleString = FString::Printf(TEXT("LocalRole: %s, RemoteRole: %s"), *LocalRoleString, *RemoteRoleString);
		}
		return RoleString;
	}
};
