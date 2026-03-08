# 安装指南

## 快速安装

### 1. 克隆或下载项目

```bash
cd /home/zyg/code
git clone <repository-url> astar_path_planning
cd astar_path_planning
```

### 2. 构建项目

```bash
# 给脚本添加执行权限
chmod +x build.sh run.sh test.sh

# 构建项目
./build.sh
```

### 3. 运行测试

```bash
# 运行完整测试
./test.sh
```

### 4. 运行程序

```bash
# 运行程序（使用示例数据）
./run.sh

# 或指定数据文件
./run.sh data/sample_network.csv
```

## 系统要求

### 最低要求
- Linux/Unix 系统
- GCC 7.0+ 或 Clang 5.0+
- CMake 3.10+
- 1GB 可用内存

### 推荐配置
- 多核 CPU
- 4GB+ 内存
- SSD 存储

## 依赖安装

### Ubuntu/Debian

```bash
# 安装编译工具
sudo apt-get update
sudo apt-get install -y build-essential cmake

# 安装可选依赖（用于SHP支持）
sudo apt-get install -y libgdal-dev
```

### CentOS/RHEL

```bash
# 安装编译工具
sudo yum groupinstall -y "Development Tools"
sudo yum install -y cmake3

# 安装可选依赖
sudo yum install -y gdal-devel
```

### macOS

```bash
# 使用Homebrew安装
brew install cmake

# 安装可选依赖
brew install gdal
```

## 高级配置

### 启用GDAL支持

如果要读取SHP格式文件，需要启用GDAL支持：

```bash
# 重新构建启用GDAL
cd build
cmake .. -DENABLE_GDAL=ON
make clean
make
```

### 自定义构建选项

```bash
cd build
cmake .. -DCMAKE_BUILD_TYPE=Debug    # 调试模式
cmake .. -DCMAKE_BUILD_TYPE=Release  # 发布模式（默认）
cmake .. -DCMAKE_CXX_FLAGS="-O3"     # 优化级别
```

## 数据准备

### 1. CSV格式（推荐）

创建CSV文件，格式如下：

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
NODE,3,100.0,100.0
EDGE,1,1,2,100.0
EDGE,2,2,3,141.4
```

### 2. SHP格式（需要GDAL）

支持标准的ESRI Shapefile格式，包含道路网络数据。

## 故障排除

### 常见问题

#### 1. 构建失败：CMake找不到编译器

```bash
# 安装GCC编译器
sudo apt-get install g++
```

#### 2. 构建失败：缺少依赖

```bash
# 查看详细错误信息
cd build
cmake .. 2>&1 | grep -i error
```

#### 3. 运行时错误：无法打开数据文件

```bash
# 检查文件路径和权限
ls -la data/
chmod +r data/sample_network.csv
```

#### 4. 内存不足

```bash
# 减少数据规模或增加系统内存
# 修改数据文件，减少节点和边数量
```

### 调试模式

```bash
# 使用调试模式构建
cd build
cmake .. -DCMAKE_BUILD_TYPE=Debug
make clean
make

# 使用GDB调试
gdb ./astar_path_planning
```

## 性能优化

### 编译优化

```bash
# 启用高级优化
cd build
cmake .. -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_FLAGS="-O3 -march=native"
make clean
make
```

### 内存优化

对于大型路网：
1. 使用稀疏图表示
2. 启用内存映射文件
3. 使用空间索引加速查询

## 扩展开发

### 添加新功能

1. 在 `include/astar/` 中添加头文件
2. 在 `src/` 中添加实现文件
3. 更新 `CMakeLists.txt`
4. 重新构建

### 代码规范

- 遵循现有的命名约定
- 添加适当的注释
- 编写单元测试
- 更新文档

## 卸载

```bash
# 删除构建文件
cd /home/zyg/code/astar_path_planning
rm -rf build

# 删除可执行文件
rm -f astar_path_planning

# 保留数据文件和源代码
```

## 获取帮助

如有问题：
1. 查看 `README.md` 文档
2. 检查错误日志
3. 提交Issue到项目仓库
4. 联系维护者

---

**注意**：本软件为开源项目，使用前请阅读LICENSE文件。