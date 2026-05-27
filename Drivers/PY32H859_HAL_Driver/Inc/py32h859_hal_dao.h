/**
 ******************************************************************************
 * @file    py32h859_hal_dao.h
 * @author  MCD Application Team
 * @brief   Header file of DAO HAL module.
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
#ifndef __PY32H859_HAL_DAO_H__
#define __PY32H859_HAL_DAO_H__

#ifdef __cplusplus
extern "C"
{
#endif

/* Includes ------------------------------------------------------------------*/
#include "py32h859_hal_def.h"

#if defined(DAO)

  /** @addtogroup PY32H859_HAL_Driver
   * @{
   */

  /** @addtogroup DAO
   * @{
   */

  /**
   * @brief  Exported types for the DAO HAL module
   * @{
   */

  /** @defgroup DAO_VALUE DAO enable/disable values
   * @brief    Used to activate or deactivate DAO features
   * @{
   */
  #define DAO_VALUE_DISABLE   ((uint32_t)((uint32_t)0x00000000U)) /*!< Disable value */
  #define DAO_VALUE_ENABLE    ((uint32_t)!(DAO_VALUE_DISABLE))      /*!< Enable value */
/**
 * @}
 */


  /**
   * @brief  HAL State structures definition
   */
  typedef enum
  {
    HAL_DAO_STATE_RESET = 0x00U,   /*!< DAO not yet initialized or disabled  */
    HAL_DAO_STATE_READY = 0x01U,   /*!< DAO initialized and ready for use    */
    HAL_DAO_STATE_BUSY = 0x02U,    /*!< DAO internal process is ongoing      */
  } HAL_DAO_StateTypeDef;
  /**
 * @}
 */


/** @defgroup DAO_Error_Code DAO Error Code
 * @{
 */
#define HAL_DAO_ERROR_NONE 0x00000000U    /*!< No error */
#define HAL_DAO_ERROR_OVR 0x00000001U     /*!< Overrun Error */
#define HAL_DAO_ERROR_UDR 0x00000002U     /*!< Underrun error */
#define HAL_DAO_ERROR_AFSDET 0x00000004U  /*!< Anticipated Frame synchronisation detection */
#define HAL_DAO_ERROR_LFSDET 0x00000008U  /*!< Late Frame synchronisation detection */
#define HAL_DAO_ERROR_CNREADY 0x00000010U /*!< codec not ready */
#define HAL_DAO_ERROR_WCKCFG 0x00000020U  /*!< Wrong clock configuration */
#define HAL_DAO_ERROR_TIMEOUT 0x00000040U /*!< Timeout error */
#define HAL_DAO_ERROR_DMA 0x00000080U     /*!< DMA error */
#define HAL_DAO_ERROR_ERROR_PARAM 0x00000100U     /*!< Invalid parameter */
#if (USE_HAL_DAO_REGISTER_CALLBACKS == 1)
#define HAL_DAO_ERROR_INVALID_CALLBACK 0x00000200U /*!< Invalid callback error */
#endif                                             /* USE_HAL_DAO_REGISTER_CALLBACKS */
/**
 * @}
 */


/** @defgroup DAO_Block_Mck_OverSampling DAO Block Master Clock Oversampling
 * @brief    Selection of master clock frequency for DAO block
 * @{
 */
#define DAO_MCK_24MHZ ((uint32_t)0x00000000U) /*!< 24 MHz clock */
#define DAO_MCK_26MHZ ((uint32_t)DAO_MCKCR_MCKSEL_1) /*!< 26 MHz clock */
#define DAO_MCK_MASK ((uint32_t)(DAO_MCKCR_MCKSEL_1 | DAO_MCKCR_MCKSEL_0)) /*!< Mask for MCK selection */
/**
 * @}
 */

 #define IS_DAO_MCKSEL(VALUE) (((VALUE) == DAO_MCK_24MHZ) || \
                                    ((VALUE) == DAO_MCK_26MHZ))

/** @defgroup DAO_Audio_Interface DAO audio interface configuration
 * @brief    Interface modes and related options for external audio data
 * @{
 */
#define DAO_AUDIOINTF_PARALLEL ((uint32_t)0x00000000U) /*!< Parallel audio interface */
#define DAO_AUDIOINTF_SERIAL   ((uint32_t)(DAO_AIFCR_IFSEL_1 | DAO_AIFCR_IFSEL_0)) /*!< Serial (I2S) interface */
#define DAO_AUDIOINTF_MASK     ((uint32_t)(DAO_AIFCR_IFSEL_1 | DAO_AIFCR_IFSEL_0)) /*!< Mask for interface selection */

#define DAO_FROM_DIREXT_DSA_DISABLE ((uint32_t)0x00000000U) /*!< Disable direct DSA input */
#define DAO_FROM_DIREXT_DSA_ENABLE  ((uint32_t)DAO_CFGR_DIRECT) /*!< Enable direct DSA input */

#define DAO_FROM_INTER ((uint32_t)0x00000000U) /*!< Data source from internal RAM */
#define DAO_FROM_PAD   ((uint32_t)DAO_CFGR_PADEN) /*!< Data source from external PAD */

#define DAO_AUDIOINTF_ROLE_MASTER ((uint32_t)0x00000000U) /*!< Interface acts as master */
#define DAO_AUDIOINTF_ROLE_SLAVE  ((uint32_t)DAO_AIFCR_ROLESEL) /*!< Interface acts as slave */

/** @defgroup DAO_DATA_PARING_MODE Data pairing mode
 * @brief    Order of left/right sample pairing
 * @{
 */
#define DAO_DATA_PARING_RIGHT_FIRST  ((uint32_t)0x00000000U)  /*!< Right channel sample first */
#define DAO_DATA_PARING_LEFT_FIRST   ((uint32_t)DAO_AIFCR_LRSWP) /*!< Left channel sample first */
/**
 * @}
 */

#define __HAL_DAO_AUDIOINTF_RAM(hdao) do\
{\
  CLEAR_BIT(hdao->Instance->AIFCR, DAO_AUDIOINTF_SERIAL);\
  CLEAR_BIT(hdao->Instance->CFGR, DAO_FROM_DIREXT_DSA_ENABLE);\
}while(0);

#define __HAL_DAO_AUDIOINTF_PAD_IIS(hdao) do\
{\
  SET_BIT(hdao->Instance->AIFCR, DAO_AUDIOINTF_SERIAL);\
  SET_BIT(hdao->Instance->AIFCR, DAO_DATA_PARING_LEFT_FIRST);\
  /* SET_BIT(hdao->Instance->AIFCR, DAO_AUDIOINTF_ROLE_SLAVE);*/\
  SET_BIT(hdao->Instance->CFGR, DAO_FROM_PAD);\
  CLEAR_BIT(hdao->Instance->CFGR, DAO_FROM_DIREXT_DSA_ENABLE);\
}while(0);

#define __HAL_DAO_AUDIOINTF_ADC(hdao) do\
{\
  CLEAR_BIT(hdao->Instance->AIFCR, DAO_AUDIOINTF_SERIAL);\
  SET_BIT(hdao->Instance->AIFCR, DAO_DATA_PARING_LEFT_FIRST);\
  /* SET_BIT(hdao->Instance->AIFCR, DAO_AUDIOINTF_ROLE_SLAVE);*/\
  SET_BIT(hdao->Instance->CFGR, DAO_FROM_DIREXT_DSA_ENABLE);\
  CLEAR_BIT(hdao->Instance->CFGR, DAO_FROM_PAD);\
}while(0);

