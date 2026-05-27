/**
  ******************************************************************************
  * @file    py32h859_hal_dcmi.h
  * @author  MCD Application Team
  * @brief   Header file of DCMI HAL module.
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
#ifndef __PY32H859_HAL_DCMI_H__
#define __PY32H859_HAL_DCMI_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "py32h859_hal_def.h"

#if defined (DCMI)

/** @addtogroup PY32H859_HAL_Driver
  * @{
  */

/** @addtogroup DCMI DCMI
  * @brief DCMI HAL module driver
  * @{
  */

/* Exported types ------------------------------------------------------------*/
/** @defgroup DCMI_Exported_Types DCMI Exported Types
  * @{
  */
/**
  * @brief  HAL DCMI State structures definition
  */
typedef enum
{
  HAL_DCMI_STATE_RESET             = 0x00U,  /*!< DCMI not yet initialized or disabled  */
  HAL_DCMI_STATE_READY             = 0x01U,  /*!< DCMI initialized and ready for use    */
  HAL_DCMI_STATE_BUSY              = 0x02U,  /*!< DCMI internal processing is ongoing   */
  HAL_DCMI_STATE_TIMEOUT           = 0x03U,  /*!< DCMI timeout state                    */
  HAL_DCMI_STATE_ERROR             = 0x04U,  /*!< DCMI error state                      */
  HAL_DCMI_STATE_SUSPENDED         = 0x05U   /*!< DCMI suspend state                    */
} HAL_DCMI_StateTypeDef;
/**
 * @}
 */

/**
  * @brief   DCMI input format definition
  */
typedef enum {
  DCMI_INPUT_FORMAT_RGB565           = 0x00, /* RGB565 */
  DCMI_INPUT_FORMAT_JPEG             = 0x01, /* JPEG */
  DCMI_INPUT_FORMAT_YUYV422         = 0x02, /* YUYV422 */
  DCMI_INPUT_FORMAT_RAW             = 0x03, /* RAW */
  // DCMI_INPUT_FORMAT_YUV422_TEST  = 0x04, /* 800x600 cfg */
  // DCMI_INPUT_FORMAT_YUV422_BK     = 0x05, 
  // DCMI_INPUT_FORMAT_YUV422_UXGA  = 0x06, 
  // DCMI_INPUT_FORMAT_YUV420       = 0x07, /* ????? */
} DCMI_Input_Format_e;
/**
 * @}
 */

/**
  * @brief   DCMI output format definition
  */
typedef enum {
  DCMI_OUTPUT_FORMAT_RGB565         = 0x00, /* !<  */ 
  DCMI_OUTPUT_FORMAT_YUYV422         = 0x01, /* !<  */
  DCMI_OUTPUT_FORMAT_YUV422SP        = 0x02, /* !<  */
  DCMI_OUTPUT_FORMAT_YUV420SP        = 0x03, /* !<  */
  DCMI_OUTPUT_FORMAT_RAW            = 0x04, /* !<  */
  DCMI_OUTPUT_FORMAT_JPEG            = 0x05, /* !<  */
} DCMI_Output_Format_e;
/**
 * @}
 */

/** @defgroup DCMI_JPEG_MODE
 * @{
 */
typedef enum {
  DCMI_JPEG_MODE_0                   = 0x0, /* !< jpeg mode 0 */
  DCMI_JPEG_MODE_1                  = 0x1, /* !< Jpeg mode 1 */
  DCMI_JPEG_MODE_VALID              = 0x2, /* !<             */
} DCMI_JPEG_Mode_e;
/**
 * @}
 */


/** @defgroup DCMI_Synchronization_Mode DCMI Synchronization Mode
 * @{
 */
#define DCMI_SYNCHRO_HARDWARE        (((uint32_t)0x00000000U)) /*!< Hardware synchronization data capture (frame/line         \
                                                                   start/stop) is synchronized with the HSYNC/VSYNC signals */
#define DCMI_SYNCHRO_EMBEDDED        (0x00000001U)             /*!< Embedded synchronization data capture is synchronized     \
                                                                   with synchronization codes embedded in the data flow */
#define DCMI_SYNCHRO_JPEG           (0x00000002U)
typedef enum {
  DCMI_SyncMode_Hardware            = 0x0, /* !< */
  DCMI_SyncMode_Embedded            = 0x1, /* !< */
  DCMI_SyncMode_Jpeg                = 0x2, /* !< */
} DCMI_SyncMode_e;

/**
  * @}
  */



/**
  * @brief   DCMI synchronization code configuration
  */
typedef struct
{
  uint32_t fs_code; /*!< Specifies the code of the frame start delimiter. */
  uint32_t ls_code;  /*!< Specifies the code of the line start delimiter.  */
  uint32_t le_code;    /*!< Specifies the code of the line end delimiter.    */
  uint32_t fe_code;   /*!< Specifies the code of the frame end delimiter.   */
  uint16_t to;     /* !< timeout (SYNC_CODE_CTRL[15:8]) */
} DCMI_CodesInitTypeDef;

// software sync config
typedef struct {
  uint32_t fs_code; /* !< Frame start sync code (eg.BT656 0xFF0000XY) */
  uint32_t ls_code; /* !< line start sync code */
  uint32_t le_code; /* !< line end sync code */
  uint32_t fe_code; /* !< frame end sync code */
  uint8_t to;      /* !< timeout (SYNC_CODE_CTRL[15:8]) */
} DCMI_SwSyncTypeDef;

// JPEG config
typedef struct {
  uint8_t  mode;         /* !< jpeg mode selection, refer to @DCMI_JPEG_Mode_e */  
  uint8_t  to;      /* !< timeout (SYNC_CODE_CTRL[15:8]) */
  uint32_t soi_code;     /* !< Frame start sync code (JPEG SOI mark, eg.0xFFD8) */
  uint32_t eoi_code;     /* !< frame end sync code (JPEG EOI mark, eg. 0xFFD9) */
} DCMI_JpegCfgTypeDef;


typedef struct {
  uint16_t crop_en;
  uint16_t v_total;           /* !< VSYNC total size,(actual-1) */
  uint16_t h_total;           /* !< HSYNC total size,(actual-1) */
  uint16_t v_active;          /* !< active vsync size,(actual-1) */
  uint16_t h_active;          /* !< active hsync size,(actual-1) */
  uint16_t v_start;           /* !< active vsync start position,(actual-1) */
  uint16_t h_start;           /* !< active hsync start position,(actual-1) */
} DCMI_WindowCfg;

/**
  * @brief   DCMI Embedded Synchronisation UNMASK Init structure definition
  */
typedef struct
{
  uint8_t FrameStartUnmask; /*!< Specifies the frame start delimiter unmask. */
  uint8_t LineStartUnmask;  /*!< Specifies the line start delimiter unmask.  */
  uint8_t LineEndUnmask;    /*!< Specifies the line end delimiter unmask.    */
  uint8_t FrameEndUnmask;   /*!< Specifies the frame end delimiter unmask.   */
} DCMI_SyncUnmaskTypeDef;
/**
  * @brief   DCMI Init structure definition
  */
