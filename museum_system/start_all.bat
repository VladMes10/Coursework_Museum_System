@echo off
chcp 65001 >nul
echo ========================================
echo   Повний запуск музейної системи
echo ========================================
echo.
echo Цей скрипт запустить:
echo   1. C++ Backend сервер (порт 8080)
echo   2. Python Frontend (порт 5000)
echo.

:: Перевіряємо наявність backend
if not exist "%~dp0backend\build\museum_server.exe" (
    echo Backend не зібраний! Збірка...
    call "%~dp0build_backend.bat"
    if errorlevel 1 (
        echo ПОМИЛКА: Не вдалось зібрати backend
        pause
        exit /b 1
    )
)

:: Запускаємо backend у новому вікні
echo Запуск Backend сервера...
start "Museum Backend" cmd /k "cd /d %~dp0backend\build && museum_server.exe 8080"

:: Чекаємо 2 секунди
timeout /t 2 /nobreak >nul

:: Запускаємо frontend у новому вікні
echo Запуск Frontend сервера...
start "Museum Frontend" cmd /k "cd /d %~dp0frontend && python app.py"

echo.
echo ========================================
echo   Система запущена!
echo ========================================
echo.
echo Backend API: http://localhost:8080/api
echo Frontend:    http://localhost:5000
echo.
echo Адмін вхід: admin / admin123
echo.
echo Відкриваємо браузер...
timeout /t 2 /nobreak >nul
start http://localhost:5000