typedef enum __DAOAudioInterface{
  DAO_AUDIOINTF_TYPE_RAM = 0U, /* !< */
  DAO_AUDIOINTF_TYPE_PAD = 1U, /* !< */
  DAO_AUDIOINTF_TYPE_ADC = 2U  /* !< */
} HAL_DAO_AudioInterface_e;


#define DAO_AUDIOINTF_ACTIVATE     ((uint32_t)0x00000000U) /*!< Audio interface active */
#define DAO_AUDIOINTF_POWERDOWN    ((uint32_t)DAO_AIFCR_STDBYSTS) /*!< Audio interface powered down */

/**
 * @}
 */
 #define IS_DAO_AUDIOINTF_TYPE(TYPE) (((TYPE) == DAO_AUDIOINTF_TYPE_RAM) || \
                                     ((TYPE) == DAO_AUDIOINTF_TYPE_PAD)  || \
                                     ((TYPE) == DAO_AUDIOINTF_TYPE_ADC))



/** @defgroup DAO_Audio_Frequency DAO audio sampling frequencies
 * @brief    Supported audio sampling rates for DAO block
 * @{
 */
 #define DAO_AUDIO_FREQUENCY_8K     ((uint32_t)0x00000000U) /*!< 8 kHz */
 #define DAO_AUDIO_FREQUENCY_11K    ((uint32_t)DAO_FSR_SRSEL_0) /*!< 11.025 kHz */
 #define DAO_AUDIO_FREQUENCY_12K    ((uint32_t)DAO_FSR_SRSEL_1) /*!< 12 kHz */
 #define DAO_AUDIO_FREQUENCY_16K    ((uint32_t)(DAO_FSR_SRSEL_1 | DAO_FSR_SRSEL_0)) /*!< 16 kHz */
 #define DAO_AUDIO_FREQUENCY_22K    ((uint32_t)(DAO_FSR_SRSEL_2)) /*!< 22.05 kHz */
 #define DAO_AUDIO_FREQUENCY_24K    ((uint32_t)(DAO_FSR_SRSEL_2 | DAO_FSR_SRSEL_0)) /*!< 24 kHz */
 #define DAO_AUDIO_FREQUENCY_32K    ((uint32_t)(DAO_FSR_SRSEL_2 | DAO_FSR_SRSEL_1)) /*!< 32 kHz */
 #define DAO_AUDIO_FREQUENCY_44K    ((uint32_t)(DAO_FSR_SRSEL_2 | DAO_FSR_SRSEL_1 | DAO_FSR_SRSEL_0)) /*!< 44.1 kHz */
 #define DAO_AUDIO_FREQUENCY_48K    ((uint32_t)(DAO_FSR_SRSEL_3)) /*!< 48 kHz */
 #define DAO_AUDIO_FREQUENCY_88K    ((uint32_t)(DAO_FSR_SRSEL_3 | DAO_FSR_SRSEL_0)) /*!< 88.2 kHz */
 #define DAO_AUDIO_FREQUENCY_96K    ((uint32_t)(DAO_FSR_SRSEL_3 | DAO_FSR_SRSEL_1)) /*!< 96 kHz */
 #define DAO_AUDIO_FREQUENCY_176K   ((uint32_t)(DAO_FSR_SRSEL_3 | DAO_FSR_SRSEL_1 | DAO_FSR_SRSEL_0)) /*!< 176.4 kHz */
 #define DAO_AUDIO_FREQUENCY_192K   ((uint32_t)(DAO_FSR_SRSEL_3 | DAO_FSR_SRSEL_2)) /*!< 192 kHz */
 #define DAO_AUDIO_FREQUENCY_MASK   ((uint32_t)(DAO_FSR_SRSEL_3 | DAO_FSR_SRSEL_2 | DAO_FSR_SRSEL_1 |DAO_FSR_SRSEL_0)) /*!< Frequency mask */
/**
 * @}
 */


 #define IS_DAO_SUPPORTED_AUDIO_FREQUENCY(AUDIO) (((AUDIO) == DAO_AUDIO_FREQUENCY_192K) || \
                                       ((AUDIO) == DAO_AUDIO_FREQUENCY_96K) ||  \
                                       ((AUDIO) == DAO_AUDIO_FREQUENCY_48K) ||  \
                                       ((AUDIO) == DAO_AUDIO_FREQUENCY_44K) ||  \
                                       ((AUDIO) == DAO_AUDIO_FREQUENCY_32K) ||  \
                                       ((AUDIO) == DAO_AUDIO_FREQUENCY_22K) ||  \
                                       ((AUDIO) == DAO_AUDIO_FREQUENCY_16K) ||  \
                                       ((AUDIO) == DAO_AUDIO_FREQUENCY_11K) ||  \
                                       ((AUDIO) == DAO_AUDIO_FREQUENCY_8K))

/** @defgroup DAO_DataSize DAO audio data size
 * @brief    Width of audio samples transmitted by DAO
 * @{
 */
#define DAO_DATASIZE_16BIT ((uint32_t)0x00000000U) /*!< 16-bit samples */
#define DAO_DATASIZE_24BIT ((uint32_t)(DAO_ADWLR_ADWL_1 | DAO_ADWLR_ADWL_0)) /*!< 24-bit samples */
#define DAO_DATASIZE_MASK  ((uint32_t)(DAO_ADWLR_ADWL_1 | DAO_ADWLR_ADWL_0)) /*!< Mask for data size bits */
/**
 * @}
 */

 #define IS_DAO_DATASIZE(DATASIZE) (((DATASIZE) == DAO_DATASIZE_16BIT) || \
                                         ((DATASIZE) == DAO_DATASIZE_24BIT))

/** @defgroup DAO_DATAALIGN_MODE DAO data alignment mode
 * @brief    Left or right alignment of audio words within frame
 * @{
 */
#define DAO_DATA_ALIGNMENT_MODE_LEFT ((uint32_t)0x00000000U)  /*!< Left aligned data */
#define DAO_DATA_ALIGNMENT_MODE_RIGHT ((uint32_t)DAO_CFGR_REFACTOR) /*!< Right aligned data */
#define DAO_DATA_ALIGNMENT_MODE_MASK  ((uint32_t)DAO_CFGR_REFACTOR) /*!< Mask for alignment bits */
/**
 * @}
 */
#define IS_DAO_DATEALIGANMENT_FORMAT(FORMAT) (((FORMAT) == DAO_DATA_ALIGNMENT_MODE_LEFT) || \
                                              ((FORMAT) == DAO_DATA_ALIGNMENT_MODE_RIGHT))

/** @defgroup DAO_StreamTypeDef DAO channel usage
 * @brief    Stream enable/disable definitions for left and right channels
 * @{
 */
typedef enum {
  DAO_STREAM_A = 0x00U,
  DAO_STREAM_B = 0x01U
} DAO_StreamTypeDef;
/**
 * @}
 */