typedef struct
{
  DCMI_SyncMode_e  SynchroMode;         /*!< Specifies the Synchronization Mode: Hardware or Embedded.
                                            This parameter can be a value of @ref DCMI_Synchronization_Mode */

  uint32_t  PCKPolarity;                /*!< Specifies the Pixel clock polarity: Falling or Rising.
                                             This parameter can be a value of @ref DCMI_PIXCK_Polarity       */

  uint32_t  VSPolarity;                 /*!< Specifies the Vertical synchronization polarity: High or Low.
                                             This parameter can be a value of @ref DCMI_VSYNC_Polarity       */

  uint32_t  HSPolarity;                 /*!< Specifies the Horizontal synchronization polarity: High or Low.
                                             This parameter can be a value of @ref DCMI_HSYNC_Polarity       */
  
  DCMI_JPEG_Mode_e jpeg_mode;           /*!< Specifies the JPEG mode: Mode0 or Mode1.
                                             This parameter can be a value of @ref DCMI_JPEG_Mode_e */

  DCMI_WindowCfg crop_cfg;

} DCMI_InitTypeDef;

/**
  * @brief  DCMI handle Structure definition
  */
#if (USE_HAL_DCMI_REGISTER_CALLBACKS == 1)
typedef struct  __DCMI_HandleTypeDef
#else
typedef struct
#endif /* USE_HAL_DCMI_REGISTER_CALLBACKS */
{
  DCMI_TypeDef                  *Instance;           /*!< DCMI Register base address   */

  DCMI_InitTypeDef              Init;                /*!< DCMI parameters              */

  HAL_LockTypeDef               Lock;                /*!< DCMI locking object          */
  __IO HAL_DCMI_StateTypeDef    State;               /*!< DCMI state                   */

  DCMI_Input_Format_e in_fmt; /* !< sensor input format(0: RGB, 1: YUV) */
  uint8_t pix_fmt;               /* !< pixel format */
  uint8_t pix_width;            /* !< pixel width (0:8bit, 1:10bit, 2:12bit) */
  uint8_t interl_planar;          /* !< 1: planar, 0: interleave */
  uint8_t yuv422_420;            /* !< YUV format (0: YUV422, 1: YUV420) */

  DCMI_Output_Format_e out_fmt;
    

  uint8_t dma_ch0_en /* dma_y_en */;  /* !< DMA Y/AXI module enable(0/1) */
  uint8_t dma_ch1_en /* dma_uv_en */; /* !< DMA UV module enable(0/1) */


    uint32_t frm0_y;    /* !< frame base address Y buffer0 , byte unit, at least 8pixel align */
    uint32_t frm1_y;    /* !< frame base address Y buffer1 , byte unit, at least 8pixel align */
    uint32_t frm0_uv;   /* !< frame base address UV buffer0 , byte unit, at least 8pixel align */
    uint32_t frm1_uv;   /* !< frame base address UV buffer1 , byte unit, at least 8pixel align */
  

  __IO uint32_t                 ErrorCode;           /*!< DCMI Error code              */

#if (USE_HAL_DCMI_REGISTER_CALLBACKS == 1)
  void (* FrameEventCallback)(struct __DCMI_HandleTypeDef *hdcmi);       /*!< DCMI Frame Event Callback */
  void (* VsyncRisEventCallback)(struct __DCMI_HandleTypeDef *hdcmi);       /*!< DCMI Vsync Event Callback */
  void (* LineRisEventCallback)(struct __DCMI_HandleTypeDef *hdcmi);        /*!< DCMI Line Event Callback  */
  void (* ErrorCallback)(struct __DCMI_HandleTypeDef *hdcmi);            /*!< DCMI Error Callback       */
  void (* MspInitCallback)(struct __DCMI_HandleTypeDef *hdcmi);          /*!< DCMI Msp Init callback    */
  void (* MspDeInitCallback)(struct __DCMI_HandleTypeDef *hdcmi);        /*!< DCMI Msp DeInit callback  */
#endif  /* USE_HAL_DCMI_REGISTER_CALLBACKS */
} DCMI_HandleTypeDef;

#if (USE_HAL_DCMI_REGISTER_CALLBACKS == 1)
/**
  * @brief  HAL DCMI Callback ID enumeration definition
  */
typedef enum
{
  HAL_DCMI_FRAME_EVENT_CB_ID        = 0x00U,    /*!< DCMI Frame Event Callback ID */
  HAL_DCMI_VSYNC_RIS_EVENT_CB_ID    = 0x01U,    /*!< DCMI Vsync Event Callback ID */
  HAL_DCMI_LINE_RIS_EVENT_CB_ID     = 0x02U,    /*!< DCMI Line Event Callback ID  */
  HAL_DCMI_ERROR_CB_ID              = 0x03U,    /*!< DCMI Error Callback ID       */
  HAL_DCMI_MSPINIT_CB_ID            = 0x04U,    /*!< DCMI MspInit callback ID     */
  HAL_DCMI_MSPDEINIT_CB_ID          = 0x05U     /*!< DCMI MspDeInit callback ID   */

} HAL_DCMI_CallbackIDTypeDef;
/**
 * @}
 */

/**
  * @brief  HAL DCMI Callback pointer definition
  */
typedef void (*pDCMI_CallbackTypeDef)(DCMI_HandleTypeDef *hdcmi); /*!< pointer to a DCMI callback function */
#endif /* USE_HAL_DCMI_REGISTER_CALLBACKS */
/**
  * @}
  */

/* Exported constants --------------------------------------------------------*/

/** @defgroup DCMI_Exported_Constants DCMI Exported Constants
  * @{
  */

/** @defgroup DCMI_Error_Code DCMI Error Code
  * @{
  */
#define HAL_DCMI_ERROR_NONE             ((uint32_t)0x00000000U)  /*!< No error              */
#define HAL_DCMI_ERROR_OVR              ((uint32_t)0x00000001U)  /*!< Overrun error         */
#define HAL_DCMI_ERROR_SYNC             ((uint32_t)0x00000002U)  /*!< Synchronization error */
#define HAL_DCMI_ERROR_TIMEOUT          ((uint32_t)0x00000020U)  /*!< Timeout error         */
#define HAL_DCMI_ERROR_DMA              ((uint32_t)0x00000040U)  /*!< DMA error             */
#if (USE_HAL_DCMI_REGISTER_CALLBACKS == 1)
#define HAL_DCMI_ERROR_INVALID_CALLBACK ((uint32_t)0x00000080U)  /*!< Invalid callback error */
#endif /* USE_HAL_DCMI_REGISTER_CALLBACKS */
/**
  * @}
  */


/** @defgroup DCMI_SYNC_CODE
 * @{
 */
#define DCMI_SYNC_CODE_BT656_FS         ((uint32_t)0xFF0000A0) /* !< BT656 frame start */
#define DCMI_SYNC_CODE_BT656_LS         ((uint32_t)0xFF0000B0) /* !< BT656 line start */
#define DCMI_SYNC_CODE_BT656_FE         ((uint32_t)0xFF0000D0) /* !< BT656 frame start */
#define DCMI_SYNC_CODE_BT656_LE         ((uint32_t)0xFF0000C0) /* !< BT656 line end */

#define DCMI_SYNC_CODE_JPEG_SOI         ((uint32_t)0xFFD8) /* !< JPEG SOI mark */
#define DCMI_SYNC_CODE_JPEG_EOI         ((uint32_t)0xFFD9) /* !< JPEG EOI mark */
/**
 * @}
 */

/** @defgroup DCMI_VALUE
 * @{
 */
#define DCMI_VALUE_DISABLE               ((uint32_t)((uint32_t)0x00000000U))
#define DCMI_VALUE_ENABLE               ((uint32_t)!(DCMI_VALUE_DISABLE))
/**
 * @}
 */

