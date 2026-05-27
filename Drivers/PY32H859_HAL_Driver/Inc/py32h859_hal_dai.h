/**
 ******************************************************************************
 * @file    py32h859_hal_dai.h
 * @author  MCD Application Team
 * @brief   Header file of DAI HAL module.
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2025 Puya Semiconductor Co.  
 * All rights reserved.
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 *
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __PY32H859_HAL_DAI_H__
#define __PY32H859_HAL_DAI_H__

#ifdef __cplusplus
extern "C"
{
#endif

/* Includes ------------------------------------------------------------------*/
#include "py32h859_hal_def.h"

#if defined(DAI)

  /** @addtogroup PY32F53x_HAL_Driver
   * @{
   */

  /** @addtogroup DAI
   * @{
   */

  /** @addtogroup DAI_Exported_Types DAI Exported Types
   * @{
   */

  /**
   * @brief  DAI state enumeration
   */
  typedef enum
  {
    HAL_DAI_STATE_RESET = 0x00U,   /*!< DAI not yet initialized or disabled */
    HAL_DAI_STATE_READY = 0x01U,   /*!< DAI initialized and ready for use   */
    HAL_DAI_STATE_BUSY = 0x02U,    /*!< DAI is running (transfer ongoing)   */
  } HAL_DAI_StateTypeDef;

  /**
   * @}
   */

/* Exported constants --------------------------------------------------------*/
/** @defgroup DAI_Exported_Constants DAI Exported Constants
 * @{
 */

/** @defgroup DAI_Error_Code DAI Error Code
 * @{
 */
#define HAL_DAI_ERROR_NONE             0x00000000U /*!< No error                    */
#define HAL_DAI_ERROR_OVR              0x00000001U /*!< Overrun error               */
#define HAL_DAI_ERROR_UDR              0x00000002U /*!< Underrun error              */
#define HAL_DAI_ERROR_CNREADY          0x00000010U /*!< Codec not ready             */
#define HAL_DAI_ERROR_WCKCFG           0x00000020U /*!< Wrong clock configuration   */
#define HAL_DAI_ERROR_TIMEOUT          0x00000040U /*!< Timeout error               */
#define HAL_DAI_ERROR_DMA              0x00000080U /*!< DMA error                   */
#define HAL_DAI_ERROR_WRONGPARAM       0x00000200U /*!< Wrong parameter             */
#if (USE_HAL_DAI_REGISTER_CALLBACKS == 1)
#define HAL_DAI_ERROR_INVALID_CALLBACK 0x00000100U /*!< Invalid callback error      */
#endif /* USE_HAL_DAI_REGISTER_CALLBACKS */
/**
 * @}
 */


/** @defgroup DAI_Master_Clock DAI Master Clock
 * @{
 */
#define DAI_MCK_12MHZ  ((uint32_t)0x00000000U)                                             /*!< 12 MHz */
#define DAI_MCK_13MHZ  ((uint32_t)DAI_MCKCR_MCKSEL_1)                                      /*!< 13 MHz */
#define DAI_MCK_MASK   ((uint32_t)(DAI_MCKCR_MCKSEL_2 | DAI_MCKCR_MCKSEL_1 | DAI_MCKCR_MCKSEL_0))
/**
 * @}
 */

/** @defgroup DAI_Audio_Interface DAI Audio Interface
 * @{
 */
#define DAI_AUDIOINTF_PARALLEL_RAM   ((uint32_t)0x00000000U)                              /*!< Parallel RAM */
#define DAI_AUDIOINTF_SERIAL_PAD_IIS ((uint32_t)(DAI_AIFCR_IFSEL_1 | DAI_AIFCR_IFSEL_0)) /*!< Serial PAD */
#define DAI_AUDIOINTF_SERIAL_DAC     ((uint32_t)DAI_CFGR_OUTEN)                          /*!< Serial DAC  */

/**
 * @brief DAI audio interface selection
 */
typedef enum
{
  DAI_AUDIOINTF_PARALLEL_RAM_MODE = 0U, /*!< Parallel RAM interface  */
  DAI_AUDIOINTF_SERIAL_PAD_MODE = 1U,   /*!< Serial PAD interface    */
  DAI_AUDIOINTF_SERIAL_DAC_MODE = 2U    /*!< Serial DAC interface    */
} HAL_DAI_AudioInterface_e;
/**
 * @}
 */

/** @defgroup DAI_PDM_OverSampling DAI PDM OverSampling Rate
 * @{
 */
#define DAI_PDM_OVERSAMPLERATE_4X   ((uint32_t)(DAI_RTSR_RTSEL_1 | DAI_RTSR_RTSEL_0))  /*!< 4x  */
#define DAI_PDM_OVERSAMPLERATE_12X  ((uint32_t)(DAI_RTSR_RTSEL_3 | DAI_RTSR_RTSEL_1 | DAI_RTSR_RTSEL_0)) /*!< 12x */
#define DAI_PDM_OVERSAMPLERATE_16X  ((uint32_t)(DAI_RTSR_RTSEL_3 | DAI_RTSR_RTSEL_2 | DAI_RTSR_RTSEL_1 | DAI_RTSR_RTSEL_0)) /*!< 16x */
#define DAI_PDM_OVERSAMPLERATE_MASK ((uint32_t)(DAI_RTSR_RTSEL_4 | DAI_RTSR_RTSEL_3 | DAI_RTSR_RTSEL_2 | DAI_RTSR_RTSEL_1 | DAI_RTSR_RTSEL_0))
/**
 * @}
 */

