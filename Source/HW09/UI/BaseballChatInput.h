#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Types/SlateEnums.h"
#include "BaseballChatInput.generated.h"

class UEditableTextBox;
class UScrollBox;
class UBaseballChatMessage;

UCLASS()
class HW09_API UBaseballChatInput : public UUserWidget
{
    GENERATED_BODY()

public:

    virtual void NativeConstruct() override;

    virtual void NativeDestruct() override;

protected:

    UFUNCTION()
    void OnChatInputTextCommitted(
        const FText& Text,
        ETextCommit::Type CommitMethod
    );

public:

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UEditableTextBox>
        EditableTextBox_ChatInput;

public:

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UScrollBox>
        ScrollBox_ChatLog;

    UPROPERTY(EditDefaultsOnly)
    TSubclassOf<UBaseballChatMessage>
        ChatMessageWidgetClass;

    void AddChatMessage(
        const FString& InMessage
    );
};