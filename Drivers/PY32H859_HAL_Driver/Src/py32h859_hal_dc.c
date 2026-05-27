/**
  ******************************************************************************
  * @file    py32h859_hal_dc.c
  * @author  MCD Application Team
  * @brief   DC HAL module driver.
  *          This file provides firmware functions to manage the following
  *          functionalities of the DC peripheral:
  *           + Initialization and de-initialization functions
  *           + IO operation functions
  *           + Peripheral Control functions
  *           + Peripheral State and Errors functions
  *
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2021 STMicroelectronics.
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
     The DC HAL driver can be used as follows:

     (#) Declare a DC_HandleTypeDef handle structure, for example: DC_HandleTypeDef  hdc;

     (#) Initialize the DC low level resources by implementing the HAL_DC_MspInit() API:
         (##) Enable the DC interface clock
         (##) NVIC configuration if you need to use interrupt process
             (+++) Configure the DC interrupt priority
             (+++) Enable the NVIC DC IRQ Channel

     (#) Initialize the required configuration through the following parameters:
         the DC timing, the horizontal and vertical polarity, the pixel clock polarity,
         Data Enable polarity and the DC background color value using HAL_DC_Init() function

     *** Configuration ***
     =========================
     [..]
     (#) Program the required configuration through the following parameters:
         the pixel format, the blending factors, input alpha value, the window size
         and the image size using HAL_DC_ConfigLayer() function for foreground
         or/and background layer.

      (#) Turn on/off display using HAL_DC_DisplayOn() and
         HAL_DC_DisplayOff() functions.

     (#) Optionally, configure and enable the cursor using HAL_DC_EnableCursor() and
         HAL_DC_DisableCursor() functions.

     (#) Optionally, configure cursor position using HAL_DC_SetCursorPos()
         function

     (#) To control DC state you can use the following function: HAL_DC_GetState()

     *** DC HAL driver macros list ***
     =============================================
     [..]
       Below the list of most used macros in DC HAL driver.

      (+) __HAL_DC_ENABLE: Enable the DC.
      (+) __HAL_DC_DISABLE: Disable the DC.
      (+) __HAL_DC_LAYER_ENABLE: Enable an DC Layer.
      (+) __HAL_DC_LAYER_DISABLE: Disable an DC Layer.
      (+) __HAL_DC_GET_FLAG: Get the DC pending flags.
      (+) __HAL_DC_ENABLE_IT: Enable the specified DC interrupts.
      (+) __HAL_DC_DISABLE_IT: Disable the specified DC interrupts.
      (+) __HAL_DC_GET_IT_SOURCE: Check whether the specified DC interrupt has occurred or not.

     [..]
       (@) You can refer to the DC HAL driver header file for more useful macros


     *** Callback registration ***
     =============================================
     [..]
     The compilation define  USE_HAL_DC_REGISTER_CALLBACKS when set to 1
     allows the user to configure dynamically the driver callbacks.
     Use function HAL_DC_RegisterCallback() to register a callback.

    [..]
    Function HAL_DC_RegisterCallback() allows to register following callbacks:
      (+) VsyncCallback       : DC Vsync Callback
      (+) MspInitCallback     : DC MspInit.
      (+) MspDeInitCallback   : DC MspDeInit.
    [..]
    This function takes as parameters the HAL peripheral handle, the callback ID
    and a pointer to the user callback function.

    [..]
    Use function HAL_DC_UnRegisterCallback() to reset a callback to the default
    weak function.
    HAL_DC_UnRegisterCallback() takes as parameters the HAL peripheral handle
    and the callback ID.
    [..]
    This function allows to reset following callbacks:
      (+) VsyncCallback       : DC Vsync Callback
      (+) MspInitCallback     : DC MspInit.
      (+) MspDeInitCallback   : DC MspDeInit.

    [..]
    By default, after the HAL_DC_Init and when the state is HAL_DC_STATE_RESET
    all callbacks are set to the corresponding weak functions:
    examples HAL_DC_LineEventCallback(), HAL_DC_ErrorCallback().
    Exception done for MspInit and MspDeInit functions that are
    reset to the legacy weak (surcharged) functions in the HAL_DC_Init() and HAL_DC_DeInit()
    only when these callbacks are null (not registered beforehand).
    If not, MspInit or MspDeInit are not null, the HAL_DC_Init() and HAL_DC_DeInit()
    keep and use the user MspInit/MspDeInit callbacks (registered beforehand).

    [..]
    Callbacks can be registered/unregistered in HAL_DC_STATE_READY state only.
    Exception done MspInit/MspDeInit that can be registered/unregistered
    in HAL_DC_STATE_READY or HAL_DC_STATE_RESET state,
    thus registered (user) MspInit/DeInit callbacks can be used during the Init/DeInit.
    In that case first register the MspInit/MspDeInit user callbacks
    using HAL_DC_RegisterCallback() before calling HAL_DC_DeInit()
    or HAL_DC_Init() function.

    [..]
    When the compilation define USE_HAL_DC_REGISTER_CALLBACKS is set to 0 or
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

#ifdef HAL_DC_MODULE_ENABLED

#if defined (DC)

/** @defgroup DC DC
  * @brief DC HAL module driver
  * @{
  */


/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/** @defgroup DC_Private_Define DC Private Define
  * @{
  */
#define DC_TIMEOUT_VALUE            ((uint32_t)100U)  /* 100ms */
#define DC_BUFFER_ALIGNMENT_MASK    (0x7U) /* 8-byte alignment */
/**
  * @}
  */
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
uint32_t DC_CalculateOffsetAddr(DC_LayerCfgTypeDef *pLayerCfg, uint32_t *offsetx, uint32_t offsety);
static HAL_StatusTypeDef DC_Is_Busy(DC_HandleTypeDef *hdc, uint32_t Timeout, uint32_t Tickstart);
/* Private functions ---------------------------------------------------------*/

/** @defgroup DC_Exported_Functions DC Exported Functions
  * @{
  */

/** @defgroup DC_Exported_Functions_Group1 Initialization and Configuration functions
  *  @brief   Initialization and Configuration functions
  *
@verbatim
 ===============================================================================
                ##### Initialization and Configuration functions #####
 ===============================================================================
    [..]  This section provides functions allowing to:
      (+) Initialize and configure the DC
      (+) De-initialize the DC

@endverbatim
  * @{
  */

