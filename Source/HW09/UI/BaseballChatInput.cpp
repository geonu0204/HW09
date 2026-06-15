#include "UI/BaseballChatInput.h"

#include "Components/EditableTextBox.h"
#include "Player/BaseballPlayerController.h"
#include "Components/ScrollBox.h"
#include "UI/BaseballChatMessage.h"

void UBaseballChatInput::NativeConstruct()
{
    Super::NativeConstruct();

    if (!EditableTextBox_ChatInput)
    {
        return;
    }

    EditableTextBox_ChatInput
        ->OnTextCommitted
        .AddDynamic(
            this,
            &ThisClass::OnChatInputTextCommitted
        );
}

void UBaseballChatInput::NativeDestruct()
{
    Super::NativeDestruct();

    if (!EditableTextBox_ChatInput)
    {
        return;
    }

    EditableTextBox_ChatInput
        ->OnTextCommitted
        .RemoveDynamic(
            this,
            &ThisClass::OnChatInputTextCommitted
        );
}

void UBaseballChatInput::OnChatInputTextCommitted(
    const FText& Text,
    ETextCommit::Type CommitMethod
)
{
    UE_LOG(LogTemp, Warning, TEXT("ENTER PRESSED"));

    if (CommitMethod != ETextCommit::OnEnter)
    {
        return;
    }

    ABaseballPlayerController* PC =
        Cast<ABaseballPlayerController>(
            GetOwningPlayer()
        );

    if (IsValid(PC))
    {
        PC->SetChatMessageString(
            Text.ToString()
        );
    }

    EditableTextBox_ChatInput->SetText(
        FText()
    );
}

void UBaseballChatInput::AddChatMessage(
    const FString& InMessage
)
{
    if (!IsValid(ScrollBox_ChatLog))
    {
        return;
    }

    if (!IsValid(ChatMessageWidgetClass))
    {
        return;
    }

    UBaseballChatMessage* MessageWidget =
        CreateWidget<UBaseballChatMessage>(
            GetWorld(),
            ChatMessageWidgetClass
        );

    if (!IsValid(MessageWidget))
    {
        return;
    }

    MessageWidget->SetMessage(
        InMessage
    );

    ScrollBox_ChatLog->AddChild(
        MessageWidget
    );

    ScrollBox_ChatLog->ScrollToEnd();
}