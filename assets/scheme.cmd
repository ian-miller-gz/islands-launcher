@echo off
reg query HKCU\Software\Microsoft\Windows\CurrentVersion\Themes\Personalize /v AppsUseLightTheme | findstr /c:"0x0" >nul && (echo scheme dark) || (echo scheme light)