/** @defgroup DCMI_PIXCK_Polarity DCMI PIXCK Polarity
  * @{
  */
#define DCMI_PCKPOLARITY_FALLING    ((uint32_t)((uint32_t)0x00000000U))      /*!< Pixel clock active on Falling edge */
#define DCMI_PCKPOLARITY_RISING     ((uint32_t)DCMI_CR_PIXCKPOL)  /*!< Pixel clock active on Rising edge  */
/**
  * @}
  */

/** @defgroup DCMI_VSYNC_Polarity DCMI VSYNC Polarity
  * @{
  */
#define DCMI_VSPOLARITY_LOW         ((uint32_t)((uint32_t)0x00000000U))     /*!< Vertical synchronization active Low  */
#define DCMI_VSPOLARITY_HIGH        ((uint32_t)DCMI_CR_VSYNCPOL)  /*!< Vertical synchronization active High */

/**
  * @}
  */

/** @defgroup DCMI_HSYNC_Polarity DCMI HSYNC Polarity
  * @{
  */
#define DCMI_HSPOLARITY_LOW     ((uint32_t)((uint32_t)0x00000000U))     /*!< Horizontal synchronization active Low  */
#define DCMI_HSPOLARITY_HIGH    ((uint32_t)DCMI_CR_HSYNCPOL)  /*!< Horizontal synchronization active High */
/**
  * @}
  */

/** @defgroup DCMI_MODE_JPEG DCMI MODE JPEG
  * @{
  */
#define DCMI_JPEG_MODE_DISABLE   ((uint32_t)((uint32_t)0x00000000U))    /*!< Mode JPEG Disabled  */
#define DCMI_JPEG_MODE_ENABLE    ((uint32_t)DCMI_SCCR_JPEGEN)  /*!< Mode JPEG Enabled   */
/**
  * @}
  */


/** @defgroup DCMI_Extended_Data_Mode DCMI Extended Data Mode
  * @{
  */
#define DCMI_INPUT_DATA_LENGTH_8B   ((uint32_t)0x00000000U)  /*!< Capture 8-bit data on each pixel clock  */
#define DCMI_INPUT_DATA_LENGTH_10B  ((uint32_t)DCMI_PIXFMTCR_PIXWIDTH_0)  /*!< Capture 10-bit data on each pixel clock */
#define DCMI_INPUT_DATA_LENGTH_12B  ((uint32_t)DCMI_PIXFMTCR_PIXWIDTH_1)  /*!< Capture 12-bit data on each pixel clock */
#define DCMI_INPUT_DATA_LENGTH_MASK ((uint32_t)(DCMI_PIXFMTCR_PIXWIDTH_1 | DCMI_PIXFMTCR_PIXWIDTH_0))
/**
  * @}
  */


/** @defgroup DCMI_Input_Data_Mapping_Mode
  * @{
  */
#define DCMI_INPUT_DATA_MAPPING_12B     ((uint32_t)((uint32_t)0x00000000U))   /*!< Interface captures 8-bit data on every pixel clock  */
#define DCMI_INPUT_DATA_MAPPING_10B      ((uint32_t)DCMI_PIXFMTCR_MAPPING_0)  /*!< Interface captures 10-bit data on every pixel clock */
#define DCMI_INPUT_DATA_MAPPING_8B      ((uint32_t)DCMI_PIXFMTCR_MAPPING_1)  /*!< Interface captures 12-bit data on every pixel clock */
#define DCMI_INPUT_DATA_MAPPING_MASK    ((uint32_t)(DCMI_PIXFMTCR_MAPPING_1 | DCMI_PIXFMTCR_MAPPING_0))
/**
  * @}
  */


/** @defgroup DCMI_INPUT_DATA_WIDTH
 * @{
 */
#define DCMI_INPUT_DATA_WIDTH_8 0
#define DCMI_INPUT_DATA_WIDTH_10 1
#define DCMI_INPUT_DATA_WIDTH_12 2
/**
 * @}
 */

/** @defgroup DCMI_INPUT_FORMAT_MIPI_MODE
 * @{
 */
#define DCMI_INPUT_FORMAT_MIPI_GBRGBR 0
#define DCMI_INPUT_FORMAT_MIPI_GRBGRB 1
#define DCMI_INPUT_FORMAT_MIPI_BGRBGR 2
#define DCMI_INPUT_FORMAT_MIPI_RGBRGB 3
#define DCMI_INPUT_FORMAT_MIPI_BRGBRG 4
#define DCMI_INPUT_FORMAT_MIPI_RBGRBG 5
#define DCMI_INPUT_FORMAT_MIPI_BGRBGR2 7 //???
/**
 * @}
 */

/** @defgroup DCMI_INPUT_FORMAT_YUV422_MODE
 * @{
 */
#define DCMI_INPUT_FORMAT_YUV422_YUYV 0
#define DCMI_INPUT_FORMAT_YUV422_YVYU 1
#define DCMI_INPUT_FORMAT_YUV422_UYVY 2
#define DCMI_INPUT_FORMAT_YUV422_VYUY 3
/**
 * @}
 */

/** @defgroup DCMI_INPUT_FORMAT_YUV420_MODE
 * @{
 */
#define DCMI_INPUT_FORMAT_YUV420_YYYY_YUYV 0
#define DCMI_INPUT_FORMAT_YUV420_YYYY_YVYU 1
#define DCMI_INPUT_FORMAT_YUV420_YYYY_UYVY 2
#define DCMI_INPUT_FORMAT_YUV420_YYYY_VYUY 3
#define DCMI_INPUT_FORMAT_YUV420_YUYV_YYYY 4
#define DCMI_INPUT_FORMAT_YUV420_YVYU_YYYY 5
#define DCMI_INPUT_FORMAT_YUV420_UYVY_YYYY 6
#define DCMI_INPUT_FORMAT_YUV420_VYUY_YYYY 7  //???
/**
 * @}
 */

/** @defgroup DCMI_INPUT_FORMAT_CROP
 * @{
 */
#define DCMI_OUTPUT_CROP_DISABLE     ((uint32_t)0x00000000U)
#define DCMI_OUTPUT_CROP_ENABLE     ((uint32_t)DCMI_CR_CROPEN)
/**
 * @}
 */

///** @defgroup DCMI_INPUT_FORMAT_YUV420_MODE
// * @{
// */
//#define DCMI_PIXEL_FORMAT_WIN_CTRL_Pos (12U)
//#define DCMI_PIXEL_FORMAT_WIN_CTRL_Msk (0x7UL << DCMI_PIXEL_FORMAT_WIN_CTRL_Pos) /*!< 0x00007000 */
//#define DCMI_PIXEL_FORMAT_WIN_CTRL     DCMI_PIXEL_FORMAT_WIN_CTRL_Msk

