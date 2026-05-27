/**
  ******************************************************************************
  * @file    py32h859_hal_jpeg.c
  * @author  MCD Application Team
  * @brief   JPEG HAL module driver.
  *          This file provides firmware functions to manage the following
  *          functionalities of the JPEG encoder/decoder peripheral:
  *           + Initialization and de-initialization functions
  *           + JPEG decoding processing functions
  *           + JPEG enable/disable header auto parsing functions (for decoding)
  *           + JPEG Input/Output Buffer configuration.
  *           + JPEG callback functions
  *           + IRQ handler management
  *           + Peripheral State and Error functions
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
     (#) Initialize the JPEG peripheral using HAL_JPEG_Init : No initialization parameters are required.
         Only the call to HAL_JPEG_Init is necessary to initialize the JPEG peripheral.

     (#) Note that for decoding operation the JPEG peripheral output data are organized in
         YCbCr blocks called MCU (Minimum Coded Unit) as defined in the JPEG specification
         ISO/IEC 10918-1 standard.
         It is up to the application to transform these YCbCr blocks to ARGB/RGBA data that can be displayed.

     (#) Use functions HAL_JPEG_Decode to start a JPEG decoding operation
        in polling method (blocking).

     (#) Use functions HAL_JPEG_Decode_IT to start a JPEG decoding operation
        with Interrupt method (not blocking).

     (#) Callback HAL_JPEG_DecodeCpltCallback is asserted when the HAL JPEG driver has
         ended the current JPEG decoding operation and all output data has been transmitted
         to the application.

     (#) Callback HAL_JPEG_ErrorCallback is asserted when an error occurred during
         the current operation. The application can call the function HAL_JPEG_GetError()
         to retrieve the error codes.

     (#) By default the HAL JPEG driver uses the default quantization tables
         as provided in the JPEG specification (ISO/IEC 10918-1 standard) for encoding.

      (#) To control JPEG state you can use the following function: HAL_JPEG_GetState()

     *** JPEG HAL driver macros list ***
     =============================================
     [..]
       Below the list of most used macros in JPEG HAL driver.

      (+) __HAL_JPEG_RESET_HANDLE_STATE : Reset JPEG handle state.
      (+) __HAL_JPEG_ENABLE             : Enable the JPEG peripheral.
      (+) __HAL_JPEG_DISABLE            : Disable the JPEG peripheral.
      (+) __HAL_JPEG_GET_FLAG           : Check the specified JPEG status flag.
      (+) __HAL_JPEG_CLEAR_FLAG         : Clear the specified JPEG status flag.
      (+) __HAL_JPEG_ENABLE_IT          : Enable the specified JPEG Interrupt.
      (+) __HAL_JPEG_DISABLE_IT         : Disable the specified JPEG Interrupt.
      (+) __HAL_JPEG_GET_IT_SOURCE      : returns the state of the specified JPEG Interrupt (Enabled or disabled).

  *** Callback registration ***
  =============================================

  The compilation define  USE_HAL_JPEG_REGISTER_CALLBACKS when set to 1
  allows the user to configure dynamically the driver callbacks.
  Use Functions HAL_JPEG_RegisterCallback() or HAL_JPEG_RegisterXXXCallback()
  to register an interrupt callback.

  Function HAL_JPEG_RegisterCallback() allows to register following callbacks:
    (+) DecodeCpltCallback : callback for end of decoding operation.
    (+) ErrorCallback      : callback for error detection.
    (+) MspInitCallback    : JPEG MspInit.
    (+) MspDeInitCallback  : JPEG MspDeInit.
  This function takes as parameters the HAL peripheral handle, the Callback ID
  and a pointer to the user callback function.

  For specific callbacks InfoReadyCallback, GetDataCallback and DataReadyCallback use dedicated
  register callbacks : respectively HAL_JPEG_RegisterInfoReadyCallback(),
  HAL_JPEG_RegisterGetDataCallback() and HAL_JPEG_RegisterDataReadyCallback().

  Use function HAL_JPEG_UnRegisterCallback() to reset a callback to the default
  weak function.
  HAL_JPEG_UnRegisterCallback() takes as parameters the HAL peripheral handle,
  and the Callback ID.
  This function allows to reset following callbacks:
    (+) DecodeCpltCallback : callback for end of decoding operation.
    (+) ErrorCallback      : callback for error detection.
    (+) MspInitCallback    : JPEG MspInit.
    (+) MspDeInitCallback  : JPEG MspDeInit.

  For callbacks InfoReadyCallback, GetDataCallback and DataReadyCallback use dedicated
  unregister callbacks : respectively HAL_JPEG_UnRegisterInfoReadyCallback(),
  HAL_JPEG_UnRegisterGetDataCallback() and HAL_JPEG_UnRegisterDataReadyCallback().

  By default, after the HAL_JPEG_Init() and when the state is HAL_JPEG_STATE_RESET
  all callbacks are set to the corresponding weak functions :
  examples HAL_JPEG_DecodeCpltCallback() , HAL_JPEG_GetDataCallback().
  Exception done for MspInit and MspDeInit functions that are
  reset to the legacy weak function in the HAL_JPEG_Init()/ HAL_JPEG_DeInit() only when
  these callbacks are null (not registered beforehand).
  if not, MspInit or MspDeInit are not null, the HAL_JPEG_Init() / HAL_JPEG_DeInit()
  keep and use the user MspInit/MspDeInit functions (registered beforehand)

  Callbacks can be registered/unregistered in HAL_JPEG_STATE_READY state only.
  Exception done MspInit/MspDeInit callbacks that can be registered/unregistered
  in HAL_JPEG_STATE_READY or HAL_JPEG_STATE_RESET state,
  thus registered (user) MspInit/DeInit callbacks can be used during the Init/DeInit.
  In that case first register the MspInit/MspDeInit user callbacks
  using HAL_JPEG_RegisterCallback() before calling HAL_JPEG_DeInit()
  or HAL_JPEG_Init() function.

  When The compilation define USE_HAL_JPEG_REGISTER_CALLBACKS is set to 0 or
  not defined, the callback registration feature is not available and all callbacks
  are set to the corresponding weak functions.

  @endverbatim
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "py32h8xx_hal.h"

/** @addtogroup PY32H859_HAL_Driver
  * @{
  */

