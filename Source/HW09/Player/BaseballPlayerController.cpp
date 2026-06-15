#include "Player/BaseballPlayerController.h"

#include "UI/BaseballChatInput.h"
#include "Player/BaseballPlayerState.h"
#include "Game/BaseballGameMode.h"

#include "Net/UnrealNetwork.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/Engine.h"

ABaseballPlayerController::ABaseballPlayerController()
{
    bReplicates = true;
}

void ABaseballPlayerController::BeginPlay()
{
    Super::BeginPlay();

    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(
            -1,
            5.f,
            FColor::Red,
            TEXT("BeginPlay")
        );
    }

    if (IsLocalController() == false)
    {
        return;
    }

    FInputModeUIOnly InputMode;
    SetInputMode(InputMode);

    if (IsValid(ChatInputWidgetClass))
    {
        ChatInputWidgetInstance =
            CreateWidget<UBaseballChatInput>(
                this,
                ChatInputWidgetClass
            );

        if (IsValid(ChatInputWidgetInstance))
        {
            GEngine->AddOnScreenDebugMessage(
                -1,
                5.f,
                FColor::Green,
                TEXT("Widget Created")
            );

            ChatInputWidgetInstance->AddToViewport();
        }
    }
}

void ABaseballPlayerController::SetChatMessageString(
    const FString& InChatMessageString
)
{
    ChatMessageString =
        InChatMessageString;

    if (IsLocalController())
    {
        ABaseballPlayerState* BaseballPS =
            GetPlayerState<ABaseballPlayerState>();

        if (IsValid(BaseballPS))
        {
            FString CombinedString =
                BaseballPS->GetPlayerInfoString()
                + TEXT(": ")
                + InChatMessageString;

            ServerRPCPrintChatMessageString(
                CombinedString
            );
        }
    }
}

void ABaseballPlayerController::PrintChatMessageString(
    const FString& InChatMessageString
)
{
    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(
            -1,
            10.f,
            FColor::Green,
            InChatMessageString
        );
    }
}

void ABaseballPlayerController::ServerRPCPrintChatMessageString_Implementation(
    const FString& InChatMessageString
)
{
    ABaseballGameMode* GM =
        Cast<ABaseballGameMode>(
            UGameplayStatics::GetGameMode(this)
        );

    if (IsValid(GM))
    {
        GM->PrintChatMessageString(
            this,
            InChatMessageString
        );
    }
}

void ABaseballPlayerController::ClientRPCPrintChatMessageString_Implementation(
    const FString& InChatMessageString
)
{
    PrintChatMessageString(
        InChatMessageString
    );
}

void ABaseballPlayerController::GetLifetimeReplicatedProps(
    TArray<FLifetimeProperty>& OutLifetimeProps
) const
{
    Super::GetLifetimeReplicatedProps(
        OutLifetimeProps
    );

    DOREPLIFETIME(
        ThisClass,
        NotificationText
    );
}