//#define DCMI_PIXEL_FORMAT_WIN_CTRL_0 (0x1UL << DCMI_PIXEL_FORMAT_WIN_CTRL_Pos) /*!< 0x00001000 */
//#define DCMI_PIXEL_FORMAT_WIN_CTRL_1 (0x2UL << DCMI_PIXEL_FORMAT_WIN_CTRL_Pos) /*!< 0x00002000 */
//#define DCMI_PIXEL_FORMAT_WIN_CTRL_3 (0x3UL << DCMI_PIXEL_FORMAT_WIN_CTRL_Pos) /*!< 0x00003000 */
//#define DCMI_PIXEL_FORMAT_WIN_CTRL_4 (0x4UL << DCMI_PIXEL_FORMAT_WIN_CTRL_Pos) /*!< 0x00004000 */
//#define DCMI_PIXEL_FORMAT_WIN_CTRL_5 (0x5UL << DCMI_PIXEL_FORMAT_WIN_CTRL_Pos) /*!< 0x00005000 */
//#define DCMI_PIXEL_FORMAT_WIN_CTRL_6 (0x6UL << DCMI_PIXEL_FORMAT_WIN_CTRL_Pos) /*!< 0x00006000 */
//#define DCMI_PIXEL_FORMAT_WIN_CTRL_7 (0x7UL << DCMI_PIXEL_FORMAT_WIN_CTRL_Pos) /*!< 0x00007000 */
///**
// * @}
// */

///** @defgroup DCMI_EXTRA_DMA_ALIGN
// * @{
// */
//#define DCMI_EXTRA_DMA_ALIGN_COMPACT 0 /* !< compact arrangement */
//#define DCMI_EXTRA_DMA_ALIGN_16BIT_H 1 /* !< 16bit aligned high complementary zero */
//#define DCMI_EXTRA_DMA_ALIGN_16BIT_L 2 /* !< 16bit aligned low complementary zero */
///**
// * @}
// */

///** @defgroup DCMI_DMA_ARB_MODE
// * @{
// */
//#define DCMI_DMA_ARB_MODE_0 0 /* !< priority configured by cpu */
//#define DCMI_DMA_ARB_MODE_1 1 /* !< weight+round-robin */
///**
// * @}
// */


/* DCMI_CTRL(0x0) register */
#define DCMI_CTRL_DMA_SOFT_RESET_DISABLE ((uint32_t)0x00000000U)
#define DCMI_CTRL_DMA_SOFT_RESET_ENABLE ((uint32_t)DCMI_CR_DMARST)

#define DCMI_CTRL_PIXEL_CLK_IN_DISABLE ((uint32_t)0x00000000U)
#define DCMI_CTRL_PIXEL_CLK_IN_ENABLE ((uint32_t)DCMI_CR_PIXCKEN)

#define DCMI_CTRL_DMA_WR_RESET_DISABLE ((uint32_t)0x00000000U)
#define DCMI_CTRL_DMA_WR_RESET_ENABLE ((uint32_t)DCMI_CR_DMAWRRST)

#define DCMI_CTRL_DMA_RD_RESET_DISABLE ((uint32_t)0x00000000U)
#define DCMI_CTRL_DMA_RD_RESET_ENABLE ((uint32_t)DCMI_CR_DMARDRST)

#define DCMI_CTRL_CAPTURE_DISABLE ((uint32_t)0x00000000U)
#define DCMI_CTRL_CAPTURE_ENABLE ((uint32_t)DCMI_CR_CAPTURE)

#define DCMI_CTRL_AUTO_FLUSH_DISABLE ((uint32_t)0x00000000U)
#define DCMI_CTRL_AUTO_FLUSH_ENABLE ((uint32_t)DCMI_CR_AUTOFLUSH)

#define DCMI_CTRL_DMA_Y_MODULE_DISABLE ((uint32_t)0x00000000U)
#define DCMI_CTRL_DMA_Y_MODULE_ENABLE ((uint32_t)DCMI_CR_DMAC0EN)

#define DCMI_CTRL_DMA_UV_MODULE_DISABLE ((uint32_t)0x00000000U)
#define DCMI_CTRL_DMA_UV_MODULE_ENABLE ((uint32_t)DCMI_CR_DMAC1EN)

#define DCMI_CTRL_WIN_MODULE_DISABLE ((uint32_t)0x00000000U)
#define DCMI_CTRL_WIN_MODULE_ENABLE ((uint32_t)DCMI_CR_CROPEN)

// #define DCMI_CTRL_VSYNC_HSYNC_OUTPUT_DISABLE       ((uint32_t)0x00000000U)
// #define DCMI_CTRL_VSYNC_HSYNC_OUTPUT_ENABLE        ((uint32_t)DCMI_CTRL_SYNC_OUTPUT_ENABLE)

#define DCMI_CTRL_AXI_8BIT_SWAP_DISABLE   ((uint32_t)0x00000000U)
#define DCMI_CTRL_AXI_8BIT_SWAP_ENABLE     ((uint32_t)DCMI_CR_BYTESWP)

/* DCMI_PIXEL_FORMAT(0x4) register */
#define DCMI_DATA_MODE_BYPASS ((uint32_t)0x00000000U)          /* !< data is pass through the modele  */
#define DCMI_DATA_MODE_YUV     ((uint32_t)DCMI_PIXFMTCR_MODE)

#define DCMI_SENSOR_INPUT_FORMAT_YUYV422 ((uint32_t)0x00000000U)
#define DCMI_SENSOR_INPUT_FORMAT_YUYV420 ((uint32_t)DCMI_PIXFMTCR_YUVFRMIN)

//#define DCMI_PIXEL_FORMAT_PIXEL_WIDTH_8BIT ((uint32_t)0x00000000U)
//#define DCMI_PIXEL_FORMAT_PIXEL_WIDTH_10BIT ((uint32_t)DCMI_PIXFMTCR_PIXWIDTH_0)
//#define DCMI_PIXEL_FORMAT_PIXEL_WIDTH_12BIT ((uint32_t)DCMI_PIXFMTCR_PIXWIDTH_1)

#define DCMI_SENSOR_PIXEL_FORMAT_YUV422_YUYV ((uint32_t)0x00000000U)
#define DCMI_SENSOR_PIXEL_FORMAT_YUV422_YVYU ((uint32_t)DCMI_PIXFMTCR_PIXFMT_0)
#define DCMI_SENSOR_PIXEL_FORMAT_YUV422_UYVY ((uint32_t)DCMI_PIXFMTCR_PIXFMT_1)
#define DCMI_SENSOR_PIXEL_FORMAT_YUV422_VYUY ((uint32_t)(DCMI_PIXFMTCR_PIXFMT_1 | DCMI_PIXFMTCR_PIXFMT_0))

#define DCMI_SENSOR_PIXEL_FORMAT_YUV420_YYYY_YUYV ((uint32_t)0x00000000U)
#define DCMI_SENSOR_PIXEL_FORMAT_YUV420_YYYY_YVYU ((uint32_t)DCMI_PIXFMTCR_PIXFMT_0)
#define DCMI_SENSOR_PIXEL_FORMAT_YUV420_YYYY_UYVY ((uint32_t)DCMI_PIXFMTCR_PIXFMT_1)
#define DCMI_SENSOR_PIXEL_FORMAT_YUV420_YYYY_VYUY ((uint32_t)(DCMI_PIXFMTCR_PIXFMT_1 | DCMI_PIXFMTCR_PIXFMT_0))
#define DCMI_SENSOR_PIXEL_FORMAT_YUV420_YUYV_YYYY ((uint32_t)DCMI_PIXFMTCR_PIXFMT_2)
#define DCMI_SENSOR_PIXEL_FORMAT_YUV420_YVYU_YYYY ((uint32_t)(DCMI_PIXFMTCR_PIXFMT_2 | DCMI_PIXFMTCR_PIXFMT_0))
#define DCMI_SENSOR_PIXEL_FORMAT_YUV420_UYVY_YYYY ((uint32_t)(DCMI_PIXFMTCR_PIXFMT_2 | DCMI_PIXFMTCR_PIXFMT_1))
#define DCMI_SENSOR_PIXEL_FORMAT_YUV420_VYUY_YYYY ((uint32_t)(DCMI_PIXFMTCR_PIXFMT_2 | DCMI_PIXFMTCR_PIXFMT_1 | DCMI_PIXFMTCR_PIXFMT_0))
#define DCMI_SENSOR_PIXEL_FORMAT_MASK              ((uint32_t)(DCMI_PIXFMTCR_PIXFMT_2 | DCMI_PIXFMTCR_PIXFMT_1 | DCMI_PIXFMTCR_PIXFMT_0))

