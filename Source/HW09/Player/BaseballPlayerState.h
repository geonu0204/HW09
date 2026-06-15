#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "BaseballPlayerState.generated.h"

UCLASS()
class HW09_API ABaseballPlayerState : public APlayerState
{
    GENERATED_BODY()

public:

    ABaseballPlayerState();

    virtual void GetLifetimeReplicatedProps(
        TArray<FLifetimeProperty>& OutLifetimeProps
    ) const override;

    FString GetPlayerInfoString();

public:

    UPROPERTY(Replicated)
    FString PlayerNameString;

    UPROPERTY(Replicated)
    int32 CurrentGuessCount;

    UPROPERTY(Replicated)
    int32 MaxGuessCount;
};