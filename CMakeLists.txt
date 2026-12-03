cmake_minimum_required(VERSION 3.16)

# ---------------------------------------------------------------------------
# NDATools —— TCP/UDP 多串口协议调试助手
#
# 这份 CMakeLists 与 NDATools.pro 描述同一份源码：
#   * Qt Creator 走 .pro（qmake）
#   * VS Code / Visual Studio 走 CMakeLists（CMake）
# 两者构建产物互不干扰。修改源码列表时请两边同步。
# ---------------------------------------------------------------------------

project(NDATools VERSION 1.0.0 LANGUAGES CXX)

# 本机唯一完整的 Qt 是 MinGW 版（D:/Qt/6.5.3/mingw_64）。用 MSVC 编译它必然失败：
#   1) MSVC 默认 __cplusplus == 199711L，Qt 头部 qcompilerdetection.h 直接 #error
#   2) 就算加上 /std:c++17，MSVC 生成的 .obj 也链接不了 MinGW 的 libQt6*.a
# 所以这里直接把错误提前成一行，别让人在几百条模板错误里找原因。
if(MSVC)
    message(FATAL_ERROR "Qt 是 MinGW 版，请选用 CMakePresets 的 qt6.5.3-mingw 预设（Ninja + MinGW 11.2），不要用 MSVC 生成器/工具集。")
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)

# qmake 里由 qmake 自动完成的三件事，CMake 这边显式打开
set(CMAKE_AUTOMOC ON)   # 处理 Q_OBJECT / moc_*.cpp
set(CMAKE_AUTOUIC ON)   # 把 *.ui 编译成 ui_*.h
set(CMAKE_AUTORCC ON)   # 把 *.qrc 编译成 qrc_*.cpp

# Qt5 / Qt6 双兼容：优先 Qt6，找不到再回退 Qt5
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Network)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Network)

set(PROJECT_SOURCES
    main.cpp

    mainwindow.cpp
    mainwindow.h
    mainwindow.ui

    errorhandler.cpp
    errorhandler.h

    # 网络层与输入校验（Network 带 Q_OBJECT，必须在源文件列表里 AUTOMOC 才会生成 moc）
    network.cpp
    network.h

    inputvaildator.cpp
    inputvaildator.h

    formdataconversion.cpp
    formdataconversion.h
    formdataconversion.ui

    formdateexchange.cpp
    formdateexchange.h
    formdateexchange.ui

    formtcpclinet.cpp
    formtcpclinet.h
    formtcpclinet.ui

    formtcpserver.cpp
    formtcpserver.h
    formtcpserver.ui

    formudplinet.cpp
    formudplinet.h
    formudplinet.ui

    formudpsever.cpp
    formudpsever.h
    formudpsever.ui

    imges.qrc
)

# WIN32：GUI 子系统程序，不弹控制台窗口（等价于 qmake 的 QT += widgets 默认行为）
add_executable(NDATools WIN32 ${PROJECT_SOURCES})

target_link_libraries(NDATools PRIVATE
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::Network
)

# 说明：exe 文件图标（.pro 里的 RC_ICONS）这里没有复刻。
# MinGW 的 windres 处理含空格路径的 -I 参数会失败，属于工具链问题；
# 窗口/任务栏图标来自 imges.qrc，不受影响。需要 exe 图标时用 Qt Creator（qmake）构建。

# 让 exe 落在构建目录根部，方便直接运行（与 qmake 输出位置一致）
set_target_properties(NDATools PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
)
