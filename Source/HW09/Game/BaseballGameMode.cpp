#include "Game/BaseballGameMode.h"

#include "Player/BaseballPlayerController.h"
#include "Player/BaseballPlayerState.h"

#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"

void ABaseballGameMode::BeginPlay()
{
    Super::BeginPlay();

    SecretNumberString =
        GenerateSecretNumber();

    UE_LOG(
        LogTemp,
        Warning,
        TEXT("Secret Number : %s"),
        *SecretNumberString
    );
}

FString ABaseballGameMode::GenerateSecretNumber()
{
    TArray<int32> Numbers;

    for (int32 i = 1; i <= 9; i++)
    {
        Numbers.Add(i);
    }

    FString Result;

    for (int32 i = 0; i < 3; i++)
    {
        int32 Index =
            FMath::RandRange(
                0,
                Numbers.Num() - 1
            );

        Result.Append(
            FString::FromInt(
                Numbers[Index]
            )
        );

        Numbers.RemoveAt(Index);
    }

    return Result;
}

bool ABaseballGameMode::IsGuessNumberString(
    const FString& InNumberString
)
{
    if (InNumberString.Len() != 3)
    {
        return false;
    }

    TSet<TCHAR> UniqueDigits;

    for (TCHAR Digit : InNumberString)
    {
        if (!FChar::IsDigit(Digit))
        {
            return false;
        }

        if (Digit == '0')
        {
            return false;
        }

        UniqueDigits.Add(Digit);
    }

    return UniqueDigits.Num() == 3;
}

FString ABaseballGameMode::JudgeResult(const FString& InSecretNumberString, const FString& InGuessNumberString)
{
    int32 StrikeCount = 0;
    int32 BallCount = 0;

    for (int32 i = 0; i < 3; i++)
    {
        if (InSecretNumberString[i] ==
            InGuessNumberString[i])
        {
            StrikeCount++;
        }
        else
        {
            FString GuessChar =
                FString::Printf(
                    TEXT("%c"),
                    InGuessNumberString[i]
                );

            if (InSecretNumberString.Contains(
                GuessChar))
            {
                BallCount++;
            }
        }
    }

    if (StrikeCount == 0 &&
        BallCount == 0)
    {
        return TEXT("OUT");
    }

    return FString::Printf(
        TEXT("%dS%dB"),
        StrikeCount,
        BallCount
    );
}

void ABaseballGameMode::PrintChatMessageString(ABaseballPlayerController* InChattingPlayerController, const FString& InChatMessageString)
{
    FString GuessNumberString =
        InChatMessageString.Right(3);

    if (IsGuessNumberString(
        GuessNumberString))
    {
        FString JudgeString =
            JudgeResult(
                SecretNumberString,
                GuessNumberString
            );

        IncreaseGuessCount(
            InChattingPlayerController
        );

        FString CombinedString =
            InChatMessageString +
            TEXT(" -> ") +
            JudgeString;

        for (auto PC : AllPlayerControllers)
        {
            if (IsValid(PC))
            {
                PC->ClientRPCPrintChatMessageString(
                    CombinedString
                );
            }
        }

        int32 StrikeCount = 0;

        if (JudgeString != TEXT("OUT"))
        {
            StrikeCount =
                FCString::Atoi(
                    *JudgeString.Left(1)
                );
        }

        JudgeGame(
            InChattingPlayerController,
            StrikeCount
        );
    }
    else
    {
        InChattingPlayerController
            ->ClientRPCPrintChatMessageString(
                TEXT("Retry")
            );
    }
}

void ABaseballGameMode::IncreaseGuessCount(ABaseballPlayerController* InChattingPlayerController)
{
    if (!IsValid(InChattingPlayerController))
    {
        return;
    }

    ABaseballPlayerState* BaseballPS =
        InChattingPlayerController
        ->GetPlayerState<
        ABaseballPlayerState>();

    if (IsValid(BaseballPS))
    {
        BaseballPS->CurrentGuessCount++;
    }
}

void ABaseballGameMode::ResetGame()
{
    SecretNumberString =
        GenerateSecretNumber();

    for (auto PC : AllPlayerControllers)
    {
        if (!IsValid(PC))
        {
            continue;
        }

        ABaseballPlayerState* BaseballPS =
            PC->GetPlayerState<
            ABaseballPlayerState>();

        if (IsValid(BaseballPS))
        {
            BaseballPS->CurrentGuessCount = 0;
        }
    }

    UE_LOG(
        LogTemp,
        Warning,
        TEXT("New Secret Number : %s"),
        *SecretNumberString
    );
}

void ABaseballGameMode::JudgeGame(ABaseballPlayerController* InChattingPlayerController, int32 InStrikeCount)
{
    if (InStrikeCount == 3)
    {
        ABaseballPlayerState* WinnerPS =
            InChattingPlayerController
            ->GetPlayerState<
            ABaseballPlayerState>();

        if (IsValid(WinnerPS))
        {
            FString Message =
                WinnerPS->PlayerNameString +
                TEXT(" WIN!");

            for (auto PC : AllPlayerControllers)
            {
                if (IsValid(PC))
                {
                    PC->ClientRPCPrintChatMessageString(
                        Message
                    );
                }
            }
        }

        ResetGame();
        return;
    }

    bool bDraw = true;

    for (auto PC : AllPlayerControllers)
    {
        if (!IsValid(PC))
        {
            continue;
        }

        ABaseballPlayerState* PS =
            PC->GetPlayerState<
            ABaseballPlayerState>();

        if (IsValid(PS))
        {
            if (PS->CurrentGuessCount <
                PS->MaxGuessCount)
            {
                bDraw = false;
                break;
            }
        }
    }

    if (bDraw)
    {
        for (auto PC : AllPlayerControllers)
        {
            if (IsValid(PC))
            {
                PC->ClientRPCPrintChatMessageString(
                    TEXT("DRAW!")
                );
            }
        }

        ResetGame();
    }
}

void ABaseballGameMode::OnPostLogin(
    AController* NewPlayer
)
{
    Super::OnPostLogin(NewPlayer);

    ABaseballPlayerController* BaseballPC =
        Cast<ABaseballPlayerController>(
            NewPlayer
        );

    if (IsValid(BaseballPC))
    {
        AllPlayerControllers.Add(
            BaseballPC
        );

        ABaseballPlayerState* BaseballPS =
            BaseballPC->GetPlayerState<
            ABaseballPlayerState>();

        if (IsValid(BaseballPS))
        {
            BaseballPS->PlayerNameString =
                TEXT("Player")
                + FString::FromInt(
                    AllPlayerControllers.Num()
                );
        }
    }
}