#ifdef HAL_JPEG_MODULE_ENABLED

#if defined (JPEG)

/** @defgroup JPEG JPEG
  * @brief JPEG HAL module driver.
  * @{
  */

/* Private define ------------------------------------------------------------*/
/** @addtogroup JPEG_Private_Constants
  * @{
  */
#define JPEG_CONTEXT_ENCODE         ((uint32_t)0x00000001) /* JPEG context: reserved encode operation bit */
#define JPEG_CONTEXT_DECODE         ((uint32_t)0x00000002) /* JPEG context: operation is decoding */
#define JPEG_CONTEXT_OPERATION_MASK ((uint32_t)0x00000003) /* JPEG context : operation Mask */

#define JPEG_CONTEXT_POLLING        ((uint32_t)0x00000004)  /* JPEG context : Transfer use Polling */
#define JPEG_CONTEXT_IT             ((uint32_t)0x00000008)  /* JPEG context : Transfer use Interrupt */
#define JPEG_CONTEXT_METHOD_MASK    ((uint32_t)0x0000000C)  /* JPEG context : Transfer Mask */

#define JPEG_CONTEXT_OUTFMT_ARGB    ((uint32_t)0x00010000)  /* JPEG context : output format ARGB */
#define JPEG_CONTEXT_OUTFMT_ABGR    ((uint32_t)0x00020000)  /* JPEG context : output format ABGR */
#define JPEG_CONTEXT_OUTFMT_MASK    ((uint32_t)0x00030000)

#define JPEG_PROCESS_ONGOING        ((uint32_t)0x00000000)  /* Process is ongoing */
#define JPEG_PROCESS_DONE           ((uint32_t)0x00000001)  /* Process is done (ends) */
/**
  * @}
  */

/* Private macro -------------------------------------------------------------*/
/** @addtogroup JPEG_Private_Macros
  * @{
  */


/**
  * @}
  */


static void JPEG_Init_Process(JPEG_HandleTypeDef *hjpeg);
static uint32_t JPEG_Process(JPEG_HandleTypeDef *hjpeg);
static HAL_StatusTypeDef JPEG_CheckDecodeParameters(JPEG_HandleTypeDef *hjpeg, uint8_t *pDataIn,
                                                    uint32_t InDataLength, uint8_t *pDataOutMCU);
static void JPEG_UnlockIfLocked(JPEG_HandleTypeDef *hjpeg);
static HAL_StatusTypeDef JPEG_StartDecode(JPEG_HandleTypeDef *hjpeg, uint8_t *pDataIn,
                                          uint32_t InDataLength, uint8_t *pDataOutMCU,
                                          uint32_t Method);
static void JPEG_DecodeCpltCallbackDispatch(JPEG_HandleTypeDef *hjpeg);
static void JPEG_ErrorCallbackDispatch(JPEG_HandleTypeDef *hjpeg);

static HAL_StatusTypeDef JPEG_CheckDecodeParameters(JPEG_HandleTypeDef *hjpeg, uint8_t *pDataIn,
                                                    uint32_t InDataLength, uint8_t *pDataOutMCU)
{
  if ((hjpeg == NULL) || (hjpeg->Instance == NULL) || (pDataIn == NULL) ||
      (pDataOutMCU == NULL) || (InDataLength < 4U))
  {
    return HAL_ERROR;
  }

  return HAL_OK;
}

static void JPEG_UnlockIfLocked(JPEG_HandleTypeDef *hjpeg)
{
  if ((hjpeg != NULL) && (hjpeg->Lock == HAL_LOCKED))
  {
    __HAL_UNLOCK(hjpeg);
  }
}

/**
  * @}
  */

/** @defgroup JPEG_Exported_Functions JPEG Exported Functions
  * @{
  */

/** @defgroup JPEG_Exported_Functions_Group1 Initialization and de-initialization functions
  *  @brief    Initialization and de-initialization functions.
  *
@verbatim
  ==============================================================================
              ##### Initialization and de-initialization functions #####
  ==============================================================================
    [..]  This section provides functions allowing to:
      (+) Initialize the JPEG peripheral and creates the associated handle
      (+) DeInitialize the JPEG peripheral

@endverbatim
  * @{
  */

/**
  * @brief  Initializes the JPEG according to the specified
  *         parameters in the JPEG_InitTypeDef and creates the associated handle.
  * @param  hjpeg pointer to a JPEG_HandleTypeDef structure that contains
  *         the configuration information for JPEG module
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_JPEG_Init(JPEG_HandleTypeDef *hjpeg)
{
  /* Check the JPEG handle allocation */
  if ((hjpeg == NULL) || (hjpeg->Instance == NULL))
  {
    return HAL_ERROR;
  }

#if (USE_HAL_JPEG_REGISTER_CALLBACKS == 1)
  if (hjpeg->State == HAL_JPEG_STATE_RESET)
  {
    /* Allocate lock resource and initialize it */
    hjpeg->Lock = HAL_UNLOCKED;

    hjpeg->DecodeCpltCallback = HAL_JPEG_DecodeCpltCallback; /* Legacy weak DecodeCpltCallback */
    hjpeg->ErrorCallback      = HAL_JPEG_ErrorCallback;      /* Legacy weak ErrorCallback      */

    if (hjpeg->MspInitCallback == NULL)
    {
      hjpeg->MspInitCallback = HAL_JPEG_MspInit; /* Legacy weak MspInit  */
    }

    /* Init the low level hardware */
    hjpeg->MspInitCallback(hjpeg);
  }
