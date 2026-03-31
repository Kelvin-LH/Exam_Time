cmake_minimum_required(VERSION 3.16)
project(Exam_Time VERSION 1.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# ==================== Qt 配置 ====================
# 使用 Conda 环境中的 Qt5（与 ExamCheckIn 项目保持一致）
# 若使用 Qt6，请切换下方注释
find_package(Qt5 REQUIRED COMPONENTS
    Core
    Gui
    Widgets
    Multimedia
    TextToSpeech
)
# find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Multimedia TextToSpeech)

# ==================== 源文件 ====================
set(SOURCES
    src/main.cpp
    src/core/DataModels.cpp
    src/core/DatabaseManager.cpp
    src/core/ExamScheduler.cpp
    src/core/AudioManager.cpp
    src/ui/MainWindow.cpp
    src/ui/MonitorWidget.cpp
    src/ui/SessionManagerWidget.cpp
    src/ui/TemplateManagerWidget.cpp
    src/ui/SettingsWidget.cpp
    src/ui/SessionEditDialog.cpp
    src/ui/CheckpointEditDialog.cpp
    src/ui/TemplateEditDialog.cpp
    third_party/sqlite3/sqlite3.c
)

set(HEADERS
    include/DataModels.h
    include/DatabaseManager.h
    include/ExamScheduler.h
    include/AudioManager.h
    src/ui/MainWindow.h
    src/ui/MonitorWidget.h
    src/ui/SessionManagerWidget.h
    src/ui/TemplateManagerWidget.h
    src/ui/SettingsWidget.h
    src/ui/SessionEditDialog.h
    src/ui/CheckpointEditDialog.h
    src/ui/TemplateEditDialog.h
)

# ==================== 可执行文件 ====================
add_executable(Exam_Time WIN32 ${SOURCES} ${HEADERS})

# 输出到 dist 目录
set(DIST_DIR "${CMAKE_CURRENT_SOURCE_DIR}/dist")
set_target_properties(Exam_Time PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${DIST_DIR}"
)
foreach(cfg DEBUG RELEASE RELWITHDEBINFO MINSIZEREL)
    set_target_properties(Exam_Time PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY_${cfg} "${DIST_DIR}"
    )
endforeach()

# ==================== 包含目录 ====================
target_include_directories(Exam_Time PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/src/ui
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/sqlite3
)

# ==================== 链接库 ====================
target_link_libraries(Exam_Time PRIVATE
    Qt5::Core
    Qt5::Gui
    Qt5::Widgets
    Qt5::Multimedia
    Qt5::TextToSpeech
)

# Windows 特定配置
if(WIN32)
    target_link_libraries(Exam_Time PRIVATE
        ws2_32
        user32
        gdi32
        advapi32
    )
    target_compile_definitions(Exam_Time PRIVATE
        _CRT_SECURE_NO_WARNINGS
        NOMINMAX
        WIN32_LEAN_AND_MEAN
        UNICODE
        _UNICODE
    )
    # 编译器特定选项
    if(MSVC)
        target_compile_options(Exam_Time PRIVATE /utf-8 /W3)
    else()
        # MinGW / GCC
        target_compile_options(Exam_Time PRIVATE
            -finput-charset=utf-8
            -fexec-charset=utf-8
            -Wall
        )
    endif()
endif()
