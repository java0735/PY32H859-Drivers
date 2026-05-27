/**
  ******************************************************************************
  * @file    py32h859_hal_dao.c
  * @author  MCD Application Team
  * @brief   DAO HAL module driver.
  *          This file provides firmware functions to manage the following
  *          functionalities of the Serial Audio Interface (DAO) peripheral:
  *           + Initialization/de-initialization functions
  *           + I/O operation functions
  *           + Peripheral Control functions
  *           + Peripheral State functions
  *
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
  @verbatim
  ==============================================================================
                  ##### How to use this driver #####
  ==============================================================================

  [..]
    The DAO HAL driver can be used as follows:

    (#) Declare a DAO_HandleTypeDef handle structure (eg. DAO_HandleTypeDef hdao).
    (#) Initialize the DAO low level resources by implementing the HAL_DAO_MspInit() API:
        (##) Enable the DAO interface clock.
        (##) DAO pins configuration:
            (+++) Enable the clock for the DAO GPIOs.
            (+++) Configure these DAO pins as alternate function pull-up.
        (##) NVIC configuration if you need to use interrupt process (HAL_DAO_Transmit_IT()
             and HAL_DAO_Receive_IT() APIs):
            (+++) Configure the DAO interrupt priority.
            (+++) Enable the NVIC DAO IRQ handle.

        (##) DMA Configuration if you need to use DMA process (HAL_DAO_Transmit_DMA()
             and HAL_DAO_Receive_DMA() APIs):
            (+++) Declare a DMA handle structure for the Tx/Rx stream.
            (+++) Enable the DMAx interface clock.
            (+++) Configure the declared DMA handle structure with the required Tx/Rx parameters.
            (+++) Configure the DMA Tx/Rx Stream.
            (+++) Associate the initialized DMA handle to the DAO DMA Tx/Rx handle.
            (+++) Configure the priority and enable the NVIC for the transfer complete interrupt on the
                DMA Tx/Rx Stream.

    (#) The initialization can be done by two ways
        (##) Expert mode : Initialize the structures Init, FrameInit and SlotInit and call HAL_DAO_Init().

  [..]
    (@) The specific DAO interrupts (FIFO request and Overrun underrun interrupt)
        will be managed using the macros __HAL_DAO_ENABLE_IT() and __HAL_DAO_DISABLE_IT()
        inside the transmit and receive process.
  [..]
    (@) Make sure that either:
        (+@) PLLDAO1CLK output is configured or
        (+@) PLLDAO2CLK output is configured or
        (+@) PLLDAO3CLK output is configured or
        (+@) External clock source is configured after setting correctly
             the define constant EXTERNAL_DAO1_CLOCK_VALUE or EXTERNAL_DAO2_CLOCK_VALUE
             in the py32h859_hal_conf.h file.

  [..]
    (@) In master Tx mode: enabling the audio block immediately generates the bit clock
        for the external slaves even if there is no data in the FIFO, However FS signal
        generation is conditioned by the presence of data in the FIFO.

  [..]
    (@) In master Rx mode: enabling the audio block immediately generates the bit clock
        and FS signal for the external slaves.

  [..]
    (@) It is mandatory to respect the following conditions in order to avoid bad DAO behavior:
        (+@) First bit Offset <= (SLOT size - Data size)
        (+@) Data size <= SLOT size
        (+@) Number of SLOT x SLOT size = Frame length
        (+@) The number of slots should be even when DAO_FS_CHANNEL_IDENTIFICATION is selected.

  [..]
    Three operation modes are available within this driver :

    *** Polling mode IO operation ***
    =================================
    [..]
      (+) Send an amount of data in blocking mode using HAL_DAO_Transmit()
      (+) Receive an amount of data in blocking mode using HAL_DAO_Receive()

    *** Interrupt mode IO operation ***
    ===================================
    [..]
      (+) Send an amount of data in non-blocking mode using HAL_DAO_Transmit_IT()
      (+) At transmission end of transfer HAL_DAO_TxCpltCallback() is executed and user can
          add his own code by customization of function pointer HAL_DAO_TxCpltCallback()
      (+) Receive an amount of data in non-blocking mode using HAL_DAO_Receive_IT()
      (+) At reception end of transfer HAL_DAO_RxCpltCallback() is executed and user can
          add his own code by customization of function pointer HAL_DAO_RxCpltCallback()
      (+) In case of flag error, HAL_DAO_ErrorCallback() function is executed and user can
          add his own code by customization of function pointer HAL_DAO_ErrorCallback()

    *** DMA mode IO operation ***
    =============================
    [..]
      (+) Send an amount of data in non-blocking mode (DMA) using HAL_DAO_Transmit_DMA()
      (+) At transmission end of transfer HAL_DAO_TxCpltCallback() is executed and user can
          add his own code by customization of function pointer HAL_DAO_TxCpltCallback()
      (+) Receive an amount of data in non-blocking mode (DMA) using HAL_DAO_Receive_DMA()
      (+) At reception end of transfer HAL_DAO_RxCpltCallback() is executed and user can
          add his own code by customization of function pointer HAL_DAO_RxCpltCallback()
      (+) In case of flag error, HAL_DAO_ErrorCallback() function is executed and user can
          add his own code by customization of function pointer HAL_DAO_ErrorCallback()
      (+) Pause the DMA Transfer using HAL_DAO_DMAPause()
      (+) Resume the DMA Transfer using HAL_DAO_DMAResume()
      (+) Stop the DMA Transfer using HAL_DAO_DMAStop()

    *** DAO HAL driver additional function list ***
    ===============================================
    [..]
      Below the list the others API available DAO HAL driver :
      (+) HAL_DAO_FlushTxFifo(): Flush the Tx fifo.
      (+) HAL_DAO_Abort(): Abort the current transfer

    *** DAO HAL driver macros list ***
    ==================================
    [..]
      Below the list of most used macros in DAO HAL driver :

      (+) __HAL_DAO_ENABLE(): Enable the DAO peripheral
      (+) __HAL_DAO_DISABLE(): Disable the DAO peripheral
      (+) __HAL_DAO_ENABLE_IT(): Enable the specified DAO interrupts
      (+) __HAL_DAO_DISABLE_IT(): Disable the specified DAO interrupts
      (+) __HAL_DAO_GET_IT_SOURCE(): Check if the specified DAO interrupt source is
          enabled or disabled
      (+) __HAL_DAO_GET_FLAG(): Check whether the specified DAO flag is set or not

    *** Callback registration ***
    =============================
    [..]
    The compilation define USE_HAL_DAO_REGISTER_CALLBACKS when set to 1
    allows the user to configure dynamically the driver callbacks.
    Use functions HAL_DAO_RegisterCallback() to register a user callback.

    [..]
    Function HAL_DAO_RegisterCallback() allows to register following callbacks:
      (+) TxCpltCallback     : DAO transmit complete.
      (+) ErrorCallback      : DAO error.
      (+) MspInitCallback    : DAO MspInit.
      (+) MspDeInitCallback  : DAO MspDeInit.
    [..]
    This function takes as parameters the HAL peripheral handle, the callback ID
    and a pointer to the user callback function.

    [..]
    Use function HAL_DAO_UnRegisterCallback() to reset a callback to the default
    weak function.
    HAL_DAO_UnRegisterCallback() takes as parameters the HAL peripheral handle,
    and the callback ID.
    [..]
    This function allows to reset following callbacks:
      (+) TxCpltCallback     : DAO transmit complete.
      (+) ErrorCallback      : DAO error.
      (+) MspInitCallback    : DAO MspInit.
      (+) MspDeInitCallback  : DAO MspDeInit.

    [..]
    By default, after the HAL_DAO_Init and if the state is HAL_DAO_STATE_RESET
    all callbacks are reset to the corresponding legacy weak functions:
    examples HAL_DAO_RxCpltCallback(), HAL_DAO_ErrorCallback().
    Exception done for MspInit and MspDeInit callbacks that are respectively
    reset to the legacy weak functions in the HAL_DAO_Init
    and HAL_DAO_DeInit only when these callbacks are null (not registered beforehand).
    If not, MspInit or MspDeInit are not null, the HAL_DAO_Init and HAL_DAO_DeInit
    keep and use the user MspInit/MspDeInit callbacks (registered beforehand).

    [..]
    Callbacks can be registered/unregistered in READY state only.
    Exception done for MspInit/MspDeInit callbacks that can be registered/unregistered
    in READY or RESET state, thus registered (user) MspInit/DeInit callbacks can be used
    during the Init/DeInit.
    In that case first register the MspInit/MspDeInit user callbacks
    using HAL_DAO_RegisterCallback before calling HAL_DAO_DeInit
    or HAL_DAO_Init function.

    [..]
    When the compilation define USE_HAL_DAO_REGISTER_CALLBACKS is set to 0 or
    not defined, the callback registering feature is not available
    and weak callbacks are used.

  @endverbatim
  */

/* Includes ------------------------------------------------------------------*/
#include "py32h8xx_hal.h"

/** @addtogroup PY32H859_HAL_Driver
 * @{
 */

/** @defgroup DAO DAO
 * @brief DAO HAL module driver
 * @{
 */

/* HAL_DAO_MODULE_ENABLED may come from py32h859_hal_conf.h or project-level defines (e.g. Keil). */
#ifdef HAL_DAO_MODULE_ENABLED

/* Private define ------------------------------------------------------------*/
/** @defgroup DAO_Private_Constants  DAO Private Constants
 * @{
 */
#define DAO_DEFAULT_TIMEOUT 4U
#define DAO_LONG_TIMEOUT 1000U
/**
 * @}
 */


