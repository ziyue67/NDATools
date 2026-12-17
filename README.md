# NDATools

NDATools 是一个基于 Qt Widgets 的 TCP/UDP 协议网络调试工具集（Windows 桌面程序）。程序把 TCP 客户端、TCP 服务端、UDP 客户端、UDP 服务端以及“数据转换 / 数据校验”工具集成在同一个主窗口的五个页签中，并配套统一的输入校验、错误提示与日志记录。

## 1. 项目背景

网络与嵌入式联调时，经常需要同时扮演 TCP/UDP 的客户端与服务端，观察收发报文，并对报文做进制转换、CRC 或哈希校验；这些操作往往分散在多个工具里。NDATools 将它们收拢到一个桌面程序中：

- 五个页签各自独立完成一类调试任务，互不干扰，又共享相同的交互风格与公共组件；
- 网络层基于 Qt Network 的信号槽异步模型，界面不会被连接、收发阻塞；
- 数据转换与校验由纯静态工具类 `DataConverter` 实现，大数据量时自动转到后台线程计算；
- 输入校验、错误弹窗与错误日志分别由 `InputValidator` 与 `ErrorHandler` 统一提供。

技术栈为 C++17 + Qt Widgets / Qt Network / Qt Concurrent，CMake 构建时优先查找 Qt 6，找不到再回退 Qt 5。当前开发与验证环境为 Qt 6.5.3 + MinGW 11.2 64 位，目标平台为 Windows 桌面。

> 说明：早期 README 中曾称其为“多串口协议调试助手”，当前代码聚焦 TCP/UDP 通信，不包含串口（UART）实现。

## 2. 主要用途

1. **TCP 调试**：客户端连接远端服务并发送文本消息；服务端在指定地址端口监听，接受多个客户端连接、记录收到的数据并自动回显，也可向所有已连接客户端群发测试消息。
2. **UDP 调试**：客户端向目标地址端口发送数据报并查看回包；服务端绑定本地端口，循环处理收到的数据报并自动回复，还能向最近一次发来数据的客户端发送测试消息。
3. **数据转换与校验**：完成十进制与二进制互转、字符数与 UTF-8 字节数统计，以及 CRC16、CRC32、MD5、SHA1、SHA256 的批量计算。
4. **辅助排查**：对 IP、端口等输入做格式校验并给出明确提示；统一记录并保存各页通信日志，便于复现与排查问题。

## 3. 核心功能

| 页面 | 主要能力 | 实现文件 |
| --- | --- | --- |
| TCP 服务端 | 枚举本机 IPv4 地址供选择；启动 / 停止监听；维护多客户端连接列表；收到数据按 UTF-8 记录日志并回复 `Sever response:<原内容>`；向所有已连接客户端群发测试消息；日志裁剪与落盘 | `formtcpserver.*` |
| TCP 客户端 | 输入或选择 IP / 主机名与端口发起连接；连接成功后发送 UTF-8 文本；接收数据显示在日志区；自动测试开关按约 1.5 秒周期重发消息，消息中的 `%1` 会替换为递增序号；支持断开与关闭 | `formtcpclinet.*`、`network.*` |
| UDP 服务端 | 选择或填写本机 IP 与端口；启动 / 停止绑定监听；循环读取全部待处理数据报并记录；每收到一条数据报即向来源回复 `[Server reply:<内容>`；向最近一次来报的客户端发送测试消息 | `formudpsever.*` |
| UDP 客户端 | “连接”仅校验目标并锁定地址（UDP 无连接），首次使用时懒创建 `QUdpSocket`；以 UTF-8 发送数据报；接收数据报写入日志；自动测试按约 1.5 秒周期重发输入框内容 | `formudplinet.*` |
| 数据转换工具（数据转换子页） | 十进制 → 二进制、二进制 → 十进制；负数按 32 位无符号补码输出并按 8 位分组；二进制输入最多 63 位；输入 / 输出字符数与 UTF-8 字节数统计（停止输入 300ms 后刷新）；清空、交换输入输出、复制结果 | `formdataconversion.*`、`dataconverter.*` |
| 数据转换工具（数据校验子页） | 一次输入同时计算 CRC16（CRC-16-CCITT）、CRC32（IEEE 802.3）、MD5、SHA1、SHA256；结果大小写切换；一键复制全部结果 | `formchilddataconversion.*`、`dataconverter.*` |
| 公共能力 | 输入校验（IP、端口、主机名、路径、长度、数值范围、十六进制、Base64 等）；错误分级弹窗与线程安全日志；`QSettings` 记忆各页最近一次配置；各页日志裁剪与保存 | `inputvaildator.*`、`errorhandler.*`、网络各页 |