/** @defgroup DAO_STREAM_CHANNEL_SWITCH DAO channel usage
 * @brief    Stream enable/disable definitions for left and right channels
 * @{
 */
#define DAO_CHANNEL_STREAM_A_LEFT_ENABLE     ((uint32_t)0x00000000U) /*!< Stream A left channel enabled */
#define DAO_CHANNEL_STREAM_A_LEFT_DISABLE    ((uint32_t)DAO_SACR_SALEN) /*!< Stream A left channel disabled */
#define DAO_CHANNEL_STREAM_A_RIGHT_ENABLE    ((uint32_t)0x00000000U) /*!< Stream A right channel enabled */
#define DAO_CHANNEL_STREAM_A_RIGHT_DISABLE   ((uint32_t)DAO_SACR_SAREN) /*!< Stream A right channel disabled */

#define DAO_CHANNEL_STREAM_B_LEFT_ENABLE     ((uint32_t)0x00000000U) /*!< Stream B left channel enabled */
#define DAO_CHANNEL_STREAM_B_LEFT_DISABLE    ((uint32_t)DAO_SBCR_SBLEN) /*!< Stream B left channel disabled */
#define DAO_CHANNEL_STREAM_B_RIGHT_ENABLE    ((uint32_t)0x00000000U) /*!< Stream B right channel enabled */
#define DAO_CHANNEL_STREAM_B_RIGHT_DISABLE   ((uint32_t)DAO_SBCR_SBREN) /*!< Stream B right channel disabled */
/**
 * @}
 */

 /** @defgroup DAO_STREAM_DATA_MODE DAO channel usage
 * @brief    Stream enable/disable definitions for left and right channels
 * @{
 */
#define DAO_DATA_STEREO  ((uint32_t)0x00000000U) /*!< Stereo data mode */
#define DAO_DATA_MONO    ((uint32_t)DAO_CFGR_MONO) /*!< Mono data mode */

typedef enum
  {
    HAL_DAO_CHANNEL_SHUTDOWN = 0x00U,   /*!< All channels disabled */
    HAL_DAO_CHANNEL_MONO_L = 0x01U,   /*!< Left channel only */
    HAL_DAO_CHANNEL_MONO_R = 0x02U, /*!< Right channel only */
    HAL_DAO_CHANNEL_STEREO = 0x03U, /*!< Both channels enabled */
  } HAL_DAO_Channel_e;
/**
 * @}
 */

  /** @defgroup DAO_XO_SEL_PWM_MODULATOR
 * @brief    PWM modulator selection for LO/BO path
 * @{
 */
#define DAO_LO_SEL_PWM_MODULATOR_MERCURY ((uint32_t)0x00000000U) /*!< LO uses Mercury modulator */
#define DAO_LO_SEL_PWM_MODULATOR_TITANIUM ((uint32_t)DAO_SAPTHCR_LOSEL) /*!< LO uses Titanium modulator */

#define DAO_BO_SEL_PWM_MODULATOR_TITANIUM ((uint32_t)0x00000000U) /*!< BO uses Titanium modulator */
#define DAO_BO_SEL_PWM_MODULATOR_MERCURY  ((uint32_t)DAO_SBPTHCR_BOSEL) /*!< BO uses Mercury modulator */

  typedef enum
  {
    PWM_MODULATOR_INVALID = 0, /*!< Invalid PWM modulator selection */
    PWM_MODULATOR_MERCURY = 1, /*!< Mercury modulator (LO path) */
    PWM_MODULATOR_TITANIUM = 2, /*!< Titanium modulator (BO path) */
  } PWM_Modulator_Type_e;

typedef struct __DAO_OUTPUT_MUX_CONFIG{
  PWM_Modulator_Type_e PwmModulator; /*!< PWM modulator type */
  uint32_t SSC_Mode; /*!< Spread Spectrum Clocking mode */
  uint8_t PositiveStucking; /*!< Positive PWM pin stuck-to-zero control */
  uint8_t NegativeStucking; /*!< Negative PWM pin stuck-to-zero control */
} DAO_Output_Mux_Config_TypeDef;
/**
 * @}
 */


   /** @defgroup DAO_MODULATOR_PIN_FORCE
 * @brief    PWM pin force/release controls
 * @{
 */
#define DAO_MERCURY_POS_STUCKING_ZERO_DISABLE ((uint32_t)0x00000000U) /*!< Mercury positive PWM free-run */
#define DAO_MERCURY_POS_STUCKING_ZERO_ENABLE  ((uint32_t)DAO_SAPTHCR_SAPOSPINDIS) /*!< Mercury positive PWM stuck at zero */
#define DAO_MERCURY_NEG_STUCKING_ZERO_DISABLE ((uint32_t)0x00000000U) /*!< Mercury negative PWM free-run */
#define DAO_MERCURY_NEG_STUCKING_ZERO_ENABLE  ((uint32_t)DAO_SAPTHCR_SANEGPINDIS) /*!< Mercury negative PWM stuck at zero */


#define DAO_TITANIUM_POS_STUCKING_ZERO_DISABLE ((uint32_t)0x00000000U) /*!< Titanium positive PWM free-run */
#define DAO_TITANIUM_POS_STUCKING_ZERO_ENABLE  ((uint32_t)DAO_SBPTHCR_SBPOSPINDIS) /*!< Titanium positive PWM stuck at zero */
#define DAO_TITANIUM_NEG_STUCKING_ZERO_DISABLE ((uint32_t)0x00000000U) /*!< Titanium negative PWM free-run */
#define DAO_TITANIUM_NEG_STUCKING_ZERO_ENABLE  ((uint32_t)DAO_SBPTHCR_SBNEGPINDIS) /*!< Titanium negative PWM stuck at zero */
/**
 * @}
 */ 

#define IS_DAO_CHANNEL_MODE(MODE) (((MODE) == HAL_DAO_CHANNEL_SHUTDOWN) || \
                                   ((MODE) == HAL_DAO_CHANNEL_MONO_L) || \
                                   ((MODE) == HAL_DAO_CHANNEL_MONO_R) || \
                                   ((MODE) == HAL_DAO_CHANNEL_STEREO))



/** @defgroup DAO_STREAM_X_CHANNEL_GAIN Stream channel gain bits
 * @brief    Bit masks used to configure digital gain for each stream channel
 * @{
 */
#define DAO_STREAM_A_LEFT_GAIN  ((uint32_t)DAO_SALDG_SALGAIN) /*!< Stream A left gain mask */
#define DAO_STREAM_A_RIGHT_GAIN ((uint32_t)DAO_SARDG_SAGAIN) /*!< Stream A right gain mask */
#define DAO_STREAM_B_LEFT_GAIN  ((uint32_t)DAO_SBLDG_BGAINL) /*!< Stream B left gain mask */
#define DAO_STREAM_B_RIGHT_GAIN ((uint32_t)DAO_SBRDG_SBRGAIN) /*!< Stream B right gain mask */
/**
 * @}
 */ 

/** @defgroup DAO_DATA_RECEIVE_MODE DAO data reception mode
 * @brief    Enable or disable DMA for DAO transfers
 * @{
 */
