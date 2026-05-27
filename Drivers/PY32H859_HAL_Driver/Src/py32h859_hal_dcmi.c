/**
  ******************************************************************************
  * @file    py32h859_hal_dcmi.c
  * @author  MCD Application Team
  * @brief   DCMI HAL module driver
  *          This file provides firmware functions to manage the following
  *          functionalities of the Digital Camera Interface (DCMI) peripheral:
  *           + Initialization and de-initialization functions
  *           + IO operation functions
  *           + Peripheral Control functions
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
      The sequence below describes how to use this driver to capture image
      from a camera module connected to the DCMI Interface.
      This sequence does not take into account the configuration of the
      camera module, which should be made before to configure and enable
      the DCMI to capture images.

    (#) Program the required configuration through following parameters:
        horizontal and vertical polarity, pixel clock polarity, Capture Rate,
        Synchronization Mode, code of the frame delimiter and data width
        using HAL_DCMI_Init() function.

    (#) Configure the selected DMA stream to transfer Data from DCMI DR
        register to the destination memory buffer.

    (#) Program the required configuration through following parameters:
        DCMI mode, destination memory Buffer address and the data length
        and enable capture using HAL_DCMI_Start_Capture() function.

    (#) Optionally, configure and Enable the CROP feature to select a
  rectangular window from the received image using HAL_DCMI_ConfigCrop() and
  HAL_DCMI_EnableCrop() functions

    (#) The capture can be stopped using HAL_DCMI_Stop() function.

    (#) To control DCMI state you can use the function HAL_DCMI_GetState().

     *** DCMI HAL driver macros list ***
     =============================================
     [..]
       Below the list of most used macros in DCMI HAL driver.

      (+) __HAL_DCMI_ENABLE: Enable the DCMI peripheral.
      (+) __HAL_DCMI_DISABLE: Disable the DCMI peripheral.
      (+) __HAL_DCMI_GET_FLAG: Get the DCMI pending flags.
      (+) __HAL_DCMI_CLEAR_FLAG: Clear the DCMI pending flags.
      (+) __HAL_DCMI_ENABLE_IT: Enable the specified DCMI interrupts.
      (+) __HAL_DCMI_DISABLE_IT: Disable the specified DCMI interrupts.
      (+) __HAL_DCMI_GET_IT_SOURCE: Check whether the specified DCMI interrupt
  has occurred or not.

     [..]
       (@) You can refer to the DCMI HAL driver header file for more useful
  macros

    *** Callback registration ***
    =============================

    The compilation define USE_HAL_DCMI_REGISTER_CALLBACKS when set to 1
    allows the user to configure dynamically the driver callbacks.
    Use functions HAL_DCMI_RegisterCallback() to register a user callback.

    Function HAL_DCMI_RegisterCallback() allows to register following callbacks:
      (+) FrameEventCallback : callback for DCMI Frame Event.
      (+) VsyncRisEventCallback : callback for DCMI Vsync Event.
      (+) LineRisEventCallback  : callback for DCMI Line Event.
      (+) ErrorCallback      : callback for DCMI error detection.
      (+) MspInitCallback    : callback for DCMI MspInit.
      (+) MspDeInitCallback  : callback for DCMI MspDeInit.
    This function takes as parameters the HAL peripheral handle, the Callback ID
    and a pointer to the user callback function.

    Use function HAL_DCMI_UnRegisterCallback() to reset a callback to the
  default weak (overridden) function. HAL_DCMI_UnRegisterCallback() takes as
  parameters the HAL peripheral handle, and the callback ID. This function
  allows to reset following callbacks:
      (+) FrameEventCallback : callback for DCMI Frame Event.
      (+) VsyncRisEventCallback : callback for DCMI Vsync Event.
      (+) LineRisEventCallback  : callback for DCMI Line Event.
      (+) ErrorCallback      : callback for DCMI error.
      (+) MspInitCallback    : callback for DCMI MspInit.
      (+) MspDeInitCallback  : callback for DCMI MspDeInit.

    By default, after the HAL_DCMI_Init and if the state is HAL_DCMI_STATE_RESET
    all callbacks are reset to the corresponding legacy weak (overridden)
  functions: examples FrameEventCallback(), HAL_DCMI_ErrorCallback(). Exception
  done for MspInit and MspDeInit callbacks that are respectively reset to the
  legacy weak (overridden) functions in the HAL_DCMI_Init and HAL_DCMI_DeInit
  only when these callbacks are null (not registered beforehand). If not,
  MspInit or MspDeInit are not null, the HAL_DCMI_Init and HAL_DCMI_DeInit keep
  and use the user MspInit/MspDeInit callbacks (registered beforehand).

    Callbacks can be registered/unregistered in READY state only.
    Exception done for MspInit/MspDeInit callbacks that can be
  registered/unregistered in READY or RESET state, thus registered (user)
  MspInit/DeInit callbacks can be used during the Init/DeInit. In that case
  first register the MspInit/MspDeInit user callbacks using
  HAL_DCMI_RegisterCallback before calling HAL_DCMI_DeInit or HAL_DCMI_Init
  function.

    When the compilation define USE_HAL_DCMI_REGISTER_CALLBACKS is set to 0 or
    not defined, the callback registering feature is not available
    and weak (overridden) callbacks are used.

  @endverbatim
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "py32h8xx_hal.h"

#include <stdint.h>
#include <string.h>

#ifdef HAL_DCMI_MODULE_ENABLED

#if defined(DCMI)

/** @addtogroup PY32H859_HAL_Driver
 * @{
 */
/** @defgroup DCMI DCMI
 * @brief DCMI HAL module driver
 * @{
 */

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/** @defgroup DCMI_Private_Constants DCMI Private Constants
 * @{
 */

/** @defgroup DCMI_Stop_TimeOut DCMI Stop Time Out
 * @{
 */
#define HAL_DCMI_HW_SYNC_TO_VALUE ((uint32_t)1000) /* Set timeout to 1s  */
#define HAL_DCMI_SW_SYNC_TO_VALUE ((uint32_t)255) /* Set timeout to 1s  */
/**
 * @}
 */

/**
 * @}
 */
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
static void DCMI_ErrorCallbackDispatch(DCMI_HandleTypeDef *hdcmi);
static void DCMI_FrameEventCallbackDispatch(DCMI_HandleTypeDef *hdcmi);
static void DCMI_LineRisEventCallbackDispatch(DCMI_HandleTypeDef *hdcmi);
static void DCMI_VsyncRisEventCallbackDispatch(DCMI_HandleTypeDef *hdcmi);
static HAL_StatusTypeDef DCMI_GetYuv422PixelFormatBits(uint8_t sns_cf_cod, uint32_t *pixel_format);
static HAL_StatusTypeDef __DCMI_LowLevel_Init(DCMI_HandleTypeDef *hdcmi);

/** @addtogroup DCMI_Private_Functions DCMI Private Functions
 * @{
 */

/**
 * @}
 */
/* Exported functions --------------------------------------------------------*/

/** @defgroup DCMI_Exported_Functions DCMI Exported Functions
 * @{
 */

/** @defgroup DCMI_Exported_Functions_Group1 Initialization and Configuration
functions
  *  @brief   Initialization and Configuration functions
  *
@verbatim
 ===============================================================================
                ##### Initialization and Configuration functions #####
 ===============================================================================
    [..]  This section provides functions allowing to:
      (+) Initialize and configure the DCMI
      (+) De-initialize the DCMI

@endverbatim
  * @{
  */

/**
 * @brief  Initialize the DCMI common registers
 * @param  hdcmi pointer to a @ref DCMI_HandleTypeDef structure.
 * @retval None
 */
static void __DCMI_Common_Init(const DCMI_HandleTypeDef *hdcmi) 
{
  CLEAR_REG(hdcmi->Instance->CR);
  SET_BIT(hdcmi->Instance->CR, DCMI_CTRL_DMA_SOFT_RESET_ENABLE); // DMA soft reset

  SET_BIT(hdcmi->Instance->CR, DCMI_CTRL_PIXEL_CLK_IN_ENABLE | 
                                DCMI_CTRL_DMA_RD_RESET_ENABLE | DCMI_CTRL_DMA_WR_RESET_ENABLE |
                                DCMI_CTRL_AXI_8BIT_SWAP_ENABLE); // DMA write/read reset release

  if (hdcmi->dma_ch0_en == DCMI_VALUE_ENABLE)
 {
    SET_BIT(hdcmi->Instance->CR, DCMI_CTRL_DMA_Y_MODULE_ENABLE);
 }

  if (hdcmi->dma_ch1_en == DCMI_VALUE_ENABLE)
 {
    SET_BIT(hdcmi->Instance->CR, DCMI_CTRL_DMA_UV_MODULE_ENABLE);
 }

  // SET_BIT(hdcmi->Instance->CR, DCMI_CTRL_VSYNC_HSYNC_OUTPUT_ENABLE);// Sync output

  SET_BIT(hdcmi->Instance->CR, DCMI_CTRL_AUTO_FLUSH_ENABLE | 
                                               (hdcmi->Init.VSPolarity | hdcmi->Init.HSPolarity |
                                                hdcmi->Init.PCKPolarity));
}

