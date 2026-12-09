// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

/**
 * HelloKit —— 可复用的玩法积木（Runtime 模块）。
 *
 * 这个模块的规则很重要：**不要依赖任何游戏模块**。
 * 一旦它 include 了 AHelloGameState 之类的东西，就不能被别的工程直接拿来用了。
 * 需要跟游戏交互时，用可注入的回调（比如 UInteractComponent::CanInteractFn）。
 */
public class HelloKit : ModuleRules
{
	public HelloKit(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });
	}
}
