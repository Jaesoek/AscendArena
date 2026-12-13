#include "AscendLobbyOptionsPopup.h"

#include "AscendLobbyScene.h"
#include "ArenaAscend/UI/HUD/AscendHUD.h"

#include "Algo/Find.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "GameFramework/GameUserSettings.h"
#include "InputCoreTypes.h"

#define LOCTEXT_NAMESPACE "AscendLobbyOptions"

void UAscendLobbyOptionsPopup::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	VSyncButton->OnClicked.AddDynamic(this, &ThisClass::ToggleVSync);
	FrameLimitButton->OnClicked.AddDynamic(this, &ThisClass::CycleFrameLimit);
	ApplyButton->OnClicked.AddDynamic(this, &ThisClass::ApplyOptions);
	CancelButton->OnClicked.AddDynamic(this, &ThisClass::ClosePopup);
}

void UAscendLobbyOptionsPopup::OnAddedToStack()
{
	Super::OnAddedToStack();

	if (const auto* settings = UGameUserSettings::GetGameUserSettings())
	{
		PendingVSync = settings->IsVSyncEnabled();
		PendingFrameLimit = settings->GetFrameRateLimit();
	}
	RefreshValues();

	if (auto* lobby = Cast<UAscendLobbyScene>(GetOwningScene()))
	{
		lobby->SetOptionsOpen(true);
	}
	VSyncButton->SetUserFocus(GetOwningPlayer());
}

void UAscendLobbyOptionsPopup::OnRemovedFromStack()
{
	if (auto* lobby = Cast<UAscendLobbyScene>(GetOwningScene()); IsValid(lobby))
	{
		lobby->SetOptionsOpen(false);
	}

	Super::OnRemovedFromStack();
}

FReply UAscendLobbyOptionsPopup::NativeOnKeyDown(const FGeometry& geometry, const FKeyEvent& keyEvent)
{
	if (keyEvent.GetKey() == EKeys::Escape || keyEvent.GetKey() == EKeys::Gamepad_FaceButton_Right)
	{
		ClosePopup();
		return FReply::Handled();
	}
	return Super::NativeOnKeyDown(geometry, keyEvent);
}

void UAscendLobbyOptionsPopup::RefreshValues()
{
	VSyncValue->SetText(PendingVSync ? LOCTEXT("On", "켜짐") : LOCTEXT("Off", "꺼짐"));
	FrameLimitValue->SetText(PendingFrameLimit > 0.0f
		? FText::Format(LOCTEXT("FrameRate", "{0} FPS"), FText::AsNumber(PendingFrameLimit))
		: LOCTEXT("Unlimited", "제한 없음"));
}

void UAscendLobbyOptionsPopup::ToggleVSync()
{
	PendingVSync = !PendingVSync;
	RefreshValues();
}

void UAscendLobbyOptionsPopup::CycleFrameLimit()
{
	static constexpr float limits[] = { 30.0f, 60.0f, 90.0f, 120.0f, 144.0f, 240.0f };
	const float* nextLimit = Algo::FindByPredicate(limits, [this](float limit) { return limit > PendingFrameLimit; });
	PendingFrameLimit = nextLimit ? *nextLimit : 0.0f;
	RefreshValues();
}

void UAscendLobbyOptionsPopup::ApplyOptions()
{
	if (auto* settings = UGameUserSettings::GetGameUserSettings())
	{
		settings->SetVSyncEnabled(PendingVSync);
		settings->SetFrameRateLimit(PendingFrameLimit);
		settings->ApplyNonResolutionSettings();
		settings->SaveSettings();
	}
	ClosePopup();
}

void UAscendLobbyOptionsPopup::ClosePopup()
{
	if (AAscendHUD* hud = GetAscendHUD(); IsValid(hud))
	{
		hud->PopPopup();
	}
}

#undef LOCTEXT_NAMESPACE
