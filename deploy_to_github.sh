#!/bin/bash

echo "=== A*路径规划项目GitHub部署 ==="
echo ""

# 颜色定义
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

# 检查目录
if [ ! -f "CMakeLists.txt" ]; then
    echo -e "${RED}错误: 请在项目根目录运行此脚本${NC}"
    exit 1
fi

# 步骤1：检查Git状态
echo -e "${YELLOW}步骤1: 检查Git状态...${NC}"
if [ ! -d ".git" ]; then
    echo -e "${RED}错误: 这不是一个Git仓库${NC}"
    echo "运行: git init 初始化仓库"
    exit 1
fi

git_status=$(git status --porcelain)
if [ -n "$git_status" ]; then
    echo -e "${YELLOW}有未提交的更改:${NC}"
    echo "$git_status"
    echo ""
    read -p "是否提交这些更改？(y/N): " commit_changes
    if [[ "$commit_changes" =~ ^[Yy]$ ]]; then
        git add .
        read -p "输入提交信息: " commit_msg
        if [ -z "$commit_msg" ]; then
            commit_msg="Update files"
        fi
        git commit -m "$commit_msg"
        echo -e "${GREEN}✅ 更改已提交${NC}"
    else
        echo -e "${YELLOW}⚠️  使用未提交的更改继续...${NC}"
    fi
else
    echo -e "${GREEN}✅ 工作区干净${NC}"
fi

# 步骤2：检查Git配置
echo ""
echo -e "${YELLOW}步骤2: 检查Git配置...${NC}"
user_name=$(git config user.name)
user_email=$(git config user.email)

if [ -z "$user_name" ] || [ -z "$user_email" ]; then
    echo -e "${YELLOW}Git用户信息未设置${NC}"
    echo "GitHub需要用户信息来识别提交者"
    echo ""
    read -p "输入你的姓名: " input_name
    read -p "输入你的邮箱: " input_email
    
    if [ -n "$input_name" ] && [ -n "$input_email" ]; then
        git config user.name "$input_name"
        git config user.email "$input_email"
        echo -e "${GREEN}✅ Git配置已更新${NC}"
    else
        echo -e "${YELLOW}⚠️  使用默认配置继续...${NC}"
        git config user.name "zyg"
        git config user.email "zyg@example.com"
    fi
else
    echo -e "${GREEN}✅ Git配置正常${NC}"
    echo "姓名: $user_name"
    echo "邮箱: $user_email"
fi

# 步骤3：获取仓库信息
echo ""
echo -e "${YELLOW}步骤3: 设置GitHub仓库...${NC}"
current_remote=$(git remote get-url origin 2>/dev/null || echo "")

if [ -n "$current_remote" ]; then
    echo -e "${GREEN}已配置远程仓库:${NC}"
    echo "$current_remote"
    echo ""
    read -p "是否使用现有远程仓库？(Y/n): " use_existing
    if [[ ! "$use_existing" =~ ^[Nn]$ ]]; then
        repo_url="$current_remote"
    else
        repo_url=""
    fi
fi

if [ -z "$repo_url" ]; then
    echo ""
    echo "请选择仓库URL类型:"
    echo "1. HTTPS (需要用户名/密码或token)"
    echo "2. SSH (需要SSH密钥，更安全)"
    echo ""
    read -p "选择 (1/2): " url_type
    
    echo ""
    echo "输入GitHub仓库信息:"
    read -p "GitHub用户名: " github_user
    read -p "仓库名 [astar-path-planning]: " repo_name
    
    if [ -z "$repo_name" ]; then
        repo_name="astar-path-planning"
    fi
    
    if [ "$url_type" = "2" ]; then
        repo_url="git@github.com:$github_user/$repo_name.git"
        echo -e "${YELLOW}使用SSH URL: $repo_url${NC}"
        echo "确保已将SSH公钥添加到GitHub"
    else
        repo_url="https://github.com/$github_user/$repo_name.git"
        echo -e "${YELLOW}使用HTTPS URL: $repo_url${NC}"
        echo "首次推送需要GitHub用户名和密码（或token）"
    fi
fi

# 步骤4：添加远程仓库
echo ""
echo -e "${YELLOW}步骤4: 配置远程仓库...${NC}"
if git remote get-url origin >/dev/null 2>&1; then
    git remote set-url origin "$repo_url"
    echo -e "${GREEN}✅ 更新远程仓库URL${NC}"
else
    git remote add origin "$repo_url"
    echo -e "${GREEN}✅ 添加远程仓库${NC}"
fi

echo "远程仓库:"
git remote -v

# 步骤5：推送代码
echo ""
echo -e "${YELLOW}步骤5: 推送到GitHub...${NC}"
echo "这可能需要几秒钟..."

# 尝试推送
if git push -u origin main 2>&1; then
    echo ""
    echo -e "${GREEN}🎉 推送成功！${NC}"
    echo ""
    echo "项目已成功推送到GitHub！"
    echo "仓库URL: $(echo $repo_url | sed 's/\.git$//')"
    echo ""
    echo -e "${YELLOW}下一步:${NC}"
    echo "1. 访问GitHub仓库页面"
    echo "2. 检查所有文件是否正确上传"
    echo "3. 更新README.md（如果需要）"
    echo "4. 分享项目链接"
    echo ""
    echo -e "${GREEN}✅ 部署完成！${NC}"
else
    echo ""
    echo -e "${RED}❌ 推送失败${NC}"
    echo ""
    echo -e "${YELLOW}可能的原因和解决方案:${NC}"
    echo ""
    echo "1. ${YELLOW}认证失败${NC}"
    echo "   - HTTPS: 检查用户名/密码或使用token"
    echo "   - SSH: 确保SSH密钥已添加到GitHub"
    echo ""
    echo "2. ${YELLOW}仓库不存在${NC}"
    echo "   - 请先在GitHub创建仓库: https://github.com/new"
    echo "   - 不要初始化README、.gitignore或license"
    echo ""
    echo "3. ${YELLOW}网络问题${NC}"
    echo "   - 检查网络连接"
    echo "   - 尝试使用不同的URL类型（HTTPS/SSH）"
    echo ""
    echo "4. ${YELLOW}权限问题${NC}"
    echo "   - 确保你有权限推送到该仓库"
    echo ""
    echo -e "${YELLOW}重试步骤:${NC}"
    echo "1. 确保仓库已创建"
    echo "2. 检查认证设置"
    echo "3. 重新运行此脚本"
    echo ""
    echo "或手动运行:"
    echo "  git push -u origin main"
fi

echo ""
echo "=== 脚本结束 ==="