/**
 * @brief  Configure software synchronization mode.
 * @param  hdcmi pointer to a @ref DCMI_HandleTypeDef structure.
 * @param  soft_sync pointer to a @ref DCMI_SwSyncTypeDef structure.
 * @retval None
 */
static void __DCMI_SoftwareSyncEnable(DCMI_HandleTypeDef *hdcmi,
                                      const DCMI_SwSyncTypeDef *soft_sync)
{
  CLEAR_REG(hdcmi->Instance->SCCR);

  // 1. config soft sync code and timeout
  WRITE_REG(hdcmi->Instance->FS, soft_sync->fs_code);
  WRITE_REG(hdcmi->Instance->LS, soft_sync->ls_code);
  WRITE_REG(hdcmi->Instance->LE, soft_sync->le_code);
  WRITE_REG(hdcmi->Instance->FE, soft_sync->fe_code);

  __HAL_DCMI_CLEAR_DEC_ERR_FLAG(hdcmi); // clear sync error
  WRITE_REG(hdcmi->Instance->SCCR, ((soft_sync->to & 0xFF) << DCMI_SCCR_SYNCCNT_Pos)); // clear Jpeg_en bit

  // 2. start soft sync
  SET_BIT(hdcmi->Instance->SCCR, DCMI_SCCR_SWSYNCEN); // Soft_sync_en = 1

  // SET_BIT(hdcmi->Instance->CR, DCMI_CTRL_EMB_MODE);

  // 3. config done
  // __HAL_DCMI_CAPTURE_START(hdcmi);
}

/**
 * @brief  Configure JPEG mode.
 * @param  hdcmi pointer to a @ref DCMI_HandleTypeDef structure.
 * @param  jpeg_cfg pointer to a @ref DCMI_JpegCfgTypeDef structure.
 * @retval None
 */
static void __DCMI_JpegModeEnable(DCMI_HandleTypeDef *hdcmi,
                                  const DCMI_JpegCfgTypeDef *jpeg_cfg)
{
  CLEAR_REG(hdcmi->Instance->SCCR);

  // 1. set JPEG sync code and timeout
  WRITE_REG(hdcmi->Instance->FS, jpeg_cfg->soi_code);
  WRITE_REG(hdcmi->Instance->FE, jpeg_cfg->eoi_code);

  __HAL_DCMI_CLEAR_DEC_ERR_FLAG(hdcmi); // clear sync error
  WRITE_REG(hdcmi->Instance->SCCR, ((jpeg_cfg->to & 0xFFU) << DCMI_SCCR_SYNCCNT_Pos));

  // 2. set JPEG Mode
  if (jpeg_cfg->mode == DCMI_JPEG_MODE_0)
  {
    SET_BIT(hdcmi->Instance->SCCR, DCMI_SCCR_JPEGMODE_0);
  }
  else if (jpeg_cfg->mode == DCMI_JPEG_MODE_1)
  {
    SET_BIT(hdcmi->Instance->SCCR, DCMI_SCCR_JPEGMODE_1);
  }
  else if (jpeg_cfg->mode == DCMI_JPEG_MODE_VALID) // valid mode
  {  
    CLEAR_BIT(hdcmi->Instance->SCCR, DCMI_SCCR_JPEGMODE);
  }
  
  // 3. start JPEG mode
  SET_BIT(hdcmi->Instance->SCCR, DCMI_SCCR_JPEGEN); // Jpeg_en = 1

  SET_BIT(hdcmi->Instance->XCR, DCMI_EXTRAS_CTL_JPEG_DAT_SEL_ENABLE);
  
  // 4. config done
  // __HAL_DCMI_CAPTURE_START(hdcmi);
}

/**
 * @brief  Fill DCMI handle with a default configuration.
 * @param  hdcmi pointer to a @ref DCMI_HandleTypeDef structure.
 * @param  win pointer to a @ref DCMI_WindowCfg structure.
 * @param  y0 frame 0 base address.
 * @param  y1 frame 1 base address.
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DCMI_Get_Default_Configuration(DCMI_HandleTypeDef *hdcmi,
                                                     DCMI_WindowCfg* win,
                                                     uint32_t y0,
                                                     uint32_t y1)
{
  if ((hdcmi == NULL) || (win == NULL) || (win->h_active == 0U) || (win->v_active == 0U))
    return HAL_ERROR;

  memset(hdcmi, 0, sizeof(DCMI_HandleTypeDef));

  // initialize DCMI instance
  hdcmi->Instance = DCMI;

  hdcmi->Init.PCKPolarity = DCMI_PCKPOLARITY_RISING /* LL_DVP_PIXCK_POLARITY_RSIING */;
  hdcmi->Init.VSPolarity = DCMI_VSPOLARITY_HIGH /* LL_DVP_VSYNC_POLARITY_LOW */;
  hdcmi->Init.HSPolarity = DCMI_HSPOLARITY_HIGH /* LL_DVP_HSYNC_POLARITY_LOW */;
  hdcmi->Init.SynchroMode = DCMI_SyncMode_Hardware;

  hdcmi->in_fmt = DCMI_INPUT_FORMAT_YUYV422;
  hdcmi->pix_fmt = DCMI_INPUT_FORMAT_YUV422_YUYV;
  hdcmi->pix_width = DCMI_INPUT_DATA_WIDTH_8;
  hdcmi->interl_planar = DCMI_VALUE_DISABLE;
  hdcmi->yuv422_420 = DCMI_VALUE_ENABLE;

  hdcmi->dma_ch0_en = DCMI_VALUE_ENABLE;
  hdcmi->dma_ch1_en = DCMI_VALUE_DISABLE;

  hdcmi->Init.crop_cfg.crop_en = DCMI_VALUE_DISABLE;

  // dt->out_fmt = DVP_OUT_FORMAT;
  switch (hdcmi->in_fmt) 
  {
  case DCMI_INPUT_FORMAT_RGB565:
    hdcmi->out_fmt = DCMI_OUTPUT_FORMAT_RGB565;
    break;
  case DCMI_INPUT_FORMAT_JPEG:
    hdcmi->out_fmt = DCMI_OUTPUT_FORMAT_JPEG;
    hdcmi->Init.crop_cfg.crop_en = 0;
    hdcmi->Init.SynchroMode = DCMI_SyncMode_Jpeg;
    break;
  case DCMI_INPUT_FORMAT_YUYV422:
    hdcmi->out_fmt = (hdcmi->interl_planar == 0)
                         ? DCMI_OUTPUT_FORMAT_YUYV422
                         : ((hdcmi->yuv422_420 == 1) ? DCMI_OUTPUT_FORMAT_YUV420SP
                                                     : DCMI_OUTPUT_FORMAT_YUV422SP);
    break;
  case DCMI_INPUT_FORMAT_RAW:
    hdcmi->out_fmt = DCMI_OUTPUT_FORMAT_RAW;
    break;
  // case DCMI_INPUT_FORMAT_YUV420:
    /* Not test so far */
    // hdcmi->out_fmt = DCMI_OUTPUT_FORMAT_YUV420SP;
    // break;
  default:
    return HAL_ERROR;
  }


  if (hdcmi->Init.crop_cfg.crop_en == 1) {

    hdcmi->Init.crop_cfg.v_start = win->v_start;
    hdcmi->Init.crop_cfg.v_active = win->v_active;
    hdcmi->Init.crop_cfg.v_total = win->v_total;

    hdcmi->Init.crop_cfg.h_start = win->h_start;
    hdcmi->Init.crop_cfg.h_active = win->h_active;
    hdcmi->Init.crop_cfg.h_total = win->h_total; //
  } else {

    hdcmi->Init.crop_cfg.v_start = 0;
    hdcmi->Init.crop_cfg.v_active = win->v_active - 1;
    hdcmi->Init.crop_cfg.v_total = 0;

    hdcmi->Init.crop_cfg.h_start = 0;
    hdcmi->Init.crop_cfg.h_active = win->h_active - 1;
    hdcmi->Init.crop_cfg.h_total = 0;
  }

  uint32_t sz = 0;
  if((hdcmi->out_fmt == DCMI_OUTPUT_FORMAT_YUV420SP) || (hdcmi->out_fmt == DCMI_OUTPUT_FORMAT_YUV422SP)) 
  {
    hdcmi->dma_ch1_en = DCMI_VALUE_ENABLE;
    sz = (hdcmi->Init.crop_cfg.h_active + 1) * (hdcmi->Init.crop_cfg.v_active + 1);
  }

  hdcmi->frm0_y = y0;
  hdcmi->frm0_uv = y0 + sz;
  hdcmi->frm1_y = y1;
  hdcmi->frm1_uv = y1 + sz;
  // printf("Y0[%x], UV0[%x], Y1[%x], UV1[%x]\r\n", hdcmi->frm0_y, hdcmi->frm0_uv, hdcmi->frm1_y, hdcmi->frm1_uv);

  return HAL_OK;
}