/** @defgroup DAI_Audio_Frequency DAI Audio Frequency
 * @{
 */
#define DAI_AUDIO_FREQUENCY_8K    ((uint32_t)0x00000000U)                                    /*!< 8 kHz   */
#define DAI_AUDIO_FREQUENCY_11K   ((uint32_t)DAI_FSR_SRSEL_0)                                /*!< 11 kHz  */
#define DAI_AUDIO_FREQUENCY_12K   ((uint32_t)DAI_FSR_SRSEL_1)                                /*!< 12 kHz  */
#define DAI_AUDIO_FREQUENCY_16K   ((uint32_t)(DAI_FSR_SRSEL_1 | DAI_FSR_SRSEL_0))            /*!< 16 kHz  */
#define DAI_AUDIO_FREQUENCY_22K   ((uint32_t)(DAI_FSR_SRSEL_2))                              /*!< 22 kHz  */
#define DAI_AUDIO_FREQUENCY_24K   ((uint32_t)(DAI_FSR_SRSEL_2 | DAI_FSR_SRSEL_0))            /*!< 24 kHz  */
#define DAI_AUDIO_FREQUENCY_32K   ((uint32_t)(DAI_FSR_SRSEL_2 | DAI_FSR_SRSEL_1))            /*!< 32 kHz  */
#define DAI_AUDIO_FREQUENCY_44K   ((uint32_t)(DAI_FSR_SRSEL_2 | DAI_FSR_SRSEL_1 | DAI_FSR_SRSEL_0)) /*!< 44 kHz  */
#define DAI_AUDIO_FREQUENCY_48K   ((uint32_t)(DAI_FSR_SRSEL_3))                              /*!< 48 kHz  */
#define DAI_AUDIO_FREQUENCY_88K   ((uint32_t)(DAI_FSR_SRSEL_3 | DAI_FSR_SRSEL_0))            /*!< 88 kHz  */
#define DAI_AUDIO_FREQUENCY_96K   ((uint32_t)(DAI_FSR_SRSEL_3 | DAI_FSR_SRSEL_1))            /*!< 96 kHz  */
#define DAI_AUDIO_FREQUENCY_176K  ((uint32_t)(DAI_FSR_SRSEL_3 | DAI_FSR_SRSEL_1 | DAI_FSR_SRSEL_0)) /*!< 176 kHz */
#define DAI_AUDIO_FREQUENCY_192K  ((uint32_t)(DAI_FSR_SRSEL_3 | DAI_FSR_SRSEL_2))            /*!< 192 kHz */
#define DAI_AUDIO_FREQUENCY_MASK  ((uint32_t)(DAI_FSR_SRSEL_3 | DAI_FSR_SRSEL_2 | DAI_FSR_SRSEL_1 | DAI_FSR_SRSEL_0))
/**
 * @}
 */

/** @defgroup DAI_Data_Size DAI Data Size
 * @{
 */
#define DAI_DATASIZE_16BIT ((uint32_t)0x00000000U)                               /*!< 16-bit */
#define DAI_DATASIZE_18BIT ((uint32_t)DAI_AIFCR_WLEN_0)                          /*!< 18-bit */
#define DAI_DATASIZE_20BIT ((uint32_t)DAI_AIFCR_WLEN_1)                          /*!< 20-bit */
#define DAI_DATASIZE_24BIT ((uint32_t)(DAI_AIFCR_WLEN_1 | DAI_AIFCR_WLEN_0))    /*!< 24-bit */
#define DAI_DATASIZE_MASK  ((uint32_t)(DAI_AIFCR_WLEN_1 | DAI_AIFCR_WLEN_0))
/**
 * @}
 */

/** @defgroup DAI_Data_Alignment DAI Data Alignment Mode
 * @{
 */
#define DAI_DATA_ALIGNMENT_MODE_24BIT ((uint32_t)0x00000000U)    /*!< 24-bit alignment */
#define DAI_DATA_ALIGNMENT_MODE_RIGHT ((uint32_t)DAI_CFGR_REFACTOR) /*!< Right aligned    */
#define DAI_DATA_ALIGNMENT_MODE_MASK  ((uint32_t)DAI_CFGR_REFACTOR)
/**
 * @}
 */


/** @defgroup DAI_Channel DAI Channel Configuration
 * @{
 */
#define DAI_CHANNEL_LEFT_ENABLE     ((uint32_t)0x00000000U)       /*!< Left channel enable  */
#define DAI_CHANNEL_LEFT_DISABLE    ((uint32_t)DAI_DIFSR_LEN)     /*!< Left channel disable */
#define DAI_CHANNEL_RIGHT_ENABLE    ((uint32_t)0x00000000U)       /*!< Right channel enable */
#define DAI_CHANNEL_RIGHT_DISABLE   ((uint32_t)DAI_DIFSR_REN)     /*!< Right channel disable */

#define DAI_CHANNEL_DATA_INTERLEAVE_ENABLE  ((uint32_t)0x00000000U) /*!< Data interleave enable */
#define DAI_CHANNEL_DATA_INTERLEAVE_DISABLE ((uint32_t)DAI_CFGR_MONO) /*!< Mono mode             */

/**
 * @brief DAI channel mode selection
 */
typedef enum
{
  HAL_DAI_CHANNEL_MONO_LEFT  = 0x01U, /*!< Mono left channel  */
  HAL_DAI_CHANNEL_MONO_RIGHT = 0x02U, /*!< Mono right channel */
  HAL_DAI_CHANNEL_STEREO     = 0x03U  /*!< Stereo mode        */
} HAL_DAI_Channel_e;
/**
 * @}
 */