#define DAO_DMA_DISABLE  ((uint32_t)0x00000000U)  /*!< DMA disabled */
#define DAO_DMA_ENABLE   ((uint32_t)DAO_CFGR_DMAEN) /*!< DMA enabled */
/**
 * @}
 */ 




 /** @defgroup DAO_Interrupts_FORMAT_Definition DAO interrupt signal format
 * @brief    Level or pulse format for interrupt signalling
 * @{
  */
  #define DAO_IT_SIGNAL_FORMAT_HIGH_LEVEL       ((uint32_t)0x00000000U)   /*!< High level interrupt */
  #define DAO_IT_SIGNAL_FORMAT_LOW_LEVEL        ((uint32_t)DAO_ICR_INTFORM_0) /*!< Low level interrupt */
  #define DAO_IT_SIGNAL_FORMAT_HIGH_PULSE       ((uint32_t)DAO_ICR_INTFORM_1) /*!< High pulse interrupt */
  #define DAO_IT_SIGNAL_FORMAT_LOW_PULSE        ((uint32_t)(DAO_ICR_INTFORM_1 | DAO_ICR_INTFORM_0)) /*!< Low pulse interrupt */
  /**
  * @}
  */
 
  
 /** @defgroup DAO_Block_Interrupts_Definition DAO Block Interrupts Definition
 * @{
  */
  #define DAO_IT_DATA_THRESHOLD       DAO_IER2_FTHIE /* FIFO len: 8samples, half ??? */
  #define DAO_IT_DATA_EMPTY           DAO_IER2_TXEIE

  #define DAO_IT_CLOCK_UNLOCK         DAO_IMR_MCKUNLKMSK
  /**
  * @}
  */
  
  /** @defgroup DAO_Block_Flags_Definition  DAO Block Flags Definition
  * @{
    */
    #define DAO_FLAG_DATA_THRESHOLD     DAO_ISR2_FTHF /* FIFO len: 8samples, half ??? */
    #define DAO_FLAG_DATA_EMPTY         DAO_ISR2_TXEF

    #define DAO_FLAG_CLOCK_UNLOCK       DAO_IFR_MCKUNLKSTS
/**
 * @}
 */

  /** @defgroup DAO_Status_Definition  DAO Block Status Definition
  * @{
    */
    #define DAO_STATUS_IRQPENDING      DAO_SR_IRQSTAT /*!< IRQ pending status */
    #define DAO_STATUS_STREAM_A_MUTE    DAO_SMSR_SASMUTESTS /*!< Stream A mute status */
    #define DAO_STATUS_STREAM_B_MUTE    DAO_SMSR_SBSMUTESTS /*!< Stream B mute status */
    
    #define DAO_STATUS_UNKNOWN_FS       DAO_MCKSR_FSERRSTS /*!< Unknown frame sync status */
    #define DAO_STATUS_MCLK             DAO_MCKSR_MCKLKSTS /*!< Master clock lock status */
/**
 * @}
 */


/** @defgroup DAO content bit-field definition
 * @{
 */
#define DAO_CONTEXT_FLAG_MCKSETTLE_BITPOS (0) /*!< settle down  */
#define DAO_CONTEXT_FLAG_TITANIUM_SSC_POS (1)       /*!< settle down  */
#define DAO_CONTEXT_FLAG_SA_DRCEN_POS (4)        /*!< settle down  */
#define DAO_CONTEXT_FLAG_SB_DRCEN_POS (5)        /*!< settle down  */

#define DAO_CONTEXT_FLAG_SA_LEFTEN_POS (8)       /*!< settle down  */
#define DAO_CONTEXT_FLAG_SA_RIGHTEN_POS (9)      /*!< settle down */
#define DAO_CONTEXT_FLAG_SB_LEFTEN_POS (10)       /*!< settle down  */
#define DAO_CONTEXT_FLAG_SB_RIGHTEN_POS (11)      /*!< settle down */

// #define DAO_CONTEXT_FLAG_SA_LRSWAP_POS (10)       /*!< settle down  */
// #define DAO_CONTEXT_FLAG_SB_LRSWAP_POS (11)       /*!< settle down  */

#define DAO_CONTEXT_FLAG_SA_LSOFTMUTE_POS (12)   /*!< settle down  */
#define DAO_CONTEXT_FLAG_SA_RSOFTMUTE_POS (13)   /*!< settle down  */
#define DAO_CONTEXT_FLAG_SB_LSOFTMUTE_POS (14)   /*!< settle down  */
#define DAO_CONTEXT_FLAG_SB_RSOFTMUTE_POS (15)   /*!< settle down  */

#define DAO_CONTEXT_FLAG_MCKSETTLE ((uint32_t)0x00000001 << DAO_CONTEXT_FLAG_MCKSETTLE_BITPOS) /*!< settle down  */
#define DAO_CONTEXT_FLAG_TITANIUM_SSC_MSK ((uint32_t)0x00000007 << DAO_CONTEXT_FLAG_TITANIUM_SSC_POS)
#define DAO_CONTEXT_FLAG_TITANIUM_SSC_OFF ((uint32_t)0x00000000 << DAO_CONTEXT_FLAG_TITANIUM_SSC_POS)
#define DAO_CONTEXT_FLAG_TITANIUM_SSC_1 ((uint32_t)0x00000001 << DAO_CONTEXT_FLAG_TITANIUM_SSC_POS)
#define DAO_CONTEXT_FLAG_TITANIUM_SSC_2 ((uint32_t)0x00000002 << DAO_CONTEXT_FLAG_TITANIUM_SSC_POS)
#define DAO_CONTEXT_FLAG_TITANIUM_SSC_3 ((uint32_t)0x00000003 << DAO_CONTEXT_FLAG_TITANIUM_SSC_POS)
#define DAO_CONTEXT_FLAG_TITANIUM_SSC_4 ((uint32_t)0x00000004 << DAO_CONTEXT_FLAG_TITANIUM_SSC_POS)
#define DAO_CONTEXT_FLAG_TITANIUM_SSC_5 ((uint32_t)0x00000005 << DAO_CONTEXT_FLAG_TITANIUM_SSC_POS)


#define DAO_CONTEXT_FLAG_SA_DRCEN ((uint32_t)0x00000001 << DAO_CONTEXT_FLAG_SA_DRCEN_POS)
#define DAO_CONTEXT_FLAG_SB_DRCEN ((uint32_t)0x00000001 << DAO_CONTEXT_FLAG_SB_DRCEN_POS)

#define DAO_CONTEXT_FLAG_SA_LEFTEN ((uint32_t)0x00000001 << DAO_CONTEXT_FLAG_SA_LEFTEN_POS)
#define DAO_CONTEXT_FLAG_SA_RIGHTEN ((uint32_t)0x00000001 << DAO_CONTEXT_FLAG_SA_RIGHTEN_POS)
#define DAO_CONTEXT_FLAG_SB_LEFTEN ((uint32_t)0x00000001 << DAO_CONTEXT_FLAG_SB_LEFTEN_POS)
#define DAO_CONTEXT_FLAG_SB_RIGHTEN ((uint32_t)0x00000001 << DAO_CONTEXT_FLAG_SB_RIGHTEN_POS)
#define DAO_CONTEXT_FLAG_SA_CHANNELEN_MASK ((uint32_t)0x00000003 << DAO_CONTEXT_FLAG_SA_LEFTEN_POS)
#define DAO_CONTEXT_FLAG_SB_CHANNELEN_MASK ((uint32_t)0x00000003 << DAO_CONTEXT_FLAG_SB_LEFTEN_POS)