static void DCMI_ErrorCallbackDispatch(DCMI_HandleTypeDef *hdcmi)
{
#if (USE_HAL_DCMI_REGISTER_CALLBACKS == 1)
  if (hdcmi->ErrorCallback != NULL)
  {
    hdcmi->ErrorCallback(hdcmi);
  }
#else
  HAL_DCMI_ErrorCallback(hdcmi);
#endif /* USE_HAL_DCMI_REGISTER_CALLBACKS */
}

static void DCMI_FrameEventCallbackDispatch(DCMI_HandleTypeDef *hdcmi)
{
#if (USE_HAL_DCMI_REGISTER_CALLBACKS == 1)
  if (hdcmi->FrameEventCallback != NULL)
  {
    hdcmi->FrameEventCallback(hdcmi);
  }
#else
  HAL_DCMI_FrameEventCallback(hdcmi);
#endif /* USE_HAL_DCMI_REGISTER_CALLBACKS */
}

static void DCMI_LineRisEventCallbackDispatch(DCMI_HandleTypeDef *hdcmi)
{
#if (USE_HAL_DCMI_REGISTER_CALLBACKS == 1)
  if (hdcmi->LineRisEventCallback != NULL)
  {
    hdcmi->LineRisEventCallback(hdcmi);
  }
#else
  HAL_DCMI_LineRisEventCallback(hdcmi);
#endif /* USE_HAL_DCMI_REGISTER_CALLBACKS */
}

static void DCMI_VsyncRisEventCallbackDispatch(DCMI_HandleTypeDef *hdcmi)
{
#if (USE_HAL_DCMI_REGISTER_CALLBACKS == 1)
  if (hdcmi->VsyncRisEventCallback != NULL)
  {
    hdcmi->VsyncRisEventCallback(hdcmi);
  }
#else
  HAL_DCMI_VsyncRisEventCallback(hdcmi);
#endif /* USE_HAL_DCMI_REGISTER_CALLBACKS */
}

static HAL_StatusTypeDef DCMI_GetYuv422PixelFormatBits(uint8_t sns_cf_cod, uint32_t *pixel_format)
{
  if (pixel_format == NULL)
  {
    return HAL_ERROR;
  }

  switch (sns_cf_cod)
  {
    case DCMI_INPUT_FORMAT_YUV422_YUYV:
      *pixel_format = DCMI_SENSOR_PIXEL_FORMAT_YUV422_YUYV;
      break;

    case DCMI_INPUT_FORMAT_YUV422_YVYU:
      *pixel_format = DCMI_SENSOR_PIXEL_FORMAT_YUV422_YVYU;
      break;

    case DCMI_INPUT_FORMAT_YUV422_UYVY:
      *pixel_format = DCMI_SENSOR_PIXEL_FORMAT_YUV422_UYVY;
      break;

    case DCMI_INPUT_FORMAT_YUV422_VYUY:
      *pixel_format = DCMI_SENSOR_PIXEL_FORMAT_YUV422_VYUY;
      break;

    default:
      return HAL_ERROR;
  }

  return HAL_OK;
}

/**
 * @brief  Build PIXFMTCR register value from input/output format settings.
 * @param  hdcmi pointer to a @ref DCMI_HandleTypeDef structure.
 * @param  sns_cf sensor input format.
 * @param  sns_cf_cod sensor pixel format coding.
 * @param  out_fmt DCMI output format.
 * @retval PIXFMTCR register value.
 */
static uint32_t _DCMI_Get_Configure_From_Pixel_Format(DCMI_HandleTypeDef *hdcmi, 
                                                        DCMI_Input_Format_e sns_cf, 
                                                        uint8_t sns_cf_cod, 
                                                        DCMI_Output_Format_e out_fmt) 
{
  uint32_t reg_value;
  uint32_t cfg_value;
  uint32_t yuv422_pixel_format = 0;

  DCMI_JpegCfgTypeDef jpeg_cfg;
  
  /* read register value, clear configure bits associated with pixel format */
  reg_value = READ_REG(hdcmi->Instance->PIXFMTCR);
  CLEAR_BIT(reg_value, DCMI_DATA_MODE_YUV | 
            DCMI_SENSOR_INPUT_FORMAT_YUYV420 | DCMI_SENSOR_PIXEL_FORMAT_MASK | 
            DCMI_FRAME_OUTPUT_FORMAT_YUV420SP);
  
  cfg_value = 0;
  switch (sns_cf) 
  {
  case DCMI_INPUT_FORMAT_RAW:
  case DCMI_INPUT_FORMAT_RGB565:
    CLEAR_REG(cfg_value); // value &= ~(0x07 << 5 | DCMI_DATA_MODE_YUV);
    break;
  case DCMI_INPUT_FORMAT_YUYV422:
    if (DCMI_GetYuv422PixelFormatBits(sns_cf_cod, &yuv422_pixel_format) != HAL_OK)
    {
      break;
    }

    switch (out_fmt) 
    {
    case DCMI_OUTPUT_FORMAT_YUV420SP:
      WRITE_REG(cfg_value, DCMI_DATA_MODE_YUV |
              DCMI_SENSOR_INPUT_FORMAT_YUYV422 | yuv422_pixel_format |
              DCMI_FRAME_OUTPUT_FORMAT_YUV420SP);
      break;

    case DCMI_OUTPUT_FORMAT_YUV422SP:
      WRITE_REG(cfg_value, DCMI_DATA_MODE_YUV |
              DCMI_SENSOR_INPUT_FORMAT_YUYV422 | yuv422_pixel_format |
              DCMI_FRAME_OUTPUT_FORMAT_YUV422SP);
      break;

    case DCMI_OUTPUT_FORMAT_YUYV422: //
      WRITE_REG(cfg_value, DCMI_DATA_MODE_BYPASS |
              DCMI_SENSOR_INPUT_FORMAT_YUYV422 | yuv422_pixel_format);

      if (sns_cf_cod == DCMI_INPUT_FORMAT_YUV422_YUYV)
      {
        SET_BIT(cfg_value, DCMI_FRAME_OUTPUT_SWAP_UV_ENABLE); // convert to uyvy
      }

      break;

    default:
      break;
    }
    break;
  case DCMI_INPUT_FORMAT_JPEG:
    jpeg_cfg.mode = DCMI_JPEG_MODE_VALID;
    jpeg_cfg.soi_code = DCMI_SYNC_CODE_JPEG_SOI;
    jpeg_cfg.eoi_code = DCMI_SYNC_CODE_JPEG_EOI;
    jpeg_cfg.to = HAL_DCMI_SW_SYNC_TO_VALUE;
    __DCMI_JpegModeEnable(hdcmi, &jpeg_cfg);
    break;
  // case DCMI_INPUT_FORMAT_YUV420:
  //     break;
  }
  SET_BIT(reg_value, cfg_value);

  return reg_value;
}

