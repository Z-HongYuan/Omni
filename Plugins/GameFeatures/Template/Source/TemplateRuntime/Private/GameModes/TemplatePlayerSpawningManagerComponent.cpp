// Copyright © 2026 张鸿源. All Rights Reserved.

#include "GameModes/TemplatePlayerSpawningManagerComponent.h"

#include "Engine/World.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/PlayerController.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(TemplatePlayerSpawningManagerComponent)

namespace
{
	constexpr float SpawnRetryDelay = 0.5f;
}

UTemplatePlayerSpawningManagerComponent::UTemplatePlayerSpawningManagerComponent(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

bool UTemplatePlayerSpawningManagerComponent::IsRestartPending(APlayerController* Player) const
{
	return PendingRestarts.Contains(Player);
}

void UTemplatePlayerSpawningManagerComponent::QueueRespawn(APlayerController* Player)
{
	ScheduleRestart(Player, FMath::Max(0.1f, RespawnDelay));
}

void UTemplatePlayerSpawningManagerComponent::QueueSpawnRetry(APlayerController* Player)
{
	ScheduleRestart(Player, SpawnRetryDelay);
}

void UTemplatePlayerSpawningManagerComponent::ScheduleRestart(APlayerController* Player, float Delay)
{
	if (!IsValid(Player) || !GetOwner()->HasAuthority() || IsRestartPending(Player))
	{
		return;
	}

	FTimerHandle& Timer = PendingRestarts.Add(Player);
	GetWorld()->GetTimerManager().SetTimer(Timer,
		FTimerDelegate::CreateUObject(this, &ThisClass::RestartWaitingPlayer, TWeakObjectPtr<APlayerController>(Player)),
		Delay, false);
}

void UTemplatePlayerSpawningManagerComponent::RestartWaitingPlayer(TWeakObjectPtr<APlayerController> WaitingPlayer)
{
	PendingRestarts.Remove(WaitingPlayer);
	APlayerController* Player = WaitingPlayer.Get();
	AGameModeBase* GameMode = GetWorld()->GetAuthGameMode();
	if (Player && GameMode)
	{
		GameMode->RestartPlayer(Player);
	}
}

void UTemplatePlayerSpawningManagerComponent::CancelRestart(APlayerController* Player)
{
	FTimerHandle Timer;
	if (Player && PendingRestarts.RemoveAndCopyValue(Player, Timer))
	{
		GetWorld()->GetTimerManager().ClearTimer(Timer);
	}
}

void UTemplatePlayerSpawningManagerComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	GetWorld()->GetTimerManager().ClearAllTimersForObject(this);
	PendingRestarts.Reset();
	Super::EndPlay(EndPlayReason);
}
