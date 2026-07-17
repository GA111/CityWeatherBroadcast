# CityWeatherBroadcast 城市天气预报

基于 Qt6 Widgets 的城市天气预报应用，通过 HTTP 请求获取实时天气数据，支持城市搜索、当前天气展示、空气质量指标及六日预报折线图。

## 技术栈

| 项目 | 说明 |
|------|------|
| 语言标准 | C++17 |
| GUI 框架 | Qt6 Widgets（向下兼容 Qt5） |
| 构建系统 | CMake 3.16+ |
| 网络模块 | Qt Network（QNetworkAccessManager / QNetworkReply） |
| 图表模块 | Qt Charts（QLineSeries / QChartView） |
| 开发环境 | Qt Creator / VS Code + CMake |

## 功能特性

### 城市搜索

- **QMap 城市编码表** — 内置全国 300+ 城市/区县与天气 API 编码的映射关系，输入城市名即可查询
- **搜索交互** — QLineEdit 输入城市名，点击搜索按钮通过信号 `cityCodeReady` 传递城市编码到主窗口重新请求
- **当前日期** — 启动时自动显示当前日期 + 中文星期（QLocale）

### 当前天气展示（condition 模块）

- **实时温度** — 当前温度 + 城市名
- **天气图标** — 30+ 天气类型图标（晴/多云/小雨/暴雪/霾等），通过 `picMap` 自动匹配
- **天气提示** — API 返回的 notice 字段（如"天朗气清"、"注意防寒"）

### 空气质量指标（air_quality 模块）

- **2×2 网格布局** — 风力风向 / PM2.5 / 湿度 / 空气质量 四项指标
- **图文混排** — 每项左侧图标 + 右侧数值，使用 QGridLayout + QHBoxLayout 嵌套
- **实时更新** — 每次切换城市时同步刷新空气质量数据

### 六日天气预报（broadcast 模块）

- **日期行** — 今天至未来五天的日期 + 星期，自动计算（QDate::addDays）
- **天气行** — 天气图标 + 天气类型文字，使用 HTML + Base64 图片嵌入 QLabel
- **风力行** — 风向 + 风力等级
- **温度折线图** — QLineSeries 绘制最高温（黄色）和最低温（蓝色）两条曲线，Y 轴范围根据实际温度动态调整
- **温度标签** — 每个数据点上方/下方标注具体温度值（QGraphicsTextItem）

### 窗口交互

- **无边框窗口** — `Qt::FramelessWindowHint`，自定义拖拽移动（mousePressEvent + mouseMoveEvent）
- **右键退出菜单** — QMenu + QAction，右键弹出"退出"选项
- **背景图片** — QSS `border-image` 设置主窗口背景，子容器透明叠加
- **固定窗口尺寸** — `setFixedSize` 防止缩放破坏布局

## 项目结构

```
CityWeatherBroadcast/
├── CMakeLists.txt           # CMake 构建配置（Widgets + Network + Charts）
├── main.cpp                 # 程序入口
├── main.qrc                 # Qt 资源文件（图标/背景/天气类型图片）
├── weatherdata.h            # 数据模型（Today / Day 类）
├── mainwindow.h/cpp/ui      # 主窗口：HTTP请求、JSON解析、信号分发
├── search.h/cpp/ui          # 搜索模块：城市名→编码查询
├── condition.h/cpp/ui       # 当前天气模块：温度/城市/图标/提示
├── air_quality.h/cpp/ui     # 空气质量模块：风力/PM2.5/湿度/空气质量
├── broadcast.h/cpp/ui       # 六日预报模块：日期/天气/风力/折线图
└── res/
    ├── background.png       # 主窗口背景
    ├── close.png            # 退出菜单图标
    ├── search.png           # 搜索按钮图标
    ├── wind.png             # 风力图标
    ├── pm25.png             # PM2.5图标
    ├── humidity.png         # 湿度图标
    ├── aqi.png              # 空气质量图标
    ├── sunrise.png          # 日出图标
    └── type/                # 30+ 天气类型图标（BaoXue/DuoYun/Qing/...）
```

## 构建与运行