static uint32_t _DCMI_Configure_Image_Size(DCMI_HandleTypeDef *dt, uint32_t cf)
{
  // uint32_t value;
  
  (void)cf;

  uint32_t crop_en = dt->Init.crop_cfg.crop_en;
  DCMI_WindowCfg *win_cfg = &(dt->Init.crop_cfg);

  /* Check the parameters */
  // assert_param(IS_DCMI_WINDOW_COORDINATE(X0));
  // assert_param(IS_DCMI_WINDOW_HEIGHT(Y0));
  // assert_param(IS_DCMI_WINDOW_COORDINATE(XSize));
  // assert_param(IS_DCMI_WINDOW_COORDINATE(YSize));

  switch (dt->out_fmt) {
  case DCMI_OUTPUT_FORMAT_YUV422SP:
  case DCMI_OUTPUT_FORMAT_YUV420SP:
    WRITE_REG(dt->Instance->CWSIZE,((win_cfg->h_active << 1 | 1) << 16) | (win_cfg->v_active)); // active
    WRITE_REG(dt->Instance->LCR,((win_cfg->h_active + 1) << 16) | ((win_cfg->h_active + 1))); // UV | Y
    if (crop_en) {
      WRITE_REG(dt->Instance->CWSTART, ((win_cfg->h_start) << 17) | (win_cfg->v_start)); // start
      WRITE_REG(dt->Instance->CWTOTAL, ((win_cfg->h_total + 1) << 17) | (win_cfg->v_total + 1)); // total

      (win_cfg->v_start == 0) ? (SET_BIT(dt->Instance->XCR, DCMI_EXTRAS_CTL_VEND_PLUS_ENABLE)) 
                                : (CLEAR_BIT(dt->Instance->XCR, DCMI_EXTRAS_CTL_VEND_PLUS_ENABLE));
    }
    break;
  case DCMI_OUTPUT_FORMAT_RGB565:
  case DCMI_OUTPUT_FORMAT_YUYV422:
    // rgb mode rgb data
#ifdef LOSS_DATA_BK
    SET_BIT(dt->Instance->XCR, DCMI_EXTRAS_CTL_CODE_LOSS_DATA_ENABLE);
#endif

#ifdef DELAY_ONE_CLK
    SET_BIT(dt->Instance->XCR, DCMI_EXTRAS_CTL_DELAY_ONE_CLOCK_ENABLE);
#endif
    if (crop_en == 0) {
      WRITE_REG(dt->Instance->CWSIZE, (win_cfg->h_active << 16) | (win_cfg->v_active << 1 | 1));
      WRITE_REG(dt->Instance->LCR, ((win_cfg->h_active + 1) << 16) | (win_cfg->h_active + 1));
    } else {
      // CLEAR_BIT(DVP->XCR, DVP_EXTRAS_CTL_CODE_VERSION_NEW_CODE);

      WRITE_REG(dt->Instance->CWSIZE, ((win_cfg->h_active << 1 | 1) << 16) | (win_cfg->v_active)); // active
      WRITE_REG(dt->Instance->LCR, ((win_cfg->h_active + 1) << 16) | ((win_cfg->h_active + 1) << 1)); // UV | Y

      WRITE_REG(dt->Instance->CWSTART, (((win_cfg->h_start << 1) | 0) << 16) | (win_cfg->v_start)); // start
      // WRITE_REG(DVP->CWTOTAL, ((win_cfg->h_total + 1) << 17) | (win_cfg->v_total + 1)); // total
      WRITE_REG(dt->Instance->CWTOTAL,((0xFFFF) << 16) | (0xFFFF)); // total

      (win_cfg->v_start == 0) ? (SET_BIT(dt->Instance->XCR, DCMI_EXTRAS_CTL_VEND_PLUS_ENABLE)) 
                                : (CLEAR_BIT(dt->Instance->XCR, DCMI_EXTRAS_CTL_VEND_PLUS_ENABLE));
    }
    break;
  case DCMI_OUTPUT_FORMAT_RAW:
    if (crop_en == 0) {
      WRITE_REG(dt->Instance->CWSIZE,(win_cfg->h_active << 16) | (win_cfg->v_active));
      WRITE_REG(dt->Instance->LCR, ((win_cfg->h_active + 1) << 16) | (win_cfg->h_active + 1));
    } else {

      WRITE_REG(dt->Instance->CWSIZE, ((win_cfg->h_active) << 16) | (win_cfg->v_active + 1));
      WRITE_REG(dt->Instance->LCR,((win_cfg->h_active + 1) << 16) | (win_cfg->h_active + 1)); // UV | Y
      WRITE_REG(dt->Instance->CWSTART, (win_cfg->h_start << 16) | (win_cfg->v_start)); // start
      WRITE_REG(dt->Instance->CWTOTAL, (win_cfg->h_total << 16) | (win_cfg->v_total)); // total

      (win_cfg->v_start == 0) ? (SET_BIT(dt->Instance->XCR, DCMI_EXTRAS_CTL_VEND_PLUS_ENABLE)) 
                                : (CLEAR_BIT(dt->Instance->XCR, DCMI_EXTRAS_CTL_VEND_PLUS_ENABLE));
    }
    break;
  case DCMI_OUTPUT_FORMAT_JPEG:
    return 0;
  default:
    return -1;
  }

  if (crop_en) 
 {
    SET_BIT(dt->Instance->CR, DCMI_OUTPUT_CROP_ENABLE);// videoin_win_cfg_done set

    CLEAR_BIT(dt->Instance->PIXFMTCR, DCMI_PIXEL_FORMAT_WIN_CTRL_MASK);
    SET_BIT(dt->Instance->PIXFMTCR, DCMI_PIXEL_FORMAT_WIN_CTRL_VVALID_HSYNC);
  }

  return 0;
}

/**
 * @brief  Initialize DCMI registers according to handle configuration.
 * @param  hdcmi pointer to a @ref DCMI_HandleTypeDef structure.
 * @retval HAL status
 */
static HAL_StatusTypeDef __DCMI_LowLevel_Init(DCMI_HandleTypeDef *hdcmi)
{
  if (hdcmi == NULL)
  {
    return HAL_ERROR;
  }

  uint32_t value;
  __DCMI_Common_Init(hdcmi);

  // 2. pixel format setting
  CLEAR_REG(hdcmi->Instance->SCCR);
  WRITE_REG(hdcmi->Instance->XCR, DCMI_EXTRAS_CTL_CODE_VERSION_NEW_CODE);
  WRITE_REG(hdcmi->Instance->PIXFMTCR, _DCMI_Get_Configure_From_Pixel_Format(hdcmi, hdcmi->in_fmt, hdcmi->pix_fmt, hdcmi->out_fmt));

  value = READ_REG(hdcmi->Instance->PIXFMTCR);
  CLEAR_BIT(value, DCMI_INPUT_DATA_LENGTH_MASK | DCMI_INPUT_DATA_MAPPING_MASK);
  
  if (hdcmi->pix_width == DCMI_INPUT_DATA_WIDTH_8)
  {
    SET_BIT(value, DCMI_INPUT_DATA_LENGTH_8B | DCMI_INPUT_DATA_MAPPING_8B);
  }
  else if (hdcmi->pix_width == DCMI_INPUT_DATA_WIDTH_10)
  {
    SET_BIT(value,DCMI_INPUT_DATA_LENGTH_10B | DCMI_INPUT_DATA_MAPPING_10B);
  }
  else if (hdcmi->pix_width == DCMI_INPUT_DATA_WIDTH_12)
  {
    SET_BIT(value, DCMI_INPUT_DATA_LENGTH_12B | DCMI_INPUT_DATA_MAPPING_12B);
  }
  
  WRITE_REG(hdcmi->Instance->PIXFMTCR, value);
  if (_DCMI_Configure_Image_Size(hdcmi, hdcmi->pix_fmt) != 0U)
  {
    return HAL_ERROR;
  }

  // SET_BIT(hdcmi->Instance->PIXFMTCR, DCMI_PIXEL_FORMAT_WIN_CTRL_VVALID_HSYNC);   // vertical valid/horizontal sync


  WRITE_REG(hdcmi->Instance->IER, DCMI_INTERRUPT_OUTPUT_POLARITY_HIGH); // IT pol: high && mask all

  // 4. DMA buffer setting
  WRITE_REG(hdcmi->Instance->DMAC0BAR0,hdcmi->frm0_y);
  WRITE_REG(hdcmi->Instance->DMAC0BAR1,hdcmi->frm1_y);
  WRITE_REG(hdcmi->Instance->DMAC1BAR0,hdcmi->frm0_uv);
  WRITE_REG(hdcmi->Instance->DMAC1BAR1,hdcmi->frm1_uv);

  // WRITE_REG(hdcmi->Instance->XCR, DVP_EXTRAS_CTL_CODE_VERSION_NEW_CODE);

  WRITE_REG(hdcmi->Instance->DAMCR, 0x0);
  WRITE_REG(hdcmi->Instance->DWCR, 0x01010101);
  WRITE_REG(hdcmi->Instance->DPCR, 0x01234567);
  WRITE_REG(hdcmi->Instance->DMAID, 0x76543210);

  // 5. setting done 
  //__HAL_DCMI_CAPTURE_START(hdcmi); // videoin_cfg_done set

  return HAL_OK;
}

