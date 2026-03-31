##############################################################
# Exam_Time — 考试时间语音播报管理系统
# Qt 项目文件（qmake）
# 目标平台：Windows x64，完全离线运行
# 依赖：Qt5/6, SQLite3（内嵌）
##############################################################

QT += core gui widgets multimedia texttospeech

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17
TARGET   = Exam_Time
TEMPLATE = app

# 源文件
SOURCES += \
    src/main.cpp \
    src/core/DataModels.cpp \
    src/core/DatabaseManager.cpp \
    src/core/ExamScheduler.cpp \
    src/core/AudioManager.cpp \
    src/ui/MainWindow.cpp \
    src/ui/MonitorWidget.cpp \
    src/ui/SessionManagerWidget.cpp \
    src/ui/TemplateManagerWidget.cpp \
    src/ui/SettingsWidget.cpp \
    src/ui/SessionEditDialog.cpp \
    src/ui/CheckpointEditDialog.cpp \
    src/ui/TemplateEditDialog.cpp \
    third_party/sqlite3/sqlite3.c

# 头文件
HEADERS += \
    include/DataModels.h \
    include/DatabaseManager.h \
    include/ExamScheduler.h \
    include/AudioManager.h \
    src/ui/MainWindow.h \
    src/ui/MonitorWidget.h \
    src/ui/SessionManagerWidget.h \
    src/ui/TemplateManagerWidget.h \
    src/ui/SettingsWidget.h \
    src/ui/SessionEditDialog.h \
    src/ui/CheckpointEditDialog.h \
    src/ui/TemplateEditDialog.h

INCLUDEPATH += include
INCLUDEPATH += src/ui
INCLUDEPATH += third_party/sqlite3

# SQLite3 内嵌
SOURCES += third_party/sqlite3/sqlite3.c
INCLUDEPATH += third_party/sqlite3

# 编译选项
DEFINES += _CRT_SECURE_NO_WARNINGS
DEFINES += NOMINMAX
DEFINES += UNICODE _UNICODE

win32-msvc* {
    QMAKE_CXXFLAGS += /utf-8 /W3
}
win32-g++ {
    QMAKE_CXXFLAGS += -finput-charset=utf-8 -fexec-charset=utf-8
}

# Release 优化
CONFIG(release, debug|release) {
    DEFINES += QT_NO_DEBUG_OUTPUT
}
