#pragma once

#include "CoreMinimal.h"
#include "AscendSceneBase.h"
#include "AscendLobbyScene.generated.h"

class UButton;

UCLASS(Abstract, Blueprintable)
class ARENAASCEND_API UAscendLobbyScene : public UAscendSceneBase
{
	GENERATED_BODY()

public:
	virtual void OnAddedToStack() override;
	virtual void OnRemovedFromStack() override;

protected:
	virtual void NativeOnInitialized() override;

private:
	UFUNCTION()
	void HandleStart();

	UFUNCTION()
	void HandleOptions();

	UFUNCTION()
	void HandleQuit();

private:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> StartButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> OptionsButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> QuitButton;
};
