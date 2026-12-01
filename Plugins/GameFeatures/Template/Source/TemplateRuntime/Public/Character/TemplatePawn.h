// Copyright © 2026 张鸿源. All Rights Reserved.

#pragma once

#include "Character/OmniCharacter.h"
#include "TemplatePawn.generated.h"

#define UE_API TEMPLATERUNTIME_API

/** Template 的角色基类，复用 Omni 的联网移动和 Pawn 初始化。 */
UCLASS(MinimalAPI, Blueprintable)
class ATemplatePawn : public AOmniCharacter
{
	GENERATED_BODY()

public:
	/** 初始化 Template 的 Omni 角色基类。 */
	UE_API ATemplatePawn(const FObjectInitializer& ObjectInitializer);
};

#undef UE_API
