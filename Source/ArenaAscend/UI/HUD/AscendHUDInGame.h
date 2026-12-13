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
};
