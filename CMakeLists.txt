cmake_minimum_required(VERSION 3.16)

# 使用MinGW g++编译器
set(CMAKE_C_COMPILER "gcc")
set(CMAKE_CXX_COMPILER "g++")

project(ADT VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 设置UTF-8编码支持（仅针对g++）
add_compile_options(-finput-charset=UTF-8 -fexec-charset=UTF-8)

# 自动处理Qt的MOC、UIC和RCC
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# 设置Qt路径
set(CMAKE_PREFIX_PATH "C:/Qt/6.10.1/mingw_64" CACHE PATH "Qt installation path")

# 查找Qt包
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core Gui Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core Gui Widgets)

message(STATUS "Found Qt${QT_VERSION_MAJOR} at ${Qt${QT_VERSION_MAJOR}_DIR}")

# 源文件
set(PROJECT_SOURCES
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    BinomialHeap.cpp
    BinomialHeap.h
    HeapVisualizer.cpp
    HeapVisualizer.h
)

# 创建可执行文件
if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(ADT
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
    )
else()
    add_executable(ADT
        ${PROJECT_SOURCES}
    )
endif()

# 链接Qt库
target_link_libraries(ADT PRIVATE 
    Qt${QT_VERSION_MAJOR}::Core
    Qt${QT_VERSION_MAJOR}::Gui
    Qt${QT_VERSION_MAJOR}::Widgets
)

# Windows平台特定设置  
if(WIN32)
    set_target_properties(ADT PROPERTIES
        WIN32_EXECUTABLE FALSE
    )
endif()

# Qt6特定的finalize
if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(ADT)
endif()