#else
  if (hjpeg->State == HAL_JPEG_STATE_RESET)
  {
    /* Allocate lock resource and initialize it */
    hjpeg->Lock = HAL_UNLOCKED;

    /* Init the low level hardware : GPIO, CLOCK */
    HAL_JPEG_MspInit(hjpeg);
  }
#endif /* USE_HAL_JPEG_REGISTER_CALLBACKS */

  /* Change the JPEG state */
  hjpeg->State = HAL_JPEG_STATE_BUSY;

  /* Stop the JPEG decoding process*/
  __HAL_JPEG_DISABLE(hjpeg);

  /* Start the JPEG Core*/
  __HAL_JPEG_ENABLE(hjpeg);

  /* Disable All Interrupts */
  __HAL_JPEG_DISABLE_EOC_IT(hjpeg);

  /* Clear pending status / interrupt indication. */
  __HAL_JPEG_CLEAR_IT_FLAGS(hjpeg);

  /* Change the JPEG state */
  hjpeg->State = HAL_JPEG_STATE_READY;

  /* Reset the JPEG ErrorCode */
  hjpeg->ErrorCode = HAL_JPEG_ERROR_NONE;

  /* Clear the context fields */
  hjpeg->Context = 0;

  /* Return function status */
  return HAL_OK;
}

/**
  * @brief  DeInitializes the JPEG peripheral.
  * @param  hjpeg pointer to a JPEG_HandleTypeDef structure that contains
  *         the configuration information for JPEG module
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_JPEG_DeInit(JPEG_HandleTypeDef *hjpeg)
{
  /* Check the JPEG handle allocation */
  if ((hjpeg == NULL) || (hjpeg->Instance == NULL))
  {
    return HAL_ERROR;
  }

#if (USE_HAL_JPEG_REGISTER_CALLBACKS == 1)
  if (hjpeg->MspDeInitCallback == NULL)
  {
    hjpeg->MspDeInitCallback = HAL_JPEG_MspDeInit; /* Legacy weak MspDeInit */
  }

  /* DeInit the low level hardware */
  hjpeg->MspDeInitCallback(hjpeg);

#else
  /* DeInit the low level hardware: CLOCK, NVIC.*/
  HAL_JPEG_MspDeInit(hjpeg);
#endif /* USE_HAL_JPEG_REGISTER_CALLBACKS */

  /* Change the JPEG state */
  hjpeg->State = HAL_JPEG_STATE_BUSY;

  /* Reset the JPEG ErrorCode */
  hjpeg->ErrorCode = HAL_JPEG_ERROR_NONE;

  /* Stop the JPEG decoding process*/
  __HAL_JPEG_DISABLE(hjpeg);

  /* Change the JPEG state */
  hjpeg->State = HAL_JPEG_STATE_RESET;

  /* Clear the context fields */
  hjpeg->Context = 0;

  /* Release Lock */
  __HAL_UNLOCK(hjpeg);

  /* Return function status */
  return HAL_OK;
}

/**
  * @brief  Initializes the JPEG MSP.
  * @param  hjpeg pointer to a JPEG_HandleTypeDef structure that contains
  *         the configuration information for JPEG module
  * @retval None
  */
__weak void HAL_JPEG_MspInit(JPEG_HandleTypeDef *hjpeg)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hjpeg);

  /* NOTE : This function Should not be modified, when the callback is needed,
            the HAL_JPEG_MspInit could be implemented in the user file
   */
}

/**
  * @brief  DeInitializes JPEG MSP.
  * @param  hjpeg pointer to a JPEG_HandleTypeDef structure that contains
  *         the configuration information for JPEG module
  * @retval None
  */
__weak void HAL_JPEG_MspDeInit(JPEG_HandleTypeDef *hjpeg)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hjpeg);

  /* NOTE : This function Should not be modified, when the callback is needed,
            the HAL_JPEG_MspDeInit could be implemented in the user file
   */
}

