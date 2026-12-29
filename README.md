# Human Grid · 凑出 10

UE5 C++ 项目插件，包含一个用 HUD 绘制的三人关卡。无需导入美术资源。仓库根目录就是插件，不能直接当作 .uproject 打开。

## 第一次运行

1. 用 UE5 新建 Games → Blank → C++ 项目，取名 GridLab。确认空项目能运行，关闭编辑器。
2. 在 GridLab.uproject 旁建 Plugins/HumanGrid 文件夹。把本仓库内容复制进去，确保路径是 GridLab/Plugins/HumanGrid/HumanGrid.uplugin。GitHub 下载的 GPU-master 需改名为 HumanGrid。
3. Windows 下右键 .uproject 生成 Visual Studio 项目文件。打开 .sln，选择 Development Editor 和 Win64，生成 GridLab。重新打开项目，在 Edit → Plugins 中确认 Human Grid 启用。
4. 在内容浏览器新建 Blueprint Class，父类选 GameModeBase，命名 BP_GridMode。打开 Class Defaults，把 HUD Class 改为 GridDemoHUD，编译并保存。
5. 打开空地图，在 World Settings → GameMode Override 选 BP_GridMode。保存地图，在 Project Settings → Maps & Modes 把 Game Default Map 设为这张地图。点击 Play，再点击游戏窗口取得焦点。
6. 按 Enter 或手柄 A，中央应为 3。按右，再按上七次，把右侧 2 调到 9。再次单步应显示 Solved!。按 R 或手柄 X 重置。手柄使用十字键。

## 如何改代码

- Source/HumanGrid/GridDemoHUD.cpp 设置初值、输入和显示。HUD 轮询按键用于快速演示，正式关卡建议迁到 PlayerController 和 Enhanced Input，避免逻辑依赖绘制。
- Source/HumanGrid/GridCore.h 是独立 C++17 核心。Cell 顺序为 Value、Op、A、B。0 保持，1 到 6 依次为加、减、乘、除、大于、小于。操作数 -1 到 -4 对应上、下、左、右。Value 中的负数仍是普通数值。
- Step 统一读取旧值，成功返回 -1。失败返回从零开始的行优先格子编号，整步不提交。小网格使用固定数组，大波场应换成堆上的可复用缓冲区。尚未实现跨格写指令、历史层和波场。
- Linux 或 macOS 在仓库根目录执行 `c++ -std=c++17 Tests/test.cpp -o gridtest && ./gridtest`。Windows 在 VS 开发者命令提示符执行 `cl /std:c++17 /EHsc Tests\\test.cpp && test.exe`。成功时无输出。只测试核心。

## Steam Deck 验收清单

- 先用 Platforms → Windows 打包 Development，确保包含游戏地图。在 Windows 独立启动，验证上述步骤。发行前用 Shipping 包再测一轮。
- 复制完整打包目录到 Deck，桌面模式添加根目录 exe 为非 Steam 游戏，在属性 → 兼容性选择 Proton。切回游戏模式，用标准 Gamepad 布局运行。缺少运行库时检查 UE prerequisites 和 Steam 的运行库配置。
- 在 1280×800、1280×720 检查文字和边缘。全程不用鼠标键盘完成关卡、重置，休眠唤醒后再次操作。正式版还要覆盖菜单、退出、存档、外接手柄和输入提示。
- 用性能叠加层记录帧时间。先以稳定 30 FPS 为底线，关闭不需要的高成本渲染效果。自动运行加入固定逻辑步长，比较不同帧率下同一步的结果。
- Proton 跑 Windows 包与 Linux 原生包分开验收。原生 Linux 另需对应 UE 工具链、Vulkan 和大小写敏感路径测试。发布前参阅 [Valve 兼容性检查](https://partner.steamgames.com/doc/steamdeck/compat)。
