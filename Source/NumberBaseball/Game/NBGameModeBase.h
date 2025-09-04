#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "NBGameModeBase.generated.h"

class ANBPlayerController;

UCLASS()
class NUMBERBASEBALL_API ANBGameModeBase : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	virtual void BeginPlay() override;

	virtual void OnPostLogin(AController* NewPlayer) override;

	void PrintDebugMessageString(ANBPlayerController* InChattingPlayerController, const FString& InChatMessageString);

	FString GenerateAnswer();

	bool IsValidGuessNumberString(const FString& InNumberString, ANBPlayerController* InChattingPlayerController);

	FString JudgeResult(const FString& InAnswerNumber, const FString& InGuessNumberString);

	void IncreaseGuessCount(ANBPlayerController* InChattingPlayerController);

	void ResetGame();

	void JudgeGame(ANBPlayerController* InChattingPlayerController, int32 InStrikeCount);
protected:
	FString AnswerNumber;

	TArray<TObjectPtr<ANBPlayerController>> AllPlayerControllers;
};