**数据规模与异步策略**

- 数据转换子页：输入上限 50000 字符；超过 15000 字符时用 `QtConcurrent::run` 在后台线程执行转换，计算期间禁用转换、清空、交换、复制按钮。
- 数据校验子页：输入上限 200000 字符；超过 40000 字符时异步计算，完成后通过 `QFutureWatcher` 回到界面线程展示。

## 4. 系统架构与模块结构

### 4.1 总体架构

```mermaid
flowchart TB
    subgraph UI["主窗口 MainWindow（QTabWidget，5 个页签）"]
        T1["TCP 服务端<br/>FormTCPServer"]
        T2["TCP 客户端<br/>FormTCPClinet"]
        T3["UDP 服务端<br/>FormUDPSever"]
        T4["UDP 客户端<br/>FormUDPLinet"]
        T5["数据转换工具<br/>FormDateExChange"]
        T51["数据转换<br/>FormDataConversion"]
        T52["数据校验<br/>FormChildDataConversion"]
        T5 --> T51
        T5 --> T52
    end
    subgraph SVC["公共支撑"]
        IV["InputValidator<br/>输入校验"]
        EH["ErrorHandler<br/>统一错误弹窗与日志"]
        DC["DataConverter<br/>进制转换 / CRC / 哈希"]
    end
    subgraph BASE["网络与存储"]
        NET["Network<br/>TCP 客户端通信封装"]
        QN["Qt Network<br/>QTcpServer / QUdpSocket"]
        FS["QSettings 与日志文件<br/>%APPDATA%\\NDATools"]
    end
    T1 --> QN
    T2 --> NET
    T2 --> IV
    T4 --> IV
    T3 --> QN
    T4 --> QN
    T1 --> EH
    T2 --> EH
    T3 --> EH
    T4 --> EH
    T51 --> DC
    T52 --> DC
    T51 --> EH
    T52 --> EH
    T1 --> FS
    T2 --> FS
    T3 --> FS
    T4 --> FS
    T51 --> FS
    T52 --> FS
```

`MainWindow` 只负责挂载页签与在关闭时保存四个网络页的日志；每个页签是独立的 `QWidget`，自行管理控件状态、通信对象与日志队列。

### 4.2 模块划分

