// Copyright Epic Games, Inc. All Rights Reserved.

#include "Abva.h"
#include "Modules/ModuleManager.h"
#include "Shaders/AbvaViewExtension.h"
#include "Misc/CoreDelegates.h"

class FAbvaModule : public FDefaultGameModuleImpl
{
	//TSharedPtr<FAbvaViewExtension, ESPMode::ThreadSafe> MyPostProcessFeature;

	virtual void StartupModule() override
	{
		FString ShaderDirectory = FPaths::Combine(FPaths::ProjectDir(), TEXT("Shaders"));
		AddShaderSourceDirectoryMapping(TEXT("/Abva"), ShaderDirectory);
		FCoreDelegates::OnPostEngineInit.AddRaw(this, &FAbvaModule::OnPostEngineInit);
	}

	virtual void ShutdownModule() override
	{
		//MyPostProcessFeature.Reset();
		//MyPostProcessFeature = nullptr;
	}

	void OnPostEngineInit()
	{
		//MyPostProcessFeature = FSceneViewExtensions::NewExtension<FAbvaViewExtension>();
	}
};

IMPLEMENT_PRIMARY_GAME_MODULE(FAbvaModule, Abva, "Abva" );
 