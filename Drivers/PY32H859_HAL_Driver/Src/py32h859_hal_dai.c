/**
  ******************************************************************************
  * @file    py32h859_hal_dai.c
  * @author  MCD Application Team
  * @brief   DAI HAL module driver.
  *          This file provides firmware functions to manage the following
  *          functionalities of the Serial Audio Interface (DAI) peripheral:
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
    The DAI HAL driver can be used as follows:

    (#) Declare a DAI_HandleTypeDef handle structure (eg. DAI_HandleTypeDef hdai).
    (#) Initialize the DAI low level resources by implementing the HAL_DAI_MspInit() API:
        (##) Enable the DAI interface clock.
        (##) DAI pins configuration:
            (+++) Enable the clock for the DAI GPIOs.
            (+++) Configure these DAI pins as alternate function pull-up.
        (##) NVIC configuration if you need to use interrupt process (HAL_DAI_Receive_IT() API):
            (+++) Configure the DAI interrupt priority.
            (+++) Enable the NVIC DAI IRQ handle.

        (##) DMA Configuration if you need to use DMA process (HAL_DAI_Receive_DMA() API):
          (+++) Declare a DMA handle structure for the Rx stream.
            (+++) Enable the DMAx interface clock.
          (+++) Configure the declared DMA handle structure with the required Rx parameters.
          (+++) Configure the DMA Rx stream.
          (+++) Associate the initialized DMA handle to the DAI DMA Rx handle.
            (+++) Configure the priority and enable the NVIC for the transfer complete interrupt on the
            DMA Rx stream.

    (#) The initialization can be done by two ways
        (##) Expert mode : Initialize the structures Init, FrameInit and SlotInit and call HAL_DAI_Init().

  [..]
    (@) The specific DAI interrupts (FIFO request and Overrun underrun interrupt)
        will be managed using the macros __HAL_DAI_ENABLE_IT() and __HAL_DAI_DISABLE_IT()
        inside the receive process.
  [..]
    (@) Make sure that either:
        (+@) PLLDAI1CLK output is configured or
        (+@) PLLDAI2CLK output is configured or
        (+@) PLLDAI3CLK output is configured or
        (+@) External clock source is configured after setting correctly
             the define constant EXTERNAL_DAI1_CLOCK_VALUE or EXTERNAL_DAI2_CLOCK_VALUE
             in the py32h859_hal_conf.h file.

  [..]
    (@) When the audio block is enabled, bit clock can be generated even when FIFO is empty.
        FS signal generation remains conditioned by FIFO data presence.

  [..]
    (@) In master Rx mode: enabling the audio block immediately generates the bit clock
        and FS signal for the external slaves.

  [..]
    (@) It is mandatory to respect the following conditions in order to avoid bad DAI behavior:
        (+@) First bit Offset <= (SLOT size - Data size)
        (+@) Data size <= SLOT size
        (+@) Number of SLOT x SLOT size = Frame length
        (+@) The number of slots should be even when DAI_FS_CHANNEL_IDENTIFICATION is selected.

  [..]
    (@) PDM interface can be activated through HAL_DAI_Init function.
        Please note that PDM interface is only available for DAI1 sub-block A.
        PDM microphone delays can be tuned with HAL_DAIEx_ConfigPdmMicDelay function.

  [..]
    Three operation modes are available within this driver :

    *** Polling mode IO operation ***
    =================================
    [..]
      (+) Receive an amount of data in blocking mode using HAL_DAI_Receive()

    *** Interrupt mode IO operation ***
    ===================================
    [..]
      (+) Receive an amount of data in non-blocking mode using HAL_DAI_Receive_IT()
      (+) At reception end of transfer HAL_DAI_RxCpltCallback() is executed and user can
          add his own code by customization of function pointer HAL_DAI_RxCpltCallback()
      (+) In case of flag error, HAL_DAI_ErrorCallback() function is executed and user can
          add his own code by customization of function pointer HAL_DAI_ErrorCallback()

    *** DMA mode IO operation ***
    =============================
    [..]
      (+) Receive an amount of data in non-blocking mode (DMA) using HAL_DAI_Receive_DMA()
      (+) At reception end of transfer HAL_DAI_RxCpltCallback() is executed and user can
          add his own code by customization of function pointer HAL_DAI_RxCpltCallback()
      (+) In case of flag error, HAL_DAI_ErrorCallback() function is executed and user can
          add his own code by customization of function pointer HAL_DAI_ErrorCallback()
      (+) Pause the DMA Transfer using HAL_DAI_DMAHPause()
      (+) Resume the DMA Transfer using HAL_DAI_DMAHResume()
      (+) Stop the DMA Transfer using HAL_DAI_DMAStop()

    *** DAI HAL driver additional function list ***
    ===============================================
    [..]
      Below is the list of additional APIs available in DAI HAL driver:

      (+) HAL_DAI_RxMute(): Enable the mute in Rx mode
      (+) HAL_DAI_RxUnMute(): Disable the mute in Rx mode
      (+) __HAL_DAI_FLUSH_FIFO(): Flush the Rx FIFO.
      (+) HAL_DAI_Abort(): Abort the current transfer

    *** DAI HAL driver macros list ***
    ==================================
    [..]
      Below the list of most used macros in DAI HAL driver :

      (+) __HAL_DAI_ENABLE(): Enable the DAI peripheral
      (+) __HAL_DAI_STANDBY(): Disable the DAI peripheral
      (+) __HAL_DAI_ENABLE_IT(): Enable the specified DAI interrupts
      (+) __HAL_DAI_DISABLE_IT(): Disable the specified DAI interrupts
      (+) __HAL_DAI_GET_IT_SOURCE(): Check if the specified DAI interrupt source is
          enabled or disabled
      (+) __HAL_DAI_GET_FLAG(): Check whether the specified DAI flag is set or not

    *** Callback registration ***
    =============================
    [..]
    The compilation define USE_HAL_DAI_REGISTER_CALLBACKS when set to 1
    allows the user to configure dynamically the driver callbacks.
    Use functions HAL_DAI_RegisterCallback() to register a user callback.

    [..]
    Function HAL_DAI_RegisterCallback() allows to register following callbacks:
      (+) RxCpltCallback     : DAI receive complete.
      (+) ErrorCallback      : DAI error.
      (+) MspInitCallback    : DAI MspInit.
      (+) MspDeInitCallback  : DAI MspDeInit.
    [..]
    This function takes as parameters the HAL peripheral handle, the callback ID
    and a pointer to the user callback function.

    [..]
    Use function HAL_DAI_UnRegisterCallback() to reset a callback to the default
    weak function.
    HAL_DAI_UnRegisterCallback() takes as parameters the HAL peripheral handle,
    and the callback ID.
    [..]
    This function allows to reset following callbacks:
      (+) RxCpltCallback     : DAI receive complete.
      (+) ErrorCallback      : DAI error.
      (+) MspInitCallback    : DAI MspInit.
      (+) MspDeInitCallback  : DAI MspDeInit.

    [..]
    By default, after the HAL_DAI_Init and if the state is HAL_DAI_STATE_RESET
    all callbacks are reset to the corresponding default weak functions:
    examples HAL_DAI_RxCpltCallback(), HAL_DAI_ErrorCallback().
    Exception done for MspInit and MspDeInit callbacks that are respectively
    reset to the default weak functions in the HAL_DAI_Init
    and HAL_DAI_DeInit only when these callbacks are null (not registered beforehand).
    If not, MspInit or MspDeInit are not null, the HAL_DAI_Init and HAL_DAI_DeInit
    keep and use the user MspInit/MspDeInit callbacks (registered beforehand).

    [..]
    Callbacks can be registered/unregistered in READY state only.
    Exception done for MspInit/MspDeInit callbacks that can be registered/unregistered
    in READY or RESET state, thus registered (user) MspInit/DeInit callbacks can be used
    during the Init/DeInit.
    In that case first register the MspInit/MspDeInit user callbacks
    using HAL_DAI_RegisterCallback before calling HAL_DAI_DeInit
    or HAL_DAI_Init function.

    [..]
    When the compilation define USE_HAL_DAI_REGISTER_CALLBACKS is set to 0 or
    not defined, the callback registering feature is not available
    and weak callbacks are used.

  @endverbatim
  */

/* Includes ------------------------------------------------------------------*/
#include "py32h8xx_hal.h"

/** @addtogroup PY32F53x_HAL_Driver
 * @{
 */

/** @defgroup DAI DAI
 * @brief DAI HAL module driver
 * @{
 */

#ifdef HAL_DAI_MODULE_ENABLED

/* Private typedef -----------------------------------------------------------*/
/** @defgroup DAI_Private_Typedefs
 * @{
 */
typedef enum
{
  DAI_MODE_DMA,
  DAI_MODE_IT
} DAI_ModeTypedef;
/**
 * @}
 */

/* Private define ------------------------------------------------------------*/
/** @defgroup DAI_Private_Constants
 * @{
 */
#define DAI_DEFAULT_TIMEOUT 4U
#define DAI_LONG_TIMEOUT 1000U
/**
 * @}
 */

/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
static DAI_AGCInitTypeDef AgcCfg_Def = {
  .Activation = DISABLE,
  .TargetLevel = 0x0d,
  .MaxGain = 0x00,
  .MinGain = 0x1F,
  .AttackTime = 4,
  .DecayTime = 4,
  .HoldTime = 7,
  .NGActivation = ENABLE,
  .NGThreshold = 0,
};

/* Private function prototypes -----------------------------------------------*/
/** @defgroup DAI_Private_Functions  DAI Private Functions
 * @{
 */
static HAL_StatusTypeDef DAI_Disable(DAI_HandleTypeDef *hdai);