static DAO_DRCInitTypeDef s_defaultDrcCfg = {
  .activation = ENABLE,
  .compress_threshold_L = 6, /* -6 dB */
  .compress_ratio_L = 1,     /* x2 */
  .compress_threshold_R = 6, /* -6 dB */
  .compress_ratio_R = 1,     /* x2 */
};


/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
/** @defgroup DAO_Private_Functions  DAO Private Functions
 * @{
 */
static void DAO_Init_Process(DAO_HandleTypeDef *hdao);
static void DAO_FillFifo(DAO_HandleTypeDef *hdao);
static HAL_StatusTypeDef DAO_Disable(DAO_HandleTypeDef *hdao);
static void DAO_Transmit_IT16Bit(DAO_HandleTypeDef *hdao);
static void DAO_Transmit_IT24Or32Bit(DAO_HandleTypeDef *hdao);
static void DAO_TryActivate(DAO_HandleTypeDef *hdao);
static void DAO_ApplyDrcConfig(DAO_HandleTypeDef *hdao, DAO_StreamTypeDef stream, const DAO_DRCInitTypeDef *drc);

/* Optimized helper functions prototypes */
static HAL_StatusTypeDef DAO_ChannelMute(DAO_HandleTypeDef *hdao, DAO_StreamTypeDef stream, HAL_DAO_Channel_e channel);
static HAL_StatusTypeDef DAO_ChannelUnMute(DAO_HandleTypeDef *hdao, DAO_StreamTypeDef stream, HAL_DAO_Channel_e channel);
static HAL_StatusTypeDef DAO_ChannelVolume(DAO_HandleTypeDef *hdao, DAO_StreamTypeDef stream, HAL_DAO_Channel_e channel, int8_t gain);
static void DAO_PWMModulatorConfig(DAO_HandleTypeDef *hdao, DAO_StreamTypeDef stream, const DAO_Output_Mux_Config_TypeDef *pConfig);
static void DAO_PWMForceZero(DAO_HandleTypeDef *hdao, DAO_StreamTypeDef stream);
static void DAO_PWMRelease(DAO_HandleTypeDef *hdao, DAO_StreamTypeDef stream, const DAO_Output_Mux_Config_TypeDef *pConfig);
static void DAO_StreamChannelConfig(DAO_HandleTypeDef *hdao, DAO_StreamTypeDef stream, HAL_DAO_Channel_e channel);

/* HAL_DMA_MODULE_ENABLED may also be enabled by project-level compiler defines. */
#if defined(HAL_DMA_MODULE_ENABLED)
static HAL_StatusTypeDef DAO_SetupTxDma(DAO_HandleTypeDef *hdao);
static HAL_StatusTypeDef DAO_DMAAbortTx(DAO_HandleTypeDef *hdao);
static uint32_t DAO_DMAAbortError(const DAO_HandleTypeDef *hdao);
static void DAO_DMAXTxCplt(DMAX_HandleTypeDef *hdma);
static void DAO_DMAXError(DMAX_HandleTypeDef *hdma);
static void DAO_DMAXAbort(DMAX_HandleTypeDef *hdma);
static void DAO_DMAHTxCplt(DMAH_HandleTypeDef *hdma);
static void DAO_DMAHError(DMAH_HandleTypeDef *hdma);
static void DAO_DMAHAbort(DMAH_HandleTypeDef *hdma);
#endif /* HAL_DMA_MODULE_ENABLED */


static void DAO_TryActivate(DAO_HandleTypeDef *hdao)
{
  if ((hdao != NULL) && ((hdao->Instance->CR & DAO_CR_DIGSTDBYEN) != 0U))
  {
    __HAL_DAO_ACTIVATE(hdao);
  }
}

static void DAO_StartPlayback(DAO_HandleTypeDef *hdao)
{
  if ((hdao != NULL) && ((hdao->Instance->AIFCR & DAO_AUDIOINTF_POWERDOWN) != 0U))
  {
    /* Audio interface setup */
    CLEAR_BIT(hdao->Instance->AIFCR, DAO_AUDIOINTF_POWERDOWN);
  }
}

static void DAO_StopPlayback(DAO_HandleTypeDef *hdao)
{
  if ((hdao != NULL) && ((hdao->Instance->AIFCR & DAO_AUDIOINTF_POWERDOWN) == 0U))
  {
    /* Audio interface setup */
    SET_BIT(hdao->Instance->AIFCR, DAO_AUDIOINTF_POWERDOWN);
  }
}

static void DAO_ApplyDrcConfig(DAO_HandleTypeDef *hdao, DAO_StreamTypeDef stream, const DAO_DRCInitTypeDef *drc)
{
  if (hdao == NULL)
  {
    return;
  }

  if (stream == DAO_STREAM_A)
  {
    if ((drc != NULL) && (drc->activation == ENABLE))
    {
      MODIFY_REG(hdao->Instance->SADRCR0, DAO_SADRCR0_SALDRCTHD_Msk, drc->compress_threshold_L);
      MODIFY_REG(hdao->Instance->SADRCR1, DAO_SADRCR1_SALCOMPRT_Msk, drc->compress_ratio_L);
      MODIFY_REG(hdao->Instance->SADRCR2, DAO_SADRCR2_SARDRCTHD_Msk, drc->compress_threshold_R);
      MODIFY_REG(hdao->Instance->SADRCR3, DAO_SADRCR3_SARCOMPRT_Msk, drc->compress_ratio_R);
      SET_BIT(hdao->Instance->SADRCR, DAO_SADRCR_SADRCEN);
      hdao->context |= DAO_CONTEXT_FLAG_SA_DRCEN;
    }
    else
    {
      CLEAR_BIT(hdao->Instance->SADRCR, DAO_SADRCR_SADRCEN);
      hdao->context &= ~DAO_CONTEXT_FLAG_SA_DRCEN;
    }
    return;
  }

  if (stream == DAO_STREAM_B)
  {
    if ((drc != NULL) && (drc->activation == ENABLE))
    {
      MODIFY_REG(hdao->Instance->SBDRCR0, DAO_SBDRCR0_SBLDRCTHD_Msk, drc->compress_threshold_L);
      MODIFY_REG(hdao->Instance->SBDRCR1, DAO_SBDRCR1_SBLCOMPRT_Msk, drc->compress_ratio_L);
      MODIFY_REG(hdao->Instance->SBDRCR2, DAO_SBDRCR2_SBRDRCTHD_Msk, drc->compress_threshold_R);
      MODIFY_REG(hdao->Instance->SBDRCR3, DAO_SBDRCR3_SBRCOMPRT_Msk, drc->compress_ratio_R);
      SET_BIT(hdao->Instance->SBDRCR, DAO_SBDRCR_SBDRCEN);
      hdao->context |= DAO_CONTEXT_FLAG_SB_DRCEN;
    }
    else
    {
      CLEAR_BIT(hdao->Instance->SBDRCR, DAO_SBDRCR_SBDRCEN);
      hdao->context &= ~DAO_CONTEXT_FLAG_SB_DRCEN;
    }
  }
}



/**
 * @brief Channel mute abstraction - unified for both streams
 */
static HAL_StatusTypeDef DAO_ChannelMute(DAO_HandleTypeDef *hdao, DAO_StreamTypeDef stream, HAL_DAO_Channel_e channel)
{
  if ((hdao == NULL) || !IS_DAO_CHANNEL_MODE(channel))
  {
    return HAL_ERROR;
  }

  if ((channel == HAL_DAO_CHANNEL_MONO_L) || (channel == HAL_DAO_CHANNEL_STEREO))
  {
    if (stream == DAO_STREAM_A)
      __HAL_DAO_STREAM_A_LCH_MUTE(hdao);
    else
      __HAL_DAO_STREAM_B_LCH_MUTE(hdao);
  }

  if ((channel == HAL_DAO_CHANNEL_MONO_R) || (channel == HAL_DAO_CHANNEL_STEREO))
  {
    if (stream == DAO_STREAM_A)
      __HAL_DAO_STREAM_A_RCH_MUTE(hdao);
    else
      __HAL_DAO_STREAM_B_RCH_MUTE(hdao);
  }

  return HAL_OK;
}

/**
 * @brief Channel unmute abstraction - unified for both streams
 */
static HAL_StatusTypeDef DAO_ChannelUnMute(DAO_HandleTypeDef *hdao, DAO_StreamTypeDef stream, HAL_DAO_Channel_e channel)
{
  if ((hdao == NULL) || !IS_DAO_CHANNEL_MODE(channel))
  {
    return HAL_ERROR;
  }

  if ((channel == HAL_DAO_CHANNEL_MONO_L) || (channel == HAL_DAO_CHANNEL_STEREO))
  {
    if (stream == DAO_STREAM_A)
      __HAL_DAO_STREAM_A_LCH_UNMUTE(hdao);
    else
      __HAL_DAO_STREAM_B_LCH_UNMUTE(hdao);
  }

  if ((channel == HAL_DAO_CHANNEL_MONO_R) || (channel == HAL_DAO_CHANNEL_STEREO))
  {
    if (stream == DAO_STREAM_A)
      __HAL_DAO_STREAM_A_RCH_UNMUTE(hdao);
    else
      __HAL_DAO_STREAM_B_RCH_UNMUTE(hdao);
  }

  return HAL_OK;
}

/**
 * @brief Channel volume abstraction
 */
