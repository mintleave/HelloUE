#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PropertyLab.generated.h"

/**
 * W2 D3 实验台：用一组属性演示 UPROPERTY 说明符的实际效果。
 * 拖进关卡 → 看 Details 面板；再建蓝图子类 → 对比类默认值与实例。
 */
UCLASS()
class HELLOUE_API APropertyLab : public AActor
{
	GENERATED_BODY()

public:
	APropertyLab();

	// ---- A 组：可见性与可编辑性 ----

	/** 编辑器可改 + 蓝图可读写 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "A_Visibility")
	float Both = 1.f;

	/** 只能在类默认值里改（蓝图默认值面板），实例上会灰掉 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "A_Visibility")
	float DefaultsOnly = 2.f;

	/** 只能在实例上改，类默认值里灰掉 */
	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "A_Visibility")
	float InstanceOnly = 3.f;

	/** 只显示不可改 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "A_Visibility")
	float VisibleOnly = 4.f;

	// ---- B 组：序列化 ----

	/** 不参与序列化（不存盘、不复制） */
	UPROPERTY(Transient, VisibleAnywhere, Category = "B_Serialization")
	float TempValue = 0.f;

	/** 参与 SaveGame 存档 */
	UPROPERTY(SaveGame, EditAnywhere, BlueprintReadWrite, Category = "B_Serialization")
	int32 PlayerLevel = 1;

	// ---- C 组：蓝图可见性 ----

	/** 没有 BlueprintReadOnly/Write -> 蓝图"变量"列表里看不到它 */
	UPROPERTY(EditAnywhere, Category = "C_Blueprint")
	float CppOnly = 5.f;

	// ---- D 组：meta 元数据 ----

	/** ClampMin/ClampMax 管数值范围，UIMin/UIMax 管滑块范围 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "D_Meta",
		meta = (ClampMin = "0", ClampMax = "100", UIMin = "0", UIMax = "100", ToolTip = "0 到 100 的百分比"))
	float Percent = 50.f;

	/** EditCondition：这个 bool 关掉时，AdvancedValue 会灰掉 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "D_Meta")
	bool bUseAdvanced = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "D_Meta",
		meta = (EditCondition = "bUseAdvanced"))
	float AdvancedValue = 0.f;

	// ---- E 组：private 成员 ----
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "E_Mine",
			meta = (ClampMin = "0", UIMin = "0", UIMax = "10", DisplayName = "我的等级"))
	int32 MyLevel = 1;

private:
	/** private 成员想暴露给蓝图，必须加 meta=(AllowPrivateAccess="true") */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "E_Private",
		meta = (AllowPrivateAccess = "true"))
	float PrivateButVisible = 6.f;
};
