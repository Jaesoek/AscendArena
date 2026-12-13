#pragma once

#include "CoreMinimal.h"
#include "AscendPopupBase.h"
#include "AscendLobbyOptionsPopup.generated.h"

class UButton;
class UTextBlock;

UCLASS(Abstract, Blueprintable)
class ARENAASCEND_API UAscendLobbyOptionsPopup : public UAscendPopupBase
{
	GENERATED_BODY()

public:
	virtual void OnAddedToStack() override;
	virtual void OnRemovedFromStack() override;

protected:
	virtual void NativeOnInitialized() override;
	virtual FReply NativeOnKeyDown(const FGeometry& geometry, const FKeyEvent& keyEvent) override;

private:
	void RefreshValues();

	UFUNCTION()
	void ToggleVSync();

	UFUNCTION()
	void CycleFrameLimit();

	UFUNCTION()
	void ApplyOptions();

	UFUNCTION()
	void ClosePopup();

private:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> VSyncButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> VSyncValue;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> FrameLimitButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> FrameLimitValue;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> ApplyButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> CancelButton;

	TWeakObjectPtr<UWidget> PreviousFocus;
	bool PendingVSync = false;
	float PendingFrameLimit = 0.0f;
};