static HAL_StatusTypeDef DAO_ChannelVolume(DAO_HandleTypeDef *hdao, DAO_StreamTypeDef stream, HAL_DAO_Channel_e channel, int8_t gain)
{
  if ((hdao == NULL) || !IS_DAO_CHANNEL_MODE(channel))
  {
    return HAL_ERROR;
  }

  uint32_t gainMask = (stream == DAO_STREAM_A) ? DAO_STREAM_A_LEFT_GAIN : DAO_STREAM_B_LEFT_GAIN;
  uint32_t gainValue = (uint8_t)gain & 0x7fU;

  if ((channel == HAL_DAO_CHANNEL_MONO_L) || (channel == HAL_DAO_CHANNEL_STEREO))
  {
    if (stream == DAO_STREAM_A)
      MODIFY_REG(hdao->Instance->SALDG, gainMask, gainValue);
    else
      MODIFY_REG(hdao->Instance->SBLDG, DAO_STREAM_B_LEFT_GAIN, gainValue);
  }

  if ((channel == HAL_DAO_CHANNEL_MONO_R) || (channel == HAL_DAO_CHANNEL_STEREO))
  {
    if (stream == DAO_STREAM_A)
      MODIFY_REG(hdao->Instance->SARDG, DAO_STREAM_A_RIGHT_GAIN, gainValue);
    else
      MODIFY_REG(hdao->Instance->SBRDG, DAO_STREAM_B_RIGHT_GAIN, gainValue);
  }

  return HAL_OK;
}

/**
 * @brief Configure PWM modulator for the specified stream.
 * @note  This helper reduces duplicated Mercury/Titanium setup code.
 */
static void DAO_PWMModulatorConfig(DAO_HandleTypeDef *hdao, DAO_StreamTypeDef stream, const DAO_Output_Mux_Config_TypeDef *pConfig)
{
  if ((hdao == NULL) || (pConfig == NULL))
  {
    return;
  }

  volatile uint32_t *pPathCtrlReg = (stream == DAO_STREAM_A) ? &hdao->Instance->SAPTHCR : &hdao->Instance->SBPTHCR;
  volatile uint32_t *pStreamBCfgReg = &hdao->Instance->SBCR; /* SSC mode is configured in SBCR */

  if (pConfig->PwmModulator == PWM_MODULATOR_MERCURY)
  {
    if (stream == DAO_STREAM_A)
      CLEAR_BIT(hdao->Instance->SAPTHCR, DAO_LO_SEL_PWM_MODULATOR_TITANIUM);
    else
      SET_BIT(hdao->Instance->SBPTHCR, DAO_BO_SEL_PWM_MODULATOR_MERCURY);

    if (pConfig->PositiveStucking == ENABLE)
    {
      SET_BIT(*pPathCtrlReg, DAO_MERCURY_POS_STUCKING_ZERO_ENABLE);
    }
    if (pConfig->NegativeStucking == ENABLE)
    {
      SET_BIT(*pPathCtrlReg, DAO_MERCURY_NEG_STUCKING_ZERO_ENABLE);
    }
  }
  else if (pConfig->PwmModulator == PWM_MODULATOR_TITANIUM)
  {
    if (stream == DAO_STREAM_A)
      SET_BIT(hdao->Instance->SAPTHCR, DAO_LO_SEL_PWM_MODULATOR_TITANIUM);
    else
      CLEAR_BIT(hdao->Instance->SBPTHCR, DAO_BO_SEL_PWM_MODULATOR_MERCURY);

    /* Configure SSC mode */
    MODIFY_REG(*pStreamBCfgReg, DAO_CONTEXT_FLAG_TITANIUM_SSC_MSK, pConfig->SSC_Mode);

    if (pConfig->PositiveStucking == ENABLE)
    {
      SET_BIT(*pPathCtrlReg, DAO_TITANIUM_POS_STUCKING_ZERO_ENABLE);
    }
    if (pConfig->NegativeStucking == ENABLE)
    {
      SET_BIT(*pPathCtrlReg, DAO_TITANIUM_NEG_STUCKING_ZERO_ENABLE);
    }
  }
}

/**
 * @brief Force PWM output to zero for both channels - unified
 */
static void DAO_PWMForceZero(DAO_HandleTypeDef *hdao, DAO_StreamTypeDef stream)
{
  if (hdao == NULL)
  {
    return;
  }

  if (stream == DAO_STREAM_A)
  {
    __HAL_DAO_MERCURY_PWM_FORCE_ZERO(hdao);
  }
  else
  {
    __HAL_DAO_TITANIUM_PWM_FORCE_ZERO(hdao);
  }
}

/**
 * @brief Release PWM output - unified
 */
static void DAO_PWMRelease(DAO_HandleTypeDef *hdao, DAO_StreamTypeDef stream, const DAO_Output_Mux_Config_TypeDef *pConfig)
{
  if ((hdao == NULL) || (pConfig == NULL))
  {
    return;
  }

  volatile uint32_t *pPathCtrlReg = (stream == DAO_STREAM_A) ? &hdao->Instance->SAPTHCR : &hdao->Instance->SBPTHCR;
  if (pConfig->PwmModulator == PWM_MODULATOR_MERCURY)
  {
    if (pConfig->PositiveStucking != ENABLE)
    {
      CLEAR_BIT(*pPathCtrlReg, DAO_MERCURY_POS_STUCKING_ZERO_ENABLE);
    }
    if (pConfig->NegativeStucking != ENABLE)
    {
      CLEAR_BIT(*pPathCtrlReg, DAO_MERCURY_NEG_STUCKING_ZERO_ENABLE);
    }
  }
  else if (pConfig->PwmModulator == PWM_MODULATOR_TITANIUM)
  {
    if (pConfig->PositiveStucking != ENABLE)
    {
      CLEAR_BIT(*pPathCtrlReg, DAO_TITANIUM_POS_STUCKING_ZERO_ENABLE);
    }
    if (pConfig->NegativeStucking != ENABLE)
    {
      CLEAR_BIT(*pPathCtrlReg, DAO_TITANIUM_NEG_STUCKING_ZERO_ENABLE);
    }
  }

}

/**
 * @brief Configure stream channel (replaces switch case blocks)
 */
static void DAO_StreamChannelConfig(DAO_HandleTypeDef *hdao, DAO_StreamTypeDef stream, HAL_DAO_Channel_e channel)
{
  if (hdao == NULL)
  {
    return;
  }

  volatile uint32_t *pCfgReg = (stream == DAO_STREAM_A) ? 
                               &hdao->Instance->SACR : &hdao->Instance->SBCR;

  uint32_t leftDisable = (stream == DAO_STREAM_A) ? 
                          DAO_CHANNEL_STREAM_A_LEFT_DISABLE : DAO_CHANNEL_STREAM_B_LEFT_DISABLE;
  uint32_t rightDisable = (stream == DAO_STREAM_A) ? 
                           DAO_CHANNEL_STREAM_A_RIGHT_DISABLE : DAO_CHANNEL_STREAM_B_RIGHT_DISABLE;
  uint32_t channelMask = leftDisable | rightDisable;

  switch (channel)
  {
    case HAL_DAO_CHANNEL_SHUTDOWN:
      MODIFY_REG(*pCfgReg, channelMask, channelMask);
      break;
    case HAL_DAO_CHANNEL_MONO_L:
      MODIFY_REG(*pCfgReg, channelMask, rightDisable);
      break;
    case HAL_DAO_CHANNEL_MONO_R:
      MODIFY_REG(*pCfgReg, channelMask, leftDisable);
      break;
    case HAL_DAO_CHANNEL_STEREO:
      MODIFY_REG(*pCfgReg, channelMask, 0U);
      break;
    default:
      break;
  }
}

static inline uint16_t DAO_LoadU16LE(const uint8_t *pbuf)
{
  return (uint16_t)(((uint16_t)pbuf[1] << 8) | pbuf[0]);
}

static inline uint32_t DAO_LoadU24LE(const uint8_t *pbuf)
{
  return (((uint32_t)pbuf[2] << 16) | ((uint32_t)pbuf[1] << 8) | pbuf[0]);
}

static inline uint32_t DAO_LoadU32LE(const uint8_t *pbuf)
{
  return (((uint32_t)pbuf[3] << 24) | ((uint32_t)pbuf[2] << 16) | ((uint32_t)pbuf[1] << 8) | pbuf[0]);
}

/**
 * @brief Write one audio sample to FIFO according to current data format.
 */
static inline void DAO_WriteFifoData(DAO_HandleTypeDef *hdao)
{
  if (hdao->Init.DataSize == DAO_DATASIZE_16BIT)
  {
    hdao->Instance->DR = (uint32_t)DAO_LoadU16LE(hdao->pBuffPtr);
    hdao->pBuffPtr += 2;
  }
  else if (hdao->Init.DataPacked == ENABLE)
  {
    /* 24-bit packed format */
    hdao->Instance->DR = DAO_LoadU24LE(hdao->pBuffPtr);
    hdao->pBuffPtr += 3;
  }
  else
  {
    /* 24-bit or 32-bit unpacked */
    hdao->Instance->DR = DAO_LoadU32LE(hdao->pBuffPtr);
    hdao->pBuffPtr += 4;
  }
}

#if defined(HAL_DMA_MODULE_ENABLED)
static HAL_StatusTypeDef DAO_SetupTxDma(DAO_HandleTypeDef *hdao)
{
  if ((hdao == NULL) || (hdao->hdmatx == NULL))
  {
    return HAL_ERROR;
  }

  if (hdao->hdmatx->hdmax != NULL)
  {
    hdao->hdmatx->hdmax->XferCpltCallback = DAO_DMAXTxCplt;
    hdao->hdmatx->hdmax->XferErrorCallback = DAO_DMAXError;
    hdao->hdmatx->hdmax->XferAbortCallback = DAO_DMAXAbort;
    return HAL_OK;
  }
  else if (hdao->hdmatx->hdmah != NULL)
  {
    hdao->hdmatx->hdmah->XferCpltCallback = DAO_DMAHTxCplt;
    hdao->hdmatx->hdmah->XferErrorCallback = DAO_DMAHError;
    hdao->hdmatx->hdmah->XferAbortCallback = DAO_DMAHAbort;
    return HAL_OK;
  }

  return HAL_ERROR;
}

