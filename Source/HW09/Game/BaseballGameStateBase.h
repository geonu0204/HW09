#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "BaseballGameStateBase.generated.h"

UCLASS()
class HW09_API ABaseballGameStateBase : public AGameStateBase
{
    GENERATED_BODY()

public:

    UFUNCTION(NetMulticast, Reliable)
    void MulticastRPCBroadcastLoginMessage(
        const FString& InNameString
    );
};