@echo off
setlocal enableDelayedExpansion
cd %~dp0
echo f|xcopy /y ..\music_led_app\music_led_board_cfg.h	 ..\music_led_board_cfg.h
echo f|xcopy /y  ..\..\..\apps\soundbox\board\board_config.h   ..\board_config.h
echo f|xcopy /y  ..\..\..\src\*.h   ..\*.h


.\byle_prbuild_h.exe -E -dM ..\byle_cfg.h  > abc.h
.\Byle_file_op.exe "/KWS_TYPE|Byle_Kws_Lib_language|BYLE_KWS_ASR|AnsA_Lib_Type|BYLE_STUDIO_UI_EN|BYLE_KWS_ASR_EN|MIC_ANS_TYPE|BYLE_CMD_KWS|BYLE_TTS_APP|BYLE_TTS_ENABLE|Byle_TTS_Lib_Type|KWS_TYPE|kwsB_lib|KWS_AEC_EN|KWS_TONE_EN|fix_tone_file|FIX_KWS_LIB_NAME|Byle_Kws_Lib_Type|REDEFINE_DOWNLOAD|isd_config_redefine|Byle_Authorization_file|KwsA_SDK_API_EN|Fix_Lib_language|Fix_Lib_size/" .\abc.h > .\byle_cfg_temp.h
 del ..\music_led_board_cfg.h
del .\abc.h
del ..\byle_studio_cfg.h
del ..\board_bylestudio_cfg.h
del ..\board_config.h
del ..\tool_*_define.h


set BYLE_KWS_ASR_EN=0
set  key_type=keyB
set  kws_type=kwsA
set  find_lib_size=SIZE_L
set  find_fix_Lib_flag=0
set  IS_kwsB_Lib_flag=0 
set KWS_LIB_AUTO_MATCH_EN=0
set KWS_RES_AUTO_MATCH_EN=0
set Byle_Kws_Lib_Type=KwsA_Auto_Match_LIB
set tts_en=0
 set KwsA_SDK_to_Byle_tool_run=0
set MIC_ANS_EN=0

for /f "tokens=*" %%i in ('.\Byle_file_op.exe "/KWS_TYPE/ {print $3}" .\byle_cfg_temp.h ') do (
      set kws_type=%%i		 	  
 )

 for /f "tokens=*" %%i in ('.\Byle_file_op.exe "/Byle_Kws_Lib_language/ {print $3}" .\byle_cfg_temp.h ') do (
      set Lib_language=%%i
 )
for /f "tokens=*" %%i in ('.\Byle_file_op.exe "/MIC_ANS_TYPE/ {print $3}" .\byle_cfg_temp.h ') do (
      set MIC_ANS_EN=%%i		 	  
 )

for /f "tokens=*" %%i in ('.\Byle_file_op.exe "/BYLE_KWS_ASR_EN/ {print $3}" .\byle_cfg_temp.h ') do (
      set BYLE_KWS_ASR_EN=%%i		 	  
 )
if %MIC_ANS_EN%==MIC_ANS_A (

    for /f "tokens=*" %%i in ('.\Byle_file_op.exe "/AnsA_Lib_Type/ {print $3}" .\byle_cfg_temp.h ') do (
      set Ans_Lib=%%i	
      echo f|xcopy /y  !Ans_Lib!   lib_ansA.a 
    )
)
if %BYLE_KWS_ASR_EN%==1 (	       
    if not exist  .\kwsA_source\   md .\kwsA_source
	if exist  .\unisound\   md .\unires
	if exist  .\unisound\unires\scripts\  xcopy  .\unisound\unires\scripts\  .\unires\scripts\ /e /y /h /r /q
      if exist  .\unisound\unires\include\     xcopy  .\unisound\unires\include\  .\unires\include\ /e /y /h /r /q
	@rem if exist  .\unisound\    	rd /s /q .\unisound\
	if exist  .\unires\  SET KwsA_SDK_to_Byle_tool_run=1
       
	for /L %%i in (0,1,9) do (
    if exist  unires\scripts\tones\%%i.mp3   del unires\scripts\tones\%%i.mp3  /s /q
    )

)

