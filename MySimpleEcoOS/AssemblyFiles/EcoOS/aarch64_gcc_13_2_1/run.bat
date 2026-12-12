@echo off
setlocal
if not defined QEMU set "QEMU=qemu-system-aarch64.exe"
set "IMAGE=%~dp0kernel8.img"
if "%DEBUG%"=="1" set "IMAGE=%~dp0debug\kernel8.img"
"%QEMU%" -M raspi3b -kernel "%IMAGE%" -serial stdio %*
