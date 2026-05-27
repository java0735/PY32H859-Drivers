/**
  ******************************************************************************
  * @file    py32h859_hal_dc.h
  * @author  MCD Application Team
  * @brief   Header file of DC HAL module.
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
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef PY32H859_HAL_DC_H
#define PY32H859_HAL_DC_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "py32h859_hal_def.h"

#if defined (DC)

/** @addtogroup PY32H859_HAL_Driver
  * @{
  */

/** @defgroup DC DC
  * @brief DC HAL module driver
  * @{
  */

/* Exported types ------------------------------------------------------------*/
/** @defgroup DC_Exported_Types DC Exported Types
  * @{
  */
#define MAX_LAYER  4U


/**
  * @brief  DC DPI Init structure definition
  */
typedef struct
{
  uint32_t            HSPolarity;                /*!< configures the horizontal synchronization polarity.
                                                      This parameter can be one value of @ref DC_HS_Polarity */

  uint32_t            VSPolarity;                /*!< configures the vertical synchronization polarity.
                                                      This parameter can be one value of @ref DC_VS_Polarity */

  uint32_t            DEPolarity;                /*!< configures the data enable polarity.
                                                      This parameter can be one of value of @ref DC_DE_Polarity */

  uint32_t            HorizontalFrontPorch;      /*!< configures the number of Horizontal Front Porch width.
                                                      This parameter must be a number between
                                                      Min_Data = 0x000 and Max_Data = 0xFFFF. */

  uint32_t            VerticalFrontPorch;        /*!< configures the number of vertical Front Porch width.
                                                      This parameter must be a number between
                                                      Min_Data = 0x000 and Max_Data = 0xFFFF. */

  uint32_t            HorizontalBlanking;        /*!< configures the number of Horizontal Blanking width.
                                                      This parameter must be a number between
                                                      Min_Data = 0x000 and Max_Data = 0xFFFF. */

  uint32_t            VerticalBlanking;          /*!< configures the number of vertical Blanking width.
                                                      This parameter must be a number between
                                                      Min_Data = 0x000 and Max_Data = 0xFFFF. */                                                  

  uint32_t            HorizontalBackPorch;       /*!< configures the number of Horizontal Back Porch width.
                                                      This parameter must be a number between
                                                      Min_Data = 0x000 and Max_Data = 0xFFFF. */

  uint32_t            VerticalBackPorch;         /*!< configures the number of Vertical Back Porch width.
                                                      This parameter must be a number between
                                                      Min_Data = 0x000 and Max_Data = 0xFFFF. */

  uint32_t            Format;                    /*!< configures color format. 
                                                      This parameter can be one of value of @ref DC_DPI_Format */

} DC_DPI_InitTypeDef;

/**
  * @brief  DC DBI Init structure definition
  */
typedef struct
{
  uint32_t            Format;                    /*!< configures color format. 
                                                      This parameter can be one of value of @ref DC_DBI_Format */

  uint32_t            Width;                     /*!< configures DBI Type-B interface width.
                                                      This parameter can be one value of @ref DC_DBI_Width */

  uint32_t            LineInterval;              /*!< Specify the pixel clock cycles for the line interval.
                                                      This parameter must be a number between
                                                      Min_Data = 0x000 and Max_Data = 0xFFFF. */

  uint32_t            FrameInterval;             /*!< Specify the number of lines for the frame interval.
                                                      This parameter must be a number between
                                                      Min_Data = 0x000 and Max_Data = 0xFFFF. */

  uint32_t            CSManagement;              /*!< Specifies whether the CS signal is managed by
                                                      hardware (CSX pin) or by software using the CSPOL bit
                                                      This parameter can be one value of @ref DC_DBI_CS_Management */
  uint32_t            CSPolarity;                /*!< Specifies CS signal polarity.
                                                      This parameter can be one value of @ref DC_DBI_CS_Pol */                                                   
} DC_DBI_InitTypeDef;

/**
  * @brief  DC Init structure definition
  */
typedef struct
{
  uint32_t            Interface;                /*!< configures the DC interface type. 
                                                     This parameter can be one value of @ref DC_Interface*/

  uint32_t            ResolutionX;              /*!< configures the number of Horizontal Resolution. */

  uint32_t            ResolutionY;              /*!< configures the number of Vertical Resolution. */

  uint32_t            PREDIV;                   /*!< configures PLL pre-division factor. 
                                                     This parameter must be a number between Min_Data = 0x00 and Max_Data = 0x1F. */

  uint32_t            BGcolor;                  /*!< Configures the background color. */

  uint32_t            Dither;                   /*!< Configures the dither mode. 
                                                     This parameter can be one value of @ref DC_Dither_Mode*/

  union
  {
    DC_DPI_InitTypeDef DPI;                     /*!< DPI parameter. */

    DC_DBI_InitTypeDef DBI;                     /*!< DBI parameter. */ 
  } Parameter;

} DC_InitTypeDef;

/**
  * @brief  DC Layer structure definition
  */
