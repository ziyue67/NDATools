# NDATools

TCP/UDP 级多串口协议调试助手，基于 Qt Widgets 的桌面工具集。

## 功能页

| 页面 | 文件 | 说明 |
|---|---|---|
| TCP 客户端 | `formtcpclinet.*` | 连接远端 TCP 服务、收发数据 |
| TCP 服务端 | `formtcpserver.*` | 监听端口、管理连接 |
| UDP 客户端 | `formudplinet.*` | 向目标地址发送 UDP 报文 |
| UDP 服务端 | `formudpsever.*` | 绑定端口接收 UDP 报文 |
| 数据转换 | `formdataconversion.*` | HEX / ASCII 等格式互转 |
| 数据收发 | `formdateexchange.*` | 收发记录展示 |
| 统一错误处理 | `errorhandler.*` | 错误分级、弹窗提示、带锁写日志 |

主窗口 `mainwindow.*` 负责挂载上述页面，整体布局在 `mainwindow.ui` 里。

## 环境要求

| 组件 | 版本 / 路径 |
|---|---|
| Qt | **6.5.3** `D:/Qt/6.5.3/mingw_64`（本机唯一完整的套件） |
| 编译器 | MinGW 11.2 `D:/Qt/Tools/mingw1120_64/bin`（g++ / gdb） |
| CMake | `D:/Qt/Tools/CMake_64/bin/cmake.exe`（3.30.5） |
| 生成器 | Ninja `D:/Qt/Tools/Ninja/ninja.exe` |

> Qt 6.10.0 那套安装目录里的 `include/`、`bin/` 已不完整，CMake 配置会失败。统一用 6.5.3。

## 三种打开方式

### 1. VS Code（推荐日常开发）

装好 `.vscode/extensions.json` 里推荐的三个扩展后直接打开本目录：

- `Ctrl+Shift+B` → 配置 → 同步 IntelliSense → 编译，产物 `build-cmake/NDATools.exe`
- `F5` → gdb 调试（自动先构建）
- 命令面板 `Tasks: Run Task` 里还有：
  - `Qt6.5: 配置 (cmake)` 只做配置
  - `Qt6.5: 同步 IntelliSense` 刷新补全数据
  - `Qt6.5: 从头重新配置` 改了 CMakeLists 不生效时用

补全靠 `compile_commands.json`（编译数据库，含真实的 Qt 头路径与 `-D` 宏）。它由构建任务自动从 `build-cmake/` 复制到工程根目录，已被 `.gitignore` 排除。**第一次打开工程如果满屏红线，先跑一次构建。**

### 2. Qt Creator

直接打开 `NDATools.pro`，选 `Desktop Qt 6.5.3 MinGW 64-bit` 套件即可。qmake 与 CMake 两套构建互不干扰：

- qmake 产物在 `build/Desktop_Qt_*`
- CMake 产物在 `build-cmake/`

### 3. Visual Studio 2022

「打开本地文件夹」选中本目录，VS 会读取 `CMakePresets.json`，选 `qt6.5.3-mingw` 预设即可配置与调试（走 Ninja + MinGW，不需要装 Qt VS Tools）。

## 命令行构建

```bash
# 配置（生成 build-cmake/ 与编译数据库）
D:/Qt/Tools/CMake_64/bin/cmake.exe --preset qt6.5.3-mingw

# 编译
D:/Qt/Tools/CMake_64/bin/cmake.exe --build --preset qt6.5.3-mingw

# 运行（需要 Qt DLL 在 PATH 里）
PATH="D:/Qt/6.5.3/mingw_64/bin:$PATH" ./build-cmake/NDATools.exe
```

## 目录约定

```
NDATools.pro           Qt Creator / qmake 构建入口
CMakeLists.txt         VS Code / Visual Studio 构建入口（源码列表需与 .pro 同步）
CMakePresets.json      固定 Qt 6.5.3 + MinGW 11.2 + Ninja 的预设
.vscode/               任务、调试、补全配置（已入库，换机器可直接用）
images/                图标资源，由 imges.qrc 打包
build/                 Qt Creator 的构建目录（git 忽略）
build-cmake/           CMake 构建目录（git 忽略）
```

## 常见故障

### 满屏 `命名空间 "std" 没有成员 "variant"` / `缺少 类模板 "QList" 的参数列表` / `ld returned 1 exit status`

两种原因，别混为一谈：

1. **编译器用成了 MSVC**（Visual Studio 默认工具集、或 IDE 里选了 MSVC 套件）。
   症状里有 `#error 指令: "Qt requires a C++17 compiler... On MSVC, you must pass the /Zc:__cplusplus option to the compiler."`
   —— 这句只在 `Q_CC_MSVC` 分支里（`qcompilerdetection.h:1224`），所以见到它就说明是 MSVC 在编译。
   本机 Qt 是 MinGW 版，MSVC 根本链不了 `libQt6Core.a`，加 `/std:c++17 /Zc:__cplusplus` 也救不回来。
   **解法：切到 `qt6.5.3-mingw` 预设（Ninja + MinGW 11.2），别用 MSVC 生成器。**
   `CMakeLists.txt` 顶部已加了 `if(MSVC) message(FATAL_ERROR ...)` 提前拦截。

2. **CMakeLists.txt 的源码列表漏了文件**。`.pro` 里有的文件（例如 `network.cpp`、`inputvaildator.cpp`）
   没加进 `PROJECT_SOURCES` 时，能编译通过但链接时报一堆 `undefined reference to Network::...`，
   最后一行就是 `collect2.exe: error: ld returned 1 exit status`。
   `Network` 带 `Q_OBJECT`，不在源文件列表里 `AUTOMOC` 也不会生成它的 `staticMetaObject`。
   **解法：改源码时 `.pro` 与 `CMakeLists.txt` 两边同步。**

## 已知问题

- `FormTCPServer::CheckIPAddrIsVaild()` 目前是空实现，编译会报 `no return statement in function returning non-void` 警告，属于待完成功能。
- CMake 这套没有复刻 `.pro` 的 `RC_ICONS`：MinGW 的 windres 处理含空格路径的 `-I` 参数会失败，所以 CMake 产物在资源管理器里没有 exe 图标；窗口与任务栏图标来自 qrc，不受影响。需要 exe 图标请用 Qt Creator 构建。
