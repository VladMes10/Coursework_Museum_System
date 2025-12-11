@echo off
chcp 65001 >nul
echo ========================================
echo   Запуск Python Frontend
echo ========================================
echo.

cd /d "%~dp0frontend"

:: Перевіряємо чи є Python
python --version >nul 2>&1
if errorlevel 1 (
    echo ПОМИЛКА: Python не знайдено!
    echo Встановіть Python з https://python.org
    pause
    exit /b 1
)

:: Встановлюємо залежності
echo Встановлення залежностей...
pip install flask requests >nul 2>&1

echo.
echo Запуск Flask сервера на порту 5000...
echo Веб-інтерфейс: http://localhost:5000
echo.
echo УВАГА: Переконайтесь, що backend сервер запущено!
echo.
python app.py