| 文件 | 职责 |
| --- | --- |
| `main.cpp` | 程序入口：Qt 5 下的高 DPI 属性设置、创建 `QApplication` 并显示主窗口 |
| `mainwindow.h/.cpp`、`mainwindow.ui` | 主窗口与页签布局；`closeEvent` 依次调用 TCP 服务端、TCP 客户端、UDP 服务端、UDP 客户端页的 `saveLog()` |
| `formtcpserver.h/.cpp` | TCP 服务端页：监听、多客户端连接管理与日志、数据回显、群发消息 |
| `formtcpclinet.h/.cpp` | TCP 客户端页：连接管理、消息发送、自动测试、日志与配置记忆 |
| `formudpsever.h/.cpp` | UDP 服务端页：绑定监听、循环读取数据报、自动回复、向最近客户端发送测试消息 |
| `formudplinet.h/.cpp` | UDP 客户端页：目标校验、懒创建套接字、发送数据报、接收展示、自动测试 |
| `formdateexchange.h/.cpp/.ui` | “数据转换工具”容器页：内部用 `QTabWidget` 嵌入数据转换与数据校验两个子页 |
| `formdataconversion.h/.cpp` | 数据转换子页：类型选择、同步 / 异步转换、统计、日志队列 |
| `formchilddataconversion.h/.cpp` | 数据校验子页：同步 / 异步计算五种校验值、大小写切换、复制全部 |
| `dataconverter.h/.cpp` | `DataConverter` 纯静态工具类：进制转换、字符 / 字节统计、CRC16 / CRC32 查表算法、MD5 / SHA1 / SHA256 |
| `network.h/.cpp` | `Network`：封装 TCP 客户端的连接、断开、文本 / 字节发送、接收、自动测试定时器与错误翻译 |
| `inputvaildator.h/.cpp` | `InputValidator`：静态校验工具，预编译正则，统一返回 `ValidationResult` |
| `errorhandler.h/.cpp` | `ErrorHandler` 单例：统一错误弹窗、按级别记日志、加锁写文件、按 5MB 滚动 |
| `NDATools.pro`、`CMakeLists.txt`、`CMakePresets.json` | qmake 与 CMake 两套构建入口及预设 |
| `applogo.rc`、`NDATools.manifest`、`imges.qrc`、`images/` | exe 图标、DPI 感知清单与界面图标资源 |
| `LICENSE` | MIT 许可证 |

### 4.3 核心类说明

- **`Network`**：内部持有 `QTcpSocket` 与 `QTimer`。构造时预分配 8KB 接收缓冲并设置套接字选项（低延迟、保活、读缓冲 16KB、收发缓冲 32KB）；`ClientConnectToServer` 在目标变化时先断开旧连接，再异步 `connectToHost`；`ReadSeverMsg` 读取数据并以 UTF-8 发出 `dataReceived`；自动测试由 `StartTimerOutFunc` 周期发送消息，`%1` 可替换为计数；错误统一映射为中文原因后发出 `connectionFailed`。
- **`DataConverter`**：无实例的静态工具类；`decimalToBinary` / `binaryToDecimal` 返回带 `sucess`、`data`、`errorMessage` 的 `ConversionResult`；`calculateChecksums` 将输入转 UTF-8 字节后一次性计算五种校验值，CRC16 为 4 位十六进制、CRC32 为 8 位，其余为完整十六进制串。
- **`InputValidator`**：提供 IP、端口、主机名、网络地址、文件路径、非空、长度、数值范围、十六进制、Base64 等校验方法，返回值包含是否合法与错误说明。
- **`ErrorHandler`**：单例，日志写入应用数据目录下按日期命名的 `NDATools_yyyyMMdd.log`；`LogError` 仅记录，`handleError` 按级别弹窗（`Fatal` 记录后退出程序）；`LOG_Error` / `LOG_Warning` / `LOG_Info` / `HANDLE_ERROR` 宏统一格式与默认级别。

## 5. 系统流程及分步解析

> 流程图使用 Mermaid 语法，在 Typora、GitHub 或安装了 Mermaid 插件的 VS Code 中可渲染；不渲染时以下分步解析同样完整。

### 5.1 程序启动与页面加载

1. `main()` 在创建 `QApplication` 前针对 Qt 5 开启高 DPI 支持。
2. 创建主窗口，`setupUi` 生成 `QTabWidget` 并实例化五个页签；`FormDateExChange` 在自身构造时再次通过 `setupUi` 创建“数据转换”和“数据校验”两个子页。
3. 各网络页在构造时恢复上次配置（IP、端口、默认示例地址与提示文本），初始化按钮的可用状态；服务端页枚举本机 IPv4 地址填充下拉框。
4. 用户在各页操作；关闭主窗口时 `closeEvent` 依次保存 TCP 服务端、TCP 客户端、UDP 服务端、UDP 客户端四个页面的日志。