/**
 * @brief  Initializes the DCMI according to the specified
 *         parameters in the DCMI_InitTypeDef and create the associated handle.
 * @param  hdcmi pointer to a DCMI_HandleTypeDef structure that contains
 *                the configuration information for DCMI.
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DCMI_Init(DCMI_HandleTypeDef *hdcmi)
{
  /* Check the DCMI peripheral state */
  if (hdcmi == NULL) {
    return HAL_ERROR;
  }

  /* Check function parameters */
  assert_param(IS_DCMI_ALL_INSTANCE(hdcmi->Instance));
  assert_param(IS_DCMI_SYNCHRO(hdcmi->Init.SynchroMode));
  assert_param(IS_DCMI_PCKPOLARITY(hdcmi->Init.PCKPolarity));
  assert_param(IS_DCMI_VSPOLARITY(hdcmi->Init.VSPolarity));
  assert_param(IS_DCMI_HSPOLARITY(hdcmi->Init.HSPolarity));

  // assert_param(IS_DCMI_EXTENDED_DATA(hdcmi->Init.ExtendedDataMode));
  // assert_param(IS_DCMI_MODE_JPEG(hdcmi->Init.JPEGMode));

  if (hdcmi->State == HAL_DCMI_STATE_RESET) {
    hdcmi->Lock = HAL_UNLOCKED;

    /* Init the DCMI Callback settings */
#if (USE_HAL_DCMI_REGISTER_CALLBACKS == 1)
    /* Reset callback pointers to the weak predefined callbacks */
    hdcmi->FrameEventCallback =     HAL_DCMI_FrameEventCallback; /* Legacy weak FrameEventCallback  */
    hdcmi->VsyncRisEventCallback =  HAL_DCMI_VsyncRisEventCallback; /* Legacy weak VsyncRisEventCallback  */
    hdcmi->LineRisEventCallback =   HAL_DCMI_LineRisEventCallback; /* Legacy weak LineRisEventCallback   */
    hdcmi->ErrorCallback =           HAL_DCMI_ErrorCallback; /* Legacy weak ErrorCallback       */

    if (hdcmi->MspInitCallback == NULL) 
    {
      /* Legacy weak MspInit Callback        */
      hdcmi->MspInitCallback = HAL_DCMI_MspInit;
    }
    /* Initialize the low level hardware (MSP) */
    hdcmi->MspInitCallback(hdcmi);
#else
    /* Init the low level hardware : GPIO, CLOCK, NVIC and DMA */
    HAL_DCMI_MspInit(hdcmi);
#endif /* (USE_HAL_DCMI_REGISTER_CALLBACKS) */
  }

  /* Change the DCMI state */
  hdcmi->State = HAL_DCMI_STATE_BUSY;

  // HAL_DCMI_Get_Default_Configuration(hdcmi, win, y0, y1);
  // DCMI_Update_Output_Buffer(hdcmi, y0, uv0, y1, uv1);


  /* Enable the Line, Vsync, Error and Overrun interrupts */
  // __HAL_DCMI_ENABLE_IT(hdcmi, DCMI_IT_LINE | DCMI_IT_VSYNC | DCMI_IT_ERR | DCMI_IT_OVR);

  if (__DCMI_LowLevel_Init(hdcmi) != HAL_OK)
  {
    hdcmi->ErrorCode |= HAL_DCMI_ERROR_SYNC;
    hdcmi->State = HAL_DCMI_STATE_ERROR;
    return HAL_ERROR;
  }

  /* Update error code */
  hdcmi->ErrorCode = HAL_DCMI_ERROR_NONE;

  /* Initialize the DCMI state*/
  hdcmi->State = HAL_DCMI_STATE_READY;

  return HAL_OK;
}

/**
 * @brief  Deinitializes the DCMI peripheral registers to their default reset
 *         values.
 * @param  hdcmi pointer to a DCMI_HandleTypeDef structure that contains
 *                the configuration information for DCMI.
 * @retval HAL status
 */

HAL_StatusTypeDef HAL_DCMI_DeInit(DCMI_HandleTypeDef *hdcmi) 
{
  if (hdcmi == NULL)
  {
    return HAL_ERROR;
  }

#if (USE_HAL_DCMI_REGISTER_CALLBACKS == 1)
  if (hdcmi->MspDeInitCallback == NULL) 
  {
    hdcmi->MspDeInitCallback = HAL_DCMI_MspDeInit;
  }
  /* De-Initialize the low level hardware (MSP) */
  hdcmi->MspDeInitCallback(hdcmi);
#else
  /* DeInit the low level hardware: GPIO, CLOCK, NVIC and DMA */
  HAL_DCMI_MspDeInit(hdcmi);
#endif /* (USE_HAL_DCMI_REGISTER_CALLBACKS) */

  /* Update error code */
  hdcmi->ErrorCode = HAL_DCMI_ERROR_NONE;

  /* Initialize the DCMI state*/
  hdcmi->State = HAL_DCMI_STATE_RESET;

  /* Release Lock */
  __HAL_UNLOCK(hdcmi);

  return HAL_OK;
}

/**
 * @brief  Initializes the DCMI MSP.
 * @param  hdcmi pointer to a DCMI_HandleTypeDef structure that contains
 *                the configuration information for DCMI.
 * @retval None
 */
__weak void HAL_DCMI_MspInit(DCMI_HandleTypeDef *hdcmi) {
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hdcmi);

  /* NOTE : This function Should not be modified, when the callback is needed,
            the HAL_DCMI_MspInit could be implemented in the user file
   */
}

/**
 * @brief  DeInitializes the DCMI MSP.
 * @param  hdcmi pointer to a DCMI_HandleTypeDef structure that contains
 *                the configuration information for DCMI.
 * @retval None
 */
__weak void HAL_DCMI_MspDeInit(DCMI_HandleTypeDef *hdcmi) {
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hdcmi);

  /* NOTE : This function Should not be modified, when the callback is needed,
            the HAL_DCMI_MspDeInit could be implemented in the user file
   */
}

/**
 * @}
 */
/** @defgroup DCMI_Exported_Functions_Group2 IO operation functions
  *  @brief   IO operation functions
  *
@verbatim
 ===============================================================================
                      #####  IO operation functions  #####
 ===============================================================================
    [..]  This section provides functions allowing to:
      (+) Configure destination address and data length and
          Enables DCMI DMA request and enables DCMI capture
      (+) Stop the DCMI capture.
      (+) Handles DCMI interrupt request.

@endverbatim
  * @{
  */

static HAL_StatusTypeDef __DCMI_Config_IT(DCMI_HandleTypeDef *hdcmi) {

  uint32_t value = 0;
  uint32_t dpcr;
  uint8_t ch0_pri;
  uint8_t ch1_pri;

  if (hdcmi == NULL)
  {
    return HAL_ERROR;
  }

  // according to configuration at initialization, decide which interrupt
  // occurred
  // hdcmi->Instance->IER |= 0xC001;
  NVIC_EnableIRQ(DCMI_IRQn);

  // disable all interrupt && clear all interrupt
  __HAL_DCMI_ENABLE_IT(hdcmi, DCMI_IT_MASK_ALL);
  __HAL_DCMI_CLEAR_FLAG(hdcmi, DCMI_IT_CLEAR_ALL);
  __HAL_DCMI_CLEAR_DEC_ERR_FLAG(hdcmi);

  /* enable the interrupt according to the mode && dma_chx_en */
  if (hdcmi->Init.SynchroMode == DCMI_SyncMode_Hardware /*hw sync */) 
  {
    if (hdcmi->dma_ch1_en == DCMI_VALUE_ENABLE) 
    {
      /* Ensure ch0 has no lower priority than ch1 for frame synchronization. */
      dpcr = READ_REG(hdcmi->Instance->DPCR);
      ch0_pri = (uint8_t)(dpcr & 0x0FU);
      ch1_pri = (uint8_t)((dpcr >> 4) & 0x0FU);

      if (ch1_pri > ch0_pri)
      {
        dpcr = (dpcr & ~0xFFU) | ((uint32_t)ch0_pri << 4) | (uint32_t)ch1_pri;
        WRITE_REG(hdcmi->Instance->DPCR, dpcr);
      }
    }

    value = DCMI_IT_FRAME_END | DCMI_IT_OVR |
                          DCMI_IT_VSYNC_VLD | DCMI_IT_LINE_VLD;

  } 
  else if (hdcmi->Init.SynchroMode  == DCMI_SyncMode_Embedded /*sw sync */)
  {
    value = DCMI_IT_FRAME_END |
                      DCMI_IT_OVR |
                      DCMI_IT_EMB_MODE_1_ERR |
                      DCMI_IT_EMB_MODE_2_TO | DCMI_IT_EMB_MODE_2_ERR;

  } 
  else if (hdcmi->Init.SynchroMode  == DCMI_SyncMode_Jpeg /*jpeg mode */)
  {
    value = DCMI_IT_FRAME_END |
                      DCMI_IT_OVR |
                      DCMI_IT_JPEG_ERR;
  }

  SET_BIT(hdcmi->Instance->IER, value);

  return HAL_OK;
}