/**
  * @brief  Initialize the DC according to the specified parameters in the DC_InitTypeDef.
  * @param  hdc  pointer to a DC_HandleTypeDef structure that contains
  *                the configuration information for the DC.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DC_Init(DC_HandleTypeDef *hdc)
{
  uint32_t tmp;
  uint32_t tmp1;

  /* Check the DC peripheral state */
  if (hdc == NULL)
  {
    return HAL_ERROR;
  }

  /* Check function parameters */
  assert_param(IS_DC_ALL_INSTANCE(hdc->Instance));
  assert_param(IS_DC_INTERFACE(hdc->Init.Interface));
  assert_param(IS_DC_RESOLUTION(hdc->Init.ResolutionX));
  assert_param(IS_DC_RESOLUTION(hdc->Init.ResolutionY));
  assert_param(IS_DC_PREDIV(hdc->Init.PREDIV));
  assert_param(IS_DC_DITHER(hdc->Init.Dither));

#if (USE_HAL_DC_REGISTER_CALLBACKS == 1)
  if (hdc->State == HAL_DC_STATE_RESET)
  {
    /* Allocate lock resource and initialize it */
    hdc->Lock = HAL_UNLOCKED;

    /* Reset the DC callback to the legacy weak callbacks */
    hdc->VsyncCallback       = HAL_DC_VsyncCallback;        /* Legacy weak VsyncCallback        */

    if (hdc->MspInitCallback == NULL)
    {
      hdc->MspInitCallback = HAL_DC_MspInit;
    }
    /* Init the low level hardware */
    hdc->MspInitCallback(hdc);
  }
#else
  if (hdc->State == HAL_DC_STATE_RESET)
  {
    /* Allocate lock resource and initialize it */
    hdc->Lock = HAL_UNLOCKED;
    /* Init the low level hardware */
    HAL_DC_MspInit(hdc);
  }
#endif /* USE_HAL_DC_REGISTER_CALLBACKS */

  /* Change DC peripheral state */
  hdc->State = HAL_DC_STATE_BUSY;

  /* Configure the resolution */
  hdc->Instance->RES = hdc->Init.ResolutionY | (hdc->Init.ResolutionX << 16U);

  /* Configure the background color */
  hdc->Instance->BGCOLOR = hdc->Init.BGcolor;

  /* Configure frame start position(0,0) */
  hdc->Instance->STRT = 0;

  /* Configure dither mode */
  hdc->Instance->MODE &= ~DC_MODE_DTHEN;
  hdc->Instance->MODE |= hdc->Init.Dither;

  /* Configure PLL: format clk must be equal to pixel clk, so prmdiv = 1 
     The DPI mode must select pixel clk, 
     The DBI mode can choose either pixel clk or format clk, 
     with the default being format clk, which does not need to be modified.*/
  /* Enabel clk divider */
  hdc->Instance->CKCR1 |= DC_CKCR1_CKDIVEN;
  hdc->Instance->CKCR0 &= ~(DC_CKCR0_PRMDIV | DC_CKCR0_PREDIV);
  hdc->Instance->CKCR0 |= (hdc->Init.PREDIV << DC_CKCR0_PREDIV_Pos);

  /* Configure interface parameter */
  if(hdc->Init.Interface == DC_INTERFACE_DPI)
  {
    /* Check function parameters */
    assert_param(IS_DC_HSPOL(hdc->Init.Parameter.DPI.HSPolarity));
    assert_param(IS_DC_VSPOL(hdc->Init.Parameter.DPI.VSPolarity));
    assert_param(IS_DC_DEPOL(hdc->Init.Parameter.DPI.DEPolarity));
    assert_param(IS_DC_HFP(hdc->Init.Parameter.DPI.HorizontalFrontPorch));
    assert_param(IS_DC_VFP(hdc->Init.Parameter.DPI.VerticalFrontPorch));
    assert_param(IS_DC_HBL(hdc->Init.Parameter.DPI.HorizontalBlanking));
    assert_param(IS_DC_VBL(hdc->Init.Parameter.DPI.VerticalBlanking));
    assert_param(IS_DC_HBP(hdc->Init.Parameter.DPI.HorizontalBackPorch));
    assert_param(IS_DC_VBP(hdc->Init.Parameter.DPI.VerticalBackPorch));
    assert_param(IS_DC_DPI_FORMAT(hdc->Init.Parameter.DPI.Format));

    /* Disable DBI mdoe */
    hdc->Instance->DBICR &= ~DC_DBICR_DBIEN;

    /* Configure the HSYNC/VSYNC/DE Polarity, RGB format */
    hdc->Instance->MODE &= ~(DC_MODE_HSPOL | DC_MODE_VSPOL | DC_MODE_DEPOL | DC_MODE_FORMAT);
    hdc->Instance->MODE |= (hdc->Init.Parameter.DPI.HSPolarity | hdc->Init.Parameter.DPI.VSPolarity |
                            hdc->Init.Parameter.DPI.DEPolarity | hdc->Init.Parameter.DPI.Format);
    
    /* Configure the Horizontal and vertical Front Porch width */
    tmp = hdc->Init.ResolutionX + hdc->Init.Parameter.DPI.HorizontalFrontPorch; 
    tmp1 = hdc->Init.ResolutionY + hdc->Init.Parameter.DPI.VerticalFrontPorch; 
    hdc->Instance->FPCR = tmp1 | (tmp << DC_FPCR_FPX_Pos);
     
    /* Configure the Horizontal and vertical Blanking width */
    tmp = hdc->Init.ResolutionX + hdc->Init.Parameter.DPI.HorizontalFrontPorch +
          hdc->Init.Parameter.DPI.HorizontalBlanking; 
    tmp1 = hdc->Init.ResolutionY + hdc->Init.Parameter.DPI.VerticalFrontPorch + 
           hdc->Init.Parameter.DPI.VerticalBlanking; 
    hdc->Instance->BLCR = tmp1 | (tmp << DC_BLCR_BLX_Pos);
                         
    /* Configure the Horizontal and vertical Back Porch width */
    tmp = hdc->Init.ResolutionX + hdc->Init.Parameter.DPI.HorizontalFrontPorch +
          hdc->Init.Parameter.DPI.HorizontalBlanking + hdc->Init.Parameter.DPI.HorizontalBackPorch; 
    tmp1 = hdc->Init.ResolutionY + hdc->Init.Parameter.DPI.VerticalFrontPorch + 
           hdc->Init.Parameter.DPI.VerticalBlanking + hdc->Init.Parameter.DPI.VerticalBackPorch; 
    hdc->Instance->BPCR = tmp1 | (tmp << DC_BPCR_BPX_Pos);                     

  }
  else
  {
    /* Check function parameters */
    assert_param(IS_DC_DBI_FORMAT(hdc->Init.Parameter.DBI.Format));
    assert_param(IS_DC_DBI_WIDTH(hdc->Init.Parameter.DBI.Width));
    assert_param(IS_DC_DBI_LINEINTERVAL(hdc->Init.Parameter.DBI.LineInterval));
    assert_param(IS_DC_DBI_FRAMEINTERVAL(hdc->Init.Parameter.DBI.FrameInterval));
    assert_param(IS_DC_DBI_CS_MANAGEMENT(hdc->Init.Parameter.DBI.CSManagement));
    assert_param(IS_DC_DBI_CS_POL(hdc->Init.Parameter.DBI.CSPolarity));

    /* Enable DBI mdoe */
    hdc->Instance->DBICR |= DC_DBICR_DBIEN;

    /* RGB format must be RGB666 option1 When DBI interface select 9bit */
    if((hdc->Init.Parameter.DBI.Width == DC_WIDTH_9) && (hdc->Init.Parameter.DBI.Format != DC_DBI_FORMAT_RGB666_OPT1))
    {
      /* Change DC peripheral state */
      hdc->State = HAL_DC_STATE_ERROR;

      return HAL_ERROR;
    }

    /* Configure the DBI interface width, RGB format, release rst signal */
    hdc->Instance->DBICR &= ~(DC_DBICR_FORMAT | DC_DBICR_OPT | DC_DBICR_WIDTH);
    hdc->Instance->DBICR |= (hdc->Init.Parameter.DBI.Format | hdc->Init.Parameter.DBI.Width | DC_DBICR_RSTPOL);  

    /* Configure the line interval and frame interval */
    hdc->Instance->FPCR = hdc->Init.ResolutionY | (hdc->Init.ResolutionX << DC_FPCR_FPX_Pos);
    tmp = hdc->Init.ResolutionX +  hdc->Init.Parameter.DBI.LineInterval; 
    tmp1 = hdc->Init.ResolutionY + hdc->Init.Parameter.DBI.FrameInterval;  
    hdc->Instance->BPCR = tmp1 | (tmp << DC_BPCR_BPX_Pos);   
    hdc->Instance->BLCR = tmp1 | (tmp << DC_BLCR_BLX_Pos); 

    /* Check the CS management mode */
    if(hdc->Init.Parameter.DBI.CSManagement == DC_CS_SOFT)
    {
      /* Configure the CS management mode and polarity */
      hdc->Instance->DBICR &= ~(DC_DBICR_CSM | DC_DBICR_CSPOL);
      hdc->Instance->DBICR |= (hdc->Init.Parameter.DBI.CSManagement | hdc->Init.Parameter.DBI.CSPolarity);
    }
    else
    {
      /* CS signal is managed by hardware  */
      hdc->Instance->DBICR &= ~DC_DBICR_CSM;
    }
  }
  
  /* Disable Vsync IT */
  __HAL_DC_DISABLE_IT(hdc, DC_IT_VSYNC);
  
  /* Trigger sequence active */
  hdc->Instance->TRIG = 1;

  /* Initialize the error code */
  hdc->ErrorCode = HAL_DC_ERROR_NONE;

  /* Initialize the DC state*/
  hdc->State = HAL_DC_STATE_READY;

  return HAL_OK;
}