static uint32_t DAO_DMAAbortError(const DAO_HandleTypeDef *hdao)
{
  if ((hdao == NULL) || (hdao->hdmatx == NULL))
  {
    return 0U;
  }

  if (hdao->hdmatx->hdmax != NULL)
  {
    return hdao->hdmatx->hdmax->ErrorCode;
  }

  if (hdao->hdmatx->hdmah != NULL)
  {
    return hdao->hdmatx->hdmah->ErrorCode;
  }

  return 0U;
}

static HAL_StatusTypeDef DAO_DMAAbortTx(DAO_HandleTypeDef *hdao)
{
  HAL_StatusTypeDef status;
  uint32_t dmaError;

  if ((hdao == NULL) || (hdao->hdmatx == NULL))
  {
    return HAL_OK;
  }

  if ((hdao->hdmatx->hdmax == NULL) && (hdao->hdmatx->hdmah == NULL))
  {
    return HAL_ERROR;
  }

  status = HAL_DMA_Abort(hdao->hdmatx);
  if (status != HAL_OK)
  {
    dmaError = DAO_DMAAbortError(hdao);
    if ((dmaError != HAL_DMAX_ERROR_NO_XFER) && (dmaError != HAL_DMAH_ERROR_NO_XFER))
    {
      hdao->ErrorCode |= HAL_DAO_ERROR_DMA;
      return HAL_ERROR;
    }
  }

  return HAL_OK;
}
#endif /* HAL_DMA_MODULE_ENABLED */


/**
 * @}
 */

/* Exported functions ---------------------------------------------------------*/
/** @defgroup DAO_Exported_Functions DAO Exported Functions
 * @{
 */

/** @defgroup DAO_Exported_Functions_Group1 Initialization and de-initialization functions
  * @brief    Initialization and Configuration functions
  *
@verbatim
 ===============================================================================
             ##### Initialization and de-initialization functions #####
 ===============================================================================
  [..]  This subsection provides a set of functions allowing to initialize and
        de-initialize the DAOx peripheral:

      (+) User must implement HAL_DAO_MspInit() function in which he configures
          all related peripherals resources (CLOCK, GPIO, DMA, IT and NVIC ).

      (+) Call the function HAL_DAO_Init() to configure the selected device with
          the selected configuration:
        (++) MCLK
        (++) Audio Interface
        (++) Data Size
        (++) Audio frequency
        (++) Mono/Stereo mode

      (+) Call the function HAL_DAO_DeInit() to restore the default configuration
          of the selected DAO peripheral.

@endverbatim
  * @{
  */


/**
 * @brief  Initialize the DAO according to the specified parameters.
 *         in the DAO_InitTypeDef structure and initialize the associated handle.
 * @param  hdao pointer to a DAO_HandleTypeDef structure that contains
 *              the configuration information for DAO module.
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DAO_Init(DAO_HandleTypeDef *hdao)
{
  /* Check the DAO handle allocation */
  if (hdao == NULL)
  {
    return HAL_ERROR;
  }

  assert_param(IS_DAO_MCKSEL(hdao->Init.Mclk));
  assert_param(IS_DAO_AUDIOINTF_TYPE(hdao->Init.AudioInterface));
  assert_param(IS_DAO_SUPPORTED_AUDIO_FREQUENCY(hdao->Init.SampleRate));
  assert_param(IS_DAO_DATASIZE(hdao->Init.DataSize));
  assert_param(IS_DAO_CHANNEL_MODE(hdao->Init.ChannelModeSA));
  assert_param(IS_DAO_CHANNEL_MODE(hdao->Init.ChannelModeSB));

  if (hdao->State == HAL_DAO_STATE_RESET)
  {
    __HAL_LOCK(hdao);

#if (USE_HAL_DAO_REGISTER_CALLBACKS == 1)
    if (hdao->MspInitCallback == NULL)
    {
      hdao->MspInitCallback = HAL_DAO_MspInit;
    }
    hdao->MspInitCallback(hdao);
#else
    HAL_DAO_MspInit(hdao);
#endif

    DAO_Init_Process(hdao);
    __HAL_UNLOCK(hdao);
    return HAL_OK;
  }
  return HAL_BUSY;
}

/**
 * @brief  DeInitialize the DAO peripheral.
 * @param  hdao pointer to a DAO_HandleTypeDef structure that contains
 *              the configuration information for DAO module.
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DAO_DeInit(DAO_HandleTypeDef *hdao)
{
  /* Check the DAO handle allocation */
  if (hdao == NULL)
  {
    return HAL_ERROR;
  }

  hdao->State = HAL_DAO_STATE_BUSY;

  /* Disabled All interrupt and clear all the flag */

  /* Disable the DAO */
  if (DAO_Disable(hdao) != HAL_OK)
  {
    /* Reset DAO state to ready */
    hdao->State = HAL_DAO_STATE_READY;

    /* Release Lock */
    __HAL_UNLOCK(hdao);

    return HAL_ERROR;
  }

  /* DeInit the low level hardware: GPIO, CLOCK, NVIC and DMA */
#if (USE_HAL_DAO_REGISTER_CALLBACKS == 1)
  if (hdao->MspDeInitCallback == NULL)
  {
    hdao->MspDeInitCallback = HAL_DAO_MspDeInit;
  }
  hdao->MspDeInitCallback(hdao);
#else
  HAL_DAO_MspDeInit(hdao);
#endif /* USE_HAL_DAO_REGISTER_CALLBACKS */

  /* Initialize the error code */
  hdao->ErrorCode = HAL_DAO_ERROR_NONE;

  /* Initialize the DAO state */
  hdao->State = HAL_DAO_STATE_RESET;

  /* Release Lock */
  __HAL_UNLOCK(hdao);

  return HAL_OK;
}

/**
 * @brief Initialize the DAO MSP.
 * @param  hdao pointer to a DAO_HandleTypeDef structure that contains
 *              the configuration information for DAO module.
 * @retval None
 */
__weak void HAL_DAO_MspInit(DAO_HandleTypeDef *hdao)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hdao);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_DAO_MspInit could be implemented in the user file
   */
}

/**
 * @brief DeInitialize the DAO MSP.
 * @param  hdao pointer to a DAO_HandleTypeDef structure that contains
 *              the configuration information for DAO module.
 * @retval None
 */
__weak void HAL_DAO_MspDeInit(DAO_HandleTypeDef *hdao)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hdao);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_DAO_MspDeInit could be implemented in the user file
   */
}

#if (USE_HAL_DAO_REGISTER_CALLBACKS == 1)
/**
 * @brief  Register a user DAO callback
 *         to be used instead of the weak predefined callback.
 * @param  hdao DAO handle.
 * @param  CallbackID ID of the callback to be registered.
 *         This parameter can be one of the following values:
 *           @arg @ref HAL_DAO_RX_COMPLETE_CB_ID receive complete callback ID.
 *           @arg @ref HAL_DAO_RX_HALFCOMPLETE_CB_ID receive half complete callback ID.
 *           @arg @ref HAL_DAO_TX_COMPLETE_CB_ID transmit complete callback ID.
 *           @arg @ref HAL_DAO_TX_HALFCOMPLETE_CB_ID transmit half complete callback ID.
 *           @arg @ref HAL_DAO_ERROR_CB_ID error callback ID.
 *           @arg @ref HAL_DAO_MSPINIT_CB_ID MSP init callback ID.
 *           @arg @ref HAL_DAO_MSPDEINIT_CB_ID MSP de-init callback ID.
 * @param  pCallback pointer to the callback function.
 * @retval HAL status.
 */
HAL_StatusTypeDef HAL_DAO_RegisterCallback(DAO_HandleTypeDef *hdao,
                                           HAL_DAO_CallbackIDTypeDef CallbackID,
                                           pDAO_CallbackTypeDef pCallback)
{
  HAL_StatusTypeDef status = HAL_OK;

  if (pCallback == NULL)
  {
    /* update the error code */
    hdao->ErrorCode |= HAL_DAO_ERROR_INVALID_CALLBACK;
    /* update return status */
    status = HAL_ERROR;
  }
  else
  {
    if (HAL_DAO_STATE_READY == hdao->State)
    {
      switch (CallbackID)
      {
      case HAL_DAO_TX_COMPLETE_CB_ID:
        hdao->TxCpltCallback = pCallback;
        break;
      case HAL_DAO_ERROR_CB_ID:
        hdao->ErrorCallback = pCallback;
        break;
      case HAL_DAO_MSPINIT_CB_ID:
        hdao->MspInitCallback = pCallback;
        break;
      case HAL_DAO_MSPDEINIT_CB_ID:
        hdao->MspDeInitCallback = pCallback;
        break;
      default:
        /* update the error code */
        hdao->ErrorCode |= HAL_DAO_ERROR_INVALID_CALLBACK;
        /* update return status */
        status = HAL_ERROR;
        break;
      }
    }
    else if (HAL_DAO_STATE_RESET == hdao->State)
    {
      switch (CallbackID)
      {
      case HAL_DAO_MSPINIT_CB_ID:
        hdao->MspInitCallback = pCallback;
        break;
      case HAL_DAO_MSPDEINIT_CB_ID:
        hdao->MspDeInitCallback = pCallback;
        break;
      default:
        /* update the error code */
        hdao->ErrorCode |= HAL_DAO_ERROR_INVALID_CALLBACK;
        /* update return status */
        status = HAL_ERROR;
        break;
      }
    }
    else
    {
      /* update the error code */
      hdao->ErrorCode |= HAL_DAO_ERROR_INVALID_CALLBACK;
      /* update return status */
      status = HAL_ERROR;
    }
  }
  return status;
}