/**
 * @brief  Enables DCMI DMA request and enables DCMI capture
 * @param  hdcmi     pointer to a DCMI_HandleTypeDef structure that contains
 *                    the configuration information for DCMI.
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DCMI_Start_Capture(DCMI_HandleTypeDef *hdcmi) {
  HAL_StatusTypeDef status;

  if (hdcmi == NULL)
  {
    return HAL_ERROR;
  }

  /* Process Locked */
  __HAL_LOCK(hdcmi);

  if (hdcmi->State != HAL_DCMI_STATE_READY)
  {
    __HAL_UNLOCK(hdcmi);
    return HAL_BUSY;
  }

  /* Update error code */
  hdcmi->ErrorCode = HAL_DCMI_ERROR_NONE;

  /* Lock the DCMI peripheral state */
  hdcmi->State = HAL_DCMI_STATE_BUSY;

  /* Enable DCMI by setting DCMIEN bit */
  __HAL_DCMI_ENABLE(hdcmi);

  /* Reset transfer counters value */
  CLEAR_BIT(hdcmi->Instance->CR, DCMI_CR_DMAWRRST | DCMI_CR_DMARDRST);

  // Configure the Interrupt according to the input/output pixel format
  status = __DCMI_Config_IT(hdcmi);
  if (status != HAL_OK)
  {
    hdcmi->State = HAL_DCMI_STATE_READY;
    __HAL_UNLOCK(hdcmi);
    return status;
  }

  /* Enable Capture */
  __HAL_DCMI_CAPTURE_START(hdcmi);
  

  /* Release Lock */
  __HAL_UNLOCK(hdcmi);

  /* Return function status */
  return HAL_OK;
}

/**
 * @brief  Disable DCMI DMA request and Disable DCMI capture
 * @param  hdcmi pointer to a DCMI_HandleTypeDef structure that contains
 *                the configuration information for DCMI.
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DCMI_Stop(DCMI_HandleTypeDef *hdcmi) 
{
  uint32_t count = HAL_DCMI_HW_SYNC_TO_VALUE * (SystemCoreClock / 8U / 1000U);
  HAL_StatusTypeDef status = HAL_OK;

  if (hdcmi == NULL)
  {
    return HAL_ERROR;
  }

  /* Process locked */
  __HAL_LOCK(hdcmi);

  /* Lock the DCMI peripheral state */
  hdcmi->State = HAL_DCMI_STATE_BUSY;

  /* Disable Capture */
  __HAL_DCMI_CAPTURE_STOP(hdcmi);

  /* Check if the DCMI capture effectively disabled */
  do {
    count--;
    if (count == 0U) {
      /* Update error code */
      hdcmi->ErrorCode |= HAL_DCMI_ERROR_TIMEOUT;

      status = HAL_TIMEOUT;
      break;
    }
  } while (READ_BIT(hdcmi->Instance->CR, DCMI_CR_CAPTURE) != 0U);

  /* Disable the DCMI */
  __HAL_DCMI_DISABLE(hdcmi);

  /* Reset write dma handler */
  CLEAR_BIT(hdcmi->Instance->CR, DCMI_CR_DMAWRRST | DCMI_CR_DMARDRST);

  /* Change DCMI state */
  hdcmi->State = HAL_DCMI_STATE_READY;

  /* Process Unlocked */
  __HAL_UNLOCK(hdcmi);

  /* Return function status */
  return status;
}

/**
 * @brief  Suspend DCMI capture
 * @param  hdcmi pointer to a DCMI_HandleTypeDef structure that contains
 *                the configuration information for DCMI.
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DCMI_Suspend(DCMI_HandleTypeDef *hdcmi) 
{
  uint32_t count = HAL_DCMI_HW_SYNC_TO_VALUE * (SystemCoreClock / 8U / 1000U);
  HAL_StatusTypeDef status = HAL_OK;

  if (hdcmi == NULL)
  {
    return HAL_ERROR;
  }

  /* Process locked */
  __HAL_LOCK(hdcmi);

  if (hdcmi->State == HAL_DCMI_STATE_BUSY) {
    /* Change DCMI state */
    hdcmi->State = HAL_DCMI_STATE_SUSPENDED;

    /* Disable Capture */
    __HAL_DCMI_CAPTURE_STOP(hdcmi);

    /* Check if the DCMI capture effectively disabled */
    do {
      count--;
      if (count == 0U) {
        /* Update error code */
        hdcmi->ErrorCode |= HAL_DCMI_ERROR_TIMEOUT;

        /* Change DCMI state */
        hdcmi->State = HAL_DCMI_STATE_READY;

        status = HAL_TIMEOUT;
        break;
      }
    } while (READ_BIT(hdcmi->Instance->CR, DCMI_CR_CAPTURE) != 0U);
  }
  /* Process Unlocked */
  __HAL_UNLOCK(hdcmi);

  /* Return function status */
  return status;
}

/**
 * @brief  Resume DCMI capture
 * @param  hdcmi pointer to a DCMI_HandleTypeDef structure that contains
 *                the configuration information for DCMI.
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DCMI_Resume(DCMI_HandleTypeDef *hdcmi) 
{
  if (hdcmi == NULL)
  {
    return HAL_ERROR;
  }

  /* Process locked */
  __HAL_LOCK(hdcmi);

  if (hdcmi->State == HAL_DCMI_STATE_SUSPENDED) {
    /* Change DCMI state */
    hdcmi->State = HAL_DCMI_STATE_BUSY;

    /* Enable Capture */
    __HAL_DCMI_CAPTURE_START(hdcmi);
  }
  /* Process Unlocked */
  __HAL_UNLOCK(hdcmi);

  /* Return function status */
  return HAL_OK;
}

/**
 * @brief  Handles DCMI interrupt request.
 * @param  hdcmi pointer to a DCMI_HandleTypeDef structure that contains
 *                the configuration information for the DCMI.
 * @retval None
 */