static void DAI_Receive_IT16Bit(DAI_HandleTypeDef *hdai);
static void DAI_Receive_IT24Bit(DAI_HandleTypeDef *hdai);
static void DAI_Init_Process(DAI_HandleTypeDef *hdai);

 #if defined(HAL_DMA_MODULE_ENABLED)
static void DAI_DMAHRxCplt(DMAH_HandleTypeDef *hdma);
static void DAI_DMAHError(DMAH_HandleTypeDef *hdma);
static void DAI_DMAHAbort(DMAH_HandleTypeDef *hdma);

static void DAI_DMAXRxCplt(DMAX_HandleTypeDef *hdmax);
static void DAI_DMAXError(DMAX_HandleTypeDef *hdmax);
static void DAI_DMAXAbort(DMAX_HandleTypeDef *hdmax);
#endif
/**
 * @}
 */


static void DAI_StartCapture(DAI_HandleTypeDef *hdai)
{
  if ((hdai != NULL) && ((hdai->Instance->STDBYCR & DAI_STDBYCR_STDBYSTS) != 0U))
  {
    /* Audio interface setup */
    CLEAR_BIT(hdai->Instance->STDBYCR, DAI_STDBYCR_STDBYSTS);
  }
}

static void DAI_StopCapture(DAI_HandleTypeDef *hdai)
{
  if ((hdai != NULL) && ((hdai->Instance->STDBYCR & DAI_STDBYCR_STDBYSTS) == 0U))
  {
    /* Audio interface setup */
    SET_BIT(hdai->Instance->STDBYCR, DAI_STDBYCR_STDBYSTS);
  }
}

/* Exported functions ---------------------------------------------------------*/
/** @defgroup DAI_Exported_Functions DAI Exported Functions
 * @{
 */

/** @defgroup DAI_Exported_Functions_Group1 Initialization and de-initialization functions
  * @brief    Initialization and Configuration functions
  *
@verbatim
 ===============================================================================
             ##### Initialization and de-initialization functions #####
 ===============================================================================
  [..]  This subsection provides a set of functions allowing to initialize and
        de-initialize the DAIx peripheral:

      (+) User must implement HAL_DAI_MspInit() function in which he configures
          all related peripherals resources (CLOCK, GPIO, DMA, IT and NVIC ).

      (+) Call the function HAL_DAI_Init() to configure the selected device with
          the selected configuration:
        (++) MCLK
        (++) Data Size
        (++) Audio frequency
        (++) Mono/Stereo mode
        (++) Wind filter mode
        (++) PDM Config

      (+) Call the function HAL_DAI_DeInit() to restore the default configuration
          of the selected DAI peripheral.

@endverbatim
  * @{
  */


/**
 * @brief  Initialize the DAI according to the specified parameters.
 *         in the DAI_InitTypeDef structure and initialize the associated handle.
 * @param  hdai pointer to a DAI_HandleTypeDef structure that contains
 *              the configuration information for DAI module.
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DAI_Init(DAI_HandleTypeDef *hdai)
{

  /* Check the DAI handle allocation */
  if (hdai == NULL)
  {
    return HAL_ERROR;
  }
  
  assert_param(IS_DAI_BLOCK_MCKSEL(hdai->Init.Mclk));
  
  /* Check the DAI Block parameters */
  assert_param(IS_DAI_AUDIOINTF_TYPE(hdai->Init.AudioInterface));
  assert_param(IS_DAI_AUDIO_FREQUENCY(hdai->Init.SampleRate));
  assert_param(IS_DAI_BLOCK_DATASIZE(hdai->Init.DataSize));
  assert_param(IS_DAI_CHANNEL_MODE(hdai->Init.ChannelMode));

  assert_param(IS_DAI_SUPPORTED_WINDFILTER_MODE(hdai->Init.WindFilterMode));

  if (hdai->State == HAL_DAI_STATE_RESET)
  {
    /* Allocate lock resource and initialize it */
    __HAL_LOCK(hdai);

#if (USE_HAL_DAI_REGISTER_CALLBACKS == 1)
    /* Reset callback pointers to the weak predefined callbacks */
    hdai->RxCpltCallback = HAL_DAI_RxCpltCallback;
    hdai->ErrorCallback = HAL_DAI_ErrorCallback;

    /* Init the low level hardware : GPIO, CLOCK, NVIC and DMA */
    if (hdai->MspInitCallback == NULL)
    {
      hdai->MspInitCallback = HAL_DAI_MspInit;
    }
    hdai->MspInitCallback(hdai);
#else
    /* Init the low level hardware : GPIO, CLOCK, NVIC and DMA */
    HAL_DAI_MspInit(hdai);
#endif /* USE_HAL_DAI_REGISTER_CALLBACKS */

    hdai->State = HAL_DAI_STATE_BUSY;
    hdai->context = 0;

    /* Configure MCLK first. */
    MODIFY_REG(hdai->Instance->MCKCR, DAI_MCK_MASK, hdai->Init.Mclk);
    hdai->context |= DAI_CONTEXT_FLAG_MCKSETTLE;

    HAL_Delay(1);

    DAI_Init_Process(hdai);

    __HAL_DAI_LCH_UNMUTE(hdai);
    __HAL_DAI_RCH_UNMUTE(hdai);
    hdai->context &= ~(DAI_CONTEXT_FLAG_LSOFTMUTE | DAI_CONTEXT_FLAG_RSOFTMUTE);

    /* Initialize the error code */
    hdai->ErrorCode = HAL_DAI_ERROR_NONE;

    /* Initialize the DAI state */
    hdai->State = HAL_DAI_STATE_READY;

    /* Release Lock */
    __HAL_UNLOCK(hdai);

    return HAL_OK;
  }
  else
  {
    return HAL_ERROR;
  }
}

/**
 * @brief  DeInitialize the DAI peripheral.
 * @param  hdai pointer to a DAI_HandleTypeDef structure that contains
 *              the configuration information for DAI module.
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DAI_DeInit(DAI_HandleTypeDef *hdai)
{
  /* Check the DAI handle allocation */
  if (hdai == NULL)
  {
    return HAL_ERROR;
  }

  hdai->State = HAL_DAI_STATE_BUSY;

  /* Disabled All interrupt and clear all the flag */

  /* Disable the DAI */
  if (DAI_Disable(hdai) != HAL_OK)
  {
    /* Reset DAI state to ready */
    hdai->State = HAL_DAI_STATE_READY;

    /* Release Lock */
    __HAL_UNLOCK(hdai);

    return HAL_ERROR;
  }

  /* Flush the fifo */
  __HAL_DAI_FLUSH_FIFO(hdai);

  /* Disable DAI PDM interface */
  /* Disable PDM interface */

  /* DeInit the low level hardware: GPIO, CLOCK, NVIC and DMA */
#if (USE_HAL_DAI_REGISTER_CALLBACKS == 1)
  if (hdai->MspDeInitCallback == NULL)
  {
    hdai->MspDeInitCallback = HAL_DAI_MspDeInit;
  }
  hdai->MspDeInitCallback(hdai);
#else
  HAL_DAI_MspDeInit(hdai);
#endif /* USE_HAL_DAI_REGISTER_CALLBACKS */

  /* Initialize the error code */
  hdai->ErrorCode = HAL_DAI_ERROR_NONE;

  /* Initialize the DAI state */
  hdai->State = HAL_DAI_STATE_RESET;

  /* Release Lock */
  __HAL_UNLOCK(hdai);

  return HAL_OK;
}

/**
 * @brief Initialize the DAI MSP.
 * @param  hdai pointer to a DAI_HandleTypeDef structure that contains
 *              the configuration information for DAI module.
 * @retval None
 */
__weak void HAL_DAI_MspInit(DAI_HandleTypeDef *hdai)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hdai);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_DAI_MspInit could be implemented in the user file
   */
}

/**
 * @brief DeInitialize the DAI MSP.
 * @param  hdai pointer to a DAI_HandleTypeDef structure that contains
 *              the configuration information for DAI module.
 * @retval None
 */
__weak void HAL_DAI_MspDeInit(DAI_HandleTypeDef *hdai)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hdai);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_DAI_MspDeInit could be implemented in the user file
   */
}

#if (USE_HAL_DAI_REGISTER_CALLBACKS == 1)
/**
 * @brief  Register a user DAI callback
 *         to be used instead of the weak predefined callback.
 * @param  hdai DAI handle.
 * @param  CallbackID ID of the callback to be registered.
 *         This parameter can be one of the following values:
 *           @arg @ref HAL_DAI_RX_COMPLETE_CB_ID receive complete callback ID.
 *           @arg @ref HAL_DAI_ERROR_CB_ID error callback ID.
 *           @arg @ref HAL_DAI_MSPINIT_CB_ID MSP init callback ID.
 *           @arg @ref HAL_DAI_MSPDEINIT_CB_ID MSP de-init callback ID.
 * @param  pCallback pointer to the callback function.
 * @retval HAL status.
 */
