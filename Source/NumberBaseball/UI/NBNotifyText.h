#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "NBNotifyText.generated.h"

class UTextBlock;

UCLASS()
class NUMBERBASEBALL_API UNBNotifyText : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> NotifyTextBlock;

	UFUNCTION(BlueprintCallable)
	void SetNotifyText(const FString& NewText);
};
