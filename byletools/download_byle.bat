

@echo *****************************************************************
@echo SDK byle
@echo *****************************************************************
@echo %date%

setlocal enableDelayedExpansion
cd %~dp0
set outfile=%1

if %outfile%A==A (
set outfile=out.bin
)


binmaker.exe -O binary -j .text %outfile% text_code.bin
binmaker.exe -O binary -j .data %outfile% data_code.bin
binmaker.exe -O binary -j .data_code %outfile% user_code.bin
set binfile=text_code.bin+data_code.bin+user_code.bin
binmaker.exe -O binary -j .overlay_mp3 %outfile% mp3o.bin
checkbinzeros -i mp3o.bin -o mp3.bin -mark ff
set binfile=%binfile%+mp3.bin






copy /b %binfile%+bank.bin user.bin
set flashmakecmds= -boot 0x12000 -div8 -wait 300




set flashbinfiles=-app user.bin cfg_tool.bin
set flashfiles=user.bin cfg_tool.bin


 if exist *o.bin del *o.bin
if exist mp3.bin del mp3.bin


if exist %outfile%.* del %outfile%.*
if exist text_code.bin del text_code.bin
if exist data_code.bin del data_code.bin
if exist user_code.bin del user_code.bin
if exist symbol_tbl.txt del symbol_tbl.txt
if exist %outfile%.objs.txt del %outfile%.objs.tx
if exist sdk.map del sdk.map
    set PROJ_DOWNLOAD_PATH=..\output
    del %PROJ_DOWNLOAD_PATH%\*.* /Q
             if not exist %PROJ_DOWNLOAD_PATH% md %PROJ_DOWNLOAD_PATH%
             set timercmd=25
             set file_name=byleE8




             set file_name=%file_name%_keyI
    set tnkfies=..\byletools\tnkfiles\file--authrun-AC696X-id-317_keyS_ykzn.tkn
             copy ..\byletools\tnkfiles\file--authrun-AC696X-id-317_keyS_ykzn.tkn file--authrun-AC696X-id-317_keyS_ykzn.tkn






    set tnkfies=%tnkfies% ..\byletools\tnkfiles\file--authrun-AC696X-id-318_kwsA_ykzn.tkn
    copy ..\byletools\tnkfiles\file--authrun-AC696X-id-318_kwsA_ykzn.tkn file--authrun-AC696X-id-318_kwsA_ykzn.tkn
             set file_name=%file_name%_kwsA







             set foundtion=已打开语音识别


             set res_en=-res



             set resfiles=%resfiles% ..\apps\bylesdk\byle_kws_app\kwsmodel.dat


             set res_en=-res



             set resfiles=%resfiles% ..\apps\bylesdk\byle_kws_app\kwsA_source\keyword.dat
             set foundtion= 已打开EQ


             set ubootfiles_path=..\byletools\ubootfiles




             set ubootfile=%ubootfiles_path%\uboot.boot
       set otafile=..\byletools\otafiles\ota.bin

             set fix_uboot=-uboot %ubootfile% -uboot_compress
             set res_en=-res
    set resfiles=%resfiles% ..\apps\bylesdk\byle_kws_app\kwsA_source\kwstone.cfg
             set foundtion= 已打开提示音






     set rebootcmd=-reboot 2000







             set keyfiles=..\byletools\keyfiles\byle_622.key







             set key_en=-key
             set keyfile=..\byletools\keyfiles\byle_622.key


    set makename=flash
    set exname=blhex
    set ex_uexname=ublhex
             copy %otafile% ota.bin


             set dowm_model=USB
    set ic_type=byleE8

    set exname=fw
    set ex_uexname=ufw
    set out_cmd=-output-fw %makename%.fw
    copy ..\byletools\loaderfiles\%dowm_model%_loader.loader br%timercmd%loader.bin
             flash_maker.exe -tonorflash -dev br%timercmd% %flashmakecmds% %fix_uboot% %flashbinfiles% %res_en% %resfiles% %key_en% %keyfile% %mkey_en% %mkeyfile% %FORMAT% %out_cmd% %updata_cmd% %rebootcmd%




    output_byle.bat %PROJ_DOWNLOAD_PATH% %makename% %exname% %ex_uexname%