HAL_StatusTypeDef HAL_DAI_RegisterCallback(DAI_HandleTypeDef *hdai,
                                           HAL_DAI_CallbackIDTypeDef CallbackID,
                                           pDAI_CallbackTypeDef pCallback)
{
  HAL_StatusTypeDef status = HAL_OK;

  if (pCallback == NULL)
  {
    /* update the error code */
    hdai->ErrorCode |= HAL_DAI_ERROR_INVALID_CALLBACK;
    /* update return status */
    status = HAL_ERROR;
  }
  else
  {
    if (HAL_DAI_STATE_READY == hdai->State)
    {
      switch (CallbackID)
      {
      case HAL_DAI_RX_COMPLETE_CB_ID:
        hdai->RxCpltCallback = pCallback;
        break;
      case HAL_DAI_ERROR_CB_ID:
        hdai->ErrorCallback = pCallback;
        break;
      case HAL_DAI_MSPINIT_CB_ID:
        hdai->MspInitCallback = pCallback;
        break;
      case HAL_DAI_MSPDEINIT_CB_ID:
        hdai->MspDeInitCallback = pCallback;
        break;
      default:
        /* update the error code */
        hdai->ErrorCode |= HAL_DAI_ERROR_INVALID_CALLBACK;
        /* update return status */
        status = HAL_ERROR;
        break;
      }
    }
    else if (HAL_DAI_STATE_RESET == hdai->State)
    {
      switch (CallbackID)
      {
      case HAL_DAI_MSPINIT_CB_ID:
        hdai->MspInitCallback = pCallback;
        break;
      case HAL_DAI_MSPDEINIT_CB_ID:
        hdai->MspDeInitCallback = pCallback;
        break;
      default:
        /* update the error code */
        hdai->ErrorCode |= HAL_DAI_ERROR_INVALID_CALLBACK;
        /* update return status */
        status = HAL_ERROR;
        break;
      }
    }
    else
    {
      /* update the error code */
      hdai->ErrorCode |= HAL_DAI_ERROR_INVALID_CALLBACK;
      /* update return status */
      status = HAL_ERROR;
    }
  }
  return status;
}

/**
 * @brief  Unregister a user DAI callback.
 *         DAI callback is redirected to the weak predefined callback.
 * @param  hdai DAI handle.
 * @param  CallbackID ID of the callback to be unregistered.
 *         This parameter can be one of the following values:
 *           @arg @ref HAL_DAI_RX_COMPLETE_CB_ID receive complete callback ID.
 *           @arg @ref HAL_DAI_ERROR_CB_ID error callback ID.
 *           @arg @ref HAL_DAI_MSPINIT_CB_ID MSP init callback ID.
 *           @arg @ref HAL_DAI_MSPDEINIT_CB_ID MSP de-init callback ID.
 * @retval HAL status.
 */
HAL_StatusTypeDef HAL_DAI_UnRegisterCallback(DAI_HandleTypeDef *hdai,
                                             HAL_DAI_CallbackIDTypeDef CallbackID)
{
  HAL_StatusTypeDef status = HAL_OK;

  if (HAL_DAI_STATE_READY == hdai->State)
  {
    switch (CallbackID)
    {
    case HAL_DAI_RX_COMPLETE_CB_ID:
      hdai->RxCpltCallback = HAL_DAI_RxCpltCallback;
      break;
    case HAL_DAI_ERROR_CB_ID:
      hdai->ErrorCallback = HAL_DAI_ErrorCallback;
      break;
    case HAL_DAI_MSPINIT_CB_ID:
      hdai->MspInitCallback = HAL_DAI_MspInit;
      break;
    case HAL_DAI_MSPDEINIT_CB_ID:
      hdai->MspDeInitCallback = HAL_DAI_MspDeInit;
      break;
    default:
      /* update the error code */
      hdai->ErrorCode |= HAL_DAI_ERROR_INVALID_CALLBACK;
      /* update return status */
      status = HAL_ERROR;
      break;
    }
  }
  else if (HAL_DAI_STATE_RESET == hdai->State)
  {
    switch (CallbackID)
    {
    case HAL_DAI_MSPINIT_CB_ID:
      hdai->MspInitCallback = HAL_DAI_MspInit;
      break;
    case HAL_DAI_MSPDEINIT_CB_ID:
      hdai->MspDeInitCallback = HAL_DAI_MspDeInit;
      break;
    default:
      /* update the error code */
      hdai->ErrorCode |= HAL_DAI_ERROR_INVALID_CALLBACK;
      /* update return status */
      status = HAL_ERROR;
      break;
    }
  }
  else
  {
    /* update the error code */
    hdai->ErrorCode |= HAL_DAI_ERROR_INVALID_CALLBACK;
    /* update return status */
    status = HAL_ERROR;
  }
  return status;
}
#endif /* USE_HAL_DAI_REGISTER_CALLBACKS */

/**
 * @}
 */

/** @defgroup DAI_Exported_Functions_Group2 IO operation functions
  * @brief    Data transfers functions
  *
@verbatim
  ==============================================================================
                      ##### IO operation functions #####
  ==============================================================================
  [..]
    This subsection provides a set of functions allowing to manage the DAI data
    transfers.

    (+) There are two modes of transfer:
      (++) Blocking mode : The communication is performed in the polling mode.
           The status of all data processing is returned by the same function
           after finishing transfer.
      (++) No-Blocking mode : The communication is performed using Interrupts
           or DMA. These functions return the status of the transfer startup.
           The end of the data processing will be indicated through the
           dedicated DAI IRQ when using Interrupt mode or the DMA IRQ when
           using DMA mode.

    (+) Blocking mode functions are :
      (++) HAL_DAI_Receive()

    (+) Non Blocking mode functions with Interrupt are :
      (++) HAL_DAI_Receive_IT()

    (+) Non Blocking mode functions with DMA are :
      (++) HAL_DAI_Receive_DMA()

    (+) A set of Transfer Complete Callbacks are provided in non Blocking mode:
      (++) HAL_DAI_RxCpltCallback()
      (++) HAL_DAI_ErrorCallback()

@endverbatim
  * @{
  */

/**
 * @brief  Receive an amount of data in blocking mode.
 * @param  hdai pointer to a DAI_HandleTypeDef structure that contains
 *              the configuration information for DAI module.
 * @param  pData Pointer to data buffer
 * @param  Size Amount of samples to be received
 * @param  Timeout Timeout duration
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DAI_Receive(DAI_HandleTypeDef *hdai, uint8_t *pData, uint16_t Size, uint32_t Timeout)
{
  uint32_t tickstart = HAL_GetTick();

  if ((pData == NULL) || (Size == 0U))
  {
    return HAL_ERROR;
  }

  if (hdai->State == HAL_DAI_STATE_READY)
  {
    /* Process Locked */
    __HAL_LOCK(hdai);

    hdai->pBuffPtr = pData;
    hdai->XferSize = Size;
    hdai->XferCount = Size;
    hdai->State = HAL_DAI_STATE_BUSY;
    hdai->ErrorCode = HAL_DAI_ERROR_NONE;

    /* Start capture */
    DAI_StartCapture(hdai);
    
    /* Check if the DAI is already enabled */
    if (__HAL_IS_DAI_STANDBY(hdai))
    {
      /* Enable DAI peripheral */
      __HAL_DAI_ACTIVATE(hdai);
    }
    
    /* Receive data */
    while (hdai->XferCount > 0U)
    {
      if(__HAL_DAI_GET_FLAG(hdai, DAI_FLAG_RXNE))
      {
        if (hdai->Init.DataSize == DAI_DATASIZE_16BIT)
        {
          *(uint16_t*)hdai->pBuffPtr = hdai->Instance->DR;
          hdai->pBuffPtr+=2;
        }
        else
        {
          *(uint32_t*)hdai->pBuffPtr = hdai->Instance->DR;
          hdai->pBuffPtr+=4;
        }
        hdai->XferCount--;
      }
      else
      {
        /* Check for the Timeout */
        if ((((HAL_GetTick() - tickstart) > Timeout) || (Timeout == 0U)) && (Timeout != HAL_MAX_DELAY))
        {
          /* Update error code */
          hdai->ErrorCode |= HAL_DAI_ERROR_TIMEOUT;

          /* Clear all the flags */
          // hdai->Instance->CLRFR = 0xFFFFFFFFU;

          /* Disable DAI peripheral */
          /* No need to check return value because state update, unlock and error return will be performed later */
          (void)DAI_Disable(hdai);

          /* Flush the fifo */
          __HAL_DAI_FLUSH_FIFO(hdai);

          /* Change the DAI state */
          hdai->State = HAL_DAI_STATE_READY;

          /* Process Unlocked */
          __HAL_UNLOCK(hdai);

          return HAL_ERROR;
        }
      }
    }

    hdai->State = HAL_DAI_STATE_READY;

    /* Process Unlocked */
    __HAL_UNLOCK(hdai);

    return HAL_OK;
  }
  else
  {
    return HAL_BUSY;
  }
}

/**
 * @brief  Receive an amount of data in non-blocking mode with Interrupt.
 * @param  hdai pointer to a DAI_HandleTypeDef structure that contains
 *              the configuration information for DAI module.
 * @param  pData Pointer to data buffer
 * @param  Size Amount of samples to be received
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DAI_Receive_IT(DAI_HandleTypeDef *hdai, uint8_t *pData, uint16_t Size)
{
  if ((pData == NULL) || (Size == 0U))
  {
    return HAL_ERROR;
  }

  if (hdai->State == HAL_DAI_STATE_READY)
  {
    /* Process Locked */
    __HAL_LOCK(hdai);

    hdai->pBuffPtr = pData;
    hdai->XferSize = Size;
    hdai->XferCount = Size;
    hdai->ErrorCode = HAL_DAI_ERROR_NONE;
    hdai->State = HAL_DAI_STATE_BUSY;

    if (hdai->Init.DataSize <= DAI_DATASIZE_16BIT)
    {
      hdai->InterruptServiceRoutine = DAI_Receive_IT16Bit;
    }
    else
    {
      hdai->InterruptServiceRoutine = DAI_Receive_IT24Bit;
    }

    __HAL_DAI_FLUSH_FIFO(hdai);

    /* Enable RX request and overflow interrupts */
    __HAL_DAI_ENABLE_IT(hdai, DAI_IT_RXNE | DAI_IT_FIFO | DAI_IT_OVRFLOW);

    /* Start capture */
    DAI_StartCapture(hdai);
    
    /* Check if the DAI is already enabled */
    if (__HAL_IS_DAI_STANDBY(hdai))
    {
      /* Enable DAI peripheral */
      __HAL_DAI_ACTIVATE(hdai);
    }

    /* Process Unlocked */
    __HAL_UNLOCK(hdai);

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
 * @param  hdai pointer to a DAI_HandleTypeDef structure that contains
 *              the configuration information for DAI module.
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DAI_DMAHPause(DAI_HandleTypeDef *hdai)
{
  /* Process Locked */
  __HAL_LOCK(hdai);

  /* Stop capture */
  DAI_StopCapture(hdai);
  
  __HAL_DAI_STANDBY(hdai);

  /* Pause the audio file playing by disabling the DAI DMA requests */
  CLEAR_BIT(hdai->Instance->CFGR, DAI_DMA_ENABLE);

  // /* Flush the fifo */
  // __HAL_DAI_FLUSH_FIFO_WITHOUT_STATE(hdai);

  /* Process Unlocked */
  __HAL_UNLOCK(hdai);

  return HAL_OK;
}

