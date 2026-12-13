#pragma once

#include "CoreMinimal.h"
#include "AscendHUD.h"
#include "AscendHUDInGame.generated.h"

UCLASS()
class ARENAASCEND_API AAscendHUDInGame : public AAscendHUD
{
	GENERATED_BODY()

public:
	AAscendHUDInGame();
	virtual void DrawHUD() override;
	bool IsJumpButtonAt(const FVector2D& screenPosition) const;

private:
	void DrawJumpButton(const FVector2D& center, float radius, bool pressed);

private:
	FVector2D JumpButtonCenter = FVector2D::ZeroVector;
	float JumpButtonRadius = 0.0f;
};
