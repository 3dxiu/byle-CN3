@echo off
setlocal enableDelayedExpansion
del .\tones\*_tmp
del .\tones\*_tmp2
del .\wtgs\* /q
cd .\tones
for %%i in (*.mp3) do (
	..\ffmpeg.exe -i %%i  -ar 16000 -ac 1 -f s16le -acodec pcm_s16le %%i_tmp
	..\wtg_resample.exe %%i_tmp %%i_tmp2
	..\wtg_encode.exe %%i_tmp2 ..\wtgs\%%i_wtg 0 %%i_tmp 200
	del %%i_tmp
	del	%%i_tmp2
)
cd ..\wtgs
ren *.mp3_wtg *.wtg
cd ..