/**
 * @brief  Unregister a user DAO callback.
 *         DAO callback is redirected to the weak predefined callback.
 * @param  hdao DAO handle.
 * @param  CallbackID ID of the callback to be unregistered.
 *         This parameter can be one of the following values:
 *           @arg @ref HAL_DAO_RX_COMPLETE_CB_ID receive complete callback ID.
 *           @arg @ref HAL_DAO_RX_HALFCOMPLETE_CB_ID receive half complete callback ID.
 *           @arg @ref HAL_DAO_TX_COMPLETE_CB_ID transmit complete callback ID.
 *           @arg @ref HAL_DAO_TX_HALFCOMPLETE_CB_ID transmit half complete callback ID.
 *           @arg @ref HAL_DAO_ERROR_CB_ID error callback ID.
 *           @arg @ref HAL_DAO_MSPINIT_CB_ID MSP init callback ID.
 *           @arg @ref HAL_DAO_MSPDEINIT_CB_ID MSP de-init callback ID.
 * @retval HAL status.
 */
HAL_StatusTypeDef HAL_DAO_UnRegisterCallback(DAO_HandleTypeDef *hdao,
                                             HAL_DAO_CallbackIDTypeDef CallbackID)
{
  HAL_StatusTypeDef status = HAL_OK;

  if (HAL_DAO_STATE_READY == hdao->State)
  {
    switch (CallbackID)
    {
    case HAL_DAO_TX_COMPLETE_CB_ID:
      hdao->TxCpltCallback = HAL_DAO_TxCpltCallback;
      break;
    case HAL_DAO_ERROR_CB_ID:
      hdao->ErrorCallback = HAL_DAO_ErrorCallback;
      break;
    case HAL_DAO_MSPINIT_CB_ID:
      hdao->MspInitCallback = HAL_DAO_MspInit;
      break;
    case HAL_DAO_MSPDEINIT_CB_ID:
      hdao->MspDeInitCallback = HAL_DAO_MspDeInit;
      break;
    default:
      /* update the error code */
      hdao->ErrorCode |= HAL_DAO_ERROR_INVALID_CALLBACK;
      /* update return status */
      status = HAL_ERROR;
      break;
    }
  }
  else if (HAL_DAO_STATE_RESET == hdao->State)
  {
    switch (CallbackID)
    {
    case HAL_DAO_MSPINIT_CB_ID:
      hdao->MspInitCallback = HAL_DAO_MspInit;
      break;
    case HAL_DAO_MSPDEINIT_CB_ID:
      hdao->MspDeInitCallback = HAL_DAO_MspDeInit;
      break;
    default:
      /* update the error code */
      hdao->ErrorCode |= HAL_DAO_ERROR_INVALID_CALLBACK;
      /* update return status */
      status = HAL_ERROR;
      break;
    }
  }
  else
  {
    /* update the error code */
    hdao->ErrorCode |= HAL_DAO_ERROR_INVALID_CALLBACK;
    /* update return status */
    status = HAL_ERROR;
  }
  return status;
}
#endif /* USE_HAL_DAO_REGISTER_CALLBACKS */

/**
 * @}
 */

/** @defgroup DAO_Exported_Functions_Group2 IO operation functions
  * @brief    Data transfers functions
  *
@verbatim
  ==============================================================================
                      ##### IO operation functions #####
  ==============================================================================
  [..]
    This subsection provides a set of functions allowing to manage the DAO data
    transfers.

    (+) There are two modes of transfer:
      (++) Blocking mode : The communication is performed in the polling mode.
           The status of all data processing is returned by the same function
           after finishing transfer.
      (++) No-Blocking mode : The communication is performed using Interrupts
           or DMA. These functions return the status of the transfer startup.
           The end of the data processing will be indicated through the
           dedicated DAO IRQ when using Interrupt mode or the DMA IRQ when
           using DMA mode.

    (+) Blocking mode functions are :
      (++) HAL_DAO_Transmit()

    (+) Non Blocking mode functions with Interrupt are :
      (++) HAL_DAO_Transmit_IT()

    (+) Non Blocking mode functions with DMA are :
      (++) HAL_DAO_Transmit_DMA()

    (+) A set of Transfer Complete Callbacks are provided in non Blocking mode:
      (++) HAL_DAO_TxCpltCallback()
      (++) HAL_DAO_ErrorCallback()

@endverbatim
  * @{
  */

/**
 * @brief  Transmit an amount of data in blocking mode.
 * @param  hdao pointer to a DAO_HandleTypeDef structure that contains
 *              the configuration information for DAO module.
 * @param  pData Pointer to data buffer
 * @param  Size Amount of data to be sent
 * @param  Timeout Timeout duration
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DAO_Transmit(DAO_HandleTypeDef *hdao, uint8_t *pData, uint16_t Size, uint32_t Timeout)
{
  uint32_t tickstart;

  if ((hdao == NULL) || (pData == NULL) || (Size == 0U))
  {
    return HAL_ERROR;
  }

  if (hdao->State != HAL_DAO_STATE_READY)
  {
    return HAL_BUSY;
  }

  __HAL_LOCK(hdao);
  tickstart = HAL_GetTick();

  hdao->pBuffPtr = pData;
  hdao->XferCount = Size;
  hdao->State = HAL_DAO_STATE_BUSY;
  hdao->ErrorCode = HAL_DAO_ERROR_NONE;

  DAO_FillFifo(hdao);
  DAO_TryActivate(hdao);
  DAO_StartPlayback(hdao);

  while (hdao->XferCount > 0U)
  {
    if ((hdao->Instance->ISR2 & DAO_ISR2_FTHF_Msk) != DAO_ISR2_FTHF)
    {
      DAO_WriteFifoData(hdao);
      hdao->XferCount--;
    }
    else
    {
      if (((HAL_GetTick() - tickstart) > Timeout) && (Timeout != HAL_MAX_DELAY))
      {
        hdao->ErrorCode |= HAL_DAO_ERROR_TIMEOUT;
        DAO_StopPlayback(hdao);
        DAO_PWMForceZero(hdao, DAO_STREAM_A);
        DAO_PWMForceZero(hdao, DAO_STREAM_B);
        __HAL_DAO_STANDBY(hdao);
        hdao->State = HAL_DAO_STATE_READY;
        __HAL_UNLOCK(hdao);
        return HAL_ERROR;
      }
    }
  }

  hdao->State = HAL_DAO_STATE_READY;
  __HAL_UNLOCK(hdao);
  return HAL_OK;
}

/**
 * @brief  Transmit an amount of data in non-blocking mode with Interrupt.
 * @param  hdao pointer to a DAO_HandleTypeDef structure that contains
 *              the configuration information for DAO module.
 * @param  pData Pointer to data buffer
 * @param  Size Amount of data to be sent
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DAO_Transmit_IT(DAO_HandleTypeDef *hdao, uint8_t *pData, uint16_t Size)
{
  if ((hdao == NULL) || (pData == NULL) || (Size == 0U))
  {
    return HAL_ERROR;
  }

  if (hdao->State == HAL_DAO_STATE_READY)
  {
    /* Process Locked */
    __HAL_LOCK(hdao);

    hdao->pBuffPtr = pData;
    hdao->XferSize = Size;
    hdao->XferCount = Size;
    hdao->ErrorCode = HAL_DAO_ERROR_NONE;
    hdao->State = HAL_DAO_STATE_BUSY;

    if (hdao->Init.DataSize == DAO_DATASIZE_16BIT)
    {
      hdao->InterruptServiceRoutine = DAO_Transmit_IT16Bit;
    }
    else
    {
      hdao->InterruptServiceRoutine = DAO_Transmit_IT24Or32Bit;
    }

    /* Fill the fifo before starting the communication */
    DAO_FillFifo(hdao);

    /* Enable FRQ and OVRUDR interrupts */
    __HAL_DAO_ENABLE_IT(hdao, DAO_IT_DATA_EMPTY);

    DAO_TryActivate(hdao);
    DAO_StartPlayback(hdao);

    /* Process Unlocked */
    __HAL_UNLOCK(hdao);

    return HAL_OK;
  }
  else
  {
    return HAL_BUSY;
  }
}

#if defined(HAL_DMA_MODULE_ENABLED)
/**
 * @brief Pause the audio stream playing from the Media.
 * @param  hdao pointer to a DAO_HandleTypeDef structure that contains
 *              the configuration information for DAO module.
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DAO_DMAPause(DAO_HandleTypeDef *hdao)
{
  if (hdao == NULL)
  {
    return HAL_ERROR;
  }

  /* Process Locked */
  __HAL_LOCK(hdao);

  /* Pause the audio file playing by disabling the DAO DMA requests */
  hdao->Instance->CFGR &= ~DAO_CFGR_DMAEN;

  /* Process Unlocked */
  __HAL_UNLOCK(hdao);

  return HAL_OK;
}

/**
 * @brief Resume the audio stream playing from the Media.
 * @param  hdao pointer to a DAO_HandleTypeDef structure that contains
 *              the configuration information for DAO module.
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DAO_DMAResume(DAO_HandleTypeDef *hdao)
{
  if (hdao == NULL)
  {
    return HAL_ERROR;
  }

  /* Process Locked */
  __HAL_LOCK(hdao);

  /* Enable the DAO DMA requests */
  hdao->Instance->CFGR |= DAO_CFGR_DMAEN;

  DAO_TryActivate(hdao);
  DAO_StartPlayback(hdao);

  /* Process Unlocked */
  __HAL_UNLOCK(hdao);

  return HAL_OK;
}

