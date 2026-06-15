#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "BaseballPlayerController.generated.h"

class UBaseballChatInput;
class UUserWidget;

UCLASS()
class HW09_API ABaseballPlayerController : public APlayerController
{
    GENERATED_BODY()

public:

    ABaseballPlayerController();

    virtual void BeginPlay() override;

    void SetChatMessageString(
        const FString& InChatMessageString
    );

    void PrintChatMessageString(
        const FString& InChatMessageString
    );

    UFUNCTION(Client, Reliable)
    void ClientRPCPrintChatMessageString(
        const FString& InChatMessageString
    );

    UFUNCTION(Server, Reliable)
    void ServerRPCPrintChatMessageString(
        const FString& InChatMessageString
    );

    virtual void GetLifetimeReplicatedProps(
        TArray<FLifetimeProperty>& OutLifetimeProps
    ) const override;

protected:

    UPROPERTY(EditDefaultsOnly)
    TSubclassOf<UBaseballChatInput>
        ChatInputWidgetClass;

    UPROPERTY()
    TObjectPtr<UBaseballChatInput>
        ChatInputWidgetInstance;

    FString ChatMessageString;

public:

    UPROPERTY(Replicated, BlueprintReadOnly)
    FText NotificationText;
};