typedef struct
{
  int32_t StartX;                    /*!< Configures the Layer Horizontal Start Position. */

  int32_t StartY;                    /*!< Configures the Layer vertical Start Position. */

  uint32_t SizeX;                    /*!< configures layer Horizontal size. 
                                          This parameter must be a number between
                                            Min_Data = 0x000 and Max_Data = 0xFFFF.*/

  uint32_t SizeY;                    /*!< configures layer vertical size. 
                                          This parameter must be a number between
                                            Min_Data = 0x000 and Max_Data = 0xFFFF.*/
                                            
  uint32_t Stride;                   /*!< configures layer Stride. 
                                          This parameter must be a number between
                                            Min_Data = 0x000 and Max_Data = 0xFFFF.*/                                          

  uint32_t Format;                   /*!< Specifies the pixel format.
                                            This parameter can be one of value of @ref DC_Layer_Format */

  uint32_t Alpha;                    /*!< Specifies the global alpha used for blending.
                                            This parameter must be a number between
                                            Min_Data = 0x00 and Max_Data = 0xFF. */

  uint32_t AlphaMode;                /*!< Configures the layer alpha mode.
                                            This parameter can be one of value of @ref DC_Layer_Alpha_Mode */

  uint32_t BlendingDST;              /*!< Select the blending destination factor.
                                            This parameter can be one of value of @ref DC_Layer_Blending_DST_Factor */

  uint32_t BlendingSRC;              /*!< Select the blending source factor.
                                            This parameter can be one of value of @ref DC_Layer_Blending_SRC_Factor */

  uint32_t BaseAddr;                 /*!< Configures the color frame buffer address */

  uint32_t Preload;                  /*!< Configures the layer register preload function 
                                            This parameter can be one of value of @ref DC_Layer_Preload */
} DC_LayerCfgTypeDef;

/**
  * @brief  HAL DC State structures definition
  */
typedef enum
{
  HAL_DC_STATE_RESET             = 0x00U,    /*!< DC not yet initialized or disabled */
  HAL_DC_STATE_READY             = 0x01U,    /*!< DC initialized and ready for use   */
  HAL_DC_STATE_BUSY              = 0x02U,    /*!< DC internal process is ongoing     */
  HAL_DC_STATE_ERROR             = 0x03U,    /*!< DC state error                     */
  HAL_DC_STATE_TX_BUSY           = 0x04U,    /*!< DC transmission is ongoing         */
  HAL_DC_STATE_RX_BUSY           = 0x05U,    /*!< DC receive is ongoing              */
} HAL_DC_StateTypeDef;

/**
  * @brief  DC handle Structure definition
  */
#if (USE_HAL_DC_REGISTER_CALLBACKS == 1)
typedef struct __DC_HandleTypeDef
#else
typedef struct
#endif /* USE_HAL_DC_REGISTER_CALLBACKS */
{
  DC_TypeDef                *Instance;                /*!< DC Register base address                */

  DC_InitTypeDef            Init;                     /*!< DC parameters                           */

  uint8_t                   *pBuffPtr;                /*!< Pointer to DC transfer buffer           */

  uint32_t                  XferSize;                 /*!< DC transfer size                        */

  __IO uint32_t             XferCount;                /*!< DC transfer counter                     */

  DC_LayerCfgTypeDef        LayerCfg[MAX_LAYER];      /*!< DC Layers parameters                    */

  HAL_LockTypeDef           Lock;                     /*!< DC Lock                                 */

  __IO HAL_DC_StateTypeDef  State;                    /*!< DC state                                */

  __IO uint32_t             ErrorCode;                /*!< DC Error code                           */

#if (USE_HAL_DC_REGISTER_CALLBACKS == 1)
  void (* VsyncCallback)(struct __DC_HandleTypeDef *hdc);         /*!< DC VSYNC Callback         */

  void (* MspInitCallback)(struct __DC_HandleTypeDef *hdc);       /*!< DC Msp Init callback      */
  void (* MspDeInitCallback)(struct __DC_HandleTypeDef *hdc);     /*!< DC Msp DeInit callback    */

#endif /* USE_HAL_DC_REGISTER_CALLBACKS */


} DC_HandleTypeDef;

#if (USE_HAL_DC_REGISTER_CALLBACKS == 1)
/**
  * @brief  HAL DC Callback ID enumeration definition
  */
typedef enum
{
  HAL_DC_MSPINIT_CB_ID            = 0x00U,    /*!< DC MspInit callback ID       */
  HAL_DC_MSPDEINIT_CB_ID          = 0x01U,    /*!< DC MspDeInit callback ID     */
  HAL_DC_VSYNC_CB_ID              = 0x02U     /*!< DC VSYNC Callback ID         */

} HAL_DC_CallbackIDTypeDef;

/**
  * @brief  HAL DC Callback pointer definition
  */
typedef  void (*pDC_CallbackTypeDef)(DC_HandleTypeDef *hdc);  /*!< pointer to an DC callback function */

#endif /* USE_HAL_DC_REGISTER_CALLBACKS */

/**
  * @}
  */

/* Exported constants --------------------------------------------------------*/
/** @defgroup DC_Exported_Constants DC Exported Constants
  * @{
  */

/** @defgroup DC_Error_Code DC Error Code
  * @{
  */
#define HAL_DC_ERROR_NONE               0x00000000U   /*!< DC No error             */
#define HAL_DC_ERROR_TIMEOUT            0x00000001U   /*!< DC Timeout error        */
#if (USE_HAL_DC_REGISTER_CALLBACKS == 1)
#define  HAL_DC_ERROR_INVALID_CALLBACK  0x00000002U   /*!< DC Invalid Callback error  */
#endif /* USE_HAL_DC_REGISTER_CALLBACKS */
/**
  * @}
  */

/** @defgroup DC_Layer DC Layer
  * @{
  */
#define DC_LAYER_1                      0x00000000U   /*!< DC Layer 1 */
#define DC_LAYER_2                      0x00000001U   /*!< DC Layer 2 */
#define DC_LAYER_3                      0x00000002U   /*!< DC Layer 3 */
#define DC_LAYER_4                      0x00000003U   /*!< DC Layer 4 */
/**
  * @}
  */

/** @defgroup DC_HS_Polarity DC HS Polarity
  * @{
  */
#define DC_HSPOLARITY_AH                0x00000000U   /*!< Horizontal Synchronization is active high. */
#define DC_HSPOLARITY_AL                DC_MODE_HSPOL /*!< Horizontal Synchronization is active low. */
/**
  * @}
  */

/** @defgroup DC_VS_Polarity DC VS Polarity
  * @{
  */
