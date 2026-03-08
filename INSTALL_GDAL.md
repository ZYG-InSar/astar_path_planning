# GDAL安装指南

## 方案一：使用系统包管理器安装（推荐）

如果你有sudo权限，这是最简单的方法：

```bash
# Ubuntu/Debian
sudo apt-get update
sudo apt-get install -y libgdal-dev gdal-bin python3-gdal

# CentOS/RHEL
sudo yum install -y gdal-devel gdal

# macOS (使用Homebrew)
brew install gdal
```

## 方案二：从源码编译安装（无需sudo）

如果你没有sudo权限，可以编译安装到用户目录：

```bash
# 1. 下载安装脚本
cd /home/zyg
wget https://raw.githubusercontent.com/zyg/scripts/main/install_gdal_user.sh

# 2. 运行安装脚本
chmod +x install_gdal_user.sh
./install_gdal_user.sh

# 3. 重新加载环境变量
source ~/.bashrc

# 4. 验证安装
gdalinfo --version
```

或者手动编译：

```bash
# 创建安装目录
mkdir -p ~/local
cd ~/local

# 下载GDAL源码
wget https://github.com/OSGeo/gdal/releases/download/v3.8.4/gdal-3.8.4.tar.gz
tar -xzf gdal-3.8.4.tar.gz
cd gdal-3.8.4

# 配置和编译
./configure --prefix=$HOME/local --without-libtool
make -j$(nproc)
make install

# 设置环境变量
echo 'export PATH="$HOME/local/bin:$PATH"' >> ~/.bashrc
echo 'export LD_LIBRARY_PATH="$HOME/local/lib:$LD_LIBRARY_PATH"' >> ~/.bashrc
source ~/.bashrc
```

## 方案三：使用Conda（Python环境）

如果你使用Anaconda/Miniconda：

```bash
# 创建新环境
conda create -n gdal_env python=3.9
conda activate gdal_env

# 安装GDAL
conda install -c conda-forge gdal

# 验证安装
python -c "from osgeo import gdal; print(gdal.__version__)"
```

## 方案四：使用Docker（最干净）

如果你有Docker：

```bash
# 拉取GDAL镜像
docker pull osgeo/gdal:ubuntu-full-3.8.4

# 运行容器
docker run -it -v $(pwd):/data osgeo/gdal:ubuntu-full-3.8.4 bash

# 在容器内使用GDAL
cd /data
gdalinfo your_file.shp
```

## 方案五：不使用GDAL（当前项目默认）

我们的A*路径规划项目已经实现了CSV读取器，不需要GDAL也能工作：

```bash
# 使用CSV格式数据
# 格式：
# NODE,id,x,y
# EDGE,id,from_node_id,to_node_id,length

# 示例：
NODE,1,0.0,0.0
NODE,2,100.0,0.0
EDGE,1,1,2,100.0
```

### 将SHP文件转换为CSV

如果你有SHP文件但没有GDAL，可以使用以下方法：

1. **使用QGIS软件**（图形界面）
   - 打开SHP文件
   - 导出为CSV格式

2. **使用在线转换工具**
   - https://mygeodata.cloud/converter/shp-to-csv
   - https://convertio.co/shp-csv/

3. **使用我们提供的Python脚本**（需要GDAL）
   ```bash
   cd /home/zyg/code/astar_path_planning
   python3 tools/shp_to_csv.py input.shp output.csv
   ```

## 验证安装

安装后验证：

```bash
# 检查GDAL是否安装
which gdalinfo
gdalinfo --version

# 检查开发文件
pkg-config --modversion gdal

# 在A*项目中启用GDAL支持
cd /home/zyg/code/astar_path_planning
cd build
cmake .. -DENABLE_GDAL=ON
make
```

## 故障排除

### 1. 找不到GDAL库

```bash
# 设置库路径
export LD_LIBRARY_PATH=/usr/local/lib:$LD_LIBRARY_PATH
# 或
export LD_LIBRARY_PATH=$HOME/local/lib:$LD_LIBRARY_PATH
```

### 2. CMake找不到GDAL

```bash
# 指定GDAL路径
cd build
cmake .. -DGDAL_INCLUDE_DIR=/usr/include/gdal -DGDAL_LIBRARY=/usr/lib/libgdal.so
```

### 3. 编译错误

确保安装了所有依赖：

```bash
# Ubuntu
sudo apt-get install -y build-essential libproj-dev libgeos-dev libjson-c-dev
```

## 快速测试

```bash
# 创建一个测试SHP文件（如果GDAL已安装）
cd /home/zyg/code/astar_path_planning/data
ogr2ogr -f "ESRI Shapefile" test.shp -nln test -nlt LINESTRING << EOF
LINESTRING(0 0,100 0,100 100,0 100,0 0)
EOF

# 转换为CSV
python3 ../tools/shp_to_csv.py test.shp test.csv

# 使用A*程序测试
cd ..
./run.sh data/test.csv
```

## 总结

对于A*路径规划项目：
- **不需要GDAL**：使用CSV格式数据即可
- **需要SHP支持**：安装GDAL并启用编译选项
- **临时解决方案**：使用在线工具将SHP转换为CSV

建议先使用CSV格式进行开发和测试，需要时再安装GDAL。