/**
  * @brief  De-initialize the DC peripheral.
  * @param  hdc  pointer to a DC_HandleTypeDef structure that contains
  *                the configuration information for the DC.
  * @retval None
  */

HAL_StatusTypeDef HAL_DC_DeInit(DC_HandleTypeDef *hdc)
{
  /* Check the DC peripheral state */
  if (hdc == NULL)
  {
    return HAL_ERROR;
  }

  /* Check function parameters */
  assert_param(IS_DC_ALL_INSTANCE(hdc->Instance));

  /* Disable all DC Layer */
  __HAL_DC_LAYER_DISABLE(hdc, DC_LAYER_1);
  __HAL_DC_LAYER_DISABLE(hdc, DC_LAYER_2);
  __HAL_DC_LAYER_DISABLE(hdc, DC_LAYER_3);
  __HAL_DC_LAYER_DISABLE(hdc, DC_LAYER_4);

  /* Disable DC  */
  __HAL_DC_DISABLE(hdc);

#if (USE_HAL_DC_REGISTER_CALLBACKS == 1)
  if (hdc->MspDeInitCallback == NULL)
  {
    hdc->MspDeInitCallback = HAL_DC_MspDeInit;
  }
  /* DeInit the low level hardware */
  hdc->MspDeInitCallback(hdc);
#else
  /* DeInit the low level hardware */
  HAL_DC_MspDeInit(hdc);
#endif /* USE_HAL_DC_REGISTER_CALLBACKS */

  /* Initialize the error code */
  hdc->ErrorCode = HAL_DC_ERROR_NONE;

  /* Initialize the DC state*/
  hdc->State = HAL_DC_STATE_RESET;

  /* Release Lock */
  __HAL_UNLOCK(hdc);

  return HAL_OK;
}

/**
  * @brief  Initialize the DC MSP.
  * @param  hdc  pointer to a DC_HandleTypeDef structure that contains
  *                the configuration information for the DC.
  * @retval None
  */
__weak void HAL_DC_MspInit(DC_HandleTypeDef *hdc)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hdc);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_DC_MspInit could be implemented in the user file
   */
}

/**
  * @brief  De-initialize the DC MSP.
  * @param  hdc  pointer to a DC_HandleTypeDef structure that contains
  *                the configuration information for the DC.
  * @retval None
  */
__weak void HAL_DC_MspDeInit(DC_HandleTypeDef *hdc)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hdc);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_DC_MspDeInit could be implemented in the user file
   */
}

#if (USE_HAL_DC_REGISTER_CALLBACKS == 1)
/**
  * @brief  Register a User DC Callback
  *         To be used instead of the weak predefined callback
  * @param hdc dc handle
  * @param CallbackID ID of the callback to be registered
  *        This parameter can be one of the following values:
  *          @arg @ref HAL_DC_VSYNC_CB_ID VSYNC Callback ID
  *          @arg @ref HAL_DC_MSPINIT_CB_ID MspInit callback ID
  *          @arg @ref HAL_DC_MSPDEINIT_CB_ID MspDeInit callback ID
  * @param pCallback pointer to the Callback function
  * @retval status
  */