#define DC_VSPOLARITY_AH                0x00000000U   /*!< Vertical Synchronization is active high. */
#define DC_VSPOLARITY_AL                DC_MODE_VSPOL /*!< Vertical Synchronization is active low. */
/**
  * @}
  */

/** @defgroup DC_DE_Polarity DC DE Polarity
  * @{
  */
#define DC_DEPOLARITY_AH                0x00000000U   /*!< Data Enable, is active high. */
#define DC_DEPOLARITY_AL                DC_MODE_DEPOL /*!< Data Enable, is active low. */
/**
  * @}
  */

/** @defgroup DC_DPI_Format DC DPI Format
  * @{
  */
#define DC_DPI_FORMAT_RGB888                0x00000000U                            /*!< RGB888 format */
#define DC_DPI_FORMAT_RGB666_CFG1           (DC_MODE_FORMAT_0                   )  /*!< RGB666 configuration 1 format */
#define DC_DPI_FORMAT_RGB666_CFG2           (DC_MODE_FORMAT_1                   )  /*!< RGB666 configuration 2 format */
#define DC_DPI_FORMAT_RGB565_CFG1           (DC_MODE_FORMAT_1 | DC_MODE_FORMAT_0)  /*!< RGB565 configuration 1 format */
#define DC_DPI_FORMAT_RGB565_CFG2           (DC_MODE_FORMAT_2                   )  /*!< RGB565 configuration 2 format */
#define DC_DPI_FORMAT_RGB565_CFG3           (DC_MODE_FORMAT_2 | DC_MODE_FORMAT_0)  /*!< RGB565 configuration 3 format */
/**
  * @}
  */

/** @defgroup DC_DBI_Format DC DBI Format
  * @{
  */
#define DC_DBI_FORMAT_RGB332                (DC_DBICR_FORMAT_1                                                         )    /*!< RGB332 format */
#define DC_DBI_FORMAT_RGB444                (DC_DBICR_FORMAT_1 | DC_DBICR_FORMAT_0                                     )    /*!< RGB444 format */
#define DC_DBI_FORMAT_RGB565                (DC_DBICR_FORMAT_2 | DC_DBICR_FORMAT_0                                     )    /*!< RGB565 format */
#define DC_DBI_FORMAT_RGB666_OPT1           (DC_DBICR_FORMAT_2 | DC_DBICR_FORMAT_1                                     )    /*!< RGB666 option 1 format */
#define DC_DBI_FORMAT_RGB666_OPT2           (DC_DBICR_FORMAT_2 | DC_DBICR_FORMAT_1 | DC_DBICR_OPT_0                    )    /*!< RGB666 option 2 format */
#define DC_DBI_FORMAT_RGB888_OPT1           (DC_DBICR_FORMAT_2 | DC_DBICR_FORMAT_1 | DC_DBICR_FORMAT_0                 )    /*!< RGB888 option 1 format */
#define DC_DBI_FORMAT_RGB888_OPT2           (DC_DBICR_FORMAT_2 | DC_DBICR_FORMAT_1 | DC_DBICR_FORMAT_0 | DC_DBICR_OPT_0)    /*!< RGB888 option 2 format */
/**
  * @}
  */

/** @defgroup DC_DBI_Width  DC DBI Width
  * @{
  */
#define DC_WIDTH_8                      0x00000000U        /*!< DBI interface width is 8 bit. */
#define DC_WIDTH_9                      DC_DBICR_WIDTH_0   /*!< DBI interface width is 9 bit. */
#define DC_WIDTH_16                     DC_DBICR_WIDTH_1   /*!< DBI interface width is 16 bit. */
/**
  * @}
  */

/** @defgroup DC_DBI_CS_Management  DC DBI CS Management
  * @{
  */
#define DC_CS_HARD                      0x00000000U        /*!< DBI CS signal is managed by hardware (CSX pin). */
#define DC_CS_SOFT                      DC_DBICR_CSM       /*!< DBI CS signal is managed by CSPOL bit. */
/**
  * @}
  */  

/** @defgroup DC_DBI_CS_Pol  DC DBI CS Polarity
  * @{
  */
#define DC_CS_POL_LOW                   0x00000000U        /*!< DBI CS signal is managed by hardware (CSX pin). */
#define DC_CS_POL_HIGH                  DC_DBICR_CSPOL       /*!< DBI CS signal is managed by CSPOL bit. */
/**
  * @}
  */ 

/** @defgroup DC_Interface  DC Interface
  * @{
  */
#define DC_INTERFACE_DPI                0x00000000U        /*!< DPI interface. */
#define DC_INTERFACE_DBI                0x00000001U        /*!< DBI interface. */
/**
  * @}
  */

/** @defgroup DC_Dither_Mode  DC Dither Mode
  * @{
  */
#define DC_DITHER_DISABLE               (0x00000000U    )                       /*!< dither disable. */
#define DC_DITHER_18BIT                 (DC_MODE_DTHEN_0)                       /*!< dither 18 bit mode. */
#define DC_DITHER_16BIT                 (DC_MODE_DTHEN_1)                       /*!< dither 16 bit mode. */
#define DC_DITHER_15BIT                 (DC_MODE_DTHEN_1 | DC_MODE_DTHEN_0)     /*!< dither 15 bit mode. */
/**
  * @}
  */
  
/** @defgroup DC_RW_WIDTH  DC Read And Write Width
  * @{
  */
#define DC_RW_WIDTH_1BYTE              (0x00000000U   )                        /*!< Read And Write Width 1 Byte */
#define DC_RW_WIDTH_2BYTE              (DC_WCR_WIDTH_0)                        /*!< Read And Write Width 2 Bytes */
#define DC_RW_WIDTH_3BYTE              (DC_WCR_WIDTH_1)                        /*!< Read And Write Width 3 Bytes */
/**
  * @}
  */