// #define DAO_CONTEXT_FLAG_SA_LRSWAP ((uint32_t)0x00000001 << DAO_CONTEXT_FLAG_SA_LRSWAP_POS)
// #define DAO_CONTEXT_FLAG_SB_LRSWAP ((uint32_t)0x00000001 << DAO_CONTEXT_FLAG_SB_LRSWAP_POS)

#define DAO_CONTEXT_FLAG_SA_LSOFTMUTE ((uint32_t)0x00000001 << DAO_CONTEXT_FLAG_SA_LSOFTMUTE_POS)
#define DAO_CONTEXT_FLAG_SA_RSOFTMUTE ((uint32_t)0x00000001 << DAO_CONTEXT_FLAG_SA_RSOFTMUTE_POS)
#define DAO_CONTEXT_FLAG_SB_LSOFTMUTE ((uint32_t)0x00000001 << DAO_CONTEXT_FLAG_SB_LSOFTMUTE_POS)
#define DAO_CONTEXT_FLAG_SB_RSOFTMUTE ((uint32_t)0x00000001 << DAO_CONTEXT_FLAG_SB_RSOFTMUTE_POS)
#define DAO_CONTEXT_FLAG_SA_SOFTMUTE_MASK ((uint32_t)0x00000003 << DAO_CONTEXT_FLAG_SA_LSOFTMUTE_POS)
#define DAO_CONTEXT_FLAG_SB_SOFTMUTE_MASK ((uint32_t)0x00000003 << DAO_CONTEXT_FLAG_SB_LSOFTMUTE_POS)
#define DAO_CONTEXT_FLAG_SX_SOFTMUTE_MASK ((uint32_t)0x0000000F << DAO_CONTEXT_FLAG_SA_LSOFTMUTE_POS)
  /**
   * @}
   */

  /* Exported types ------------------------------------------------------------*/
  /** @defgroup DAO_Exported_Types DAO Exported Types
   * @{
   */

  /** @defgroup DAO_PDM_Structure_definition DAO PDM Structure definition
   * @brief  DAO PDM Init structure definition
   * @{
   */
  typedef struct __DAO_DRCInitTypeDef
  {
    FunctionalState activation; /*!< Enable/disable PDM interface */
    uint8_t compress_threshold_L;
    uint8_t compress_ratio_L;

    uint8_t compress_threshold_R;
    uint8_t compress_ratio_R;

  } DAO_DRCInitTypeDef;

  /**
   * @}
   */

  /** @defgroup DAO_Init_Structure_definition DAO Init Structure definition
   * @brief  DAO Init Structure definition
   * @{
   */
  typedef struct __DAO_InitTypeDef
  {
    uint32_t Mclk;
        
    HAL_DAO_AudioInterface_e AudioInterface; /*!< samples source, 0:parallel 1:I2S_PAD 2:ADC */

    uint32_t SampleRate; /*!< Specifies the audio frequency sampling.
                              This parameter can be a value of @ref DAO_Audio_Frequency */
    uint32_t DataSize;  /*!< Specifies the audio sample bits.
                              This parameter can be a value of @ref DAO_DataSize */
    uint32_t DataPacked; /*!< Specifies the audio samples in buffer is packed 24bits or 
                              extend to 32bits with 0x00 in msb byte in source buffer */

    uint32_t MonoData; /*!< Specifies if the mono or stereo mode is selected. */
    
    HAL_DAO_Channel_e ChannelModeSA; /*!< Specifies if the mono or stereo mode is selected. */
    HAL_DAO_Channel_e ChannelModeSB; /*!< Specifies if the mono or stereo mode is selected. */

    DAO_Output_Mux_Config_TypeDef LO; /* !< Data path selection, Mercury or Titanium */
    DAO_Output_Mux_Config_TypeDef BO; /* !< Data path selection, Mercury or Titanium */

    int8_t LeftGainSA;  /*!< Specifies the digital gain of Stream-A left channel */
    int8_t RightGainSA; /*!< Specifies the digital gain of Stream-A right channel */
    int8_t LeftGainSB;  /*!< Specifies the digital gain of Stream-B left channel */
    int8_t RightGainSB; /*!< Specifies the digital gain of Stream-B right channel */

    DAO_DRCInitTypeDef *DrcCfgSA; /*!< Specifies the setting of Stream-A's DRC, 
                                       shared same setting between left and right channel */
    DAO_DRCInitTypeDef *DrcCfgSB; /*!< Specifies the setting of Stream-B's DRC, 
                                       shared same setting between left and right channel */

  } DAO_InitTypeDef;
  /**
   * @}
   */

  /**
   * @brief  DAO Callback prototype
   */
  typedef void (*DAOcallback)(void);

  /**
   * @}
   */

  /** @defgroup DAO_Handle_Structure_definition DAO Handle Structure definition
   * @brief  DAO handle Structure definition
   * @{
   */
  typedef struct __DAO_HandleTypeDef
  {
    DAO_TypeDef *Instance; /*!< DAO Blockx registers base address */

    DAO_InitTypeDef Init; /*!< DAO communication parameters */

    uint8_t *pBuffPtr; /*!< Pointer to DAO transfer Buffer */

    uint16_t XferSize; /*!< DAO transfer size */

    uint16_t XferCount; /*!< DAO transfer counter */
  #if defined(HAL_DMA_MODULE_ENABLED)
    DMA_HandleTypeDef *hdmatx; /*!< DAO Tx DMA handle parameters */
#endif /* HAL_DMA_MODULE_ENABLED */

    uint32_t context; /*!< dao context */

    void (*InterruptServiceRoutine)(struct __DAO_HandleTypeDef *hdao); /* function pointer for IRQ handler */

    HAL_LockTypeDef Lock; /*!< DAO locking object */

    __IO HAL_DAO_StateTypeDef State; /*!< DAO communication state */

    __IO uint32_t ErrorCode; /*!< DAO Error code */

#if (USE_HAL_DAO_REGISTER_CALLBACKS == 1)
    void (*TxCpltCallback)(struct __DAO_HandleTypeDef *hdao); /*!< DAO transmit complete callback */
    void (*ErrorCallback)(struct __DAO_HandleTypeDef *hdao);     /*!< DAO error callback */
    void (*MspInitCallback)(struct __DAO_HandleTypeDef *hdao);   /*!< DAO MSP init callback */
    void (*MspDeInitCallback)(struct __DAO_HandleTypeDef *hdao); /*!< DAO MSP de-init callback */
#endif /* USE_HAL_DAO_REGISTER_CALLBACKS */
  } DAO_HandleTypeDef;