// output configure
#define DCMI_FRAME_OUTPUT_FORMAT_YUV422SP    ((uint32_t)0x00000000U)
#define DCMI_FRAME_OUTPUT_FORMAT_YUV420SP   ((uint32_t)DCMI_PIXFMTCR_YUVFMT)

#define DCMI_FRAME_OUTPUT_SWAP_UV_DISABLE  ((uint32_t)0x00000000U)
#define DCMI_FRAME_OUTPUT_SWAP_UV_ENABLE  ((uint32_t)0x01<<16)

#define DCMI_PIXEL_FORMAT_WIN_CTRL_VSYNC_HVALID     ((uint32_t)0x00000000U)
#define DCMI_PIXEL_FORMAT_WIN_CTRL_VSYNC_HSYNC       ((uint32_t)DCMI_PIXFMTCR_WINCTRL_0)
#define DCMI_PIXEL_FORMAT_WIN_CTRL_VVALID_HVALID     ((uint32_t)DCMI_PIXFMTCR_WINCTRL_1)
#define DCMI_PIXEL_FORMAT_WIN_CTRL_VVALID_HSYNC     ((uint32_t)(DCMI_PIXFMTCR_WINCTRL_1 | DCMI_PIXFMTCR_WINCTRL_0))
#define DCMI_PIXEL_FORMAT_WIN_CTRL_VSYNC_DATA_ENABLE ((uint32_t)DCMI_PIXFMTCR_WINCTRL_2)
#define DCMI_PIXEL_FORMAT_WIN_CTRL_VVALID_DATA_ENABLE ((uint32_t)(DCMI_PIXFMTCR_WINCTRL_2 | DCMI_PIXFMTCR_WINCTRL_0))
#define DCMI_PIXEL_FORMAT_WIN_CTRL_VVALID           ((uint32_t)(DCMI_PIXFMTCR_WINCTRL_2 | DCMI_PIXFMTCR_WINCTRL_1))
#define DCMI_PIXEL_FORMAT_WIN_CTRL_VSYNC             ((uint32_t)(DCMI_PIXFMTCR_WINCTRL_2 | DCMI_PIXFMTCR_WINCTRL_1 | DCMI_PIXFMTCR_WINCTRL_0))
#define DCMI_PIXEL_FORMAT_WIN_CTRL_MASK             ((uint32_t)(DCMI_PIXFMTCR_WINCTRL_2 | DCMI_PIXFMTCR_WINCTRL_1 | DCMI_PIXFMTCR_WINCTRL_0))

/* DCMI_INTERRUPT(0x18) register */
#define DCMI_INTERRUPT_OUTPUT_POLARITY_LOW   ((uint32_t)0x00000000U)
#define DCMI_INTERRUPT_OUTPUT_POLARITY_HIGH   ((uint32_t)DCMI_IER_INTPOL)

/* DCMI_EXTRAS_CTL(0x54) register */
#define DCMI_EXTRAS_CTL_CODE_VERSION_OLD_CODE ((uint32_t)0x00000000U)
#define DCMI_EXTRAS_CTL_CODE_VERSION_NEW_CODE ((uint32_t)0x00000001U)

#define DCMI_EXTRAS_CTL_CODE_LOSS_DATA_DISABLE ((uint32_t)0x00000000U)
#define DCMI_EXTRAS_CTL_CODE_LOSS_DATA_ENABLE  ((uint32_t)0x00000040U)

#define DCMI_EXTRAS_CTL_JPEG_DAT_SEL_DISABLE  ((uint32_t)0x00000000U)
#define DCMI_EXTRAS_CTL_JPEG_DAT_SEL_ENABLE    ((uint32_t)0x00000080U)

#define DCMI_EXTRAS_CTL_VEND_PLUS_DISABLE      ((uint32_t)0x00000000U)
#define DCMI_EXTRAS_CTL_VEND_PLUS_ENABLE      ((uint32_t)0x00000100U)

#define DCMI_EXTRAS_CTL_DELAY_ONE_CLOCK_DISABLE      ((uint32_t)0x00000000U)
#define DCMI_EXTRAS_CTL_DELAY_ONE_CLOCK_ENABLE      ((uint32_t)0x00000400U)



///** @defgroup DCMI_Window_Coordinate DCMI Window Coordinate
//  * @{
//  */
//#define DCMI_WINDOW_COORDINATE    (0x3FFFU)  /*!< Window coordinate */

///**
//  * @}
//  */

/** @defgroup DCMI_Window_Height DCMI Window Height
  * @{
  */
#define DCMI_WINDOW_COORDINATE (0x3FFFU)  /*!< Window coordinate */
#define DCMI_WINDOW_HEIGHT    (0x1FFFU)  /*!< Window Height */

/**
  * @}
  */

/** @defgroup DCMI_interrupt_sources
  * @{
  */
  #define DCMI_IT_FRAME_END           ((uint32_t)DCMI_IER_FEIE)    /*!< Capture complete interrupt      */
  #define DCMI_IT_OVR                 ((uint32_t)DCMI_IER_OVRIE)      /*!< Overrun interrupt               */
  #define DCMI_IT_EMB_MODE_1_ERR      ((uint32_t)DCMI_IER_SWMD1ERRIE)      /*!< Synchronization error interrupt */
  #define DCMI_IT_EMB_MODE_2_TO       ((uint32_t)DCMI_IER_SWMD2TOIE)      /*!< Synchronization error interrupt */
  #define DCMI_IT_EMB_MODE_2_ERR      ((uint32_t)DCMI_IER_SWMD2ERRIE)      /*!< Synchronization error interrupt */
  #define DCMI_IT_JPEG_ERR            ((uint32_t)DCMI_IER_JPEGERRIE)      /*!< Synchronization error interrupt */
  #define DCMI_IT_VSYNC_VLD           ((uint32_t)DCMI_IER_VSYNCVLDIE)    /*!< VSYNC interrupt                 */
  #define DCMI_IT_LINE_VLD            ((uint32_t)DCMI_IER_HSYNCVLDIE)     /*!< Line interrupt                  */
  #define DCMI_IT_MASK_ALL            ((uint32_t)0x0000FF00)
/**
  * @}
  */

/** @defgroup DCMI_Flags DCMI Flags
  * @{
  */

/**
  * @brief   DCMI SR register
  */
#define DCMI_IT_STA_DMACH0_PUSH_ERR     ((uint32_t)DCMI_ISR_DMAC0PSHERR) /* !< */
#define DCMI_IT_STA_DMACH0_FRAME_END     ((uint32_t)DCMI_ISR_DMAC0FE)     /* !< */
#define DCMI_IT_STA_DMACH1_PUSH_ERR     ((uint32_t)DCMI_ISR_DMAC1PSHERR) /* !< */
#define DCMI_IT_STA_DMACH1_FRAME_END     ((uint32_t)DCMI_ISR_DMAC1FE)     /* !< */