/**
 * @brief Stop the audio stream playing from the Media.
 * @param  hdao pointer to a DAO_HandleTypeDef structure that contains
 *              the configuration information for DAO module.
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DAO_DMAStop(DAO_HandleTypeDef *hdao)
{
  HAL_StatusTypeDef status = HAL_OK;

  if (hdao == NULL)
  {
    return HAL_ERROR;
  }

  /* Process Locked */
  __HAL_LOCK(hdao);

  /* Disable DAO peripheral */
  if (DAO_Disable(hdao) != HAL_OK)
  {
    status = HAL_ERROR;
  }

  /* Disable the DAO DMA request */
  hdao->Instance->CFGR &= ~DAO_CFGR_DMAEN;

  /* Abort the DAO Tx DMA Stream */
  if ((hdao->State == HAL_DAO_STATE_BUSY) && (hdao->hdmatx != NULL))
  {
    if (DAO_DMAAbortTx(hdao) != HAL_OK)
    {
      status = HAL_ERROR;
    }
  }

  /* Set hdao state to ready */
  hdao->State = HAL_DAO_STATE_READY;

  /* Process Unlocked */
  __HAL_UNLOCK(hdao);

  return status;
}

/**
 * @brief  Transmit an amount of data in non-blocking mode with DMA.
 * @param  hdao pointer to a DAO_HandleTypeDef structure that contains
 *              the configuration information for DAO module.
 * @param  pData Pointer to data buffer
 * @param  Size number of data sample to be sent
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DAO_Transmit_DMA(DAO_HandleTypeDef *hdao, uint8_t *pData, uint16_t Size, uint8_t en_IRQ)
{
  HAL_StatusTypeDef status;

  if ((hdao == NULL) || (pData == NULL) || (Size == 0U) || (hdao->hdmatx == NULL))
  {
    return HAL_ERROR;
  }

  /* Process Locked */
  __HAL_LOCK(hdao);

  if (hdao->State != HAL_DAO_STATE_READY)
  {
    __HAL_UNLOCK(hdao);
    return HAL_BUSY;
  }

  hdao->pBuffPtr = pData;
  hdao->XferSize = Size;
  hdao->XferCount = Size;
  hdao->ErrorCode = HAL_DAO_ERROR_NONE;
  hdao->State = HAL_DAO_STATE_BUSY;

  status = DAO_SetupTxDma(hdao);
  if (status != HAL_OK)
  {
    hdao->State = HAL_DAO_STATE_READY;
    __HAL_UNLOCK(hdao);
    return HAL_ERROR;
  }
  
  if(en_IRQ)
  {
    status = HAL_DMA_Start_IT(hdao->hdmatx, (uint32_t)hdao->pBuffPtr, (uint32_t)&hdao->Instance->DR, hdao->XferSize);
  }
  else
 {
    status = HAL_DMA_Start(hdao->hdmatx, (uint32_t)hdao->pBuffPtr, (uint32_t)&hdao->Instance->DR, hdao->XferSize);
  }

  
  if (status != HAL_OK)
  {
    hdao->ErrorCode |= HAL_DAO_ERROR_DMA;
    hdao->State = HAL_DAO_STATE_READY;
    __HAL_UNLOCK(hdao);
    return HAL_ERROR;
  }

  /* Enable DAO Tx DMA Request */
  hdao->Instance->CFGR |= DAO_CFGR_DMAEN;

  DAO_TryActivate(hdao);
  DAO_StartPlayback(hdao);

  /* Process Unlocked */
  __HAL_UNLOCK(hdao);
  return HAL_OK;
}
#endif /* HAL_DMA_MODULE_ENABLED */

/**
 * @brief Abort the current transfer and disable the DAO.
 * @param  hdao pointer to a DAO_HandleTypeDef structure that contains
 *              the configuration information for DAO module.
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DAO_Abort(DAO_HandleTypeDef *hdao)
{
  HAL_StatusTypeDef status = HAL_OK;

  if (hdao == NULL)
  {
    return HAL_ERROR;
  }

  /* Process Locked */
  __HAL_LOCK(hdao);

  /* Disable DAO peripheral */
  if (DAO_Disable(hdao) != HAL_OK)
  {
    status = HAL_ERROR;
  }

  /* Check DAO DMA is enabled or not */
  if ((hdao->Instance->CFGR & DAO_CFGR_DMAEN_Msk) != 0U)
  {
    /* Disable the DAO DMA request */
    hdao->Instance->CFGR &= ~DAO_CFGR_DMAEN_Msk;

    /* Abort the DAO Tx DMA Stream */
    if ((hdao->State == HAL_DAO_STATE_BUSY) && (hdao->hdmatx != NULL))
    {
      if (DAO_DMAAbortTx(hdao) != HAL_OK)
      {
        status = HAL_ERROR;
      }
    }
  }

  /* Disable all interrupts */
  __HAL_DAO_DISABLE_IT(hdao, DAO_IER2_FTHIE | DAO_IER2_TXEIE);
  __HAL_DAO_DISABLE_MCKLOCK_IT(hdao);

  /* Set state to ready */
  hdao->State = HAL_DAO_STATE_READY;

  /* Process Unlocked */
  __HAL_UNLOCK(hdao);

  return status;
}

/**
 * @brief  Handle DAO interrupt request - MClock unlock detection.
 * @param  hdao pointer to a DAO_HandleTypeDef structure that contains
 *              the configuration information for DAO module.
 * @retval None
 */
void HAL_DAO_IRQHandler(DAO_HandleTypeDef *hdao)
{
  if (hdao == NULL)
  {
    return;
  }

  /* Check for MClock unlock error condition */
  if ((!__HAL_DAO_GET_MCKLOCK_FLAG(hdao)) && (__HAL_DAO_GET_MCKUNLOCK_IT_SOURCE(hdao)))
  {
    /* Mute all channels to prevent audio artifacts */
    DAO_ChannelMute(hdao, DAO_STREAM_A, HAL_DAO_CHANNEL_STEREO);
    DAO_ChannelMute(hdao, DAO_STREAM_B, HAL_DAO_CHANNEL_STEREO);

    /* Force PWM output to zero for safety */
    DAO_PWMForceZero(hdao, DAO_STREAM_A);
    DAO_PWMForceZero(hdao, DAO_STREAM_B);

    /* Clear the flag and set error code */
    __HAL_DAO_CLEAR_MCKUNLOCK_FLAG(hdao);
    hdao->ErrorCode |= HAL_DAO_ERROR_WCKCFG;

#if (USE_HAL_DAO_REGISTER_CALLBACKS == 1)
    if(hdao->ErrorCallback)
      hdao->ErrorCallback(hdao);
#else
    HAL_DAO_ErrorCallback(hdao);
#endif
  }
}

/**
 * @brief Handle DAO FIFO-related interrupt requests.
 * @param hdao pointer to DAO handle.
 * @retval None
 */
void HAL_DAO_IRQ2Handler(DAO_HandleTypeDef *hdao)
{
  if ((hdao == NULL) || (hdao->InterruptServiceRoutine == NULL))
  {
    return;
  }

  uint32_t itFlags = hdao->Instance->ISR2;
  uint32_t itSources = hdao->Instance->IER2;

  if (hdao->State == HAL_DAO_STATE_BUSY)
  {
    /* DAO Fifo request interrupt occurred -----------------------------------*/
    if (((itFlags & DAO_FLAG_DATA_EMPTY) == DAO_FLAG_DATA_EMPTY) && ((itSources & DAO_IT_DATA_EMPTY) == DAO_IT_DATA_EMPTY))
    {
      hdao->InterruptServiceRoutine(hdao);
    }
  }
}