#if (USE_HAL_DAO_REGISTER_CALLBACKS == 1)
  /**
   * @brief  DAO callback ID enumeration definition
   */
  typedef enum
  {
    HAL_DAO_RX_COMPLETE_CB_ID = 0x00U,     /*!< DAO receive complete callback ID */
    HAL_DAO_RX_HALFCOMPLETE_CB_ID = 0x01U, /*!< DAO receive half complete callback ID */
    HAL_DAO_TX_COMPLETE_CB_ID = 0x02U,     /*!< DAO transmit complete callback ID */
    HAL_DAO_TX_HALFCOMPLETE_CB_ID = 0x03U, /*!< DAO transmit half complete callback ID */
    HAL_DAO_ERROR_CB_ID = 0x04U,           /*!< DAO error callback ID */
    HAL_DAO_MSPINIT_CB_ID = 0x05U,         /*!< DAO MSP init callback ID */
    HAL_DAO_MSPDEINIT_CB_ID = 0x06U        /*!< DAO MSP de-init callback ID */
  } HAL_DAO_CallbackIDTypeDef;

  /**
   * @brief  DAO callback pointer definition
   */
  typedef void (*pDAO_CallbackTypeDef)(DAO_HandleTypeDef *hdao);
#endif /* USE_HAL_DAO_REGISTER_CALLBACKS */
/**
 * @}
 */

/**
 * @}
 */

/* Exported constants --------------------------------------------------------*/
/** @defgroup DAO_Exported_Constants DAO Exported Constants
 * @{
 */


/**
 * @}
 */

/* Exported macro ------------------------------------------------------------*/
/** @defgroup DAO_Exported_Macros DAO Exported Macros
 * @brief macros to handle interrupts and specific configurations
 * @{
 */

/** @brief Reset DAO handle state.
 * @param  __HANDLE__ specifies the DAO Handle.
 * @retval None
 */
#if (USE_HAL_DAO_REGISTER_CALLBACKS == 1)
#define __HAL_DAO_RESET_HANDLE_STATE(__HANDLE__) \
  do                                             \
  {                                              \
    (__HANDLE__)->State = HAL_DAO_STATE_RESET;   \
    (__HANDLE__)->MspInitCallback = NULL;        \
    (__HANDLE__)->MspDeInitCallback = NULL;      \
  } while (0)
#else
#define __HAL_DAO_RESET_HANDLE_STATE(__HANDLE__) ((__HANDLE__)->State = HAL_DAO_STATE_RESET)
#endif /* USE_HAL_DAO_REGISTER_CALLBACKS */

/** @brief  Enable DAO.
 * @param  __HANDLE__ specifies the DAO Handle.
 * @retval None
 */
#define __HAL_DAO_ACTIVATE(__HANDLE__) ((__HANDLE__)->Instance->CR &= ~(DAO_CR_DIGSTDBYEN))

/** @brief  Disable DAO.
 * @param  __HANDLE__ specifies the DAO Handle.
 * @retval None
 */
#define __HAL_DAO_STANDBY(__HANDLE__) ((__HANDLE__)->Instance->CR |= DAO_CR_DIGSTDBYEN)


// #define __HAL_DAO_POWERON(__HANDLE__) \
//     ((__HANDLE__)->Instance->CR &=  ~(DAO_CR_SLPEN | DAO_CR_STDBYEN | DAO_CR_DIGSTDBYEN));

// #define __HAL_DAO_SHUTDOWN(__HANDLE__) \
//     ((__HANDLE__)->Instance->CR |=  (DAO_CR_SLPEN | DAO_CR_STDBYEN | DAO_CR_DIGSTDBYEN));

/** @brief  stream A left channel soft mute.
 * @param  __HANDLE__ specifies the DAO Handle.
 * @retval None
 */
#define __HAL_DAO_STREAM_A_LCH_MUTE(__HANDLE__) ((__HANDLE__)->Instance->SALDG |= DAO_SALDG_SALSMUTE)
#define __HAL_DAO_STREAM_B_LCH_MUTE(__HANDLE__) ((__HANDLE__)->Instance->SBLDG |= DAO_SBLDG_SBLSMUTE)

/** @brief  left channel soft un-mute.
 * @param  __HANDLE__ specifies the DAO Handle.
 * @retval None
 */
#define __HAL_DAO_STREAM_A_LCH_UNMUTE(__HANDLE__) ((__HANDLE__)->Instance->SALDG &= ~(DAO_SALDG_SALSMUTE))
#define __HAL_DAO_STREAM_B_LCH_UNMUTE(__HANDLE__) ((__HANDLE__)->Instance->SBLDG &= ~(DAO_SBLDG_SBLSMUTE))

/** @brief  right channel soft mute.
 * @param  __HANDLE__ specifies the DAO Handle.
 * @retval None
 */
#define __HAL_DAO_STREAM_A_RCH_MUTE(__HANDLE__) ((__HANDLE__)->Instance->SARDG |= DAO_SARDG_SARSMUTE)
#define __HAL_DAO_STREAM_B_RCH_MUTE(__HANDLE__) ((__HANDLE__)->Instance->SBRDG |= DAO_SBRDG_SBRSMUTE)

/** @brief  right channel soft un-mute.
 * @param  __HANDLE__ specifies the DAO Handle.
 * @retval None
 */
#define __HAL_DAO_STREAM_A_RCH_UNMUTE(__HANDLE__) ((__HANDLE__)->Instance->SARDG &= ~(DAO_SARDG_SARSMUTE))
#define __HAL_DAO_STREAM_B_RCH_UNMUTE(__HANDLE__) ((__HANDLE__)->Instance->SBRDG &= ~(DAO_SBRDG_SBRSMUTE))



/** @brief  modulator(Mercury) pwm pin force to zero
 * @param  __HANDLE__ specifies the DAO Handle.
 * @retval None
 */
#define __HAL_DAO_MERCURY_PWM_POSITIVE_FORCE_ZERO(__HANDLE__) ((__HANDLE__)->Instance->SAPTHCR |= DAO_SAPTHCR_SAPOSPINDIS)
#define __HAL_DAO_MERCURY_PWM_NEGATIVE_FORCE_ZERO(__HANDLE__) ((__HANDLE__)->Instance->SAPTHCR |= DAO_SAPTHCR_SANEGPINDIS)
#define __HAL_DAO_MERCURY_PWM_FORCE_ZERO(__HANDLE__) ((__HANDLE__)->Instance->SAPTHCR |= (DAO_SAPTHCR_SAPOSPINDIS | DAO_SAPTHCR_SANEGPINDIS))  

/** @brief  modulator(Titanium) pwm pin force to zero
 * @param  __HANDLE__ specifies the DAO Handle.
 * @retval None
 */
#define __HAL_DAO_TITANIUM_PWM_POSITIVE_FORCE_ZERO(__HANDLE__) ((__HANDLE__)->Instance->SBPTHCR |= DAO_SBPTHCR_SBPOSPINDIS)
#define __HAL_DAO_TITANIUM_PWM_NEGATIVE_FORCE_ZERO(__HANDLE__) ((__HANDLE__)->Instance->SBPTHCR |= DAO_SBPTHCR_SBNEGPINDIS)
#define __HAL_DAO_TITANIUM_PWM_FORCE_ZERO(__HANDLE__) ((__HANDLE__)->Instance->SBPTHCR |= (DAO_SBPTHCR_SBPOSPINDIS | DAO_SBPTHCR_SBNEGPINDIS))

/** @brief  modulator(Mercury) pwm pin force free-run
 * @param  __HANDLE__ specifies the DAO Handle.
 * @retval None
 */
