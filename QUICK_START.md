#### Windows (PowerShell)


```powershell

# 1. 如果已激活 conda 环境，需先退出（避免使用 Anaconda 中的 Qt）
conda deactivate

# 2. 创建并进入 build 目录
cd ADT
mkdir build
cd build

# 3. 配置 CMake（指定生成器并生成 Makefile）
cmake -G "MinGW Makefiles" ..

# 4. 编译
cmake --build . 

# 5. 部署 Qt 依赖库（必须！）
C:\Qt\6.10.1\mingw_64\bin\windeployqt.exe .\ADT.exe

# 6. 运行
双击ADT.exe

```