/**
 * @brief Resume the audio stream playing from the Media.
 * @param  hdai pointer to a DAI_HandleTypeDef structure that contains
 *              the configuration information for DAI module.
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DAI_DMAHResume(DAI_HandleTypeDef *hdai)
{
  /* Process Locked */
  __HAL_LOCK(hdai);

  // /* Flush the fifo */
  // __HAL_DAI_FLUSH_FIFO_WITHOUT_STATE(hdai);

  /* Enable the DAI DMA requests */
  SET_BIT(hdai->Instance->CFGR, DAI_DMA_ENABLE);

  /* Start capture */
  DAI_StartCapture(hdai);
  
  /* Check if the DAI is already enabled */
  if (__HAL_IS_DAI_STANDBY(hdai))
  {
    /* Enable DAI peripheral */
    __HAL_DAI_ACTIVATE(hdai);
  }
  
  /* Process Unlocked */
  __HAL_UNLOCK(hdai);

  return HAL_OK;
}

/**
 * @brief Stop the audio stream playing from the Media.
 * @param  hdai pointer to a DAI_HandleTypeDef structure that contains
 *              the configuration information for DAI module.
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DAI_DMAStop(DAI_HandleTypeDef *hdai)
{
  HAL_StatusTypeDef status = HAL_OK;

  /* Process Locked */
  __HAL_LOCK(hdai);
  
  /* Disable the DAI DMA request */
  CLEAR_BIT(hdai->Instance->CFGR, DAI_DMA_ENABLE);

  /* Disable DAI peripheral */
  if (DAI_Disable(hdai) != HAL_OK)
  {
    status = HAL_ERROR;
  }

  /* Abort the DAI Rx DMA Stream */
  if ((hdai->State == HAL_DAI_STATE_BUSY) && (hdai->hdmarx != NULL))
  {
    if (hdai->hdmarx->hdmax != NULL)
    {
      /* DMAX backend abort */
      if (HAL_DMAX_Abort(hdai->hdmarx->hdmax) != HAL_OK)
      {
        /* If the DMA Rx errorCode is different from DMA No Transfer then return Error */
        if (hdai->hdmarx->hdmax->ErrorCode != HAL_DMAX_ERROR_NO_XFER)
        {
          status = HAL_ERROR;
          hdai->ErrorCode |= HAL_DAI_ERROR_DMA;
        }
      }
    }
    else
    {
      /* DMAH backend abort */
      if (HAL_DMAH_Abort(hdai->hdmarx->hdmah) != HAL_OK)
      {
        /* If the DMA Rx errorCode is different from DMA No Transfer then return Error */
        if (hdai->hdmarx->hdmah->ErrorCode != HAL_DMAH_ERROR_NO_XFER)
        {
          status = HAL_ERROR;
          hdai->ErrorCode |= HAL_DAI_ERROR_DMA;
        }
      }
    }
  }

  /* Disabled All interrupt and clear all the flag */
  WRITE_REG(hdai->Instance->IER, 0);

  /* Flush the fifo */
  __HAL_DAI_FLUSH_FIFO_WITHOUT_STATE(hdai);

  /* Set hdai state to ready */
  hdai->State = HAL_DAI_STATE_READY;

  /* Process Unlocked */
  __HAL_UNLOCK(hdai);

  return status;
}

/**
 * @brief  Receive an amount of data in non-blocking mode with DMA.
 * @param  hdai pointer to a DAI_HandleTypeDef structure that contains
 *              the configuration information for DAI module.
 * @param  pData Pointer to data buffer
 * @param  Size Amount of samples to be received
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DAI_Receive_DMA(DAI_HandleTypeDef *hdai, uint8_t *pData,
                                       uint16_t Size, uint8_t en_IRQ)
{
  HAL_StatusTypeDef status = HAL_OK;
  uint32_t srcAddr;

  if ((hdai == NULL) || (pData == NULL) || (Size == 0U) || (hdai->hdmarx == NULL))
  {
    return HAL_ERROR;
  }

  if (hdai->State != HAL_DAI_STATE_READY)
  {
    return HAL_BUSY;
  }

  /* Process Locked */
  __HAL_LOCK(hdai);
  
  /* Initialize transfer parameters */
  hdai->pBuffPtr = pData;
  hdai->XferSize = Size;
  hdai->XferCount = Size;
  hdai->ErrorCode = HAL_DAI_ERROR_NONE;
  hdai->State = HAL_DAI_STATE_BUSY;

  srcAddr = (uint32_t)&hdai->Instance->DR;

  if (hdai->hdmarx->hdmax != NULL)
  {
    /* Use DMAX backend (Extended DMA) */
    hdai->hdmarx->hdmax->XferBlockCpltCallback = NULL;
    hdai->hdmarx->hdmax->XferCpltCallback = DAI_DMAXRxCplt;
    hdai->hdmarx->hdmax->XferErrorCallback = DAI_DMAXError;
    hdai->hdmarx->hdmax->XferAbortCallback = DAI_DMAXAbort;

    if(en_IRQ)
   {
     status = HAL_DMAX_Start_IT(hdai->hdmarx->hdmax, srcAddr, (uint32_t)hdai->pBuffPtr, hdai->XferSize);
   }
   else
    {
     status = HAL_DMAX_Start(hdai->hdmarx->hdmax, srcAddr, (uint32_t)hdai->pBuffPtr, hdai->XferSize);
    }
   
  }
  else
  {
    /* Use DMAH backend (DMA Half-word) */
    /* Note: XferAbortCallback set to NULL as abort is handled by HAL_DAI_DMAStop */
    hdai->hdmarx->hdmah->XferCpltCallback = DAI_DMAHRxCplt;
    hdai->hdmarx->hdmah->XferErrorCallback = DAI_DMAHError;
    hdai->hdmarx->hdmah->XferAbortCallback = NULL;
    
    if(en_IRQ)
    {
      status = HAL_DMAH_Start_IT(hdai->hdmarx->hdmah, srcAddr, (uint32_t)hdai->pBuffPtr, hdai->XferSize);
    }
    else
    {
      status = HAL_DMAH_Start(hdai->hdmarx->hdmah, srcAddr, (uint32_t)hdai->pBuffPtr, hdai->XferSize);
    }

    
    
  }
    
  if (status == HAL_OK)
  {
    /* Enable overflow/underrun interrupt for error handling */
    __HAL_DAI_ENABLE_IT(hdai, DAI_IT_OVRFLOW);

    /* Enable DAI Rx DMA Request */
    SET_BIT(hdai->Instance->CFGR, DAI_DMA_ENABLE);

    /* Start capture */
    DAI_StartCapture(hdai);
    
    /* Activate DAI peripheral if in standby mode */
    if (__HAL_IS_DAI_STANDBY(hdai))
    {
      __HAL_DAI_ACTIVATE(hdai);
    }
    
    __HAL_UNLOCK(hdai);
    return HAL_OK;
  }
  else
  {
    __HAL_UNLOCK(hdai);
    return HAL_ERROR;
  }
  

}

#endif /* HAL_DMA_MODULE_ENABLED */

/**
 * @brief Abort the current transfer and disable the DAI.
 * @param  hdai pointer to a DAI_HandleTypeDef structure that contains
 *              the configuration information for DAI module.
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DAI_Abort(DAI_HandleTypeDef *hdai)
{
  HAL_StatusTypeDef status = HAL_OK;

  /* Process Locked */
  __HAL_LOCK(hdai);

  /* Disable DAI peripheral */
  if (DAI_Disable(hdai) != HAL_OK)
  {
    status = HAL_ERROR;
  }

   #if defined(HAL_DMA_MODULE_ENABLED)
  /* Check DAI DMA is enabled or not */
  if (READ_BIT(hdai->Instance->CFGR, DAI_DMA_ENABLE) == DAI_DMA_ENABLE)
  {
    /* Disable the DAI DMA request */
    CLEAR_BIT(hdai->Instance->CFGR, DAI_DMA_ENABLE);

    /* Abort the DAI Rx DMA Stream */
    if ((hdai->State == HAL_DAI_STATE_BUSY) && (hdai->hdmarx != NULL))
    {
      if (HAL_DMAH_Abort(hdai->hdmarx->hdmah) != HAL_OK)
      {
        /* If the DMA Rx errorCode is different from DMA No Transfer then return Error */
        if (hdai->hdmarx->hdmah->ErrorCode != HAL_DMAH_ERROR_NO_XFER)
        {
          status = HAL_ERROR;
          hdai->ErrorCode |= HAL_DAI_ERROR_DMA;
        }
      }
    }
  }
  #endif

  /* Disabled All interrupt and clear all the flag */
  hdai->Instance->IER = 0;

  /* Flush the fifo */
  __HAL_DAI_FLUSH_FIFO_WITHOUT_STATE(hdai);

  /* Set hdai state to ready */
  hdai->State = HAL_DAI_STATE_READY;

  /* Process Unlocked */
  __HAL_UNLOCK(hdai);

  return status;
}

