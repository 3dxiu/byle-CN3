/**
 *   @file  mmw_ctrl.h
 *
 *   @brief
 *      Header file of the Millimeter Wave Controller.
 *
 *  \par
 *  NOTE:
 *      (C) Copyright 2022 Possumic, Inc.
 *
 */
#ifndef MMW_CTRL_H
#define MMW_CTRL_H

/* Include Files */
#include "mmw_os_api.h"

#ifdef __cplusplus
extern "C" {
#endif

/************************ Internal declaration **********************/
int mmw_sensor_stop(void);
int mmw_sensor_reset(void);

/**************************************************************************
 ************************ MMW Interfaces Definitions **********************
 **************************************************************************/

 /**
 * @brief MMWave error code definition.
 *
 * Zero on success or error code otherwise.
 */
#define MMW_ERR_CODE_SUCCESS			0
#define MMW_ERR_CODE_UNSUPPORT			1
#define MMW_ERR_CODE_INVALID_PARAM		2
#define MMW_ERR_CODE_NOT_READY			3
#define MMW_ERR_CODE_RUNNING			4
#define MMW_ERR_CODE_TIMEOUT			5

/**
 * @brief Initialize MMWave Radar Controller.
 *
 * @note The lowest power consumption would be ref_msi True and pll_lc True, but
 *       the pll_lc only False for now.
 *       The initialization would take a few time about 1~2 seconds.
 *
 * @param ref_msi Reference clock selection between MSI and DCXO. Ture for MSI.
 * @param pll_lc Selection of pll clock source between DCXO and Self-osc. DCXO
 *               only for now which is False.
 *
 * @return MMWave error code (defined MMW_ERR_CODE_*), Zero on success.
 */
int mmw_ctrl_open(bool ref_msi, bool pll_lc);

/**
 * @brief Deinitialize MMWave Radar Controller.
 *
 * @note The parameters had set will lost after close. Please set again.
 *
 * @return MMWave error code (defined MMW_ERR_CODE_*), Zero on success.
 */
int mmw_ctrl_close(void);

/**
 * @brief Enable MMWave Radar Controller to start working.
 *
 * @return MMWave error code (defined MMW_ERR_CODE_*), Zero on success.
 */
int mmw_ctrl_start(void);

/**
 * @brief Disable MMWave Radar Controller to stop working.
 *
 * @return MMWave error code (defined MMW_ERR_CODE_*), Zero on success.
 */
static inline int mmw_ctrl_stop(void)
{
	return mmw_sensor_stop();
}

/**
 * @brief Reset MMWave Radar Controller.
 *
 * Reset the parameters had set and the states in controller.
 *
 * @note The differece with mmw_ctrl_close and mmw_ctrl_open is the hardware
 *       power kept.
 *
 * @return MMWave error code (defined MMW_ERR_CODE_*), Zero on success.
 */
static inline int mmw_ctrl_reset(void)
{
	return mmw_sensor_reset();
}

/**
 * @brief Get MMWave Radar Controller version infomation.
 *
 * @param version Pointer of 32bit version.
 *                | high <--       32bit       --> low |
 *                |   8bit   | 7bit  |  7bit   | 10bit |
 *                | For chip | Major | Project | Patch |
 * @param build Pointer of firmware building version.
 *
 * @return Pointer of MMWave version in string.
 */
char *mmw_version(uint32_t *version, uint32_t *build);

/**
 * @brief MMWave Radar Controller states.
 */
#define MMW_STATE_POWER_DOWN		0
#define MMW_STATE_ACTIVE			1
#define MMW_STATE_SLEEP				2
#define MMW_STATE_RUNNING			3

/**
 * @brief Get MMWave Radar Controller State.
 *
 * @param frame_sent Pointer of numbers of frames had sent.
 *
 * @return MMWave Radar Controller states (defined MMW_STATE_*).
 */
int mmw_state(uint32_t *frame_sent);

/**
 * @brief MMWave Radar Controller lowpower mode.
 */
#define MMW_LOW_POWER_MODE_DISABLE		0
#define MMW_LOW_POWER_MODE_AUTO			1

/**
 * @brief MMWave Radar Controller enable lowpower auto mode.
 *
 * @return MMWave error code (defined MMW_ERR_CODE_*), Zero on success.
 */
int mmw_ctrl_low_power(void);

/**
 * @brief MMWave Radar Controller disable lowpower mode and wakeup.
 *
 * @return MMWave error code (defined MMW_ERR_CODE_*), Zero on success.
 */
int mmw_ctrl_wake_up(void);

/**
 * @brief Get MMWave Radar Controller lowpower mode.
 *
 * @return MMWave Radar Controller lowpower mode (defined
 *         MMW_LOW_POWER_MODE_*).
 */
uint8_t mmw_low_power_get(void);

/**
 * @brief Get MMWave Radar Controller PM lock state for force mode.
 *
 * @return MMWave Zero on unlock, otherwise lock.
 */
uint32_t mmw_pm_lock_get(void);

/**
 * @brief MMWave Radar Controller MIMO mode.
 */
#define MMW_MIMO_1T1R			0
#define MMW_MIMO_1T3R			1
#define MMW_MIMO_2T3R			2

/**
 * @brief MMWave Radar Controller Hardware Accelerator(HWA) mode.
 *
 * Hardware Accelerator for 1D/2D FFT with datacube of IF signal.
 *
 * @note mmw_fft_range can not be used to get 1dfft data if MMW_WORK_MODE_2DFFT
 *       is seleted.
 */
#define MMW_WORK_MODE_1DFFT		1
#define MMW_WORK_MODE_2DFFT		2

/**
 * @brief Configure the MIMO mode and HWA mode.
 *
 * @note 1. mmw_fft_range can not be used to get 1dfft data if
 *          MMW_WORK_MODE_2DFFT is seleted.
 *       2. Point cloud only support MMW_WORK_MODE_2DFFT for now.
 *       3. Point cloud only support Lambda/2 between RXs and virtual RXs, for
 *          example, MRS6230-E3325 point cloud mode is only supported with
 *          2T3R, but MRS6130-E1817 is supported with 1T3R and 2T3R.
 *
 * @param txrx_mode MMWave Radar Controller MIMO mode(defined MMW_MIMO_*).
 * @param work_mode MMWave Radar Controller HWA mode (defined MMW_WORK_MODE_*).
 *
 * @return MMWave error code (defined MMW_ERR_CODE_*), Zero on success.
 */
int mmw_mode_cfg(uint8_t txrx_mode, uint8_t work_mode);

/**
 * @brief Get MIMO mode and HWA mode configurations .
 *
 * @param txrx_mode Pointer of MMWave Radar Controller MIMO mode(defined
 *                  MMW_MIMO_*).
 * @param work_mode Pointer of MMWave Radar Controller HWA mode(defined
 *                  MMW_WORK_MODE_*).
 *
 * @return MMWave error code (defined MMW_ERR_CODE_*), Zero on success.
 */
int mmw_mode_get(uint8_t *txrx_mode, uint8_t *work_mode);

/**
 * @brief Set chirp start frequency and max frequency.
 *
 * Set the chirp frequency limited range. Chirp will start from the start
 * frequency but not end to the max frequency. The end frequency is auto set by
 * other settings. There's a sure that the end frequency never over than the
 * max frequency.
 *
 * @note The chirp end frequency is not the max frequency set in here, but it
 *       is never larger than the max frequency.
 *
 * @param start The chirp start frequency.
 * @param max The chirp max frequency.
 *
 * @return MMWave error code (defined MMW_ERR_CODE_*), Zero on success.
 */
int mmw_freq_cfg(uint32_t start, uint32_t max);

/**
 * @brief Get chirp start frequency and max frequency.
 *
 * @param start The chirp start frequency.
 * @param max The chirp max frequency.
 *
 * @return MMWave error code (defined MMW_ERR_CODE_*), Zero on success.
 */
int mmw_freq_get(uint32_t *start, uint32_t *max);

/**
 * @brief Set the range parameters about the max detected range and the range
 *        resolution.
 *
 * @note (range_mm / resol_mm) should not over than 1024.
 *
 * @param range_mm The max detected range in millimeter.
 * @param resol_mm The range resolution in millimeter.
 *
 * @return MMWave error code (defined MMW_ERR_CODE_*), Zero on success.
 */
int mmw_range_cfg (uint32_t range_mm, uint32_t resol_mm);

/**
 * @brief Get the range parameters about the max detected range and the range
 *        resolution.
 *
 * @param range_mm The pointer of max detected range in millimeter.
 * @param resol_mm The pointer of range resolution in millimeter.
 *
 * @return MMWave error code (defined MMW_ERR_CODE_*), Zero on success.
 */
int mmw_range_get (uint32_t *range_mm, uint32_t *resol_mm);

/**
 * @brief Set the velocity parameters about the max detected velocity and the
 *        velocity resolution.
 *
 * @note (2 * velocity_mm / veloc_resol) should not over than 1024.
 *
 * @param velocity_mm The max detected velocity in millimeter per second.
 * @param veloc_resol The velocity resolution in millimeter per second.
 *
 * @return MMWave error code (defined MMW_ERR_CODE_*), Zero on success.
 */
int mmw_velocity_cfg (uint32_t velocity_mm, uint32_t veloc_resol);

/**
 * @brief Get the velocity parameters about the max detected velocity and the
 *        velocity resolution.
 *
 * @param velocity_mm The pointer of max detected velocity in millimeter per
 *                    second.
 * @param veloc_resol The pointer of velocity resolution in millimeter per
 *                    second.
 *
 * @return MMWave error code (defined MMW_ERR_CODE_*), Zero on success.
 */
int mmw_velocity_get (uint32_t *velocity_mm, uint32_t *veloc_resol);

/**
 * @brief Set the frame sending period and number of frames to send.
 *
 * @param period_ms Frame sending period in millisecond.
 * @param frame_num Number of frames to send. 0 is a special number, it is as
 *                  same as Never Stop Sending.
 *
 * @return MMWave error code (defined MMW_ERR_CODE_*), Zero on success.
 */
int mmw_frame_cfg(uint32_t period_ms,  uint32_t frame_num);

/**
 * @brief Get the frame sending period and number of frames to send.
 *
 * @param period_ms The pointer of Frame sending period in millisecond.
 * @param frame_num The pointer of Number of frames to send. 0 is a special
 *                  number, it is as same as Never Stop Sending.
 *
 * @return MMWave error code (defined MMW_ERR_CODE_*), Zero on success.
 */
int mmw_frame_get(uint32_t *period_ms,  uint32_t *frame_num);

/**
 * @brief Set the interval period and number of intervals in a frame.
 *
 * @note Only support in MMW_WORK_MODE_1DFFT mode for now.
 *
 * @param period_us Interval sending period in microsecond in a frame.
 * @param interval_num Number of intervals in a frame.
 *
 * @return MMWave error code (defined MMW_ERR_CODE_*), Zero on success.
 */
int mmw_interval_cfg(uint32_t period_us,  uint32_t interval_num);

/**
 * @brief Get the interval period and number of intervals in a frame.
 *
 * @param period_us The pointer of interval sending period in microsecond in a
 *                  frame.
 * @param interval_num The pointer of number of intervals in a frame.
 *
 * @return MMWave error code (defined MMW_ERR_CODE_*), Zero on success.
 */
int mmw_interval_get(uint32_t *period_us,  uint32_t *interval_num);

/**
 * @brief Chirp setting structure.
 *
 * Chirp setting is auto calculated by other parameters such as the parameters
 * from mmw_range_cfg or other mmwave setting interfaces else.
 */
typedef struct {
	/**
	 * @brief Valid start frequency in MHz.
	 */
	uint32_t valid_start_MHz;

	/**
	 * @brief Valid sweep Bandwidth in MHz.
	 *
	 * The valid end frequency = valid_BW_MHz + valid_start_MHz.
	 */
	uint32_t valid_BW_MHz;

	/**
	 * @brief Sweep Bandwidth in MHz.
	 */
	uint32_t sweep_BW_MHz;

	/**
	 * @brief Chirp slope in MHz per microsecond.
	 */
	uint32_t slope_MHz_us;

	/**
	 * @brief Period of a chirp.
	 *
	 * Time of a chirp from chirp start to chirp stop.
	 *
	 */
	uint32_t period_ns;

	/**
	 * @brief ADC sample number.
	 */
	uint32_t sample_num;

	/**
	 * @brief Chirp number of a interval.
	 *
	 * Alway 1 for now.
	 */
	uint32_t burst_num;
} CHIRP_INFO;

/**
 * @brief Get chirp setting which is generated by MMWave Radar Controller.
 *
 * @param chirp_info The pointer of chirp setting.
 *
 * @return MMWave error code (defined MMW_ERR_CODE_*), Zero on success.
 */
int mmw_chirp_get(CHIRP_INFO *chirp_info);

/**
 * @brief Get range FFT and doppler FFT sample number.
 *
 * @param range_fft_num The pointer of range FFT sample number.
 * @param doppler_fft_num The pointer of doppler FFT sample number.
 *
 * @return MMWave error code (defined MMW_ERR_CODE_*), Zero on success.
 */
int mmw_fft_num_get(uint16_t *range_fft_num, uint16_t *doppler_fft_num);


/**
 * @brief Coordination for 3d point cloud.
 */
#define MMW_COORDINATE_TYPE_POLAR		0  /**< polar */
#define MMW_COORDINATE_TYPE_CART		1  /**< cartesian */

/**
 * @brief Select the coordinate for 3d point cloud.
 *
 * @param type Coordination for 3d point cloud (defined MMW_COORDINATE_TYPE_*).
 *
 * @return MMWave error code (defined MMW_ERR_CODE_*), Zero on success.
 */
int mmw_coordinate_config(uint8_t type);

/**
 * @brief Getthe coordinate type.
 *
 * @return Coordination type (defined MMW_COORDINATE_TYPE_*).
 */
uint8_t mmw_coordinate_get(void);


/**
 * @brief MMWave data type.
 */
#define MMW_DATA_TYPE_DISABLE				0
#define MMW_DATA_TYPE_1DFFT					2
#define MMW_DATA_TYPE_2DFFT					3
#define MMW_DATA_TYPE_3D_POINTS				6
#define MMW_DATA_TYPE_MOTION				10
#define MMW_DATA_TYPE_EVENT_ON_OFF			11
#define MMW_NOISE_EST_COMPLETE_EVENT		30
#define MMW_SLEEP_REQ_EVENT					31

/**
 * @typedef MMW_HANDLE
 * @brief Callback type for reporting mmwave data.
 *
 * A function of this type is given to the mmw_ctrl_callback_cfg() function
 * and will be called for mmwave data ready.
 *
 * @param mmw_data Not use for now.
 */
typedef void (*MMW_HANDLE)(void *mmw_data);

/**
 * @brief Regist data callback provided mmwave data for data ready.
 *
 * A unique callback for a data type. The callbacks might be triggered in
 * different time as soon as the data is ready.
 *
 * @note Only one callback can be registed for now.
 *
 * @param handle Callback for the int_type data type.
 * @param int_type MMWave data type (defined MMW_DATA_TYPE_*).
 *
 * @return MMWave error code (defined MMW_ERR_CODE_*), Zero on success.
 */
int mmw_ctrl_callback_cfg (MMW_HANDLE handle, uint8_t int_type);

/**
 * @brief Get the registed callback data type.
 *
 * @return MMWave data type (defined MMW_DATA_TYPE_*).
 */
uint8_t mmw_ctrl_data_type_get(void);

/**
 * @brief Get the bitmask of data type for data ready.
 *
 * The bit of data type(defined MMW_DATA_TYPE_*) will be set if data is ready.
 *
 * @return Bitmask of data type.
 */
uint32_t mmw_data_get_status(void);

/**
 * @brief register mmw wake-up event handler.
 *
 * The function is used to register the processing method of the speified data type in the wake-up event.
 *
 * @param handle Callback for the int_type data type.
 * @param int_type MMWave data type (defined MMW_DATA_TYPE_*).
 *
 * @return MMWave error code (defined MMW_ERR_CODE_*), Zero on success.
 */
int mmw_wakeup_event_callback(void *handle, uint8_t int_type);

/**
 * @brief Antenna id for TX and RX Antenna.
 *
 * @note MMW_ANT_ID_ALL is get/handle all the TX or RX.
 */
#define MMW_ANT_ID_0						0
#define MMW_ANT_ID_1						1
#define MMW_ANT_ID_2						2
#define MMW_ANT_ID_ALL						0xff

/**
 * @brief A struct type of 16bit complex data.
 */
typedef struct {
	int16_t real;
	int16_t imag;
} Complex16_RealImag;

/**
 * @brief Obtain the fft data.
 *
 * @param buffer Pointer of Complex16_RealImag data.
 * @param read_num Number of Complex16_RealImag to read. TXn_RXm has interval *
 *                 range_fft_num of Complex16_RealImag from mmw_fft_num_get().
 * @param tx_id Antenna id for TX Antenna (defined MMW_ANT_ID_*).
 * @param rx_id Antenna id for RX Antenna (defined MMW_ANT_ID_*).
 * @param offset Offset number to read start from.
 *
 * @return MMWave error code (defined MMW_ERR_CODE_*), Zero on success.
 */
int mmw_fft_data(Complex16_RealImag *buffer, uint32_t read_num,
	             uint8_t tx_id, uint8_t rx_id, uint32_t offset);

/**
 * @brief Obtain the specific fft data(bin) of specific Antennas.
 *
 * @param buffer Pointer of Complex16_RealImag datas.
 *        It should be buffer[TXs][RXs] when using MMW_ANT_ID_ALL for tx_id or rx_id.
 * @param tx_id Antenna id for TX Antenna (defined MMW_ANT_ID_*) for one Antennas,
 *        and MMW_ANT_ID_ALL for all TX Antennas.
 * @param rx_id Antenna id for RX Antenna (defined MMW_ANT_ID_*) for one Antennas,
 *        and MMW_ANT_ID_ALL for all RX Antennas.
 * @param interval_idx The index of interval in a frame.
 * @param range_idx The range bin index, that's mean the number of range fft
 *                  sample.
 *
 * @return MMWave error code (defined MMW_ERR_CODE_*), Zero on success.
 */
int mmw_fft_single_bin(Complex16_RealImag *buffer, uint8_t tx_id,
	             uint8_t rx_id, uint16_t interval_idx, uint16_t range_idx);

/**
 * @brief Obtain the (range) fft data of specific interval in a frame.
 *
 * @param buffer Pointer of Complex16_RealImag data.
 * @param read_num Number of Complex16_RealImag to read. TXn_RXm has
 *                 range_fft_num of Complex16_RealImag from mmw_fft_num_get().
 * @param tx_id Antenna id for TX Antenna (defined MMW_ANT_ID_*).
 * @param rx_id Antenna id for RX Antenna (defined MMW_ANT_ID_*).
 * @param interval_idx The index of interval in a frame.
 *
 * @return MMWave error code (defined MMW_ERR_CODE_*), Zero on success.
 */
int mmw_fft_range(Complex16_RealImag *buffer, uint16_t read_num,
	               uint8_t tx_id, uint8_t rx_id, uint16_t interval_idx);

/**
 * @brief Obtain the doppler fft data of specific range index.
 *
 * @param buffer Pointer of Complex16_RealImag data.
 * @param read_num Number of Complex16_RealImag to read. TXn_RXm has
 *                 doppler_fft_num of Complex16_RealImag from mmw_fft_num_get().
 * @param tx_id Antenna id for TX Antenna (defined MMW_ANT_ID_*).
 * @param rx_id Antenna id for RX Antenna (defined MMW_ANT_ID_*).
 * @param range_idx The index of the range bin.
 *
 * @return MMWave error code (defined MMW_ERR_CODE_*), Zero on success.
 */
int mmw_fft_doppler(Complex16_RealImag *buffer, uint16_t read_num,
	                uint8_t tx_id, uint8_t rx_id, uint16_t range_idx);


/**
 * @brief Polar coordinate system point cloud structure.
 */
typedef struct {
	int16_t range;     /**< 1LSB = 1cm */
	int16_t azim;      /**< azimuth 1LSB = 0.01 degree */
	int16_t elev;      /**< elevation 1LSB = 0.01 degree */
	int16_t vel;       /**< velocity 1LSB = 1cm/s */
	int16_t snr;       /**< 1LSB = 0.01dB */
	int16_t reserved;  /**< 1LSB = 0.01dB */
} PointCloud_Polar;

/**
 * @brief Cartesian coordinate system point cloud structure.
 */
typedef struct {
	int16_t x;         /**< 1LSB = 1cm */
	int16_t y;         /**< 1LSB = 1cm */
	int16_t z;         /**< 1LSB = 1cm */
	int16_t vel;       /**< velocity 1LSB = 1cm/s */
	int16_t snr;       /**< 1LSB = 0.01dB */
	int16_t reserved;  /**< 1LSB = 0.01dB */
} PointCloud_Cart;

/**
 * @brief Union type of coordinate system point cloud.
 */
typedef union {
	PointCloud_Polar polar;
	PointCloud_Cart  cart;
} PointCloud3D;

/**
 * @brief Get the size of point cloud in this frame.
 *
 * @return Size in byte of point cloud.
 */
int mmw_get_pointcloud_len(void);

/**
 * @brief Get the 3d point cloud data.
 *
 * @param result Vector of PointCloud3D.
 * @param buf_len Length in btye to read.
 *
 * @return MMWave error code (defined MMW_ERR_CODE_*), Zero on success.
 */
int mmw_pointcloud_3d(PointCloud3D *result, uint32_t buf_len);


/**
 * @brief On or off to Clutter removal mode.
 */
#define MMW_CLUTTER_MODE_DISABLE      0
#define MMW_CLUTTER_MODE_ENABLE       1

/**
 * @brief Set enable/disable the clutter removal mode.
 *
 * The clutter removal mode is disabled by default. It should be enabled with
 * 3d point mode.
 *
 * @param clutter_mode Enable or disable of clutter removal mode
 *        (defined MMW_CLUTTER_MODE_*).
 *
 * @return MMWave error code (defined MMW_ERR_CODE_*), Zero on success.
 */
int mmw_clutter_remove(uint8_t clutter_mode);

/**
 * @brief Get the state of clutter removal mode.
 *
 * @return Enabled or disabled of clutter removal mode(defined
 *         MMW_CLUTTER_MODE_*).
 */
int mmw_clutter_remove_get(void);


/**
 * @brief Set the CFAR parameters.
 *
 * CFAR to find useful signal for point cloud detection. Set the threshold of
 * CFAR.
 *
 * @param power The power threshold. Only the signal power over than threshold
 *              would be handled. Not support for now.
 * @param snr The delta SNR threshold. Only the delta SNR over than the
 *            threshold would be handled.
 *
 * @return MMWave error code (defined MMW_ERR_CODE_*), Zero on success.
 */
int mmw_cfar_cfg(uint32_t power, uint32_t snr);

/**
 * @brief Get the CFAR parameters.

 * @param power The pointer of power threshold.
 * @param snr The pointer of delta SNR threshold.
 *
 * @return MMWave error code (defined MMW_ERR_CODE_*), Zero on success.
 */
int mmw_cfar_get(uint32_t *power, uint32_t *snr);


/**
 * @brief Start output the single tone.
 *
 * Output the single tone of specific tx channel for RF performence analysis.
 * It can be used after mmw_open().
 *
 * @param tx_id Antenna id for TX Antenna (defined MMW_ANT_ID_*).
 * @param freq_MHz The frequence of single tone.
 *
 * @return MMWave error code (defined MMW_ERR_CODE_*), Zero on success.
 */
int mmw_single_tone_start(uint8_t tx_id, uint32_t freq_MHz);

/**
 * @brief Stop the single tone.
 *
 * @return MMWave error code (defined MMW_ERR_CODE_*), Zero on success.
 */
int mmw_single_tone_stop (void);


/**
 * @brief Type of upload data to the RadarAnanlysisTool.
 */
#define GUI_DATA_TYPE_CUBE		   	 	0
#define GUI_DATA_TYPE_POINTS			4
#define GUI_DATA_TYPE_DISABLE			0xff

/**
 * @brief Upload data to RadarAnalysisTool with another UART.
 *
 * @param data_type The type of data to upload (defined GUI_DATA_TYPE_*).
 * @param pkt_len Max length of a packet to upload. It should never larger than
 *                4095.
 * @param frame_num Number of frame to upload.
 *
 * @return MMWave error code (defined MMW_ERR_CODE_*), Zero on success.
 */
int mmw_report_gui(uint8_t data_type, int pkt_len, uint32_t frame_num);


/**
 * @brief Maximum Baudrate of UART to upload data to RadarAnalysisTool.
 */
#define REPORT_BAUDRATE_MAX				2000000
/**
 * @brief Minimum Baudrate of UART to upload data to RadarAnalysisTool.
 */
#define REPORT_BAUDRATE_MIN				9600

/**
 * @brief Set Baudrate of UART to upload data to RadarAnalysisTool.
 *
 * @param baudrate Baudrate of UART to upload data to RadarAnalysisTool.
 *
 * @return MMWave error code (defined MMW_ERR_CODE_*), Zero on success.
 */
int mmw_report_baudrate(uint32_t baudrate);

int mmw_os_regist(const struct mmw_radar_os_iface *p);

int mmw_resume(uint8_t level);

int mmw_suspend(void);

/**
 * @brief Start noise estimation with current mmw parameters set.
 *
 * @note 1. The Noise should be estimated again with Difference mmw parameters.
 *          The Noise is same with the same mmw parameters, more specificly,
 *          is same with the same chirp shape.
 *       2. The Noise is only one saved. Noise data will be overwrited if
 *          estimate again.
 *       3. The Noise is used to calculate SNR. So it must be used with 3d
 *          points mode and the SNR is needed.
 *
 * @return MMWave error code (defined MMW_ERR_CODE_*), Zero on success.
 */
int mmw_noise_estimation(void);

/**
 * @brief Get the noise estimation result in dB(Q4).
 *
 * @param buffer Buffer to obtain noise estimation result.
 * @param range_idx The range bin index of the noise estimation result start
 *                  from.
 * @param num The number of the noise estimation result to obtain
 *
 * @return MMWave error code (defined MMW_ERR_CODE_*), Zero on success.
 */

int mmw_noisefloor_get(uint16_t *buffer, uint16_t range_idx, int num);

/**
 * @brief Enable or disable the debug uart of MMW.
 *
 * @param enable True for enable debug uart and False for disable.
 *
 * @return MMWave error code (defined MMW_ERR_CODE_*), Zero on success.
 */

int mmw_enable_dbg_usart(uint8_t enable);

#ifdef __cplusplus
}
#endif

#endif /* MMW_CTRL_H */