void HAL_DCMI_IRQHandler(DCMI_HandleTypeDef *hdcmi) 
{
  uint32_t error_code = HAL_DCMI_ERROR_NONE;
  uint32_t isr_value;

  if (hdcmi == NULL)
  {
    return;
  }

  isr_value = READ_REG(hdcmi->Instance->ISR);
  
  /* Overflow interrupt management ********************************************/
  if ((isr_value & DCMI_IT_STA_DMACH0_PUSH_ERR) ||
      (isr_value & DCMI_IT_STA_DMACH1_PUSH_ERR))
  {
    /* Clear the Overflow flag */
    __HAL_DCMI_CLEAR_FLAG(hdcmi, DCMI_IT_CLEAR_OVR_BIT);

    error_code |= HAL_DCMI_ERROR_OVR;
  }

  /* Synchronization error interrupt management *******************************/
  if ((isr_value & DCMI_IT_STA_JPEG_ERR) &&
      (hdcmi->Init.SynchroMode == DCMI_SyncMode_Jpeg)) {
    /* Clear the Synchronization error flag */
    __HAL_DCMI_CLEAR_FLAG(hdcmi, DCMI_IT_CLEAR_JPEG_ERR_BIT);
    __HAL_DCMI_CLEAR_DEC_ERR_FLAG(hdcmi);

    error_code |= HAL_DCMI_ERROR_SYNC;
  }

  /* Synchronization error interrupt management *******************************/
  if ((isr_value & DCMI_IT_STA_SWSYNC_ERR) &&
      (hdcmi->Init.SynchroMode == DCMI_SyncMode_Embedded)) {
    /* Clear the Synchronization error flag */
    __HAL_DCMI_CLEAR_FLAG(hdcmi, DCMI_IT_CLEAR_EMB_MODE_1_ERR_BIT | DCMI_IT_CLEAR_EMB_MODE_2_ERR_BIT);
    __HAL_DCMI_CLEAR_DEC_ERR_FLAG(hdcmi);

    error_code |= HAL_DCMI_ERROR_SYNC;
  }

  if ((isr_value & DCMI_IT_STA_SWSYNC_TO) &&
      (hdcmi->Init.SynchroMode == DCMI_SyncMode_Embedded)) {
    /* Clear the Synchronization error flag */
    __HAL_DCMI_CLEAR_FLAG(hdcmi, DCMI_IT_CLEAR_EMB_MODE_2_TO_BIT);
    __HAL_DCMI_CLEAR_DEC_ERR_FLAG(hdcmi);

    error_code |= HAL_DCMI_ERROR_SYNC;
  }

  if (error_code != HAL_DCMI_ERROR_NONE)
  {
    hdcmi->ErrorCode |= error_code;
    hdcmi->State = HAL_DCMI_STATE_ERROR;
    DCMI_ErrorCallbackDispatch(hdcmi);
    return;
  }

  if ((isr_value & DCMI_IT_STA_DMACH0_FRAME_END) ||
      (isr_value & DCMI_IT_STA_DMACH1_FRAME_END)) {
    /* Clear the End of Frame flag */
    __HAL_DCMI_CLEAR_FLAG(hdcmi, DCMI_IT_CLEAR_FRAME_END_BIT);

    DCMI_FrameEventCallbackDispatch(hdcmi);
  }

  /* Line Interrupt management ************************************************/
  if (isr_value & DCMI_IT_STA_LINERI) {
    /* Clear the Line interrupt flag */
    __HAL_DCMI_CLEAR_FLAG(hdcmi, DCMI_IT_CLEAR_LINE_VLD_BIT);

    DCMI_LineRisEventCallbackDispatch(hdcmi);
  }

  /* VSYNC interrupt management ***********************************************/
  if (isr_value & DCMI_IT_STA_VSYNCRI) {
    /* Clear the VSYNC flag */
    __HAL_DCMI_CLEAR_FLAG(hdcmi, DCMI_IT_CLEAR_VSYNC_VLD_BIT);

    DCMI_VsyncRisEventCallbackDispatch(hdcmi);
  }
}

/**
 * @brief  Error DCMI callback.
 * @param  hdcmi pointer to a DCMI_HandleTypeDef structure that contains
 *                the configuration information for DCMI.
 * @retval None
 */
__weak void HAL_DCMI_ErrorCallback(DCMI_HandleTypeDef *hdcmi) {
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hdcmi);

  /* NOTE : This function Should not be modified, when the callback is needed,
            the HAL_DCMI_ErrorCallback could be implemented in the user file
   */
}

/**
 * @brief  Line Event callback.
 * @param  hdcmi pointer to a DCMI_HandleTypeDef structure that contains
 *                the configuration information for DCMI.
 * @retval None
 */
__weak void HAL_DCMI_LineRisEventCallback(DCMI_HandleTypeDef *hdcmi) {
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hdcmi);
  /* NOTE : This function Should not be modified, when the callback is needed,
            the HAL_DCMI_LineRisEventCallback could be implemented in the user
     file
   */
}

/**
 * @brief  VSYNC Event callback.
 * @param  hdcmi pointer to a DCMI_HandleTypeDef structure that contains
 *                the configuration information for DCMI.
 * @retval None
 */
__weak void HAL_DCMI_VsyncRisEventCallback(DCMI_HandleTypeDef *hdcmi) {
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hdcmi);

  /* NOTE : This function Should not be modified, when the callback is needed,
            the HAL_DCMI_VsyncRisEventCallback could be implemented in the user
     file
   */
}

/**
 * @brief  Frame Event callback.
 * @param  hdcmi pointer to a DCMI_HandleTypeDef structure that contains
 *                the configuration information for DCMI.
 * @retval None
 */
__weak void HAL_DCMI_FrameEventCallback(DCMI_HandleTypeDef *hdcmi) {
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hdcmi);

  /* NOTE : This function Should not be modified, when the callback is needed,
            the HAL_DCMI_FrameEventCallback could be implemented in the user
     file
   */
}

/**
 * @}
 */

/** @defgroup DCMI_Exported_Functions_Group3 Peripheral Control functions
  *  @brief    Peripheral Control functions
  *
@verbatim
 ===============================================================================
                    ##### Peripheral Control functions #####
 ===============================================================================
[..]  This section provides functions allowing to:
      (+) Configure the CROP feature.
      (+) Enable/Disable the CROP feature.
      (+) Set embedded synchronization delimiters unmasks.

@endverbatim
  * @{
  */

/**
 * @brief  Configure embedded synchronization delimiter unmask.
 * @param  hdcmi pointer to a DCMI_HandleTypeDef structure that contains
 *                the configuration information for DCMI.
 * @param  SyncUnmask pointer to delimiter unmask configuration.
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DCMI_ConfigSyncUnmask(DCMI_HandleTypeDef *hdcmi,
                                            const DCMI_SyncUnmaskTypeDef *SyncUnmask)
{
  if ((hdcmi == NULL) || (SyncUnmask == NULL))
  {
    return HAL_ERROR;
  }

  /* This device does not provide a dedicated sync-unmask register. */
  UNUSED(SyncUnmask);
  return HAL_OK;
}

/**
 * @brief  Disable the Crop feature.
 * @param  hdcmi pointer to a DCMI_HandleTypeDef structure that contains
 *                the configuration information for DCMI.
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DCMI_DisableCrop(DCMI_HandleTypeDef *hdcmi) {
  if (hdcmi == NULL) {
    return HAL_ERROR;
  }

  /* Process Locked */
  __HAL_LOCK(hdcmi);

  if (hdcmi->State != HAL_DCMI_STATE_READY) {
    /* Process Unlocked */
    __HAL_UNLOCK(hdcmi);
    return HAL_BUSY;
  }

  /* Lock the DCMI peripheral state */
  hdcmi->State = HAL_DCMI_STATE_BUSY;

  /* Disable DCMI Crop feature */
  // re-configure DCMI, should not change cr only
  hdcmi->Init.crop_cfg.crop_en = DCMI_VALUE_DISABLE;
  if (_DCMI_Configure_Image_Size(hdcmi, hdcmi->pix_fmt) != 0U) {
    hdcmi->State = HAL_DCMI_STATE_READY;
    __HAL_UNLOCK(hdcmi);
    return HAL_ERROR;
  }
  // hdcmi->Instance->CR &= ~(uint32_t)DCMI_CR_CROP;

  /* Change the DCMI state*/
  hdcmi->State = HAL_DCMI_STATE_READY;

  /* Process Unlocked */
  __HAL_UNLOCK(hdcmi);

  return HAL_OK;
}

/**
 * @brief  Enable the Crop feature.
 * @param  hdcmi pointer to a DCMI_HandleTypeDef structure that contains
 *                the configuration information for DCMI.
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_DCMI_EnableCrop(DCMI_HandleTypeDef *hdcmi) {
  if (hdcmi == NULL) {
    return HAL_ERROR;
  }

  /* Process Locked */
  __HAL_LOCK(hdcmi);

  if (hdcmi->State != HAL_DCMI_STATE_READY) {
    /* Process Unlocked */
    __HAL_UNLOCK(hdcmi);
    return HAL_BUSY;
  }

  /* Lock the DCMI peripheral state */
  hdcmi->State = HAL_DCMI_STATE_BUSY;

  /* Enable DCMI Crop feature */
  // re-configure DCMI, should not change cr only
  hdcmi->Init.crop_cfg.crop_en = DCMI_VALUE_ENABLE;
  if (_DCMI_Configure_Image_Size(hdcmi, hdcmi->pix_fmt) != 0U) {
    hdcmi->State = HAL_DCMI_STATE_READY;
    __HAL_UNLOCK(hdcmi);
    return HAL_ERROR;
  }
  // hdcmi->Instance->CR |= (uint32_t)DCMI_CR_CROP;

  /* Change the DCMI state*/
  hdcmi->State = HAL_DCMI_STATE_READY;

  /* Process Unlocked */
  __HAL_UNLOCK(hdcmi);

  return HAL_OK;
}

/**
 * @}
 */

/** @defgroup DCMI_Exported_Functions_Group4 Peripheral State functions
  *  @brief    Peripheral State functions
  *
@verbatim
 ===============================================================================
               ##### Peripheral State and Errors functions #####
 ===============================================================================
    [..]
    This subsection provides functions allowing to
      (+) Check the DCMI state.
      (+) Get the specific DCMI error flag.

@endverbatim
  * @{
  */

