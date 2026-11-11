// Copyright Epic Games, Inc. All Rights Reserved.

#include "HelloUE.h"
#include "Modules/ModuleManager.h"
#include "Misc/EngineVersion.h"

DEFINE_LOG_CATEGORY(LogHelloUE);

void FHelloUEMoudule::StartupModule()
{
	FDefaultGameModuleImpl::StartupModule();
	UE_LOG(LogHelloUE, Warning, TEXT("HelloUE module started, engine %s"),
		*FEngineVersion::Current().ToString());
}

void FHelloUEMoudule::ShutdownModule()
{
	FDefaultGameModuleImpl::ShutdownModule();
	UE_LOG(LogHelloUE, Warning, TEXT("HelloUE module shut down"));
}

IMPLEMENT_PRIMARY_GAME_MODULE(FHelloUEMoudule, HelloUE, "HelloUE")