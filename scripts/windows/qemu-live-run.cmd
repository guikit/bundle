@echo off
call "%~dp0qemu-run.cmd" live %*
exit /b %ERRORLEVEL%
