#!/bin/bash

echo "=== 设置GitHub SSH认证 ==="
echo ""

# 检查是否已有SSH密钥
echo "1. 检查现有SSH密钥..."
if [ -f "$HOME/.ssh/id_ed25519" ] || [ -f "$HOME/.ssh/id_rsa" ]; then
    echo "发现现有SSH密钥:"
    ls -la ~/.ssh/id_*
    echo ""
    echo "如果要使用现有密钥，请跳过生成新密钥的步骤。"
    echo "如果要生成新密钥，请先备份现有密钥。"
    echo ""
    read -p "是否生成新SSH密钥？(y/N): " generate_new
    if [[ ! "$generate_new" =~ ^[Yy]$ ]]; then
        echo "使用现有SSH密钥。"
        exit 0
    fi
fi

# 获取用户邮箱
echo ""
echo "2. 输入用于GitHub的邮箱地址:"
read -p "邮箱地址: " user_email

if [ -z "$user_email" ]; then
    user_email="zyg@example.com"
    echo "使用默认邮箱: $user_email"
fi

# 生成SSH密钥
echo ""
echo "3. 生成新的SSH密钥..."
echo "按Enter接受默认位置，或输入自定义路径。"
read -p "密钥保存路径 [~/.ssh/id_ed25519]: " key_path

if [ -z "$key_path" ]; then
    key_path="$HOME/.ssh/id_ed25519"
fi

# 创建.ssh目录
mkdir -p ~/.ssh
chmod 700 ~/.ssh

# 生成密钥
ssh-keygen -t ed25519 -C "$user_email" -f "$key_path" -N ""

if [ $? -eq 0 ]; then
    echo "✅ SSH密钥生成成功!"
else
    echo "❌ SSH密钥生成失败!"
    exit 1
fi

# 启动ssh-agent
echo ""
echo "4. 启动ssh-agent..."
eval "$(ssh-agent -s)"

# 添加密钥到ssh-agent
echo "添加SSH密钥到ssh-agent..."
ssh-add "$key_path"

# 显示公钥
echo ""
echo "5. 你的SSH公钥是:"
echo "=========================================="
cat "${key_path}.pub"
echo "=========================================="
echo ""

echo "6. 将公钥添加到GitHub:"
echo "   1. 访问 https://github.com/settings/keys"
echo "   2. 点击 'New SSH key'"
echo "   3. 标题: $(hostname)-$(date +%Y%m%d)"
echo "   4. 密钥类型: Authentication Key"
echo "   5. 粘贴上面的公钥内容"
echo "   6. 点击 'Add SSH key'"
echo ""

echo "7. 测试SSH连接:"
echo "   运行: ssh -T git@github.com"
echo "   应该看到: Hi 用户名! You've successfully authenticated..."
echo ""

echo "8. 配置Git使用SSH:"
echo "   运行: git config --global url.\"git@github.com:\".insteadOf \"https://github.com/\""
echo ""

echo "✅ SSH设置完成!"
echo "现在你可以使用SSH URL推送代码到GitHub:"
echo "  git@github.com:你的用户名/仓库名.git"