#define DCMI_IT_STA_JPEG_ERR             ((uint32_t)DCMI_ISR_JPEGERR)     /* !< */
#define DCMI_IT_STA_JPEG_ERR_TO         ((uint32_t)DCMI_ISR_JPEGERR_0)   /* !< */
#define DCMI_IT_STA_JPEG_ERR_CODE       ((uint32_t)DCMI_ISR_JPEGERR_1)   /* !< */

#define DCMI_IT_STA_SWSYNC_ERR           ((uint32_t)DCMI_ISR_SWSYNCERR) /* !< priority configured by cpu */
#define DCMI_IT_STA_SWSYNC_TO            ((uint32_t)DCMI_ISR_SWSYNCTO) /* !< weight+round-robin */
#define DCMI_IT_STA_VSYNC_VALID          ((uint32_t)DCMI_ISR_VSYNCVAD) /* !< weight+round-robin */
#define DCMI_IT_STA_HSYNC_VALID          ((uint32_t)DCMI_ISR_HSYNCVAD) /* !< weight+round-robin */

#define DCMI_IT_STA_VSYNCRI             ((uint32_t)DCMI_ISR_VSYNCVAD) /*!< VSYNC interrupt flag                  */
#define DCMI_IT_STA_LINERI              ((uint32_t)DCMI_ISR_HSYNCVAD) /*!< Line interrupt flag                   */

/**
  * @brief   DCMI RIS register
  */
#define DCMI_RAW_STA_ERR_DEC     DCMI_SCCR_SYNCERRF    /* !< xxx */
#define DCMI_RAW_STA_SWFIELD     DCMI_SCCR_SWFIELDF    /* !< xxx */
#define DCMI_RAW_STA_SWHSYNC     DCMI_SCCR_SWHSYNCF    /* !< xxx */
#define DCMI_RAW_STA_SWVSYNC     DCMI_SCCR_SWVSYNCF    /* !< xxx */
#define DCMI_RAW_STA_HSYNC_DEC   DCMI_SCCR_HSYNCDECF /* !< xxx */
#define DCMI_RAW_STA_VSYNC_DEC   DCMI_SCCR_VSYNCDECF /* !< xxx */
#define DCMI_RAW_STA_SWSYNC_TO   DCMI_SCCR_SWSYNCTOF /* !< xxx */

// dma raw status
#define DCMI_DMA_RAW_STA_CH0_FE     DCMI_DMAC0SR_FE /* !< xxx */
#define DCMI_DMA_RAW_STA_CH0_REQFE   DCMI_DMAC0SR_REQFE /* !< xxx */

#define DCMI_DMA_RAW_STA_CH1_FE     DCMI_DMAC1SR_FE /* !< xxx */
#define DCMI_DMA_RAW_STA_CH1_REQFE   DCMI_DMAC1SR_REQFE /* !< xxx */ 
/**
  * @}
  */

/**
  * @brief   DCMI ICR register
  */
#define DCMI_IT_CLEAR_FRAME_END_BIT           ((uint32_t)DCMI_IER_CFEIF)  /*!< DCMI Frame capture complete masked interrupt status */
#define DCMI_IT_CLEAR_OVR_BIT                 ((uint32_t)DCMI_IER_COVRIF  )  /*!< DCMI Overrun masked interrupt status                */
#define DCMI_IT_CLEAR_EMB_MODE_1_ERR_BIT      ((uint32_t)DCMI_IER_CSWMD1ERRIF  )  /*!< DCMI Synchronization error masked interrupt status  */
#define DCMI_IT_CLEAR_EMB_MODE_2_TO_BIT       ((uint32_t)DCMI_IER_CSWMD2TOIF  )  /*!< DCMI Synchronization error masked interrupt status  */
#define DCMI_IT_CLEAR_EMB_MODE_2_ERR_BIT      ((uint32_t)DCMI_IER_CSWMD2ERRIF  )  /*!< DCMI Synchronization error masked interrupt status  */
#define DCMI_IT_CLEAR_JPEG_ERR_BIT            ((uint32_t)DCMI_IER_CJPEGERRIF  )  /*!< DCMI Synchronization error masked interrupt status  */
#define DCMI_IT_CLEAR_VSYNC_VLD_BIT           ((uint32_t)DCMI_IER_CVSYNCVLDIF)  /*!< DCMI VSYNC masked interrupt status                  */
#define DCMI_IT_CLEAR_LINE_VLD_BIT            ((uint32_t)DCMI_IER_CHSYNCVLDIF )  /*!< DCMI Line masked interrupt status                   */
#define DCMI_IT_CLEAR_ALL                      ((uint32_t)0x000000FF)

#define DCMI_IT_DEC_ERR_BIT                   ((uint32_t)DCMI_SCCR_CINTF)        /*!<                      */
/**
  * @}
  */


///**
//  * @}
//  */

/**
  * @}
  */

/* Exported macro ------------------------------------------------------------*/
/** @defgroup DCMI_Exported_Macros DCMI Exported Macros
  * @{
  */

/** @brief Reset DCMI handle state
  * @param  __HANDLE__ specifies the DCMI handle.
  * @retval None
  */
#if (USE_HAL_DCMI_REGISTER_CALLBACKS == 1)
#define __HAL_DCMI_RESET_HANDLE_STATE(__HANDLE__)  do{                                             \
                                                       (__HANDLE__)->State = HAL_DCMI_STATE_RESET; \
                                                       (__HANDLE__)->MspInitCallback = NULL;       \
                                                       (__HANDLE__)->MspDeInitCallback = NULL;     \
                                                     } while(0)
#else
#define __HAL_DCMI_RESET_HANDLE_STATE(__HANDLE__) ((__HANDLE__)->State = HAL_DCMI_STATE_RESET)
#endif /* USE_HAL_DCMI_REGISTER_CALLBACKS */

/**
  * @brief  Enable the DCMI.
  * @param  __HANDLE__ DCMI handle
  * @retval None
  */
#define __HAL_DCMI_ENABLE(__HANDLE__)    ((__HANDLE__)->Instance->CR |= DCMI_CR_PIXCKEN)

/**
  * @brief  Disable the DCMI.
  * @param  __HANDLE__ DCMI handle
  * @retval None
  */
#define __HAL_DCMI_DISABLE(__HANDLE__)   ((__HANDLE__)->Instance->CR &= ~(DCMI_CR_PIXCKEN))
                                                     
                                                     
/**
  * @brief  Start capture.
  * @param  __HANDLE__ DCMI handle
  * @retval None
  */
#define __HAL_DCMI_CAPTURE_START(__HANDLE__)    ((__HANDLE__)->Instance->CR |= DCMI_CR_CAPTURE)

/**
  * @brief  Disable the DCMI.
  * @param  __HANDLE__ DCMI handle
  * @retval None
  */
#define __HAL_DCMI_CAPTURE_STOP(__HANDLE__)   ((__HANDLE__)->Instance->CR &= ~(DCMI_CR_CAPTURE))