/** @defgroup DC_Layer_Format  DC Layer Format
  * @{
  */
#define DC_LAYER_FORMAT_RGBA5551            (DC_LY0CR_FORMAT_0                                        )  /*!< L8 format. */
#define DC_LAYER_FORMAT_ABGR8888            (DC_LY0CR_FORMAT_1                                        )  /*!< ABGR8888 format. */
#define DC_LAYER_FORMAT_RGB332              (DC_LY0CR_FORMAT_2                                        )  /*!< RGB332 format. */
#define DC_LAYER_FORMAT_RGB565              (DC_LY0CR_FORMAT_2 | DC_LY0CR_FORMAT_0                    )  /*!< RGB332 format. */              
#define DC_LAYER_FORMAT_BGRA8888            (DC_LY0CR_FORMAT_2 | DC_LY0CR_FORMAT_1                    )  /*!< BGRA8888 format. */ 
#define DC_LAYER_FORMAT_L8                  (DC_LY0CR_FORMAT_2 | DC_LY0CR_FORMAT_1 | DC_LY0CR_FORMAT_0)  /*!< L8 format. */ 
#define DC_LAYER_FORMAT_RGB888              (DC_LY0CR_FORMAT_3 | DC_LY0CR_FORMAT_1 | DC_LY0CR_FORMAT_0)  /*!< RGB888 format. */
#define DC_LAYER_FORMAT_RGBA8888            (DC_LY0CR_FORMAT_3 | DC_LY0CR_FORMAT_2 | DC_LY0CR_FORMAT_0)  /*!< RGBA8888 format. */
#define DC_LAYER_FORMAT_ARGB8888            (DC_LY0CR_FORMAT_3 | DC_LY0CR_FORMAT_2 | DC_LY0CR_FORMAT_1)  /*!< ARGB8888 format. */
#define DC_LAYER_FORMAT_PYC4                (DC_LY0CR_FORMAT_4 | DC_LY0CR_FORMAT_1                    )  /*!< PYC4 format. */
#define DC_LAYER_FORMAT_PYC6                (DC_LY0CR_FORMAT_4 | DC_LY0CR_FORMAT_1 | DC_LY0CR_FORMAT_0)  /*!< PYC6 format. */
#define DC_LAYER_FORMAT_PYC6A               (DC_LY0CR_FORMAT_4 | DC_LY0CR_FORMAT_2                    )  /*!< PYC6A format. */
#define DC_LAYER_FORMAT_RGBA4444            (DC_LY0CR_FORMAT_4 | DC_LY0CR_FORMAT_2 | DC_LY0CR_FORMAT_0)  /*!< RGBA4444 format. */
#define DC_LAYER_FORMAT_ARGB4444            (DC_LY0CR_FORMAT_4 | DC_LY0CR_FORMAT_3                    )  /*!< ARGB4444 format. */
#define DC_LAYER_FORMAT_PYC12               (DC_LY0CR_FORMAT_4 | DC_LY0CR_FORMAT_3 | DC_LY0CR_FORMAT_0)  /*!< PYC12 format. */
#define DC_LAYER_FORMAT_PYC12A              (DC_LY0CR_FORMAT_4 | DC_LY0CR_FORMAT_3 | DC_LY0CR_FORMAT_1)  /*!< PYC12A format. */
/**
  * @}
  */

/** @defgroup DC_Layer_Alpha_Mode  DC Layer Alpha Mode
  * @{
  */
#define DC_LAYER_PIXEL_ALPHA                0x00000000U      /*!< Current layer uses the alpha value of the pixel itself. */
#define DC_LAYER_PREMUL_GLOBAL_ALPHA        DC_LY0CR_PIAEN   /*!< Current layer multiply each pixel's alpha channel with layer's global alpha. */
#define DC_LAYER_FORCE_GLOBAL_ALPHA         DC_LY0CR_FORCEA  /*!< Current layer force (replace) each pixel's alpha channel with layer's global alpha. */
/**
  * @}
  */

/** @defgroup DC_Layer_Blending_DST_Factor  DC Layer Blending Destination Factor
  * @{
  */
#define DC_BLEND_DST_ZERO                  0x00000000U                                         /**< Black */
#define DC_BLEND_DST_ONE                   (DC_LY0CR_DST_0                                  )  /**< White */
#define DC_BLEND_DST_SRCALPHA              (DC_LY0CR_DST_1                                  )  /**< Alpha Source */
#define DC_BLEND_DST_GLBALPHA              (DC_LY0CR_DST_1 | DC_LY0CR_DST_0                 )  /**< Alpha Global */
#define DC_BLEND_DST_SRCGBLALPHA           (DC_LY0CR_DST_2                                  )  /**< Alpha Source And Alpha Global */
#define DC_BLEND_DST_INVSRCALPHA           (DC_LY0CR_DST_2 | DC_LY0CR_DST_0                 )  /**< Inverted Source */
#define DC_BLEND_DST_INVGBLALPHA           (DC_LY0CR_DST_2 | DC_LY0CR_DST_1                 )  /**< Inverted Global */
#define DC_BLEND_DST_INVSRCGBLALPHA        (DC_LY0CR_DST_2 | DC_LY0CR_DST_1 | DC_LY0CR_DST_0)  /**< Inverted Source And Global */
#define DC_BLEND_DST_DSTALPHA              (DC_LY0CR_DST_3 | DC_LY0CR_DST_1                 )  /**< Alpha Destination */
#define DC_BLEND_DST_INVDSTALPHA           (DC_LY0CR_DST_3 | DC_LY0CR_DST_2 | DC_LY0CR_DST_0)  /**< Inverted Destination */
/**
  * @}
  */

/** @defgroup DC_Layer_Blending_SRC_Factor  DC Layer Blending Source Factor
  * @{
  */
