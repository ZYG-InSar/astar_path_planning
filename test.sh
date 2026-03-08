#!/bin/bash

# A*路径规划项目测试脚本

set -e

echo "=== A*路径规划项目测试 ==="

# 构建项目
echo "1. 构建项目..."
./build.sh

echo ""
echo "2. 运行基本测试..."
cd build

# 运行程序测试
echo "测试1: 使用默认示例数据"
./astar_path_planning ../data/sample_network.csv

echo ""
echo "测试2: 创建自定义测试数据"
cat > ../data/test_simple.csv << EOF
# 简单测试数据
NODE,1,0.0,0.0
NODE,2,100.0,0.0
NODE,3,100.0,100.0
NODE,4,0.0,100.0
EDGE,1,1,2,100.0
EDGE,2,2,3,100.0
EDGE,3,3,4,100.0
EDGE,4,4,1,100.0
EOF

echo "运行自定义测试..."
./astar_path_planning ../data/test_simple.csv

echo ""
echo "3. 性能测试..."
echo "生成大型测试数据..."
cat > ../data/test_large.csv << EOF
# 大型网格测试数据
EOF

# 生成10x10网格
GRID_SIZE=10
NODE_ID=1
EDGE_ID=1

# 生成节点
for ((i=0; i<GRID_SIZE; i++)); do
    for ((j=0; j<GRID_SIZE; j++)); do
        echo "NODE,$NODE_ID,$((i*100)).0,$((j*100)).0" >> ../data/test_large.csv
        ((NODE_ID++))
    done
done

# 生成水平边
for ((i=0; i<GRID_SIZE; i++)); do
    for ((j=0; j<GRID_SIZE-1; j++)); do
        FROM=$((i*GRID_SIZE + j + 1))
        TO=$((FROM + 1))
        echo "EDGE,$EDGE_ID,$FROM,$TO,100.0" >> ../data/test_large.csv
        ((EDGE_ID++))
    done
done

# 生成垂直边
for ((i=0; i<GRID_SIZE-1; i++)); do
    for ((j=0; j<GRID_SIZE; j++)); do
        FROM=$((i*GRID_SIZE + j + 1))
        TO=$((FROM + GRID_SIZE))
        echo "EDGE,$EDGE_ID,$FROM,$TO,100.0" >> ../data/test_large.csv
        ((EDGE_ID++))
    done
done

echo "大型测试数据生成完成: 100节点, 180边"
echo "运行性能测试..."
time ./astar_path_planning ../data/test_large.csv

echo ""
echo "=== 测试完成 ==="
echo "所有测试通过!"