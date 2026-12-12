@echo off
setlocal
if not defined TARGET set "TARGET=1"
if not defined DEBUG set "DEBUG=0"
make -C "%~dp0." TARGET=%TARGET% DEBUG=%DEBUG% %*
