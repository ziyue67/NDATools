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
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Network Concurrent)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Network Concurrent)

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

    # 数据转换核心工具类 + 数据转换页及其子窗体
    dataconverter.cpp
    dataconverter.h

    formdataconversion.cpp
    formdataconversion.h
    formdataconversion.ui

    formchilddataconversion.cpp
    formchilddataconversion.h
    formchilddataconversion.ui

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

# ---------------------------------------------------------------------------
# exe 图标 + DPI 感知 manifest（对应 .pro 里的 RC_FILE += applogo.rc）
#
# 不能直接把 applogo.rc 交给 CMake 的 RC 规则：它会给 windres 传
#   -I "D:/C++VS pro/qt/NDATools" ...
# 而 windres 转发给 cpp 时按空格把路径拆开，报
#   cc1.exe: fatal error: pro/qt/NDATools: No such file or directory
# （本项目路径里有空格 "C++VS pro"）。
#
# 实测手工调用 windres 且不带任何 -I 时，它会按 .rc 自身所在目录解析
# NDATools.manifest 和 ./images/NDALogo.ico，完全正常。所以这里自己生成 .o。
# ---------------------------------------------------------------------------
if(WIN32 AND CMAKE_RC_COMPILER)
    set(RC_OBJECT "${CMAKE_BINARY_DIR}/applogo_res.o")
    add_custom_command(
        OUTPUT "${RC_OBJECT}"
        COMMAND "${CMAKE_RC_COMPILER}" -O coff
                "${CMAKE_CURRENT_SOURCE_DIR}/applogo.rc" "${RC_OBJECT}"
        DEPENDS
            "${CMAKE_CURRENT_SOURCE_DIR}/applogo.rc"
            "${CMAKE_CURRENT_SOURCE_DIR}/NDATools.manifest"
            "${CMAKE_CURRENT_SOURCE_DIR}/images/NDALogo.ico"
        COMMENT "编译 applogo.rc（exe 图标 + DPI manifest）"
        VERBATIM
    )
    add_custom_target(NDATools_res DEPENDS "${RC_OBJECT}")
    add_dependencies(NDATools NDATools_res)

    # 把资源对象直接塞给链接器（放在 CMake 记录的对象文件之后，保证资源最后合并）
    set_property(TARGET NDATools APPEND PROPERTY LINK_LIBRARIES "${RC_OBJECT}")
endif()

target_link_libraries(NDATools PRIVATE
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::Network
    Qt${QT_VERSION_MAJOR}::Concurrent
)

# 说明：exe 文件图标（.pro 里的 RC_ICONS）这里没有复刻。
# MinGW 的 windres 处理含空格路径的 -I 参数会失败，属于工具链问题；
# 窗口/任务栏图标来自 imges.qrc，不受影响。需要 exe 图标时用 Qt Creator（qmake）构建。

# 让 exe 落在构建目录根部，方便直接运行（与 qmake 输出位置一致）
set_target_properties(NDATools PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
)
