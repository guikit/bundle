@echo off
call "%~dp0qemu-run.cmd" riscv64 %*
exit /b %ERRORLEVEL%
