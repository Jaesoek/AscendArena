#include "AscendHUDInGame.h"

#include "ArenaAscend/Player/AscendPlayerController.h"

#include "CanvasItem.h"
#include "Engine/Canvas.h"
#include "GameFramework/PlayerState.h"

AAscendHUDInGame::AAscendHUDInGame()
{
	HUDId = TEXT("HUD.InGame");
}

void AAscendHUDInGame::DrawHUD()
{
	Super::DrawHUD();

	float hudScale = 1.0f;
	JumpButtonRadius = 0.0f;
	if (const auto* player = Cast<AAscendPlayerController>(PlayerOwner); player && player->UsesTouchControls())
	{
		hudScale = FMath::Min(Canvas->SizeX / 1280.0f, Canvas->SizeY / 720.0f);
		const FVector2D center(Canvas->SizeX - 142.0f * hudScale, Canvas->SizeY - 128.0f * hudScale);
		// HUD는 안전 영역 안에 그리고 터치 판정에는 전체 화면 좌표를 사용합니다.
		JumpButtonCenter = center + FVector2D(Canvas->SafeZonePadX, Canvas->SafeZonePadY);
		JumpButtonRadius = 68.0f * hudScale;
		DrawJumpButton(center, JumpButtonRadius, player->IsTouchJumpPressed());
	}

	const APlayerState* playerState = PlayerOwner ? PlayerOwner->GetPlayerState<APlayerState>() : nullptr;
	if (!IsValid(playerState))
	{
		return;
	}

	const FString scoreText = FString::Printf(TEXT("SCORE  %d"), FMath::RoundToInt(playerState->GetScore()));
	const float scale = 1.5f * hudScale;
	float textWidth = 0.0f;
	float textHeight = 0.0f;
	GetTextSize(scoreText, textWidth, textHeight, nullptr, scale);
	DrawRect(FLinearColor(0.01f, 0.02f, 0.04f, 0.75f), 24.0f * hudScale, 24.0f * hudScale,
		textWidth + 24.0f * hudScale, textHeight + 12.0f * hudScale);
	DrawText(scoreText, FLinearColor::White, 36.0f * hudScale, 30.0f * hudScale, nullptr, scale);
}

bool AAscendHUDInGame::IsJumpButtonAt(const FVector2D& screenPosition) const
{
	return bShowHUD && JumpButtonRadius > 0.0f
		&& FVector2D::DistSquared(screenPosition, JumpButtonCenter) <= FMath::Square(JumpButtonRadius);
}

void AAscendHUDInGame::DrawJumpButton(const FVector2D& center, float radius, bool pressed)
{
	const FLinearColor fill = pressed ? FLinearColor(0.02f, 0.35f, 0.65f, 0.85f) : FLinearColor(0.01f, 0.02f, 0.04f, 0.6f);
	FCanvasNGonItem button(center, FVector2D(radius, radius), 40, fill);
	button.BlendMode = SE_BLEND_Translucent;
	Canvas->DrawItem(button);

	const float x = center.X;
	const float y = center.Y;
	const float stroke = radius * 0.08f;
	DrawLine(x - radius * 0.32f, y - radius * 0.10f, x, y - radius * 0.42f, FLinearColor::White, stroke);
	DrawLine(x + radius * 0.32f, y - radius * 0.10f, x, y - radius * 0.42f, FLinearColor::White, stroke);

	const FString label = TEXT("JUMP");
	const float scale = radius / 40.0f;
	float width = 0.0f;
	float height = 0.0f;
	GetTextSize(label, width, height, nullptr, scale);
	DrawText(label, FLinearColor::White, x - width * 0.5f, y + radius * 0.25f - height * 0.5f, nullptr, scale);
}
