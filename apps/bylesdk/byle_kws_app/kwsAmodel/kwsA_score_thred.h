#if Byle_Kws_Lib_Type==KwsA_heater_desk_LIB

#undef KWS_CMD_SCORE_THRED
  #if Fix_Lib_size==SIZE_S
  #define KWS_CMD_SCORE_THRED       -2.03 // 根据 训练模型给的参考填写灵敏度，如果在ui自定义了灵敏度，这个值无效
  #define KWS_WAKEUP_SCORE_THRED    1.03
  #endif
   #if Fix_Lib_size==SIZE_M
  #define KWS_CMD_SCORE_THRED      -2.03
  #define KWS_WAKEUP_SCORE_THRED	  0.63
  #endif
   #if Fix_Lib_size==SIZE_L
  #define KWS_CMD_SCORE_THRED       -1.98
  #define KWS_WAKEUP_SCORE_THRED	  0.81
  #endif
   #if Fix_Lib_size==SIZE_XL
  #define KWS_CMD_SCORE_THRED       -2.03
  #define KWS_WAKEUP_SCORE_THRED	  0.89
  #endif
#endif


#if Byle_Kws_Lib_Type==KwsA_FAN_LIGHT_F1_LIB

#undef KWS_CMD_SCORE_THRED
  #if Fix_Lib_size==SIZE_S
  #define KWS_CMD_SCORE_THRED       -1.14 
  #define KWS_WAKEUP_SCORE_THRED    1.5
  #endif
   #if Fix_Lib_size==SIZE_M
  #define KWS_CMD_SCORE_THRED      -1.01
  #define KWS_WAKEUP_SCORE_THRED	  1.34
  #endif
   #if Fix_Lib_size==SIZE_L
  #define KWS_CMD_SCORE_THRED       -0.85
  #define KWS_WAKEUP_SCORE_THRED	  1.37
  #endif
   #if Fix_Lib_size==SIZE_XL
  #define KWS_CMD_SCORE_THRED       -0.73
  #define KWS_WAKEUP_SCORE_THRED	  1.54
  #endif
#endif



#if Byle_Kws_Lib_Type==KwsA_induction_cooker_LIB


   #if Fix_Lib_size==SIZE_XL
  #define KWS_CMD_SCORE_THRED         -0.68
  #define KWS_WAKEUP_SCORE_THRED	 -1.85
  #endif
#endif


#if Byle_Kws_Lib_Type==KwsA_teabar_LIB

 #if Fix_Lib_size==SIZE_L
#define KWS_CMD_SCORE_THRED 		-2.5
#define KWS_WAKEUP_SCORE_THRED	   -0.15
#endif

   #if Fix_Lib_size==SIZE_XL
  #define KWS_CMD_SCORE_THRED         -2.45
  #define KWS_WAKEUP_SCORE_THRED	 -0.33
  #endif
#endif



#if Byle_Kws_Lib_Type==KwsA_cooker_hood_LIB

 #if Fix_Lib_size==SIZE_L
#define KWS_CMD_SCORE_THRED 		-1.13
#define KWS_WAKEUP_SCORE_THRED	   -1.43
#endif

   #if Fix_Lib_size==SIZE_XL
  #define KWS_CMD_SCORE_THRED         -1.25
  #define KWS_WAKEUP_SCORE_THRED	 -1.89
  #endif
#endif


