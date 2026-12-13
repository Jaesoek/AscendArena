#include "AscendTextBlock.h"

#include "AscendHangulSubstitution.h"

void UAscendTextBlock::SetHangulSubstitutionEnabled(bool bEnabled)
{
	if (EnableHangulSubstitution == bEnabled)
	{
		return;
	}

	EnableHangulSubstitution = bEnabled;
	SynchronizeProperties();
}

TAttribute<FText> UAscendTextBlock::GetDisplayText()
{
	if (!EnableHangulSubstitution)
	{
		return Super::GetDisplayText();
	}

	return TAttribute<FText>::Create(
		TAttribute<FText>::FGetter::CreateUObject(this, &UAscendTextBlock::GetSubstitutedText));
}

FText UAscendTextBlock::GetSubstitutedText()
{
	const FText sourceText = Super::GetDisplayText().Get();
	return FText::FromString(FAscendHangulSubstitution::SubstituteWithLatin(sourceText.ToString()));
}