### 5.2 TCP 通信流程

```mermaid
sequenceDiagram
    autonumber
    participant U as 使用者
    participant C as TCP 客户端页 + Network
    participant S as 对端 TCP 服务
    participant V as TCP 服务端页

    U->>C: 填写 IP/端口，点击连接
    C->>C: 校验地址与端口，保存 QSettings
    C->>S: connectToHost 异步连接
    S-->>C: connected
    C->>C: 启用发送与自动测试，记录日志
    U->>C: 输入文本并点击发送（或开启自动测试）
    C->>S: write（UTF-8）
    S-->>V: 新连接 / 数据可读
    V->>V: 记录发送方地址，readAll 写入日志
    V-->>S: 回复 Sever response: + 原文
    S-->>C: readyRead → dataReceived
    C->>C: 日志追加“接收: ...”
```

**TCP 客户端分步解析**

1. 点击“连接”：读取 IP / 主机名与端口，依次用 `validatorNetworkAddress`、`validatorPort` 校验；不合法则通过 `HANDLE_ERROR` 弹窗并聚焦对应控件。
2. 校验通过后把目标写入 `QSettings`（键 `TCPClient/lastIp`、`TCPClient/lastPort`），调用 `NetworkClient.ClientConnectToServer` 异步连接；若之前连向其他地址会先断开。
3. 连接成功：`onConnected` 重置消息计数并重新设置套接字选项，发出 `connectionEstablished`；界面启用发送、自动测试与断开按钮并写日志。失败：`onSocketError` 把错误码翻译为中文原因，界面恢复可重连状态并写日志。
4. 发送消息：`on_pushButton_TCPClinetSendMsg_clicked` 校验输入非空且已连接，调用 `ClientSendMsgToServer` 以 UTF-8 写入，并在日志区追加时间戳与发送内容。
5. 自动测试：勾选后把当前输入内容设为自动测试消息并启动定时器，约每 1.5 秒调用 `StartTimerOutFunc` 发送一次（内容中的 `%1` 替换为递增计数），同时禁用手动输入与发送按钮；取消勾选则停止定时器并恢复手动操作。
6. 接收数据：`readyRead` 触发 `ReadSeverMsg`，单次可读数据超过 1MB 时直接丢弃并输出告警，否则 `readAll` 后按 UTF-8 发出 `dataReceived`，界面在日志区追加“接收: ...”；日志超过阈值时裁剪旧行。

**TCP 服务端分步解析**

1. 构造时枚举本机 IPv4 地址，读取 `QSettings` 中上次的监听地址与端口（默认端口 12345）。
2. 点击启动：校验 IP 为合法 IPv4、端口在 1～65535，调用 `QTcpServer::listen`；成功后保存配置、禁用启动按钮并写日志；失败则记录错误原因。
3. 新连接到达：`newConnection` 触发 `TcpServerConnectedFunc`，取出待处理套接字加入 `tcpSocketList`，绑定其 `readyRead` 与 `disconnected`，记录对端地址与端口。
4. 收到数据：`ReadAllDataFunc` 读取该客户端全部字节，按 UTF-8 记录日志，并回复 `Sever response:` 加原内容。
5. 群发测试消息：校验服务正在运行、内容非空且存在已连接客户端后，遍历列表向所有处于连接状态的客户端写入 UTF-8 数据，并记录发送日志。
6. 客户端断开：从列表移除并 `deleteLater`，写日志；点击停止监听时关闭服务器并断开清空全部客户端；关闭窗口时保存日志。

### 5.3 UDP 通信流程

