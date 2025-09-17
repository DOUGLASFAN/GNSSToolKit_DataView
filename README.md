# GNSSToolKit_DataView

GNSSToolKit_DataView 是一款基于 Qt 开发的 GNSS (全球导航卫星系统) 数据可视化工具，主要用于解析、处理和展示 NMEA 格式的 GPS 数据。

## 功能特点

- **NMEA 数据解析**：支持解析多种 NMEA 消息类型，包括 GPGGA、GPRMC、GPGSA 和 GPGSV
- **数据可视化**：通过表格视图直观展示 GPS 定位信息
- **数据回放**：支持 NMEA 数据的回放功能，可模拟实时接收数据的过程
- **中文界面**：支持中文显示，包括定位质量等信息的中文描述

## 技术架构

项目采用面向对象设计，主要包含以下模块：

1. **实体类模块**：位于 `entity/` 目录，包含各种 NMEA 消息类型的实体类
   - `NMEA`：主数据类，包含各种类型的 NMEA 消息
   - `GPGGA`：解析全球定位系统固定数据
   - `GPRMC`：解析推荐最小定位信息
   - `GPGSA`：解析卫星精度因子数据
   - `GPGSV`：解析卫星可见性信息

2. **主界面模块**：包含 `MainWindow` 类，负责用户界面展示和交互

3. **数据处理模块**：包含 `nmeaprocessor` 类，用于处理 NMEA 数据

## 环境要求

- Qt 6.8.2 或更高版本
- MSVC 2022 64位编译器
- Windows 操作系统

## 构建与运行

### 使用 Qt Creator 构建

1. 打开 Qt Creator
2. 选择 "文件" -> "打开文件或项目"
3. 选择项目根目录下的 `GNSSToolKit_DataView.pro` 文件
4. 选择构建套件（推荐使用 Desktop Qt 6.8.2 MSVC2022 64bit）
5. 点击 "构建" -> "构建项目 GNSSToolKit_DataView"
6. 构建完成后，点击 "运行" 按钮启动程序

### 命令行构建

```bash
# 在项目根目录下执行
qmake GNSSToolKit_DataView.pro
make
```

## 使用说明

### 打开 NMEA 数据文件

程序启动后，通过菜单栏中的 "数据回放" 功能可以加载 NMEA 数据文件进行解析和展示。

### 数据展示

程序会在表格视图中展示以下关键 GPS 信息：

- 纬度（latitude）
- 经度（longitude）
- 定位质量（quality）
- 定位模式（fixMode）
- 海拔高度（alitude）
- UTC 时间（UTCTime）
- UTC 日期（UTC.Date）

### 数据回放

点击菜单栏中的 "数据回放" 按钮，程序会按照预设的时间间隔逐行显示 NMEA 数据，模拟实时接收 GPS 数据的效果。

## 代码结构

```
├── entity/                  # 实体类目录，包含各种NMEA消息类型
│   ├── gpgga.cpp/h          # GPGGA消息解析类
│   ├── gprmc.cpp/h          # GPRMC消息解析类
│   ├── gpgsa.cpp/h          # GPGSA消息解析类
│   ├── gpgsv.cpp/h          # GPGSV消息解析类
│   └── nmea.cpp/h           # 主NMEA数据类
├── main.cpp                 # 程序入口文件
├── mainwindow.cpp/h         # 主窗口类
├── mainwindow.ui            # 主窗口UI设计文件
├── nmea.cpp/h               # NMEA相关功能
├── nmeaprocessor.cpp/h      # NMEA数据处理器
├── GNSSToolKit_DataView.pro # Qt项目文件
└── README.md                # 项目说明文档
```

## 核心功能解析

### NMEA 数据解析

项目使用专门的实体类来解析不同类型的 NMEA 消息，每种消息类型都有对应的 `fromString` 静态方法用于从字符串解析数据。

### 数据可视化展示

`MainWindow` 类中的 `updateNameTableView` 方法负责将解析后的 NMEA 数据更新到表格视图中，包括将定位质量等数值转换为中文描述。

### 数据回放机制

程序使用 Qt 的 `QTimer` 类实现定时数据更新，通过 `timeroutCallback` 方法控制数据的逐行显示，实现数据回放效果。

## 扩展开发

如需扩展功能，可考虑以下方向：

1. 增加地图显示功能，直观展示位置信息
2. 实现数据统计和分析功能
3. 支持更多类型的 NMEA 消息解析
4. 增加数据导出功能

## 注意事项

