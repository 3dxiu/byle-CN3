#include "app_config.h"
#include "system/includes.h"
#include "cpu.h"
#include "app_task.h"
#include "app_main.h"
#include "key_event_deal.h"
#include "btstack/avctp_user.h"
#include "common/app_common.h"
#include "asm/uart_dev.h"
#include "gpio.h"
#include "event.h"
#include "byle_include.h"

led_rgb_parameter Ledparameter;
spi_rgb_parameter spiLedparameter;

user_global_info_t MyContrl;

user_global_var_t gVar;
/*----------------------------------------------------------------------------*/
/**@brief	保存信息到fm_buf
   @param
   @return
   @note  void fm_save_info()
*/
/*----------------------------------------------------------------------------*/
void my_user_save_info(void)
{
    puts("my_user_save_info\n");
    syscfg_write(VM_MY_INFO, &MyContrl, sizeof(user_global_info_t));
}

/*----------------------------------------------------------------------------*/
/**@brief	从vm读取信息
   @param
   @return
   @note  void fm_read_info()
*/
/*----------------------------------------------------------------------------*/
void my_user_read_info(void)
{
    int ret = 0;
    ret = syscfg_read(VM_MY_INFO, &MyContrl, sizeof(user_global_info_t));
    if (ret != sizeof(user_global_info_t)) {
        puts("my_user_read_info is null\n");
        memset(&MyContrl, 0x00, sizeof(user_global_info_t));
    }

    if (MyContrl.data_check != 0x55) {
        printf("----MyContrl reset data \n");
        MyContrl.data_check = 0x55;
        MyContrl.eq_mode = 0;
        MyContrl.eq_point_gain[0] = POINT_MAX_GAIN / 2;
        MyContrl.eq_point_gain[1] = POINT_MAX_GAIN / 2;
        MyContrl.eq_point_gain[2] = POINT_MAX_GAIN / 2;
        MyContrl.eq_point_gain[3] = POINT_MAX_GAIN / 2;
        MyContrl.eq_point_gain[4] = POINT_MAX_GAIN / 2;

        MyContrl.vioce_off = 0;
        MyContrl.eq_status = 0;

        MyContrl.bass = BASS_MAX_VOL / 2;
        MyContrl.treble = TREBLE_MAX_VOL / 2;

		#if BYLE_KWS_SWITCH_EN
        MyContrl.user_name_index = 0;
        MyContrl.power_on_led = 0;
		#endif
    }
    puts("my_user_read_info\n");
}

