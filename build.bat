@echo off
cd /d "%~dp0"
gcc -std=c11 -Wall -Wextra -Werror -O2 src\main.c src\menu.c src\accounts.c src\console.c src\venues.c -o main.exe
exit /b %errorlevel%