/** @defgroup DAI_Data_Pairing DAI Data Pairing
 * @{
 */
#define DAI_DATA_PAIRING_RIGHT_FIRST ((uint32_t)0x00000000U)    /*!< Right channel first */
#define DAI_DATA_PAIRING_LEFT_FIRST  ((uint32_t)DAI_AIFCR_LRSWP) /*!< Left channel first  */
/**
 * @}
 */


/** @defgroup DAI_HighPass_Filter DAI HighPass Filter
 * @{
 */
#define DAI_HIGHPASS_FILTER_DISABLE ((uint32_t)0x00000000U)         /*!< HPF disabled */
#define DAI_HIGHPASS_FILTER_ENABLE  ((uint32_t)DAI_HPFCR_HPFLT)     /*!< HPF enabled  */
/**
 * @}
 */

/** @defgroup DAI_Wind_Filter DAI Wind Filter Mode
 * @{
 */
#define DAI_WIND_FILTER_MODE_OFF     ((uint32_t)0x00000000U)                              /*!< Wind filter disabled */
#define DAI_WIND_FILTER_MODE_1       ((uint32_t)DAI_WNFCR_WNDFLT_0)                       /*!< Wind filter mode 1   */
#define DAI_WIND_FILTER_MODE_2       ((uint32_t)DAI_WNFCR_WNDFLT_1)                       /*!< Wind filter mode 2   */
#define DAI_WIND_FILTER_MODE_3       ((uint32_t)(DAI_WNFCR_WNDFLT_1 | DAI_WNFCR_WNDFLT_0)) /*!< Wind filter mode 3   */
#define DAI_WIND_FILTER_MODE_MASK    ((uint32_t)(DAI_WNFCR_WNDFLT_1 | DAI_WNFCR_WNDFLT_0))

typedef enum
{
  HAL_DAI_WIND_FILTER_MODE_OFF = 0x00U, /*!< Wind filter off  */
  HAL_DAI_WIND_FILTER_MODE_1 = 0x01U,   /*!< Wind filter mode 1 */
  HAL_DAI_WIND_FILTER_MODE_2 = 0x02U,   /*!< Wind filter mode 2 */
  HAL_DAI_WIND_FILTER_MODE_3 = 0x03U    /*!< Wind filter mode 3 */
} HAL_DAI_WindFilter_e;
/**
 * @}
 */

/** @defgroup DAI_Data_Path DAI Data Path Selection
 * @{
 */
#define DAI_DATA_PATH_LEFT_SWAP_DISABLE  ((uint32_t)0x00000000U)        /*!< Left swap disabled */
#define DAI_DATA_PATH_LEFT_SWAP_ENABLE   ((uint32_t)DAI_PTHCR_LPATHSEL) /*!< Left swap enabled  */
#define DAI_DATA_PATH_RIGHT_SWAP_DISABLE ((uint32_t)0x00000000U)        /*!< Right swap disabled */
#define DAI_DATA_PATH_RIGHT_SWAP_ENABLE  ((uint32_t)DAI_PTHCR_RPATHSEL) /*!< Right swap enabled */
/**
 * @}
 */

/** @defgroup DAI_DMA_Mode DAI DMA Mode
 * @{
 */
#define DAI_DMA_DISABLE ((uint32_t)0x00000000U)         /*!< DMA disabled */
#define DAI_DMA_ENABLE  ((uint32_t)DAI_CFGR_DMAEN)      /*!< DMA enabled  */
/**
 * @}
 */ 

/** @defgroup DAI_Interrupts DAI Interrupts
 * @{
 */
#define DAI_IT_RXNE    DAI_IER_RXNEIE   /*!< RX not empty interrupt */
#define DAI_IT_FIFO    DAI_IER_FTHIE    /*!< FIFO threshold interrupt */
#define DAI_IT_OVRFLOW DAI_IER_DOVRIE   /*!< Data overflow interrupt */
/**
 * @}
 */

/** @defgroup DAI_Flags DAI Flags
 * @{
 */
#define DAI_FLAG_RXNE    DAI_ISR_RXNEF   /*!< RX not empty flag */
#define DAI_FLAG_FIFO    DAI_ISR_FTHF    /*!< FIFO threshold flag */
#define DAI_FLAG_OVRFLOW DAI_ISR_DOVRF   /*!< Data overflow flag */
/**
 * @}
 */
 
/** @defgroup DAI_Context_Bitfield_Definition DAI Context Bit-field Definition
 * @{
 */
#define DAI_CONTEXT_FLAG_MCKSETTLE_BITPOS   (0)  /*!< Bit position: MCLK settled state */
#define DAI_CONTEXT_FLAG_HPFEN_POS          (1)  /*!< Bit position: high-pass filter enabled */
#define DAI_CONTEXT_FLAG_WNDFMD_POS         (2)  /*!< Bit position: wind-filter mode field */
#define DAI_CONTEXT_FLAG_AGCEN_POS          (4)  /*!< Bit position: AGC enabled */
#define DAI_CONTEXT_FLAG_LEFTEN_POS         (5)  /*!< Bit position: left channel enabled */
#define DAI_CONTEXT_FLAG_RIGHTEN_POS        (6)  /*!< Bit position: right channel enabled */
#define DAI_CONTEXT_FLAG_LRSWAP_POS         (8)  /*!< Bit position: LR pairing swapped */
#define DAI_CONTEXT_FLAG_LHARDMUTE_POS      (12) /*!< Bit position: left hard mute */
#define DAI_CONTEXT_FLAG_RHARDMUTE_POS      (13) /*!< Bit position: right hard mute */
#define DAI_CONTEXT_FLAG_LSOFTMUTE_POS      (14) /*!< Bit position: left soft mute */
#define DAI_CONTEXT_FLAG_RSOFTMUTE_POS      (15) /*!< Bit position: right soft mute */
#define DAI_CONTEXT_FLAG_LEFTSWAP_POS       (16) /*!< Bit position: left path swapped */
#define DAI_CONTEXT_FLAG_RIGHTSWAP_POS      (17) /*!< Bit position: right path swapped */

