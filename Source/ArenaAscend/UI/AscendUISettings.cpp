#include "AscendUISettings.h"

#include "ArenaAscend/UI/HUD/AscendHUD.h"
#include "ArenaAscend/UI/Screen/AscendPopupBase.h"
#include "ArenaAscend/UI/Screen/AscendSceneBase.h"

UAscendUISettings::UAscendUISettings()
{
	CategoryName = TEXT("Project");
	SectionName = TEXT("Ascend UI");
}

TSubclassOf<AAscendHUD> UAscendUISettings::GetHUDClass(FName hudId) const
{
	const FAscendHUDRegistryEntry* entry = HUDRegistry.Find(hudId);
	return (entry == nullptr || entry->HUDClass.IsNull()) ? nullptr : entry->HUDClass.LoadSynchronous();
}

FName UAscendUISettings::GetDefaultSceneId(FName hudId) const
{
	const FAscendHUDRegistryEntry* entry = HUDRegistry.Find(hudId);
	return entry == nullptr ? NAME_None : entry->DefaultSceneId;
}

TSubclassOf<UAscendSceneBase> UAscendUISettings::GetSceneClass(FName sceneId) const
{
	const TSoftClassPtr<UAscendSceneBase>* sceneClass = SceneRegistry.Find(sceneId);
	return (sceneClass == nullptr || sceneClass->IsNull()) ? nullptr : sceneClass->LoadSynchronous();
}

TSubclassOf<UAscendPopupBase> UAscendUISettings::GetPopupClass(FName popupId) const
{
	const TSoftClassPtr<UAscendPopupBase>* popupClass = PopupRegistry.Find(popupId);
	return (popupClass == nullptr || popupClass->IsNull()) ? nullptr : popupClass->LoadSynchronous();
}