#define DC_BLEND_SRC_ZERO                  0x00000000U                                         /**< Black */
#define DC_BLEND_SRC_ONE                   (DC_LY0CR_SRC_0                                  )  /**< White */
#define DC_BLEND_SRC_SRCALPHA              (DC_LY0CR_SRC_1                                  )  /**< Alpha Source */
#define DC_BLEND_SRC_GLBALPHA              (DC_LY0CR_SRC_1 | DC_LY0CR_SRC_0                 )  /**< Alpha Global */
#define DC_BLEND_SRC_SRCGBLALPHA           (DC_LY0CR_SRC_2                                  )  /**< Alpha Source And Alpha Global */
#define DC_BLEND_SRC_INVSRCALPHA           (DC_LY0CR_SRC_2 | DC_LY0CR_SRC_0                 )  /**< Inverted Source */
#define DC_BLEND_SRC_INVGBLALPHA           (DC_LY0CR_SRC_2 | DC_LY0CR_SRC_1                 )  /**< Inverted Global */
#define DC_BLEND_SRC_INVSRCGBLALPHA        (DC_LY0CR_SRC_2 | DC_LY0CR_SRC_1 | DC_LY0CR_SRC_0)  /**< Inverted Source And Global */
#define DC_BLEND_SRC_DSTALPHA              (DC_LY0CR_SRC_3 | DC_LY0CR_SRC_1                 )  /**< Alpha Destination */
#define DC_BLEND_SRC_INVDSTALPHA           (DC_LY0CR_SRC_3 | DC_LY0CR_SRC_2 | DC_LY0CR_SRC_0)  /**< Inverted Destination */
/**
  * @}
  */

/** @defgroup DC_Layer_Preload  DC Layer Preload
  * @{
  */
#define DC_PRELOAD_DISABLE                 0x00000000U                                        /**< Preload disable */
#define DC_PRELOAD_ENABLE                  DC_LY0CR_PRELOADEN                                 /**< Preload enable */
/**
  * @}
  */

/** @defgroup DC_Interrupts DC Interrupts
  * @{
  */
#define DC_IT_VSYNC                     DC_IER_VSYNCIE        /*!< DC VSYNC Interrupt  */
/**
  * @}
  */

/** @defgroup DC_Flags DC Flags
  * @{
  */
#define DC_FLAG_TXBUSY                  DC_SR_TXBUSY            /*!< DC DBI transcation BUSY   */
#define DC_FLAG_CMDBUSY                 DC_SR_CMDBUSY           /*!< DC DBI cmd sned BUSY  */
#define DC_FLAG_DATBUSY                 DC_SR_DATBUSY           /*!< DC DBI data sned BUSY  */
#define DC_FLAG_TE                      DC_SR_TE                /*!< DC tear effect Interrupt flag */
#define DC_FLAG_UF                      DC_SR_UF                /*!< DC fifo underflow */
#define DC_FLAG_VSYNC                   DC_SR_VSYNCSTS          /*!< DC VSYNC status */
#define DC_FLAG_HSYNC                   DC_SR_HSYNCSTS          /*!< DC HSYNC status */
#define DC_FLAG_DE                      DC_SR_HSYNCSTS          /*!< DC DE status */
/**
  * @}
  */

/**
  * @}
  */

/* Exported macro ------------------------------------------------------------*/
/** @defgroup DC_Exported_Macros DC Exported Macros
  * @{
  */

/** @brief Reset DC handle state.
  * @param  __HANDLE__  DC handle
  * @retval None
  */
#if (USE_HAL_DC_REGISTER_CALLBACKS == 1)
#define __HAL_DC_RESET_HANDLE_STATE(__HANDLE__) do{                                                 \
                                                      (__HANDLE__)->State = HAL_DC_STATE_RESET;     \
                                                      (__HANDLE__)->MspInitCallback = NULL;         \
                                                      (__HANDLE__)->MspDeInitCallback = NULL;       \
                                                    } while(0)
#else
#define __HAL_DC_RESET_HANDLE_STATE(__HANDLE__) ((__HANDLE__)->State = HAL_DC_STATE_RESET)
#endif /*USE_HAL_DC_REGISTER_CALLBACKS */

/**
  * @brief  Enable the DC.
  * @param  __HANDLE__  DC handle
  * @retval None.
  */
#define __HAL_DC_ENABLE(__HANDLE__)    do{                                                 \
                                           (__HANDLE__)->Instance->MODE |= DC_MODE_ACTIVE; \
                                           (__HANDLE__)->Instance->TRIG = 0x1;             \
                                         } while(0)

/**
  * @brief  Disable the DC.
  * @param  __HANDLE__  DC handle
  * @retval None.
  */
#define __HAL_DC_DISABLE(__HANDLE__)   do{                                                 \
                                           (__HANDLE__)->Instance->MODE &= ~DC_MODE_ACTIVE;\
                                           (__HANDLE__)->Instance->TRIG = 0x1;             \
                                         } while(0)

/**
  * @brief  Enable the DC Layer.
  * @param  __HANDLE__  DC handle
  * @param  __LAYER__   Specify the layer to be enabled.
  *                     This parameter can be DC_LAYER_1 (0) or DC_LAYER_4 (3).
  * @retval None.
  */
#define __HAL_DC_LAYER_ENABLE(__HANDLE__, __LAYER__)  ((DC_LAYER((__HANDLE__)->Instance->LY0CR, (__LAYER__)))\
                                                         |= DC_LY0CR_LAYEREN)

/**
  * @brief  Disable the DC Layer.
  * @param  __HANDLE__  DC handle
  * @param  __LAYER__   Specify the layer to be disabled.
  *                     This parameter can be DC_LAYER_1 (0) or DC_LAYER_4 (3).
  * @retval None.
  */