void user_io_init(void)
{
    gVar.user_power_off = 0;

#ifdef STEP_UP_KEY_PORT

#ifdef CHARGE_DET_IO
    gpio_direction_input(CHARGE_DET_IO);
    gpio_set_pull_down(CHARGE_DET_IO, 1);
    gpio_set_pull_up(CHARGE_DET_IO, 0);
    gpio_set_die(CHARGE_DET_IO, 1);

#endif
#endif

    audio_pa_io_init();

#ifdef BYLE_KWS_SWITCH
    byle_switch_gpio_init();
#endif

#if WY_LED
    wyLedPortInt();

#endif

#ifdef AC_ZERO_ADJ_LED
    ac_zero_Led_ioInt();
#endif

#if MUSIC_LED
    MusicLedPortInt();
#endif

#ifdef USE_SPI_DRIVE_RGBLED
#if defined(ENABLE_WY_PWM_WHEN_SPISYS)
    sLedPortInt();
#endif
#endif

#ifdef PLAY_LED_PORT
    PLAY_LED_OFF();
#endif

#ifdef POWER_ON_PORT
    POWER_ON();
#endif

#ifdef POWER_ON_PORT
#ifdef EX_MOS_ON_OFF
#ifdef LONG_KEY_POWER
    POWER_OFF();
#else
    POWER_ON();
#endif
#endif
#endif

#ifdef FAN_MOTOR
    fan_motor_io_off();

#endif

#ifdef BEEP_IO
    gpio_set_die(BEEP_IO, 0);
    gpio_set_direction(BEEP_IO, 0);
    gpio_set_pull_up(BEEP_IO, 0);
    gpio_set_pull_down(BEEP_IO, 1);
    gpio_direction_output(BEEP_IO, 0);
#endif

#if TCFG_AUDIO_DAC_CONNECT_MODE == DAC_OUTPUT_MONO_R && TCFG_AUDIO_ADC_ENABLE
    gpio_set_die(IO_PORTB_06, 0);
    gpio_set_dieh(IO_PORTB_06, 0);
    gpio_set_direction(IO_PORTB_06, 1);
    gpio_set_pull_up(IO_PORTB_06, 0);
    gpio_set_pull_down(IO_PORTB_06, 0);
    gpio_set_die(IO_PORTB_07, 0);
    gpio_set_dieh(IO_PORTB_07, 0);
    gpio_set_direction(IO_PORTB_07, 1);
    gpio_set_pull_up(IO_PORTB_07, 0);
    gpio_set_pull_down(IO_PORTB_07, 0);
#endif

#if TCFG_RGB_POWER_IO_EN
    gpio_set_die(TCFG_RGB_POWER_IO, 0);
    gpio_set_direction(TCFG_RGB_POWER_IO, 0);
    gpio_write(TCFG_RGB_POWER_IO, 1);
#endif

#if TCFG_SW_POWER_PORT_ENABLE
    sw_power_init();
#endif

#if TCFG_IO_CFG_AT_POWER_ON
    gpio_set_die(TCFG_POWER_ON_PORT, 0);
#if TCFG_POWER_ON_PORT_DIR == 0 || TCFG_POWER_ON_PORT_DIR == 1
    gpio_set_direction(TCFG_POWER_ON_PORT, 0);
    gpio_write(TCFG_POWER_ON_PORT, TCFG_POWER_ON_PORT_DIR);
#if TCFG_POWER_ON_PORT_DRIVER == 1
    gpio_set_hd0(TCFG_POWER_ON_PORT, 1);
#endif
#if TCFG_POWER_ON_PORT_DRIVER == 2
    gpio_set_hd(TCFG_POWER_ON_PORT, 1);
#endif
#if TCFG_POWER_ON_PORT_DRIVER == 3
    gpio_set_hd0(TCFG_POWER_ON_PORT, 1);
    gpio_set_hd(TCFG_POWER_ON_PORT, 1);
#endif
#if TCFG_POWER_ON_PORT_DRIVER == 4 && TCFG_POWER_ON_PORT == IO_PORTB_11
    sdpg_config(1);
#endif

#endif
#if TCFG_POWER_ON_PORT_DIR == 2 || TCFG_POWER_ON_PORT_DIR == 3
    gpio_set_direction(TCFG_POWER_ON_PORT, 1);
#endif
#if TCFG_POWER_ON_PORT_DIR == 3
    gpio_set_pull_up(TCFG_POWER_ON_PORT, 1);
    gpio_set_pull_down(TCFG_POWER_ON_PORT, 0);
#endif
#if TCFG_POWER_ON_PORT_DIR == 4
    gpio_set_pull_up(TCFG_POWER_ON_PORT, 0);
    gpio_set_pull_down(TCFG_POWER_ON_PORT, 1);
#endif

#endif
#if BYLE_KWS_SWITCH_EN
    byle_switch_gpio_init();
#endif

#if TOOL_KWS_CMD_ACTION_EN
    tool_kws_io_init();
#endif

    // yk：
    yk_io_init();
}