#define DAI_CONTEXT_FLAG_MCKSETTLE          ((uint32_t)0x00000001 << DAI_CONTEXT_FLAG_MCKSETTLE_BITPOS)
#define DAI_CONTEXT_FLAG_HPFEN              ((uint32_t)0x00000001 << DAI_CONTEXT_FLAG_HPFEN_POS)

#define DAI_CONTEXT_FLAG_WNDFMD_0           ((uint32_t)0x00000000 << DAI_CONTEXT_FLAG_WNDFMD_POS)
#define DAI_CONTEXT_FLAG_WNDFMD_1           ((uint32_t)0x00000001 << DAI_CONTEXT_FLAG_WNDFMD_POS)
#define DAI_CONTEXT_FLAG_WNDFMD_2           ((uint32_t)0x00000002 << DAI_CONTEXT_FLAG_WNDFMD_POS)
#define DAI_CONTEXT_FLAG_WNDFMD_3           ((uint32_t)0x00000003 << DAI_CONTEXT_FLAG_WNDFMD_POS)
#define DAI_CONTEXT_FLAG_WNDFMD_MSK         ((uint32_t)0x00000003 << DAI_CONTEXT_FLAG_WNDFMD_POS)

#define DAI_CONTEXT_FLAG_AGCEN              ((uint32_t)0x00000001 << DAI_CONTEXT_FLAG_AGCEN_POS)

#define DAI_CONTEXT_FLAG_LEFTEN             ((uint32_t)0x00000001 << DAI_CONTEXT_FLAG_LEFTEN_POS)
#define DAI_CONTEXT_FLAG_RIGHTEN            ((uint32_t)0x00000001 << DAI_CONTEXT_FLAG_RIGHTEN_POS)

#define DAI_CONTEXT_FLAG_LRSWAP             ((uint32_t)0x00000001 << DAI_CONTEXT_FLAG_LRSWAP_POS)

#define DAI_CONTEXT_FLAG_LHARDMUTE          ((uint32_t)0x00000001 << DAI_CONTEXT_FLAG_LHARDMUTE_POS)
#define DAI_CONTEXT_FLAG_RHARDMUTE          ((uint32_t)0x00000001 << DAI_CONTEXT_FLAG_RHARDMUTE_POS)
#define DAI_CONTEXT_FLAG_LSOFTMUTE          ((uint32_t)0x00000001 << DAI_CONTEXT_FLAG_LSOFTMUTE_POS)
#define DAI_CONTEXT_FLAG_RSOFTMUTE          ((uint32_t)0x00000001 << DAI_CONTEXT_FLAG_RSOFTMUTE_POS)

#define DAI_CONTEXT_FLAG_LEFTSWAP           ((uint32_t)0x00000001 << DAI_CONTEXT_FLAG_LEFTSWAP_POS)
#define DAI_CONTEXT_FLAG_RIGHTSWAP          ((uint32_t)0x00000001 << DAI_CONTEXT_FLAG_RIGHTSWAP_POS)

  /* Exported types ------------------------------------------------------------*/
  /** @defgroup DAI_Exported_Types DAI Exported Types
   * @{
   */
 
  /** @defgroup DAI_PDM_Structure_definition DAI PDM Structure definition
   * @brief  DAI PDM Init structure definition
   * @{
   */
  typedef struct
  {
    FunctionalState Activation;   /*!< Enable/disable AGC function */
    uint32_t TargetLevel;         /*!< AGC target level selection */
    uint32_t MaxGain;             /*!< AGC maximum gain limit */
    uint32_t MinGain;             /*!< AGC minimum gain limit */
    uint32_t AttackTime;          /*!< AGC attack time */
    uint32_t DecayTime;           /*!< AGC decay time */
    uint32_t HoldTime;            /*!< AGC hold time */

    FunctionalState NGActivation; /*!< Enable/disable AGC noise gate */
    uint32_t NGThreshold;         /*!< Noise-gate threshold */
  } DAI_AGCInitTypeDef;
  /**
   * @}
   */

  /** @defgroup DAI_Init_Structure_definition DAI Init Structure definition
   * @brief  DAI Init Structure definition
   * @{
   */
  typedef struct
  { 
    uint32_t Mclk;                         /*!< Master clock configuration */

    uint32_t SampleRate;                   /*!< Audio sample rate */
    uint32_t DataSize;                     /*!< Audio sample data size */
    uint32_t DataPacked;                   /*!< Packed output format enable/disable */
    HAL_DAI_Channel_e ChannelMode;         /*!< Mono/stereo channel mode */
    HAL_DAI_AudioInterface_e AudioInterface; /*!< Audio interface routing mode */
    
    HAL_DAI_WindFilter_e WindFilterMode;   /*!< Wind-filter mode selection */

    int8_t LeftGain;                       /*!< Left-channel digital gain (dB) */
    int8_t RightGain;                      /*!< Right-channel digital gain (dB) */

    /* This part of the structure is automatically filled if your are using the high level initialisation
       function HAL_DAI_InitProtocol */

    DAI_AGCInitTypeDef *AgcCfg;            /*!< Pointer to AGC configuration */

  } DAI_InitTypeDef;
