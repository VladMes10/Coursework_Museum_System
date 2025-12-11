@echo off
chcp 65001 >nul
echo ========================================
echo   Збірка C++ Backend сервера
echo ========================================
echo.

cd /d "%~dp0backend"

:: Створюємо папку build якщо не існує
if not exist "build" mkdir build

:: Компіляція напряму з g++
echo Компіляція проекту...
g++ -std=c++17 -Wall -I./include -o build/museum_server.exe src/main.cpp -lws2_32 -O2

if errorlevel 1 (
    echo.
    echo ПОМИЛКА: Компіляція не вдалась.
    echo Переконайтесь, що встановлено MinGW/MSYS2 з g++.
    pause
    exit /b 1
)

echo.
echo ========================================
echo   Збірка завершена успішно!
echo   Виконуваний файл: backend\build\museum_server.exe
echo ========================================
echo.
pause