/**
 * @brief  Return the DCMI state
 * @param  hdcmi pointer to a DCMI_HandleTypeDef structure that contains
 *                the configuration information for DCMI.
 * @retval HAL state
 */
HAL_DCMI_StateTypeDef HAL_DCMI_GetState(const DCMI_HandleTypeDef *hdcmi) {
  if (hdcmi == NULL) {
    return HAL_DCMI_STATE_RESET;
  }

  return hdcmi->State;
}

/**
 * @brief  Return the DCMI error code
 * @param  hdcmi  pointer to a DCMI_HandleTypeDef structure that contains
 *               the configuration information for DCMI.
 * @retval DCMI Error Code
 */
uint32_t HAL_DCMI_GetError(const DCMI_HandleTypeDef *hdcmi) {
  if (hdcmi == NULL) {
    return HAL_DCMI_ERROR_NONE;
  }

  return hdcmi->ErrorCode;
}

#if (USE_HAL_DCMI_REGISTER_CALLBACKS == 1)
/**
 * @brief  Register a User DCMI Callback
 *         To be used instead of the weak predefined callback
 * @param  hdcmi DCMI handle
 * @param  CallbackID ID of the callback to be registered
 *         This parameter can be one of the following values:
 *          @arg @ref HAL_DCMI_LINE_RIS_EVENT_CB_ID Line Event callback ID
 *          @arg @ref HAL_DCMI_FRAME_EVENT_CB_ID Frame Event callback ID
 *          @arg @ref HAL_DCMI_VSYNC_RIS_EVENT_CB_ID Vsync Event callback ID
 *          @arg @ref HAL_DCMI_ERROR_CB_ID Error callback ID
 *          @arg @ref HAL_DCMI_MSPINIT_CB_ID MspInit callback ID
 *          @arg @ref HAL_DCMI_MSPDEINIT_CB_ID MspDeInit callback ID
 * @param  pCallback pointer to the Callback function
 * @retval HAL status
 */
HAL_StatusTypeDef
HAL_DCMI_RegisterCallback(DCMI_HandleTypeDef *hdcmi,
                          HAL_DCMI_CallbackIDTypeDef CallbackID,
                          pDCMI_CallbackTypeDef pCallback) {
  HAL_StatusTypeDef status = HAL_OK;

  if (hdcmi == NULL) {
    return HAL_ERROR;
  }

  if (pCallback == NULL) {
    /* update the error code */
    hdcmi->ErrorCode |= HAL_DCMI_ERROR_INVALID_CALLBACK;
    /* update return status */
    status = HAL_ERROR;
  } else {
    if (hdcmi->State == HAL_DCMI_STATE_READY) {
      switch (CallbackID) {
      case HAL_DCMI_FRAME_EVENT_CB_ID:
        hdcmi->FrameEventCallback = pCallback;
        break;

      case HAL_DCMI_VSYNC_RIS_EVENT_CB_ID:
        hdcmi->VsyncRisEventCallback = pCallback;
        break;

      case HAL_DCMI_LINE_RIS_EVENT_CB_ID:
        hdcmi->LineRisEventCallback = pCallback;
        break;

      case HAL_DCMI_ERROR_CB_ID:
        hdcmi->ErrorCallback = pCallback;
        break;

      case HAL_DCMI_MSPINIT_CB_ID:
        hdcmi->MspInitCallback = pCallback;
        break;

      case HAL_DCMI_MSPDEINIT_CB_ID:
        hdcmi->MspDeInitCallback = pCallback;
        break;

      default:
        /* Return error status */
        status = HAL_ERROR;
        break;
      }
    } else if (hdcmi->State == HAL_DCMI_STATE_RESET) {
      switch (CallbackID) {
      case HAL_DCMI_MSPINIT_CB_ID:
        hdcmi->MspInitCallback = pCallback;
        break;

      case HAL_DCMI_MSPDEINIT_CB_ID:
        hdcmi->MspDeInitCallback = pCallback;
        break;

      default:
        /* update the error code */
        hdcmi->ErrorCode |= HAL_DCMI_ERROR_INVALID_CALLBACK;
        /* update return status */
        status = HAL_ERROR;
        break;
      }
    } else {
      /* update the error code */
      hdcmi->ErrorCode |= HAL_DCMI_ERROR_INVALID_CALLBACK;
      /* update return status */
      status = HAL_ERROR;
    }
  }

  return status;
}

/**
 * @brief  Unregister a DCMI Callback
 *         DCMI callback is redirected to the weak predefined callback
 * @param  hdcmi DCMI handle
 * @param  CallbackID ID of the callback to be registered
 *         This parameter can be one of the following values:
 *          @arg @ref HAL_DCMI_LINE_RIS_EVENT_CB_ID Line Event callback ID
 *          @arg @ref HAL_DCMI_FRAME_EVENT_CB_ID Frame Event callback ID
 *          @arg @ref HAL_DCMI_VSYNC_RIS_EVENT_CB_ID Vsync Event callback ID
 *          @arg @ref HAL_DCMI_ERROR_CB_ID Error callback ID
 *          @arg @ref HAL_DCMI_MSPINIT_CB_ID MspInit callback ID
 *          @arg @ref HAL_DCMI_MSPDEINIT_CB_ID MspDeInit callback ID
 * @retval HAL status
 */
HAL_StatusTypeDef
HAL_DCMI_UnRegisterCallback(DCMI_HandleTypeDef *hdcmi,
                            HAL_DCMI_CallbackIDTypeDef CallbackID) {
  HAL_StatusTypeDef status = HAL_OK;

  if (hdcmi == NULL) {
    return HAL_ERROR;
  }

  if (hdcmi->State == HAL_DCMI_STATE_READY) {
    switch (CallbackID) {
    case HAL_DCMI_FRAME_EVENT_CB_ID:
      hdcmi->FrameEventCallback =
          HAL_DCMI_FrameEventCallback; /* Legacy weak  FrameEventCallback */
      break;

    case HAL_DCMI_VSYNC_RIS_EVENT_CB_ID:
      hdcmi->VsyncRisEventCallback = HAL_DCMI_VsyncRisEventCallback; /* Legacy weak VsyncRisEventCallback */
      break;

    case HAL_DCMI_LINE_RIS_EVENT_CB_ID:
      hdcmi->LineRisEventCallback = HAL_DCMI_LineRisEventCallback; /* Legacy weak LineRisEventCallback */
      break;

    case HAL_DCMI_ERROR_CB_ID:
      hdcmi->ErrorCallback = HAL_DCMI_ErrorCallback; /* Legacy weak ErrorCallback */
      break;

    case HAL_DCMI_MSPINIT_CB_ID:
      hdcmi->MspInitCallback = HAL_DCMI_MspInit;
      break;

    case HAL_DCMI_MSPDEINIT_CB_ID:
      hdcmi->MspDeInitCallback = HAL_DCMI_MspDeInit;
      break;

    default:
      /* update the error code */
      hdcmi->ErrorCode |= HAL_DCMI_ERROR_INVALID_CALLBACK;
      /* update return status */
      status = HAL_ERROR;
      break;
    }
  } else if (hdcmi->State == HAL_DCMI_STATE_RESET) {
    switch (CallbackID) {
    case HAL_DCMI_MSPINIT_CB_ID:
      hdcmi->MspInitCallback = HAL_DCMI_MspInit;
      break;

    case HAL_DCMI_MSPDEINIT_CB_ID:
      hdcmi->MspDeInitCallback = HAL_DCMI_MspDeInit;
      break;

    default:
      /* update the error code */
      hdcmi->ErrorCode |= HAL_DCMI_ERROR_INVALID_CALLBACK;
      /* update return status */
      status = HAL_ERROR;
      break;
    }
  } else {
    /* update the error code */
    hdcmi->ErrorCode |= HAL_DCMI_ERROR_INVALID_CALLBACK;
    /* update return status */
    status = HAL_ERROR;
  }

  return status;
}
#endif /* USE_HAL_DCMI_REGISTER_CALLBACKS */

/**
 * @}
 */

/**
 * @}
 */

/* Private functions ---------------------------------------------------------*/
/** @defgroup DCMI_Private_Functions DCMI Private Functions
 * @{
 */

/**
 * @}
 */
#endif /* DCMI */
#endif /* HAL_DCMI_MODULE_ENABLED */
/**
 * @}
 */

/**
 * @}
 */
