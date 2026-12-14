#pragma once

#include "CoreMinimal.h"
#include "Engine/StreamableManager.h"
#include "GameFramework/Actor.h"
#include "SoftRefLab.generated.h"

class UStaticMeshComponent;
class UStaticMesh;

/**
 * W9 D1：硬引用 vs 软引用的对照实验。
 *
 *  HardMesh：ULoad 时就会把资产（及其依赖）一起拉进内存 —— 启动慢、常驻。
 *  SoftMesh：只保存一行**路径字符串**，BeginPlay 时 IsValid() 是 false，说明根本没加载。
 *            想用的时候才 LoadSynchronous() / 异步加载。
 *
 * 大项目的常识：**能软就软**，尤其是"可能用不到"的东西（某一关的道具、某个菜单的图）。
 */
UCLASS(Blueprintable)
class HELLOUE_API ASoftRefLab : public AActor
{
	GENERATED_BODY()

public:
	ASoftRefLab();

	virtual void BeginPlay() override;

	/** 立即同步加载 SoftMesh，并打印耗时（控制台命令 LoadSoftMesh 会调它） */
	void LoadSoftNow();

	/** W9 D2：异步加载 —— 发请求立刻返回，加载完回调 OnSoftLoadComplete */
	void LoadSoftAsync();

protected:
	void OnSoftLoadComplete();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SoftRef")
	TObjectPtr<UStaticMeshComponent> Mesh;

	/** 硬引用：编辑器指定后，资产随关卡一起加载 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SoftRef")
	TObjectPtr<UStaticMesh> HardMesh;

	/** 软引用：只存路径，不加载 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SoftRef")
	TSoftObjectPtr<UStaticMesh> SoftMesh;

private:
	/** 持有正在进行的异步加载请求 */
	TSharedPtr<FStreamableHandle> LoadHandle;
	double AsyncStartSeconds = 0.0;
};
