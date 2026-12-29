# Human Grid · 举牌教室

UE5 C++ 插件，10×10 HUD 原型。仓库根目录就是插件，不能直接当作 .uproject 打开。

## 第一次运行

1. 用 UE5 新建 Games → Blank → C++ 项目，取名 GridLab。确认空项目能运行，关闭编辑器。
2. 在 GridLab.uproject 旁建 Plugins/HumanGrid 文件夹。把本仓库内容复制进去，确保路径是 GridLab/Plugins/HumanGrid/HumanGrid.uplugin。GitHub 下载的 GPU-master 需改名为 HumanGrid。
3. Windows 可用下文的 Build.bat 编译。重新打开项目，在 Edit → Plugins 中确认 Human Grid 启用。
4. 在内容浏览器新建 Blueprint Class，父类选 GameModeBase，命名 BP_GridMode。打开 Class Defaults，把 HUD Class 改为 GridDemoHUD，编译并保存。
5. 打开空地图，在 World Settings → GameMode Override 选 BP_GridMode。保存地图，在 Project Settings → Maps & Modes 把 Game Default Map 设为这张地图。点击 Play，再点击游戏窗口取得焦点。
6. 点击虚线格放桌，右键点击实心格选中编辑。按 W/S 调整数值，按数字 0 直接设置零。O 切换运算符，常数先切回加法。已有输入线的桌子要先移除输入线才能改常数。
7. 左键单击已有课桌起线，松开后预览仍保留。同排或同列可用落点以绿色边框提示。再左击一次确认，空位自动生成课桌和实线。重复连接删除线，右键取消。斜线无效，可重新选择。默认依次填 B 和 C，减数和除数自动排到 C。最多两条。删除第一条后第二条前移。
8. Enter 从头运行，Tab 单步，R 清除结果保留布局。方向键移动，空格放桌或选择起点和终点，Delete 取消选线或删除桌子。手柄依次用 Menu、RT、X、十字键、A、B，RB/LB 调数字，Y 切换运算符。

## 线模式（试行）

起线默认 +，用 Q/E 或 LB/RB 循环切换。仅同排或同列的合法目标显示预览，斜向点击保持拉线状态。重复连接移除该线。改模式时先移除再接。
- 绿线 + 和 * 表示加数和乘数，金线 - 和 / 表示减数和除数。看箭头旁的符号区分。单线默认分别得到 x、x、-x、1/x。
- 两线支持 ++、+-、**、*/，减数和除数可先接。混用加乘、双减和双除暂不支持。零作除数在运行时报错。
- 特殊模式仅作用于终点，途中课桌按普通输入计算。全为 + 时沿用 O 键手动指定的桌面运算，其他组合由线模式决定。

## Windows 使用 VS Code

安装 Visual Studio Build Tools 2022 的“使用 C++ 的桌面开发”，包含 UE 版本支持的 MSVC v143 x64/x86 和 Windows SDK。VS Code 可装 Microsoft C/C++ 扩展。无需 .sln 或资源管理器右键菜单。
关闭编辑器，在 GridLab.uproject 所在目录打开 PowerShell，替换引擎版本和项目名。

```powershell
$UE = 'C:\Program Files\Epic Games\UE_5.5'
$Project = (Resolve-Path .\GridLab.uproject).Path
& "$UE\Engine\Build\BatchFiles\Build.bat" GridLabEditor Win64 Development "-Project=$Project" -WaitMutex
```

上述命令要求项目有 Source/GridLabEditor.Target.cs。纯蓝图项目可先通过工具 → 新建 C++ 类添加一个空类，或使用空白 C++ 项目。插件必须放在 Plugins/HumanGrid 下。

## 两个实验

- 摆出左、中、右和中下四桌。左设 5，右设 3，左→中、右→中、中→下。中、下默认加法。第一次单步中间举 8，第二次下方举 8。下方编译为 ADD UP 0。
- 在三行三列区域的左中和上中分别设 5 和 3，连到右中和下中。两条加法线都是绿色，交叉处独立。中间空着或放一张无输入的普通桌，运行都得到 5 和 3。删除纵线后中间桌立即恢复 ADD LEFT 0。交叉点不能设常数或当作其他线的端点，冲突显示 INVALID。

## 执行约定

- 常数第零拍举牌，普通桌没有输入就不举牌。每拍只看拍初的牌，同时提交结果。每人每次运行只举一次，保持到重置或编辑。已经读完的结果不会被后来举起的牌撤销。
- 每次编辑重新推导操作码，保留原始长线。沿途普通桌参与计算，横纵线内部交点跳过。删除途中桌子自动恢复长线。上下左右编码 -1、-2、-3、-4。默认加法，第二输入缺省为 0。当前仅支持直线模式。
- 循环或缺数据显示 WAITING。除零等错误显示 MATH ERROR，当前拍不提交。绿色桌面表示已举牌。格内只预览前四个字符，选中查看数值。
- Source/HumanGrid/GridCore.h 为独立 C++17 核心。修改 Desks 后调用 Reset 再 Step，或直接 Run。运行时不要修改布局。GridDemoHUD.cpp 只负责交互和绘制。暂未实现动画、跨桌写指令或波场。

- Linux 或 macOS 在仓库根目录执行 `c++ -std=c++17 Tests/test.cpp -o gridtest && ./gridtest`。Windows 在 VS 开发者命令提示符执行 `cl /std:c++17 /EHsc Tests\\test.cpp && test.exe`。成功时无输出。只测试核心。

## Steam Deck 验收清单

- 先用 Platforms → Windows 打包 Development，确保包含游戏地图。在 Windows 独立启动，验证上述步骤。发行前用 Shipping 包再测一轮。
- 复制完整打包目录到 Deck，桌面模式添加根目录 exe 为非 Steam 游戏，在属性 → 兼容性选择 Proton。切回游戏模式，用标准 Gamepad 布局运行。缺少运行库时检查 UE prerequisites 和 Steam 的运行库配置。
- 在 1280×800、1280×720 检查文字和边缘。全程不用鼠标键盘完成关卡、重置，休眠唤醒后再次操作。正式版还要覆盖菜单、退出、存档、外接手柄和输入提示。
- 用性能叠加层记录帧时间。先以稳定 30 FPS 为底线，关闭不需要的高成本渲染效果。自动运行加入固定逻辑步长，比较不同帧率下同一步的结果。
- Proton 跑 Windows 包与 Linux 原生包分开验收。原生 Linux 另需对应 UE 工具链、Vulkan 和大小写敏感路径测试。发布前参阅 [Valve 兼容性检查](https://partner.steamgames.com/doc/steamdeck/compat)。