/**
 * @brief Mute Stream A channel(s)
 * @param hdao: pointer to a DAO_HandleTypeDef structure
 * @param ch: channel index @ref HAL_DAO_Channel_e (L/R/Stereo)
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DAO_Mute_Stream_A_Channel(DAO_HandleTypeDef *hdao, HAL_DAO_Channel_e ch)
{
  return DAO_ChannelMute(hdao, DAO_STREAM_A, ch);
}

/**
 * @brief Unmute Stream A channel(s)
 * @param hdao: pointer to a DAO_HandleTypeDef structure
 * @param ch: channel index @ref HAL_DAO_Channel_e (L/R/Stereo)
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DAO_UnMute_Stream_A_Channel(DAO_HandleTypeDef *hdao, HAL_DAO_Channel_e ch)
{
  return DAO_ChannelUnMute(hdao, DAO_STREAM_A, ch);
}

/**
 * @brief Set volume for Stream A channel(s)
 * @param hdao: pointer to a DAO_HandleTypeDef structure
 * @param ch: channel index @ref HAL_DAO_Channel_e (L/R/Stereo)
 * @param gain: gain value, from -64dB to 63dB, step is 1dB, total 256 steps
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DAO_Volume_Stream_A_Channel(DAO_HandleTypeDef *hdao, HAL_DAO_Channel_e ch, int8_t gain)
{
  return DAO_ChannelVolume(hdao, DAO_STREAM_A, ch, gain);
}

/**
 * @brief Mute Stream B channel(s)
 * @param hdao: pointer to a DAO_HandleTypeDef structure
 * @param ch: channel index @ref HAL_DAO_Channel_e (L/R/Stereo)
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DAO_Mute_Stream_B_Channel(DAO_HandleTypeDef *hdao, HAL_DAO_Channel_e ch)
{
  return DAO_ChannelMute(hdao, DAO_STREAM_B, ch);
}

/**
 * @brief Unmute Stream B channel(s)
 * @param hdao: pointer to a DAO_HandleTypeDef structure
 * @param ch: channel index @ref HAL_DAO_Channel_e (L/R/Stereo)
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DAO_UnMute_Stream_B_Channel(DAO_HandleTypeDef *hdao, HAL_DAO_Channel_e ch)
{
  return DAO_ChannelUnMute(hdao, DAO_STREAM_B, ch);
}

/**
 * @brief Set volume for Stream B channel(s)
 * @param hdao: pointer to a DAO_HandleTypeDef structure
 * @param ch: channel index @ref HAL_DAO_Channel_e (L/R/Stereo)
 * @param gain: gain value, from -64dB to 63dB, step is 1dB, total 256 steps
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DAO_Volume_Stream_B_Channel(DAO_HandleTypeDef *hdao, HAL_DAO_Channel_e ch, int8_t gain)
{
  return DAO_ChannelVolume(hdao, DAO_STREAM_B, ch, gain);
}

/**
 * @brief Configure DRC for Stream A.
 * @param hdao pointer to DAO handle.
 * @param drc pointer to DRC configuration.
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DAO_Stream_A_Set_DRC(DAO_HandleTypeDef *hdao, DAO_DRCInitTypeDef *drc)
{
  if ((hdao == NULL) || (drc == NULL))
  {
    return HAL_ERROR;
  }

  if (hdao->State == HAL_DAO_STATE_RESET)
  {
    return HAL_ERROR;
  }

  hdao->Init.DrcCfgSA = drc;
  DAO_ApplyDrcConfig(hdao, DAO_STREAM_A, drc);
  return HAL_OK;
}

/**
 * @brief Configure DRC for Stream B.
 * @param hdao pointer to DAO handle.
 * @param drc pointer to DRC configuration.
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DAO_Stream_B_Set_DRC(DAO_HandleTypeDef *hdao, DAO_DRCInitTypeDef *drc)
{
  if ((hdao == NULL) || (drc == NULL))
  {
    return HAL_ERROR;
  }

  if (hdao->State == HAL_DAO_STATE_RESET)
  {
    return HAL_ERROR;
  }

  hdao->Init.DrcCfgSB = drc;
  DAO_ApplyDrcConfig(hdao, DAO_STREAM_B, drc);
  return HAL_OK;
}

/**
 * @brief Tx Transfer completed callback.
 * @param  hdao pointer to a DAO_HandleTypeDef structure that contains
 *              the configuration information for DAO module.
 * @retval None
 */
__weak void HAL_DAO_TxCpltCallback(DAO_HandleTypeDef *hdao)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hdao);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_DAO_TxCpltCallback could be implemented in the user file
   */
}

/**
 * @brief DAO error callback.
 * @param  hdao pointer to a DAO_HandleTypeDef structure that contains
 *              the configuration information for DAO module.
 * @retval None
 */
__weak void HAL_DAO_ErrorCallback(DAO_HandleTypeDef *hdao)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hdao);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_DAO_ErrorCallback could be implemented in the user file
   */
}

/**
 * @}
 */

/** @defgroup DAO_Exported_Functions_Group3 Peripheral State functions
  * @brief    Peripheral State functions
  *
@verbatim
  ===============================================================================
                ##### Peripheral State and Errors functions #####
  ===============================================================================
  [..]
    This subsection permits to get in run-time the status of the peripheral
    and the data flow.

@endverbatim
  * @{
  */

uint32_t HAL_DAO_Fill_with_Default(DAO_HandleTypeDef *hdao)
{
  if (hdao == NULL)
  {
    return HAL_DAO_ERROR_ERROR_PARAM;
  }

  hdao->Instance = (DAO_TypeDef *)DAO_BASE;

  hdao->Init.Mclk = DAO_MCK_24MHZ;
  hdao->Init.AudioInterface = DAO_AUDIOINTF_TYPE_RAM;
  hdao->Init.SampleRate = DAO_AUDIO_FREQUENCY_48K;
  hdao->Init.DataSize = DAO_DATASIZE_24BIT;
  hdao->Init.DataPacked = ENABLE;
  hdao->Init.MonoData = DAO_VALUE_ENABLE;

  hdao->Init.ChannelModeSA = HAL_DAO_CHANNEL_STEREO;
  hdao->Init.LeftGainSA = 0x00;
  hdao->Init.RightGainSA = 0x00;
  hdao->Init.LO.PwmModulator = PWM_MODULATOR_MERCURY;
  hdao->Init.LO.SSC_Mode = DAO_CONTEXT_FLAG_TITANIUM_SSC_OFF;
  hdao->Init.LO.PositiveStucking = DISABLE;
  hdao->Init.LO.NegativeStucking = DISABLE;

  hdao->Init.ChannelModeSB = HAL_DAO_CHANNEL_MONO_L;
  hdao->Init.LeftGainSB = 0x00;
  hdao->Init.RightGainSB = 0x00;
  hdao->Init.BO.PwmModulator = PWM_MODULATOR_TITANIUM;
  hdao->Init.BO.SSC_Mode = DAO_CONTEXT_FLAG_TITANIUM_SSC_1;
  hdao->Init.BO.PositiveStucking = DISABLE;
  hdao->Init.BO.NegativeStucking = ENABLE;

  hdao->Init.DrcCfgSA = &s_defaultDrcCfg;
  hdao->Init.DrcCfgSB = &s_defaultDrcCfg;

  return HAL_DAO_ERROR_NONE;
}


/**
 * @}
 */

/**
 * @}
 */

/**
 * @brief  Tx handler for interrupt mode when sample size is 16-bit.
 * @param  hdao pointer to a DAO_HandleTypeDef structure that contains
 *              the configuration information for DAO module.
 * @retval None
 */
static void DAO_Transmit_IT16Bit(DAO_HandleTypeDef *hdao)
{
  if (hdao->XferCount > 0U)
  {
    DAO_WriteFifoData(hdao);
    hdao->XferCount--;
  }

  if (hdao->XferCount == 0U)
  {
    __HAL_DAO_DISABLE_IT(hdao, DAO_IER2_TXEIE);
    hdao->State = HAL_DAO_STATE_READY;
#if (USE_HAL_DAO_REGISTER_CALLBACKS == 1)
    if(hdao->TxCpltCallback)
      hdao->TxCpltCallback(hdao);
#else
    HAL_DAO_TxCpltCallback(hdao);
#endif /* USE_HAL_DAO_REGISTER_CALLBACKS */
  }
}

/**
 * @brief  Tx handler for interrupt mode when sample size is 24-bit or 32-bit.
 * @param  hdao pointer to a DAO_HandleTypeDef structure that contains
 *              the configuration information for DAO module.
 * @retval None
 */
static void DAO_Transmit_IT24Or32Bit(DAO_HandleTypeDef *hdao)
{
  DAO_WriteFifoData(hdao);
  hdao->XferCount--;

  if (hdao->XferCount == 0U)
  {
    __HAL_DAO_DISABLE_IT(hdao, DAO_IER2_TXEIE);
    hdao->State = HAL_DAO_STATE_READY;
#if (USE_HAL_DAO_REGISTER_CALLBACKS == 1)
    if(hdao->TxCpltCallback)
      hdao->TxCpltCallback(hdao);
#else
    HAL_DAO_TxCpltCallback(hdao);
#endif
  }
}

/** @addtogroup DAO_Private_Functions
 * @brief      Private functions
 * @{
 */