#define __HAL_DAO_LO_PWM_POSITIVE_RELEASED(__HANDLE__) ((__HANDLE__)->Instance->SAPTHCR &= ~(DAO_SAPTHCR_SAPOSPINDIS))
#define __HAL_DAO_LO_PWM_NEGATIVE_RELEASED(__HANDLE__) ((__HANDLE__)->Instance->SAPTHCR &= ~(DAO_SAPTHCR_SANEGPINDIS))
#define __HAL_DAO_LO_PWM_RELEASED(__HANDLE__) ((__HANDLE__)->Instance->SAPTHCR &= ~(DAO_SAPTHCR_SAPOSPINDIS | DAO_SAPTHCR_SANEGPINDIS))

/** @brief  modulator(Titanium) pwm pin free-run
 * @param  __HANDLE__ specifies the DAO Handle.
 * @retval None
 */
#define __HAL_DAO_BO_PWM_POSITIVE_RELEASED(__HANDLE__) ((__HANDLE__)->Instance->SBPTHCR &= ~(DAO_SBPTHCR_SBPOSPINDIS))
#define __HAL_DAO_BO_PWM_NEGATIVE_RELEASED(__HANDLE__) ((__HANDLE__)->Instance->SBPTHCR &= ~(DAO_SBPTHCR_SBNEGPINDIS))
#define __HAL_DAO_BO_PWM_RELEASED(__HANDLE__) ((__HANDLE__)->Instance->SBPTHCR &= ~(DAO_SBPTHCR_SBPOSPINDIS | DAO_SBPTHCR_SBNEGPINDIS))




/** @brief  Enable the DAO mclk unlock interrupts.
 * @param  __HANDLE__ specifies the DAO Handle.
 * @retval None
 */
#define __HAL_DAO_ENABLE_MCKUNLOCK_IT(__HANDLE__)          \
  do                                                       \
  {                                                        \
    ((__HANDLE__)->Instance->IFR = (DAO_IFR_MCKUNLKSTS));  \
    /* default IRQ format:high level */                    \
    ((__HANDLE__)->Instance->ICR &= ~DAO_IT_SIGNAL_FORMAT_LOW_PULSE);   \
    /* un-mask bit: enable */                              \
    ((__HANDLE__)->Instance->IMR &= ~(DAO_IMR_MCKUNLKMSK)); \
  } while(0);

/** @brief  Disable the DAO mclk unlock interrupts.
 * @param  __HANDLE__ specifies the DAO Handle.
 * @retval None
 */  
#define __HAL_DAO_DISABLE_MCKLOCK_IT(__HANDLE__) ((__HANDLE__)->Instance->IMR |= (DAO_IMR_MCKUNLKMSK))

/** @brief  Check the DAO mclk unlock interrupts.
 * @param  __HANDLE__ specifies the DAO Handle.
 * @retval None
 */
#define __HAL_DAO_GET_MCKUNLOCK_IT_SOURCE(__HANDLE__) ((((__HANDLE__)->Instance->IMR &                \
                                                       (DAO_IMR_MCKUNLKMSK)) == (DAO_IMR_MCKUNLKMSK)) \
                                                         ? RESET                                      \
                                                         : SET)

/** @brief  Get the DAO mclk unlock status.
 * @param  __HANDLE__ specifies the DAO Handle.
 * @retval None
 */
#define __HAL_DAO_GET_MCKLOCK_FLAG(__HANDLE__) ((((__HANDLE__)->Instance->MCKSR) & (DAO_IFR_MCKUNLKSTS)) == (DAO_IFR_MCKUNLKSTS))

/** @brief  Clear the DAO mclk unlock interrupt flag.
 * @param  __HANDLE__ specifies the DAO Handle.
 * @retval None
 */
#define __HAL_DAO_CLEAR_MCKUNLOCK_FLAG(__HANDLE__) ((__HANDLE__)->Instance->IFR = (DAO_IFR_MCKUNLKSTS))

/** @brief  Enable the specified DAO interrupts.
 * @param  __HANDLE__ specifies the DAO Handle.
 * @param  __INTERRUPT__ specifies the interrupt source to enable or disable.
 *         This parameter can be one of the following values:
 *            @arg DAO_IT_OVRFLOW: Overrun underrun interrupt enable
 *            @arg DAO_IT_THRESHOLD:
 *            @arg DAO_IT_EMPTY:
 * @retval None
 */
#define __HAL_DAO_ENABLE_IT(__HANDLE__, __INTERRUPT__) ((__HANDLE__)->Instance->IER2 |= (__INTERRUPT__))

/** @brief  Disable the specified DAO interrupts.
 * @param  __HANDLE__ specifies the DAO Handle.
 * @param  __INTERRUPT__ specifies the interrupt source to enable or disable.
 *         This parameter can be one of the following values:
 *            @arg DAO_IT_OVRFLOW: Overrun underrun interrupt enable
 *            @arg DAO_IT_THRESHOLD:
 *            @arg DAO_IT_EMPTY:
 * @retval None
 */
#define __HAL_DAO_DISABLE_IT(__HANDLE__, __INTERRUPT__) ((__HANDLE__)->Instance->IER2 &= (~(__INTERRUPT__)))

/** @brief  Check whether the specified DAO interrupt source is enabled or not.
 * @param  __HANDLE__ specifies the DAO Handle.
 * @param  __INTERRUPT__ specifies the DAO interrupt source to check.
 *         This parameter can be one of the following values:
 *            @arg DAO_IT_OVRFLOW: Overrun underrun interrupt enable
 *            @arg DAO_IT_THRESHOLD:
 *            @arg DAO_IT_EMPTY:
 * @retval The new state of __INTERRUPT__ (TRUE or FALSE).
 */
#define __HAL_DAO_GET_IT_SOURCE(__HANDLE__, __INTERRUPT__) ((((__HANDLE__)->Instance->IER2 &        \
                                                              (__INTERRUPT__)) == (__INTERRUPT__)) \
                                                                ? SET                              \
                                                                : RESET)

/** @brief  Check whether the specified DAO flag is set or not.
 * @param  __HANDLE__ specifies the DAO Handle.
 * @param  __FLAG__ specifies the flag to check.
 *         This parameter can be one of the following values:
 *            @arg DAO_IT_OVRFLOW: Overrun underrun interrupt enable
 *            @arg DAO_IT_THRESHOLD:
 *            @arg DAO_IT_EMPTY:
 * @retval The new state of __FLAG__ (TRUE or FALSE).
 */
#define __HAL_DAO_GET_FLAG(__HANDLE__, __FLAG__) ((((__HANDLE__)->Instance->ISR2) & (__FLAG__)) == (__FLAG__))

// /** @brief  Clear the specified DAO pending flag.
//  * @param  __HANDLE__ specifies the DAO Handle.
//  * @param  __FLAG__ specifies the flag to check.
//  *          This parameter can be any combination of the following values:
//  *            @arg DAO_IT_OVRFLOW: Overrun underrun interrupt enable
//  *            @arg DAO_IT_THRESHOLD:
//  *            @arg DAO_IT_EMPTY:
//  *
//  * @retval None
//  */
// // #define __HAL_DAO_CLEAR_FLAG(__HANDLE__, __FLAG__) ((__HANDLE__)->Instance->IER2 = (__FLAG__))

