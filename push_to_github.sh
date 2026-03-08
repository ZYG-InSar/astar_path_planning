#!/bin/bash

echo "=== 推送到GitHub仓库 ==="
echo ""

# 检查是否在正确的目录
if [ ! -f "CMakeLists.txt" ]; then
    echo "错误: 请在项目根目录运行此脚本"
    echo "当前目录: $(pwd)"
    exit 1
fi

# 检查Git状态
echo "1. 检查Git状态..."
git status --short

echo ""
echo "2. 请输入GitHub仓库URL:"
echo "   格式: https://github.com/用户名/仓库名.git"
echo "   或: git@github.com:用户名/仓库名.git"
echo ""
read -p "GitHub仓库URL: " repo_url

if [ -z "$repo_url" ]; then
    echo "错误: 必须提供仓库URL"
    exit 1
fi

# 添加远程仓库
echo ""
echo "3. 添加远程仓库..."
git remote add origin "$repo_url" 2>/dev/null || git remote set-url origin "$repo_url"

# 检查远程仓库
echo "远程仓库配置:"
git remote -v

# 推送代码
echo ""
echo "4. 推送到GitHub..."
echo "这可能需要几秒钟..."

# 尝试推送
if git push -u origin main; then
    echo ""
    echo "✅ 推送成功!"
    echo ""
    echo "项目已推送到: $repo_url"
    echo ""
    echo "下一步:"
    echo "1. 访问你的GitHub仓库页面"
    echo "2. 检查所有文件是否正确上传"
    echo "3. 可以分享仓库链接给其他人"
    echo "4. 继续开发并推送更新"
else
    echo ""
    echo "❌ 推送失败!"
    echo ""
    echo "可能的原因:"
    echo "1. 网络连接问题"
    echo "2. 认证失败（需要SSH密钥或GitHub令牌）"
    echo "3. 仓库URL错误"
    echo "4. 权限不足"
    echo ""
    echo "解决方案:"
    echo "1. 检查网络连接"
    echo "2. 设置GitHub认证:"
    echo "   - HTTPS: git config --global credential.helper store"
    echo "   - SSH: 生成SSH密钥并添加到GitHub"
    echo "3. 验证仓库URL"
    echo ""
    echo "SSH密钥设置指南:"
    echo "1. 生成SSH密钥: ssh-keygen -t ed25519 -C \"your_email@example.com\""
    echo "2. 添加到ssh-agent: eval \"\$(ssh-agent -s)\" && ssh-add ~/.ssh/id_ed25519"
    echo "3. 复制公钥: cat ~/.ssh/id_ed25519.pub"
    echo "4. 添加到GitHub: Settings → SSH and GPG keys → New SSH key"
fi

echo ""
echo "=== 脚本结束 ==="