void user_io_uninit(void)
{
#if TOOL_KWS_CMD_ACTION_EN
    tool_kws_io_uninit();
#endif
#if TCFG_IO_CFG_AT_POWER_OFF

    gpio_set_die(TCFG_POWER_OFF_PORT, 0);
#if TCFG_POWER_OFF_PORT_DIR == 0 || TCFG_POWER_OFF_PORT_DIR == 1
    gpio_set_direction(TCFG_POWER_OFF_PORT, 0);
    gpio_direction_output(TCFG_POWER_OFF_PORT, TCFG_POWER_OFF_PORT_DIR);
#endif
#if TCFG_POWER_OFF_PORT_DIR == 2 || TCFG_POWER_OFF_PORT_DIR == 3
    gpio_set_direction(TCFG_POWER_OFF_PORT, 1);
#endif
#if TCFG_POWER_OFF_PORT_DIR == 3
    gpio_set_pull_up(TCFG_POWER_OFF_PORT, 1);
    gpio_set_pull_down(TCFG_POWER_OFF_PORT, 0);
#endif
#if TCFG_POWER_OFF_PORT_DIR == 4
#if TCFG_POWER_ON_PORT == IO_PORTB_11
    sdpg_config(0);
#endif
    gpio_set_pull_up(TCFG_POWER_OFF_PORT, 0);
    gpio_set_pull_down(TCFG_POWER_OFF_PORT, 1);
#endif

#endif

#if (TCFG_SD0_ENABLE || TCFG_SD1_ENABLE) || defined(EN_SD_POWER)
    sdpg_config(0);
#endif

#if TCFG_RGB_POWER_IO_EN
    gpio_set_die(TCFG_RGB_POWER_IO, 0);
    gpio_set_direction(TCFG_RGB_POWER_IO, 1);
    gpio_set_pull_up(TCFG_POWER_ON_PORT, 0);
    gpio_set_pull_down(TCFG_POWER_ON_PORT, 1);
#endif
#ifdef MUTE_PORT
    PA_MUTE();
#endif

#ifdef POWER_ON_PORT
    POWER_OFF();
#endif

    // yk：
    yk_io_deinit();
}

#if USER_PC_UPDATA_EN
void delay_check_pc_mode(void)
{
    printf("delay_check_pc_updata_check \n");

    app_task_switch_to(APP_PC_TASK);
}
#endif

void uer_dev_int_after_mode_int(void)
{
#ifdef ENABLE_A7169
    A7169_int();
#endif

#if TCFG_SLIDE_KEY_ENABLE
    sys_timeout_add(NULL, slidekey_update, 200);
#endif

#if USER_PC_UPDATA_EN
    sys_hi_timeout_add(NULL, delay_check_pc_mode, 5000);
#endif

#ifdef BYLE_RADAR
    user_radar_int();
#endif

#if BYLE_TTS_ENABLE
    bye_tts_int();
#endif

#ifdef KWS_AEC_EN
    kwsinitAec();
#endif

#ifdef BYLE_KWS_ASR
    byle_kws_app();
#endif

#ifdef BYLE_CMD_KWS
    byle_cmd_kws_app();
#endif

#ifdef MIC_AUDIO_SPECTRUM
    mic_spectrum_dec_open();
#endif

#if defined(ENABLE_GET_MIC_ENERGY) && !defined(BYLE_KWS_ASR)
    byle_audio_adc_mic_demo(16000);
#endif
}

void user_power_on_init(void)
{
    my_user_read_info();
    user_enable_auto_mute();
    byle_cmd_lib_int();

#if BYLE_UATR_ENABLE
    byle_uart_init();
#endif

#if BYLE_IR_EMITTER_ENABLE
    ir_emitter_init();
#endif

#if MUSIC_LED
    MusicLedCtlInt();
#endif

#if WY_LED
    wyLedCtlInt();
#endif

#ifdef AC_ZERO_ADJ_LED
    ac_zero_adj_LedCtlInt();
#endif

#ifdef USE_SPI_DRIVE_RGBLED
    spileds_init();
#endif

#ifdef FAN_MOTOR
    fan_motor_int();
#endif

#if SW_RTC_CLK_EN
    init_rtc_time();
#endif

#if TCFG_LRC_LYRICS_ENABLE
    lyrics_app_init();
#endif

#ifdef AEC_UATR_ENABLE
    aec_uart_init();
#endif

#ifdef SHAKE_DET_PORT
    shake_det_int();
#endif

#ifdef BYLE_KWS_SWITCH
    byle_switch_power_on();
#endif

	// yk:自定义上电初始化(放在byle_kws_app()之前)
    yk_power_on_init();

#if TCFG_APP_BT_EN == 0
#if TCFG_USER_BLE_ENABLE
    btstack_init();
    bt_ble_init();
#endif
    uer_dev_int_after_mode_int();
#endif

#if EN_HEATUP_MASSAGE_FUNCTION
    user_thermal_sensor_timer_init();
#endif

}