#if (USE_HAL_JPEG_REGISTER_CALLBACKS == 1)
/**
  * @brief  Register a User JPEG Callback
  *         To be used instead of the weak predefined callback
  * @param  hjpeg JPEG handle
  * @param  CallbackID ID of the callback to be registered
  *         This parameter can be one of the following values:
  *          @arg @ref HAL_JPEG_DECODE_CPLT_CB_ID Decode Complete callback ID
  *          @arg @ref HAL_JPEG_ERROR_CB_ID Error callback ID
  *          @arg @ref HAL_JPEG_MSPINIT_CB_ID MspInit callback ID
  *          @arg @ref HAL_JPEG_MSPDEINIT_CB_ID MspDeInit callback ID
  * @param  pCallback pointer to the Callback function
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_JPEG_RegisterCallback(JPEG_HandleTypeDef *hjpeg, HAL_JPEG_CallbackIDTypeDef CallbackID,
                                            pJPEG_CallbackTypeDef pCallback)
{
  HAL_StatusTypeDef status = HAL_OK;

  if (hjpeg == NULL)
  {
    return HAL_ERROR;
  }

  if (pCallback == NULL)
  {
    /* Update the error code */
    hjpeg->ErrorCode |= HAL_JPEG_ERROR_INVALID_CALLBACK;
    return HAL_ERROR;
  }
  /* Process locked */
  __HAL_LOCK(hjpeg);

  if (HAL_JPEG_STATE_READY == hjpeg->State)
  {
    switch (CallbackID)
    {
      case HAL_JPEG_DECODE_CPLT_CB_ID :
        hjpeg->DecodeCpltCallback = pCallback;
        break;

      case HAL_JPEG_ERROR_CB_ID :
        hjpeg->ErrorCallback = pCallback;
        break;

      case HAL_JPEG_MSPINIT_CB_ID :
        hjpeg->MspInitCallback = pCallback;
        break;

      case HAL_JPEG_MSPDEINIT_CB_ID :
        hjpeg->MspDeInitCallback = pCallback;
        break;

      default :
        /* Update the error code */
        hjpeg->ErrorCode |= HAL_JPEG_ERROR_INVALID_CALLBACK;
        /* Return error status */
        status =  HAL_ERROR;
        break;
    }
  }
  else if (HAL_JPEG_STATE_RESET == hjpeg->State)
  {
    switch (CallbackID)
    {
      case HAL_JPEG_MSPINIT_CB_ID :
        hjpeg->MspInitCallback = pCallback;
        break;

      case HAL_JPEG_MSPDEINIT_CB_ID :
        hjpeg->MspDeInitCallback = pCallback;
        break;

      default :
        /* Update the error code */
        hjpeg->ErrorCode |= HAL_JPEG_ERROR_INVALID_CALLBACK;
        /* Return error status */
        status =  HAL_ERROR;
        break;
    }
  }
  else
  {
    /* Update the error code */
    hjpeg->ErrorCode |= HAL_JPEG_ERROR_INVALID_CALLBACK;
    /* Return error status */
    status =  HAL_ERROR;
  }

  /* Release Lock */
  __HAL_UNLOCK(hjpeg);
  return status;
}

/**
  * @brief  Unregister a JPEG Callback
  *         JPEG callback is redirected to the weak predefined callback
  * @param  hjpeg JPEG handle
  * @param  CallbackID ID of the callback to be unregistered
  *         This parameter can be one of the following values:
  *         This parameter can be one of the following values:
  *          @arg @ref HAL_JPEG_DECODE_CPLT_CB_ID Decode Complete callback ID
  *          @arg @ref HAL_JPEG_ERROR_CB_ID Error callback ID
  *          @arg @ref HAL_JPEG_MSPINIT_CB_ID MspInit callback ID
  *          @arg @ref HAL_JPEG_MSPDEINIT_CB_ID MspDeInit callback ID
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_JPEG_UnRegisterCallback(JPEG_HandleTypeDef *hjpeg, HAL_JPEG_CallbackIDTypeDef CallbackID)
{
  HAL_StatusTypeDef status = HAL_OK;

  if (hjpeg == NULL)
  {
    return HAL_ERROR;
  }

  /* Process locked */
  __HAL_LOCK(hjpeg);

  if (HAL_JPEG_STATE_READY == hjpeg->State)
  {
    switch (CallbackID)
    {
      case HAL_JPEG_DECODE_CPLT_CB_ID :
        hjpeg->DecodeCpltCallback = HAL_JPEG_DecodeCpltCallback; /* Legacy weak DecodeCpltCallback  */
        break;

      case HAL_JPEG_ERROR_CB_ID :
        hjpeg->ErrorCallback = HAL_JPEG_ErrorCallback;           /* Legacy weak ErrorCallback  */
        break;

      case HAL_JPEG_MSPINIT_CB_ID :
        hjpeg->MspInitCallback = HAL_JPEG_MspInit;              /* Legacy weak MspInit  */
        break;

      case HAL_JPEG_MSPDEINIT_CB_ID :
        hjpeg->MspDeInitCallback = HAL_JPEG_MspDeInit;          /* Legacy weak MspDeInit  */
        break;

      default :
        /* Update the error code */
        hjpeg->ErrorCode |= HAL_JPEG_ERROR_INVALID_CALLBACK;
        /* Return error status */
        status =  HAL_ERROR;
        break;
    }
  }
  else if (HAL_JPEG_STATE_RESET == hjpeg->State)
  {
    switch (CallbackID)
    {
      case HAL_JPEG_MSPINIT_CB_ID :
        hjpeg->MspInitCallback = HAL_JPEG_MspInit;           /* Legacy weak MspInit  */
        break;

      case HAL_JPEG_MSPDEINIT_CB_ID :
        hjpeg->MspDeInitCallback = HAL_JPEG_MspDeInit;       /* Legacy weak MspInit  */
        break;

      default :
        /* Update the error code */
        hjpeg->ErrorCode |= HAL_JPEG_ERROR_INVALID_CALLBACK;
        /* Return error status */
        status =  HAL_ERROR;
        break;
    }
  }
  else
  {
    /* Update the error code */
    hjpeg->ErrorCode |= HAL_JPEG_ERROR_INVALID_CALLBACK;
    /* Return error status */
    status =  HAL_ERROR;
  }

  /* Release Lock */
  __HAL_UNLOCK(hjpeg);
  return status;
}

#endif /* USE_HAL_JPEG_REGISTER_CALLBACKS */

/**
  * @}
  */

/** @defgroup JPEG_Exported_Functions_Group2 Configuration functions
  *  @brief    JPEG Configuration functions.
  *
@verbatim
  ==============================================================================
              ##### Configuration functions #####
  ==============================================================================
    [..]  This section provides functions allowing to:
      (+) HAL_JPEG_ConfigureGlobalAlpha() : Configure alpha value for decoded image


@endverbatim
  * @{
  */


