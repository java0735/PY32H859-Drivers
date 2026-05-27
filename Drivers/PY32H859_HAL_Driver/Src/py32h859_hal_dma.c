/**
  ******************************************************************************
  * @file    py32h859_hal_dma.c
  * @author  MCU Application Team
  * @brief   DMA HAL module driver.
  *         This file provides firmware functions to manage the following
  *         functionalities of the Direct Memory Access (DMA) peripheral:
  *           + Initialization and de-initialization functions
  *           + IO operation functions
  *           + Peripheral State and errors functions
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2023 Puya Semiconductor Co.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by Puya under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2016 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "py32h8xx_hal.h"

/** @addtogroup PY32H859_HAL_Driver
  * @{
  */

/** @defgroup DMA DMA
  * @brief DMA HAL module driver
  * @{
  */

#ifdef HAL_DMA_MODULE_ENABLED

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
/* Exported functions ---------------------------------------------------------*/

/** @defgroup DMA_Exported_Functions DMA Exported Functions
  * @{
  */

/** @defgroup DMA_Exported_Functions_Group1 Initialization and de-initialization functions
  *  @brief   Initialization and de-initialization functions 
  *
@verbatim
 ===============================================================================
             ##### Initialization and de-initialization functions  #####
 ===============================================================================
    [..]
    This section provides functions allowing to initialize the DMA Channel source
    and destination addresses, incrementation and data sizes, transfer direction, 
    transfer type, Channel priority value.
    [..]
    The HAL_DMA_Init() function follows the DMA configuration procedures as described in
    reference manual.  

@endverbatim
  * @{
  */

/**
  * @brief  Initialize the DMA according to the specified
  *         parameters in the DMA_InitTypeDef and initialize the associated handle.
  * @param  hdma: Pointer to a DMA_HandleTypeDef structure that contains
  *               the configuration information for the specified DMA Channel.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DMA_Init(DMA_HandleTypeDef *hdma)
{
  if (hdma->hdmax != NULL)
  {
    return HAL_DMAX_Init(hdma->hdmax);
  }
  else
  {
    return HAL_DMAH_Init(hdma->hdmah);
  }
}

/**
  * @brief  DeInitialize the DMA peripheral.
  * @param  hdma: pointer to a DMA_HandleTypeDef structure that contains
  *               the configuration information for the specified DMA Channel.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DMA_DeInit(DMA_HandleTypeDef *hdma)
{
  if (hdma->hdmax != NULL)
  {
    return HAL_DMAX_DeInit(hdma->hdmax);
  }
  else
  {
    return HAL_DMAH_DeInit(hdma->hdmah);
  }
}


/**
  * @}
  */

/** @defgroup DMA_Exported_Functions_Group2 Input and Output operation functions
  *  @brief   Input and Output operation functions
  *
@verbatim
 ===============================================================================
                      #####  IO operation functions  #####
 ===============================================================================
    [..]  This section provides functions allowing to:
      (+) Configure the source, destination address and data length and Start DMA transfer
      (+) Configure the source, destination address and data length and
          Start DMA transfer with interrupt
      (+) Abort DMA transfer
      (+) Poll for transfer complete
      (+) Handle DMA interrupt request

@endverbatim
  * @{
  */