void MyPowerOffHandle(void)
{
    gVar.user_power_off = 1;

#ifdef STEP_UP_KEY_PORT
    step_up_off();
#endif

#ifdef POWER_ON_PORT
    POWER_OFF();
#endif

#ifdef EN_MIC_BIAS_IO_PORT
    MIC_BIAS_POWER(0);
#endif

#ifdef MUSIC_LED
    led_on_off(0);
#endif
#if EN_HEATUP_MASSAGE_FUNCTION
    Thermal_IO_off();
#endif

#ifdef USE_SPI_DRIVE_RGBLED
    spiled_onoff_set(0);
#endif

#ifdef PLAY_LED_PORT
    PLAY_LED_OFF();
#endif

#ifdef FAN_MOTOR
    fan_motor_io_off();
#endif

#ifdef BYLE_KWS_ASR
    byle_kws_app_exit();
#endif

    user_mute(0xffff);

    user_exist_bt();
}

void MyPowerOnHandle(void)
{
    gVar.user_power_off = 0;
    gVar.charge_discharge_wakeup = 0;

    printf("MyPowerOnHandle\n");
#ifdef POWER_ON_PORT
    POWER_ON();
#endif

#ifdef BYLE_KWS_ASR
    byle_kws_app_restart();
#endif
#ifdef MUSIC_LED
    led_power_on();
#endif

#ifdef USE_SPI_DRIVE_RGBLED
    spiled_onoff_set(1);
#endif

#ifdef PLAY_LED_PORT
    PLAY_LED_ON();
#endif
    user_resume_bt();

    // app_task_switch_prev();//; app_task_switch_to(APP_BT_TASK);
}

int MyUserMsgProccess(int Msg, int value)
{
    int ProccessMsg = (Msg);

#if MUSIC_LED
    MusicLEDMsgProccess(Msg);
#endif
#if WY_LED
    wyLEDMsgProccess(Msg);
#endif
#ifdef AC_ZERO_ADJ_LED
    AC_zero_det_led_MsgProccess(Msg);
#endif
#ifdef USE_SPI_DRIVE_RGBLED
    spiLedMsgProccess(Msg);
#endif
#ifdef FAN_MOTOR
    FanMotorMsgProccess(Msg);
#endif
#if BYLE_IR_EMITTER_ENABLE
    iremitterMsgProccess(Msg);
#endif
#ifdef BYLE_KWS_ASR
    byle_kws_app_msg(Msg);
#endif
#ifdef KWS_AEC_EN
    byle_aec_msg(Msg, value);
#endif
#ifdef BYLE_CMD_KWS
    byle_cmd_kws_msg(Msg, value);
#endif
#ifdef BYLE_AUDIO_DEC
    byle_audio_dec_msg(Msg, value);
#endif
#ifdef BYLE_KWS_SWITCH
    byle_switch_MsgProccess(Msg);
#endif
#ifdef SHAKE_DET_PORT
    shake_msg(Msg, value);
#endif
#if TCFG_LRC_LYRICS_ENABLE
    lyrics_msg(Msg, value);
#endif
#if EN_HEATUP_MASSAGE_FUNCTION
    thermalMsgProcess(Msg);
#endif
    return ProccessMsg;
}
