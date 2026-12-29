# Human Grid · 举牌教室

玩家在 10×10 的教室里摆放课桌、设置数字、画出有方向的实线。每个学生看到所需的数字后，算出结果并举牌。**布局就是程序。** 编辑时立即更新操作码，按单步或运行才开始计算。

```text
[5] ───→ [+] ←─── [3]     第 1 拍，中间举起 8
          ↓
         [+]              第 2 拍，下方举起 8
```

**当前交付物**是 UE5 C++ 插件 [HumanGrid.uplugin](HumanGrid.uplugin)。仓库根目录就是插件目录，没有独立的 `.uproject`。目前用 HUD 绘制课桌和连线，绿色桌面代表举牌。

| 范围 | 验证情况 |
| --- | --- |
| 标准 C++17 计算核心 | Linux GCC 测试通过，可脱离 UE 运行 |
| Windows、UE 5.9、VS Code | 目标开发环境，插件编译和实际交互待验证 |
| Steam Deck | 已有手柄映射，Windows 包通过 Proton 的实机测试待完成 |

第一次接手项目可先读 [两个实验](#两个实验) 和 [开发接手指南](#开发接手指南)。

## 第一次运行

1. 用 UE5 新建 Games → Blank → C++ 项目，取名 GridLab。确认空项目能运行，关闭编辑器。
2. 在 GridLab.uproject 旁建 Plugins/HumanGrid 文件夹。把本仓库内容复制进去，确保路径是 GridLab/Plugins/HumanGrid/HumanGrid.uplugin。GitHub 下载的 GPU-master 需改名为 HumanGrid。
3. Windows 可用下文的 Build.bat 编译。重新打开项目，在 Edit → Plugins 中确认 Human Grid 启用。
4. 在内容浏览器新建 Blueprint Class，父类选 GameModeBase，命名 BP_GridMode。打开 Class Defaults，把 HUD Class 改为 GridDemoHUD，编译并保存。
5. 打开空地图，在 World Settings → GameMode Override 选 BP_GridMode。保存地图，在 Project Settings → Maps & Modes 把 Game Default Map 设为这张地图。点击 Play，再点击游戏窗口取得焦点。
6. 看到 10×10 虚线格后，按下方示例验证两拍加法。若只看到默认场景，检查当前地图的 GameMode Override 和蓝图的 HUD Class。

## 操作速查

| 操作 | 鼠标或键盘 | 手柄 |
| --- | --- | --- |
| 移动选中格 | 方向键，或右键选中已有桌子 | 十字键 |
| 放桌、起线、落线 | 左键单击或空格 | A |
| 加一、减一 | W / S，数字 0 直接置零 | RB / LB |
| 切换桌上运算符 | O | Y |
| 拉线时切换上一个、下一个模式 | Q / E | LB / RB |
| 取消拉线 | 右键或 Delete | B |
| 未拉线时删除选中桌 | Delete | B |
| 从头运行、单步、重置 | Enter / Tab / R | Menu / RT / X |

单击已有课桌起线，无需按住。只在同排或同列的合法落点显示绿色边框。再次单击确认，空位会同时生成课桌。斜向点击无效，仍可继续选点。重复连接相同起点和终点会删除原线。

数值编辑范围为 −99 到 99。先移除输入线再把目标桌改成常数。对常数按 O 可切回加法桌。R 保留布局，**当前没有存档，停止游戏前请记录需要保留的布局**。

## 线模式（试行）

每次起线默认选 `+`。颜色表示普通输入或逆运算输入，箭头旁的符号表示具体运算。改线模式需先删线再重连。

| 模式 | 颜色 | 单线接到默认桌 | 两条线汇入同一桌 |
| --- | --- | --- | --- |
| `+` | 绿 | x + 0 | `+a` 和 `+b` 得 a + b |
| `-` | 金 | 0 − x | `+a` 和 `-b` 得 a − b |
| `*` | 绿 | x × 1 | `*a` 和 `*b` 得 a × b |
| `/` | 金 | 1 ÷ x | `*a` 和 `/b` 得 a ÷ b |

每桌最多两个输入。减数和除数可以先接。试试先接 `-3`，再接 `+5`，结果应为 2。加减与乘除混接、双减和双除暂不支持。零作除数会在运行时报错。

特殊模式只作用于长线终点。全为 `+` 输入时沿用 O 键手动指定的桌面运算，默认依次填 OpB、OpC。其他组合由线模式决定。

## Windows 使用 VS Code

UE 5.9 可在 Visual Studio Build Tools 的“使用 C++ 的桌面开发”中选择 x64/x86 编译器和 Windows SDK。按 [Epic 的 UE 5.9 工具链要求](https://dev.epicgames.com/documentation/en-us/unreal-engine/setting-up-visual-studio-development-environment-for-cplusplus-projects-in-unreal-engine?application_version=5.9)，推荐 MSVC 14.50.35723 和 Windows SDK 10.0.26100 或更新的兼容版本，避开 MSVC 14.51。VS Code 可装 Microsoft C/C++ 扩展。无需 .sln 或资源管理器右键菜单。
关闭编辑器，在 GridLab.uproject 所在目录打开 PowerShell，替换引擎版本和项目名。

```powershell
$UE = 'C:\Program Files\Epic Games\UE_5.9'
$Project = (Resolve-Path .\GridLab.uproject).Path
& "$UE\Engine\Build\BatchFiles\Build.bat" GridLabEditor Win64 Development "-Project=$Project" -WaitMutex
```

上述命令要求项目有 Source/GridLabEditor.Target.cs。纯蓝图项目可先通过工具 → 新建 C++ 类添加一个空类，或使用空白 C++ 项目。插件必须放在 Plugins/HumanGrid 下。

## 两个实验

- 摆出左、中、右和中下四桌。左设 5，右设 3，左→中、右→中、中→下。中、下默认加法。第一次单步中间举 8，第二次下方举 8。下方编译为 ADD UP 0。
- 在三行三列区域的左中和上中分别设 5 和 3，连到右中和下中。两条加法线都是绿色，交叉处独立。中间空着或放一张无输入的普通桌，运行都得到 5 和 3。删除纵线后中间桌立即恢复 ADD LEFT 0。交叉点不能设常数或当作其他线的端点，冲突显示 INVALID。

## 执行约定

- 常数第零拍举牌，普通桌没有输入就不举牌。每拍只看拍初的牌，同时提交结果。每人每次运行只举一次，保持到重置或编辑。已经读完的结果不会被后来举起的牌撤销。
- 每次编辑重新推导操作码，保留原始长线。沿途普通桌参与计算，横纵线内部交点跳过。删除途中桌子自动恢复长线。上下左右编码 -1、-2、-3、-4。默认加法，第二输入缺省为 0。仅支持水平或竖直的直线路径。
- 循环或缺数据显示 WAITING。除零等错误显示 MATH ERROR，当前拍不提交。绿色桌面表示已举牌。格内只预览前四个字符，选中查看数值。

## 开发接手指南

| 文件 | 从哪里读起 |
| --- | --- |
| [GridCore.h](Source/HumanGrid/GridCore.h) | `Desks` 保存原始布局和长线，`Cells` 保存生成的指令、实际来源和举牌状态 |
| [GridDemoHUD.cpp](Source/HumanGrid/GridDemoHUD.cpp) | 鼠标、手柄、选中边框、模式切换与绘制 |
| [Tests/test.cpp](Tests/test.cpp) | 两拍传递、交叉、方向判定、输入顺序、除零和循环测试 |

`Cell.Op` 对应 OpA，0 表示无运算，1 至 6 依次是加、减、乘、除、大于、小于。比较结果为 1 或 0。`Cell.A` 和 `Cell.B` 对应 OpB 和 OpC。负方向码只在操作数位置生效，Value 为 −1 仍是数字。例子中的下方课桌生成 `(1, -1, 0)`，即 `ADD UP 0`。没有独立 COPY 指令。

修改核心时，用 `CanFinish` 预览、`Finish` 确认连接。直接修改 `Desks` 后调用 `Reset()` 重新编译，再用 `Step()` 单步或 `Run()` 从头执行。不要在同一轮计算中修改布局。交叉与汇合由原始线的端点区分，交叉规则在编译时确定。

**下一步建议**先在 UE 5.9 编译插件，验证上面的两个实验和手柄操作。人物动画、关卡判题、运行中向其他课桌写值或修改指令、带历史状态的波场模拟都属于后续设想。当前每桌每轮只举一次牌，尚不能连续模拟波场。

## 独立运行核心测试

在插件仓库根目录运行，需启用断言。命令成功且无输出即通过。测试不覆盖 UE 界面或平台打包。

Linux / macOS

```sh
c++ -std=c++17 Tests/test.cpp -o gridtest && ./gridtest
```

Windows 的 x64 Native Tools Command Prompt

```bat
cl /std:c++17 /EHsc Tests\test.cpp && test.exe
```

## 常见问题

| 现象 | 检查项 |
| --- | --- |
| 找不到 Build.bat 或 Editor Target | 核对引擎安装路径、当前目录和项目的 `Source/*Editor.Target.cs` 文件名 |
| 找不到 GridDemoHUD | 检查插件目录是否多套一层，确认编译成功、插件已启用并重启编辑器 |
| INVALID | 检查红框处的常数、交叉点、输入数量和连线模式 |
| WAITING | 从等待桌向输入端追溯，查找没有初始数字的源桌或闭环 |
| MATH ERROR | 检查除数是否为零，或计算结果是否超出有限数值范围 |

## Steam Deck 验收清单

- 先用 Platforms → Windows 打包 Development，确保包含游戏地图。在 Windows 独立启动，验证上述步骤。发行前用 Shipping 包再测一轮。
- 复制完整打包目录到 Deck，桌面模式添加根目录 exe 为非 Steam 游戏，在属性 → 兼容性选择 Proton。切回游戏模式，用标准 Gamepad 布局运行。缺少运行库时检查 UE prerequisites 和 Steam 的运行库配置。
- 在 1280×800、1280×720 检查文字和边缘。全程不用鼠标键盘完成关卡、重置，休眠唤醒后再次操作。正式版还要覆盖菜单、退出、存档、外接手柄和输入提示。
- 用性能叠加层记录帧时间。先以稳定 30 FPS 为底线，关闭不需要的高成本渲染效果。自动运行加入固定逻辑步长，比较不同帧率下同一步的结果。
- Proton 跑 Windows 包与 Linux 原生包分开验收。原生 Linux 另需对应 UE 工具链、Vulkan 和大小写敏感路径测试。发布前参阅 [Valve 兼容性检查](https://partner.steamgames.com/doc/steamdeck/compat)。