/* Interrupt & Flag management */
/**
  * @brief  Get the DCMI pending flag.
  * @param  __HANDLE__ DCMI handle
  * @param  __FLAG__ Get the specified flag.
  *         This parameter can be one of the following values (no combination allowed)
  *            @arg DCMI_IT_STA_DMACH0_PUSH_ERR: 
  *            @arg DCMI_IT_STA_DMACH0_FRAME_END: 
  *            @arg DCMI_IT_STA_DMACH1_PUSH_ERR: 
  *            @arg DCMI_IT_STA_DMACH1_FRAME_END: 
  *            @arg DCMI_IT_STA_JPEG_ERR: 
  *            @arg DCMI_IT_STA_JPEG_ERR_TO: 
  *            @arg DCMI_IT_STA_JPEG_ERR_CODE: 
  *            @arg DCMI_IT_STA_SWSYNC_ERR: 
  *            @arg DCMI_IT_STA_SWSYNC_TO: 
  *            @arg DCMI_IT_STA_VSYNC_VALID: 
  *            @arg DCMI_IT_STA_HSYNC_VALID: 
  *
  *            @arg DCMI_RAW_STA_ERR_DEC: 
  *            @arg DCMI_RAW_STA_SWFIELD: 
  *            @arg DCMI_RAW_STA_SWHSYNC:
  *            @arg DCMI_RAW_STA_SWVSYNC:
  *            @arg DCMI_RAW_STA_HSYNC_DEC:
  *            @arg DCMI_RAW_STA_VSYNC_DEC:
  *            @arg DCMI_RAW_STA_SWSYNC_TO:
  * @retval The state of FLAG.
  */
// #define __HAL_DCMI_GET_FLAG(__HANDLE__, __FLAG__)\
//   ((((__FLAG__) & (DCMI_SR_INDEX|DCMI_MIS_INDEX)) == 0x0)? ((__HANDLE__)->Instance->RIS & (__FLAG__)) :\
//    (((__FLAG__) & DCMI_SR_INDEX) == 0x0)? ((__HANDLE__)->Instance->MIS & (__FLAG__)) :\
//    ((__HANDLE__)->Instance->SR & (__FLAG__)))

#define __HAL_DCMI_GET_FLAG(__HANDLE__, __FLAG__) ((__HANDLE__)->Instance->ISR & (__FLAG__))

/**
  * @brief  Get the DCMI Ris flag.
  * @param  __HANDLE__ DCMI handle
  * @param  __FLAG__ Get the specified flag.
  *         This parameter can be one of the following values (no combination allowed)
  *            @arg DCMI_RAW_STA_ERR_DEC: 
  *            @arg DCMI_RAW_STA_SWFIELD: 
  *            @arg DCMI_RAW_STA_SWHSYNC:
  *            @arg DCMI_RAW_STA_SWVSYNC:
  *            @arg DCMI_RAW_STA_HSYNC_DEC:
  *            @arg DCMI_RAW_STA_VSYNC_DEC:
  *            @arg DCMI_RAW_STA_SWSYNC_TO:
  * @retval The state of FLAG.
  */
#define __HAL_DCMI_GET_RIS_FLAG(__HANDLE__, __FLAG__) ((__HANDLE__)->Instance->SCCR & (__FLAG__))

// /**
//   * @brief  Get the DCMI DMA Ris flag.
//   * @param  __HANDLE__ DCMI handle
//   * @param  __FLAG__ Get the specified flag.
//   *         This parameter can be one of the following values (no combination allowed)
//   *            @arg DCMI_DMA_RAW_STA_CH0_FE: 
//   *            @arg DCMI_DMA_RAW_STA_CH0_REQFE: 
//   *            @arg DCMI_DMA_RAW_STA_CH1_FE:
//   *            @arg DCMI_DMA_RAW_STA_CH1_REQFE:
//   * @retval The state of FLAG.
//   */
// #define __HAL_DCMI_GET_DMA_RIS_FLAG(__HANDLE__, __FLAG__) ((__HANDLE__)->Instance->SCCR & (__FLAG__))

/**
  * @brief  Clear the DCMI pending flags.
  * @param  __HANDLE__ DCMI handle
  * @param  __FLAG__ specifies the flag to clear.
  *         This parameter can be any combination of the following values:
  *            @arg DCMI_IT_CLEAR_FRAME_END_BIT: Frame capture complete flag mask
  *            @arg DCMI_IT_CLEAR_OVR_BIT: Overflow flag mask
  *            @arg DCMI_IT_CLEAR_EMB_MODE_1_ERR_BIT: Synchronization error flag mask
  *            @arg DCMI_IT_CLEAR_EMB_MODE_2_TO_BIT: 
  *            @arg DCMI_IT_CLEAR_EMB_MODE_2_ERR_BIT: 
  *            @arg DCMI_IT_CLEAR_JPEG_ERR_BIT: 
  *            @arg DCMI_IT_CLEAR_VSYNC_VLD_BIT: VSYNC flag mask
  *            @arg DCMI_IT_CLEAR_LINE_VLD_BIT: Line flag mask
  *
  *            @arg DCMI_IT_DEC_ERR_BIT: 
  * @retval None
  */
#define __HAL_DCMI_CLEAR_FLAG(__HANDLE__, __FLAG__) ((__HANDLE__)->Instance->IER |= (__FLAG__))
#define __HAL_DCMI_CLEAR_DEC_ERR_FLAG(__HANDLE__) ((__HANDLE__)->Instance->SCCR |= (DCMI_IT_DEC_ERR_BIT))

/**
  * @brief  Enable the specified DCMI interrupts.
  * @param  __HANDLE__    DCMI handle
  * @param  __INTERRUPT__ specifies the DCMI interrupt sources to be enabled.
  *         This parameter can be any combination of the following values:
  *            @arg DCMI_IT_FRAME_END: Frame capture complete interrupt mask
  *            @arg DCMI_IT_OVR: Overflow interrupt mask
  *            @arg DCMI_IT_EMB_MODE_1_ERR: Synchronization error interrupt mask
  *            @arg DCMI_IT_EMB_MODE_2_TO: Synchronization error interrupt mask
  *            @arg DCMI_IT_EMB_MODE_2_ERR: Synchronization error interrupt mask
  *            @arg DCMI_IT_JPEG_ERR: Synchronization error interrupt mask
  *            @arg DCMI_IT_VSYNC_VLD: VSYNC interrupt mask
  *            @arg DCMI_IT_LINE_VLD: Line interrupt mask
  * @retval None
  */
#define __HAL_DCMI_ENABLE_IT(__HANDLE__, __INTERRUPT__) ((__HANDLE__)->Instance->IER &= ~(__INTERRUPT__))

/**
  * @brief  Disable the specified DCMI interrupts.
  * @param  __HANDLE__ DCMI handle
  * @param  __INTERRUPT__ specifies the DCMI interrupt sources to be enabled.
  *         This parameter can be any combination of the following values:
  *            @arg DCMI_IT_FRAME_END: Frame capture complete interrupt mask
  *            @arg DCMI_IT_OVR: Overflow interrupt mask
  *            @arg DCMI_IT_EMB_MODE_1_ERR: Synchronization error interrupt mask
  *            @arg DCMI_IT_EMB_MODE_2_TO: Synchronization error interrupt mask
  *            @arg DCMI_IT_EMB_MODE_2_ERR: Synchronization error interrupt mask
  *            @arg DCMI_IT_JPEG_ERR: Synchronization error interrupt mask
  *            @arg DCMI_IT_VSYNC_VLD: VSYNC interrupt mask
  *            @arg DCMI_IT_LINE_VLD: Line interrupt mask
  * @retval None
  */
#define __HAL_DCMI_DISABLE_IT(__HANDLE__, __INTERRUPT__) ((__HANDLE__)->Instance->IER |= (__INTERRUPT__))