/**
 * @}
 */

  /** @defgroup DAI_Handle_Structure_definition DAI Handle Structure definition
   * @brief  DAI handle Structure definition
   * @{
   */
  typedef struct __DAI_HandleTypeDef
  {
    DAI_TypeDef *Instance; /*!< DAI Blockx registers base address */

    DAI_InitTypeDef Init; /*!< DAI communication parameters */

    uint8_t *pBuffPtr; /*!< Pointer to DAI transfer Buffer */
    uint16_t XferSize; /*!< DAI transfer size */
    uint16_t XferCount; /*!< DAI transfer counter */

#if defined(HAL_DMA_MODULE_ENABLED)
    DMA_HandleTypeDef *hdmarx; /*!< DAI Rx DMA handle parameters */
#endif
    uint32_t context; /*!< DAI driver context bit-field */

    void (*InterruptServiceRoutine)(struct __DAI_HandleTypeDef *hdai); /*!< IRQ service routine pointer */

    HAL_LockTypeDef Lock; /*!< DAI locking object */
    __IO HAL_DAI_StateTypeDef State; /*!< DAI communication state */
    __IO uint32_t ErrorCode; /*!< DAI Error code */

#if (USE_HAL_DAI_REGISTER_CALLBACKS == 1)
    void (*RxCpltCallback)(struct __DAI_HandleTypeDef *hdai); /*!< DAI receive complete callback */
    void (*ErrorCallback)(struct __DAI_HandleTypeDef *hdai);     /*!< DAI error callback */
    void (*MspInitCallback)(struct __DAI_HandleTypeDef *hdai);   /*!< DAI MSP init callback */
    void (*MspDeInitCallback)(struct __DAI_HandleTypeDef *hdai); /*!< DAI MSP de-init callback */
#endif                                                           /* USE_HAL_DAI_REGISTER_CALLBACKS */
  } DAI_HandleTypeDef;

    
   /**
   * @brief  DAI callback ID enumeration definition
   */
   #if (USE_HAL_DAI_REGISTER_CALLBACKS == 1)
  typedef enum
  {
    HAL_DAI_RX_COMPLETE_CB_ID = 0x00U,     /*!< DAI receive complete callback ID */
    HAL_DAI_ERROR_CB_ID = 0x02U,           /*!< DAI error callback ID */
    HAL_DAI_MSPINIT_CB_ID = 0x03U,         /*!< DAI MSP init callback ID */
    HAL_DAI_MSPDEINIT_CB_ID = 0x04U        /*!< DAI MSP de-init callback ID */
  } HAL_DAI_CallbackIDTypeDef;
/**
 * @}
 */
 
  /**
   * @brief  DAI callback pointer definition
   */
  typedef void (*pDAI_CallbackTypeDef)(DAI_HandleTypeDef *hdai);

#endif /* USE_HAL_DAI_REGISTER_CALLBACKS */
  /**
   * @}
   */

/**
 * @}
 */

 
 

/* Exported macro ------------------------------------------------------------*/
/** @defgroup DAI_Exported_Macros DAI Exported Macros
 * @brief macros to handle interrupts and specific configurations
 * @{
 */

/** @brief Reset DAI handle state.
 * @param  __HANDLE__ specifies the DAI Handle.
 * @retval None
 */
#if (USE_HAL_DAI_REGISTER_CALLBACKS == 1)
#define __HAL_DAI_RESET_HANDLE_STATE(__HANDLE__) \
  do                                             \
  {                                              \
    (__HANDLE__)->State = HAL_DAI_STATE_RESET;   \
    (__HANDLE__)->MspInitCallback = NULL;        \
    (__HANDLE__)->MspDeInitCallback = NULL;      \
  } while (0)
#else
#define __HAL_DAI_RESET_HANDLE_STATE(__HANDLE__) ((__HANDLE__)->State = HAL_DAI_STATE_RESET)
#endif /* USE_HAL_DAI_REGISTER_CALLBACKS */

/** @brief  Enable the specified DAI interrupts.
 * @param  __HANDLE__ specifies the DAI Handle.
 * @param  __INTERRUPT__ specifies the interrupt source to enable or disable.
 *         This parameter can be one of the following values:
 *            @arg DAI_IT_RXNE: Fifo not empty interrupt enable
 *            @arg DAI_IT_FIFO: Fifo threshold interrupt enable
 *            @arg DAI_IT_OVRFLOW: Fifo overflow interrupt enable
 * @retval None
 */
#define __HAL_DAI_ENABLE_IT(__HANDLE__, __INTERRUPT__) ((__HANDLE__)->Instance->IER |= (__INTERRUPT__))

/** @brief  Disable the specified DAI interrupts.
 * @param  __HANDLE__ specifies the DAI Handle.
 * @param  __INTERRUPT__ specifies the interrupt source to enable or disable.
 *         This parameter can be one of the following values:
 *            @arg DAI_IT_RXNE: Fifo not empty interrupt enable
 *            @arg DAI_IT_FIFO: Fifo threshold interrupt enable
 *            @arg DAI_IT_OVRFLOW: Fifo overflow interrupt enable
 * @retval None
 */
#define __HAL_DAI_DISABLE_IT(__HANDLE__, __INTERRUPT__) ((__HANDLE__)->Instance->IER &= (~(__INTERRUPT__)))