HAL_StatusTypeDef HAL_DC_RegisterCallback(DC_HandleTypeDef *hdc, HAL_DC_CallbackIDTypeDef CallbackID,
                                            pDC_CallbackTypeDef pCallback)
{
  HAL_StatusTypeDef status = HAL_OK;

  if (pCallback == NULL)
  {
    /* Update the error code */
    hdc->ErrorCode |= HAL_DC_ERROR_INVALID_CALLBACK;

    return HAL_ERROR;
  }
  /* Process locked */
  __HAL_LOCK(hdc);

  if (hdc->State == HAL_DC_STATE_READY)
  {
    switch (CallbackID)
    {
      case HAL_DC_VSYNC_CB_ID :
        hdc->VsyncCallback = pCallback;
        break;

      case HAL_DC_MSPINIT_CB_ID :
        hdc->MspInitCallback = pCallback;
        break;

      case HAL_DC_MSPDEINIT_CB_ID :
        hdc->MspDeInitCallback = pCallback;
        break;

      default :
        /* Update the error code */
        hdc->ErrorCode |= HAL_DC_ERROR_INVALID_CALLBACK;
        /* Return error status */
        status =  HAL_ERROR;
        break;
    }
  }
  else if (hdc->State == HAL_DC_STATE_RESET)
  {
    switch (CallbackID)
    {
      case HAL_DC_MSPINIT_CB_ID :
        hdc->MspInitCallback = pCallback;
        break;

      case HAL_DC_MSPDEINIT_CB_ID :
        hdc->MspDeInitCallback = pCallback;
        break;

      default :
        /* Update the error code */
        hdc->ErrorCode |= HAL_DC_ERROR_INVALID_CALLBACK;
        /* Return error status */
        status =  HAL_ERROR;
        break;
    }
  }
  else
  {
    /* Update the error code */
    hdc->ErrorCode |= HAL_DC_ERROR_INVALID_CALLBACK;
    /* Return error status */
    status =  HAL_ERROR;
  }

  /* Release Lock */
  __HAL_UNLOCK(hdc);

  return status;
}

/**
  * @brief  Unregister an DC Callback
  *         DC callback is redirected to the weak predefined callback
  * @param hdc dc handle
  * @param CallbackID ID of the callback to be unregistered
  *        This parameter can be one of the following values:
  *          @arg @ref HAL_DC_VSYNC_CB_ID VSYNC Callback ID
  *          @arg @ref HAL_DC_MSPINIT_CB_ID MspInit callback ID
  *          @arg @ref HAL_DC_MSPDEINIT_CB_ID MspDeInit callback ID
  * @retval status
  */
HAL_StatusTypeDef HAL_DC_UnRegisterCallback(DC_HandleTypeDef *hdc, HAL_DC_CallbackIDTypeDef CallbackID)
{
  HAL_StatusTypeDef status = HAL_OK;

  /* Process locked */
  __HAL_LOCK(hdc);

  if (hdc->State == HAL_DC_STATE_READY)
  {
    switch (CallbackID)
    {
      case HAL_DC_VSYNC_CB_ID :
        hdc->VsyncCallback   = HAL_DC_VsyncCallback;            /* Legacy weak ErrorCallback        */
        break;

      case HAL_DC_MSPINIT_CB_ID :
        hdc->MspInitCallback = HAL_DC_MspInit;                  /* Legcay weak MspInit Callback  */
        break;

      case HAL_DC_MSPDEINIT_CB_ID :
        hdc->MspDeInitCallback = HAL_DC_MspDeInit;              /* Legcay weak MspDeInit Callback     */
        break;

      default :
        /* Update the error code */
        hdc->ErrorCode |= HAL_DC_ERROR_INVALID_CALLBACK;
        /* Return error status */
        status =  HAL_ERROR;
        break;
    }
  }
  else if (hdc->State == HAL_DC_STATE_RESET)
  {
    switch (CallbackID)
    {
      case HAL_DC_MSPINIT_CB_ID :
        hdc->MspInitCallback = HAL_DC_MspInit;                  /* Legcay weak MspInit Callback     */
        break;

      case HAL_DC_MSPDEINIT_CB_ID :
        hdc->MspDeInitCallback = HAL_DC_MspDeInit;              /* Legcay weak MspDeInit Callback     */
        break;

      default :
        /* Update the error code */
        hdc->ErrorCode |= HAL_DC_ERROR_INVALID_CALLBACK;
        /* Return error status */
        status =  HAL_ERROR;
        break;
    }
  }
  else
  {
    /* Update the error code */
    hdc->ErrorCode |= HAL_DC_ERROR_INVALID_CALLBACK;
    /* Return error status */
    status =  HAL_ERROR;
  }

  /* Release Lock */
  __HAL_UNLOCK(hdc);

  return status;
}
#endif /* USE_HAL_DC_REGISTER_CALLBACKS */

/**
  * @}
  */

/** @defgroup DC_Exported_Functions_Group2 IO operation functions
  *  @brief   IO operation functions
  *
@verbatim
 ===============================================================================
                    ##### IO operation functions #####
 ===============================================================================
    [..]  This subsection provides a set of functions allowing to manage the DC data
    transfers.
      (++) HAL_DC_WriteCMD()
      (++) HAL_DC_WriteData()
      (++) HAL_DC_Read()

@endverbatim
  * @{
  */

