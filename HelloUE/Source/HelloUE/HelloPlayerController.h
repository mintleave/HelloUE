#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "Templates/SubclassOf.h"
#include "HelloPlayerController.generated.h"

class UUserWidget;

/**
 * 玩家的控制器：
 *   - 输入入口（引擎把按键派发给它，再由它分发给 Pawn 的输入组件）
 *   - 相机管理（决定"看谁"：ViewTarget）
 *
 * 注意：PlayerController 必须保持 Tick 开启，
 * 引擎的输入处理链 TickActor -> PlayerTick -> ProcessPlayerInput 挂在它上面。
 */
UCLASS()
class HELLOUE_API AHelloPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AHelloPlayerController();

	virtual void BeginPlay() override;

	/** W11 D1：绑定 R 键（比赛结束后重新开始） */
	virtual void SetupInputComponent() override;

	/** W9 D4：给游戏线程加人工负载，用来观察 stat unit 的数字变化 */
	virtual void Tick(float DeltaSeconds) override;

	/** 控制台：每帧在游戏线程上空转 N 毫秒。SimulateWork 20 → 帧时间应涨到约 20ms */
	UFUNCTION(Exec)
	void SimulateWork(float MsPerFrame);

	/** 解绑委托：HUD / PlayerState / GameState 的生命周期并不完全一致 */
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	/**
	 * 控制台命令（W5 D2）：从摄像机往前打一条 1000cm 的射线。
	 * PIE 里按 ~ 打开控制台，输入 TraceForward 回车。
	 */
	UFUNCTION(Exec)
	void TraceForward();

	/**
	 * 控制台命令（W5 D3）：用自定义通道 Interact 打一条 300cm 的射线，
	 * 打中实现了 IInteractable 的物体就调用它的 OnInteract。
	 * PIE 里按 ~ 输入 Interact。
	 */
	UFUNCTION(Exec)
	void Interact();

	/**
	 * 调试命令：指定距离的交互，单位 cm。
	 * 用法：InteractDistance 3000
	 */
	UFUNCTION(Exec)
	void InteractDistance(float Distance);

	/** 控制台命令：把关卡里每个 AInteractBox 的碰撞设置点一遍名（排错用） */
	UFUNCTION(Exec)
	void DumpInteractables();

	/** W6 D1：在角色前方生成一个生命周期样本 */
	UFUNCTION(Exec)
	void SpawnLifecycle();

	/** W6 D1：销毁关卡里所有生命周期样本 */
	UFUNCTION(Exec)
	void KillLifecycle();

	/** W6 D2：给关卡里的 AComponentLab 运行时加一个组件 */
	UFUNCTION(Exec)
	void AddRuntimeComponent();

	/** W9 D1：让关卡里的 ASoftRefLab 同步加载它的软引用资产 */
	UFUNCTION(Exec)
	void LoadSoftMesh();

	/** W9 D2：异步加载（不卡帧，加载完回调） */
	UFUNCTION(Exec)
	void LoadSoftMeshAsync();

protected:
	void SwitchViewToTarget();
	void SwitchViewBack();

	/** W8 D1：HUD 用的控件类（默认从 /Game/UI/WBP_HUD 加载） */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Hello|UI")
	TSubclassOf<UUserWidget> HUDWidgetClass;

	/** HUD 实例：AddToViewport 之后由它持有 */
	UPROPERTY(Transient, BlueprintReadOnly, Category = "Hello|UI")
	TObjectPtr<UUserWidget> HUDWidget;

	/** W8 D3：分数变化（来自 PlayerState 的广播） */
	UFUNCTION()
	void HandleCollectedScoreChanged(int32 NewScore, int32 Delta);

	/** W8 D3：收集进度变化（来自 GameState 的广播） */
	UFUNCTION()
	void HandleCollectionChanged(int32 NewCount, int32 Target);

	/** W11 D1：比赛结束 → 提示"按 R 重新开始" */
	UFUNCTION()
	void HandleMatchEndedForPrompt();

	/** W11 D1：R 键 → 重新开始（重载当前关卡） */
	void OnRestartPressed();

	/** 用弱引用存"要看的另一个 Actor"：它可能先被销毁 */
	TWeakObjectPtr<AActor> OtherTarget;

	FTimerHandle SwitchTimerA;
	FTimerHandle SwitchTimerB;

	/** W9 D4：每帧人为空转的毫秒数（0 = 关闭） */
	float SimulatedWorkMs = 0.f;
};