/** @brief  Check whether the specified DAI interrupt source is enabled or not.
 * @param  __HANDLE__ specifies the DAI Handle.
 * @param  __INTERRUPT__ specifies the DAI interrupt source to check.
 *         This parameter can be one of the following values:
 *            @arg DAI_IT_RXNE: Fifo not empty interrupt enable
 *            @arg DAI_IT_FIFO: Fifo threshold interrupt enable
 *            @arg DAI_IT_OVRFLOW: Fifo overflow interrupt enable
 * @retval The new state of __INTERRUPT__ (TRUE or FALSE).
 */
#define __HAL_DAI_GET_IT_SOURCE(__HANDLE__, __INTERRUPT__) ((((__HANDLE__)->Instance->IER &        \
                                                              (__INTERRUPT__)) == (__INTERRUPT__)) \
                                                                ? SET                              \
                                                                : RESET)

/** @brief  Check whether the specified DAI flag is set or not.
 * @param  __HANDLE__ specifies the DAI Handle.
 * @param  __FLAG__ specifies the flag to check.
 *         This parameter can be one of the following values:
 *            @arg DAI_FLAG_RXNE: Fifo not empty flag.
 *            @arg DAI_FLAG_FIFO: Fifo threshold flag.
 *            @arg DAI_FLAG_OVRFLOW: Fifo overflow flag.
 * @retval The new state of __FLAG__ (TRUE or FALSE).
 */
#define __HAL_DAI_GET_FLAG(__HANDLE__, __FLAG__) ((((__HANDLE__)->Instance->ISR) & (__FLAG__)) == (__FLAG__))

// /** @brief  Clear the specified DAI pending flag.
//  * @param  __HANDLE__ specifies the DAI Handle.
//  * @param  __FLAG__ specifies the flag to check.
//  *          This parameter can be any combination of the following values:
//  *            @arg DAI_FLAG_RXNE: Fifo not empty flag.
//  *            @arg DAI_FLAG_FIFO: Fifo threshold flag.
//  *            @arg DAI_FLAG_OVRFLOW: Fifo overflow flag.
//  *
//  * @retval None
//  */
// // #define __HAL_DAI_CLEAR_FLAG(__HANDLE__, __FLAG__) ((__HANDLE__)->Instance->CLRFR = (__FLAG__))

/** @brief  Enable DAI.
 * @param  __HANDLE__ specifies the DAI Handle.
 * @retval None
 */
#define __HAL_DAI_ACTIVATE(__HANDLE__) ((__HANDLE__)->Instance->ACTIVATE &= ~DAI_ACTIVATE_STDBYSTS)

/** @brief  Disable DAI.
 * @param  __HANDLE__ specifies the DAI Handle.
 * @retval None
 */
#define __HAL_DAI_STANDBY(__HANDLE__) ((__HANDLE__)->Instance->ACTIVATE |= DAI_ACTIVATE_STDBYSTS_Msk)

/** @brief  Determine the DAI state is active or not.
 * @param  __HANDLE__ specifies the DAI Handle.
 * @retval None
 */
#define __HAL_IS_DAI_STANDBY(__HANDLE__) ((__HANDLE__)->Instance->ACTIVATE & DAI_ACTIVATE_STDBYSTS_Msk)

/** @brief  left channel soft mute.
 * @param  __HANDLE__ specifies the DAI Handle.
 * @retval None
 */
#define __HAL_DAI_LCH_MUTE(__HANDLE__) ((__HANDLE__)->Instance->LCDG |= DAI_LCDG_LSMUTE)

/** @brief  left channel soft unmute.
 * @param  __HANDLE__ specifies the DAI Handle.
 * @retval None
 */
#define __HAL_DAI_LCH_UNMUTE(__HANDLE__) ((__HANDLE__)->Instance->LCDG &= ~(DAI_LCDG_LSMUTE))

/** @brief  right channel soft mute.
 * @param  __HANDLE__ specifies the DAI Handle.
 * @retval None
 */
#define __HAL_DAI_RCH_MUTE(__HANDLE__) ((__HANDLE__)->Instance->RCDG |= DAI_RCDG_RSMUTE)

/** @brief  right channel soft unmute.
 * @param  __HANDLE__ specifies the DAI Handle.
 * @retval None
 */
#define __HAL_DAI_RCH_UNMUTE(__HANDLE__) ((__HANDLE__)->Instance->RCDG &= ~(DAI_RCDG_RSMUTE))

/** @brief  Left channel hard unmute.
 * @param  __HANDLE__ specifies the DAI Handle.
 * @retval None
 */
#define __HAL_DAI_LCH_HRAD_UNMUTE(__HANDLE__) ((__HANDLE__)->Instance->PTHCR &= ~(DAI_PTHCR_LHMUTE))

/** @brief  Right channel hard unmute.
 * @param  __HANDLE__ specifies the DAI Handle.
 * @retval None
 */
#define __HAL_DAI_RCH_HRAD_UNMUTE(__HANDLE__) ((__HANDLE__)->Instance->PTHCR &= ~(DAI_PTHCR_RHMUTE))


/** @brief  Flush Rx FIFO when DAI state is READY.
 * @param  __HANDLE__ specifies the DAI Handle.
 * @retval None
 */
#define __HAL_DAI_FLUSH_FIFO(__HANDLE__)                          \
  do                                                              \
  {                                                               \
    /* __HAL_LOCK(hdai);*/                                        \
    if ((__HANDLE__)->State == HAL_DAI_STATE_READY)               \
    {                                                             \
      uint32_t tmpreg = 0U;                                       \
      while (((__HANDLE__)->Instance->ISR & DAI_ISR_RXNEF) != 0U) \
      {                                                           \
        tmpreg = (__HANDLE__)->Instance->DR;                      \
      }                                                           \
      (void)tmpreg;                                               \
    }                                                             \
    /*__HAL_UNLOCK(hdai);*/                                       \
  } while (0U)