// /** @brief  right channel hard un-mute.
// * @param  __HANDLE__ specifies the DAI Handle.
// * @retval None
// */
// #define __HAL_DAO_FLUSH_FIFO(__HANDLE__)                          \
// do                                                              \
// {                                                               \
//   /* __HAL_LOCK(hdai);*/                                        \
//   if ((__HANDLE__)->State == HAL_DAI_STATE_READY)               \
//   {                                                             \
//     uint32_t tmpreg = 0U;                                       \
//     while (((__HANDLE__)->Instance->ISR2 & DAO_ISR2_TXEF) != 0U) \
//     {                                                           \
//       tmpreg = (__HANDLE__)->Instance->DR;                      \
//     }                                                           \
//   }                                                             \
//   /*__HAL_UNLOCK(hdai);*/                                       \
// } while (0U);

// /** @brief  right channel hard un-mute.
//  * @param  __HANDLE__ specifies the DAI Handle.
//  * @retval None
//  */
// #define __HAL_DAO_FLUSH_FIFO_WITHOUT_STATE(__HANDLE__)          \
// do                                                              \
// {                                                               \
//   /* __HAL_LOCK(hdai);*/                                        \
//   /* if ((__HANDLE__)->State == HAL_DAI_STATE_READY) */         \
//   {                                                             \
//     uint32_t tmpreg = 0U;                                       \
//     while (((__HANDLE__)->Instance->ISR2 & DAO_ISR2_TXEF) != 0U) \
//     {                                                           \
//       tmpreg = (__HANDLE__)->Instance->DR;                      \
//     }                                                           \
//   }                                                             \
//   /*__HAL_UNLOCK(hdai);*/                                       \
// } while (0U);

  /**
   * @}
   */

  /* Exported functions --------------------------------------------------------*/
  /** @addtogroup DAO_Exported_Functions
   * @{
   */

  /* Initialization/de-initialization functions  ********************************/
  /** @addtogroup DAO_Exported_Functions_Group1
   * @{
   */
  HAL_StatusTypeDef HAL_DAO_Init(DAO_HandleTypeDef *hdao);
  HAL_StatusTypeDef HAL_DAO_DeInit(DAO_HandleTypeDef *hdao);
  void HAL_DAO_MspInit(DAO_HandleTypeDef *hdao);
  void HAL_DAO_MspDeInit(DAO_HandleTypeDef *hdao);

#if (USE_HAL_DAO_REGISTER_CALLBACKS == 1)
  /* DAO callbacks register/unregister functions ********************************/
  HAL_StatusTypeDef HAL_DAO_RegisterCallback(DAO_HandleTypeDef *hdao,
                                             HAL_DAO_CallbackIDTypeDef CallbackID,
                                             pDAO_CallbackTypeDef pCallback);
  HAL_StatusTypeDef HAL_DAO_UnRegisterCallback(DAO_HandleTypeDef *hdao,
                                               HAL_DAO_CallbackIDTypeDef CallbackID);
#endif /* USE_HAL_DAO_REGISTER_CALLBACKS */
  /**
   * @}
   */

  /* I/O operation functions  ***************************************************/
  /** @addtogroup DAO_Exported_Functions_Group2
   * @{
   */
  /* Blocking mode: Polling */
  HAL_StatusTypeDef HAL_DAO_Transmit(DAO_HandleTypeDef *hdao, uint8_t *pData, uint16_t Size, uint32_t Timeout);

  /* Non-Blocking mode: Interrupt */
  HAL_StatusTypeDef HAL_DAO_Transmit_IT(DAO_HandleTypeDef *hdao, uint8_t *pData, uint16_t Size);

  /* Non-Blocking mode: DMA */
  HAL_StatusTypeDef HAL_DAO_Transmit_DMA(DAO_HandleTypeDef *hdao, uint8_t *pData, uint16_t Size, uint8_t en_IRQ);

  HAL_StatusTypeDef HAL_DAO_DMAPause(DAO_HandleTypeDef *hdao);
  HAL_StatusTypeDef HAL_DAO_DMAResume(DAO_HandleTypeDef *hdao);
  HAL_StatusTypeDef HAL_DAO_DMAStop(DAO_HandleTypeDef *hdao);

  /* Abort function */
  HAL_StatusTypeDef HAL_DAO_Abort(DAO_HandleTypeDef *hdao);

  /* Stream channel and DRC control */
  HAL_StatusTypeDef HAL_DAO_Mute_Stream_A_Channel(DAO_HandleTypeDef *hdao, HAL_DAO_Channel_e ch);
  HAL_StatusTypeDef HAL_DAO_UnMute_Stream_A_Channel(DAO_HandleTypeDef *hdao, HAL_DAO_Channel_e ch);
  HAL_StatusTypeDef HAL_DAO_Volume_Stream_A_Channel(DAO_HandleTypeDef *hdao, HAL_DAO_Channel_e ch, int8_t gain);
  HAL_StatusTypeDef HAL_DAO_Mute_Stream_B_Channel(DAO_HandleTypeDef *hdao, HAL_DAO_Channel_e ch);
  HAL_StatusTypeDef HAL_DAO_UnMute_Stream_B_Channel(DAO_HandleTypeDef *hdao, HAL_DAO_Channel_e ch);
  HAL_StatusTypeDef HAL_DAO_Volume_Stream_B_Channel(DAO_HandleTypeDef *hdao, HAL_DAO_Channel_e ch, int8_t gain);
  HAL_StatusTypeDef HAL_DAO_Stream_A_Set_DRC(DAO_HandleTypeDef *hdao, DAO_DRCInitTypeDef *drc);
  HAL_StatusTypeDef HAL_DAO_Stream_B_Set_DRC(DAO_HandleTypeDef *hdao, DAO_DRCInitTypeDef *drc);

  /* Utility helper */
  uint32_t HAL_DAO_Fill_with_Default(DAO_HandleTypeDef *hdao);

  /* DAO IRQHandler and Callbacks used in non blocking modes (Interrupt and DMA) */
  void HAL_DAO_IRQHandler(DAO_HandleTypeDef *hdao);
  void HAL_DAO_IRQ2Handler(DAO_HandleTypeDef *hdao);
  void HAL_DAO_TxCpltCallback(DAO_HandleTypeDef *hdao);
  void HAL_DAO_TxHalfCpltCallback(DAO_HandleTypeDef *hdao);
  void HAL_DAO_ErrorCallback(DAO_HandleTypeDef *hdao);
  /**
   * @}
   */

  /** @addtogroup DAO_Exported_Functions_Group3
   * @{
   */
  /* Peripheral State functions  ************************************************/
  HAL_DAO_StateTypeDef HAL_DAO_GetState(const DAO_HandleTypeDef *hdao);
  uint32_t HAL_DAO_GetError(const DAO_HandleTypeDef *hdao);
  /**
   * @}
   */

  /**
   * @}
   */

  /* Private macros ------------------------------------------------------------*/
  /** @defgroup DAO_Private_Macros DAO Private Macros
   * @{
   */

  /**
   * @}
   */

  /* Private functions ---------------------------------------------------------*/
  /** @defgroup DAO_Private_Functions DAO Private Functions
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

#endif /* DAO */

#ifdef __cplusplus
}
#endif

#endif /* __PY32H859_HAL_DAO_H__ */