if %KwsA_SDK_to_Byle_tool_run%==1 (  	
        echo  fix_tone_file==kwstone	

		del kwsA_source\tones\*.* /q
		echo  KwsA_SDK_to_Bylestudio_v1
	     KwsA_SDK_to_Bylestudio_v1.exe	   
		if not exist  kwsA_source\tones   md kwsA_source\tones
		xcopy unires\scripts\tones  kwsA_source\tones\  /e /y
       echo f|xcopy /y unires\scripts\grammar.dat  kwsA_source\keyword.dat 
        set KwsA_SDK_to_Byle_tool_run=2
		 if exist  .\unires\  rd /s /q .\unires\  
		echo use sdk kwstone.cfg

)
	

	
 for /f "tokens=*" %%i in ('.\Byle_file_op.exe "/Byle_Authorization_file/ {print $3}" .\byle_cfg_temp.h ') do (
      set key_type=%%i
	  set key_type=!key_type:~-4!
 )


 for /f "tokens=*" %%i in ('.\Byle_file_op.exe "/BYLE_TTS_ENABLE/ {print $3}" .\byle_cfg_temp.h ') do (
      set tts_en=%%i
      echo BYLE_TTS_ENABLE=!tts_en!

 )
 if %tts_en%==1 (
 for /f "tokens=*" %%i in ('.\Byle_file_op.exe "/BYLE_TTS_APP/ {print $3}" .\byle_cfg_temp.h ') do (
      set tts_api_type=%%i.a
	  echo !tts_api_type!
	  echo f|xcopy /y  ..\tts_app\bylettsapi_!tts_api_type!   ..\tts_app\bylettsapi.a 
	   for /f "tokens=*" %%i in ('.\Byle_file_op.exe "/Byle_TTS_Lib_Type/ {print $3}" .\byle_cfg_temp.h ') do (
        set tts_lib_type=%%i
	 	echo !tts_lib_type!
		echo f|xcopy /y  ..\tts_app\!tts_lib_type!   ..\tts_app\lib_tts.a 
    )
 )
 )
 for /f "tokens=*" %%i in ('.\Byle_file_op.exe "/KWS_TYPE/ {print $3}" .\byle_cfg_temp.h ') do (
      set kws_type=%%i
	  set kws_type=!kws_type:~-4!
 )
 
.\Byle_file_op.exe "/kwsB_lib/" .\byle_cfg_temp.h  | findstr "kwsB_lib" >nul &&  (
      set kws_type=kwsB		 
	  set IS_kwsB_Lib_flag=1 
	  for /f "tokens=*" %%i in ('.\Byle_file_op.exe "/KWS_TYPE/ {print $3}" .\byle_cfg_temp.h ') do (
      set kwsB_type=%%i
       echo !kwsB_type!
	   echo f|xcopy /y  byle_kws_api_kwsB*.a   byle_kws_api.a 
	    )
		
	for /f "tokens=*" %%i in ('.\Byle_file_op.exe "/FIX_KWS_LIB_NAME/ {print $3}" .\byle_cfg_temp.h ') do (
		set find_fix_Lib_name=%%i
		set find_fix_Lib_flag=1
		echo !find_fix_Lib_name!.a
		copy !find_fix_Lib_name!.a lib_!kws_type!.a
		)  		
		
		
	)	
		
  for /f "tokens=*" %%i in ('.\Byle_file_op.exe "/KWS_AEC_EN/ {print $3}" .\byle_cfg_temp.h ') do (
      set aec_lib=%%i
	
	  echo lib_!aec_lib!.a
	  copy lib_!aec_lib!.a lib_byle_aec.a
 )
 
echo !key_type!
if %IS_kwsB_Lib_flag%==0 (
for /f "tokens=*" %%i in ('.\Byle_file_op.exe "/FIX_KWS_LIB_NAME/ {print $3}" .\byle_cfg_temp.h ') do (
		set find_fix_Lib_name=%%i
		set find_fix_Lib_flag=1
		set kws_type=!find_fix_Lib_name:~0,4!
		echo fixkws=!kws_type!
		echo !find_fix_Lib_name!.a
		copy !find_fix_Lib_name!.a lib_!kws_type!.a
		)  		
)
	
	

 echo !kws_type!
 
 if %key_type%==keyB (
  echo f|xcopy /y  byle_kws_api_keyB*.a   byle_kws_api.a 
 ) else (
 echo f|xcopy /y  byle_kws_api_!kws_type!*.a   byle_kws_api.a 
)
	

echo BYLE_KWS_ASR_EN=!BYLE_KWS_ASR_EN!	

if %BYLE_KWS_ASR_EN%==0  (
	   echo BYLE_KWS_ASR off
	   echo byle sdk ok
       del .\byle_cfg_temp.h
	   exit 
)	

for /f "tokens=*" %%i in ('.\Byle_file_op.exe "/Byle_Kws_Lib_Type/ {print $3}" .\byle_cfg_temp.h ') do set Byle_Kws_Lib_Type=%%i

echo Byle_Kws_Lib_Type=!Byle_Kws_Lib_Type!

