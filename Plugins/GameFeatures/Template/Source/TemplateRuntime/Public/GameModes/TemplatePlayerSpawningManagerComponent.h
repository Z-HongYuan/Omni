// Copyright © 2026 张鸿源. All Rights Reserved.

#pragma once

#include "Components/ExpPlayerSpawningManagerComponent.h"
#include "TimerManager.h"
#include "TemplatePlayerSpawningManagerComponent.generated.h"

#define UE_API TEMPLATERUNTIME_API

class APlayerController;

/** Template 的服务器出生管理组件，复用 Experience 选点并管理死亡后的重生等待。 */
UCLASS(MinimalAPI, Blueprintable)
class UTemplatePlayerSpawningManagerComponent : public UExpPlayerSpawningManagerComponent
{
	GENERATED_BODY()

public:
	/** 初始化 Experience 出生管理组件。 */
	UE_API UTemplatePlayerSpawningManagerComponent(const FObjectInitializer& ObjectInitializer);

	/** 玩家正在等待重生或等待重新检查出生点时返回 true。 */
	UE_API bool IsRestartPending(APlayerController* Player) const;

	/** Template 的死亡能力完成后安排重生。 */
	UE_API void QueueRespawn(APlayerController* Player);

	/** 生成失败或暂时无点可选时，稍后再走引擎重生入口。 */
	UE_API void QueueSpawnRetry(APlayerController* Player);

	/** 玩家退出时取消其重生计时器。 */
	UE_API void CancelRestart(APlayerController* Player);

protected:
	/** 卸载玩法组件时取消所有重生计时器。 */
	UE_API virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	/** 死亡完成后等待新 Pawn 的秒数。 */
	UPROPERTY(EditDefaultsOnly, Category = "Template|Spawning", meta = (ClampMin = "0.1"))
	float RespawnDelay = 3.0f;

private:
	/** 每名等待中的玩家只保留一个计时器。 */
	TMap<TWeakObjectPtr<APlayerController>, FTimerHandle> PendingRestarts;

	/** 为有效玩家安排一次等待，已有计时器时沿用原计时。 */
	void ScheduleRestart(APlayerController* Player, float Delay);
	/** 等待结束后将玩家交回引擎的重生入口。 */
	void RestartWaitingPlayer(TWeakObjectPtr<APlayerController> WaitingPlayer);
};

#undef UE_API
