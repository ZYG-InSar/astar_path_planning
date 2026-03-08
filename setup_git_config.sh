#!/bin/bash

echo "=== 配置Git用户信息 ==="
echo ""

echo "GitHub使用提交者的邮箱和姓名来识别贡献者。"
echo "建议使用与GitHub账户关联的邮箱。"
echo ""

# 当前配置
echo "当前Git配置:"
echo "用户名: $(git config user.name 2>/dev/null || echo '未设置')"
echo "邮箱: $(git config user.email 2>/dev/null || echo '未设置')"
echo ""

# 配置选项
echo "选择配置方式:"
echo "1. 使用全局配置（所有仓库）"
echo "2. 仅配置当前仓库"
echo "3. 查看当前配置"
echo "4. 跳过配置"
echo ""
read -p "选择 (1-4): " choice

case $choice in
    1)
        echo ""
        read -p "输入你的姓名: " user_name
        read -p "输入你的邮箱: " user_email
        
        if [ -n "$user_name" ] && [ -n "$user_email" ]; then
            git config --global user.name "$user_name"
            git config --global user.email "$user_email"
            echo "✅ 全局Git配置已更新!"
        else
            echo "❌ 姓名和邮箱不能为空"
        fi
        ;;
    2)
        echo ""
        read -p "输入你的姓名: " user_name
        read -p "输入你的邮箱: " user_email
        
        if [ -n "$user_name" ] && [ -n "$user_email" ]; then
            git config user.name "$user_name"
            git config user.email "$user_email"
            echo "✅ 当前仓库Git配置已更新!"
        else
            echo "❌ 姓名和邮箱不能为空"
        fi
        ;;
    3)
        echo ""
        echo "全局配置:"
        git config --global --list | grep -E "(user\.name|user\.email)"
        echo ""
        echo "当前仓库配置:"
        git config --local --list 2>/dev/null | grep -E "(user\.name|user\.email)" || echo "未设置"
        ;;
    4)
        echo "跳过配置"
        ;;
    *)
        echo "无效选择"
        ;;
esac

echo ""
echo "Git配置说明:"
echo "1. 邮箱应该与GitHub账户关联的邮箱一致"
echo "2. 姓名会显示在提交历史中"
echo "3. 这些信息是公开的（在提交历史中可见）"
echo ""
echo "要更新提交者信息（对于已提交的记录）:"
echo "  git commit --amend --reset-author"
echo "  然后 force push: git push -f origin main"