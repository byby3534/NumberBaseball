#include "Game/NBGameModeBase.h"

#include "Game/NBGameStateBase.h"
#include "Player/NBPlayerController.h"
#include "EngineUtils.h"
#include "Player/NBPlayerState.h"

void ANBGameModeBase::BeginPlay()
{
	Super::BeginPlay();

	AnswerNumber = GenerateAnswer();
	UE_LOG(LogTemp, Error, TEXT("%s"), *AnswerNumber);
}
void ANBGameModeBase::OnPostLogin(AController* NewPlayer)
{
	Super::OnPostLogin(NewPlayer);

	ANBPlayerController* NBPlayerController = Cast<ANBPlayerController>(NewPlayer);
	if (IsValid(NBPlayerController) == true)
	{
		AllPlayerControllers.Add(NBPlayerController);
		ANBPlayerState* NBPlayerState = NBPlayerController->GetPlayerState<ANBPlayerState>();
		if (IsValid(NBPlayerState) == true)
		{
			NBPlayerState->PlayerNameString = TEXT("Player") + FString::FromInt(AllPlayerControllers.Num());
		}

		ANBGameStateBase* NBGameStateBase = GetGameState<ANBGameStateBase>();
		if (IsValid(NBGameStateBase) == true)
		{
			NBGameStateBase->MulticastRPCBroadcastLoginMessage(NBPlayerState->PlayerNameString);
			NBPlayerController->Client_RecieveNotifyString(NBPlayerState->PlayerNameString);
		}
	}
}

void ANBGameModeBase::PrintDebugMessageString(ANBPlayerController* InChattingPlayerController, const FString& InChatMessageString)
{
	if (IsValidGuessNumberString(InChatMessageString, InChattingPlayerController) == true)
	{
		FString CombineMessageString;
		FString JudgeResultString = JudgeResult(AnswerNumber, InChatMessageString);
		IncreaseGuessCount(InChattingPlayerController);

		// 시도 횟수 증가후 GetPlayerInfoString() 호출하여 Append
		ANBPlayerState* NBPlayerState = InChattingPlayerController->GetPlayerState<ANBPlayerState>();
		if (IsValid(NBPlayerState) == true)
		{
			CombineMessageString.Append(NBPlayerState->GetPlayerInfoString() + TEXT(": ") + InChatMessageString);
			CombineMessageString.Append(TEXT(" -> ") + JudgeResultString);
		}

		for (TActorIterator<ANBPlayerController> It(GetWorld()); It; ++It)
		{
			ANBPlayerController* NBPlayerController = *It;
			if (IsValid(NBPlayerController) == true)
			{
				NBPlayerController->ClientRPCPrintChatMessageString(CombineMessageString);

				JudgeGame(InChattingPlayerController, FCString::Atoi(*JudgeResultString.Left(1)));
			}
		}
	}
	else // 일반 챗팅
	{
		for (TActorIterator<ANBPlayerController> It(GetWorld()); It; ++It)
		{
			ANBPlayerController* NBPlayerController = *It;
			if (IsValid(NBPlayerController) == true)
			{
				NBPlayerController->ClientRPCPrintChatMessageString(InChatMessageString);
			}
		}
	}
}

FString ANBGameModeBase::GenerateAnswer()
{
	TArray<int32> Numbers;
	for (int32 i = 0; i <= 9; i++)
	{
		Numbers.Add(i);
	}

	FMath::RandInit(FDateTime::Now().GetTicks());
	Numbers = Numbers.FilterByPredicate([](int32 Num) { return  Num > 0; });

	FString Result;
	for (int32 i = 0; i < 3; i++)
	{
		int32 Index = FMath::RandRange(0, Numbers.Num() - 1);
		Result.Append(FString::FromInt(Numbers[Index]));
		Numbers.RemoveAt(Index);
	}
	return Result;
}