### 环境要求

- Qt 6.x（需包含 **Widgets**、**Network**、**Charts** 模块）
- CMake 3.16+
- C++17 兼容编译器（MSVC / MinGW / GCC）

### 构建步骤

```bash
# 1. 克隆项目
git clone <repository-url>
cd CityWeatherBroadcast

# 2. CMake 配置
cmake -B build -S .

# 3. 编译
cmake --build build

# 4. 运行（Windows）
./build/weather.exe
```

> 也可直接用 Qt Creator 打开 `CMakeLists.txt` 进行构建。

## 架构设计

### 数据流：信号槽驱动

主窗口（MainWindow）作为数据中枢，负责 HTTP 请求和 JSON 解析，通过信号将数据分发到各子模块：

```
┌─────────────┐   getWeatherInfo(code)
│   search    │ ──────────────────────→ MainWindow
│  (城市编码)  │      cityCodeReady     ↓ HTTP GET
└─────────────┘                     QNetworkAccessManager
                                         ↓ onReplied
                                    parseJson() → updateUI()
                                         ↓ emit signals
                              ┌──────────┼──────────┐
                              ↓          ↓          ↓
                        ┌──────────┐ ┌──────────┐ ┌──────────┐
                        │condition │ │air_quality│ │ broadcast│
                        │(当前天气) │ │(空气质量) │ │(六日预报)│
                        └──────────┘ └──────────┘ └──────────┘
```

### 数据模型

```cpp
// Today — 当天天气数据
class Today {
    QString city;      // 城市名
    QString wendu;     // 当前温度
    QString shidu;     // 湿度
    int pm25;          // PM2.5值
    QString quality;   // 空气质量等级
    QString type;      // 天气类型（晴/多云/小雨...）
    QString notice;    // 天气提示语
    QString fl, fx;    // 风力、风向
    QString high, low; // 最高温、最低温
    QString pic;       // 天气图标路径
};

// Day — 预报日天气数据
class Day {
    QString type;      // 天气类型
    QString fl, fx;    // 风力、风向
    QString high, low; // 最高温、最低温
    QString pic;       // 天气图标路径
};
```

### 天气图标匹配

30+ 天气类型通过 `QMap<QString, QString>` 映射到对应图标资源：

```cpp
picMap = {
    {"晴",   ":/res/type/Qing.png"},
    {"多云", ":/res/type/DuoYun.png"},
    {"小雨", ":/res/type/XiaoYu.png"},
    {"暴雪", ":/res/type/BaoXue.png"},
    // ... 30+ 种天气类型
};
```

未匹配的类型使用 `undefined.png` 兜底图标。

## API 数据源

使用 [天气 API](http://t.weather.itboy.net) 获取天气数据：

```
GET http://t.weather.itboy.net/api/weather/city/{cityCode}
```

- `cityCode` 为 9 位城市编码（如北京 `101010100`、上海 `101020100`）
- 返回 JSON 格式，包含城市信息、当前温度、湿度、PM2.5、空气质量及 6 天预报数据
- 默认首页加载北京天气

## Qt Charts 折线图

broadcast 模块使用 Qt Charts 绘制六日温度趋势：

| 元素 | 说明 |
|------|------|
| **高温曲线** | QLineSeries，黄色（`rgb(255,210,0)`），线宽 3px |
| **低温曲线** | QLineSeries，蓝色（`rgb(0,210,255)`），线宽 3px |
| **Y 轴范围** | 动态计算：`[minTemp - 2, maxTemp + 2]`，避免曲线贴边 |
| **温度标签** | QGraphicsTextItem，标注在每个数据点上方/下方 |
| **背景透明** | QChart + QChartView 均设为透明背景，融入天气预报区域 |
| **抗锯齿** | `QPainter::Antialiasing` 渲染提示 |

## 后续规划

- [ ] 天气数据本地缓存（QSettings / SQLite，减少重复请求）
- [ ] 自动定位（通过 IP 或 GPS 获取当前城市）
- [ ] 日出日落时间显示
- [ ] 天气预警推送
- [ ] 多城市收藏与切换
- [ ] 日志导出为文件