/**
 * @brief  Enable the Rx mute detection.
 * @param  hdai pointer to a DAI_HandleTypeDef structure that contains
 *              the configuration information for DAI module.
 * @param  channel Channel to be muted
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DAI_RxMute(DAI_HandleTypeDef *hdai, HAL_DAI_Channel_e channel)
{
  // if (hdai->State == HAL_DAI_STATE_READY)
  {
    switch (channel)
      {
      case HAL_DAI_CHANNEL_MONO_RIGHT:
          if (hdai->context & DAI_CONTEXT_FLAG_RSOFTMUTE)
          {
            return HAL_OK;
          }
          __HAL_DAI_RCH_MUTE(hdai);
          hdai->context |= (DAI_CONTEXT_FLAG_RSOFTMUTE);
        break;
      case HAL_DAI_CHANNEL_MONO_LEFT:
          if (hdai->context & DAI_CONTEXT_FLAG_LSOFTMUTE)
          {
            return HAL_OK;
          }
          __HAL_DAI_LCH_MUTE(hdai);
          hdai->context |= (DAI_CONTEXT_FLAG_LSOFTMUTE);
        break;

      case HAL_DAI_CHANNEL_STEREO:
      default:
          if (!(hdai->context & DAI_CONTEXT_FLAG_LSOFTMUTE))
          {
            __HAL_DAI_LCH_MUTE(hdai);
            hdai->context |= (DAI_CONTEXT_FLAG_LSOFTMUTE);
          }

          if (!(hdai->context & DAI_CONTEXT_FLAG_RSOFTMUTE))
          {
            __HAL_DAI_RCH_MUTE(hdai);
            hdai->context |= (DAI_CONTEXT_FLAG_RSOFTMUTE);
          }
      }

    return HAL_OK;
  }
  return HAL_ERROR;
}

/**
 * @brief  Disable the Rx mute detection.
 * @param  hdai pointer to a DAI_HandleTypeDef structure that contains
 *              the configuration information for DAI module.
 * @param  channel Channel to be unmuted
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DAI_RxUnMute(DAI_HandleTypeDef *hdai, HAL_DAI_Channel_e channel)
{
  // if (hdai->State == HAL_DAI_STATE_READY)
  {
  switch (channel)
  {
  case HAL_DAI_CHANNEL_MONO_RIGHT:
      if (!(hdai->context & DAI_CONTEXT_FLAG_RSOFTMUTE))
      {
        return HAL_OK;
      }
      __HAL_DAI_RCH_UNMUTE(hdai);
      hdai->context &= ~(DAI_CONTEXT_FLAG_RSOFTMUTE);
    break;
  case HAL_DAI_CHANNEL_MONO_LEFT:
      if (!(hdai->context & DAI_CONTEXT_FLAG_LSOFTMUTE))
      {
        return HAL_OK;
      }
      __HAL_DAI_LCH_UNMUTE(hdai);
      hdai->context &= ~(DAI_CONTEXT_FLAG_LSOFTMUTE);
    break;

  case HAL_DAI_CHANNEL_STEREO:
      if (hdai->context & DAI_CONTEXT_FLAG_LSOFTMUTE)
      {
        __HAL_DAI_LCH_UNMUTE(hdai);
        hdai->context &= ~(DAI_CONTEXT_FLAG_LSOFTMUTE);
      }

      if (hdai->context & DAI_CONTEXT_FLAG_RSOFTMUTE)
      {
        __HAL_DAI_RCH_UNMUTE(hdai);
        hdai->context &= ~(DAI_CONTEXT_FLAG_RSOFTMUTE);
      }
    default:
      return HAL_ERROR;
  }
  return HAL_OK;
  }
  return HAL_ERROR;
}

/**
 * @brief  configure the Rx channel digital gain.
 * @param  hdai pointer to a DAI_HandleTypeDef structure that contains
 *              the configuration information for DAI module.
 * @param  channel Channel to be configured
 * @param  gain Gain value to be set, should be in the range of -127 to 0 dB, step is 1dB
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DAI_Set_Volume(DAI_HandleTypeDef *hdai, HAL_DAI_Channel_e channel, int8_t gain)
{
  // if (hdai->State == HAL_DAI_STATE_READY)
  {
    switch (channel)
  {
  case HAL_DAI_CHANNEL_MONO_RIGHT:
      if(hdai->Init.RightGain != gain)
      {
        WRITE_REG(hdai->Instance->RCDG, ((uint8_t)gain & 0x7f) | ((hdai->context & DAI_CONTEXT_FLAG_RSOFTMUTE) >> DAI_CONTEXT_FLAG_RSOFTMUTE_POS));
        hdai->Init.RightGain = gain;
      }
    break;
  case HAL_DAI_CHANNEL_MONO_LEFT:
      if(hdai->Init.LeftGain != gain)
      {
        WRITE_REG(hdai->Instance->LCDG, ((uint8_t)gain & 0x7f) | ((hdai->context & DAI_CONTEXT_FLAG_LSOFTMUTE) >> DAI_CONTEXT_FLAG_LSOFTMUTE_POS));
        hdai->Init.LeftGain = gain;
      }
    break;

  case HAL_DAI_CHANNEL_STEREO:
      if(hdai->Init.LeftGain != gain)
      {
        hdai->Init.LeftGain = gain;
        WRITE_REG(hdai->Instance->LCDG, ((uint8_t)gain & 0x7f) | ((hdai->context & DAI_CONTEXT_FLAG_LSOFTMUTE) >> DAI_CONTEXT_FLAG_LSOFTMUTE_POS));
      }
      if(hdai->Init.RightGain != gain)
      {
        hdai->Init.RightGain = gain;
        WRITE_REG(hdai->Instance->RCDG, ((uint8_t)gain & 0x7f) | ((hdai->context & DAI_CONTEXT_FLAG_RSOFTMUTE) >> DAI_CONTEXT_FLAG_RSOFTMUTE_POS));
      }
  default:
    return HAL_ERROR;
  }

    return HAL_OK;
  }
  return HAL_ERROR;
}

/**
 * @brief  Enable the Rx high-pass filter.
 * @param  hdai pointer to a DAI_HandleTypeDef structure that contains
 *              the configuration information for DAI module.
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DAI_Enable_HPFLT(DAI_HandleTypeDef *hdai)
{
  // if (hdai->State == HAL_DAI_STATE_READY)
  {
    if (!(hdai->context & DAI_CONTEXT_FLAG_HPFEN))
    {
      SET_BIT(hdai->Instance->HPFCR, DAI_HIGHPASS_FILTER_ENABLE);
      hdai->context |= DAI_CONTEXT_FLAG_HPFEN;
    }
    return HAL_OK;
  }
  return HAL_ERROR;
}

/**
 * @brief  Disable the Rx high-pass filter.
 * @param  hdai pointer to a DAI_HandleTypeDef structure that contains
 *              the configuration information for DAI module.
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DAI_Disable_HPFLT(DAI_HandleTypeDef *hdai)
{
  // if (hdai->State == HAL_DAI_STATE_READY)
  {
    if (hdai->context & DAI_CONTEXT_FLAG_HPFEN)
    {
      CLEAR_BIT(hdai->Instance->HPFCR, DAI_HIGHPASS_FILTER_ENABLE);
      hdai->context &= ~DAI_CONTEXT_FLAG_HPFEN;
    }
    return HAL_OK;
  }
  return HAL_ERROR;
}

/**
 * @brief  configure the Rx wind filter.
 * @param  hdai pointer to a DAI_HandleTypeDef structure that contains
 *              the configuration information for DAI module.
 * @param  mode Wind filter mode to be set
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DAI_Set_WNDFLT(DAI_HandleTypeDef *hdai, HAL_DAI_WindFilter_e mode)
{
  // if (hdai->State != HAL_DAI_STATE_RESET)
  {
    uint8_t cur_md = ((hdai->context & DAI_CONTEXT_FLAG_WNDFMD_MSK)>>DAI_CONTEXT_FLAG_WNDFMD_POS) & 0x3;
    if (cur_md == (uint8_t)mode)
    {
      return HAL_OK;
    }
    hdai->context &= ~(DAI_CONTEXT_FLAG_WNDFMD_MSK);
    switch (mode)
    {
    case HAL_DAI_WIND_FILTER_MODE_OFF:
      CLEAR_BIT(hdai->Instance->WNFCR, DAI_WIND_FILTER_MODE_MASK);
      break;
    case HAL_DAI_WIND_FILTER_MODE_1:
      MODIFY_REG(hdai->Instance->WNFCR, DAI_WIND_FILTER_MODE_MASK, DAI_WIND_FILTER_MODE_1);
      hdai->context |= (DAI_CONTEXT_FLAG_WNDFMD_1);
      break;
    case HAL_DAI_WIND_FILTER_MODE_2:
      MODIFY_REG(hdai->Instance->WNFCR, DAI_WIND_FILTER_MODE_MASK, DAI_WIND_FILTER_MODE_2);
      hdai->context |= (DAI_CONTEXT_FLAG_WNDFMD_2);
      break;
    case HAL_DAI_WIND_FILTER_MODE_3:
      MODIFY_REG(hdai->Instance->WNFCR, DAI_WIND_FILTER_MODE_MASK, DAI_WIND_FILTER_MODE_3);
      hdai->context |= (DAI_CONTEXT_FLAG_WNDFMD_3);
      break;
    default:
      break;
    }

    return HAL_OK;
  }
  return HAL_ERROR;
}

/**
 * @brief  configure the Rx automatic gain control.
 * @param  hdai pointer to a DAI_HandleTypeDef structure that contains
 *              the configuration information for DAI module.
 * @param  AgcCfg Pointer to a DAI_AGCInitTypeDef structure that contains
 *              the AGC configuration parameters.
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DAI_Set_AGC(DAI_HandleTypeDef *hdai, DAI_AGCInitTypeDef *AgcCfg)
{
  // if (hdai->Init.AgcCfg == NULL)
  //   return HAL_ERROR;

  // DAI_AGCInitTypeDef *AgcCfg = hdai->Init.AgcCfg;

  // if (hdai->State != HAL_DAI_STATE_RESET)
  {
    if (AgcCfg->Activation == ENABLE)
    {

#define __HAL_DAI_ALC_BITS_MODIFY(__HANDLE__, REG, BIT_FIELD, value) \
  MODIFY_REG(__HANDLE__->Instance->REG, (BIT_FIELD##_Msk), ((value << BIT_FIELD##_Pos) & (BIT_FIELD##_Msk)));

      WRITE_REG(hdai->Instance->ALCR0, (hdai->Instance->ALCR0 & (~(DAI_ALCR0_ALCSYNC | DAI_ALCR0_TGTLVLSEL_Msk))) |
                              (DAI_ALCR0_ALCEN | (AgcCfg->TargetLevel << 2)));

      __HAL_DAI_ALC_BITS_MODIFY(hdai, ALCR1, DAI_ALCR1_HOLDTMSEL, AgcCfg->HoldTime);
      __HAL_DAI_ALC_BITS_MODIFY(hdai, ALCR2, DAI_ALCR2_DCYTMSEL, AgcCfg->DecayTime);
      __HAL_DAI_ALC_BITS_MODIFY(hdai, ALCR2, DAI_ALCR2_ATKTMSEL, AgcCfg->AttackTime);

      __HAL_DAI_ALC_BITS_MODIFY(hdai, ALCR3, DAI_ALCR3_MAXGAINSEL, AgcCfg->MaxGain);
      __HAL_DAI_ALC_BITS_MODIFY(hdai, ALCR4, DAI_ALCR4_MINGAINSEL, AgcCfg->MinGain);

      if (AgcCfg->NGActivation == ENABLE)
      {
        MODIFY_REG(hdai->Instance->ALCR1, DAI_ALCR1_NSGEN_Msk, DAI_ALCR1_NSGEN);
        __HAL_DAI_ALC_BITS_MODIFY(hdai, ALCR1, DAI_ALCR1_NSGTHDSEL, AgcCfg->NGThreshold);
      }

      hdai->context |= (DAI_CONTEXT_FLAG_AGCEN);
    }
    else
    {
      hdai->Instance->ALCR0 &= ~DAI_ALCR0_ALCEN;
      hdai->context &= ~(DAI_CONTEXT_FLAG_AGCEN);
    }
    return HAL_OK;
  }
  return HAL_ERROR;
}


/**
 * @brief  enable the left channel.
 * @param  hdai pointer to a DAI_HandleTypeDef structure that contains
 *              the configuration information for DAI module.
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DAI_Enable_Left_Channel(DAI_HandleTypeDef *hdai)
{
  if(hdai->context & DAI_CONTEXT_FLAG_LEFTEN)
  {
      return HAL_OK;
  }
  else
  {
      CLEAR_BIT(hdai->Instance->DIFSR, DAI_CHANNEL_LEFT_DISABLE);
      hdai->context |= DAI_CONTEXT_FLAG_LEFTEN;
  }
  return HAL_OK;
}

/**
 * @brief  disable the left channel.
 * @param  hdai pointer to a DAI_HandleTypeDef structure that contains
 *              the configuration information for DAI module.
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DAI_Disable_Left_Channel(DAI_HandleTypeDef *hdai)
{
  if(hdai->context & DAI_CONTEXT_FLAG_LEFTEN)
  {
      SET_BIT(hdai->Instance->DIFSR, DAI_CHANNEL_LEFT_DISABLE);
      hdai->context &= ~DAI_CONTEXT_FLAG_LEFTEN;
  }
  else
  {
      return HAL_OK;
  }
  return HAL_OK;
}

/**
 * @brief  enable the right channel.
 * @param  hdai pointer to a DAI_HandleTypeDef structure that contains
 *              the configuration information for DAI module.
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DAI_Enable_Right_Channel(DAI_HandleTypeDef *hdai)
{
  if(hdai->context & DAI_CONTEXT_FLAG_RIGHTEN)
  {
      return HAL_OK;
  }
  else
  {
      CLEAR_BIT(hdai->Instance->DIFSR, DAI_CHANNEL_RIGHT_DISABLE);
      hdai->context |= DAI_CONTEXT_FLAG_RIGHTEN;
  }
  return HAL_OK;
}

/**
 * @brief  disable the right channel.
 * @param  hdai pointer to a DAI_HandleTypeDef structure that contains
 *              the configuration information for DAI module.
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DAI_Disable_Right_Channel(DAI_HandleTypeDef *hdai)
{
  if(hdai->context & DAI_CONTEXT_FLAG_RIGHTEN)
  {
      SET_BIT(hdai->Instance->DIFSR, DAI_CHANNEL_RIGHT_DISABLE);
      hdai->context &= ~DAI_CONTEXT_FLAG_RIGHTEN;
  }
  else
  {
      return HAL_OK;
  }
  return HAL_OK;
}

/**
 * @brief  enable the left channel swap.
 * @param  hdai pointer to a DAI_HandleTypeDef structure that contains
 *              the configuration information for DAI module.
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DAI_Left_Channel_Swap_Enable(DAI_HandleTypeDef *hdai)
{
  if(hdai->context & DAI_CONTEXT_FLAG_LEFTSWAP)
  {
      return HAL_OK;
  }
  else
  {
      SET_BIT(hdai->Instance->PTHCR, DAI_DATA_PATH_LEFT_SWAP_ENABLE);
      hdai->context |= DAI_CONTEXT_FLAG_LEFTSWAP;
  }
  return HAL_OK;
}

/**
 * @brief  disable the left channel swap.
 * @param  hdai pointer to a DAI_HandleTypeDef structure that contains
 *              the configuration information for DAI module.
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DAI_Left_Channel_Swap_Disable(DAI_HandleTypeDef *hdai)
{
  if(hdai->context & DAI_CONTEXT_FLAG_LEFTSWAP)
  {
      CLEAR_BIT(hdai->Instance->PTHCR, DAI_DATA_PATH_LEFT_SWAP_ENABLE);
      hdai->context &= ~DAI_CONTEXT_FLAG_LEFTSWAP;
  }
  return HAL_OK;
}

/**
 * @brief  enable the right channel swap.
 * @param  hdai pointer to a DAI_HandleTypeDef structure that contains
 *              the configuration information for DAI module.
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DAI_Right_Channel_Swap_Enable(DAI_HandleTypeDef *hdai)
{
  if(hdai->context & DAI_CONTEXT_FLAG_RIGHTSWAP)
  {
      return HAL_OK;
  }
  else
  {
      SET_BIT(hdai->Instance->PTHCR, DAI_DATA_PATH_RIGHT_SWAP_ENABLE);
      hdai->context |= DAI_CONTEXT_FLAG_RIGHTSWAP;
  }
  return HAL_OK;
}

/**
 * @brief  disable the right channel swap.
 * @param  hdai pointer to a DAI_HandleTypeDef structure that contains
 *              the configuration information for DAI module.
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DAI_Right_Channel_Swap_Disable(DAI_HandleTypeDef *hdai)
{
  if(hdai->context & DAI_CONTEXT_FLAG_RIGHTSWAP)
  {
      CLEAR_BIT(hdai->Instance->PTHCR, DAI_DATA_PATH_RIGHT_SWAP_ENABLE);
      hdai->context &= ~DAI_CONTEXT_FLAG_RIGHTSWAP;
  }
  return HAL_OK;
}

/**
 * @brief  Handle DAI interrupt request.
 * @param  hdai pointer to a DAI_HandleTypeDef structure that contains
 *              the configuration information for DAI module.
 * @retval None
 */
