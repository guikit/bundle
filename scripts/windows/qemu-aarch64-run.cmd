@echo off
call "%~dp0qemu-run.cmd" aarch64 %*
exit /b %ERRORLEVEL%