#define __HAL_DC_LAYER_DISABLE(__HANDLE__, __LAYER__) ((DC_LAYER((__HANDLE__)->Instance->LY0CR, (__LAYER__)))\
                                                         &= ~DC_LY0CR_LAYEREN)

/* Interrupt & Flag management */
/**
  * @brief  Get the DC pending flags.
  * @param  __HANDLE__  DC handle
  * @param  __FLAG__    Get the specified flag.
  *          This parameter can be any combination of the following values:
  *            @arg DC_FLAG_TXBUSY  
  *            @arg DC_FLAG_CMDBUSY 
  *            @arg DC_FLAG_DATBUSY 
  *            @arg DC_FLAG_TE      
  *            @arg DC_FLAG_UF      
  *            @arg DC_FLAG_VSYNC   
  *            @arg DC_FLAG_HSYNC   
  *            @arg DC_FLAG_DE
  * @retval The state of FLAG (SET or RESET).
  */
#define __HAL_DC_GET_FLAG(__HANDLE__, __FLAG__) ((__HANDLE__)->Instance->SR & (__FLAG__))

/**
  * @brief  Enables the specified DC interrupts.
  * @param  __HANDLE__  DC handle
  * @param __INTERRUPT__ Specify the DC interrupt sources to be enabled.
  *          This parameter can be any combination of the following values:
  *            @arg DC_IT_VSYNC
  * @retval None
  */
#define __HAL_DC_ENABLE_IT(__HANDLE__, __INTERRUPT__) ((__HANDLE__)->Instance->IER |= (__INTERRUPT__))

/**
  * @brief  Disables the specified DC interrupts.
  * @param  __HANDLE__  DC handle
  * @param __INTERRUPT__ Specify the DC interrupt sources to be disabled.
  *          This parameter can be any combination of the following values:
  *            @arg DC_IT_VSYNC
  * @retval None
  */
#define __HAL_DC_DISABLE_IT(__HANDLE__, __INTERRUPT__) ((__HANDLE__)->Instance->IER &= ~(__INTERRUPT__))

/**
  * @brief  Check whether the specified DC interrupt has occurred or not.
  * @param  __HANDLE__  DC handle
  * @param __INTERRUPT__ Specify the DC interrupt source to check.
  *          This parameter can be one of the following values:
  *            @arg DC_IT_VSYNC
  * @retval The state of INTERRUPT (SET or RESET).
  */
#define __HAL_DC_GET_IT_SOURCE(__HANDLE__, __INTERRUPT__) ((__HANDLE__)->Instance->IER & (__INTERRUPT__))                                                         
/* Exported functions --------------------------------------------------------*/
/** @addtogroup DC_Exported_Functions
  * @{
  */
/** @addtogroup DC_Exported_Functions_Group1
  * @{
  */
/* Initialization and de-initialization functions *****************************/
HAL_StatusTypeDef HAL_DC_Init(DC_HandleTypeDef *hdc);
HAL_StatusTypeDef HAL_DC_DeInit(DC_HandleTypeDef *hdc);
void HAL_DC_MspInit(DC_HandleTypeDef *hdc);
void HAL_DC_MspDeInit(DC_HandleTypeDef *hdc);

/* Callbacks Register/UnRegister functions  ***********************************/
#if (USE_HAL_DC_REGISTER_CALLBACKS == 1)
HAL_StatusTypeDef HAL_DC_RegisterCallback(DC_HandleTypeDef *hdc, HAL_DC_CallbackIDTypeDef CallbackID,
                                            pDC_CallbackTypeDef pCallback);
HAL_StatusTypeDef HAL_DC_UnRegisterCallback(DC_HandleTypeDef *hdc, HAL_DC_CallbackIDTypeDef CallbackID);
#endif /* USE_HAL_DC_REGISTER_CALLBACKS */

/**
  * @}
  */

/** @addtogroup DC_Exported_Functions_Group2 IO operation functions
  * @{
  */
/* Input and Output operation functions ***************************************/
HAL_StatusTypeDef HAL_DC_WriteCMD(DC_HandleTypeDef *hdc, uint32_t Cmd, uint32_t Timeout);
HAL_StatusTypeDef HAL_DC_WriteData(DC_HandleTypeDef *hdc, uint32_t Data, uint32_t Timeout);
HAL_StatusTypeDef HAL_DC_Read(DC_HandleTypeDef *hdc, uint32_t *pData, uint32_t Timeout);
/**
  * @}
  */

/** @addtogroup DC_IRQ_Handler_and_Callbacks IRQ Handler and Callbacks
 * @{
 */
void HAL_DC_IRQHandler(DC_HandleTypeDef *hdc);
void HAL_DC_VsyncCallback(DC_HandleTypeDef *hdc);
/**
  * @}
  */

/**
  * @}
  */

/** @addtogroup DC_Exported_Functions_Group3
  * @{
  */
/* Peripheral Control functions ***********************************************/
HAL_StatusTypeDef HAL_DC_ConfigLayer(DC_HandleTypeDef *hdc, DC_LayerCfgTypeDef *pLayerCfg, uint32_t LayerIdx);
uint32_t          HAL_DC_CalculateStride(DC_LayerCfgTypeDef *pLayerCfg, uint32_t Width);
HAL_StatusTypeDef HAL_DC_EnableCursor(DC_HandleTypeDef *hdc);
HAL_StatusTypeDef HAL_DC_DisableCursor(DC_HandleTypeDef *hdc);
HAL_StatusTypeDef HAL_DC_SetCursorPos(DC_HandleTypeDef *hdc, uint32_t posx, uint32_t posy);
HAL_StatusTypeDef HAL_DC_DisplayOn(DC_HandleTypeDef *hdc);
HAL_StatusTypeDef HAL_DC_DisplayOff(DC_HandleTypeDef *hdc);
HAL_StatusTypeDef HAL_DC_SetWidthFromAHB(DC_HandleTypeDef *hdc, uint32_t Width);
HAL_StatusTypeDef HAL_DC_TestModeOn(DC_HandleTypeDef *hdc);
HAL_StatusTypeDef HAL_DC_TestModeOff(DC_HandleTypeDef *hdc);
/**
  * @}
  */

