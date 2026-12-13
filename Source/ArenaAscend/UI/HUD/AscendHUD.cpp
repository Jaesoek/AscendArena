#include "AscendHUD.h"

#include "ArenaAscend/UI/AscendUISettings.h"
#include "ArenaAscend/UI/Screen/AscendPopupBase.h"
#include "ArenaAscend/UI/Screen/AscendSceneBase.h"

#include "Blueprint/UserWidget.h"
#include "GameFramework/PlayerController.h"

void AAscendHUD::BeginPlay()
{
	Super::BeginPlay();

	InitializeHUD();
}

void AAscendHUD::EndPlay(const EEndPlayReason::Type endPlayReason)
{
	ClearPopups();

	if (IsValid(CurrentScene))
	{
		CurrentScene->OnRemovedFromStack();
		CurrentScene->RemoveFromParent();
		CurrentScene = nullptr;
	}

	Super::EndPlay(endPlayReason);
}

UAscendSceneBase* AAscendHUD::ChangeSceneInternal(TSubclassOf<UAscendSceneBase> inSceneClass)
{
	if (!IsValid(PlayerOwner) || !IsValid(inSceneClass))
	{
		return nullptr;
	}

	if (IsValid(CurrentScene))
	{
		CurrentScene->OnRemovedFromStack();
		CurrentScene->RemoveFromParent();
		CurrentScene = nullptr;
	}

	CurrentScene = CreateWidget<UAscendSceneBase>(PlayerOwner, inSceneClass);
	if (!IsValid(CurrentScene))
	{
		return nullptr;
	}

	CurrentScene->InitializeScene(this);
	CurrentScene->AddToViewport(SceneZOrder);
	CurrentScene->OnAddedToStack();

	ClearPopups();
	return CurrentScene;
}

UAscendSceneBase* AAscendHUD::ChangeSceneById(FName sceneId)
{
	if (sceneId.IsNone())
	{
		return nullptr;
	}

	const UAscendUISettings* uiSettings = UAscendUISettings::Get();
	return uiSettings == nullptr ? nullptr : ChangeSceneInternal(uiSettings->GetSceneClass(sceneId));
}

UAscendPopupBase* AAscendHUD::PushPopupInternal(TSubclassOf<UAscendPopupBase> inPopupClass)
{
	if (!IsValid(PlayerOwner) || !IsValid(inPopupClass))
	{
		return nullptr;
	}

	UAscendPopupBase* newPopup = CreateWidget<UAscendPopupBase>(PlayerOwner, inPopupClass);
	if (!IsValid(newPopup))
	{
		return nullptr;
	}

	newPopup->InitializePopup(this, CurrentScene);
	newPopup->AddToViewport(PopupBaseZOrder + PopupStack.Num());
	newPopup->OnAddedToStack();
	PopupStack.Add(newPopup);

	return newPopup;
}

UAscendPopupBase* AAscendHUD::PushPopupById(FName popupId)
{
	if (popupId.IsNone())
	{
		return nullptr;
	}

	const UAscendUISettings* uiSettings = UAscendUISettings::Get();
	return uiSettings == nullptr ? nullptr : PushPopupInternal(uiSettings->GetPopupClass(popupId));
}

void AAscendHUD::PopPopup()
{
	if (PopupStack.IsEmpty())
	{
		return;
	}

	UAscendPopupBase* popup = PopupStack.Pop();
	if (!IsValid(popup))
	{
		return;
	}

	popup->OnRemovedFromStack();
	popup->RemoveFromParent();
}

void AAscendHUD::ClearPopups()
{
	while (!PopupStack.IsEmpty())
	{
		PopPopup();
	}
}

void AAscendHUD::InitializeHUD()
{
	if (DefaultSceneId.IsNone())
	{
		if (const UAscendUISettings* uiSettings = UAscendUISettings::Get())
		{
			DefaultSceneId = uiSettings->GetDefaultSceneId(HUDId);
		}
	}

	if (!DefaultSceneId.IsNone())
	{
		ChangeSceneById(DefaultSceneId);
	}

	BP_OnHUDInitialized();
}
