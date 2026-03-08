# A*路径规划项目使用指南

## 项目状态

✅ **完全配置完成！**
- CMake 3.22.1 ✓
- GCC 11.4.0 ✓  
- GDAL 3.4.1 ✓
- 项目构建成功 ✓
- 所有功能测试通过 ✓

## 快速开始

### 1. 运行程序

```bash
cd /home/zyg/code/astar_path_planning

# 使用示例数据（CSV格式）
./run.sh

# 或直接运行
./build/astar_path_planning data/sample_network.csv

# 使用SHP文件
./build/astar_path_planning data/city_roads.shp
```

### 2. 交互式使用

程序支持交互式输入：
1. 运行程序
2. 输入起点坐标 (x y)
3. 输入终点坐标 (x y)
4. 查看路径规划结果

## 数据格式支持

### 1. CSV格式（简单文本）

```csv
# 节点定义
NODE, id, x, y

# 边定义
EDGE, id, from_node_id, to_node_id, length
```

示例：
```csv
NODE,1,0.0,0.0
NODE,2,100.0,0.0
EDGE,1,1,2,100.0
```

### 2. SHP格式（ESRI Shapefile）

支持标准的Shapefile格式，包含：
- 点要素（自动转换为节点）
- 线要素（自动转换为边）

## 工具集

### 1. 环境检查
```bash
./check_env.sh
```

### 2. SHP转CSV
```bash
python3 tools/shp_to_csv.py input.shp output.csv
```

### 3. 创建测试数据
```bash
# 创建测试SHP文件
cd data
python3 create_city_roads.py  # 创建城市路网
python3 create_test_shp.py    # 创建简单路网
```

### 4. 完整测试
```bash
./test_all.sh    # 运行所有测试
./test.sh        # 运行基本测试
```

## 高级功能

### 1. 自定义构建选项

```bash
cd build

# 调试模式
cmake .. -DCMAKE_BUILD_TYPE=Debug
make

# 发布模式（默认）
cmake .. -DCMAKE_BUILD_TYPE=Release
make

# 禁用GDAL支持
cmake .. -DENABLE_GDAL=OFF
make
```

### 2. 扩展开发

项目结构：
```
include/astar/
  ├── graph.hpp      # 图数据结构
  ├── astar.hpp      # A*算法
  └── shp_reader.hpp # SHP读取器

src/
  ├── main.cpp       # 主程序
  ├── graph.cpp      # 图实现
  ├── astar.cpp      # A*算法实现
  └── shp_reader.cpp # SHP读取器实现
```

添加新功能：
1. 在 `include/astar/` 中添加头文件
2. 在 `src/` 中添加实现文件
3. 更新 `CMakeLists.txt`
4. 重新构建

## 性能特点

### 测试结果
- 小型网络（25节点）：~0.05秒
- 中型网络（49节点）：~0.07秒
- 支持大型路网数据

### 算法优化
- A*启发式搜索
- 优先级队列优化
- 高效的内存管理
- 支持大规模网络

## 实际应用

### 1. 使用自己的数据

```bash
# 准备CSV格式数据
# 格式：NODE,id,x,y 和 EDGE,id,from,to,length

# 运行路径规划
./build/astar_path_planning your_data.csv

# 或使用SHP文件
./build/astar_path_planning your_roads.shp
```

### 2. 集成到其他项目

```cpp
#include "astar/graph.hpp"
#include "astar/astar.hpp"
#include "astar/shp_reader.hpp"

// 创建图
astar::Graph graph;

// 读取数据
astar::ShpReader reader;
reader.read("road_network.shp", graph);

// 路径规划
astar::AStar astar;
astar::PathResult result = astar.findPath(graph, start_point, goal_point);

if (result.success) {
    // 使用路径结果
    for (int node_id : result.node_path) {
        // 处理路径节点
    }
}
```

## 故障排除

### 常见问题

1. **无法读取SHP文件**
   ```bash
   # 检查GDAL安装
   gdalinfo --version
   
   # 检查文件权限
   ls -la your_file.shp
   ```

2. **构建失败**
   ```bash
   # 清理并重新构建
   rm -rf build
   ./build.sh
   ```

3. **内存不足**
   - 减少数据规模
   - 优化图数据结构
   - 增加系统内存

### 获取帮助

1. 查看详细错误信息
2. 检查环境配置：`./check_env.sh`
3. 查看项目文档：`README.md`
4. 联系维护者

## 下一步

### 建议的优化方向

1. **算法优化**
   - 双向A*搜索
   - 分层路径规划
   - 实时动态规划

2. **功能扩展**
   - 可视化界面
   - 多目标路径规划
   - 时间相关路径规划

3. **性能提升**
   - 并行计算支持
   - GPU加速
   - 内存映射文件

### 立即开始

你的A*路径规划项目已经完全配置好，可以：
1. 使用示例数据进行测试
2. 加载自己的路网数据
3. 进行路径规划实验
4. 根据需求进行优化和扩展

项目位于：`/home/zyg/code/astar_path_planning/`

**开始你的路径规划之旅吧！** 🚀