/**
  * @brief  Configure alpha value for decoded image
  * @param  hjpeg pointer to a JPEG_HandleTypeDef structure that contains
  *               the configuration information for the JPEG.
  * @param  alpha the alpha value, with global property
  * @param  is_abgr configure the output pixel format
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_JPEG_ConfigureGlobalAlpha(JPEG_HandleTypeDef *hjpeg, uint8_t alpha, uint8_t is_abgr)
{
  if ((hjpeg == NULL) || (hjpeg->Instance == NULL))
  {
    return HAL_ERROR;
  }

  /* Process locked */
  __HAL_LOCK(hjpeg);

  if (hjpeg->State == HAL_JPEG_STATE_READY)
  {
    /* Change the JPEG state */
    hjpeg->State = HAL_JPEG_STATE_BUSY;

    /* Program global alpha and cache output format in context for next decode start. */
    hjpeg->Alpha = alpha;
    hjpeg->Instance->ALPHAR = alpha;

    /* Keep output format in context; it is applied when a decode session starts. */
    hjpeg->Context &= ~JPEG_CONTEXT_OUTFMT_MASK;
    if ((is_abgr & 0x01U) != 0U)
    {
      hjpeg->Context |= JPEG_CONTEXT_OUTFMT_ABGR;
    }
    else
    {
      hjpeg->Context |= JPEG_CONTEXT_OUTFMT_ARGB;
    }

    /* Change the JPEG state */
    hjpeg->State = HAL_JPEG_STATE_READY;

    /* Process unlocked */
    __HAL_UNLOCK(hjpeg);

    return HAL_OK;
  }
  else
  {
    /* Process unlocked */
    __HAL_UNLOCK(hjpeg);

    return HAL_BUSY;
  }
}

static HAL_StatusTypeDef JPEG_StartDecode(JPEG_HandleTypeDef *hjpeg, uint8_t *pDataIn,
                                          uint32_t InDataLength, uint8_t *pDataOutMCU,
                                          uint32_t Method)
{
  if (JPEG_CheckDecodeParameters(hjpeg, pDataIn, InDataLength, pDataOutMCU) != HAL_OK)
  {
    return HAL_ERROR;
  }

  if ((Method != JPEG_CONTEXT_POLLING) && (Method != JPEG_CONTEXT_IT))
  {
    return HAL_ERROR;
  }

  if (hjpeg->State != HAL_JPEG_STATE_READY)
  {
    return HAL_BUSY;
  }

  /* Change JPEG state */
  hjpeg->State = HAL_JPEG_STATE_BUSY_DECODING;

  /* Start from a clean error status for each decode operation. */
  hjpeg->ErrorCode = HAL_JPEG_ERROR_NONE;

  /* Set the transfer context (decode + polling/IT). */
  hjpeg->Context &= ~(JPEG_CONTEXT_OPERATION_MASK | JPEG_CONTEXT_METHOD_MASK);
  hjpeg->Context |= (JPEG_CONTEXT_DECODE | Method);

  /* Store In/out buffers pointers and size */
  hjpeg->pJpegInBuffPtr = pDataIn;
  hjpeg->InDataLength = InDataLength;
  hjpeg->pJpegOutBuffPtr = pDataOutMCU;

  /* Init decoding process */
  JPEG_Init_Process(hjpeg);

  return HAL_OK;
}

static void JPEG_DecodeCpltCallbackDispatch(JPEG_HandleTypeDef *hjpeg)
{
#if (USE_HAL_JPEG_REGISTER_CALLBACKS == 1)
  if (hjpeg->DecodeCpltCallback != NULL)
  {
    hjpeg->DecodeCpltCallback(hjpeg);
  }
#else
  HAL_JPEG_DecodeCpltCallback(hjpeg);
#endif /* USE_HAL_JPEG_REGISTER_CALLBACKS */
}

static void JPEG_ErrorCallbackDispatch(JPEG_HandleTypeDef *hjpeg)
{
#if (USE_HAL_JPEG_REGISTER_CALLBACKS == 1)
  if (hjpeg->ErrorCallback != NULL)
  {
    hjpeg->ErrorCallback(hjpeg);
  }
#else
  HAL_JPEG_ErrorCallback(hjpeg);
#endif /* USE_HAL_JPEG_REGISTER_CALLBACKS */
}

/**
  * @}
  */

/** @defgroup JPEG_Exported_Functions_Group3 encoding/decoding processing functions
  *  @brief   processing functions.
  *
@verbatim
  ==============================================================================
                      ##### JPEG processing functions #####
  ==============================================================================
    [..]  This section provides functions allowing to:
      (+) HAL_JPEG_Decode()  : JPEG decoding with polling process
      (+) HAL_JPEG_Decode_IT()  : JPEG decoding with interrupt process
      (+) HAL_JPEG_ConfigInputBuffer()  : Config Encoding/Decoding Input Buffer
      (+) HAL_JPEG_ConfigOutputBuffer() : Config Encoding/Decoding Output Buffer

@endverbatim
  * @{
  */


/**
  * @brief  Starts JPEG decoding with polling processing
  * @param  hjpeg pointer to a JPEG_HandleTypeDef structure that contains
  *         the configuration information for JPEG module
  * @param  pDataIn Pointer to the input data buffer
  * @param  InDataLength size in bytes Input buffer
  * @param  pDataOutMCU Pointer to the Output data buffer
  * @param  OutDataLength size in bytes of the Output buffer
  * @param  Timeout Specify Timeout value
  * @retval HAL status
  */
