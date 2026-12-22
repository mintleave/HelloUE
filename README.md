# HelloUE

一个 **UE5 学习工程**，同时逐步沉淀成一个**可复用的组件库**。

不是"教程练习集"，而是一个真的能跑的小场景：角色能走、能看、能按 `E` 捡东西、能开门。每一周在这个工程里加一块真实功能。

- 引擎：**Unreal Engine 5.7.4**
- IDE：Visual Studio 2022 17.14（MSVC 14.44 / Windows SDK 10.0.26100）
- 平台：Windows x64
- 模块：`HelloUE`（Runtime）

---

## 怎么跑起来

1. 安装 UE 5.7（本工程 `EngineAssociation` 为 `5.7`）
2. 右键 `HelloUE/HelloUE.uproject` → **Generate Visual Studio project files**
3. 用 VS 打开 `HelloUE.sln`，配置选 **Development Editor / Win64**，编译
4. 双击 `HelloUE.uproject` 打开编辑器
5. 打开关卡 `Content/Maps/Lvl_Spin`
6. 点 **Play**，WASD 移动、鼠标转视角、`E` 交互

> ⚠️ 编辑器开着时无法做完整重编译（Live Coding 互斥）。要重编译就先关编辑器。

---

## 目录结构

```
HelloUE/
  Source/HelloUE/          工程模块（示例玩法 + 教学实验）
  Plugins/HelloKit/        可复用玩法积木（Runtime 插件，不依赖任何游戏模块）
    Source/HelloKit/
      Public/              IInteractable / UInteractComponent / UHealthComponent
      Private/
    README.md              用法、依赖、装到别的工程的方法
  Plugins/HelloEditor/     编辑器工具（Editor 插件）：工具 → HelloUE → 批量放方块
    README.md
  Config/                  DefaultEngine.ini（含自定义碰撞通道 Interact）
  Content/
    Maps/Lvl_Spin          主关卡（World Partition）
    Input/                 IA_Move / IA_Look / IA_Interact / IMC_Default
    Data/                  道具数据资产（DA_Potion 等）
    BP/                    蓝图示例（BP_Lever 等）
Docs/
  参考答案-W1D1.md 等      每周练习的参考答案
  趋势简报-01.md           UE 生态趋势简报（每 4 周一份）
学习约定.md                 学习目标、节奏与工程内硬规矩
路线图.md                   12 周路线图 + 进度记录 + 变更记录
学习日志.md                 每次会话的记录（含踩坑与自我纠错）
问题清单.md                 Q1..Qn 踩坑清单（现象 / 原因 / 修法 / 规则）
```

---

## 已经具备的能力

### 交互系统（`Plugins/HelloKit`）

| 文件 | 作用 |
| --- | --- |
| `IInteractable.h` | `UINTERFACE IInteractable`（`BlueprintNativeEvent OnInteract`） |
| `InteractComponent.h/.cpp` | 可挂到任意 Actor 的交互能力：实现接口 + 自动配置碰撞通道 + 广播 `OnInteracted` + 可注入的 `CanInteractFn` 门禁 |
| `HelloCharacter`（示例） | 按 `E` 从相机打 800cm 的 `Interact` 通道射线，命中后调用组件的接口 |
| `Config/DefaultEngine.ini` | 注册自定义碰撞通道 `ECC_GameTraceChannel1`（名为 `Interact`，默认 `Ignore`） |

设计要点：**组件是触发器，行为由宿主决定**。方块绑定后消失，门绑定后旋转，蓝图 Actor 挂上组件即可交互，不需要写 C++。

组件**不认识任何具体游戏规则**：想禁止交互（比赛结束、背包满），游戏侧注入 `CanInteractFn` 即可，插件本身不用改。

### 其它可复用件

- `UHealthComponent`（HelloKit）—— 血量 + 动态多播 `OnHealthChanged` / `OnDied`
- `HelloTickComponent`（示例工程）—— 带节流日志的逻辑组件，演示组件级 Tick
- `HelloUE.h/.cpp` / `HelloKit.h/.cpp` —— 各自的日志类别与模块骨架

### 教学实验（不是库 API）

`UObjectLab` / `PropertyLab` / `CdoLab` / `SaveLab` / `DelegateLab` / `MulticastLab` /
`DynamicDelegateLab` / `InteropLab` / `CollisionLab` / `LifecycleLab` / `ComponentLab` ——
这些是每周讲解用的"探针"，保留是为了可复现当时的实验。

---

## 控制台命令（PIE 里按 `~`）

| 命令 | 作用 |
| --- | --- |
| `TraceForward` | 从相机打 1000cm 的 `Visibility` 射线，打印命中物 |
| `Interact` | 用默认距离（800cm）走一次交互 |
| `InteractDistance <cm>` | 指定距离交互，例如 `InteractDistance 3000` |
| `DumpInteractables` | 打印关卡里所有 `AInteractBox` 的碰撞与通道响应（排错） |
| `SpawnLifecycle` / `KillLifecycle` | 生成 / 销毁生命周期探针 |
| `AddRuntimeComponent` | 演示 `NewObject + RegisterComponent` 运行时加组件 |

---

## 阅读顺序（给第一次看这个仓库的人）

1. `路线图.md` —— 想学什么、为什么这么排
2. `学习日志.md` —— 实际怎么学的，踩了什么坑
3. `问题清单.md` —— 直接查坑（Q16 的输入链路、Q20 的销毁顺序都值得看）
4. `Source/HelloUE/InteractComponent.*` —— 目前最"像库"的一份代码

---

## 后续计划

- HUD（UMG/Slate）显示拾取进度
- 资产异步加载、编辑器扩展、打包

---

## License

MIT，见 [LICENSE](LICENSE)。
