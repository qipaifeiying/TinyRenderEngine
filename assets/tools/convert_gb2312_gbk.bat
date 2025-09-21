@echo off
setlocal enabledelayedexpansion

:: 检查是否提供了输入文件路径
if "%~1"=="" (
    echo 用法: %0 [输入文件路径]
    echo 示例: %0 "C:\test\gb2312_file.txt"
    exit /b 1
)

:: 检查文件是否存在
if not exist "%~1" (
    echo 错误: 文件 "%~1" 不存在!
    exit /b 1
)

:: 获取文件名和路径
set "inputFile=%~1"
:: 创建临时文件用于转换
set "tempFile=%~dpn1_temp%~x1"

:: 使用.NET方法进行编码转换，生成无BOM的UTF-8，保留换行符
powershell -Command "$sourceEncoding = [System.Text.Encoding]::GetEncoding('GB2312'); $targetEncoding = [System.Text.Encoding]::GetEncoding('GBK'); $bytes = [System.IO.File]::ReadAllBytes('%inputFile%'); $content = $sourceEncoding.GetString($bytes); [System.IO.File]::WriteAllText('%tempFile%', $content, $targetEncoding)"

:: 检查临时文件是否生成成功
if not exist "%tempFile%" (
    echo 转换失败，未生成临时文件!
    exit /b 1
)

:: 删除原文件并将临时文件重命名为原文件
del /f /q "%inputFile%"
ren "%tempFile%" "%~nx1"

:: 检查替换是否成功
if exist "%inputFile%" (
    echo 转换成功，已替换原文件为GBK编码: %inputFile%
) else (
    echo 替换原文件失败!
    exit /b 1
)

endlocal