/**
  * @brief  Send cmd.
  * @param  hdc     pointer to a DC_HandleTypeDef structure that contains
  *                   the configuration information for the DC.
  * @param  Cmd     cmd
  * @param  Timeout Timeout duration
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DC_WriteCMD(DC_HandleTypeDef *hdc, uint32_t Cmd, uint32_t Timeout)
{  
  uint32_t tickstart;
  uint32_t wcrcfg;

  if (hdc->State == HAL_DC_STATE_READY)
  {
    /* Init tickstart for timeout management*/
    tickstart = HAL_GetTick();
    
    /* Wait until idle */
    if (DC_Is_Busy(hdc, Timeout, tickstart) != HAL_OK)
    {
      return HAL_BUSY;
    }

    /* Process Locked */
    __HAL_LOCK(hdc);

    hdc->State = HAL_DC_STATE_TX_BUSY;
    hdc->ErrorCode = HAL_DC_ERROR_NONE;

    /* Get current config */
    wcrcfg = hdc->Instance->WCR &~ (DC_WCR_WDATA | DC_WCR_TYPE);
    
    /* Send cmd */
    switch (wcrcfg & DC_WCR_WIDTH)
    {
      case DC_RW_WIDTH_2BYTE:
      {
        hdc->Instance->WCR = wcrcfg | (Cmd & 0xFFFF) | DC_WCR_TYPE;
        break;
      }
      case DC_RW_WIDTH_3BYTE:
      {
        hdc->Instance->WCR = wcrcfg | (Cmd & 0xFFFFFF) | DC_WCR_TYPE;
        break;
      }
      default:
      {
        hdc->Instance->WCR = wcrcfg | (Cmd & 0xFF) | DC_WCR_TYPE;
        break;
      }
    }

    hdc->State = HAL_DC_STATE_READY;

    /* Process Unlocked */
    __HAL_UNLOCK(hdc);

    return HAL_OK;
  }
  else
  {
    return HAL_BUSY;
  }
}

/**
  * @brief  Send data.
  * @param  hdc     pointer to a DC_HandleTypeDef structure that contains
  *                   the configuration information for the DC.
  * @param  Data    Data
  * @param  Timeout Timeout duration
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DC_WriteData(DC_HandleTypeDef *hdc, uint32_t Data, uint32_t Timeout)
{
  uint32_t tickstart;
  uint32_t wcrcfg;

  if (hdc->State == HAL_DC_STATE_READY)
  {
    /* Init tickstart for timeout management*/
    tickstart = HAL_GetTick();

    /* Wait until idle */
    if (DC_Is_Busy(hdc, Timeout, tickstart) != HAL_OK)
    {
      return HAL_BUSY;
    }

    /* Process Locked */
    __HAL_LOCK(hdc);

    hdc->State = HAL_DC_STATE_TX_BUSY;
    hdc->ErrorCode = HAL_DC_ERROR_NONE;

    /* Get current config */
    wcrcfg = hdc->Instance->WCR &~ (DC_WCR_WDATA | DC_WCR_TYPE);
    
    /* Send cmd */
    switch (wcrcfg & DC_WCR_WIDTH)
    {
      case DC_RW_WIDTH_2BYTE:
      {
        hdc->Instance->WCR = wcrcfg | (Data & 0xFFFF);
        break;
      }
      case DC_RW_WIDTH_3BYTE:
      {
        hdc->Instance->WCR = wcrcfg | (Data & 0xFFFFFF);
        break;
      }
      default:
      {
        hdc->Instance->WCR = wcrcfg | (Data & 0xFF);
        break;
      }
    }

    hdc->State = HAL_DC_STATE_READY;

    /* Process Unlocked */
    __HAL_UNLOCK(hdc);

    return HAL_OK;
  }
  else
  {
    return HAL_BUSY;
  }
}

/**
  * @brief  Read data.
  * @param  hdc     pointer to a DC_HandleTypeDef structure that contains
  *                   the configuration information for the DC.
  * @param  pData   Pointer to data buffer
  * @param  Timeout Timeout duration
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DC_Read(DC_HandleTypeDef *hdc, uint32_t *pData, uint32_t Timeout)
{
  uint32_t tickstart;

  if (hdc->State == HAL_DC_STATE_READY)
  {
    /* Init tickstart for timeout management*/
    tickstart = HAL_GetTick();

    /* Wait until idle */
    if (DC_Is_Busy(hdc, Timeout, tickstart) != HAL_OK)
    {
      return HAL_BUSY;
    }

    /* Process Locked */
    __HAL_LOCK(hdc);

    hdc->State = HAL_DC_STATE_RX_BUSY;
    hdc->ErrorCode = HAL_DC_ERROR_NONE;

    /* Write RDR reg trigger read operation */
    hdc->Instance->RDR = 0;

    tickstart = HAL_GetTick();

    /* Wait until idle */
    if (DC_Is_Busy(hdc, Timeout, tickstart) != HAL_OK)
    {
      return HAL_BUSY;
    }
    
    /* Read RDR value */
    switch (hdc->Instance->WCR & DC_WCR_WIDTH)
    {
      case DC_RW_WIDTH_2BYTE:
      {
        *pData = hdc->Instance->RDR & 0xFFFF;
        break;
      }
      case DC_RW_WIDTH_3BYTE:
      {
        *pData = hdc->Instance->RDR & 0xFFFFFF;
        break;
      }
      default:
      {
        *pData = hdc->Instance->RDR & 0xFF;
        break;
      }
    }

    hdc->State = HAL_DC_STATE_READY;

    /* Process Unlocked */
    __HAL_UNLOCK(hdc);

    return HAL_OK;
  }
  else
  {
    return HAL_BUSY;
  }
}

/**
  * @}
  */

/** @defgroup DC_IRQ_Handler_and_Callbacks IRQ Handler and Callbacks
 * @{
 */

/**
  * @brief  Handle DC interrupt request.
  * @param  hdc  pointer to a DC_HandleTypeDef structure that contains
  *                the configuration information for the DC.
  * @retval HAL status
  */
void HAL_DC_IRQHandler(DC_HandleTypeDef *hdc)
{
  uint32_t itsources = hdc->Instance->IER;

  /* VSYNC Interrupt management ***************************************/
  if ((itsources & DC_IER_VSYNCIE) != 0U)
  {
    /* Disable the VSYNC interrupt */
    __HAL_DC_DISABLE_IT(hdc, DC_IT_VSYNC);

    /* VSYNC Callback */
#if (USE_HAL_DC_REGISTER_CALLBACKS == 1)
    /*Call registered VSYNC callback*/
    hdc->VsyncCallback(hdc);
#else
    /* Call legacy VSYNC callback*/
    HAL_DC_VsyncCallback(hdc);
#endif /* USE_HAL_DC_REGISTER_CALLBACKS */
  }
}

/**
  * @brief  VSYNC callback.
  * @param  hdc  pointer to a DC_HandleTypeDef structure that contains
  *                the configuration information for the DC.
  * @retval None
  */
__weak void HAL_DC_VsyncCallback(DC_HandleTypeDef *hdc)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hdc);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_DC_VSYNCCallback could be implemented in the user file
   */
}

/**
  * @}
  */