/**
  * @brief  Start the DMA Transfer.
  * @param  hdma: pointer to a DMA_HandleTypeDef structure that contains
  *               the configuration information for the specified DMA Channel.
  * @param  SrcAddress: The source memory Buffer address
  * @param  DstAddress: The destination memory Buffer address
  * @param  DataLength: The length of data to be transferred from source to destination
  * @note   In circular mode, the maximum circular transfer length does not exceed 4095.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DMA_Start(DMA_HandleTypeDef *hdma, uint32_t SrcAddress, uint32_t DstAddress, uint32_t DataLength)
{
  if (hdma->hdmax != NULL)
  {
    return HAL_DMAX_Start(hdma->hdmax, SrcAddress, DstAddress, DataLength);
  }
  else
  {
    return HAL_DMAH_Start(hdma->hdmah, SrcAddress, DstAddress, DataLength);
  }
}
/**
  * @brief  Start the DMA Transfer with interrupt enabled.
  * @param  hdma: pointer to a DMA_HandleTypeDef structure that contains
  *               the configuration information for the specified DMA Channel.
  * @param  SrcAddress: The source memory Buffer address
  * @param  DstAddress: The destination memory Buffer address
  * @param  DataLength: The length of data to be transferred from source to destination
  * @note   In circular mode, the maximum circular transfer length does not exceed 4095.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DMA_Start_IT(DMA_HandleTypeDef *hdma, uint32_t SrcAddress, uint32_t DstAddress, uint32_t DataLength)
{
  if (hdma->hdmax != NULL)
  {
    return HAL_DMAX_Start_IT(hdma->hdmax, SrcAddress, DstAddress, DataLength);
  }
  else
  {
    return HAL_DMAH_Start_IT(hdma->hdmah, SrcAddress, DstAddress, DataLength);
  }
}

/**
  * @brief  Abort the DMA Transfer.
  * @param  hdma: pointer to a DMA_HandleTypeDef structure that contains
  *               the configuration information for the specified DMA Channel.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DMA_Abort(DMA_HandleTypeDef *hdma)
{
  if (hdma->hdmax != NULL)
  {
    return HAL_DMAX_Abort(hdma->hdmax);
  }
  else
  {
    return HAL_DMAH_Abort(hdma->hdmah);
  }
}

/**
  * @brief  Aborts the DMA Transfer in Interrupt mode.
  * @param  hdma  : pointer to a DMA_HandleTypeDef structure that contains
  *                 the configuration information for the specified DMA Channel.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DMA_Abort_IT(DMA_HandleTypeDef *hdma)
{
  if (hdma->hdmax != NULL)
  {
    return HAL_DMAX_Abort_IT(hdma->hdmax);
  }
  else
  {
    return HAL_DMAH_Abort_IT(hdma->hdmah);
  }
}

/**
  * @brief  Polling for transfer complete.
  * @param  hdma:    pointer to a DMA_HandleTypeDef structure that contains
  *                  the configuration information for the specified DMA Channel.
  * @param  CompleteLevel: Specifies the DMA level complete.
  * @param  Timeout:       Timeout duration.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DMA_PollForTransfer(DMA_HandleTypeDef *hdma, uint32_t CompleteLevel, uint32_t Timeout)
{
  if (hdma->hdmax != NULL)
  {
    return HAL_DMAX_PollForTransfer(hdma->hdmax, CompleteLevel, Timeout);
  }
  else
  {
    return HAL_DMAH_PollForTransfer(hdma->hdmah, CompleteLevel, Timeout);
  }
}

/**
  * @brief  Handles DMA interrupt request.
  * @param  hdma: pointer to a DMA_HandleTypeDef structure that contains
  *               the configuration information for the specified DMA Channel.  
  * @retval None
  */
void HAL_DMA_IRQHandler(DMA_HandleTypeDef *hdma)
{
  if (hdma->hdmax != NULL)
  {
    return HAL_DMAX_IRQHandler(hdma->hdmax);
  }
  else
  {
    return HAL_DMAH_IRQHandler(hdma->hdmah);
  }
}

/**
  * @brief Register callbacks
  * @param hdma: pointer to a DMA_HandleTypeDef structure that contains
  *              the configuration information for the specified DMA Channel.
  * @param CallbackID: User Callback identifer
  *                    a HAL_DMA_CallbackIDTypeDef ENUM as parameter.
  * @param pCallback: pointer to private callbacsk function which has pointer to 
  *                   a DMA_HandleTypeDef structure as parameter.
  * @retval HAL status
  */                          
HAL_StatusTypeDef HAL_DMA_RegisterCallback(DMA_HandleTypeDef *hdma, \
                   HAL_DMAX_CallbackIDTypeDef CallbackIDX, void (* pCallbackx)( DMAX_HandleTypeDef * _hdma), \
                   HAL_DMAH_CallbackIDTypeDef CallbackIDH, void (* pCallbackh)( DMAH_HandleTypeDef * _hdma))
{
  if (hdma->hdmax != NULL)
  {
    return HAL_DMAX_RegisterCallback(hdma->hdmax, CallbackIDX, pCallbackx);
  }
  else
  {
    return HAL_DMAH_RegisterCallback(hdma->hdmah, CallbackIDH, pCallbackh);
  }
}

