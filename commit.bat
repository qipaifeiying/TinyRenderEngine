@echo off
setlocal enabledelayedexpansion

:: 检查是否提供了提交信息参数
if "%1"=="" (
    echo 请提供提交信息作为参数！
    echo 使用方法: %0 "你的提交信息"
    exit /b 1
)

:: 存储提交信息（支持包含空格的参数）
set "commit_msg=%*"

:: 执行Git操作
echo 正在添加所有更改...
git add .
if not %errorlevel% equ 0 (
    echo 错误：git add 操作失败！
    exit /b 1
)

echo 仓库状态...
git status
if not %errorlevel% equ 0 (
    echo 错误：git status 操作失败！
    exit /b 1
)

echo 正在提交更改...
git commit -m "update: !commit_msg!"
if not %errorlevel% equ 0 (
    echo 错误：git commit 操作失败！
    exit /b 1
)

echo 正在推送到远程仓库...
git push
if not %errorlevel% equ 0 (
    echo 错误：git push 操作失败！
    exit /b 1
)

echo 操作完成：提交成功！
endlocal
exit /b 0