```mermaid
flowchart TD
    A["UDP 客户端页：填写目标 IP / 端口，点击连接"] --> B["校验地址与端口，保存配置，标记已连接<br/>首次使用时创建 QUdpSocket 并绑定 readyRead"]
    B --> C["输入文本，点击发送或开启自动测试"]
    C --> D["writeDatagram：以 UTF-8 发送到目标地址端口"]
    D --> E["UDP 服务端页：readyRead 触发循环读取"]
    E --> F["bind 成功前提下循环处理全部待读数据报<br/>记录来源地址与端口为最近客户端"]
    F --> G["日志记录接收内容，并向来源回复 Server reply 报文"]
    G --> H["UDP 客户端页：readyRead 逐条读取数据报<br/>日志追加 Receive 内容"]
    H --> I["UDP 服务端页：填写测试消息并点击发送<br/>向最近客户端 writeDatagram"]
```

**UDP 客户端分步解析**

1. 点击“连接”：校验 IP / 主机名与端口，保存 `UDPClient/lastIp`、`UDPClient/lastPort`；UDP 无连接，程序仅将目标视为已连接并解锁发送、自动测试等控件，同时懒创建 `QUdpSocket`。
2. 发送：读取输入框文本并去空白，要求非空；再次校验目标地址为 IPv4 后调用 `writeDatagram` 发送 UTF-8 字节，记录日志并裁剪。
3. 自动测试：勾选后约每 1.5 秒触发一次发送槽函数，重新发送输入框内容；断开时停止定时器并清空勾选。
4. 接收：`readyRead` 触发 `ReadServerDatagramFunc`，循环读取所有待处理数据报（按实际字节数收缩缓冲），以 UTF-8 解码后在日志区追加时间戳与 `Receive:` 内容。
5. 断开 / 关闭：断开仅恢复界面状态并写提示；关闭按钮保存日志后退出应用，窗口关闭事件也会保存日志。

**UDP 服务端分步解析**

1. 构造时枚举本机 IPv4 地址、恢复上次配置（默认端口 9999），创建 `QUdpSocket` 并连接 `readyRead`。
2. 点击“启动监听”：校验 IP 与端口后 `bind(address, port)`；成功后按钮文字变为“关闭监听”，记录配置与启动日志；再次点击则 `abort` 停止监听并恢复按钮文字。
3. 收到数据报：`updSeverReadPendingDatagrams` 在 `hasPendingDatagrams()` 循环中按 `pendingDatagramSize()` 分配缓冲并读取，记录来源地址与端口为“最近客户端”，日志写入接收内容，随后回复 `[Server reply:` 加原内容的数据报。
4. 发送测试消息：仅在服务运行且存在最近客户端、消息非空时，向该客户端 `writeDatagram` 并记录发送结果。
5. 日志与退出：日志列表行数超限时裁剪；关闭窗口或点击退出时保存日志到应用数据目录。

### 5.4 数据转换与数据校验流程

```mermaid
flowchart TD
    A["数据转换子页：输入文本，点击转换"] --> B{"输入非空且不超过 50000 字符？"}
    B -->|"否"| X["提示错误并保留原结果"]
    B -->|"是"| C{"长度超过 15000 字符？"}
    C -->|"否"| D["同步调用 DataConverter 转换"]
    C -->|"是"| E["禁用按钮，QtConcurrent 后台转换"]
    D --> F["显示结果或错误，更新输出字节统计"]
    E --> G["QFutureWatcher finished 回调<br/>恢复按钮并显示结果"]
    F --> H["写入转换日志队列"]
    G --> H
    I["数据校验子页：输入数据，点击计算"] --> J{"输入非空且不超过 200000 字符？"}
    J -->|"否"| Y["提示错误"]
    J -->|"是"| K{"长度超过 40000 字符？"}
    K -->|"否"| L["同步计算五种校验值"]
    K -->|"是"| M["QtConcurrent 后台计算"]
    L --> N["按大小写选项显示 CRC16 / CRC32 / MD5 / SHA1 / SHA256"]
    M --> N
    N --> O["记录校验日志，可一键复制全部结果"]
```

**数据转换分步解析**