bool ANBGameModeBase::IsValidGuessNumberString(const FString& InNumberString, ANBPlayerController* InChattingPlayerController)
{
	// 3자리 인지 확인
	if (InNumberString.Len() != 3)
	{
		return false;
	}

	// 모두 숫자인지 확인
	for (TCHAR Ch : InNumberString)
	{
		if (!FChar::IsDigit(Ch))
		{
			return false;
		}
	}

	// 중복 숫자가 없는지 확인
	TSet<TCHAR> UniqueDigits;
	for (TCHAR Ch : InNumberString)
	{
		if (UniqueDigits.Contains(Ch))
		{
			return false;
		}
		UniqueDigits.Add(Ch);
	}

	// 기회 횟수 확인
	ANBPlayerState* NBPlayerState = InChattingPlayerController->GetPlayerState<ANBPlayerState>();
	if (IsValid(NBPlayerState) == true)
	{
		if (NBPlayerState->CurrentGuessCount >= NBPlayerState->MaxGuessCount)
		{
			return false;
		}
	}

	return true;
}

FString ANBGameModeBase::JudgeResult(const FString& InAnswerNumber, const FString& InGuessNumberString)
{
	int32 StrikeCount = 0;
	int32 BallCount = 0;

	for (int32 i = 0; i < 3; i++)
	{
		if (InAnswerNumber[i] == InGuessNumberString[i])
		{
			StrikeCount++;
		}
		else
		{
			FString GuessChar = FString::Printf(TEXT("%c"), InGuessNumberString[i]);
			if (AnswerNumber.Contains(GuessChar))
			{
				BallCount++;
			}
		}
	}

	if (StrikeCount == 0 && BallCount == 0)
	{
		return TEXT("OUT");
	}
	return FString::Printf(TEXT("%dS%dB"), StrikeCount, BallCount);
}

void ANBGameModeBase::IncreaseGuessCount(ANBPlayerController* InChattingPlayerController)
{
	ANBPlayerState* NBPlayerState = InChattingPlayerController->GetPlayerState<ANBPlayerState>();
	if (IsValid(NBPlayerState) == true)
	{
		NBPlayerState->CurrentGuessCount++;
	}
}

void ANBGameModeBase::ResetGame()
{
	AnswerNumber = GenerateAnswer();

	for (const auto& NBPlayerController : AllPlayerControllers)
	{
		ANBPlayerState* NBPlayerState = NBPlayerController->GetPlayerState<ANBPlayerState>();
		if (IsValid(NBPlayerState) == true)
		{
			NBPlayerState->CurrentGuessCount = 0;
		}
	}
}

void ANBGameModeBase::JudgeGame(ANBPlayerController* InChattingPlayerController, int32 InStrikeCount)
{
	if (InStrikeCount == 3)
	{
		ANBPlayerState* NBPlayerState = InChattingPlayerController->GetPlayerState<ANBPlayerState>();
		for (const auto& NBPlayerController : AllPlayerControllers)
		{
			if (IsValid(NBPlayerState) == true)
			{
				// 우승자 화면에 표기
				FString CombineMessageString = NBPlayerState->PlayerNameString + TEXT(" has won the game");
				NBPlayerController->Client_RecieveNotifyString(CombineMessageString);
				ResetGame();
			}
		}
	}
	else
	{
		bool bIsDraw = true;

		// 모두 시도 횟수 소모 한 경우 무승부
		for (const auto& NBPlayerController : AllPlayerControllers)
		{
			ANBPlayerState* NBPlayerState = NBPlayerController->GetPlayerState<ANBPlayerState>();
			if (IsValid(NBPlayerState) == true)
			{
				if (NBPlayerState->CurrentGuessCount < NBPlayerState->MaxGuessCount)
				{
					bIsDraw = false;
					break;
				}
			}
		}

		if (bIsDraw == true)
		{
			for (const auto& NBPlayerController : AllPlayerControllers)
			{
				// 무승부 공지 출력
				NBPlayerController->Client_RecieveNotifyString(TEXT("Draw..."));
				ResetGame();
			}
		}
	}
}
