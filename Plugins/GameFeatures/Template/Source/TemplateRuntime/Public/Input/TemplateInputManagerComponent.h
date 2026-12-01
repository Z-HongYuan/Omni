// Copyright © 2026 张鸿源. All Rights Reserved.

#pragma once

#include "Input/OmniInputManagerComponent.h"
#include "TemplateInputManagerComponent.generated.h"

#define UE_API TEMPLATERUNTIME_API

/** Template 玩法的输入扩展入口，沿用 Omni 的输入绑定生命周期。 */
UCLASS(MinimalAPI, ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class UTemplateInputManagerComponent : public UOmniInputManagerComponent
{
	GENERATED_BODY()

public:
	/** 供派生输入组件初始化 Omni 的输入管理基类。 */
	UE_API UTemplateInputManagerComponent(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
};

#undef UE_API