1. 输入文本变化时重启 300ms 防抖定时器，到点后调用 `DataConverter::getDataInfo` 刷新“字符数 / 字节数”。
2. 点击“转换”：为空或超过 50000 字符直接提示；否则按下拉框选项（十进制→二进制 / 二进制→十进制）计算。
3. 十进制→二进制：解析为 `qint64`，非负数直接转二进制；负数转 32 位无符号补码并左补零到 32 位；结果按每 8 位插入空格分组。二进制→十进制：去除空白与 `-`、`:` 分隔符，只接受 `0/1` 且最多 63 位，再按二进制解析为十进制字符串。
4. 长度超过 15000 字符时进入异步模式：按钮置灰，后台线程执行转换，完成后由 `QFutureWatcher::finished` 回调恢复界面并展示结果。
5. 其他操作：清空输入输出与统计；交换输入输出内容并同步更新统计；复制输出到剪贴板。每次操作都写入日志队列，关闭页面时尝试将日志保存到 `DataConversionLogfile.txt`。

**数据校验分步解析**

1. 点击“计算校验值”：空输入或超过 200000 字符给出提示；否则按长度选择同步（≤40000）或异步（>40000）执行 `DataConverter::calculateChecksums`。
2. 输入按 UTF-8 转为字节数组后一次性计算：CRC16（查表，初值 `0xFFFF`）格式化为 4 位十六进制；CRC32（查表，初值与结果异或 `0xFFFFFFFF`）为 8 位十六进制；MD5、SHA1、SHA256 由 `QCryptographicHash` 生成完整十六进制串。
3. 根据“大写”复选框决定结果显示为大写或小写；异步模式完成后同理刷新五个结果框。
4. 支持复制全部结果到剪贴板，操作写入校验日志队列；关闭页面时尝试保存到 `DataChecksumLog.txt`。

### 5.5 统一错误处理与日志

1. 首次调用 `ErrorHandler::instance()` 时在应用数据目录创建并按日期命名日志文件（`NDATools_yyyyMMdd.log`），写入启动标记。
2. `handleError(type, level, message, parent)` 先加锁调用 `LogError` 记录“时间 + 来源类型 + 级别 + 内容”，再按级别选择图标弹出模态提示框；`Fatal` 级别在提示后退出应用。
3. `LogError` 写入前检查 5MB 阈值，超过则将当前日志按时间戳重命名滚动并重新创建；写文件后立即刷新，保证日志落盘。
4. 各网络页的界面日志区在追加时自动裁剪（默认保留约 1000 行，每次超出删除约 200 行），关闭时追加保存到应用数据目录下的固定文件，如 `TCPServerLogfile.txt`、`TCPClientLogfile.txt`、`UDPServerLog.txt`、`UDPLinetLogfile.txt`。

## 6. 项目特点

- **多页签一体化**：TCP/UDP 的客户端与服务端、数据转换与校验共用一个主窗口，切换页签即可完成收发两侧的联调。
- **异步事件驱动**：连接、收发与定时自动测试全部依赖 Qt 信号槽，界面保持响应。
- **数据校验实现独立**：`DataConverter` 不依赖界面，CRC 使用 256 项查找表，哈希使用 `QCryptographicHash`，可单独复用或扩展。
- **大数据不卡界面**：转换与校验按输入长度自动切换同步 / 异步，并用 `QFutureWatcher` 安全回到界面线程更新结果。
- **统一的输入校验与错误处理**：`InputValidator` 集中维护正则与规则；`ErrorHandler` 单例保证多线程写日志安全，并按级别统一弹窗。
- **使用细节**：各页用 `QSettings` 记忆最近一次 IP / 端口；IP 下拉框可编辑也可从历史选择；日志自动裁剪并落盘；界面采用统一的浅色 QSS 风格与图标。
- **双构建体系**：qmake（Qt Creator）与 CMake（VS Code / Visual Studio）并存，CMake 预设固定为 Qt 6.5.3 + MinGW 11.2 + Ninja，并生成 `compile_commands.json` 供 IntelliSense 使用。

