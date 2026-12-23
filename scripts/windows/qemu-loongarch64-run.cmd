@echo off
call "%~dp0qemu-run.cmd" loongarch64 %*
exit /b %ERRORLEVEL%