/** @defgroup DC_Exported_Functions_Group3 Peripheral Control functions
  *  @brief    Peripheral Control functions
  *
@verbatim
 ===============================================================================
                    ##### Peripheral Control functions #####
 ===============================================================================
    [..]  This section provides functions allowing to:
      (+) Configure the DC layer parameters.
      (+) Set the active layer.
      (+) Set DC display on/off.
      (+) Set DC read and write width from ahb interface.
      (+) Set cursor position.
      (+) Set cursor on/off.
      (+) Calculate stride.

@endverbatim
  * @{
  */

/**
  * @brief  Configure the DC Layer according to the specified
  *         parameters in the DC_InitTypeDef and create the associated handle.
  * @param  hdc      pointer to a DC_HandleTypeDef structure that contains
  *                    the configuration information for the DC.
  * @param  pLayerCfg  pointer to a DC_LayerCfgTypeDef structure that contains
  *                    the configuration information for the Layer.
  * @param  LayerIdx  DC Layer index.
  *                    This parameter can be one of the following values:
  *                    DC_LAYER_1 (0)
  *                    DC_LAYER_2 (1)
  *                    DC_LAYER_3 (2)
  *                    DC_LAYER_4 (3)
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DC_ConfigLayer(DC_HandleTypeDef *hdc, DC_LayerCfgTypeDef *pLayerCfg, uint32_t LayerIdx)
{
  /* Check the parameters */
  assert_param(IS_DC_LAYER(LayerIdx));
  assert_param(IS_DC_LAYER_SIZE(pLayerCfg->SizeX));
  assert_param(IS_DC_LAYER_SIZE(pLayerCfg->SizeY));
  assert_param(IS_DC_ALPHA(pLayerCfg->Alpha));
  assert_param(IS_DC_LAYER_ALPHA_MODE(pLayerCfg->AlphaMode));
  assert_param(IS_DC_LAYER_BLENDING_DST_FACTOR(pLayerCfg->BlendingDST));
  assert_param(IS_DC_LAYER_BLENDING_SRC_FACTOR(pLayerCfg->BlendingSRC));
  assert_param(IS_DC_LAYER_PRELOAD(pLayerCfg->Preload));

  uint32_t startx;
  uint32_t starty;
  uint32_t offsetx;
  uint32_t offsety;
  uint32_t sizex;
  uint32_t sizey;
  uint32_t baseaddr;
  uint32_t tmp;
  
  DC_LayerRegTypeDef *layerreg = (DC_LayerRegTypeDef *)((uint32_t)&(hdc->Instance->LY0CR) + 0x20U * LayerIdx);

  /* Process locked */
  __HAL_LOCK(hdc);

  /* Change DC peripheral state */
  hdc->State = HAL_DC_STATE_BUSY;

  /* Set the Reload type */
  layerreg->LYCR &= ~DC_LY0CR_PRELOADEN;
  layerreg->LYCR |= pLayerCfg->Preload;

  /* Calculate layer position and offsets */
  startx = (pLayerCfg->StartX < 0) ? 0 : (uint32_t)pLayerCfg->StartX;
  offsetx = (pLayerCfg->StartX < 0) ? (uint32_t)(-pLayerCfg->StartX) : 0;
  
  starty = (pLayerCfg->StartY < 0) ? 0 : (uint32_t)pLayerCfg->StartY;
  offsety = (pLayerCfg->StartY < 0) ? (uint32_t)(-pLayerCfg->StartY) : 0;

  /* Align offset according to pixel format requirements */
  switch(pLayerCfg->Format) {
    case DC_LAYER_FORMAT_PYC4:
    case DC_LAYER_FORMAT_PYC6:
    case DC_LAYER_FORMAT_PYC6A:
      offsetx = offsetx & 0xffffu & (~0x3U);
      offsety = offsety & 0xffffu & (~0x3U);
      break;
    case DC_LAYER_FORMAT_PYC12:
    case DC_LAYER_FORMAT_PYC12A:
      offsetx = offsetx & 0xffffu & (~0x1U);
      offsety = offsety & 0xffffu & (~0x1U);
      break;
    default:
      offsetx &= 0xffffu;
      offsety &= 0xffffu;
      break;
  }  

  /* Calculate layer frame buf base address */
  baseaddr = pLayerCfg->BaseAddr + DC_CalculateOffsetAddr(pLayerCfg, &offsetx, offsety);

  /* Check offset whether valid */
  if((offsetx > pLayerCfg->SizeX) || (offsety > pLayerCfg->SizeY))
  {
    /* Change DC peripheral state */
    hdc->State = HAL_DC_STATE_ERROR;

    __HAL_UNLOCK(hdc);

    return HAL_ERROR;
  }

  /* Calculate layer size */
  if((pLayerCfg->SizeX + startx - offsetx) > hdc->Init.ResolutionX)
  {
    sizex = hdc->Init.ResolutionX - startx;
  }
  else
  {
    sizex = pLayerCfg->SizeX - offsetx;
  }

  if((pLayerCfg->SizeY + starty - offsety) > hdc->Init.ResolutionY)
  {
    sizey = hdc->Init.ResolutionY - starty;
  }
  else
  {
    sizey = pLayerCfg->SizeY - offsety;
  }

  /* Set the layer start position */
  layerreg->LYSTRT = starty | (startx << 16) ;

  /* Set the layer size */
  layerreg->LYSIZE = sizey | (sizex << 16);
  layerreg->LYRES = layerreg->LYSIZE;

  /* Set the layer framebuf addresss */
  layerreg->LYBAR = baseaddr;

  /* Set the layer color format, blending factor, global alpha value and alpha mode */
  tmp = layerreg->LYCR & (~(DC_LY0CR_FORMAT | DC_LY0CR_SRC | DC_LY0CR_DST | DC_LY0CR_ALPHA | DC_LY0CR_PIAEN | DC_LY0CR_FORCEA));
  layerreg->LYCR = tmp | (pLayerCfg->Format | pLayerCfg->BlendingSRC | pLayerCfg->BlendingDST | 
                             (pLayerCfg->Alpha << 16) | pLayerCfg->AlphaMode);

  /* Set the layer stride */
  tmp = layerreg->LYSTRIDE & (~DC_LY0STRIDE_STRIDE);
  layerreg->LYSTRIDE = tmp | pLayerCfg->Stride;
  
  /* Enable layer */
  __HAL_DC_LAYER_ENABLE(hdc, LayerIdx);

  /* Initialize the DC state*/
  hdc->State  = HAL_DC_STATE_READY;

  /* Process unlocked */
  __HAL_UNLOCK(hdc);

  return HAL_OK;
}