/** @brief  Flush Rx FIFO without checking DAI state.
 * @param  __HANDLE__ specifies the DAI Handle.
 * @retval None
 */
#define __HAL_DAI_FLUSH_FIFO_WITHOUT_STATE(__HANDLE__)            \
  do                                                              \
  {                                                               \
    /* __HAL_LOCK(hdai);*/                                        \
    /* if ((__HANDLE__)->State == HAL_DAI_STATE_READY) */         \
    {                                                             \
      uint32_t tmpreg = 0U;                                       \
      while (((__HANDLE__)->Instance->ISR & DAI_ISR_RXNEF) != 0U) \
      {                                                           \
        tmpreg = (__HANDLE__)->Instance->DR;                      \
      }                                                           \
      (void)tmpreg;                                               \
    }                                                             \
    /*__HAL_UNLOCK(hdai);*/                                       \
  } while (0U)
/**
 * @}
 */

/* Include DAI HAL Extension module */

  /* Exported functions --------------------------------------------------------*/
  /** @addtogroup DAI_Exported_Functions
   * @{
   */

  /* Initialization/de-initialization functions  ********************************/
  /** @addtogroup DAI_Exported_Functions_Group1
   * @{
   */
  HAL_StatusTypeDef HAL_DAI_Fill_with_Default(DAI_HandleTypeDef *hdai);

  HAL_StatusTypeDef HAL_DAI_Init(DAI_HandleTypeDef *hdai);
  HAL_StatusTypeDef HAL_DAI_DeInit(DAI_HandleTypeDef *hdai);
  void HAL_DAI_MspInit(DAI_HandleTypeDef *hdai);
  void HAL_DAI_MspDeInit(DAI_HandleTypeDef *hdai);

#if (USE_HAL_DAI_REGISTER_CALLBACKS == 1)
  /* DAI callbacks register/unregister functions ********************************/
  HAL_StatusTypeDef HAL_DAI_RegisterCallback(DAI_HandleTypeDef *hdai,
                                             HAL_DAI_CallbackIDTypeDef CallbackID,
                                             pDAI_CallbackTypeDef pCallback);
  HAL_StatusTypeDef HAL_DAI_UnRegisterCallback(DAI_HandleTypeDef *hdai,
                                               HAL_DAI_CallbackIDTypeDef CallbackID);
#endif /* USE_HAL_DAI_REGISTER_CALLBACKS */
  /**
   * @}
   */

  /* I/O operation functions  ***************************************************/
  /** @addtogroup DAI_Exported_Functions_Group2
   * @{
   */
  /* Blocking mode: Polling */
  HAL_StatusTypeDef HAL_DAI_Receive(DAI_HandleTypeDef *hdai, uint8_t *pData, uint16_t Size, uint32_t Timeout);

  /* Non-Blocking mode: Interrupt */
  HAL_StatusTypeDef HAL_DAI_Receive_IT(DAI_HandleTypeDef *hdai, uint8_t *pData, uint16_t Size);

  /* Non-Blocking mode: DMA */
  HAL_StatusTypeDef HAL_DAI_Receive_DMA(DAI_HandleTypeDef *hdai, uint8_t *pData, uint16_t Size, uint8_t en_IRQ);
  HAL_StatusTypeDef HAL_DAI_DMAHPause(DAI_HandleTypeDef *hdai);
  HAL_StatusTypeDef HAL_DAI_DMAHResume(DAI_HandleTypeDef *hdai);
  HAL_StatusTypeDef HAL_DAI_DMAStop(DAI_HandleTypeDef *hdai);

  /* Abort function */
  HAL_StatusTypeDef HAL_DAI_Abort(DAI_HandleTypeDef *hdai);

  /* Mute management */
  HAL_StatusTypeDef HAL_DAI_RxMute(DAI_HandleTypeDef *hdai, HAL_DAI_Channel_e channel);
  HAL_StatusTypeDef HAL_DAI_RxUnMute(DAI_HandleTypeDef *hdai, HAL_DAI_Channel_e channel);

  /* Volume management */
  HAL_StatusTypeDef HAL_DAI_Set_Volume(DAI_HandleTypeDef *hdai, HAL_DAI_Channel_e channel, int8_t gain);
  HAL_StatusTypeDef HAL_DAI_Set_AGC(DAI_HandleTypeDef *hdai, DAI_AGCInitTypeDef *AgcCfg);

  /* Filter management */
  HAL_StatusTypeDef HAL_DAI_Enable_HPFLT(DAI_HandleTypeDef *hdai);
  HAL_StatusTypeDef HAL_DAI_Disable_HPFLT(DAI_HandleTypeDef *hdai);
  HAL_StatusTypeDef HAL_DAI_Set_WNDFLT(DAI_HandleTypeDef *hdai, HAL_DAI_WindFilter_e mode);

  /* Data Path management */
  HAL_StatusTypeDef HAL_DAI_Enable_Left_Channel(DAI_HandleTypeDef *hdai);
  HAL_StatusTypeDef HAL_DAI_Disable_Left_Channel(DAI_HandleTypeDef *hdai);
  HAL_StatusTypeDef HAL_DAI_Enable_Right_Channel(DAI_HandleTypeDef *hdai);
  HAL_StatusTypeDef HAL_DAI_Disable_Right_Channel(DAI_HandleTypeDef *hdai);
  HAL_StatusTypeDef HAL_DAI_Left_Channel_Swap_Enable(DAI_HandleTypeDef *hdai);
  HAL_StatusTypeDef HAL_DAI_Left_Channel_Swap_Disable(DAI_HandleTypeDef *hdai);
  HAL_StatusTypeDef HAL_DAI_Right_Channel_Swap_Enable(DAI_HandleTypeDef *hdai);
  HAL_StatusTypeDef HAL_DAI_Right_Channel_Swap_Disable(DAI_HandleTypeDef *hdai);

  /* DAI IRQHandler and Callbacks used in non blocking modes (Interrupt and DMA) */
  void HAL_DAI_IRQHandler(DAI_HandleTypeDef *hdai);
  void HAL_DAI_RxCpltCallback(DAI_HandleTypeDef *hdai);
  void HAL_DAI_ErrorCallback(DAI_HandleTypeDef *hdai);
  /**
   * @}
   */

  /** @addtogroup DAI_Exported_Functions_Group3
   * @{
   */
  /* Peripheral State functions  ************************************************/
  HAL_DAI_StateTypeDef HAL_DAI_GetState(const DAI_HandleTypeDef *hdai);
  uint32_t HAL_DAI_GetError(const DAI_HandleTypeDef *hdai);
  /**
   * @}
   */

  /**
   * @}
   */

  /* Private macros ------------------------------------------------------------*/
  /** @defgroup DAI_Private_Macros DAI Private Macros
   * @{
   */
