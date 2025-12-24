# BinomialHeap Demo

一个基于 Qt6 的二项堆（Binomial Heap）可视化演示程序，提供了完整的二项堆数据结构操作界面和图形化展示。

[![GitHub](https://img.shields.io/badge/GitHub-Repository-blue)](https://github.com/Ramond-e/BinomialHeap_demo)

## 📋 功能特性

- **完整的二项堆操作**
  - `makeHeap(x)`: 创建包含单个元素的堆
  - `insert(key)`: 插入新元素
  - `findMin()`: 查找最小键值
  - `extractMin()`: 提取并删除最小元素
  - `decreaseKey(node, newKey)`: 减小指定节点的键值
  - `deleteNode(node)`: 删除指定节点
  - `union(heap)`: 合并两个二项堆
  - `clear()`: 清空堆

- **可视化展示**
  - 实时图形化显示二项堆的树结构
  - 清晰的节点和边连接展示
  - 自动布局算法，确保结构清晰

- **友好的用户界面**
  - 直观的操作按钮
  - 实时状态栏显示堆的大小和最小值
  - 操作日志记录

## 🛠️ 技术栈

- **编程语言**: C++17
- **GUI框架**: Qt 6.x
- **构建系统**: CMake 3.16+
- **编译器**: MinGW g++

## 📦 环境要求

- Windows 10/11
- Qt 6.x (推荐 6.10.1)
- CMake 3.16 或更高版本
- MinGW-w64 (包含 g++ 编译器)
- PowerShell

## 🚀 快速开始

### 1. 克隆仓库

```bash
git clone https://github.com/Ramond-e/BinomialHeap_demo.git
cd BinomialHeap_demo
```

### 2. 构建项目

#### Windows (PowerShell)

```powershell
# 1. 如果已激活 conda 环境，需先退出（避免使用 Anaconda 中的 Qt）
conda deactivate

# 2. 创建并进入 build 目录
mkdir build
cd build

# 3. 配置 CMake（指定生成器并生成 Makefile）
cmake -G "MinGW Makefiles" ..

# 4. 编译
cmake --build .

# 5. 部署 Qt 依赖库（必须！）
C:\Qt\6.10.1\mingw_64\bin\windeployqt.exe .\ADT.exe

# 6. 运行
.\ADT.exe
```

> **注意**: 如果你的 Qt 安装路径不同，请将步骤 5 中的路径修改为你的 Qt 安装路径。

### 3. 运行程序

编译完成后，在 `build` 目录下双击 `ADT.exe` 或通过命令行运行。

## 📖 使用说明

1. **创建堆**: 点击 "MakeHeap" 按钮，输入一个初始值来创建堆
2. **插入元素**: 点击 "Insert" 按钮，输入要插入的键值
3. **查找最小值**: 点击 "FindMin" 按钮查看当前堆中的最小键值
4. **提取最小值**: 点击 "ExtractMin" 按钮移除并返回最小元素
5. **减小键值**: 点击 "DecreaseKey" 按钮，输入要修改的节点值和新的键值
6. **删除节点**: 点击 "DeleteNode" 按钮，输入要删除的节点的键值
7. **合并堆**: 在辅助堆中添加元素后，点击 "Union" 按钮合并两个堆
8. **清空堆**: 点击 "Clear" 按钮清空当前堆

所有操作都会实时更新可视化窗口，展示堆的当前状态。

## 📁 项目结构

```
BinomialHeap_demo/
├── BinomialHeap.h          # 二项堆头文件
├── BinomialHeap.cpp        # 二项堆实现
├── HeapVisualizer.h        # 可视化组件头文件
├── HeapVisualizer.cpp      # 可视化组件实现
├── mainwindow.h            # 主窗口头文件
├── mainwindow.cpp          # 主窗口实现
├── mainwindow.ui           # UI 界面文件
├── main.cpp                # 程序入口
├── CMakeLists.txt          # CMake 构建配置
└── README.md               # 项目说明文档
```

## 🔍 核心实现

本项目实现了标准的二项堆数据结构，包括：

- **二项树节点**: 使用 `std::shared_ptr` 管理内存，包含键值、度数、父子兄弟指针
- **堆合并**: 实现了高效的 `union` 操作，时间复杂度 O(log n)
- **最小堆性质**: 维护二项堆的最小堆性质
- **可视化渲染**: 自动计算节点位置，绘制树形结构

## 📝 许可证

本项目仅供学习和演示使用。

## 🤝 贡献

欢迎提交 Issue 和 Pull Request！

## 📧 联系方式

如有问题或建议，请通过 GitHub Issues 联系。

---

**GitHub 仓库**: [https://github.com/Ramond-e/BinomialHeap_demo](https://github.com/Ramond-e/BinomialHeap_demo)