/**
  * @brief  Calculate Stride.
  * @param  pLayerCfg  pointer to a DC_LayerCfgTypeDef structure that contains
  *                    the configuration information for the Layer.  
  * @param  Width      width.
  * @retval Stride
  */
uint32_t HAL_DC_CalculateStride(DC_LayerCfgTypeDef *pLayerCfg, uint32_t Width)
{
  uint32_t stride = 0;

  /* Calculate stride according to the format */
  switch(pLayerCfg->Format) 
  {
    case DC_LAYER_FORMAT_RGBA5551:
    case DC_LAYER_FORMAT_RGB565:
    case DC_LAYER_FORMAT_RGBA4444:
    case DC_LAYER_FORMAT_ARGB4444: 
    case DC_LAYER_FORMAT_PYC4:
      stride = Width * 2;   
      break; 

    case DC_LAYER_FORMAT_ABGR8888: 
    case DC_LAYER_FORMAT_BGRA8888: 
    case DC_LAYER_FORMAT_RGBA8888: 
    case DC_LAYER_FORMAT_ARGB8888: 
      stride = Width * 4;   
      break; 

    case DC_LAYER_FORMAT_RGB332: 
    case DC_LAYER_FORMAT_L8: 
      stride = Width;   
      break;  

    /* Corresponding to these several formats：RGB888/PYC6/PYC6A/PYC12/PYC12A */
    default:
      stride = Width * 3;   
      break; 
  }

  return stride;
}

/**
  * @brief  Enable the cursor.
  * @param  hdc     pointer to a DC_HandleTypeDef structure that contains
  *                   the configuration information for the DC.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DC_EnableCursor(DC_HandleTypeDef *hdc)
{
  /* Process locked */
  __HAL_LOCK(hdc);

  /* Change DC peripheral state */
  hdc->State = HAL_DC_STATE_BUSY;

  /* Enable DC cursor */
  hdc->Instance->MODE |= DC_MODE_CURSOREN;

  /* Change the DC state*/
  hdc->State = HAL_DC_STATE_READY;

  /* Process unlocked */
  __HAL_UNLOCK(hdc);

  return HAL_OK;
}

/**
  * @brief  Disable the cursor.
  * @param  hdc     pointer to a DC_HandleTypeDef structure that contains
  *                   the configuration information for the DC.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DC_DisableCursor(DC_HandleTypeDef *hdc)
{
  /* Process locked */
  __HAL_LOCK(hdc);

  /* Change DC peripheral state */
  hdc->State = HAL_DC_STATE_BUSY;

  /* Disable DC cursor */
  hdc->Instance->MODE &= ~DC_MODE_CURSOREN;

  /* Change the DC state*/
  hdc->State = HAL_DC_STATE_READY;

  /* Process unlocked */
  __HAL_UNLOCK(hdc);

  return HAL_OK;
}

/**
  * @brief  Set cursor position.
  * @param  hdc     pointer to a DC_HandleTypeDef structure that contains
  *                   the configuration information for the DC.
  * @param  posx    the value of cursor x position.
  * @param  posy    the value of cursor y position.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DC_SetCursorPos(DC_HandleTypeDef *hdc, uint32_t posx, uint32_t posy)
{
  /* Process locked */
  __HAL_LOCK(hdc);

  /* Change DC peripheral state */
  hdc->State = HAL_DC_STATE_BUSY;

  /* Set cursor position */
  hdc->Instance->CURSOR = posy | (posx << 16);

  /* Change the DC state*/
  hdc->State = HAL_DC_STATE_READY;

  /* Process unlocked */
  __HAL_UNLOCK(hdc);

  return HAL_OK;
}

/**
  * @brief  Display On.
  * @param  hdc     pointer to a DC_HandleTypeDef structure that contains
  *                   the configuration information for the DC.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DC_DisplayOn(DC_HandleTypeDef *hdc)
{
  /* Process locked */
  __HAL_LOCK(hdc);

  /* Change DC peripheral state */
  hdc->State = HAL_DC_STATE_BUSY;

  /* Display On */
  __HAL_DC_ENABLE(hdc);

  /* Change the DC state*/
  hdc->State = HAL_DC_STATE_READY;

  /* Process unlocked */
  __HAL_UNLOCK(hdc);

  return HAL_OK;
}

/**
  * @brief  Display Off.
  * @param  hdc     pointer to a DC_HandleTypeDef structure that contains
  *                   the configuration information for the DC.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DC_DisplayOff(DC_HandleTypeDef *hdc)
{
  /* Process locked */
  __HAL_LOCK(hdc);

  /* Change DC peripheral state */
  hdc->State = HAL_DC_STATE_BUSY;

  /* Display Of */
  __HAL_DC_DISABLE(hdc);

  /* Change the DC state*/
  hdc->State = HAL_DC_STATE_READY;

  /* Process unlocked */
  __HAL_UNLOCK(hdc);

  return HAL_OK;
}

/**
  * @brief  Set width of read and write form AHB interface.
  * @param  hdc     pointer to a DC_HandleTypeDef structure that contains
  *                 the configuration information for the DC.
  * @param  Width   The width of the sent cmd.
  *         This parameter can be one of the following values:
  *           @arg DC_RW_WIDTH_1BYTE
  *           @arg DC_RW_WIDTH_2BYTE
  *           @arg DC_RW_WIDTH_3BYTE
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DC_SetWidthFromAHB(DC_HandleTypeDef *hdc, uint32_t Width)
{
  /* Process locked */
  __HAL_LOCK(hdc);

  /* Change DC peripheral state */
  hdc->State = HAL_DC_STATE_BUSY;

  /* Set width */
  hdc->Instance->WCR = (hdc->Instance->WCR &~ DC_WCR_WIDTH) | Width;

  /* Change the DC state*/
  hdc->State = HAL_DC_STATE_READY;

  /* Process unlocked */
  __HAL_UNLOCK(hdc);

  return HAL_OK;
}

/**
  * @brief  Test mode On.
  * @param  hdc     pointer to a DC_HandleTypeDef structure that contains
  *                   the configuration information for the DC.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DC_TestModeOn(DC_HandleTypeDef *hdc)
{
  /* Process locked */
  __HAL_LOCK(hdc);

  /* Change DC peripheral state */
  hdc->State = HAL_DC_STATE_BUSY;

  /* Test mode On */
  hdc->Instance->MODE |= DC_MODE_PG;

  /* Change the DC state*/
  hdc->State = HAL_DC_STATE_READY;

  /* Process unlocked */
  __HAL_UNLOCK(hdc);

  return HAL_OK;
}

