# HelloUE

一个 **UE5 学习工程**，最后两周长成了一个小游戏：**在 20 秒内捡起地上的红药水（+10）和金币（+5），收集 2 个通关，超时失败，按 R 重来。**

不是"教程练习集"——每一周都在同一个工程里加一块真实功能，12 周后可以打包成 exe 发给别人。

- 引擎：**Unreal Engine 5.7.4**
- IDE：Visual Studio 2022 17.14（MSVC 14.44 / Windows SDK 10.0.26100）
- 平台：Windows x64
- 模块：`HelloUE`（Runtime）+ 两个插件：`HelloKit`（Runtime，可复用玩法积木）、`HelloEditor`（Editor，编辑器工具）

---

## 玩游戏

### 已经打包好的版本

| 位置 | 配置 | 大小 |
| --- | --- | --- |
| `Build/Windows/HelloUE.exe` | Development（可开控制台看 stat） | ~944 MB |
| `BuildShipping/Windows/HelloUE.exe` | Shipping（发布用） | ~640 MB（删掉 `.pdb` 后 ~443 MB） |

> 两个 `Build*` 目录都在 `.gitignore` 里，不进仓库；用下面的命令可以重新生成。

### 操作

- `WASD` 移动、鼠标转视角
- 准星对准道具 → 屏幕下方出现「按 E 拾取 XXX」
- `E` 拾取 → 加分、进度 +1、缩放着消失
- 收集 2/2 → 「通关！按 R 重新开始」；倒计时结束 → 「时间到！按 R 重新开始」
- `R` 重新开始（重载关卡）

### 从编辑器运行

1. 安装 UE 5.7（本工程 `EngineAssociation` 为 `5.7`）
2. 右键 `HelloUE/HelloUE.uproject` → **Generate Visual Studio project files**
3. 用 VS 打开 `HelloUE.sln`，配置选 **Development Editor / Win64**，编译
4. 双击 `HelloUE.uproject` 打开编辑器，打开 `Content/Maps/Lvl_Spin`
5. 点 **Play**

> ⚠️ 编辑器开着时无法做完整重编译（Live Coding 互斥）。要重编译就先关编辑器。

### 重新打包

```powershell
& 'D:\Epic Games\UE_5.7\Engine\Build\BatchFiles\RunUAT.bat' BuildCookRun `
  -project="D:\Project\UEProject\HelloUE\HelloUE.uproject" -noP4 -platform=Win64 `
  -clientconfig=Shipping -build -cook -stage -pak -archive `
  -archivedirectory="D:\Project\UEProject\BuildShipping" -nocompileeditor -utf8output
```

（`-clientconfig=Development` 换成开发包；流程：Build → Cook → Stage → Pak → Archive）

---

## 目录结构

```
HelloUE/
  Source/HelloUE/          游戏模块
    HelloGameMode / GameState / PlayerState     规则与状态
    HelloCharacter / HelloPlayerController      输入、移动、射线、重启
    HelloHUDWidget + Slate/SInteractPrompt      UMG HUD + Slate 提示
    InteractBox / InteractDoor                  可交互物（宿主）
    PickupDataAsset / PickupTableRow            物品数据（DataAsset / DataTable）
    *Lab.* / *Component（教学实验，见下）       W1–W9 的探针
  Plugins/HelloKit/        可复用玩法积木（Runtime）：IInteractable / UInteractComponent / UHealthComponent
  Plugins/HelloEditor/     编辑器工具（Editor）：工具 → HelloUE → 批量放方块
  Config/                  DefaultEngine.ini（自定义碰撞通道 Interact、默认地图）、DefaultGame.ini
  Content/
    Maps/Lvl_Spin          主关卡（World Partition）
    Input/                 IA_Move / IA_Look / IA_Interact / IMC_Default
    Data/                  DA_Potion / DA_Coin + DT_Pickups（物品数据表）
    UI/WBP_HUD             HUD（父类 HelloHUDWidget，控件 ScoreText / ProgressText）
    Meshes/SM_SoftTest     软引用/异步加载实验用
    BP/                    蓝图示例（BP_Lever 等）