void HAL_DAI_IRQHandler(DAI_HandleTypeDef *hdai)
{
  if (hdai->State != HAL_DAI_STATE_RESET)
  {
    uint32_t itflags = READ_REG(hdai->Instance->ISR);
    uint32_t itsources = READ_REG(hdai->Instance->IER);

    /* DAI Fifo request interrupt occurred -----------------------------------*/
    if ((((itflags & DAI_FLAG_FIFO) == DAI_FLAG_FIFO) && ((itsources & DAI_IT_FIFO) == DAI_IT_FIFO)) ||
        (((itflags & DAI_FLAG_RXNE) == DAI_FLAG_RXNE) && ((itsources & DAI_IT_RXNE) == DAI_IT_RXNE)))
    {
      /* Call the DAI IRQ handler function */
      hdai->InterruptServiceRoutine(hdai);
    }

    /* DAI Overrun error interrupt occurred ----------------------------------*/
    if (((itflags & DAI_FLAG_OVRFLOW) == DAI_FLAG_OVRFLOW) && ((itsources & DAI_IT_OVRFLOW) == DAI_IT_OVRFLOW))
    {
      /* Change the DAI error code */
      hdai->ErrorCode |= HAL_DAI_ERROR_OVR;
      /* the transfer is not stopped, we will forward the information to the user and we let
      the user decide what needs to be done */

#if (USE_HAL_DAI_REGISTER_CALLBACKS == 1)
      hdai->ErrorCallback(hdai);
#else
      HAL_DAI_ErrorCallback(hdai);
#endif /* USE_HAL_DAI_REGISTER_CALLBACKS */
    }
    else
    {
      /* Nothing to do */
    }
  }
}

/**
 * @brief Rx Transfer completed callback.
 * @param  hdai pointer to a DAI_HandleTypeDef structure that contains
 *              the configuration information for DAI module.
 * @retval None
 */