/**
  * @brief UnRegister callbacks
  * @param hdma: pointer to a DMA_HandleTypeDef structure that contains
  *              the configuration information for the specified DMA Channel.
  * @param CallbackID: User Callback identifer
  *                    a HAL_DMA_CallbackIDTypeDef ENUM as parameter.
  * @retval HAL status
  */              
HAL_StatusTypeDef HAL_DMA_UnRegisterCallback(DMA_HandleTypeDef *hdma, HAL_DMAX_CallbackIDTypeDef CallbackIDX, HAL_DMAH_CallbackIDTypeDef CallbackIDH)
{
  if (hdma->hdmax != NULL)
  {
    return HAL_DMAX_UnRegisterCallback(hdma->hdmax, CallbackIDX);
  }
  else
  {
    return HAL_DMAH_UnRegisterCallback(hdma->hdmah, CallbackIDH);
  }
}

/**
  * @brief  Set DMA Channel Request.
  * @param  hdma: pointer to a DMA_HandleTypeDef structure that contains
  *               the configuration information for the specified DMA Channel.
  * @param  ReqType: DMA request type
            This parameter can be a value of @arg DMAH_Req_Tpye or @arg DMAX_Req_Tpye.
  * @param  ReqNum: DMA request number
            This parameter can be a value of @arg DMAH_Req_Num or @arg DMAX_Req_Num.
  * @param  ReqFunc: DMA request function
            This parameter can be a value of @arg DMAH_Req_Func or @arg DMAX_Req_Func.
  * @note   This function needs to be called to configure DMA requests 
  *         only when the peripheral (non memory) is configured as hardware handshake.
  * @retval None
  */
void HAL_DMA_ChannelReq(DMA_HandleTypeDef *hdma, uint32_t ReqType, uint32_t ReqNum, uint32_t ReqFunc)
{
  if (hdma->hdmax != NULL)
  {
    return HAL_DMAX_ChannelReq(hdma->hdmax, ReqType, ReqNum, ReqFunc);
  }
  else
  {
    return HAL_DMAH_ChannelReq(hdma->hdmah, ReqType, ReqNum, ReqFunc);
  }
}

/**
  * @}
  */

/** @defgroup DMA_Exported_Functions_Group3 Peripheral State and Errors functions
  *  @brief    Peripheral State and Errors functions
  *
@verbatim
 ===============================================================================
            ##### Peripheral State and Errors functions #####
 ===============================================================================  
    [..]
    This subsection provides functions allowing to
      (+) Check the DMA state
      (+) Get error code

@endverbatim
  * @{
  */

/**
  * @brief  Return the DMA hande state.
  * @param  hdma: pointer to a DMA_HandleTypeDef structure that contains
  *               the configuration information for the specified DMA Channel.
  * @retval HAL state
  */
HAL_DMA_StateTypeDef HAL_DMA_GetState(DMA_HandleTypeDef *hdma)
{
  if (hdma->hdmax != NULL)
  {
    return (HAL_DMA_StateTypeDef)HAL_DMAX_GetState(hdma->hdmax);
  }
  else
  {
    return (HAL_DMA_StateTypeDef)HAL_DMAH_GetState(hdma->hdmah);
  }
}

/**
  * @brief  Return the DMA error code.
  * @param  hdma : pointer to a DMA_HandleTypeDef structure that contains
  *              the configuration information for the specified DMA Channel.
  * @retval DMA Error Code
  */
uint32_t HAL_DMA_GetError(DMA_HandleTypeDef *hdma)
{
  if (hdma->hdmax != NULL)
  {
    return (HAL_DMA_StateTypeDef)HAL_DMAX_GetError(hdma->hdmax);
  }
  else
  {
    return (HAL_DMA_StateTypeDef)HAL_DMAH_GetError(hdma->hdmah);
  }
}

/**
  * @}
  */

/**
  * @}
  */



#endif /* HAL_DMA_MODULE_ENABLED */
/**
  * @}
  */

/**
  * @}
  */

/************************ (C) COPYRIGHT Puya *****END OF FILE******************/
