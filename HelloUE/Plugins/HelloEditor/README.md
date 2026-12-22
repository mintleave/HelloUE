# HelloEditor

编辑器工具插件（Editor 模块，打包游戏时不会被带进去）。

## 包含

| 功能 | 位置 |
| --- | --- |
| 菜单项 **工具 → HelloUE → 批量放方块** | `HelloEditorModule.cpp` |
| `FHelloEditorModule`（`StartupModule` / `ShutdownModule`） | `HelloEditorModule.cpp` |

选中若干 Actor 后点菜单，会在每个选中物体旁沿 +Y 方向生成 5 个 `AStaticMeshActor` 方块
（命名 `HelloBlock_1..N`）。操作在 `FScopedTransaction` 里，**Ctrl+Z 可撤销**；
生成时不会改变你的选中集（`AddActor` 的 `bSelectActor = false`）。

## 依赖

- 引擎模块：`Core`、`CoreUObject`、`Engine`、`UnrealEd`、`ToolMenus`、`Slate`、`SlateCore`
- **不依赖任何游戏模块**。

## 装到别的工程

把整个 `HelloEditor/` 文件夹复制到目标工程的 `Plugins/` 下，重启编辑器即可。

> 菜单里的分区名和「HelloUE」字样是写死的显示文本，新工程里想改名改 `HelloEditorModule.cpp` 里的字符串。

## 已知小问题

- 生成的方块用的是引擎自带 `/Engine/BasicShapes/Cube`，没有替换成工程自己的网格。
- 生成位置是固定偏移（+Y 方向 150cm 一个），不跟随选中物体的旋转。
