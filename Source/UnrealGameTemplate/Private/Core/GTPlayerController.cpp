// Copyright UnrealGameTemplate. All Rights Reserved.

#include "Core/GTPlayerController.h"
#include "Core/GTGameInstance.h"
#include "InputCoreTypes.h"

AGTPlayerController::AGTPlayerController()
{
	bShowMouseCursor = true;
	bEnableClickEvents = true;
	bEnableMouseOverEvents = true;
}

void AGTPlayerController::BeginPlay()
{
	Super::BeginPlay();

	FInputModeGameAndUI InputMode;
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	InputMode.SetHideCursorDuringCapture(false);
	SetInputMode(InputMode);

	if (UGTGameInstance* GI = GetGameInstance<UGTGameInstance>())
	{
		GI->EnsureMainHud();
	}
}

void AGTPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	if (InputComponent)
	{
		InputComponent->BindKey(EKeys::Escape, IE_Pressed, this, &AGTPlayerController::OnToggleMenuPressed);
		InputComponent->BindKey(EKeys::F1, IE_Pressed, this, &AGTPlayerController::OnToggleDebugHudPressed);
	}
}

void AGTPlayerController::OnToggleMenuPressed()
{
	if (UGTGameInstance* GI = GetGameInstance<UGTGameInstance>())
	{
		GI->ToggleSystemMenu();
	}
}

void AGTPlayerController::OnToggleDebugHudPressed()
{
	if (UGTGameInstance* GI = GetGameInstance<UGTGameInstance>())
	{
		GI->ToggleDebugHud();
	}
}
