#!/bin/bash

# A*路径规划项目构建脚本

set -e

echo "=== A*路径规划项目构建 ==="

# 创建构建目录
BUILD_DIR="build"
if [ ! -d "$BUILD_DIR" ]; then
    echo "创建构建目录: $BUILD_DIR"
    mkdir -p "$BUILD_DIR"
fi

cd "$BUILD_DIR"

# 检查是否安装了CMake
if ! command -v cmake &> /dev/null; then
    echo "错误: CMake未安装"
    echo "请安装CMake: sudo apt-get install cmake"
    exit 1
fi

# 检查依赖
echo "检查依赖库..."

# 检查编译器
if ! command -v g++ &> /dev/null; then
    echo "错误: C++编译器未安装"
    echo "请安装: sudo apt-get install g++"
    exit 1
fi

# 检查GDAL（可选）
if ! dpkg -l | grep -q "libgdal"; then
    echo "注意: GDAL库未安装，将使用简化的CSV读取器"
    echo "要读取SHP文件，请安装: sudo apt-get install libgdal-dev"
fi

# 运行CMake
echo "运行CMake..."
if command -v gdal-config &> /dev/null; then
    echo "检测到GDAL，启用SHP支持"
    cmake .. -DCMAKE_BUILD_TYPE=Release -DENABLE_GDAL=ON
else
    echo "未检测到GDAL，使用CSV读取器"
    cmake .. -DCMAKE_BUILD_TYPE=Release -DENABLE_GDAL=OFF
fi

# 编译
echo "编译项目..."
make -j$(nproc)

# 创建数据目录
if [ ! -d "../data" ]; then
    mkdir -p "../data"
fi

echo ""
echo "=== 构建完成 ==="
echo "可执行文件: $BUILD_DIR/astar_path_planning"
echo ""
echo "使用方法:"
echo "  ./astar_path_planning [数据文件]"
echo ""
echo "示例:"
echo "  ./astar_path_planning ../data/sample_network.csv"
echo ""
echo "数据文件格式:"
echo "  支持CSV格式，包含NODE和EDGE记录"
echo "  示例:"
echo "    NODE,1,0.0,0.0"
echo "    NODE,2,100.0,0.0"
echo "    EDGE,1,1,2,100.0"