/** @addtogroup DC_Exported_Functions_Group4
  * @{
  */
/* Peripheral State functions *************************************************/
HAL_DC_StateTypeDef HAL_DC_GetState(const DC_HandleTypeDef *hdc);
uint32_t            HAL_DC_GetError(const DC_HandleTypeDef *hdc);
/**
  * @}
  */

/**
  * @}
  */

/* Private types -------------------------------------------------------------*/
/** @defgroup DC_Private_Types DC Private Types
  * @{
  */
  
/**
  * @brief  DC Layer register structure definition
  */
typedef struct
{
  __IO uint32_t LYCR;                           /*!<  DC_LYCR Register,    */
  __IO uint32_t LYSTRT;                         /*!<  DC_LYSTRT Register,  */
  __IO uint32_t LYSIZE;                         /*!<  DC_LYSIZE Register,  */
  __IO uint32_t LYBAR;                          /*!<  DC_LYBAR Register,   */
  __IO uint32_t LYSTRIDE;                       /*!<  DC_LYSTRIDE Register,*/
  __IO uint32_t LYRES;                          /*!<  DC_LYRES Register,   */
} DC_LayerRegTypeDef;

/**
  * @}
  */
/* Private variables ---------------------------------------------------------*/
/* Private constants ---------------------------------------------------------*/
/* Private macros ------------------------------------------------------------*/
/** @defgroup DC_Private_Macros DC Private Macros
  * @{
  */
#define DC_LAYER(__REG__, __LAYER__)                 (*(__IO uint32_t*)(((uint32_t)&(__REG__)) + (0x20U*(__LAYER__))))
#define IS_DC_LAYER(__LAYER__)                       ((__LAYER__) < MAX_LAYER)
#define IS_DC_HSPOL(__HSPOL__)                       (((__HSPOL__) == DC_HSPOLARITY_AL)\
                                                        || ((__HSPOL__) == DC_HSPOLARITY_AH))
#define IS_DC_VSPOL(__VSPOL__)                       (((__VSPOL__) == DC_VSPOLARITY_AL)\
                                                        || ((__VSPOL__) == DC_VSPOLARITY_AH))
#define IS_DC_DEPOL(__DEPOL__)                       (((__DEPOL__) == DC_DEPOLARITY_AL)\
                                                        || ((__DEPOL__) ==  DC_DEPOLARITY_AH))
#define IS_DC_HFP(__HFP__)                           ((__HFP__) <= 0xFFFFU)   
#define IS_DC_VFP(__VFP__)                           ((__VFP__) <= 0xFFFFU)   
#define IS_DC_HBL(__HBL__)                           ((__HBL__) <= 0xFFFFU)   
#define IS_DC_VBL(__VBL__)                           ((__VBL__) <= 0xFFFFU)   
#define IS_DC_HBP(__HBP__)                           ((__HBP__) <= 0xFFFFU)   
#define IS_DC_VBP(__VBP__)                           ((__VBP__) <= 0xFFFFU)                                                         
#define IS_DC_DPI_FORMAT(__FORMAT__)                 (((__FORMAT__) == DC_DPI_FORMAT_RGB888)\
                                                        || ((__FORMAT__) ==  DC_DPI_FORMAT_RGB666_CFG1)\
                                                        || ((__FORMAT__) ==  DC_DPI_FORMAT_RGB666_CFG2)\
                                                        || ((__FORMAT__) ==  DC_DPI_FORMAT_RGB565_CFG1)\
                                                        || ((__FORMAT__) ==  DC_DPI_FORMAT_RGB565_CFG2)\
                                                        || ((__FORMAT__) ==  DC_DPI_FORMAT_RGB565_CFG3))
#define IS_DC_DBI_FORMAT(__FORMAT__)                 (((__FORMAT__) == DC_DBI_FORMAT_RGB332)\
                                                        || ((__FORMAT__) ==  DC_DBI_FORMAT_RGB444)\
                                                        || ((__FORMAT__) ==  DC_DBI_FORMAT_RGB565)\
                                                        || ((__FORMAT__) ==  DC_DBI_FORMAT_RGB666_OPT1)\
                                                        || ((__FORMAT__) ==  DC_DBI_FORMAT_RGB666_OPT2)\
                                                        || ((__FORMAT__) ==  DC_DBI_FORMAT_RGB888_OPT1)\
                                                        || ((__FORMAT__) ==  DC_DBI_FORMAT_RGB888_OPT2)) 
#define IS_DC_DBI_WIDTH(__WIDTH__)                   (((__WIDTH__) == DC_WIDTH_8)\
                                                        || ((__WIDTH__) ==  DC_WIDTH_9)\
                                                        || ((__WIDTH__) ==  DC_WIDTH_16)) 
#define IS_DC_DBI_LINEINTERVAL(__INTERVAL__)         ((__INTERVAL__) <= 0xFFFFU) 
#define IS_DC_DBI_FRAMEINTERVAL(__INTERVAL__)        ((__INTERVAL__) <= 0xFFFFU) 
#define IS_DC_DBI_CS_MANAGEMENT(__CSM__)             (((__CSM__) == DC_CS_HARD)\
                                                        || ((__CSM__) ==  DC_CS_SOFT)) 
#define IS_DC_DBI_CS_POL(__POL__)                    (((__POL__) == DC_CS_POL_HIGH)\
                                                        || ((__POL__) ==  DC_CS_POL_LOW))                                                                                                                 
