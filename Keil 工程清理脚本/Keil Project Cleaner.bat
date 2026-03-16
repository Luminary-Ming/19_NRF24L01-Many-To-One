@echo off
title Keil Project Cleaner
color 0A
echo ========================================
echo           Keil Project Cleaner
echo ========================================
echo.
echo Current directory: %cd%
echo.
set /p confirm=Clean current project? (Y/N): 

if /i not "%confirm%"=="Y" goto end

echo.
echo Cleaning, please wait...
echo --------------------------------

if exist Objects (
    echo [1/5] Deleting Objects folder...
    rmdir /s /q Objects 2>nul
    echo Done
) else (
    echo [1/5] Objects folder not found, skipped
)

if exist Listings (
    echo [2/5] Deleting Listings folder...
    rmdir /s /q Listings 2>nul
    echo Done
) else (
    echo [2/5] Listings folder not found, skipped
)

if exist DebugConfig (
    echo [3/5] Deleting DebugConfig folder...
    rmdir /s /q DebugConfig 2>nul
    echo Done
) else (
    echo [3/5] DebugConfig folder not found, skipped
)

echo [4/5] Deleting project files...
del /f /s /q *.uvguix.* 2>nul
del /f /s /q *.uvoptx 2>nul
del /f /s /q *.scvd 2>nul
del /f /s /q JLinkLog.txt 2>nul
del /f /s /q *.bak 2>nul
echo Done

echo [5/5] Deleting compiled files...
del /f /s /q *.crf 2>nul
del /f /s /q *.d 2>nul
del /f /s /q *.o 2>nul
del /f /s /q *.axf 2>nul
del /f /s /q *.hex 2>nul
del /f /s /q *.bin 2>nul
del /f /s /q *.lst 2>nul
del /f /s /q *.map 2>nul
del /f /s /q *.dep 2>nul
del /f /s /q *.sct 2>nul
echo Done

echo --------------------------------
echo.
echo Clean completed!
echo.
:end
pause

