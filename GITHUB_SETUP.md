# GitHub仓库设置指南

## 项目状态

✅ **本地Git仓库已初始化**
✅ **所有文件已提交**
✅ **准备推送到GitHub**

## 快速开始

### 方法一：使用推送脚本（推荐）

```bash
cd /home/zyg/code/astar_path_planning

# 运行推送脚本
./push_to_github.sh
```

然后按照提示输入GitHub仓库URL。

### 方法二：手动步骤

#### 步骤1：在GitHub创建仓库
1. 访问 https://github.com/new
2. 填写信息：
   - Repository name: `astar-path-planning`（或其他名称）
   - Description: `A* Path Planning Algorithm with SHP file support`
   - Public repository
   - **不要**初始化README、.gitignore或license
3. 点击"Create repository"

#### 步骤2：获取仓库URL
创建后你会看到：
- HTTPS: `https://github.com/你的用户名/astar-path-planning.git`
- SSH: `git@github.com:你的用户名/astar-path-planning.git`

#### 步骤3：添加远程仓库并推送

```bash
cd /home/zyg/code/astar_path_planning

# 添加远程仓库（使用HTTPS）
git remote add origin https://github.com/你的用户名/astar-path-planning.git

# 或使用SSH（推荐，更安全）
git remote add origin git@github.com:你的用户名/astar-path-planning.git

# 推送到GitHub
git push -u origin main
```

## 认证方式

### 1. HTTPS认证（简单）
首次推送时会提示输入GitHub用户名和密码（或Personal Access Token）。

```bash
# 保存凭据（避免每次输入）
git config --global credential.helper store
```

### 2. SSH认证（安全，推荐）
```bash
# 运行SSH设置脚本
./setup_github_ssh.sh

# 按照提示将公钥添加到GitHub
# 然后使用SSH URL添加远程仓库
```

## 项目信息

### 仓库内容
- **源代码**: C++实现A*算法
- **数据读取**: 支持SHP和CSV格式
- **构建系统**: CMake配置
- **文档**: 完整的使用指南
- **测试数据**: 示例SHP和CSV文件
- **工具脚本**: 构建、测试、部署脚本

### 文件结构
```
astar-path-planning/
├── CMakeLists.txt          # CMake构建配置
├── README.md              # 项目说明
├── INSTALL.md             # 安装指南
├── USAGE.md               # 使用指南
├── build.sh               # 构建脚本
├── run.sh                 # 运行脚本
├── test.sh                # 测试脚本
├── include/astar/         # 头文件
├── src/                   # 源代码
├── data/                  # 示例数据
├── tools/                 # 工具脚本
└── *.sh                   # 各种辅助脚本
```

## 故障排除

### 常见问题

#### 1. 认证失败
```bash
# 检查远程仓库URL
git remote -v

# 更新远程仓库URL
git remote set-url origin 正确的URL

# 清除缓存的凭据
git credential-cache exit
```

#### 2. 推送被拒绝
```bash
# 如果仓库已初始化（有README等）
git pull origin main --allow-unrelated-histories
git push -u origin main
```

#### 3. SSH连接失败
```bash
# 测试SSH连接
ssh -T git@github.com

# 检查SSH密钥
ls -la ~/.ssh/
cat ~/.ssh/id_ed25519.pub

# 重新生成密钥
ssh-keygen -t ed25519 -C "your_email@example.com"
```

#### 4. 需要Personal Access Token
如果使用HTTPS且启用了双因素认证，需要：
1. 访问 https://github.com/settings/tokens
2. 生成新token（选择repo权限）
3. 使用token作为密码

## 后续维护

### 推送更新
```bash
# 添加更改
git add .

# 提交更改
git commit -m "描述更改内容"

# 推送到GitHub
git push origin main
```

### 拉取更新（如果多人协作）
```bash
git pull origin main
```

### 查看状态
```bash
git status
git log --oneline -5
```

## GitHub功能

### 1. GitHub Pages（可选）
可以将文档部署到GitHub Pages：
1. Settings → Pages
2. Source: `main` branch, `/docs` folder
3. 访问: `https://你的用户名.github.io/astar-path-planning`

### 2. Actions（CI/CD）
可以设置自动化测试：
- 自动构建测试
- 代码质量检查
- 发布管理

### 3. Wiki
可以为项目创建Wiki页面，添加详细文档。

## 分享项目

### 仓库链接
- HTTPS: `https://github.com/你的用户名/astar-path-planning`
- Git: `git clone https://github.com/你的用户名/astar-path-planning.git`

### 徽章（可选）
可以在README中添加徽章：
- 构建状态
- 代码覆盖率
- 许可证信息

## 完成！

你的A*路径规划项目现在已经：
1. ✅ 完全开发完成
2. ✅ 本地Git仓库初始化
3. ✅ 准备推送到GitHub

**只需运行 `./push_to_github.sh` 并按照提示操作即可！**

项目将成为一个完整的开源项目，其他人可以：
- 克隆和使用代码
- 提交问题和改进
- 参与开发
- 用于学习和研究