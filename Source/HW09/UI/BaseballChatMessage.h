#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "BaseballChatMessage.generated.h"

class UTextBlock;

UCLASS()
class HW09_API UBaseballChatMessage : public UUserWidget
{
    GENERATED_BODY()

public:

    void SetMessage(
        const FString& InMessage
    );

public:

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UTextBlock>
        TextBlock_Message;
};