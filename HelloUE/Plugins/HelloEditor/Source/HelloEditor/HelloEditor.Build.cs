// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

/**
 * HelloEditor —— 只在编辑器里存在的模块。
 *
 * Type: Editor 意味着：
 *   - 它只在编辑器进程里加载（打包游戏时不会被带进去）
 *   - 可以用 UnrealEd / ToolMenus 这些"只有编辑器才有"的模块
 *
 * 注意它和 HelloKit 的区别：HelloKit 是 Runtime（给游戏用），
 * 这个模块是 Editor（给做游戏的人用）。
 */
public class HelloEditor : ModuleRules
{
	public HelloEditor(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"UnrealEd",
			"ToolMenus",
			"Slate",
			"SlateCore"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });
	}
}
