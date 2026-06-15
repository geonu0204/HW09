#include "UI/BaseballChatMessage.h"

#include "Components/TextBlock.h"

void UBaseballChatMessage::SetMessage(
    const FString& InMessage
)
{
    if (TextBlock_Message)
    {
        TextBlock_Message->SetText(
            FText::FromString(
                InMessage
            )
        );
    }
}