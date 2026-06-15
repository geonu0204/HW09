#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "BaseballGameMode.generated.h"

class ABaseballPlayerController;

UCLASS()
class HW09_API ABaseballGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:

    virtual void BeginPlay() override;

    FString GenerateSecretNumber();

    bool IsGuessNumberString(
        const FString& InNumberString
    );

    FString JudgeResult(
        const FString& InSecretNumberString,
        const FString& InGuessNumberString
    );

    void PrintChatMessageString(
        class ABaseballPlayerController* InChattingPlayerController, const FString& InChatMessageString);

    void IncreaseGuessCount(
        class ABaseballPlayerController* InChattingPlayerController);

    void ResetGame();

    void JudgeGame(
        class ABaseballPlayerController* InChattingPlayerController, int32 InStrikeCount);

    virtual void OnPostLogin(AController* NewPlayer) override;

protected:

    FString SecretNumberString;

    TArray<TObjectPtr<class ABaseballPlayerController>>
        AllPlayerControllers;
};