#include "AscendLobbyScene.h"

#include "ArenaAscend/Game/AscendGameMode.h"
#include "ArenaAscend/Player/AscendPlayerController.h"
#include "ArenaAscend/UI/HUD/AscendHUD.h"

#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Components/Button.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/KismetSystemLibrary.h"

void UAscendLobbyScene::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	StartButton->OnClicked.AddDynamic(this, &ThisClass::HandleStart);
	OptionsButton->OnClicked.AddDynamic(this, &ThisClass::HandleOptions);
	QuitButton->OnClicked.AddDynamic(this, &ThisClass::HandleQuit);
}

void UAscendLobbyScene::OnAddedToStack()
{
	Super::OnAddedToStack();

	if (AAscendPlayerController* player = GetAscendPlayerController())
	{
		player->SetVirtualJoystickVisibility(false);
		player->SetShowMouseCursor(!player->UsesTouchControls());
		UWidgetBlueprintLibrary::SetInputMode_UIOnlyEx(player, StartButton, EMouseLockMode::DoNotLock, true);
	}
}

void UAscendLobbyScene::OnRemovedFromStack()
{
	if (APlayerController* player = GetOwningPlayer())
	{
		// 커서가 보일 때 뷰포트가 마우스를 다시 잡는 클릭도 게임에 전달합니다.
		player->SetInputMode(FInputModeGameOnly().SetConsumeCaptureMouseDown(false));
		player->FlushPressedKeys();
		player->SetVirtualJoystickVisibility(true);
	}

	Super::OnRemovedFromStack();
}

void UAscendLobbyScene::HandleStart()
{
	if (auto* gameMode = GetWorld()->GetAuthGameMode<AAscendGameMode>())
	{
		gameMode->StartArena();
	}
}

void UAscendLobbyScene::HandleOptions()
{
	if (AAscendHUD* hud = GetAscendHUD(); IsValid(hud) && hud->GetPopupCount() == 0)
	{
		hud->PushPopupById(TEXT("LobbyOptions"));
	}
}

void UAscendLobbyScene::HandleQuit()
{
	UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, false);
}