## 7. 构建与运行

### 7.1 环境要求

| 组件 | 版本 / 路径（本机开发环境） |
| --- | --- |
| Qt | 6.5.3（`D:/Qt/6.5.3/mingw_64`） |
| 编译器 | MinGW 11.2 64 位（`D:/Qt/Tools/mingw1120_64/bin`） |
| CMake | 3.30.5（`D:/Qt/Tools/CMake_64/bin/cmake.exe`） |
| 生成器 | Ninja（`D:/Qt/Tools/Ninja/ninja.exe`） |
| 模块 | Qt Widgets、Qt Network、Qt Concurrent |

> 不能使用 MSVC 工具链编译本工程：本机 Qt 是 MinGW 版本，MSVC 既无法通过 Qt 头文件的 C++17 检查，也无法链接 MinGW 版 Qt 库；`CMakeLists.txt` 顶部已对 MSVC 直接报错拦截。

### 7.2 命令行构建（CMake 预设）

```bash
# 配置（Debug，生成 build-cmake/ 与 compile_commands.json）
D:/Qt/Tools/CMake_64/bin/cmake.exe --preset qt6.5.3-mingw

# 编译
D:/Qt/Tools/CMake_64/bin/cmake.exe --build --preset qt6.5.3-mingw

# 运行（需要 Qt DLL 在 PATH 中）
PATH="D:/Qt/6.5.3/mingw_64/bin:$PATH" ./build-cmake/NDATools.exe
```

另有 Release 预设 `qt6.5.3-mingw-release`，产物目录为 `build-cmake-release/`。

### 7.3 其他打开方式

- **VS Code**：安装 `.vscode/extensions.json` 推荐扩展后打开目录，`Ctrl+Shift+B` 依次完成配置、同步 IntelliSense 与编译；`F5` 使用 gdb 调试。若首次打开出现大量红色波浪线，先执行一次构建以生成 `compile_commands.json`。
- **Qt Creator**：直接打开 `NDATools.pro`，选择 `Desktop Qt 6.5.3 MinGW 64-bit` 套件；qmake 产物位于 `build/`。
- **Visual Studio 2022**：使用“打开本地文件夹”打开项目，读取 `CMakePresets.json` 并选择 `qt6.5.3-mingw` 预设（Ninja + MinGW，无需安装 Qt VS Tools）。

### 7.4 构建注意事项

- `NDATools.pro` 与 `CMakeLists.txt` 描述同一份源码，新增或删除源文件时必须两边同步，否则会出现 moc 未生成或链接时 `undefined reference`。
- CMake 构建不会生成 exe 文件图标（MinGW 的 windres 处理含空格的 `-I` 路径会失败，工程改为手工调用 windres 编译资源）；窗口与任务栏图标来自 `imges.qrc`，不受影响。需要 exe 图标时请使用 Qt Creator（qmake）构建。
- CMake 会额外编译 `applogo.rc`，为 exe 写入图标与 DPI 感知清单。

## 8. 已知边界与后续方向

- **仅处理 UTF-8 文本**：发送内容统一按 UTF-8 编码，接收也按 UTF-8 解码展示，尚未提供 HEX 发送 / 接收视图；二进制协议调试需配合数据转换子页人工换算。
- **TCP 接收限流**：`Network::ReadSeverMsg` 单次可读数据超过 1MB 时会丢弃并输出告警，超大报文需分片或调整该阈值。
- **UDP 服务端回复对象**：测试消息只发给最近一次发来数据的客户端，自动回复也只面向该数据报的来源地址与端口。
- **不含串口实现**：当前仅支持 TCP 与 UDP，如用于串口 / 工业总线调试需另行扩展对应驱动与页面。
- **构建差异**：CMake 产物无 exe 资源图标；两套构建的源文件列表需人工保持同步。