HAL_StatusTypeDef  HAL_JPEG_Decode(JPEG_HandleTypeDef *hjpeg, uint8_t *pDataIn, uint32_t InDataLength,
                                   uint8_t *pDataOutMCU, uint32_t OutDataLength, uint32_t Timeout)
{
  uint32_t tickstart;
  HAL_StatusTypeDef start_status;

  /* Check the parameters */
  assert_param((InDataLength >= 4UL));

  (void)OutDataLength;

  if (JPEG_CheckDecodeParameters(hjpeg, pDataIn, InDataLength, pDataOutMCU) != HAL_OK)
  {
    return HAL_ERROR;
  }

  /* Process Locked */
  __HAL_LOCK(hjpeg);

  start_status = JPEG_StartDecode(hjpeg, pDataIn, InDataLength, pDataOutMCU, JPEG_CONTEXT_POLLING);
  if (start_status == HAL_OK)
  {
    /* Get tick */
    tickstart = HAL_GetTick();

    /* JPEG data processing: input/output FIFO transfer */
    while ((JPEG_Process(hjpeg) == JPEG_PROCESS_ONGOING))
    {
      if (Timeout != HAL_MAX_DELAY)
      {
        if (((HAL_GetTick() - tickstart) > Timeout) || (Timeout == 0UL))
        {
          /* Update error code */
          hjpeg->ErrorCode |= HAL_JPEG_ERROR_TIMEOUT;

          /* Reuse common error handling path. */
          (void)JPEG_Process(hjpeg);

          JPEG_UnlockIfLocked(hjpeg);

          return HAL_TIMEOUT;
        }
      }
    }

    JPEG_UnlockIfLocked(hjpeg);

    if (hjpeg->State == HAL_JPEG_STATE_ERROR)
    {
      return HAL_ERROR;
    }

  }
  else
  {
    JPEG_UnlockIfLocked(hjpeg);

    return start_status;
  }
  /* Return function status */
  return HAL_OK;
}

/**
  * @brief  Starts JPEG decoding with interrupt processing
  * @param  hjpeg pointer to a JPEG_HandleTypeDef structure that contains
  *         the configuration information for JPEG module
  * @param  pDataIn Pointer to the input data buffer
  * @param  InDataLength size in bytes Input buffer
  * @param  pDataOutMCU Pointer to the Output data buffer
  * @param  OutDataLength size in bytes of the Output buffer
  * @retval HAL status
  */
HAL_StatusTypeDef  HAL_JPEG_Decode_IT(JPEG_HandleTypeDef *hjpeg, uint8_t *pDataIn, uint32_t InDataLength,
                                      uint8_t *pDataOutMCU, uint32_t OutDataLength)
{
  HAL_StatusTypeDef start_status;

  /* Check the parameters */
  assert_param((InDataLength >= 4UL));
  (void)OutDataLength;

  if (JPEG_CheckDecodeParameters(hjpeg, pDataIn, InDataLength, pDataOutMCU) != HAL_OK)
  {
    return HAL_ERROR;
  }

  /* Process Locked */
  __HAL_LOCK(hjpeg);

  start_status = JPEG_StartDecode(hjpeg, pDataIn, InDataLength, pDataOutMCU, JPEG_CONTEXT_IT);
  if (start_status == HAL_OK)
  {
    /* The handle remains locked until transfer completion in IRQ context. */
  }
  else
  {
    JPEG_UnlockIfLocked(hjpeg);

    return start_status;
  }
  /* Return function status */
  return HAL_OK;
}

/**
  * @brief  Config Encoding/Decoding Input Buffer.
  * @param  hjpeg pointer to a JPEG_HandleTypeDef structure that contains
  *         the configuration information for JPEG module.
  * @param  pNewInputBuffer Pointer to the new input data buffer
  * @param  InDataLength Size in bytes of the new Input data buffer
  * @retval HAL status
  */
void HAL_JPEG_ConfigInputBuffer(JPEG_HandleTypeDef *hjpeg, uint8_t *pNewInputBuffer, uint32_t InDataLength)
{
  if ((hjpeg != NULL) && (hjpeg->Instance != NULL) && (pNewInputBuffer != NULL) && (InDataLength > 0U))
  {
    hjpeg->pJpegInBuffPtr = pNewInputBuffer;
    hjpeg->InDataLength = InDataLength;
  }
}

/**
  * @brief  Config Encoding/Decoding Output Buffer.
  * @param  hjpeg pointer to a JPEG_HandleTypeDef structure that contains
  *         the configuration information for JPEG module.
  * @param  pNewOutputBuffer Pointer to the new output data buffer
  * @param  OutDataLength Size in bytes of the new Output data buffer
  * @retval HAL status
  */
void HAL_JPEG_ConfigOutputBuffer(JPEG_HandleTypeDef *hjpeg, uint8_t *pNewOutputBuffer, uint32_t OutDataLength)
{
  if ((hjpeg != NULL) && (hjpeg->Instance != NULL) && (pNewOutputBuffer != NULL))
  {
    hjpeg->pJpegOutBuffPtr = pNewOutputBuffer;
  }
  (void)OutDataLength;
}

/**
  * @}
  */

/** @defgroup JPEG_Exported_Functions_Group4 JPEG Decode/Encode callback functions
  *  @brief   JPEG process callback functions.
  *
@verbatim
  ==============================================================================
              #####  JPEG Decode and Encode callback functions  #####
  ==============================================================================
    [..]  This section provides callback functions:
      (+) HAL_JPEG_DecodeCpltCallback() : Decoding complete callback.
      (+) HAL_JPEG_ErrorCallback()      : JPEG error callback.

@endverbatim
  * @{
  */

/**
  * @brief  Decoding complete callback.
  * @param  hjpeg pointer to a JPEG_HandleTypeDef structure that contains
  *         the configuration information for JPEG module
  * @retval None
  */
__weak void HAL_JPEG_DecodeCpltCallback(JPEG_HandleTypeDef *hjpeg)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hjpeg);

  /* NOTE : This function Should not be modified, when the callback is needed,
          the HAL_JPEG_DecodeCpltCallback could be implemented in the user file
   */
}