if %Byle_Kws_Lib_Type%==KwsA_Auto_Match_LIB (
  set KWS_LIB_AUTO_EN=1
  set KWS_RES_AUTO_MATCH_EN=1
  echo Auto_Match_lib
)

if %Byle_Kws_Lib_Type%==KwsA_USE_SDK_LIB (		
   set KWS_RES_AUTO_MATCH_EN=1
)
	

		set  find_lib_size=SIZE_L

set find_Lib_name=%Byle_Kws_Lib_Type%

if %KWS_RES_AUTO_MATCH_EN%==1  (	
    echo use_kws_res
   if %KwsA_SDK_to_Byle_tool_run%==0 (
   if exist  .\unisound\   md .\unires
   if exist  .\unisound\unires\scripts\ xcopy  .\unisound\unires\scripts\  .\unires\scripts\ /e /y /h /r /q
   if exist  .\unisound\unires\include\ xcopy  .\unisound\unires\include\  .\unires\include\ /e /y /h /r /q
   if exist  .\unires\  KwsA_SDK_to_Bylestudio_v1.exe	   
   if exist  .\unires\  rd /s /q .\unires\ 
   )

.\byle_prbuild_h.exe -E -dM .\kwsA_source\byle_kws_lib.h  > def.h
.\Byle_file_op.exe "/Kws_Lib_Type|Kws_Lib_size|Kws_Lib_language/" .\def.h > .\byle_kws_lib_temp.h
del def.h
for /f "tokens=*" %%i in ('.\Byle_file_op.exe "/Kws_Lib_Type/ {print $3}" .\byle_kws_lib_temp.h ') do set find_Lib_name=%%i
echo cmdtofind !find_Lib_name!
for /f "tokens=*" %%i in ('.\Byle_file_op.exe "/Kws_Lib_size/ {print $3}" .\byle_kws_lib_temp.h ') do set find_lib_size=%%i
echo lib_size=!find_lib_size!

for /f "tokens=*" %%i in ('.\Byle_file_op.exe "/Kws_Lib_language/ {print $3}" .\byle_kws_lib_temp.h ') do set Lib_language=%%i
echo lib_laguage=!Lib_language!		 
del byle_kws_lib_temp.h 
) 
		
		for /f "tokens=*" %%i in ('.\Byle_file_op.exe "/Fix_Lib_language/ {print $3}" .\byle_cfg_temp.h ') do (
		set Lib_language=%%i
		echo fixlanguage=!Lib_language!
		)
		for /f "tokens=*" %%i in ('.\Byle_file_op.exe "/Fix_Lib_size/ {print $3}" .\byle_cfg_temp.h ') do (
		set find_lib_size=%%i
		echo fixsize=!find_lib_size!
		)
		
        if %Byle_Kws_Lib_Type%==KwsA_USE_SDK_LIB (
		set find_Lib_name=KwsA_USE_SDK_LIB
		)
		
		set Lib_language=!Lib_language:~1,-1!
		echo !Lib_language!
		echo !key_type!	
   
 
	    set copy_lib_name=.\!kws_type!model\!kws_type!_!Lib_language!_!key_type!.a
	   	echo  copy !copy_lib_name!	    
	    IF EXIST !copy_lib_name! (
		copy !copy_lib_name!  lib_!kws_type!.a

        set copy_model_name=.\kwsAmodel\!find_Lib_name!_!Lib_language!_!find_lib_size!.dat
		echo !copy_model_name!

		set kwsAmodel_exist=0
		IF EXIST !copy_model_name! (
		set kwsAmodel_exist=1	
		copy !copy_model_name!  kwsmodel.dat
		) 

		if !kwsAmodel_exist!==0 (	
		echo !copy_model_name! not exit	
		set copy_model_name=.\kwsAmodel\KwsA_USE_SDK_LIB_!Lib_language!_!find_lib_size!.dat
		copy !copy_model_name!  kwsmodel.dat
		)
	      del byle_cfg_temp.h	
		exit 
		) 
	    set copy_lib_name=!find_Lib_name!_!Lib_language!_!find_lib_size!_!key_type!
		set lib_exist=0
		IF EXIST !copy_lib_name!.a (
	       set lib_exist=1	
             
	       echo copy !copy_lib_name!
		copy !copy_lib_name!.a lib_!kws_type!.a	
		)

		 if !lib_exist!==0 (
		 echo !copy_lib_name!.a not exit		
        echo copy KwsA_USE_SDK_LIB_!Lib_language!_!find_lib_size!_!key_type!.a	
		 copy KwsA_USE_SDK_LIB_!Lib_language!_!find_lib_size!_!key_type!.a lib_!kws_type!.a
		)
	
 echo byle sdk ok
 del byle_cfg_temp.h


	
