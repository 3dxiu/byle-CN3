@echo off
setlocal enableDelayedExpansion
cd %~dp0
set PROJ_DOWNLOAD_PATH=%1
if %PROJ_DOWNLOAD_PATH%A==A ( 
set PROJ_DOWNLOAD_PATH=..\output
)

set makename=%2
set exname=%3
set ex_uexname=%4

@rem 删除临时文件-format all
if exist *.mp3 del *.mp3 
if exist *.PIX del *.PIX
@rem if exist *.TAB del *.TAB
if exist *.res del *.res
if exist *.sty del *.sty



for %%I in (".\*_isd.bin") do set "FILESIZE=%%~zI"
set /a a=1024 ,b=%FILESIZE%
set /a result=%b%/%a%
set FILESIZE=大小%result%K


For /f "delims=-" %%a in ('.\check_sum.exe %makename%.fw') do (
 Set /a n+=1
 If !n!==4 set check_sum=%%a
)

set check_sum=校验码%check_sum:~-4%
set file_name=%file_name%_%check_sum%
set file_data=日期%date:~ 2,2%%date:~ 5,2%%date:~ 8,2%
set file_name=%file_name%_%FILESIZE%%file_data%

if exist %PROJ_DOWNLOAD_PATH%\*.%ex_uexname% del %PROJ_DOWNLOAD_PATH%\*.%ex_uexname%
if exist %PROJ_DOWNLOAD_PATH%\*.%exname% del %PROJ_DOWNLOAD_PATH%\*.%exname%
if exist %PROJ_DOWNLOAD_PATH%\*.bin del %PROJ_DOWNLOAD_PATH%\*.bin

 copy jl_isd.bin %PROJ_DOWNLOAD_PATH%\%file_name%_isd.bin
if exist %makename%.ufw copy %makename%.ufw %PROJ_DOWNLOAD_PATH%\%file_name%_update.%ex_uexname%
if exist %makename%.ufw  echo 成功生成文件路径：%PROJ_DOWNLOAD_PATH%\%file_name%_update.%ex_uexname%
copy %makename%.fw  %PROJ_DOWNLOAD_PATH%\%file_name%.%exname%
if %ERRORLEVEL% == 0 (
  echo 成功生成文件路径：%PROJ_DOWNLOAD_PATH%\%file_name%.%exname%
)

@rem copy user.bin %PROJ_DOWNLOAD_PATH%
@rem copy cfg_tool.bin %PROJ_DOWNLOAD_PATH%
if exist  br25loader.* del  br25loader.*
if exist ota.bin   del  ota.bin 
if exist *.tkn del *.tkn
if exist *.tab del *.tab
if exist font.bin del font.bin
if exist AD10x_code.bin del AD10x_code.bin
if exist *.key del *.key
if exist *.key1 del *.key1
if exist *.mkey del *.mkey	 
if exist *.ufw del *.ufw
if exist *.%ex_uexname% del *.%ex_uexname%
if exist *_isd.bin del  *_isd.bin
if exist *.fw del *.fw
if exist isd_config.ini del isd_config.ini 
