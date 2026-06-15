#include "Player/BaseballPlayerState.h"

#include "Net/UnrealNetwork.h"

ABaseballPlayerState::ABaseballPlayerState()
{
    PlayerNameString = TEXT("None");

    CurrentGuessCount = 0;

    MaxGuessCount = 3;

    bReplicates = true;
}

void ABaseballPlayerState::GetLifetimeReplicatedProps(
    TArray<FLifetimeProperty>& OutLifetimeProps
) const
{
    Super::GetLifetimeReplicatedProps(
        OutLifetimeProps
    );

    DOREPLIFETIME(
        ABaseballPlayerState,
        PlayerNameString
    );

    DOREPLIFETIME(
        ABaseballPlayerState,
        CurrentGuessCount
    );

    DOREPLIFETIME(
        ABaseballPlayerState,
        MaxGuessCount
    );
}

FString ABaseballPlayerState::GetPlayerInfoString()
{
    return
        PlayerNameString
        + TEXT("(")
        + FString::FromInt(CurrentGuessCount)
        + TEXT("/")
        + FString::FromInt(MaxGuessCount)
        + TEXT(")");
}