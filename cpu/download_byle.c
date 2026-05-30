/// *INDENT-OFF*
#include "app_config.h"
//rem @echo off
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

// outtext.exe -D -address-mask=0x1ffffff -print-dbg $1.elf > $1.lst
binmaker.exe -O binary -j .text %outfile% text_code.bin
binmaker.exe -O binary -j .data %outfile% data_code.bin
binmaker.exe -O binary -j .data_code %outfile% user_code.bin
set binfile=text_code.bin+data_code.bin+user_code.bin
#if TCFG_AEC_ENABLE
binmaker.exe -O binary -j .overlay_aec %outfile% aeco.bin
set binfile=%binfile%+aeco.bin

#endif

#if TCFG_APP_MUSIC_EN
binmaker.exe -O binary -j .overlay_aec %outfile% aeco.bin
binmaker.exe -O binary -j .overlay_wav %outfile% wavo.bin
binmaker.exe -O binary -j .overlay_ape %outfile% apeo.bin
binmaker.exe -O binary -j .overlay_flac %outfile% flaco.bin
binmaker.exe -O binary -j .overlay_m4a %outfile% m4ao.bin
binmaker.exe -O binary -j .overlay_amr %outfile% amro.bin
binmaker.exe -O binary -j .overlay_dts %outfile% dtso.bin
binmaker.exe -O binary -j .overlay_fm %outfile% fmo.bin
binmaker.exe -O binary -j .overlay_wma %outfile% wmao.bin
checkbinzeros -i aeco.bin -o aec.bin -mark ff
checkbinzeros -i wavo.bin -o wav.bin -mark ff
checkbinzeros -i apeo.bin -o ape.bin -mark ff
checkbinzeros -i flaco.bin -o flac.bin -mark ff
checkbinzeros -i m4ao.bin -o m4a.bin -mark ff
checkbinzeros -i amro.bin -o amr.bin -mark ff
checkbinzeros -i dtso.bin -o dts.bin -mark ff
checkbinzeros -i fmo.bin -o fm.bin -mark ff
checkbinzeros -i wmao.bin -o wma.bin -mark ff
set binfile=%binfile%+wav.bin+ape.bin+flac.bin+m4a.bin+amr.bin+dts.bin+fm.bin+wma.bin
#endif

#if TCFG_DEC_MP3_ENABLE
binmaker.exe -O binary -j .overlay_mp3 %outfile% mp3o.bin
checkbinzeros -i mp3o.bin -o mp3.bin -mark ff
set binfile=%binfile%+mp3.bin
#endif

//outtext.exe -section-headers -address-mask=0x1ffffff %outfile%
//outtext.exe -t %outfile% >  symbol_tbl.txt


copy /b %binfile%+bank.bin user.bin
set flashmakecmds= -boot 0x12000 -div8 -wait 300
#ifdef CONFIG_NEW_CFG_TOOL_ENABLE
set flashbinfiles=-app user.bin 
set flashfiles=user.bin 
#else
set flashbinfiles=-app user.bin cfg_tool.bin
set flashfiles=user.bin cfg_tool.bin
#endif

 if exist *o.bin del *o.bin
#if TCFG_AEC_ENABLE
 if exist aec.bin del aec.bin
#endif
#if TCFG_APP_MUSIC_EN
 if exist wav.bin del wav.bin
 if exist ape.bin del ape.bin
 if exist flac.bin del flac.bin
 if exist m4a.bin del m4a.bin
 if exist amr.bin del amr.bin
 if exist dts.bin del dts.bin
 if exist fm.bin del fm.bin
 if exist wma.bin del wma.bin
#endif

#if TCFG_DEC_MP3_ENABLE
if exist mp3.bin del mp3.bin
#endif