Docs/
  W11-玩法循环设计.md       玩法状态机 + 数据流图
  命名与目录规范.md
  趋势简报-01.md / 02.md    UE 生态趋势（每 4 周一份）
  参考答案-W1D*.md          早期练习答案
学习约定.md / 路线图.md / 学习日志.md / 问题清单.md
```

---

## 核心设计

### 交互系统（`Plugins/HelloKit`）

| 文件 | 作用 |
| --- | --- |
| `Interactable.h` | `UINTERFACE IInteractable`（`BlueprintNativeEvent OnInteract`） |
| `InteractComponent.h/.cpp` | 可挂到任意 Actor 的交互能力：实现接口 + 自动配置碰撞通道 + 广播 `OnInteracted` + 可注入 `CanInteractFn` 门禁 |

**组件是触发器，行为由宿主决定**：`AInteractBox` 绑定消息后消失，`AInteractDoor` 绑定后旋转，蓝图 Actor 挂上组件即可交互。
组件**不认识任何游戏规则**——"比赛结束不能交互"是游戏侧通过 `CanInteractFn` 注入的。

碰撞通道：`ECC_GameTraceChannel1` 在 `DefaultEngine.ini` 里命名为 `Interact`、默认 `Ignore`（只有显式设过 Block 的物体才会被交互射线打中）。

### 数据流

```
按 E → HelloCharacter::DoInteract → Interact 通道射线（800cm）
     → 命中组件实现 IInteractable → UInteractComponent::OnInteract（门禁）
     → 广播 OnInteracted → AInteractBox::HandleInteracted
     → PlayerState.AddCollectedScore（广播 → HUD 分数）
     → GameState.NotifyPickupCollected（广播 → HUD 进度；达标 → EndMatch）
     → 缩放消失 / 音效
```

物品数据来自 `DT_Pickups`（`FHelloPickupRow`：DisplayName / Score / TintColor）；表不存在时回退到 `DA_Potion` / `DA_Coin`。
GameMode 在开局用 `SpawnActorDeferred → 填数据 → FinishSpawning` 生成两个道具（位置在 `PickupSpawns`）。

### 教学实验（不是库 API）

`UObjectLab` `PropertyLab` `CdoLab` `SaveLab` `DelegateLab` `MulticastLab` `DynamicDelegateLab` `InteropLab` `CollisionLab` `LifecycleLab` `ComponentLab` `SoftRefLab` `HelloTickComponent` `HelloCounter` `PingListener` `RotatorComponent` `SpinningCube` ——
每周讲解用的"探针"，保留为了可复现当时的实验。

---

## 控制台命令（PIE / Development 包按 `~`）

| 命令 | 作用 |
| --- | --- |
| `TraceForward` | 从相机打 1000cm 的 `Visibility` 射线，打印命中物 |
| `Interact` / `InteractDistance <cm>` | 走一次交互（默认 800cm / 指定距离） |
| `DumpInteractables` | 打印关卡里所有 `AInteractBox` 的碰撞与通道响应 |
| `SpawnLifecycle` / `KillLifecycle` | 生成 / 销毁生命周期探针 |
| `AddRuntimeComponent` | 演示 `NewObject + RegisterComponent` 运行时加组件 |
| `LoadSoftMesh` / `LoadSoftMeshAsync` | 对 `SoftRefLab` 做同步 / 异步加载 |
| `SimulateWork <ms>` | 每帧在游戏线程空转 N 毫秒（看 `stat unit` 变化用） |

---

## 文档索引

1. `路线图.md` —— 12 周路线、每日任务、进度与变更记录
2. `学习日志.md` —— 每次会话：做了什么、卡在哪、结论
3. `问题清单.md` —— 踩坑清单（现象 / 原因 / 修法 / 规则）
4. `Docs/W11-玩法循环设计.md` —— 状态机与数据流
5. `Plugins/HelloKit/README.md` / `Plugins/HelloEditor/README.md` —— 插件用法与移植说明

---

## License

MIT，见 [LICENSE](LICENSE)。