__weak void HAL_DAI_RxCpltCallback(DAI_HandleTypeDef *hdai)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hdai);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_DAI_RxCpltCallback could be implemented in the user file
   */
}

/**
 * @brief DAI error callback.
 * @param  hdai pointer to a DAI_HandleTypeDef structure that contains
 *              the configuration information for DAI module.
 * @retval None
 */
__weak void HAL_DAI_ErrorCallback(DAI_HandleTypeDef *hdai)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hdai);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_DAI_ErrorCallback could be implemented in the user file
   */
}

/**
 * @}
 */

/** @defgroup DAI_Exported_Functions_Group3 Peripheral State functions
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

/**
 * @brief  Fill DAI handle with default configuration values.
 * @param  hdai pointer to a DAI_HandleTypeDef structure that contains
 *              the configuration information for DAI module.
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DAI_Fill_with_Default(DAI_HandleTypeDef *hdai)
{
  if (hdai == NULL)
    return HAL_ERROR;

  hdai->Instance = (DAI_TypeDef *)DAI_BASE;

  hdai->Init.Mclk = DAI_MCK_12MHZ;

  hdai->Init.SampleRate = DAI_AUDIO_FREQUENCY_48K;
  hdai->Init.DataSize = DAI_DATASIZE_16BIT;
  hdai->Init.DataPacked = ENABLE;
  hdai->Init.ChannelMode = HAL_DAI_CHANNEL_STEREO;

  hdai->Init.AudioInterface = DAI_AUDIOINTF_PARALLEL_RAM_MODE;

  hdai->Init.WindFilterMode = HAL_DAI_WIND_FILTER_MODE_OFF;

  hdai->Init.LeftGain = 0;
  hdai->Init.RightGain = 0;

  hdai->Init.AgcCfg = &AgcCfg_Def;

  return HAL_OK;
}

/**
 * @brief  Return the DAI handle state.
 * @param  hdai pointer to a DAI_HandleTypeDef structure that contains
 *              the configuration information for DAI module.
 * @retval HAL state
 */
HAL_DAI_StateTypeDef HAL_DAI_GetState(const DAI_HandleTypeDef *hdai)
{
  return hdai->State;
}

/**
 * @brief  Return the DAI error code.
 * @param  hdai pointer to a DAI_HandleTypeDef structure that contains
 *              the configuration information for the specified DAI Block.
 * @retval DAI Error Code
 */
uint32_t HAL_DAI_GetError(const DAI_HandleTypeDef *hdai)
{
  return hdai->ErrorCode;
}

/**
 * @}
 */

/**
 * @}
 */

/** @addtogroup DAI_Private_Functions
 * @brief      Private functions
 * @{
 */

/**
 * @brief  Disable the DAI and wait for the disabling.
 * @param  hdai pointer to a DAI_HandleTypeDef structure that contains
 *              the configuration information for DAI module.
 * @retval None
 */
static HAL_StatusTypeDef DAI_Disable(DAI_HandleTypeDef *hdai)
{
  HAL_StatusTypeDef status = HAL_OK;

  /* Stop capture */
  DAI_StopCapture(hdai);
  
  __HAL_DAI_FLUSH_FIFO_WITHOUT_STATE(hdai);

  /* Disable the DAI Instance */
  __HAL_DAI_STANDBY(hdai);

  // HAL_Delay(2);
  // hdai->ErrorCode |= HAL_DAI_ERROR_TIMEOUT;

  return status;
}

/**
 * @brief  Rx Handler for Receive in Interrupt mode for 16-Bit transfer.
 * @param  hdai pointer to a DAI_HandleTypeDef structure that contains
 *              the configuration information for DAI module.
 * @retval None
 */
static void DAI_Receive_IT16Bit(DAI_HandleTypeDef *hdai)
{
  /* Receive data */
  *(uint16_t*)hdai->pBuffPtr = hdai->Instance->DR & 0x0000FFFF;
  hdai->pBuffPtr+=2;
  hdai->XferCount--;

  /* Check end of the transfer */
  if (hdai->XferCount == 0U)
  {
    /* Disable RX request and overflow interrupts */
    __HAL_DAI_DISABLE_IT(hdai, DAI_IT_RXNE | DAI_IT_FIFO | DAI_IT_OVRFLOW);

    __HAL_DAI_FLUSH_FIFO_WITHOUT_STATE(hdai);

    hdai->State = HAL_DAI_STATE_READY;
#if (USE_HAL_DAI_REGISTER_CALLBACKS == 1)
    hdai->RxCpltCallback(hdai);
#else
    HAL_DAI_RxCpltCallback(hdai);
#endif /* USE_HAL_DAI_REGISTER_CALLBACKS */
  }
}

/**
 * @brief  Rx Handler for Receive in Interrupt mode for 32-Bit transfer.
 * @param  hdai pointer to a DAI_HandleTypeDef structure that contains
 *              the configuration information for DAI module.
 * @retval None
 */
static void DAI_Receive_IT24Bit(DAI_HandleTypeDef *hdai)
{
  /* Receive data */
  if(hdai->Init.DataPacked == ENABLE)
  {
    /* assume that the refactor setting is DAI_DATA_ALIGNMENT_MODE_RIGHT */
    *(uint32_t*)hdai->pBuffPtr = hdai->Instance->DR & 0x00FFFFFF;
    hdai->pBuffPtr+=3;
  }
  else {
    *(uint32_t*)hdai->pBuffPtr = hdai->Instance->DR & 0x00FFFFFF;
    hdai->pBuffPtr+=4;
  }
  hdai->XferCount--;

  /* Check end of the transfer */
  if (hdai->XferCount == 0U)
  {
    /* Disable RX request and overflow interrupts */
    __HAL_DAI_DISABLE_IT(hdai, DAI_IT_RXNE | DAI_IT_FIFO | DAI_IT_OVRFLOW);

    __HAL_DAI_FLUSH_FIFO_WITHOUT_STATE(hdai);

    hdai->State = HAL_DAI_STATE_READY;
#if (USE_HAL_DAI_REGISTER_CALLBACKS == 1)
    hdai->RxCpltCallback(hdai);
#else
    HAL_DAI_RxCpltCallback(hdai);
#endif /* USE_HAL_DAI_REGISTER_CALLBACKS */
  }
}

static void DAI_Init_Process(DAI_HandleTypeDef *hdai)
{
  __HAL_DAI_LCH_MUTE(hdai);
  __HAL_DAI_RCH_MUTE(hdai);
  hdai->context |= (DAI_CONTEXT_FLAG_LSOFTMUTE | DAI_CONTEXT_FLAG_RSOFTMUTE);
  __HAL_DAI_LCH_HRAD_UNMUTE(hdai);
  __HAL_DAI_RCH_HRAD_UNMUTE(hdai);
  hdai->context &= ~(DAI_CONTEXT_FLAG_LHARDMUTE | DAI_CONTEXT_FLAG_RHARDMUTE);

  /* DAI pdm oversample rate */
  uint16_t osr;
  switch (hdai->Init.SampleRate)
  {
  case DAI_AUDIO_FREQUENCY_8K:  // ratio = 16
  case DAI_AUDIO_FREQUENCY_11K: // ratio = 16
    osr = DAI_PDM_OVERSAMPLERATE_16X;
    break;
  case DAI_AUDIO_FREQUENCY_16K: // ratio = 12
    osr = DAI_PDM_OVERSAMPLERATE_12X;
    break;
  default: // ratio = 4
    osr = DAI_PDM_OVERSAMPLERATE_4X;
  }
  MODIFY_REG(hdai->Instance->RTSR, DAI_PDM_OVERSAMPLERATE_MASK, osr);

  MODIFY_REG(hdai->Instance->FSR, DAI_AUDIO_FREQUENCY_MASK, hdai->Init.SampleRate);

  MODIFY_REG(hdai->Instance->AIFCR, DAI_DATASIZE_MASK, hdai->Init.DataSize);
  /* set alignment to right, fixed refactor setting */
  SET_BIT(hdai->Instance->CFGR, DAI_DATA_ALIGNMENT_MODE_RIGHT);

  switch (hdai->Init.AudioInterface)
  {
  case DAI_AUDIOINTF_PARALLEL_RAM_MODE:
    CLEAR_BIT(hdai->Instance->AIFCR, DAI_AUDIOINTF_SERIAL_PAD_IIS);
    break;
  case DAI_AUDIOINTF_SERIAL_PAD_MODE:
    SET_BIT(hdai->Instance->AIFCR, DAI_AUDIOINTF_SERIAL_PAD_IIS);
    hdai->context &= ~(DAI_CONTEXT_FLAG_LRSWAP);
    SET_BIT(hdai->Instance->AIFCR, DAI_DATA_PAIRING_LEFT_FIRST);
    SET_BIT(hdai->Instance->CFGR, DAI_AUDIOINTF_SERIAL_DAC);
    break;
  case DAI_AUDIOINTF_SERIAL_DAC_MODE:
    SET_BIT(hdai->Instance->AIFCR, DAI_AUDIOINTF_SERIAL_PAD_IIS);
    hdai->context &= ~(DAI_CONTEXT_FLAG_LRSWAP);
    SET_BIT(hdai->Instance->AIFCR, DAI_DATA_PAIRING_LEFT_FIRST);
    CLEAR_BIT(hdai->Instance->CFGR, DAI_AUDIOINTF_SERIAL_DAC);
    break;
  default:
    return;
  }

  hdai->context |= (DAI_CONTEXT_FLAG_HPFEN);
  SET_BIT(hdai->Instance->HPFCR, DAI_HIGHPASS_FILTER_ENABLE);
  hdai->context &= ~(DAI_CONTEXT_FLAG_WNDFMD_MSK);
  CLEAR_BIT(hdai->Instance->WNFCR, DAI_WIND_FILTER_MODE_MASK);

  switch (hdai->Init.ChannelMode)
  {
  /* Cautious: if mono, iomux should be configured to output on clk12 or clk2 */
  case HAL_DAI_CHANNEL_MONO_LEFT:
    CLEAR_BIT(hdai->Instance->DIFSR, DAI_CHANNEL_LEFT_DISABLE);
    SET_BIT(hdai->Instance->DIFSR, DAI_CHANNEL_RIGHT_DISABLE);
    SET_BIT(hdai->Instance->CFGR, DAI_CHANNEL_DATA_INTERLEAVE_DISABLE);
    hdai->context |= (DAI_CONTEXT_FLAG_LEFTEN);
    break;
  case HAL_DAI_CHANNEL_MONO_RIGHT:
    CLEAR_BIT(hdai->Instance->DIFSR, DAI_CHANNEL_RIGHT_DISABLE);
    SET_BIT(hdai->Instance->DIFSR, DAI_CHANNEL_LEFT_DISABLE);
    SET_BIT(hdai->Instance->CFGR, DAI_CHANNEL_DATA_INTERLEAVE_DISABLE);
    hdai->context |= (DAI_CONTEXT_FLAG_RIGHTEN);
    break;
  case HAL_DAI_CHANNEL_STEREO:
  default:
    hdai->context |= (DAI_CONTEXT_FLAG_LEFTEN | DAI_CONTEXT_FLAG_RIGHTEN);
    CLEAR_BIT(hdai->Instance->DIFSR, DAI_CHANNEL_LEFT_DISABLE | DAI_CHANNEL_RIGHT_DISABLE);
    CLEAR_BIT(hdai->Instance->CFGR, DAI_CHANNEL_DATA_INTERLEAVE_DISABLE);
  }

  hdai->context &= ~(DAI_CONTEXT_FLAG_AGCEN);
  HAL_DAI_Set_AGC(hdai, hdai->Init.AgcCfg);

  /* Reset the DAI error code */
  hdai->ErrorCode = HAL_DAI_ERROR_NONE;

  /* Initialize the DAI state */
  hdai->State = HAL_DAI_STATE_READY;

  /* Initialize XferCount */
  hdai->XferCount = 0U;
}


 #if defined(HAL_DMA_MODULE_ENABLED)
