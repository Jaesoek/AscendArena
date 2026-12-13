#include "AscendHUDInGame.h"

#include "GameFramework/PlayerController.h"
#include "GameFramework/PlayerState.h"

AAscendHUDInGame::AAscendHUDInGame()
{
	HUDId = TEXT("HUD.InGame");
}

void AAscendHUDInGame::DrawHUD()
{
	Super::DrawHUD();

	const APlayerState* playerState = PlayerOwner ? PlayerOwner->GetPlayerState<APlayerState>() : nullptr;
	if (!IsValid(playerState))
	{
		return;
	}

	const FString scoreText = FString::Printf(TEXT("SCORE  %d"), FMath::RoundToInt(playerState->GetScore()));
	constexpr float scale = 1.5f;
	float textWidth = 0.0f;
	float textHeight = 0.0f;
	GetTextSize(scoreText, textWidth, textHeight, nullptr, scale);
	DrawRect(FLinearColor(0.01f, 0.02f, 0.04f, 0.75f), 24.0f, 24.0f, textWidth + 24.0f, textHeight + 12.0f);
	DrawText(scoreText, FLinearColor::White, 36.0f, 30.0f, nullptr, scale);
}
