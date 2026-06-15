#include "Game/BaseballGameStateBase.h"

#include "Kismet/GameplayStatics.h"
#include "Player/BaseballPlayerController.h"

void ABaseballGameStateBase::MulticastRPCBroadcastLoginMessage_Implementation(
    const FString& InNameString
)
{
    if (HasAuthority() == false)
    {
        APlayerController* PC =
            UGameplayStatics::GetPlayerController(
                GetWorld(),
                0
            );

        if (IsValid(PC))
        {
            ABaseballPlayerController* BaseballPC =
                Cast<ABaseballPlayerController>(PC);

            if (IsValid(BaseballPC))
            {
                FString Message =
                    InNameString +
                    TEXT(" joined the game.");

                //BaseballPC->PrintChatMessageString(Message);
            }
        }
    }
}