if exist %outfile%.*  del %outfile%.*
if exist text_code.bin del text_code.bin
if exist data_code.bin del data_code.bin
if exist user_code.bin del user_code.bin
if exist symbol_tbl.txt del symbol_tbl.txt
if exist %outfile%.objs.txt  del %outfile%.objs.tx
if exist sdk.map del sdk.map
			 set PROJ_DOWNLOAD_PATH=..\output
			 del %PROJ_DOWNLOAD_PATH%\*.*  /Q
             if not exist %PROJ_DOWNLOAD_PATH% md %PROJ_DOWNLOAD_PATH%
             set timercmd=25
             set file_name=SDK_IC_TYPE
             #if(Byle_Authorization_file==Byle_Authorization_keyT)
             set file_name=%file_name%_keyT
             #endif
             #if(Byle_Authorization_file==Byle_Authorization_keyI)
             set file_name=%file_name%_keyI

             #endif
             #if(Byle_Authorization_file==Byle_Authorization_keyS)
             set file_name=%file_name%_keyS
             #endif  

             #if(Byle_Authorization_file==Byle_Authorization_keyB)
             set file_name=%file_name%_keyB
             #endif  
             #ifdef byle_tnk_file
			 set tnkfies=Authorization_file_path\byle_tnk_file
             copy Authorization_file_path\byle_tnk_file byle_tnk_file
             #endif
              #ifdef kwsE_tnk_file	
			 set tnkfies=%tnkfies% Authorization_file_path\kwsE_tnk_file
			 copy Authorization_file_path\kwsE_tnk_file  kwsE_tnk_file
	         #endif   
             #ifdef kwsA_tnk_file	
			 set tnkfies=%tnkfies% Authorization_file_path\kwsA_tnk_file
			 copy Authorization_file_path\kwsA_tnk_file  kwsA_tnk_file
	         #endif

              #ifdef  irA_tnk_file
			  set tnkfies=%tnkfies% Authorization_file_path\irA_tnk_file
			  copy Authorization_file_path\irA_tnk_file irA_tnk_file          
              #endif 
              
             #ifdef kwsB_tnk_file
			 set tnkfies=%tnkfies% Authorization_file_path\kwsB_tnk_file
             copy Authorization_file_path\kwsB_tnk_file	kwsB_tnk_file
             #endif

             #ifdef TTS_tnk_file
			 
			 set tnkfies=%tnkfies% Authorization_file_path\TTS_tnk_file
              copy Authorization_file_path\TTS_tnk_file	TTS_tnk_file
             #endif
             #ifdef AEC_tnk_file
			set tnkfies=%tnkfies% Authorization_file_path\AEC_tnk_file
              copy Authorization_file_path\AEC_tnk_file	AEC_tnk_file
             #endif

             #if TCFG_CLOCK_SYS_SRC==SYS_CLOCK_INPUT_PLL_RCL
             set file_name=%file_name%免晶振
             #endif   
			 
             #if  MIC_ANS_TYPE
             set foundtion= 已打开降噪
             #endif
             
             #if BYLE_APP_ENABLE
             set file_name=%file_name%_App
             set foundtion= 已打开byleapp
             #endif
             #if(APP_AUTH_CODE==1)
             set file_name=%file_name%含授权码
             set foundtion= 授权码打开
             #endif
             
             #if BYLE_TTS_ENABLE
             set file_name=%file_name%_TTS
             set foundtion=已打开_TTS
             #endif
             #if BYLE_KWS_ASR_EN
			 #if (KWS_TYPE== kwsA)
             set file_name=%file_name%_kwsA
             #endif
             #if (KWS_TYPE== kwsE)
			 set file_name=%file_name%_kwsE
		     #endif
		     #if (KWS_TYPE== kwsB1)
			 set file_name=%file_name%_kwsB1
		     #endif	 
             set foundtion=已打开语音识别
             #endif    
             #ifdef kwsmodel_file
             set res_en=-res 
             #ifdef fix_kwsmodel_file
             copy fix_kwsmodel_file kwsmodel_file
             #endif
             set resfiles=%resfiles% kwsmodel_file
             #endif
             #ifdef keyword_file
             set res_en=-res 
             #ifdef fix_keyword_file
             copy fix_keyword_file keyword_file
             #endif
             set resfiles=%resfiles% keyword_file
             #endif
             
             #if BYLE_IR_EMITTER_ENABLE
             #if(IR_LIB_TYPE== lib_irA)
             set file_name=%file_name%_irA
             #endif 
             #if(IR_LIB_TYPE== lib_irB)
             set file_name=%file_name%_irB
             #endif 
             set foundtion=已打开红外发射
             #endif
             
             #if TCFG_EQ_ENABLE
             //set res_en=-res 
			// set   resfiles=%resfiles% eq_cfg_hw.bin	 
             set foundtion= 已打开EQ
             #endif
             
             set ubootfiles_path=..\byletools\ubootfiles       
             #if(TCFG_CLOCK_SYS_SRC==SYS_CLOCK_INPUT_PLL_RCL)
             set ubootfile=%ubootfiles_path%\uboot_lrc.boot
		     set otafile=..\byletools\otafiles\ota_lrc.bin
             #else
             set ubootfile=%ubootfiles_path%\uboot.boot
		     set otafile=..\byletools\otafiles\ota.bin
             #endif
             set fix_uboot=-uboot %ubootfile% -uboot_compress  
             
             #if (TCFG_UI_ENABLE &&(TCFG_LCD_OLED_ENABLE||TCFG_SPI_LCD_ENABLE))
             set res_en=-res 
             set fontfile=font.bin
             set gbk2utf8file=gbk2utf8.tab 	
             #endif
             
             #if UI_LED_LRC_DECODE_FONT&&TCFG_LRC_LYRICS_ENABLE
             set lyricsfiles_path=..\byletools\lyricsfiles
             set res_en=-res 
             set foundtion= 中文字库解码
             #if AD10X_WITHOUT_FLASH	 
             set foundtion= 已增加AD10X_code
			 set  resfiles=%resfiles% %lyricsfiles_path%\AD10x_code.bin
             #endif
			 set   resfiles=%resfiles% %lyricsfiles_path%\font.bin			 
			 set   resfiles=%resfiles% %lyricsfiles_path%\gbk2utf8.tab
             #endif  
             #ifdef KWS_FILE
             set kws_file=KWS_FILE
             copy KWS_FILE kws.bin
			 #endif  
             
             #ifdef fix_tone_file
             set res_en=-res 
			 set   resfiles=%resfiles% fix_tone_file		 
             set foundtion= 已打开提示音
             #endif

            #ifndef DOWMLOAD_FINISH_REBOOT
			#define DOWMLOAD_FINISH_REBOOT 1
			#endif
			 #if DOWMLOAD_FINISH_REBOOT //下载后自动复位芯片
			  set rebootcmd=-reboot 2000
			 #endif

             #ifdef CONFIG_NEW_CFG_TOOL_ENABLE
              set res_en=-res 
             set   resfiles=%resfiles% cfg_tool.bin
             #endif
			 
             set keyfiles=fix_key_file
             #ifdef fix_mkey_file	
			 set keyfiles=%keyfiles% fix_mkey_file
             set key_en=-key1
             set keyfile=fix_key_file
             set mkey_en=-mkey
             set mkeyfile=fix_mkey_file
             #elif defined(fix_key_file)
             set key_en=-key
             set keyfile=fix_key_file
             #endif
			 //@echo off
			 set makename=flash
			 set exname=outfileexname
			 set ex_uexname=updatafileexname
			 
             #if FORMAT_VM_ENABLE 
             set FORMAT=-format vm 	   
             #elif FORMAT_ALL_ENABLE	 
             set FORMAT=-format all
             #endif
		      
             #if  TCFG_UPDATE_ENABLE
			 set ufile_name=%file_name%.uout
			 copy %otafile%  ota.bin
             set otafile=%otafile% ..\byletools\otafiles\script.ver
             #else
             copy %otafile%  ota.bin
             #endif
			 
             set dowm_model=CONFIG_DOWNLOAD_MODEL
			 set ic_type=SDK_IC_TYPE
             #if BYLE_FLASH_TOOL_EN==0
			 set exname=fw
			 set ex_uexname=ufw
			 set out_cmd=-output-fw %makename%.fw
			 copy  ..\byletools\loaderfiles\%dowm_model%_loader.loader  br%timercmd%loader.bin
             flash_maker.exe -tonorflash -dev br%timercmd% %flashmakecmds%  %fix_uboot%  %flashbinfiles% %res_en% %resfiles%  %key_en% %keyfile% %mkey_en% %mkeyfile% %FORMAT%  %out_cmd%  %updata_cmd%  %rebootcmd%
			
             #if TCFG_UPDATE_ENABLE
              updata_maker.exe -fw_to_ufw %makename%.fw
			 #endif
			 output_byle.bat %PROJ_DOWNLOAD_PATH% %makename%  %exname%  %ex_uexname% 
			 #else
			 set exname=blhex
			 set loaderfile=..\byletools\loaderfiles\%dowm_model%_loader.loader
             ByleFlashTool.exe -output %PROJ_DOWNLOAD_PATH%\%exname% -uuid BYLE_SDK_USE_ID -dev SDK_IC_TYPE  -code %flashfiles%   -file isd_config.ini %ubootfile%  %resfiles% %file_name%.out %ufile_name%  %keyfiles% %tnkfies% %loaderfile% %otafile% %rebootcmd%
             #endif