#define IS_DC_INTERFACE(__INTERFACE__)               (((__INTERFACE__) == DC_INTERFACE_DPI)\
                                                        || ((__INTERFACE__) ==  DC_INTERFACE_DBI))
#define IS_DC_RESOLUTION(__RES__)                    ((__RES__) <= 0xFFFFU) 
#define IS_DC_PREDIV(__PREDIV__)                     ((__PREDIV__) <= 0x1FU) 
#define IS_DC_DITHER(__DITHER__)                     (((__DITHER__) == DC_DITHER_DISABLE)\
                                                        || ((__DITHER__) ==  DC_DITHER_18BIT)\
                                                        || ((__DITHER__) ==  DC_DITHER_16BIT)\
                                                        || ((__DITHER__) ==  DC_DITHER_15BIT))  
#define IS_DC_LAYER_SIZE(__SIZE__)                   ((__SIZE__) <= 0xFFFFU)                                                         
#define IS_DC_LAYER_FORMAT(__FORMAT__)               (((__FORMAT__) == DC_LAYER_FORMAT_LUT8)\
                                                        || ((__FORMAT__) ==  DC_LAYER_FORMAT_RGBA5551)\
                                                        || ((__FORMAT__) ==  DC_LAYER_FORMAT_ABGR8888)\
                                                        || ((__FORMAT__) ==  DC_LAYER_FORMAT_RGB332)\
                                                        || ((__FORMAT__) ==  DC_LAYER_FORMAT_RGB565)\
                                                        || ((__FORMAT__) ==  DC_LAYER_FORMAT_BGRA8888)\
                                                        || ((__FORMAT__) ==  DC_LAYER_FORMAT_L8)\
                                                        || ((__FORMAT__) ==  DC_LAYER_FORMAT_RGB888)\
                                                        || ((__FORMAT__) ==  DC_LAYER_FORMAT_RGBA8888)\
                                                        || ((__FORMAT__) ==  DC_LAYER_FORMAT_ARGB8888)\
                                                        || ((__FORMAT__) ==  DC_LAYER_FORMAT_PYC4)\
                                                        || ((__FORMAT__) ==  DC_LAYER_FORMAT_PYC6)\
                                                        || ((__FORMAT__) ==  DC_LAYER_FORMAT_PYC6A)\
                                                        || ((__FORMAT__) ==  DC_LAYER_FORMAT_RGBA4444)\
                                                        || ((__FORMAT__) ==  DC_LAYER_FORMAT_ARGB4444)\
                                                        || ((__FORMAT__) ==  DC_LAYER_FORMAT_PYC12)\
                                                        || ((__FORMAT__) ==  DC_LAYER_FORMAT_PYC12A))
#define IS_DC_ALPHA(__ALPHA__)                        ((__ALPHA__) <= 0xFFU)   
#define IS_DC_LAYER_ALPHA_MODE(__MODE__)              (((__MODE__) == DC_LAYER_PIXEL_ALPHA)\
                                                        || ((__MODE__) ==  DC_LAYER_PREMUL_GLOBAL_ALPHA)\
                                                        || ((__MODE__) ==  DC_LAYER_FORCE_GLOBAL_ALPHA)) 
#define IS_DC_LAYER_BLENDING_DST_FACTOR(__FACTOR__)   (((__FACTOR__) == DC_BLEND_DST_ZERO)\
                                                        || ((__FACTOR__) ==  DC_BLEND_DST_ONE)\
                                                        || ((__FACTOR__) ==  DC_BLEND_DST_SRCALPHA)\
                                                        || ((__FACTOR__) ==  DC_BLEND_DST_GLBALPHA)\
                                                        || ((__FACTOR__) ==  DC_BLEND_DST_SRCGBLALPHA)\
                                                        || ((__FACTOR__) ==  DC_BLEND_DST_INVSRCALPHA)\
                                                        || ((__FACTOR__) ==  DC_BLEND_DST_INVGBLALPHA)\
                                                        || ((__FACTOR__) ==  DC_BLEND_DST_INVSRCGBLALPHA)\
                                                        || ((__FACTOR__) ==  DC_BLEND_DST_DSTALPHA)\
                                                        || ((__FACTOR__) ==  DC_BLEND_DST_INVDSTALPHA)) 
#define IS_DC_LAYER_BLENDING_SRC_FACTOR(__FACTOR__)   (((__FACTOR__) == DC_BLEND_SRC_ZERO)\
                                                        || ((__FACTOR__) ==  DC_BLEND_SRC_ONE)\
                                                        || ((__FACTOR__) ==  DC_BLEND_SRC_SRCALPHA)\
                                                        || ((__FACTOR__) ==  DC_BLEND_SRC_GLBALPHA)\
                                                        || ((__FACTOR__) ==  DC_BLEND_SRC_SRCGBLALPHA)\
                                                        || ((__FACTOR__) ==  DC_BLEND_SRC_INVSRCALPHA)\
                                                        || ((__FACTOR__) ==  DC_BLEND_SRC_INVGBLALPHA)\
                                                        || ((__FACTOR__) ==  DC_BLEND_SRC_INVSRCGBLALPHA)\
                                                        || ((__FACTOR__) ==  DC_BLEND_SRC_DSTALPHA)\
                                                        || ((__FACTOR__) ==  DC_BLEND_SRC_INVDSTALPHA)) 
#define IS_DC_LAYER_PRELOAD(__PRELOAD__)              (((__PRELOAD__) == DC_PRELOAD_DISABLE)\
                                                        || ((__PRELOAD__) ==  DC_PRELOAD_ENABLE))                                                                                                                                                                        
/**
  * @}
  */

/* Private functions ---------------------------------------------------------*/
/** @defgroup DC_Private_Functions DC Private Functions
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

#endif /* DC */

#ifdef __cplusplus
}
#endif

#endif /* PY32H859_HAL_DC_H */