#define IS_FUNCTIONAL_STATE(STATE) (((STATE) == DISABLE) || ((STATE) == ENABLE))


#define IS_DAI_BLOCK_MCKSEL(VALUE) (((VALUE) == DAI_MCK_12MHZ) || \
                                    ((VALUE) == DAI_MCK_13MHZ))

#define IS_DAI_AUDIOINTF_TYPE(TYPE) (((TYPE) == DAI_AUDIOINTF_PARALLEL_RAM_MODE) || \
                                     ((TYPE) == DAI_AUDIOINTF_SERIAL_PAD_MODE) ||   \
                                     ((TYPE) == DAI_AUDIOINTF_SERIAL_DAC_MODE))

#define IS_DAI_PDM_OVERSAMPLE_RATE(VALUE) (((VALUE) == DAI_PDM_OVERSAMPLERATE_4X) || \
                                          ((VALUE) == DAI_PDM_OVERSAMPLERATE_12X) || \
                                          ((VALUE) == DAI_PDM_OVERSAMPLERATE_16X))

#define IS_DAI_AUDIO_FREQUENCY(AUDIO) (((AUDIO) == DAI_AUDIO_FREQUENCY_192K) || \
                                       ((AUDIO) == DAI_AUDIO_FREQUENCY_176K) || \
                                       ((AUDIO) == DAI_AUDIO_FREQUENCY_96K) ||  \
                                       ((AUDIO) == DAI_AUDIO_FREQUENCY_88K) ||  \
                                       ((AUDIO) == DAI_AUDIO_FREQUENCY_48K) ||  \
                                       ((AUDIO) == DAI_AUDIO_FREQUENCY_44K) ||  \
                                       ((AUDIO) == DAI_AUDIO_FREQUENCY_32K) ||  \
                                       ((AUDIO) == DAI_AUDIO_FREQUENCY_24K) ||  \
                                       ((AUDIO) == DAI_AUDIO_FREQUENCY_22K) ||  \
                                       ((AUDIO) == DAI_AUDIO_FREQUENCY_16K) ||  \
                                       ((AUDIO) == DAI_AUDIO_FREQUENCY_12K) ||  \
                                       ((AUDIO) == DAI_AUDIO_FREQUENCY_11K) ||  \
                                       ((AUDIO) == DAI_AUDIO_FREQUENCY_8K))

 #define IS_DAI_BLOCK_DATASIZE(DATASIZE) (((DATASIZE) == DAI_DATASIZE_16BIT) || \
                                         ((DATASIZE) == DAI_DATASIZE_18BIT) || \
                                         ((DATASIZE) == DAI_DATASIZE_20BIT) || \
                                         ((DATASIZE) == DAI_DATASIZE_24BIT))

#define IS_DAI_DATAALIGNMENT_FORMAT(FORMAT) (((FORMAT) == DAI_DATA_ALIGNMENT_MODE_24BIT) || \
                                             ((FORMAT) == DAI_DATA_ALIGNMENT_MODE_RIGHT))

#define IS_DAI_CHANNEL_MODE(MODE) (((MODE) == HAL_DAI_CHANNEL_MONO_LEFT) || \
                                   ((MODE) == HAL_DAI_CHANNEL_MONO_RIGHT) || \
                                   ((MODE) == HAL_DAI_CHANNEL_STEREO))

#define IS_DAI_SUPPORTED_WINDFILTER_MODE(MODE) (((MODE) == HAL_DAI_WIND_FILTER_MODE_OFF) || \
                                                ((MODE) == HAL_DAI_WIND_FILTER_MODE_1) || \
                                                ((MODE) == HAL_DAI_WIND_FILTER_MODE_2) || \
                                                ((MODE) == HAL_DAI_WIND_FILTER_MODE_3))

  /**
   * @}
   */

  /* Private functions ---------------------------------------------------------*/
  /** @defgroup DAI_Private_Functions DAI Private Functions
   * @{
   */

  /**
   * @}
   */

  /**
   * @}
   */

  /**
   * @}
   */

#endif /* DAI */

#ifdef __cplusplus
}
#endif

#endif /* __PY32H859_HAL_DAI_H__ */
