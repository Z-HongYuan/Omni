// Copyright © 2026 张鸿源. All Rights Reserved.

#include "AbilitySystem/Abilities/TemplateGameplayAbility_Death.h"

#include "Engine/World.h"
#include "GameFramework/GameStateBase.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "GameModes/TemplatePlayerSpawningManagerComponent.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(TemplateGameplayAbility_Death)

UTemplateGameplayAbility_Death::UTemplateGameplayAbility_Death(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

void UTemplateGameplayAbility_Death::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	if (!ActorInfo->IsNetAuthority() || !IsActive())
	{
		return;
	}

	const APawn* Pawn = Cast<APawn>(ActorInfo->AvatarActor.Get());
	APlayerController* Player = Pawn ? Pawn->GetController<APlayerController>() : nullptr;
	EndAbility(Handle, ActorInfo, ActivationInfo, true, false);

	// 框架处理旧 Pawn 的退场，Template 只安排下一次出生。
	const AGameStateBase* GameState = GetWorld()->GetGameState();
	if (UTemplatePlayerSpawningManagerComponent* SpawningManager = GameState ? GameState->FindComponentByClass<UTemplatePlayerSpawningManagerComponent>() : nullptr)
	{
		SpawningManager->QueueRespawn(Player);
	}
}
