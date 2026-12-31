// Copyright UnrealGameTemplate. All Rights Reserved.

#include "Core/GTGameMode.h"
#include "Core/GTPlayerController.h"

AGTGameMode::AGTGameMode()
{
	PlayerControllerClass = AGTPlayerController::StaticClass();
}