static void DAO_Init_Process(DAO_HandleTypeDef *hdao)
{
  /* Power on and mute preventively */
  __HAL_DAO_ACTIVATE(hdao); // __HAL_DAO_POWERON(hdao);
  DAO_ChannelMute(hdao, DAO_STREAM_A, HAL_DAO_CHANNEL_STEREO);
  DAO_ChannelMute(hdao, DAO_STREAM_B, HAL_DAO_CHANNEL_STEREO);
  DAO_PWMForceZero(hdao, DAO_STREAM_A);
  DAO_PWMForceZero(hdao, DAO_STREAM_B);

  /* Configure audio interface */
  MODIFY_REG(hdao->Instance->FSR, DAO_AUDIO_FREQUENCY_MASK, hdao->Init.SampleRate);
  SET_BIT(hdao->Instance->CFGR, DAO_DATA_ALIGNMENT_MODE_RIGHT);
  MODIFY_REG(hdao->Instance->ADWLR, DAO_DATASIZE_MASK, hdao->Init.DataSize);

  if (hdao->Init.MonoData == DAO_VALUE_ENABLE)
    SET_BIT(hdao->Instance->CFGR, DAO_DATA_MONO);
  else
    CLEAR_BIT(hdao->Instance->CFGR, DAO_DATA_MONO);

  // /* Audio interface setup */
  // CLEAR_BIT(hdao->Instance->AIFCR, DAO_AUDIOINTF_POWERDOWN);
  
  switch (hdao->Init.AudioInterface)
  {
    case DAO_AUDIOINTF_TYPE_RAM:
      __HAL_DAO_AUDIOINTF_RAM(hdao);
      break;
    case DAO_AUDIOINTF_TYPE_PAD:
      __HAL_DAO_AUDIOINTF_PAD_IIS(hdao);
      break;
    case DAO_AUDIOINTF_TYPE_ADC:
      __HAL_DAO_AUDIOINTF_ADC(hdao);
      break;
    default:
      break;
  }

  /* Configure channels */
  DAO_StreamChannelConfig(hdao, DAO_STREAM_A, hdao->Init.ChannelModeSA);
  DAO_StreamChannelConfig(hdao, DAO_STREAM_B, hdao->Init.ChannelModeSB);

  /* Apply configured gains for each channel before unmuting outputs. */
  (void)DAO_ChannelVolume(hdao, DAO_STREAM_A, HAL_DAO_CHANNEL_MONO_L, hdao->Init.LeftGainSA);
  (void)DAO_ChannelVolume(hdao, DAO_STREAM_A, HAL_DAO_CHANNEL_MONO_R, hdao->Init.RightGainSA);
  (void)DAO_ChannelVolume(hdao, DAO_STREAM_B, HAL_DAO_CHANNEL_MONO_L, hdao->Init.LeftGainSB);
  (void)DAO_ChannelVolume(hdao, DAO_STREAM_B, HAL_DAO_CHANNEL_MONO_R, hdao->Init.RightGainSB);

  /* Apply default DRC configuration from handle init structure. */
  DAO_ApplyDrcConfig(hdao, DAO_STREAM_A, hdao->Init.DrcCfgSA);
  DAO_ApplyDrcConfig(hdao, DAO_STREAM_B, hdao->Init.DrcCfgSB);

  /* Configure PWM modulators */
  DAO_PWMModulatorConfig(hdao, DAO_STREAM_A, &hdao->Init.LO);
  DAO_PWMModulatorConfig(hdao, DAO_STREAM_B, &hdao->Init.BO);

  /* Unmute and release PWM */
  DAO_ChannelUnMute(hdao, DAO_STREAM_A, HAL_DAO_CHANNEL_STEREO);
  DAO_ChannelUnMute(hdao, DAO_STREAM_B, HAL_DAO_CHANNEL_STEREO);
  DAO_PWMRelease(hdao, DAO_STREAM_A, &hdao->Init.LO);
  DAO_PWMRelease(hdao, DAO_STREAM_B, &hdao->Init.BO);

  hdao->ErrorCode = HAL_DAO_ERROR_NONE;
  hdao->State = HAL_DAO_STATE_READY;
}


/**
 * @brief  Fill the fifo.
 * @param  hdao pointer to a DAO_HandleTypeDef structure that contains
 *              the configuration information for DAO module.
 * @retval None
 */
static void DAO_FillFifo(DAO_HandleTypeDef *hdao)
{
  while (((hdao->Instance->ISR2 & DAO_ISR2_FTHF_Msk) != DAO_ISR2_FTHF) && (hdao->XferCount > 0U))
  {
    DAO_WriteFifoData(hdao);
    hdao->XferCount--;
  }
}

/**
 * @brief  Disable the DAO and wait for the disabling.
 * @param  hdao pointer to a DAO_HandleTypeDef structure that contains
 *              the configuration information for DAO module.
 * @retval None
 */
static HAL_StatusTypeDef DAO_Disable(DAO_HandleTypeDef *hdao)
{
  if (hdao == NULL)
    return HAL_ERROR;

  /* stop audio interface */
  DAO_StopPlayback(hdao);
  /* Flush FIFO */
  uint32_t tickstart = HAL_GetTick();
  volatile uint32_t tmp = 0U;
  while (!(hdao->Instance->ISR2 & DAO_ISR2_TXEF_Msk))
  {
    tmp = hdao->Instance->DR;

    if ((HAL_GetTick() - tickstart) > DAO_LONG_TIMEOUT)
    {
      hdao->ErrorCode |= HAL_DAO_ERROR_TIMEOUT;
      break;
    }
  }
  (void)tmp;

  /* Disable and shutdown */
  DAO_PWMForceZero(hdao, DAO_STREAM_A);
  DAO_PWMForceZero(hdao, DAO_STREAM_B);
  __HAL_DAO_STANDBY(hdao);// __HAL_DAO_SHUTDOWN(hdao);

  return HAL_OK;
}

 #if defined(HAL_DMA_MODULE_ENABLED)

static void DAO_DMATxCplt(DAO_HandleTypeDef *hdao, uint32_t isCircular)
{
  if (hdao == NULL)
  {
    return;
  }

  if (isCircular == 0U)
  {
    /* Disable DAO Tx DMA Request */
    hdao->Instance->CFGR &= (uint32_t)(~DAO_CFGR_DMAEN);

    /* Ensure DAO data-empty interrupt is not left enabled by a previous IT transfer. */
    __HAL_DAO_DISABLE_IT(hdao, DAO_IT_DATA_EMPTY);

    hdao->State = HAL_DAO_STATE_READY;
  }

#if (USE_HAL_DAO_REGISTER_CALLBACKS == 1)
  if(hdao->TxCpltCallback)
    hdao->TxCpltCallback(hdao);
#else
  HAL_DAO_TxCpltCallback(hdao);
#endif /* USE_HAL_DAO_REGISTER_CALLBACKS */
}

static void DAO_DMAErrorHandler(DAO_HandleTypeDef *hdao)
{
  if (hdao == NULL)
  {
    return;
  }

  /* Set DAO error code */
  hdao->ErrorCode |= HAL_DAO_ERROR_DMA;

  /* Disable the DAO DMA request */
  hdao->Instance->CFGR &= (uint32_t)(~DAO_CFGR_DMAEN);
  hdao->XferCount = 0U;

  /* Disable DAO peripheral */
  (void)DAO_Disable(hdao);

  /* Set the DAO state ready to be able to start again the process */
  hdao->State = HAL_DAO_STATE_READY;

  /* DAO error Callback */
#if (USE_HAL_DAO_REGISTER_CALLBACKS == 1)
  if(hdao->ErrorCallback)
    hdao->ErrorCallback(hdao);
#else
  HAL_DAO_ErrorCallback(hdao);
#endif /* USE_HAL_DAO_REGISTER_CALLBACKS */
}

static void DAO_DMAAbortHandler(DAO_HandleTypeDef *hdao)
{
  if (hdao == NULL)
  {
    return;
  }

  /* Disable DMA request */
  hdao->Instance->CFGR &= (uint32_t)(~DAO_CFGR_DMAEN);

  /* Reset Tx DMA AbortCpltCallback */
  if (hdao->hdmatx != NULL)
  {
    if (hdao->hdmatx->hdmax != NULL)
    {
      hdao->hdmatx->hdmax->XferAbortCallback = NULL;
    }

    if (hdao->hdmatx->hdmah != NULL)
    {
      hdao->hdmatx->hdmah->XferAbortCallback = NULL;
    }
  }

  /* Disable DAO peripheral */
  (void)DAO_Disable(hdao);

  /* Set the DAO state to ready to be able to start again the process */
  hdao->State = HAL_DAO_STATE_READY;
}

static void DAO_DMAXTxCplt(DMAX_HandleTypeDef *hdma)
{
  DAO_DMATxCplt((DAO_HandleTypeDef *)hdma->Parent, (hdma->Init.Mode == DMAX_DMAFC_CIRCULAR) ? 1U : 0U);
}

/**
 * @brief  DMA DAO transmit process complete callback.
 * @param  hdma pointer to a DMA_HandleTypeDef structure that contains
 *              the configuration information for the specified DMA module.
 * @retval None
 */
static void DAO_DMAHTxCplt(DMAH_HandleTypeDef *hdma)
{
  DAO_DMATxCplt((DAO_HandleTypeDef *)hdma->Parent, (hdma->Init.Mode == DMAH_DMAFC_CIRCULAR) ? 1U : 0U);
}

static void DAO_DMAXError(DMAX_HandleTypeDef *hdma)
{
  DAO_DMAErrorHandler((DAO_HandleTypeDef *)hdma->Parent);
}

/**
 * @brief  DMA DAO communication error callback.
 * @param  hdma pointer to a DMA_HandleTypeDef structure that contains
 *              the configuration information for the specified DMA module.
 * @retval None
 */
static void DAO_DMAHError(DMAH_HandleTypeDef *hdma)
{
  DAO_DMAErrorHandler((DAO_HandleTypeDef *)hdma->Parent);
}

static void DAO_DMAXAbort(DMAX_HandleTypeDef *hdma)
{
  DAO_DMAAbortHandler((DAO_HandleTypeDef *)hdma->Parent);
}

/**
 * @brief  DMA DAO Abort callback.
 * @param  hdma pointer to a DMA_HandleTypeDef structure that contains
 *              the configuration information for the specified DMA module.
 * @retval None
 */
static void DAO_DMAHAbort(DMAH_HandleTypeDef *hdma)
{
  DAO_DMAAbortHandler((DAO_HandleTypeDef *)hdma->Parent);
}
#endif /* HAL_DMA_MODULE_ENABLED */


/**
 * @brief  Return the DAO handle state.
 * @param  hdao pointer to a DAO_HandleTypeDef structure that contains
 *              the configuration information for DAO module.
 * @retval HAL state
 */
HAL_DAO_StateTypeDef HAL_DAO_GetState(const DAO_HandleTypeDef *hdao)
{
  return (hdao != NULL) ? hdao->State : HAL_DAO_STATE_RESET;
}

/**
 * @brief  Return the DAO error code.
 * @param  hdao pointer to a DAO_HandleTypeDef structure that contains
 *              the configuration information for the specified DAO Block.
 * @retval DAO Error Code
 */
uint32_t HAL_DAO_GetError(const DAO_HandleTypeDef *hdao)
{
  return (hdao != NULL) ? hdao->ErrorCode : HAL_DAO_ERROR_ERROR_PARAM;
}

/**
 * @}
 */

#endif /* HAL_DAO_MODULE_ENABLED */
/**
 * @}
 */

/**
 * @}
 */
