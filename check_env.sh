#!/bin/bash

echo "=== 检查A*路径规划项目环境 ==="
echo ""

# 检查操作系统
echo "1. 操作系统:"
if [ -f /etc/os-release ]; then
    . /etc/os-release
    echo "   $PRETTY_NAME"
else
    echo "   未知"
fi

# 检查CMake
echo -n "2. CMake: "
if command -v cmake &> /dev/null; then
    cmake --version | head -1
else
    echo "未安装"
    echo "  安装命令: sudo apt-get install cmake"
fi

# 检查C++编译器
echo -n "3. C++编译器: "
if command -v g++ &> /dev/null; then
    g++ --version | head -1
else
    echo "未安装"
    echo "  安装命令: sudo apt-get install g++"
fi

# 检查GDAL
echo -n "4. GDAL: "
if command -v gdal-config &> /dev/null; then
    gdal-config --version
    echo "  位置: $(which gdal-config)"
elif command -v ogrinfo &> /dev/null; then
    ogrinfo --version | head -1
else
    echo "未安装（可选）"
    echo "  安装命令: sudo apt-get install libgdal-dev gdal-bin"
fi

# 检查项目构建状态
echo "5. 项目构建状态:"
if [ -f "build/astar_path_planning" ]; then
    echo "  已构建"
    echo "  可执行文件: build/astar_path_planning"
    
    # 检查文件大小
    size=$(du -h build/astar_path_planning | cut -f1)
    echo "  文件大小: $size"
else
    echo "  未构建"
    echo "  运行 ./build.sh 构建项目"
fi

# 检查数据文件
echo "6. 数据文件:"
if [ -f "data/sample_network.csv" ]; then
    echo "  示例数据: 存在"
    lines=$(wc -l < data/sample_network.csv)
    echo "  行数: $lines"
else
    echo "  示例数据: 不存在"
    echo "  运行程序会自动生成"
fi

echo ""
echo "=== 环境检查完成 ==="
echo ""
echo "下一步:"
echo "1. 如果缺少依赖，请先安装"
echo "2. 运行 ./build.sh 构建项目"
echo "3. 运行 ./run.sh 测试程序"
echo "4. 运行 ./test.sh 运行完整测试"