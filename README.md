# A*路径规划算法

基于C++的A*路径规划算法实现，支持SHP格式路网数据，使用CMake进行构建管理。

## 🚀 GitHub仓库

[![GitHub](https://img.shields.io/badge/GitHub-Repository-blue?logo=github)](https://github.com/your-username/astar-path-planning)

### 快速部署到GitHub

```bash
# 一键部署到GitHub
./deploy_to_github.sh

# 或手动部署
./push_to_github.sh
```

## 功能特性

- ✅ 完整的A*算法实现
- ✅ 图数据结构（节点、边）
- ✅ SHP文件读取（通过GDAL）
- ✅ CSV/TXT格式数据支持
- ✅ CMake构建系统
- ✅ 代码规范遵循
- ✅ 示例数据和测试

## 项目结构

```
astar_path_planning/
├── CMakeLists.txt          # CMake构建配置
├── build.sh               # 构建脚本
├── run.sh                 # 运行脚本
├── test.sh                # 测试脚本
├── README.md              # 项目说明
├── include/               # 头文件
│   └── astar/
│       ├── graph.hpp      # 图数据结构
│       ├── astar.hpp      # A*算法
│       └── shp_reader.hpp # SHP读取器
├── src/                   # 源文件
│   ├── main.cpp          # 主程序
│   ├── graph.cpp         # 图实现
│   ├── astar.cpp         # A*算法实现
│   └── shp_reader.cpp    # SHP读取器实现
├── test/                  # 测试目录
└── data/                  # 数据目录
    └── sample_network.csv # 示例数据
```

## 快速开始

### 0. 安装依赖

```bash
# 检查是否已安装CMake和编译器
cmake --version
g++ --version

# 如果没有安装，在Ubuntu上运行：
# sudo apt-get update
# sudo apt-get install -y cmake build-essential

# GDAL是可选的（用于SHP文件支持）
# sudo apt-get install -y libgdal-dev
```

### 1. 构建项目

```bash
# 给脚本添加执行权限
chmod +x build.sh run.sh test.sh

# 构建项目（自动检测GDAL）
./build.sh
```

### 2. 运行示例

```bash
# 运行程序
./run.sh

# 或指定数据文件
./run.sh data/sample_network.csv
```

### 3. 运行测试

```bash
# 运行完整测试
./test.sh
```

## 数据格式

### CSV格式（当前实现）

```
# 节点定义
NODE, id, x, y

# 边定义  
EDGE, id, from_node_id, to_node_id, length
```

示例：
```
NODE,1,0.0,0.0
NODE,2,100.0,0.0
EDGE,1,1,2,100.0
```

### SHP格式（需要GDAL）

支持标准的ESRI Shapefile格式，包含道路网络数据。

## 算法特性

### A*算法优化

1. **启发式函数**：使用欧几里得距离作为启发式
2. **优先级队列**：使用最小堆优化开放集
3. **路径重建**：支持节点路径和边路径输出
4. **最近节点查找**：自动查找输入坐标最近的节点

### 图数据结构

- 支持有向/无向图
- 邻接表存储
- 快速节点查找
- 内存高效

## 依赖库

### 必需
- CMake 3.10+
- C++17 编译器
- Boost (filesystem, system)

### 可选（用于SHP支持）
- GDAL (Geospatial Data Abstraction Library)

### 安装依赖（Ubuntu/Debian）

```bash
# 基本依赖
sudo apt-get update
sudo apt-get install -y cmake build-essential

# Boost库
sudo apt-get install -y libboost-all-dev

# GDAL库（可选）
sudo apt-get install -y libgdal-dev
```

## 使用示例

### 基本使用

```cpp
#include "astar/graph.hpp"
#include "astar/astar.hpp"
#include "astar/shp_reader.hpp"

int main() {
    // 创建图
    astar::Graph graph;
    
    // 读取数据
    astar::ShpReader reader;
    reader.read("road_network.shp", graph);
    
    // 创建A*算法
    astar::AStar astar;
    
    // 查找路径
    astar::Point start(100.0, 200.0);
    astar::Point goal(500.0, 600.0);
    astar::PathResult result = astar.findPath(graph, start, goal);
    
    if (result.success) {
        // 处理路径结果
        for (int node_id : result.node_path) {
            // 访问路径节点
        }
    }
    
    return 0;
}
```

### 自定义启发式函数

```cpp
class CustomAStar : public astar::AStar {
protected:
    double heuristic(const Point& a, const Point& b) const override {
        // 实现自定义启发式函数
        return a.distanceTo(b) * custom_weight_;
    }
    
private:
    double custom_weight_ = 1.0;
};
```

## 性能优化

### 已实现的优化

1. **数据结构优化**：使用unordered_map快速查找
2. **内存管理**：避免不必要的拷贝
3. **算法优化**：优先队列和启发式搜索

### 可进一步优化的方向

1. **空间索引**：使用R-tree或四叉树加速最近节点查找
2. **并行计算**：多线程路径搜索
3. **缓存优化**：预计算常用路径
4. **增量搜索**：D* Lite等动态环境算法

## 扩展功能

### 计划中的功能

1. **多目标路径规划**
2. **时间相关路径规划**
3. **三维路径规划**
4. **实时交通数据集成**
5. **可视化界面**

### 数据格式扩展

1. **GeoJSON支持**
2. **OSM（OpenStreetMap）数据导入**
3. **自定义属性支持**（道路等级、限速等）

## 代码规范

### 命名约定

- 类名：PascalCase
- 函数名：camelCase  
- 变量名：snake_case
- 常量名：UPPER_SNAKE_CASE

### 文件组织

- 头文件：`.hpp` 后缀
- 源文件：`.cpp` 后缀
- 每个类单独文件
- 命名空间：`astar`

### 代码质量

- 使用const正确性
- 避免裸指针
- 异常安全
- 内存泄漏检查

## 故障排除

### 常见问题

1. **构建失败**：检查CMake版本和依赖库
2. **SHP读取失败**：安装GDAL并重新构建
3. **内存不足**：优化图数据结构或使用更小的数据集
4. **路径查找失败**：检查图连通性和坐标范围

### 调试建议

1. 启用详细日志
2. 使用Valgrind检查内存
3. 编写单元测试
4. 性能分析（gprof, perf）

## 许可证

MIT License

## 贡献指南

1. Fork项目
2. 创建特性分支
3. 提交更改
4. 推送到分支
5. 创建Pull Request

## GitHub部署

项目已准备好推送到GitHub。使用以下脚本：

```bash
# 一键部署（推荐）
./deploy_to_github.sh

# 或分步部署
./setup_git_config.sh      # 配置Git用户信息
./setup_github_ssh.sh      # 设置SSH认证（可选）
./push_to_github.sh        # 推送到GitHub
```

详细指南请查看 [GITHUB_SETUP.md](GITHUB_SETUP.md)。

## 联系方式

如有问题或建议，请提交GitHub Issue或联系维护者。

## 许可证

MIT License

## 贡献指南

1. Fork项目
2. 创建特性分支
3. 提交更改
4. 推送到分支
5. 创建Pull Request

---

**注意**：本项目为教学和演示用途，生产环境使用请进行充分测试和优化。