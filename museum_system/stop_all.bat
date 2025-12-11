@echo off
chcp 65001 >nul
echo Зупинка всіх серверів...
taskkill /IM museum_server.exe /F >nul 2>&1
taskkill /IM python.exe /F >nul 2>&1
echo Готово!
