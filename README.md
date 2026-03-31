# Exam_Time — 考试时间语音播报管理系统

[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)
[![Platform: Windows](https://img.shields.io/badge/Platform-Windows-blue.svg)]()
[![Qt: 5.15+](https://img.shields.io/badge/Qt-5.15%2B-green.svg)]()
[![C++: 17](https://img.shields.io/badge/C%2B%2B-17-orange.svg)]()

**Exam_Time** 是一款基于 C++17 和 Qt 5 框架开发的考试时间语音播报管理系统，专为监考人员设计，能够自动化管理考试流程并在关键时间节点触发语音提醒。

---

## 功能特性

### 核心功能
- **语音播报**：优先播放用户导入的本地音频文件（MP3/WAV/OGG），如未绑定音频则自动使用 TTS 现场合成语音
- **考试模板复用**：创建可复用的考试流程模板，不同场次只需修改开考时间即可快速创建
- **手动时间节点**：为每个模板自由配置任意数量的时间节点，支持相对时间（如开考前15分钟）和绝对时间
- **提前结束考试**：一键提前结束当前考试，系统自动触发结束播报并停止所有定时任务
- **实时监控大屏**：大字体显示当前时间、倒计时、进度条和节点触发状态

### 界面功能
- 深色主题 Qt GUI，专为大屏监控设计
- 左侧导航栏切换：监控大屏 / 考试场次 / 模板管理 / 系统设置
- 考试场次表格管理（增删改查）
- 模板与节点可视化编辑

---

## 技术栈

| 组件 | 说明 |
|------|------|
| **C++17** | 核心编程语言 |
| **Qt 5.15** | GUI 框架（Widgets + Multimedia + TextToSpeech） |
| **SQLite3** | 本地数据持久化（内嵌，无需安装） |
| **QMediaPlayer** | 音频文件播放（MP3/WAV/OGG/FLAC） |
| **QTextToSpeech** | TTS 语音合成（系统 TTS 引擎） |
| **QTimer** | 时间调度与节点触发 |

---

## 项目结构

```
Exam_Time/
├── src/
│   ├── main.cpp                    # 程序入口
│   ├── core/
│   │   ├── DataModels.cpp          # 数据模型（模板、场次、节点）
│   │   ├── DatabaseManager.cpp     # SQLite3 数据库管理
│   │   ├── ExamScheduler.cpp       # 考试时间调度器
│   │   └── AudioManager.cpp        # 语音播报管理器
│   └── ui/
│       ├── MainWindow.cpp          # 主窗口
│       ├── MonitorWidget.cpp       # 监控大屏
│       ├── SessionManagerWidget.cpp # 考试场次管理
│       ├── TemplateManagerWidget.cpp # 模板管理
│       ├── SettingsWidget.cpp      # 系统设置
│       ├── SessionEditDialog.cpp   # 场次编辑对话框
│       ├── CheckpointEditDialog.cpp # 节点编辑对话框
│       └── TemplateEditDialog.cpp  # 模板编辑对话框
├── include/
│   ├── DataModels.h
│   ├── DatabaseManager.h
│   ├── ExamScheduler.h
│   └── AudioManager.h
├── third_party/
│   └── sqlite3/                    # SQLite3 内嵌库
├── resources/
│   └── audio/                      # 存放自定义音频文件
├── CMakeLists.txt                  # CMake 构建配置
├── Exam_Time.pro                   # qmake 备用配置
└── README.md
```

---

## 构建与运行

### 前置条件
- Qt 5.15 或更高版本（包含 Multimedia 和 TextToSpeech 模块）
- CMake 3.16+
- C++17 兼容编译器（MSVC 2019+ 或 GCC 10+）

### 使用 CMake 构建（推荐）

```bash
# 设置 Qt 路径（根据实际安装位置修改）
cmake -B build -DCMAKE_PREFIX_PATH="C:/Users/用户名/.conda/envs/examcheckin/Library"
cmake --build build --config Release
```

### 使用 CLion 打开
1. 打开 CLion，选择 `File > Open`，选择项目根目录
2. 在 CMake 设置中添加 `CMAKE_PREFIX_PATH` 指向 Qt 安装目录
3. 选择 `Exam_Time` 目标，点击运行

---

## 使用说明

### 快速开始

1. **创建模板**：进入「模板管理」，点击「+ 新建」创建考试流程模板，然后添加时间节点（如开考前15分钟、开考时刻、距结束15分钟、考试结束）
2. **配置节点**：为每个节点绑定音频文件（优先）或填写 TTS 文本
3. **创建场次**：进入「考试场次」，点击「+ 新建场次」，选择模板并设置开考时间
4. **开始监控**：选中场次，点击「进入监控」，在监控大屏点击「▶ 开始监控」
5. **提前结束**：如需提前结束，点击「⏹ 提前结束考试」按钮

### 时间节点锚点类型说明

| 锚点类型 | 说明 | 示例 |
|----------|------|------|
| 开考前（相对） | 相对开考时间之前 N 分钟 | 偏移 -15 = 开考前15分钟 |
| 开考时刻 | 精确的开考时刻 | 偏移无效 |
| 开考后（相对） | 相对开考时间之后 N 分钟 | 偏移 90 = 开考后90分钟 |
| 考试结束时刻 | 精确的结束时刻 | 偏移 -15 = 结束前15分钟 |

### 推荐默认节点配置

| 节点名称 | 锚点类型 | 偏移 | 建议播报内容 |
|----------|----------|------|-------------|
| 准备开考 | 开考前（相对） | -15 | 考生请注意，距离考试开始还有15分钟，请监考老师分发试卷。 |
| 考试开始 | 开考时刻 | 0 | 考试现在开始，请考生开始答题，不得翻看试卷之外的任何材料。 |
| 距结束30分钟 | 考试结束时刻 | -30 | 距离考试结束还有30分钟，请考生注意掌握答题时间。 |
| 距结束15分钟 | 考试结束时刻 | -15 | 距离考试结束还有15分钟，请考生抓紧时间检查答案。 |
| 考试结束 | 考试结束时刻 | 0 | 考试结束，请考生立即停笔，将试卷翻扣放置，等待监考老师收卷。 |

---

## 许可证

本项目采用 [MIT 许可证](LICENSE)。
