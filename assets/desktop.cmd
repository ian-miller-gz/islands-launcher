@echo off
setlocal
set "looks=HKCU\Software\Microsoft\Windows\CurrentVersion\Themes\Personalize"
set "scheme=light"
set "motion=moving"
set "panels=clear"
set "mask="
set "flags=0"
reg query "%looks%" /v AppsUseLightTheme 2>nul | findstr /c:"0x0" >nul && set "scheme=dark"
for /f "tokens=3" %%m in ('reg query "HKCU\Control Panel\Desktop" /v UserPreferencesMask 2^>nul ^| findstr REG_BINARY') do set "mask=%%m"
if defined mask echo %mask:~9,1%| findstr "0 1 4 5 8 9 C D c d" >nul && set "motion=still"
for /f "tokens=3" %%f in ('reg query "HKCU\Control Panel\Accessibility\HighContrast" /v Flags 2^>nul ^| findstr REG_SZ') do set "flags=%%f"
echo %flags:~-1%| findstr "1 3 5 7 9" >nul && set "panels=solid"
reg query "%looks%" /v EnableTransparency 2>nul | findstr /c:"0x0" >nul && set "panels=solid"
echo scheme %scheme%
echo motion %motion%
echo panels %panels%