- 程序目前仅支持处理标准格式的 NMEA 数据
- 部分功能可能仍在开发中，如有问题请检查数据格式是否正确
- NMEA 数据文件示例可参考项目根目录下的 `NMEA数据.TXT` 文件

## 许可证

[MIT License](LICENSE)

# GNSSToolKit_DataView

GNSSToolKit_DataView is a GNSS (Global Navigation Satellite System) data visualization tool developed based on Qt. It is mainly used for parsing, processing, and displaying GPS data in NMEA format.

## Features

- **NMEA Data Parsing**: Supports parsing of multiple NMEA message types, including GPGGA, GPRMC, GPGSA, and GPGSV
- **Data Visualization**: Intuitively displays GPS positioning information through a table view
- **Data Replay**: Supports replay functionality of NMEA data to simulate real-time data reception
- **Chinese Interface**: Supports Chinese display, including Chinese descriptions of positioning quality and other information

## Technical Architecture

The project adopts object-oriented design and mainly includes the following modules:

1. **Entity Class Module**: Located in the `entity/` directory, containing entity classes for various NMEA message types
   - `NMEA`: Main data class containing various types of NMEA messages
   - `GPGGA`: Parses Global Positioning System Fix Data
   - `GPRMC`: Parses Recommended Minimum Specific GPS/Transit Data
   - `GPGSA`: Parses GPS DOP and Active Satellites data
   - `GPGSV`: Parses GPS Satellites in View data

2. **Main Interface Module**: Contains the `MainWindow` class, responsible for user interface display and interaction

3. **Data Processing Module**: Contains the `nmeaprocessor` class for processing NMEA data

## Environment Requirements

- Qt 6.8.2 or higher
- MSVC 2022 64-bit compiler
- Windows operating system

## Building and Running

### Building with Qt Creator

1. Open Qt Creator
2. Select "File" -> "Open File or Project"
3. Choose the `GNSSToolKit_DataView.pro` file in the project root directory
4. Select a build kit (recommended: Desktop Qt 6.8.2 MSVC2022 64bit)
5. Click "Build" -> "Build Project GNSSToolKit_DataView"
6. After successful build, click the "Run" button to start the program

### Command Line Build

```bash
# Execute in the project root directory
qmake GNSSToolKit_DataView.pro
make
```

## Usage Instructions

### Opening NMEA Data Files

After launching the program, you can load NMEA data files for parsing and display through the "Data Replay" function in the menu bar.

### Data Display

The program displays the following key GPS information in a table view:

- Latitude
- Longitude
- Position quality
- Fix mode
- Altitude
- UTC time
- UTC date

### Data Replay

Click the "Data Replay" button in the menu bar. The program will display NMEA data line by line at preset time intervals, simulating the effect of receiving GPS data in real-time.

## Code Structure

```
├── entity/                  # Directory for entity classes containing various NMEA message types
│   ├── gpgga.cpp/h          # GPGGA message parsing class
│   ├── gprmc.cpp/h          # GPRMC message parsing class
│   ├── gpgsa.cpp/h          # GPGSA message parsing class
│   ├── gpgsv.cpp/h          # GPGSV message parsing class
│   └── nmea.cpp/h           # Main NMEA data class
├── main.cpp                 # Program entry file
├── mainwindow.cpp/h         # Main window class
├── mainwindow.ui            # Main window UI design file
├── nmea.cpp/h               # NMEA related functions
├── nmeaprocessor.cpp/h      # NMEA data processor
├── GNSSToolKit_DataView.pro # Qt project file
└── README.md                # Project documentation
```

## Core Function Analysis

### NMEA Data Parsing

The project uses dedicated entity classes to parse different types of NMEA messages. Each message type has a corresponding `fromString` static method for parsing data from strings.

### Data Visualization Display

The `updateNameTableView` method in the `MainWindow` class is responsible for updating parsed NMEA data to the table view, including converting values such as positioning quality to Chinese descriptions.

### Data Replay Mechanism

The program uses Qt's `QTimer` class to implement timed data updates, controlling the line-by-line display of data through the `timeroutCallback` method to achieve the data replay effect.

## Extended Development

For feature expansion, consider the following directions:

1. Add map display functionality to intuitively show location information
2. Implement data statistics and analysis functions
3. Support parsing of more types of NMEA messages
4. Add data export functionality

## Notes

- The program currently only supports processing NMEA data in standard format
- Some features may still be under development; if you encounter issues, please check if the data format is correct
- For NMEA data file examples, refer to the `NMEA数据.TXT` file in the project root directory

## License

[MIT License](LICENSE)
