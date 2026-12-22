# HelloKit

可复用的玩法积木（Runtime 插件）。

## 包含

| 类 | 作用 |
| --- | --- |
| `IInteractable`（`Interactable.h`） | 可交互接口（`BlueprintNativeEvent OnInteract`） |
| `UInteractComponent` | 挂在任意 Actor 上即可交互：实现接口、自动配置 `ECC_GameTraceChannel1` 碰撞响应、广播 `OnInteracted`、可注入 `CanInteractFn` 门禁 |
| `UHealthComponent` | 血量 + `OnHealthChanged` / `OnDied` 广播 |

## 依赖

- 引擎模块：`Core`、`CoreUObject`、`Engine`
- **不依赖任何游戏模块**——这是它能被复用的前提。

## 使用前需要准备

1. **自定义碰撞通道**：在工程的 `Config/DefaultEngine.ini` 里注册 `ECC_GameTraceChannel1`
   （与 HelloUE 相同即可）：
   ```ini
   [/Script/Engine.CollisionProfile]
   +DefaultChannelResponses=(Channel=ECC_GameTraceChannel1,DefaultResponse=ECR_Ignore,bTraceType=True,bStaticObject=False,Name="Interact")
   ```
   `UInteractComponent::BeginPlay` 会自动把宿主的碰撞组件对该通道设为 Block。
2. **交互射线**：由你的角色/控制器发出（`LineTraceSingleByChannel(..., ECC_GameTraceChannel1, ...)`），
   命中后找实现了 `IInteractable` 的组件并调用 `IInteractable::Execute_OnInteract(Comp, Instigator)`。
3. 想禁止交互时，设置 `InteractComp->CanInteractFn = [](const AActor*){ ... }` 或 `bInteractionEnabled = false`。

## 装到别的工程

把整个 `HelloKit/` 文件夹复制到目标工程的 `Plugins/` 下，重启编辑器即可（无需改代码）。
