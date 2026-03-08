#!/bin/bash

# A*路径规划项目运行脚本

set -e

# 项目目录
PROJECT_DIR=$(dirname "$0")
BUILD_DIR="$PROJECT_DIR/build"
EXECUTABLE="$BUILD_DIR/astar_path_planning"

# 检查是否已构建
if [ ! -f "$EXECUTABLE" ]; then
    echo "错误: 可执行文件不存在，请先运行构建脚本"
    echo "运行: ./build.sh"
    exit 1
fi

# 运行程序
echo "=== 运行A*路径规划程序 ==="
echo ""

# 如果有参数，使用参数作为数据文件
if [ $# -ge 1 ]; then
    DATA_FILE="$1"
else
    # 检查是否有示例数据
    if [ -f "data/sample_network.csv" ]; then
        DATA_FILE="data/sample_network.csv"
    else
        echo "未指定数据文件，且示例数据不存在"
        echo "请指定数据文件: ./run.sh [数据文件]"
        exit 1
    fi
fi

# 运行程序
"$EXECUTABLE" "$DATA_FILE"