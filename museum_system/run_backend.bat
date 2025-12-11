@echo off
chcp 65001 >nul
echo ========================================
echo   Запуск C++ Backend сервера
echo ========================================
echo.

cd /d "%~dp0backend\build"

if not exist "museum_server.exe" (
    echo ПОМИЛКА: museum_server.exe не знайдено!
    echo Спочатку виконайте build_backend.bat
    pause
    exit /b 1
)

echo Запуск сервера на порту 8080...
echo API доступний за адресою: http://localhost:8080/api
echo Для зупинки натисніть Ctrl+C
echo.
museum_server.exe 8080
