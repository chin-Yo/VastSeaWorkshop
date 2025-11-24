// Copyright Epic Games, Inc. All Rights Reserved.

#include "EditorExtCommands.h"

#define LOCTEXT_NAMESPACE "FEditorExtModule"

void FEditorExtCommands::RegisterCommands()
{
	UI_COMMAND(PluginAction, "EditorExt", "Execute EditorExt action", EUserInterfaceActionType::Button, FInputChord());
}

#undef LOCTEXT_NAMESPACE