/**
 * @brief  DMA receive transfer complete callback (DMAH backend).
 * @param  hdma Pointer to DMAH handle structure.
 * @retval None
 */
static void DAI_DMAHRxCplt(DMAH_HandleTypeDef *hdma)
{
  DAI_HandleTypeDef *hdai = (DAI_HandleTypeDef *)((DMAH_HandleTypeDef *)hdma)->Parent;

  /* Check if DMA in non-circular mode */
  if (hdma->Init.Mode != DMAH_DMAFC_CIRCULAR)
  {
    /* Disable DMA Request */
    CLEAR_BIT(hdai->Instance->CFGR, DAI_DMA_ENABLE);
    hdai->XferCount = 0U;

    /* Disable overflow/underrun interrupt */
    __HAL_DAI_DISABLE_IT(hdai, DAI_IT_OVRFLOW);

    hdai->State = HAL_DAI_STATE_READY;
  }

#if (USE_HAL_DAI_REGISTER_CALLBACKS == 1)
  hdai->RxCpltCallback(hdai);
#else
  HAL_DAI_RxCpltCallback(hdai);
#endif /* USE_HAL_DAI_REGISTER_CALLBACKS */
}

/**
 * @brief  DMA error callback (DMAH backend).
 * @param  hdma Pointer to DMAH handle structure.
 * @retval None
 */
static void DAI_DMAHError(DMAH_HandleTypeDef *hdma)
{
  DAI_HandleTypeDef *hdai = (DAI_HandleTypeDef *)((DMAH_HandleTypeDef *)hdma)->Parent;

  /* Set error code */
  hdai->ErrorCode |= HAL_DAI_ERROR_DMA;

  /* Disable DMA request */
  CLEAR_BIT(hdai->Instance->CFGR, DAI_DMA_ENABLE);

  /* Disable DAI peripheral (ignore return value, state will be updated before error callback) */
  (void)DAI_Disable(hdai);

  /* Reset state and transfer count */
  hdai->State = HAL_DAI_STATE_READY;
  hdai->XferCount = 0U;

  /* Trigger error callback */
#if (USE_HAL_DAI_REGISTER_CALLBACKS == 1)
  hdai->ErrorCallback(hdai);
#else
  HAL_DAI_ErrorCallback(hdai);
#endif /* USE_HAL_DAI_REGISTER_CALLBACKS */
}

/**
 * @brief  DMA abort callback (DMAH backend).
 * @param  hdma Pointer to DMAH handle structure.
 * @retval None
 */
static void DAI_DMAHAbort(DMAH_HandleTypeDef *hdma)
{
  DAI_HandleTypeDef *hdai = (DAI_HandleTypeDef *)((DMAH_HandleTypeDef *)hdma)->Parent;

  /* Disable DMA request and all interrupts */
  CLEAR_BIT(hdai->Instance->CFGR, DAI_DMA_ENABLE);
  hdai->Instance->IER = 0U;

  /* Disable peripheral and flush FIFO if not in clock config error state */
  if (hdai->ErrorCode != HAL_DAI_ERROR_WCKCFG)
  {
    (void)DAI_Disable(hdai);
    __HAL_DAI_FLUSH_FIFO_WITHOUT_STATE(hdai);
  }

  /* Reset state and transfer count */
  hdai->State = HAL_DAI_STATE_READY;
  hdai->XferCount = 0U;

  /* Trigger error callback */
#if (USE_HAL_DAI_REGISTER_CALLBACKS == 1)
  hdai->ErrorCallback(hdai);
#else
  HAL_DAI_ErrorCallback(hdai);
#endif /* USE_HAL_DAI_REGISTER_CALLBACKS */
}

/**
 * @brief  DMA receive process complete callback (DMAX backend).
 * @param  hdmax Pointer to DMAX handle structure.
 * @retval None
 */
static void DAI_DMAXRxCplt(DMAX_HandleTypeDef *hdmax)
{
  DAI_HandleTypeDef *hdai = (DAI_HandleTypeDef *)((DMAX_HandleTypeDef *)hdmax)->Parent;

  /* Check if DMA in non-circular mode */
  if (hdmax->Init.Mode != DMAX_DMAFC_CIRCULAR)
  {
    /* Disable DMA Request */
    CLEAR_BIT(hdai->Instance->CFGR, DAI_DMA_ENABLE);
    hdai->XferCount = 0U;

    /* Disable overflow/underrun interrupt */
    __HAL_DAI_DISABLE_IT(hdai, DAI_IT_OVRFLOW);

    hdai->State = HAL_DAI_STATE_READY;
  }

#if (USE_HAL_DAI_REGISTER_CALLBACKS == 1)
  hdai->RxCpltCallback(hdai);
#else
  HAL_DAI_RxCpltCallback(hdai);
#endif /* USE_HAL_DAI_REGISTER_CALLBACKS */
}

/**
 * @brief  DMA error callback (DMAX backend).
 * @param  hdmax Pointer to DMAX handle structure.
 * @retval None
 */
static void DAI_DMAXError(DMAX_HandleTypeDef *hdmax)
{
  DAI_HandleTypeDef *hdai = (DAI_HandleTypeDef *)((DMAX_HandleTypeDef *)hdmax)->Parent;

  /* Set error code */
  hdai->ErrorCode |= HAL_DAI_ERROR_DMA;

  /* Disable DMA request */
  CLEAR_BIT(hdai->Instance->CFGR, DAI_DMA_ENABLE);

  /* Disable DAI peripheral (ignore return value, state will be updated before error callback) */
  (void)DAI_Disable(hdai);

  /* Reset state and transfer count */
  hdai->State = HAL_DAI_STATE_READY;
  hdai->XferCount = 0U;

  /* Trigger error callback */
#if (USE_HAL_DAI_REGISTER_CALLBACKS == 1)
  hdai->ErrorCallback(hdai);
#else
  HAL_DAI_ErrorCallback(hdai);
#endif /* USE_HAL_DAI_REGISTER_CALLBACKS */
}

/**
 * @brief  DMA abort callback (DMAX backend).
 * @param  hdmax Pointer to DMAX handle structure.
 * @retval None
 */
static void DAI_DMAXAbort(DMAX_HandleTypeDef *hdmax)
{
  DAI_HandleTypeDef *hdai = (DAI_HandleTypeDef *)((DMAX_HandleTypeDef *)hdmax)->Parent;

  /* Disable DMA request and all interrupts */
  CLEAR_BIT(hdai->Instance->CFGR, DAI_DMA_ENABLE);
  hdai->Instance->IER = 0U;

  /* Disable peripheral and flush FIFO if not in clock config error state */
  if (hdai->ErrorCode != HAL_DAI_ERROR_WCKCFG)
  {
    (void)DAI_Disable(hdai);
    __HAL_DAI_FLUSH_FIFO_WITHOUT_STATE(hdai);
  }

  /* Reset state and transfer count */
  hdai->State = HAL_DAI_STATE_READY;
  hdai->XferCount = 0U;

  /* Trigger error callback */
#if (USE_HAL_DAI_REGISTER_CALLBACKS == 1)
  hdai->ErrorCallback(hdai);
#else
  HAL_DAI_ErrorCallback(hdai);
#endif /* USE_HAL_DAI_REGISTER_CALLBACKS */
}

#endif /* HAL_DMA_MODULE_ENABLED */

/**
 * @}
 */

#endif /* HAL_DAI_MODULE_ENABLED */
/**
 * @}
 */

/**
 * @}
 */