/**
  * @brief  JPEG error callback.
  * @param  hjpeg pointer to a JPEG_HandleTypeDef structure that contains
  *         the configuration information for JPEG module
  * @retval None
  */
__weak void HAL_JPEG_ErrorCallback(JPEG_HandleTypeDef *hjpeg)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hjpeg);

  /* NOTE : This function Should not be modified, when the callback is needed,
            the HAL_JPEG_ErrorCallback could be implemented in the user file
   */
}

/**
  * @}
  */


/** @defgroup JPEG_Exported_Functions_Group5 JPEG IRQ handler management
  *  @brief   JPEG IRQ handler.
  *
@verbatim
  ==============================================================================
                ##### JPEG IRQ handler management #####
  ==============================================================================
    [..]  This section provides JPEG IRQ handler function.
      (+) HAL_JPEG_IRQHandler()  : handles JPEG interrupt request

@endverbatim
  * @{
  */

/**
  * @brief  This function handles JPEG interrupt request.
  * @param  hjpeg pointer to a JPEG_HandleTypeDef structure that contains
  *         the configuration information for JPEG module
  * @retval None
  */
void HAL_JPEG_IRQHandler(JPEG_HandleTypeDef *hjpeg)
{
  if ((hjpeg == NULL) || (hjpeg->Instance == NULL))
  {
    return;
  }

  switch (hjpeg->State)
  {
    case HAL_JPEG_STATE_BUSY_DECODING:
      (void) JPEG_Process(hjpeg);
      break;

    default:
      break;
  }
}

/**
  * @}
  */

/** @defgroup JPEG_Exported_Functions_Group6 Peripheral State functions
  *  @brief   Peripheral State functions.
  *
@verbatim
  ==============================================================================
                    ##### Peripheral State and Error functions #####
  ==============================================================================
    [..]  This section provides JPEG State and Errors function.
      (+) HAL_JPEG_GetState()  : permits to get in run-time the JPEG state.
      (+) HAL_JPEG_GetError()  : Returns the JPEG error code if any.

@endverbatim
  * @{
  */

/**
  * @brief  Returns the JPEG state.
  * @param  hjpeg pointer to a JPEG_HandleTypeDef structure that contains
  *         the configuration information for JPEG module
  * @retval JPEG state
  */
HAL_JPEG_STATETypeDef HAL_JPEG_GetState(JPEG_HandleTypeDef *hjpeg)
{
  if (hjpeg == NULL)
  {
    return HAL_JPEG_STATE_RESET;
  }

  return hjpeg->State;
}

/**
  * @brief  Return the JPEG error code
  * @param  hjpeg  pointer to a JPEG_HandleTypeDef structure that contains
  *              the configuration information for the specified JPEG.
  * @retval JPEG Error Code
  */
uint32_t HAL_JPEG_GetError(JPEG_HandleTypeDef *hjpeg)
{
  if (hjpeg == NULL)
  {
    return HAL_JPEG_ERROR_NONE;
  }

  return hjpeg->ErrorCode;
}

/*********************************************************/

/**
  * @brief  Extract the image configuration from the JPEG header during the decoding
  * @param  hjpeg pointer to a JPEG_HandleTypeDef structure that contains
  *         the configuration information for JPEG module
  * @param  pInfo pointer to a JPEG_ConfTypeDef structure that contains
  *         The JPEG decoded header information
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_JPEG_GetInfo(JPEG_HandleTypeDef *hjpeg, JPEG_ConfTypeDef *pInfo)
{
  uint32_t yblockNb;
  uint32_t cBblockNb;
  uint32_t cRblockNb;

  /* Check the JPEG handle allocation */
  if ((hjpeg == NULL) || (pInfo == NULL))
  {
    return HAL_ERROR;
  }

  /*Read the conf parameters */
  if ((hjpeg->Instance->CFGR0 & JPEG_CFGR0_NF) == JPEG_CFGR0_NF_1)
  {
    pInfo->ColorSpace = JPEG_YCBCR_COLORSPACE; // RGB or YUV
  }
  else if ((hjpeg->Instance->CFGR0 & JPEG_CFGR0_NF) == 0UL)
  {
    pInfo->ColorSpace = JPEG_GRAYSCALE_COLORSPACE;
  }
  else if ((hjpeg->Instance->CFGR0 & JPEG_CFGR0_NF) == JPEG_CFGR0_NF)
  {
    pInfo->ColorSpace = JPEG_CMYK_COLORSPACE;
  }
  else
  {
    return HAL_ERROR;
  }

  pInfo->ImageHeight = (hjpeg->Instance->CFGR0 & 0xFFFF0000UL) >> 16;
  pInfo->ImageWidth  = (hjpeg->Instance->CFGR2 & 0xFFFF0000UL) >> 16;

  if ((pInfo->ColorSpace == JPEG_YCBCR_COLORSPACE) || (pInfo->ColorSpace == JPEG_CMYK_COLORSPACE))
  {
    yblockNb  = (hjpeg->Instance->CFGR3 & JPEG_CFGR3_NB) >> 4;
    cBblockNb = (hjpeg->Instance->CFGR4 & JPEG_CFGR4_NB) >> 4;
    cRblockNb = (hjpeg->Instance->CFGR5 & JPEG_CFGR5_NB) >> 4;

    if ((yblockNb == 1UL) && (cBblockNb == 0UL) && (cRblockNb == 0UL))
    {
      pInfo->ChromaSubsampling = JPEG_422_SUBSAMPLING; /*16x8 block*/
    }
    else if ((yblockNb == 0UL) && (cBblockNb == 0UL) && (cRblockNb == 0UL))
    {
      pInfo->ChromaSubsampling = JPEG_444_SUBSAMPLING;
    }
    else if ((yblockNb == 3UL) && (cBblockNb == 0UL) && (cRblockNb == 0UL))
    {
      pInfo->ChromaSubsampling = JPEG_420_SUBSAMPLING;
    }
    else /*Default is 4:4:4*/
    {
      pInfo->ChromaSubsampling = JPEG_444_SUBSAMPLING;
    }
  }
  else
  {
    pInfo->ChromaSubsampling = JPEG_444_SUBSAMPLING;
  }

  // pInfo->ImageQuality = 80/* JPEG_GetQuality(hjpeg) */; // Fake info

  /* Return function status */
  return HAL_OK;
}

