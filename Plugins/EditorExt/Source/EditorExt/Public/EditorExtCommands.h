// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Framework/Commands/Commands.h"
#include "EditorExtStyle.h"

class FEditorExtCommands : public TCommands<FEditorExtCommands>
{
public:

	FEditorExtCommands()
		: TCommands<FEditorExtCommands>(TEXT("EditorExt"), NSLOCTEXT("Contexts", "EditorExt", "EditorExt Plugin"), NAME_None, FEditorExtStyle::GetStyleSetName())
	{
	}

	// TCommands<> interface
	virtual void RegisterCommands() override;

public:
	TSharedPtr< FUICommandInfo > PluginAction;
};