/**
  * @brief  Test mode Off.
  * @param  hdc     pointer to a DC_HandleTypeDef structure that contains
  *                   the configuration information for the DC.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DC_TestModeOff(DC_HandleTypeDef *hdc)
{
  /* Process locked */
  __HAL_LOCK(hdc);

  /* Change DC peripheral state */
  hdc->State = HAL_DC_STATE_BUSY;

  /* Test mode Off */
  hdc->Instance->MODE &= ~DC_MODE_PG;

  /* Change the DC state*/
  hdc->State = HAL_DC_STATE_READY;

  /* Process unlocked */
  __HAL_UNLOCK(hdc);

  return HAL_OK;
}

/**
  * @}
  */

/** @defgroup DC_Exported_Functions_Group4 Peripheral State and Errors functions
  *  @brief    Peripheral State and Errors functions
  *
@verbatim
 ===============================================================================
                  ##### Peripheral State and Errors functions #####
 ===============================================================================
    [..]
    This subsection provides functions allowing to
      (+) Check the DC handle state.
      (+) Get the DC handle error code.

@endverbatim
  * @{
  */

/**
  * @brief  Return the DC handle state.
  * @param  hdc  pointer to a DC_HandleTypeDef structure that contains
  *                the configuration information for the DC.
  * @retval HAL state
  */
HAL_DC_StateTypeDef HAL_DC_GetState(const DC_HandleTypeDef *hdc)
{
  return hdc->State;
}

/**
  * @brief  Return the DC handle error code.
  * @param  hdc  pointer to a DC_HandleTypeDef structure that contains
  *               the configuration information for the DC.
  * @retval DC Error Code
  */
uint32_t HAL_DC_GetError(const DC_HandleTypeDef *hdc)
{
  return hdc->ErrorCode;
}

/**
  * @}
  */

/**
  * @}
  */

/** @defgroup DC_Private_Functions DC Private Functions
  * @{
  */

/**
  * @brief  Calculate frambe buf addresss offset.
  * @param  pLayerCfg  pointer to a DC_LayerCfgTypeDef structure that contains
  *                    the configuration information for the Layer.
  * @param  offsetx    pointer to the pixels offset in the horizontal direction.
  * @param  offsety    The number of pixels offset in the vertical direction.
  * @retval addresss offset
  */
uint32_t DC_CalculateOffsetAddr(DC_LayerCfgTypeDef *pLayerCfg, uint32_t *offsetx, uint32_t offsety)
{
  if((*offsetx == 0) && (offsety == 0))
  {
    return 0;
  }

  uint32_t offset_addr = 0;
  uint32_t stepx = 0;
  uint32_t step_addr = 0;

  /* Calculate stride according to the format */
  switch(pLayerCfg->Format) 
  {
    case DC_LAYER_FORMAT_RGBA5551:
    case DC_LAYER_FORMAT_RGB565:
    case DC_LAYER_FORMAT_RGBA4444:
    case DC_LAYER_FORMAT_ARGB4444: 
      stepx = 1;
      step_addr = 2;
      offset_addr = *offsetx * 2 + pLayerCfg->Stride * offsety; 
      break; 
     
    case DC_LAYER_FORMAT_PYC4:
      stepx = 4;
      step_addr = 8;
      offset_addr = *offsetx * 2 + pLayerCfg->Stride * offsety / 4;   
      break;   

    case DC_LAYER_FORMAT_ABGR8888: 
    case DC_LAYER_FORMAT_BGRA8888: 
    case DC_LAYER_FORMAT_RGBA8888: 
    case DC_LAYER_FORMAT_ARGB8888: 
      stepx = 1;
      step_addr = 4;
      offset_addr = *offsetx * 4 + pLayerCfg->Stride * offsety;   
      break; 

    case DC_LAYER_FORMAT_RGB332: 
    case DC_LAYER_FORMAT_L8: 
      stepx = 1;
      step_addr = 1;
      offset_addr = *offsetx  + pLayerCfg->Stride * offsety;   
      break;  

    case DC_LAYER_FORMAT_RGB888: 
      stepx = 1;
      step_addr = 3;
      offset_addr = *offsetx * 3  + pLayerCfg->Stride * offsety;   
      break; 

    case DC_LAYER_FORMAT_PYC6: 
    case DC_LAYER_FORMAT_PYC6A: 
      stepx = 4;
      step_addr = 12;
      offset_addr = *offsetx * 3 + pLayerCfg->Stride * offsety / 4;   
      break; 

    /* Corresponding to these several formats：PYC12/PYC12A */
    default:
      stepx = 2;
      step_addr = 6;
      offset_addr = *offsetx * 3 + pLayerCfg->Stride * offsety / 2; 
      break;
  }

  while(offset_addr & DC_BUFFER_ALIGNMENT_MASK)
  {
    *offsetx += stepx;
    offset_addr += step_addr;
  } 

  return offset_addr;
}

/**
  * @brief  This function handles DC Communication Timeout.
  * @param  hdc  pointer to a DC_HandleTypeDef structure that contains
  *               the configuration information for the DC.
  * @param  Timeout Timeout duration
  * @param  Tickstart Tick start value
  * @retval HAL status
  */
static HAL_StatusTypeDef DC_Is_Busy(DC_HandleTypeDef *hdc, uint32_t Timeout, uint32_t Tickstart)
{
  /* Wait until flag is clear */
  while (hdc->Instance->SR & (DC_FLAG_TXBUSY | DC_FLAG_CMDBUSY | DC_FLAG_DATBUSY))
  {
    /* Check for the Timeout */
    if (Timeout != HAL_MAX_DELAY)
    {
      if (((HAL_GetTick() - Tickstart) > Timeout) || (Timeout == 0U))
      {
        hdc->State             = HAL_DC_STATE_READY;
        hdc->ErrorCode         |= HAL_DC_ERROR_TIMEOUT;

        /* Process Unlocked */
        __HAL_UNLOCK(hdc);

        return HAL_ERROR;
      }
    }
  }
  return HAL_OK;
}

/**
  * @}
  */

/**
  * @}
  */

#endif /* DC */

#endif /* HAL_DC_MODULE_ENABLED */

/**
  * @}
  */