/*********************************************************/


/**
  * @brief  Init the JPEG encoding/decoding process in case of Polling or Interrupt and DMA
  * @param  hjpeg pointer to a JPEG_HandleTypeDef structure that contains
  *         the configuration information for JPEG module
  * @retval None
  */
static void JPEG_Init_Process(JPEG_HandleTypeDef *hjpeg)
{
  __HAL_JPEG_DISABLE(hjpeg);

  /* Restart core from a known state before loading new buffers. */
  __HAL_JPEG_ENABLE(hjpeg);

  WRITE_REG(hjpeg->Instance->DIR, (uintptr_t)hjpeg->pJpegInBuffPtr);
  WRITE_REG(hjpeg->Instance->DISIZE, hjpeg->InDataLength);

  WRITE_REG(hjpeg->Instance->DOR, (uintptr_t)hjpeg->pJpegOutBuffPtr);

  WRITE_REG(hjpeg->Instance->CFGR0, (JPEG_CFGR0_NF_1 | JPEG_CFGR0_RE | JPEG_CFGR0_DE |
                                     JPEG_CFGR0_COLSPACE_1 | JPEG_CFGR0_NS_1 | JPEG_CFGR0_HDR |
                                     (0U << JPEG_CFGR0_YSIZE_Pos)));

  if ((hjpeg->Context & JPEG_CONTEXT_OUTFMT_MASK) == JPEG_CONTEXT_OUTFMT_ABGR)
  {
    __HAL_JPEG_SET_PIXFMT(hjpeg, JPEG_OUTFMT_ABGR);
  }
  else
  {
    __HAL_JPEG_SET_PIXFMT(hjpeg, JPEG_OUTFMT_ARGB);
  }

  SET_BIT(hjpeg->Instance->WCR1, JPEG_WCR1_AUTOPARSE);

  /* Disable All Interrupts */
  __HAL_JPEG_DISABLE_EOC_IT(hjpeg);

  /* Clear pending status / interrupt indication. */
  __HAL_JPEG_CLEAR_IT_FLAGS(hjpeg);

  if ((hjpeg->Context & JPEG_CONTEXT_IT) != 0U)
  {
    /* Enable End of Conversion Interrupt */
    __HAL_JPEG_ENABLE_EOC_IT(hjpeg);
  }

  __HAL_JPEG_START_PROCESS(hjpeg);
}

/**
  * @brief  JPEG encoding/decoding process in case of Polling or Interrupt
  * @param  hjpeg pointer to a JPEG_HandleTypeDef structure that contains
  *         the configuration information for JPEG module
  * @retval JPEG_PROCESS_DONE if the process has ends else JPEG_PROCESS_ONGOING
  */
static uint32_t JPEG_Process(JPEG_HandleTypeDef *hjpeg)
{
  uint32_t flags = __HAL_JPEG_GET_FLAG(hjpeg, (JPEG_FLAG_EOCF | JPEG_FLAG_RSMF));

  if ((flags & JPEG_FLAG_RSMF) != 0U)
  {
    __HAL_JPEG_DISABLE_EOC_IT(hjpeg);

    /* Clear pending status / interrupt indication. */
    __HAL_JPEG_CLEAR_IT_FLAGS(hjpeg);

    /* Update error code */
    hjpeg->ErrorCode |= HAL_JPEG_ERROR_RESTART_MARKER;

    /* Change the JPEG state */
    hjpeg->State = HAL_JPEG_STATE_ERROR;

    JPEG_UnlockIfLocked(hjpeg);

    /* Error callback */
    JPEG_ErrorCallbackDispatch(hjpeg);

    return JPEG_PROCESS_DONE;
  }

  /* End of Conversion handling: EOC flag is high. */
  if ((flags & JPEG_FLAG_EOCF) != 0U)
  {
    __HAL_JPEG_DISABLE_EOC_IT(hjpeg);

    /* Clear pending status / interrupt indication. */
    __HAL_JPEG_CLEAR_IT_FLAGS(hjpeg);

    /* Change the JPEG state */
    hjpeg->State = HAL_JPEG_STATE_READY;

    JPEG_UnlockIfLocked(hjpeg);

    /* Call End of Decoding callback */
    JPEG_DecodeCpltCallbackDispatch(hjpeg);

    return JPEG_PROCESS_DONE;
  }

  /* Error flag handling */
  if ((hjpeg->ErrorCode & HAL_JPEG_ERROR_TIMEOUT) == HAL_JPEG_ERROR_TIMEOUT)
  {
    __HAL_JPEG_DISABLE_EOC_IT(hjpeg);

    /* Clear pending status / interrupt indication. */
    __HAL_JPEG_CLEAR_IT_FLAGS(hjpeg);

    /* Change the JPEG state */
    hjpeg->State = HAL_JPEG_STATE_ERROR;

    JPEG_UnlockIfLocked(hjpeg);

    JPEG_ErrorCallbackDispatch(hjpeg);

    return JPEG_PROCESS_DONE;
  }

  return JPEG_PROCESS_ONGOING;
}

/**
  * @}
  */

/**
  * @}
  */
#endif /* JPEG */
#endif /* HAL_JPEG_MODULE_ENABLED */


/**
  * @}
  */

