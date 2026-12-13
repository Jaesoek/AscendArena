#include "AscendPopupBase.h"

void UAscendPopupBase::InitializePopup(AAscendHUD* inOwningHUD, UAscendSceneBase* inOwningScene)
{
	OwningHUD = inOwningHUD;
	OwningScene = inOwningScene;
	BP_OnPopupInitialized();
}

void UAscendPopupBase::OnAddedToStack()
{
	BP_OnPopupPushed();
}

void UAscendPopupBase::OnRemovedFromStack()
{
	BP_OnPopupPopped();
}