/**
  * @brief  Check whether the specified DCMI interrupt has occurred or not.
  * @param  __HANDLE__ DCMI handle
  * @param  __INTERRUPT__ specifies the DCMI interrupt source to check.
  *         This parameter can be one of the following values:
  *            @arg DCMI_IT_FRAME: Frame capture complete interrupt mask
  *            @arg DCMI_IT_OVF: Overflow interrupt mask
  *            @arg DCMI_IT_ERR: Synchronization error interrupt mask
  *            @arg DCMI_IT_VSYNC: VSYNC interrupt mask
  *            @arg DCMI_IT_LINE: Line interrupt mask
  * @retval The state of INTERRUPT.
  */
#define __HAL_DCMI_GET_IT_SOURCE(__HANDLE__, __INTERRUPT__) ((__HANDLE__)->Instance->MISR & (__INTERRUPT__))

/**
  * @}
  */

/* Exported functions --------------------------------------------------------*/
/** @addtogroup DCMI_Exported_Functions DCMI Exported Functions
  * @{
  */

/** @addtogroup DCMI_Exported_Functions_Group1 Initialization and Configuration functions
  * @{
  */
/* Initialization and de-initialization functions *****************************/
HAL_StatusTypeDef HAL_DCMI_Get_Default_Configuration(DCMI_HandleTypeDef *hdcmi, DCMI_WindowCfg* win, uint32_t y0, uint32_t y1);
HAL_StatusTypeDef HAL_DCMI_Init(DCMI_HandleTypeDef *hdcmi);
HAL_StatusTypeDef HAL_DCMI_DeInit(DCMI_HandleTypeDef *hdcmi);
void       HAL_DCMI_MspInit(DCMI_HandleTypeDef *hdcmi);
void       HAL_DCMI_MspDeInit(DCMI_HandleTypeDef *hdcmi);

/* Callbacks Register/UnRegister functions  ***********************************/
#if (USE_HAL_DCMI_REGISTER_CALLBACKS == 1)
HAL_StatusTypeDef HAL_DCMI_RegisterCallback(DCMI_HandleTypeDef *hdcmi, HAL_DCMI_CallbackIDTypeDef CallbackID,
                                            pDCMI_CallbackTypeDef pCallback);
HAL_StatusTypeDef HAL_DCMI_UnRegisterCallback(DCMI_HandleTypeDef *hdcmi, HAL_DCMI_CallbackIDTypeDef CallbackID);
#endif /* USE_HAL_DCMI_REGISTER_CALLBACKS */
/**
  * @}
  */

/** @addtogroup DCMI_Exported_Functions_Group2 IO operation functions
  * @{
  */
/* IO operation functions *****************************************************/
HAL_StatusTypeDef HAL_DCMI_Start_Capture(DCMI_HandleTypeDef *hdcmi);
HAL_StatusTypeDef HAL_DCMI_Stop(DCMI_HandleTypeDef *hdcmi);
HAL_StatusTypeDef HAL_DCMI_Suspend(DCMI_HandleTypeDef *hdcmi);
HAL_StatusTypeDef HAL_DCMI_Resume(DCMI_HandleTypeDef *hdcmi);
void       HAL_DCMI_ErrorCallback(DCMI_HandleTypeDef *hdcmi);
void       HAL_DCMI_LineRisEventCallback(DCMI_HandleTypeDef *hdcmi);
void       HAL_DCMI_FrameEventCallback(DCMI_HandleTypeDef *hdcmi);
void       HAL_DCMI_VsyncRisEventCallback(DCMI_HandleTypeDef *hdcmi);
void       HAL_DCMI_IRQHandler(DCMI_HandleTypeDef *hdcmi);
/**
  * @}
  */

/** @addtogroup DCMI_Exported_Functions_Group3 Peripheral Control functions
  * @{
  */
/* Peripheral Control functions ***********************************************/
//HAL_StatusTypeDef     HAL_DCMI_ConfigCrop(DCMI_HandleTypeDef *hdcmi, uint32_t X0, uint32_t Y0, uint32_t XSize, uint32_t YSize);
HAL_StatusTypeDef     HAL_DCMI_EnableCrop(DCMI_HandleTypeDef *hdcmi);
HAL_StatusTypeDef     HAL_DCMI_DisableCrop(DCMI_HandleTypeDef *hdcmi);
HAL_StatusTypeDef     HAL_DCMI_ConfigSyncUnmask(DCMI_HandleTypeDef *hdcmi, const DCMI_SyncUnmaskTypeDef *SyncUnmask);

/**
  * @}
  */

/** @addtogroup DCMI_Exported_Functions_Group4 Peripheral State functions
  * @{
  */
/* Peripheral State functions *************************************************/
HAL_DCMI_StateTypeDef HAL_DCMI_GetState(const DCMI_HandleTypeDef *hdcmi);
uint32_t              HAL_DCMI_GetError(const DCMI_HandleTypeDef *hdcmi);
/**
  * @}
  */

/**
  * @}
  */

/* Private types -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private constants ---------------------------------------------------------*/
/** @defgroup DCMI_Private_Constants DCMI Private Constants
  * @{
  */

/**
  * @}
  */
/* Private macro -------------------------------------------------------------*/
/** @defgroup DCMI_Private_Macros DCMI Private Macros
  * @{
  */
#define IS_DCMI_SYNCHRO(MODE)(((MODE) == DCMI_SyncMode_Hardware) || \
                                   ((MODE) == DCMI_SyncMode_Embedded) || \
                                   ((MODE) == DCMI_SyncMode_Jpeg))

#define IS_DCMI_PCKPOLARITY(POLARITY)(((POLARITY) == DCMI_PCKPOLARITY_FALLING) || \
                                      ((POLARITY) == DCMI_PCKPOLARITY_RISING))

#define IS_DCMI_VSPOLARITY(POLARITY)(((POLARITY) == DCMI_VSPOLARITY_LOW) || \
                                     ((POLARITY) == DCMI_VSPOLARITY_HIGH))

#define IS_DCMI_HSPOLARITY(POLARITY)(((POLARITY) == DCMI_HSPOLARITY_LOW) || \
                                     ((POLARITY) == DCMI_HSPOLARITY_HIGH))

#define IS_DCMI_MODE_JPEG(JPEG_MODE)(((JPEG_MODE) == DCMI_JPEG_MODE_0) || \
                                     ((JPEG_MODE) == DCMI_JPEG_MODE_1) || \
                                     ((JPEG_MODE) == DCMI_JPEG_MODE_VALID))

#define IS_DCMI_EXTENDED_DATA(DATA)(((DATA) == DCMI_INPUT_DATA_LENGTH_8B)  || \
                                    ((DATA) == DCMI_INPUT_DATA_LENGTH_10B) || \
                                    ((DATA) == DCMI_INPUT_DATA_LENGTH_12B))

#define IS_DCMI_WINDOW_COORDINATE(COORDINATE) ((COORDINATE) <= DCMI_WINDOW_COORDINATE)

#define IS_DCMI_WINDOW_HEIGHT(HEIGHT) ((HEIGHT) <= DCMI_WINDOW_HEIGHT)

/**
  * @}
  */

/* Private functions ---------------------------------------------------------*/
/** @addtogroup DCMI_Private_Functions DCMI Private Functions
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
#endif /* DCMI */

#ifdef __cplusplus
}
#endif

#endif /* __PY32H859_HAL_DCMI_H__ */
