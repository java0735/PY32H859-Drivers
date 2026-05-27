/**
  ******************************************************************************
  * @file    py32h859_hal_dmah.h
  * @author  MCU Application Team
  * @brief   Header file of DMA HAL module.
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __PY32H859_HAL_DMAH_H
#define __PY32H859_HAL_DMAH_H

#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "py32h859_hal_def.h"

/** @addtogroup PY32H859_HAL_Driver
  * @{
  */

/** @addtogroup DMAH
  * @{
  */

/* Exported types ------------------------------------------------------------*/

/** @defgroup DMAH_Exported_Types DMAH Exported Types
  * @{
  */

/**
  * @brief  DMAH Configuration Structure definition
  */
typedef struct
{
  uint32_t CSAR;
  uint32_t CDAR;
  uint32_t LLP;
  uint32_t CCRL;
  uint32_t CCRH;
  uint32_t RESERVED1;
  uint32_t RESERVED2;
}DMAH_LLITypeDef;

typedef struct
{
  uint32_t Direction;                 /*!< Specifies transfer direction.
                                           This parameter can be a value of @ref DMAH_Data_transfer_direction
                                           @note This configuration is is used for DMAH_DMAFC_CIRCULAR、DMAH_DMAFC_NORMAL 、DMAH_PERFC mode and not for DMAH_DMAFC_LLI mode
                                           @note In DMAH_DMAFC_CIRCULAR or DMAH_DMAFC_NORMAL mode, it can be configured as DMAH_MEM_TO_MEM_DMAFC、DMAH_MEM_TO_PER_DMAFC、
                                                 DMAH_PER_TO_MEM_DMAFC、DMAH_PER_TO_PER_DMAFC.
                                           @note In DMAH_PERFC mode, it can be configured as DMAH_PER_TO_MEM_PERFC、DMAH_PER_TO_PER_SPERFC、DMAH_MEM_TO_PER_PERFC、
                                                 DMAH_PER_TO_PER_DPERFC. */
  
  uint32_t SrcWidth;                  /*!< Specifies source transfer width.
                                           This parameter can be a value of @ref DMAH_Source_Transfer_Width 
                                           @note This configuration is is used for DMAH_DMAFC_CIRCULAR、DMAH_DMAFC_NORMAL、DMAH_PERFC mode and not for DMAH_DMAFC_LLI mode */
  
  uint32_t DstWidth;                  /*!< Specifies destination transfer width.
                                           This parameter can be a value of @ref DMAH_Destination_Transfer_Width
                                           @note This configuration is is used for DMAH_DMAFC_CIRCULAR、DMAH_DMAFC_NORMAL、DMAH_PERFC mode and not for DMAH_DMAFC_LLI mode */
  
  uint32_t SrcBurstLen;               /*!< Specifies source burst transaction length.
                                           This parameter can be a value of @ref DMAH_Source_Burst_Transaction_Length
                                           @note This configuration is for peripheral，not for memory
                                           @note This configuration is is used for DMAH_DMAFC_CIRCULAR、DMAH_DMAFC_NORMAL、DMAH_PERFC mode and not for DMAH_DMAFC_LLI mode */
  
  uint32_t DstBurstLen;               /*!< Specifies destination burst transaction length.
                                           This parameter can be a value of @ref DMAH_Destination_Burst_Transaction_Length 
                                           @note This configuration is for peripheral，not for memory
                                           @note This configuration is is used for DMAH_DMAFC_CIRCULAR、DMAH_DMAFC_NORMAL、DMAH_PERFC mode and not for DMAH_DMAFC_LLI mode */

  uint32_t SrcInc;                    /*!< Specifies source address increment.
                                           This parameter can be a value of @ref DMAH_Source_Address_Increment
                                           @note This configuration is is used for DMAH_DMAFC_CIRCULAR、DMAH_DMAFC_NORMAL、DMAH_PERFC mode and not for DMAH_DMAFC_LLI mode */
  
  uint32_t DstInc;                   /*!< Specifies destination address increment.
                                           This parameter can be a value of @ref DMAH_Destination_Address_Increment
                                           @note This configuration is is used for DMAH_DMAFC_CIRCULAR、DMAH_DMAFC_NORMAL、DMAH_PERFC mode and not for DMAH_DMAFC_LLI mode */
  
  uint32_t Mode;                      /*!< Specifies the operation mode of the DMAH Channelx.
                                           This parameter can be a value of @ref DMAH_mode 
                                           @note In circular mode, the maximum circular transfer length does not exceed 4095.*/
  
  uint32_t SrcReload;                 /*!< Specifies whether source reload is enabled.
                                           This parameter can be a value of @ref DMAH_Source_Reload
                                           @note This configuration is used for DMAH_DMAFC_CIRCULAR 、DMAH_DMAFC_LLI mode and not for DMAH_DMAFC_NORMAL、DMAH_PERFC mode
                                           @note For DMAH_DMAFC_CIRCULAR mode, SrcReload and DstReload Cannot be configured to disable at the same time */
  
  uint32_t DstReload;                 /*!< Specifies whether destination reload is enabled.
                                           This parameter can be a value of @ref DMAH_Destination_Reload
                                           @note This configuration is used for DMAH_DMAFC_CIRCULAR 、DMAH_DMAFC_LLI mode and not for DMAH_DMAFC_NORMAL、DMAH_PERFC mode
                                           @note For DMAH_DMAFC_CIRCULAR mode, SrcReload and DstReload Cannot be configured to disable at the same time */
  
  uint32_t SrcHandshakeType;          /*!< Specifies source handshake type.
                                           This parameter can be a value of @ref DMAH_Source_Handshake_Type
                                           @note This configuration is for peripheral，not for memory */
  
  uint32_t DstHandshakeType;          /*!< Specifies destination handshake type.
                                           This parameter can be a value of @ref DMAH_Destination_Handshake_Type
                                           @note This configuration is for peripheral，not for memory */
  
  uint32_t Priority;                  /*!< Specifies channel priority.
                                           This parameter can be a value of @ref DMAH_Priority_level */
  
  uint32_t BlockMaxLen;               /*!<  Specifies the maximum length of a block.
                                            This parameter must be a number between Min_Data = 1 and Max_Data = 4095.
                                            Macro DMAH_BLOCK_DEFAULT_MAX_LEN is the default maximum length of a block.
                                             @note This configuration is for DMAH_DMAFC_NORMAL mode,not for DMAH_DMAFC_CIRCULAR、DMAH_DMAFC_LLI、DMAH_PERFC mode */
  
  DMAH_LLITypeDef *LLIPTR;            /*!<  Pointer to first LLI.
                                            @note This configuration is is used for DMAH_DMAFC_LLI mode and not for DMAH_DMAFC_CIRCULAR、DMAH_DMAFC_NORMAL、DMAH_PERFC mode */
                                            
  uint32_t LMS;                       /*!<  LLI master interface for the first block.
                                            This parameter can be a value of @ref DMAH_LLI_LMS
                                            @note This configuration is is used for DMAH_DMAFC_LLI mode and not for DMAH_DMAFC_CIRCULAR、DMAH_DMAFC_NORMAL、DMAH_PERFC mode */
                                            
  uint32_t SrcLLPEn;                  /*!<  Specifies whether the source LLP for the first block is enabled.
                                            This parameter can be a value of @ref DMAH_SRC_LLP_EN
                                            @note This configuration is is used for DMAH_DMAFC_LLI mode and not for DMAH_DMAFC_CIRCULAR、DMAH_DMAFC_NORMAL、DMAH_PERFC mode */
                                            
  uint32_t DstLLPEn;                  /*!<  Specifies whether the destination LLP for the first block is enabled.
                                            This parameter can be a value of @ref DMAH_DST_LLP_EN
                                            @note This configuration is is used for DMAH_DMAFC_LLI mode and not for DMAH_DMAFC_CIRCULAR、DMAH_DMAFC_NORMAL、DMAH_PERFC mode */
                         

} DMAH_InitTypeDef;

/**
  * @brief  HAL DMAH State structures definition
  */
typedef enum
{
  HAL_DMAH_STATE_RESET             = 0x00U,  /*!< DMAH not yet initialized or disabled    */
  HAL_DMAH_STATE_READY             = 0x01U,  /*!< DMAH initialized and ready for use      */
  HAL_DMAH_STATE_BUSY              = 0x02U,  /*!< DMAH process is ongoing                 */
  HAL_DMAH_STATE_TIMEOUT           = 0x03U   /*!< DMAH timeout state                      */
}HAL_DMAH_StateTypeDef;

/**
  * @brief  HAL DMAH Error Code structure definition
  */
typedef enum
{
  HAL_DMAH_FULL_TRANSFER           = 0x00U,    /*!< Full transfer     */
  HAL_DMAH_HALF_BLOCK_TRANSFER     = 0x01U     /*!< Half block Transfer     */
}HAL_DMAH_LevelCompleteTypeDef;

/** 
  * @brief  HAL DMAH Callback ID structure definition
  */
typedef enum
{
  HAL_DMAH_XFER_CPLT_CB_ID            = 0x00U,    /*!< DMAH transfer complete     */
  HAL_DMAH_XFER_BLOCK_CPLT_CB_ID      = 0x01U,    /*!< DMAH block transfer complete     */
  HAL_DMAH_XFER_HALFBLOCK_CPLT_CB_ID  = 0x02U,    /*!< DMAH half block transfer complete     */
  HAL_DMAH_XFER_SRCTRAN_CPLT_CB_ID    = 0x03U,    /*!< DMAH source transaction complete     */
  HAL_DMAH_XFER_DSTTRAN_CPLT_CB_ID    = 0x04U,    /*!< DMAH destination transaction complete     */
  HAL_DMAH_XFER_ERROR_CB_ID           = 0x05U,    /*!< Error             */
  HAL_DMAH_XFER_ABORT_CB_ID           = 0x06U,    /*!< Abort             */
  HAL_DMAH_XFER_ALL_CB_ID             = 0x07U     /*!< All               */
    
}HAL_DMAH_CallbackIDTypeDef;

/** 
  * @brief  DMAH handle Structure definition
  */
typedef struct __DMAH_HandleTypeDef
{
  DMAH_Channel_TypeDef   *Instance;                       /*!< Register base address                  */
  
  DMAH_InitTypeDef       Init;                            /*!< DMAH communication parameters           */ 
  
  HAL_LockTypeDef       Lock;                            /*!< DMAH locking object                     */  
  
  HAL_DMAH_StateTypeDef  State;                           /*!< DMAH transfer state                     */
  
  void                  *Parent;                                                      /*!< Parent object state                    */  
  
  void                  (* XferCpltCallback)( struct __DMAH_HandleTypeDef * hdmah);          /*!< DMAH transfer complete callback         */
  
  void                  (* XferBlockCpltCallback)( struct __DMAH_HandleTypeDef * hdmah);     /*!< DMAH block transfer complete callback         */
  
  void                  (* XferHalfBlockCpltCallback)( struct __DMAH_HandleTypeDef * hdmah); /*!< DMAH half block transfer complete callback         */
  
  void                  (* XferSrcTranCpltCallback)( struct __DMAH_HandleTypeDef * hdmah);   /*!< DMAH source transaction complete callback         */
  
  void                  (* XferDstTranCpltCallback)( struct __DMAH_HandleTypeDef * hdmah);   /*!< DMAH destination transaction complete callback         */
  
  void                  (* XferErrorCallback)( struct __DMAH_HandleTypeDef * hdmah);         /*!< DMA transfer error callback            */

  void                  (* XferAbortCallback)( struct __DMAH_HandleTypeDef * hdmah);         /*!< DMAH transfer abort callback            */  
  
  __IO uint32_t         ErrorCode;                                                    /*!< DMAH Error code                         */

  DMAH_TypeDef            *DmahBaseAddress;                                             /*!< DMAH Channel Base Address               */
  
  uint32_t               ChannelIndex;                                                /*!< DMAH Channel Index                      */  
  
  __IO uint32_t          BlockNum;                                                    /* Number of blocks to be transfered */
  
  __IO uint32_t          RemainLen;                                                   /* Length remaining to be transfered (not enough for one block length) */

} DMAH_HandleTypeDef;    
/**
  * @}
  */

/* Exported constants --------------------------------------------------------*/

/** @defgroup DMAH_Exported_Constants DMAH Exported Constants
  * @{
  */

/** @defgroup DMAH_Error_Code DMAH Error Code
  * @{
  */
#define HAL_DMAH_ERROR_NONE                     0x00000000U    /*!< No error             */
#define HAL_DMAH_ERROR_TE                       0x00000001U    /*!< Transfer error       */
#define HAL_DMAH_ERROR_NO_XFER                  0x00000004U    /*!< no ongoing transfer  */
#define HAL_DMAH_ERROR_TIMEOUT                  0x00000020U    /*!< Timeout error        */
#define HAL_DMAH_ERROR_NOT_SUPPORTED            0x00000100U    /*!< Not supported mode   */ 
/**
  * @}
  */

/** @defgroup DMAH_Data_transfer_direction DMAH Data transfer direction
  * @{
  */
#define DMAH_MEM_TO_MEM_DMAFC     0x00000000U                                      /*!< Memory to memory direction, DMA for flow control */
#define DMAH_MEM_TO_PER_DMAFC     ((uint32_t)DMAH_CCRL_TTFC_0)                     /*!< Memory to peripheral direction, DMA for flow control */
#define DMAH_PER_TO_MEM_DMAFC     ((uint32_t)DMAH_CCRL_TTFC_1)                     /*!< Peripheral to memory direction, DMA for flow control */
#define DMAH_PER_TO_PER_DMAFC     ((uint32_t)DMAH_CCRL_TTFC_1 | DMAH_CCRL_TTFC_0)  /*!< Peripheral to Peripheral direction, DMA for flow control */
#define DMAH_PER_TO_MEM_PERFC     ((uint32_t)DMAH_CCRL_TTFC_2)                     /*!< Peripheral to memory direction, Peripheral for flow control */
#define DMAH_PER_TO_PER_SPERFC    ((uint32_t)DMAH_CCRL_TTFC_2 | DMAH_CCRL_TTFC_0)  /*!< Peripheral to Peripheral direction, source Peripheral for flow control */
#define DMAH_MEM_TO_PER_PERFC     ((uint32_t)DMAH_CCRL_TTFC_2 | DMAH_CCRL_TTFC_1)  /*!< Memory to peripheral direction, Peripheral for flow control */
#define DMAH_PER_TO_PER_DPERFC    ((uint32_t)DMAH_CCRL_TTFC)                       /*!< Peripheral to Peripheral direction, destination Peripheral for flow control */
/**
  * @}
  */

/** @defgroup DMAH_Source_Transfer_Width DMAH Source Transfer Width
  * @{
  */
#define DMAH_SRC_WIDTH_BYTE         0x00000000U                       /*!< Source transfer width is 8 bits     */
#define DMAH_SRC_WIDTH_HALFWORD     ((uint32_t)DMAH_CCRL_SWID_0)     /*!< Source transfer width is 16 bits     */
#define DMAH_SRC_WIDTH_WORD         ((uint32_t)DMAH_CCRL_SWID_1)     /*!< Source transfer width is 32 bits     */
/**
  * @}
  */

/** @defgroup DMAH_Destination_Transfer_Width DMAH Destination Transfer Width
  * @{
  */
#define DMAH_DST_WIDTH_BYTE         0x00000000U                      /*!< Destination transfer width is 8 bits     */
#define DMAH_DST_WIDTH_HALFWORD     ((uint32_t)DMAH_CCRL_DWID_0)     /*!< Destination transfer width is 16 bits     */
#define DMAH_DST_WIDTH_WORD         ((uint32_t)DMAH_CCRL_DWID_1)     /*!< Destination transfer width is 32 bits     */
/**
  * @}
  */

/** @defgroup DMAH_Source_Burst_Transaction_Length DMAH Source Burst Transaction Length
  * @{
  */
#define DMAH_SRC_BURST_LEN_1         0x00000000U                                               /*!< Number of data items to be transferred is 1     */
#define DMAH_SRC_BURST_LEN_4         ((uint32_t)DMAH_CCRL_SMSIZE_0)                            /*!< Number of data items to be transferred is 4     */
#define DMAH_SRC_BURST_LEN_8         ((uint32_t)DMAH_CCRL_SMSIZE_1)                            /*!< Number of data items to be transferred is 8     */
#define DMAH_SRC_BURST_LEN_16        ((uint32_t)(DMAH_CCRL_SMSIZE_1 | DMAH_CCRL_SMSIZE_0))     /*!< Number of data items to be transferred is 16     */
#define DMAH_SRC_BURST_LEN_32        ((uint32_t)DMAH_CCRL_SMSIZE_2)                            /*!< Number of data items to be transferred is 32     */
#define DMAH_SRC_BURST_LEN_64        ((uint32_t)(DMAH_CCRL_SMSIZE_2 | DMAH_CCRL_SMSIZE_0))     /*!< Number of data items to be transferred is 64     */
#define DMAH_SRC_BURST_LEN_128       ((uint32_t)(DMAH_CCRL_SMSIZE_2 | DMAH_CCRL_SMSIZE_1))     /*!< Number of data items to be transferred is 128     */
#define DMAH_SRC_BURST_LEN_256       ((uint32_t)(DMAH_CCRL_SMSIZE))                            /*!< Number of data items to be transferred is 256     */
/**
  * @}
  */

/** @defgroup DMAH_Destination_Burst_Transaction_Length DMAH Destination Burst Transaction Length
  * @{
  */
#define DMAH_DST_BURST_LEN_1         0x00000000U                                               /*!< Number of data items to be transferred is 1     */
#define DMAH_DST_BURST_LEN_4         ((uint32_t)DMAH_CCRL_DMSIZE_0)                            /*!< Number of data items to be transferred is 4     */
#define DMAH_DST_BURST_LEN_8         ((uint32_t)DMAH_CCRL_DMSIZE_1)                            /*!< Number of data items to be transferred is 8     */
#define DMAH_DST_BURST_LEN_16        ((uint32_t)(DMAH_CCRL_DMSIZE_1 | DMAH_CCRL_DMSIZE_0))     /*!< Number of data items to be transferred is 16     */
#define DMAH_DST_BURST_LEN_32        ((uint32_t)DMAH_CCRL_DMSIZE_2)                            /*!< Number of data items to be transferred is 32     */
#define DMAH_DST_BURST_LEN_64        ((uint32_t)(DMAH_CCRL_DMSIZE_2 | DMAH_CCRL_DMSIZE_0))     /*!< Number of data items to be transferred is 64     */
#define DMAH_DST_BURST_LEN_128       ((uint32_t)(DMAH_CCRL_DMSIZE_2 | DMAH_CCRL_DMSIZE_1))     /*!< Number of data items to be transferred is 128     */
#define DMAH_DST_BURST_LEN_256       ((uint32_t)(DMAH_CCRL_DMSIZE))                            /*!< Number of data items to be transferred is 256     */
/**
  * @}
  */

/** @defgroup DMAH_Source_Address_Increment Source Address Increment
  * @{
  */
#define DMAH_SRC_ADDR_INC            0x00000000U                    /*!< Increments the source address     */
#define DMAH_SRC_ADDR_DEC            ((uint32_t)DMAH_CCRL_SINC_0)   /*!< Decrements the source address     */
#define DMAH_SRC_ADDR_FIX            ((uint32_t)DMAH_CCRL_SINC_1)   /*!< No change in the source address     */
/**
  * @}
  */

/** @defgroup DMAH_Destination_Address_Increment Destination Address Increment
  * @{
  */
#define DMAH_DST_ADDR_INC            0x00000000U                    /*!< Increments the destination address     */
#define DMAH_DST_ADDR_DEC            ((uint32_t)DMAH_CCRL_DINC_0)   /*!< Decrements the destination address     */
#define DMAH_DST_ADDR_FIX            ((uint32_t)DMAH_CCRL_DINC_1)   /*!< No change in the destination address     */
/**
  * @}
  */

/** @defgroup DMAH_mode DMAH mode
  * @{
  */
#define DMAH_DMAFC_NORMAL         0x00000000U                  /*!< DMA for flow control, Normal mode   */
#define DMAH_DMAFC_CIRCULAR       0x00000001U                  /*!< DMA for flow control, Circular mode */
#define DMAH_DMAFC_LLI            0x00000002U                  /*!< DMA for flow control, LLI mode */
#define DMAH_PERFC                0x00000003U                  /*!< Peripheral for flow control */
/**
  * @}
  */

/** @defgroup DMAH_Source_Reload Source Reload
  * @{
  */
#define DMAH_SRC_RELOAD_DISABLE      0x00000000U                      /*!< source reload is disabled     */
#define DMAH_SRC_RELOAD_ENABLE       ((uint32_t)DMAH_CCFGRL_SRELOAD)  /*!< source reload is enabled     */
/**
  * @}
  */

/** @defgroup DMAH_Destination_Reload Destination Reload
  * @{
  */
#define DMAH_DST_RELOAD_DISABLE      0x00000000U                      /*!< Destination reload is disabled     */
#define DMAH_DST_RELOAD_ENABLE       ((uint32_t)DMAH_CCFGRL_DRELOAD)  /*!< Destination reload is enabled     */
/**
  * @}
  */

/** @defgroup DMAH_Source_Handshake_Type Source Handshake Type
  * @{
  */
#define DMAH_SRC_HS_TYPE_HARD         0x00000000U                     /*!< Select hardware handshake for source    */
#define DMAH_SRC_HS_TYPE_SOFT         ((uint32_t)DMAH_CCFGRL_SHSSEL)  /*!< Select software handshake for source    */
/**
  * @}
  */

/** @defgroup DMAH_Destination_Handshake_Type Destination Handshake Type
  * @{
  */
#define DMAH_DST_HS_TYPE_HARD         0x00000000U                     /*!< Select hardware handshake for destination    */
#define DMAH_DST_HS_TYPE_SOFT         ((uint32_t)DMAH_CCFGRL_DHSSEL)  /*!< Select software handshake for destination    */
/**
  * @}
  */

/** @defgroup DMAH_Priority_level DMAH Priority level
  * @{
  */
#define DMAH_PRIORITY_0             0x00000000U
#define DMAH_PRIORITY_1             ((uint32_t)DMAH_CCFGRL_PRIOR_0)
#define DMAH_PRIORITY_2             ((uint32_t)DMAH_CCFGRL_PRIOR_1)
#define DMAH_PRIORITY_3             ((uint32_t)(DMAH_CCFGRL_PRIOR_1 | DMAH_CCFGRL_PRIOR_0))
#define DMAH_PRIORITY_4             ((uint32_t)DMAH_CCFGRL_PRIOR_2)
#define DMAH_PRIORITY_5             ((uint32_t)(DMAH_CCFGRL_PRIOR_2 | DMAH_CCFGRL_PRIOR_0))
#define DMAH_PRIORITY_6             ((uint32_t)(DMAH_CCFGRL_PRIOR_2 | DMAH_CCFGRL_PRIOR_1))
#define DMAH_PRIORITY_7             ((uint32_t)(DMAH_CCFGRL_PRIOR))
/**
  * @}
  */

/** @defgroup DMAH_FIFO_Mode DMAH FIFO mode
  * @{
  */
#define DMAH_FIFO_MODE_0             0x00000000U                        /*!< Space/data available for single
                                                                            AHB transfer of the specified transfer width    */
#define DMAH_FIFO_MODE_1             ((uint32_t)DMAH_CCFGRH_FMODE)      /*!< Data available is greater than or
                                                                            equal to half the FIFO depth for destination transfers and
                                                                            space available is greater than half the fifo depth for
                                                                            source transfers.     */
/**
  * @}
  */

/** @defgroup DMAH_DST_BUS_SEL DESTINATION BUS SELECT
  * @{
  */
#define DMAH_DST_BUS_SYS             0x00000000U                        /*!< Use the system bus as the Destination for channel */
#define DMAH_DST_BUS_TCM             ((uint32_t)DMAH_CCRL_DBUS)         /*!< Use the TCM as the Destination for channel */
/**
  * @}
  */

/** @defgroup DMAH_SRC_BUS_SEL SOURCE BUS SELECT
  * @{
  */
#define DMAH_SRC_BUS_SYS             0x00000000U                        /*!< Use the system bus as the source for channel */
#define DMAH_SRC_BUS_TCM             ((uint32_t)DMAH_CCRL_SBUS)         /*!< Use the TCM as the source for channel */
/**
  * @}
  */

/** @defgroup DMAH_SRC_LLP_EN SOURCE LLP enable
  * @{
  */
#define DMAH_SRC_LLP_DIS            0x00000000U                        /*!< Disable Source LLP */
#define DMAH_SRC_LLP_EN            ((uint32_t)DMAH_CCRL_LLPSEN)        /*!< Enable Source LLP */
/**
  * @}
  */

/** @defgroup DMAH_DST_LLP_EN DESTINATION LLP enable
  * @{
  */
#define DMAH_DST_LLP_DIS            0x00000000U                        /*!< Disable DESTINATION LLP */
#define DMAH_DST_LLP_EN            ((uint32_t)DMAH_CCRL_LLPDEN)        /*!< Enable DESTINATION LLP */
/**
  * @}
  */

/** @defgroup DMAH_SRC_SMS SOURCE master interface select
  * @{
  */
#define DMAH_SRC_MI_1            0x00000000U                        /*!< Source Master interface 1 */
#define DMAH_SRC_MI_2            ((uint32_t)DMAH_CCRL_SMS)          /*!< Source Master interface 2 */
/**
  * @}
  */

/** @defgroup DMAH_DST_SMS DESTINATION master interface select
  * @{
  */
#define DMAH_DST_MI_1            0x00000000U                        /*!< DESTINATION Master interface 1 */
#define DMAH_DST_MI_2            ((uint32_t)DMAH_CCRL_DMS)          /*!< DESTINATION Master interface 2 */
/**
  * @}
  */

/** @defgroup DMAH_DST_SEN DESTINATION Scatter enable
  * @{
  */
#define DMAH_DST_SC_DIS            0x00000000U                        /*!< Disable DESTINATION Scatter */
#define DMAH_DST_SC_EN            ((uint32_t)DMAH_CCRL_DSEN)          /*!< Enable DESTINATION Scatter */
/**
  * @}
  */

/** @defgroup DMAH_SRC_GEN SOURCE Gather enable
  * @{
  */
#define DMAH_SRC_GA_DIS            0x00000000U                       /*!< Disable Source Gather */
#define DMAH_SRC_GA_EN            ((uint32_t)DMAH_CCRL_SGEN)         /*!< Enable Source Gather */
/**
  * @}
  */

/** @defgroup DMAH_INT_EN Interrupt enable
  * @{
  */
#define DMAH_INT_DIS            0x00000000U                       /*!< Disable Interrupt */
#define DMAH_INT_EN            ((uint32_t)DMAH_CCRL_IE)           /*!< Enable Interrupt */
/**
  * @}
  */

/** @defgroup DMAH_LLI_LMS LLI master interface select
  * @{
  */
#define DMAH_LLI_MI_1            0x00000000U                        /*!< LLI Master interface 1 */
#define DMAH_LLI_MI_2            ((uint32_t)DMAH_LLP_LMS)           /*!< LLI Master interface 2 */
/**
  * @}
  */

/** @defgroup DMAH_CH_LOCK_LEVEL channel lock level
  * @{
  */
#define DMAH_CH_LOCK_LEVEL_TRANSFER    0x00000000U                         /*!< Over complete DMA transfer */
#define DMAH_CH_LOCK_LEVEL_BLK         ((uint32_t)DMAH_CCFGRL_LCLVL_0)     /*!< Over complete DMA block transfer */
#define DMAH_CH_LOCK_LEVEL_TRANS       ((uint32_t)DMAH_CCFGRL_LCLVL_1)     /*!< Over complete DMA transaction */
/**
  * @}
  */

/** @defgroup DMAH_FC_MODE flow control mode
  * @{
  */
#define DMAH_FC_MODE_0       0x00000000U                        /*!< Source transaction requests are serviced when they occur.*/
#define DMAH_FC_MODE_1       ((uint32_t)DMAH_CCFGRH_FCMODE)     /*!< Source transaction requests are not serviced until a destination 
                                                                      transaction request occurs. */
/**
  * @}
  */

/** @defgroup DMAH_Req_Tpye DMAH request type
  * @{
  */
#define DMAH_REQ_TYPE_SRC  0x0U     /* DMAH request from source peripheral */
#define DMAH_REQ_TYPE_DST  0x1U     /* DMAH request for destination peripheral */
/**
  * @}
  */

/** @defgroup DMAH_Req_Num DMAH request number
  * @{
  */
#define DMAH_REQ_NUM_0  0U
#define DMAH_REQ_NUM_1  1U
#define DMAH_REQ_NUM_2  2U
#define DMAH_REQ_NUM_3  3U
#define DMAH_REQ_NUM_4  4U
#define DMAH_REQ_NUM_5  5U
#define DMAH_REQ_NUM_6  6U
#define DMAH_REQ_NUM_7  7U
#define DMAH_REQ_NUM_8  8U
#define DMAH_REQ_NUM_9  9U
#define DMAH_REQ_NUM_10 10U
#define DMAH_REQ_NUM_11 11U
#define DMAH_REQ_NUM_12 12U
#define DMAH_REQ_NUM_13 13U
#define DMAH_REQ_NUM_14 14U
#define DMAH_REQ_NUM_15 15U

/**
  * @}
  */

/** @defgroup DMAH_Req_Func DMAH request function
  * @{
  */
#define DMAH_REQ_FUNC_ADC1             0U
#define DMAH_REQ_FUNC_ADC2             1U
#define DMAH_REQ_FUNC_DAC1             2U
#define DMAH_REQ_FUNC_DAC2             3U
#define DMAH_REQ_FUNC_SPI1_RX          4U
#define DMAH_REQ_FUNC_SPI1_TX          5U
#define DMAH_REQ_FUNC_SPI2_RX          6U
#define DMAH_REQ_FUNC_SPI2_TX          7U
#define DMAH_REQ_FUNC_SPI3_RX          8U
#define DMAH_REQ_FUNC_SPI3_TX          9U
#define DMAH_REQ_FUNC_SPI4_RX          10U
#define DMAH_REQ_FUNC_SPI4_TX          11U
#define DMAH_REQ_FUNC_SPI5_RX          12U
#define DMAH_REQ_FUNC_SPI5_TX          13U
#define DMAH_REQ_FUNC_DAO_RX           14U
#define DMAH_REQ_FUNC_DAI_TX           15U
#define DMAH_REQ_FUNC_UART1_RX         16U
#define DMAH_REQ_FUNC_UART1_TX         17U
#define DMAH_REQ_FUNC_UART2_RX         18U
#define DMAH_REQ_FUNC_UART2_TX         19U
#define DMAH_REQ_FUNC_UART3_RX         20U
#define DMAH_REQ_FUNC_UART3_TX         21U
#define DMAH_REQ_FUNC_UART4_RX         22U
#define DMAH_REQ_FUNC_UART4_TX         23U
#define DMAH_REQ_FUNC_USART1_RX        24U
#define DMAH_REQ_FUNC_USART1_TX        25U
#define DMAH_REQ_FUNC_USART2_RX        26U
#define DMAH_REQ_FUNC_USART2_TX        27U
#define DMAH_REQ_FUNC_USART3_RX        28U
#define DMAH_REQ_FUNC_USART3_TX        29U
#define DMAH_REQ_FUNC_USART4_RX        30U
#define DMAH_REQ_FUNC_USART4_TX        31U
#define DMAH_REQ_FUNC_LPUART1_RX       32U
#define DMAH_REQ_FUNC_LPUART1_TX       33U
#define DMAH_REQ_FUNC_I2C1_RX          34U
#define DMAH_REQ_FUNC_I2C1_TX          35U
#define DMAH_REQ_FUNC_I2C2_RX          36U
#define DMAH_REQ_FUNC_I2C2_TX          37U
#define DMAH_REQ_FUNC_I2C3_RX          38U
#define DMAH_REQ_FUNC_I2C3_TX          39U
#define DMAH_REQ_FUNC_I2C4_RX          40U
#define DMAH_REQ_FUNC_I2C4_TX          41U
#define DMAH_REQ_FUNC_TIM1_CH1         42U
#define DMAH_REQ_FUNC_TIM1_CH2         43U
#define DMAH_REQ_FUNC_TIM1_CH3         44U
#define DMAH_REQ_FUNC_TIM1_CH4         45U
#define DMAH_REQ_FUNC_TIM1_UP          46U
#define DMAH_REQ_FUNC_TIM1_TRIG        47U
#define DMAH_REQ_FUNC_TIM1_COM         48U
#define DMAH_REQ_FUNC_TIM8_CH1         49U
#define DMAH_REQ_FUNC_TIM8_CH2         50U
#define DMAH_REQ_FUNC_TIM8_CH3         51U
#define DMAH_REQ_FUNC_TIM8_CH4         52U
#define DMAH_REQ_FUNC_TIM8_UP          53U
#define DMAH_REQ_FUNC_TIM8_TRIG        54U
#define DMAH_REQ_FUNC_TIM8_COM         55U
#define DMAH_REQ_FUNC_TIM6_UP          56U
#define DMAH_REQ_FUNC_TIM7_UP          57U
#define DMAH_REQ_FUNC_TIM2_CH1         58U
#define DMAH_REQ_FUNC_TIM2_CH2         59U
#define DMAH_REQ_FUNC_TIM2_CH3         60U
#define DMAH_REQ_FUNC_TIM2_CH4         61U
#define DMAH_REQ_FUNC_TIM2_UP          62U
#define DMAH_REQ_FUNC_TIM2_TRIG        63U
#define DMAH_REQ_FUNC_TIM3_CH1         64U
#define DMAH_REQ_FUNC_TIM3_CH2         65U
#define DMAH_REQ_FUNC_TIM3_CH3         66U
#define DMAH_REQ_FUNC_TIM3_CH4         67U
#define DMAH_REQ_FUNC_TIM3_UP          68U
#define DMAH_REQ_FUNC_TIM3_TRIG        69U
#define DMAH_REQ_FUNC_TIM4_CH1         70U
#define DMAH_REQ_FUNC_TIM4_CH2         71U
#define DMAH_REQ_FUNC_TIM4_CH3         72U
#define DMAH_REQ_FUNC_TIM4_CH4         73U
#define DMAH_REQ_FUNC_TIM4_UP          74U
#define DMAH_REQ_FUNC_TIM4_TRIG        75U
#define DMAH_REQ_FUNC_TIM5_CH1         76U
#define DMAH_REQ_FUNC_TIM5_CH2         77U
#define DMAH_REQ_FUNC_TIM5_CH3         78U
#define DMAH_REQ_FUNC_TIM5_CH4         79U
#define DMAH_REQ_FUNC_TIM5_UP          80U
#define DMAH_REQ_FUNC_TIM5_TRIG        81U
#define DMAH_REQ_FUNC_OSPI_RD          82U
#define DMAH_REQ_FUNC_OSPI_WR          83U
#define DMAH_REQ_FUNC_I3C_HOST_RX      84U
#define DMAH_REQ_FUNC_I3C_HOST_TX      85U
#define DMAH_REQ_FUNC_I3C_SLAVE_RX     86U
#define DMAH_REQ_FUNC_I3C_SLAVE_TX     87U

#define DMAH_REQ_FUNC_END              88U
/**
  * @}
  */

/** @defgroup DMAH_Block_Default_Max_Len The default maximum length of a block
  * @{
  */
#define DMAH_BLOCK_DEFAULT_MAX_LEN  4095U     /*!< The default maximum length of a block    */
/**
  * @}
  */

/**
  * @}
  */

/* Exported macros -----------------------------------------------------------*/
/** @defgroup DMAH_Exported_Macros DMAH Exported Macros
  * @{
  */

/** @brief  Reset DMAH handle state.
  * @param  __HANDLE__: DMAH handle
  * @retval None
  */
#define __HAL_DMAH_RESET_HANDLE_STATE(__HANDLE__) ((__HANDLE__)->State = HAL_DMAH_STATE_RESET)

/**
  * @brief  Enable the specified DMAH Channel block interrupt pending(multiblock transfer).
  * @param  __HANDLE__: DMAH handle
  * @retval None
  */
#define __HAL_DMAH_ENABLE_BLOCK_INT_SUSPEND(__HANDLE__)    SET_BIT((__HANDLE__)->Instance->CCFGRL, DMAH_CCFGRL_BISUSP)

/**
  * @brief  Disable the specified DMAH Channel block interrupt pending(multiblock transfer).
  * @param  __HANDLE__: DMAH handle
  * @retval None
  */
#define __HAL_DMAH_DISABLE_BLOCK_INT_SUSPEND(__HANDLE__)   CLEAR_BIT((__HANDLE__)->Instance->CCFGRL, DMAH_CCFGRL_BISUSP)

/**
  * @brief  Set the specified DMAH Channel DMAH FIFO mode.
  * @param  __HANDLE__: DMAH handle
  * @param  __MODE__   : FIFO mode
  *          This parameter can be any combination of the following values:
  *            @arg DMAH_FIFO_MODE_0:  Space/data available for single AHB transfer of the
  *                                   specified transfer width.
  *            @arg DMAH_FIFO_MODE_1:  Data available is greater than or equal to half the FIFO
  *                                   depth for destination transfers and space available is
  *                                   greater than half the fifo depth for source transfers.
  * @retval None
  */
#define __HAL_DMAH_SET_FIFO_MODE(__HANDLE__, __MODE__)  MODIFY_REG((__HANDLE__)->Instance->CCFGRH, DMAH_CCFGRH_FMODE, __MODE__)

/**
  * @brief  Get the specified DMAH Channel DMAH FIFO mode.
  * @param  __HANDLE__: DMAH handle
  * @retval Returned value can be one of the following values:
  *         @arg @ref DMAH_FIFO_MODE_0
  *         @arg @ref DMAH_FIFO_MODE_1
  */
#define __HAL_DMAH_GET_FIFO_MODE(__HANDLE__)  READ_BIT((__HANDLE__)->Instance->CCFGRH, DMAH_CCFGRH_FMODE)

/**
  * @brief  Whether the specified DMAH Channel FIFO is empty.
  * @retval State of bit (1 or 0).
  */
#define __HAL_DMAH_IS_FIFO_EMPTY(__HANDLE__)  (READ_BIT((__HANDLE__)->Instance->CCFGRL, DMAH_CCFGRL_FE) == (DMAH_CCFGRL_FE))

/**
  * @brief  Set Destination bus.
  * @param  __HANDLE__: DMAH handle
  * @param  __BUS__   : Destination bus
  *          This parameter can be one of the following values:
  *            @arg DMAH_DST_BUS_SYS:   Use the system bus as the Destination for channel
  *            @arg DMAH_DST_BUS_TCM:   Use the TCM as the Destination for channel
  * @retval None
  */
#define __HAL_DMAH_SET_DST_BUS(__HANDLE__, __BUS__)  MODIFY_REG((__HANDLE__)->Instance->CCRL, DMAH_CCRL_DBUS, __BUS__)

/**
  * @brief  Set Source bus.
  * @param  __HANDLE__: DMAH handle
  * @param  __BUS__   : Source bus
  *          This parameter can be one of the following values:
  *            @arg DMAH_SRC_BUS_SYS: Use the system bus as the Source for channel
  *            @arg DMAH_SRC_BUS_TCM: Use the TCM as the Source for channel
  * @retval None
  */
#define __HAL_DMAH_SET_SRC_BUS(__HANDLE__, __BUS__)  MODIFY_REG((__HANDLE__)->Instance->CCRL, DMAH_CCRL_SBUS, __BUS__)

/**
  * @brief  Enable Source LLP.
  * @param  __HANDLE__: DMAH handle
  * @retval None
  */
#define __HAL_DMAH_ENABLE_SRC_LLP(__HANDLE__)    SET_BIT((__HANDLE__)->Instance->CCRL, DMAH_CCRL_LLPSEN)

/**
  * @brief  Disable Source LLP.
  * @param  __HANDLE__: DMAH handle
  * @retval None
  */
#define __HAL_DMAH_DISABLE_SRC_LLP(__HANDLE__)    CLEAR_BIT((__HANDLE__)->Instance->CCRL, DMAH_CCRL_LLPSEN)

/**
  * @brief  Enable Destination LLP.
  * @param  __HANDLE__: DMAH handle
  * @retval None
  */
#define __HAL_DMAH_ENABLE_DST_LLP(__HANDLE__)    SET_BIT((__HANDLE__)->Instance->CCRL, DMAH_CCRL_LLPDEN)

/**
  * @brief  Disable Destination LLP.
  * @param  __HANDLE__: DMAH handle
  * @retval None
  */
#define __HAL_DMAH_DISABLE_DST_LLP(__HANDLE__)    CLEAR_BIT((__HANDLE__)->Instance->CCRL, DMAH_CCRL_LLPDEN)

/**
  * @brief  Set Source master interface.
  * @param  __HANDLE__: DMAH handle
  * @param  __MI__   : master interface
  *          This parameter can be one of the following values:
  *            @arg DMAH_SRC_MI_1: Source Master interface 1
  *            @arg DMAH_SRC_MI_2: Source Master interface 2
  * @retval None
  */
#define __HAL_DMAH_SET_SRC_MI(__HANDLE__, __MI__)  MODIFY_REG((__HANDLE__)->Instance->CCRL, DMAH_CCRL_SMS, __MI__)

/**
  * @brief  Set Destination master interface.
  * @param  __HANDLE__: DMAH handle
  * @param  __MI__   : master interface
  *          This parameter can be one of the following values:
  *            @arg DMAH_DST_MI_1: Destination Master interface 1
  *            @arg DMAH_DST_MI_2: Destination Master interface 2
  * @retval None
  */
#define __HAL_DMAH_SET_DST_MI(__HANDLE__, __MI__)  MODIFY_REG((__HANDLE__)->Instance->CCRL, DMAH_CCRL_DMS, __MI__)

/**
  * @brief  Enable Destination SCATTER.
  * @param  __HANDLE__: DMAH handle
  * @retval None
  */
#define __HAL_DMAH_ENABLE_DST_SC(__HANDLE__)    SET_BIT((__HANDLE__)->Instance->CCRL, DMAH_CCRL_DSEN)

/**
  * @brief  Disable Destination SCATTER.
  * @param  __HANDLE__: DMAH handle
  * @retval None
  */
#define __HAL_DMAH_DISABLE_DST_SC(__HANDLE__)    CLEAR_BIT((__HANDLE__)->Instance->CCRL, DMAH_CCRL_DSEN)

/**
  * @brief  Enable Source gather.
  * @param  __HANDLE__: DMAH handle
  * @retval None
  */
#define __HAL_DMAH_ENABLE_SRC_GA(__HANDLE__)    SET_BIT((__HANDLE__)->Instance->CCRL, DMAH_CCRL_SGEN)

/**
  * @brief  Disable Source gather.
  * @param  __HANDLE__: DMAH handle
  * @retval None
  */
#define __HAL_DMAH_DISABLE_SRC_GA(__HANDLE__)    CLEAR_BIT((__HANDLE__)->Instance->CCRL, DMAH_CCRL_SGEN)

/**
  * @brief  Enable channel lock.
  * @param  __HANDLE__: DMAH handle
  * @retval None
  */
#define __HAL_DMAH_ENABLE_CH_LOCK(__HANDLE__)    SET_BIT((__HANDLE__)->Instance->CCFGRL, DMAH_CCFGRL_LCEN)

/**
  * @brief  Disable channel lock.
  * @param  __HANDLE__: DMAH handle
  * @retval None
  */
#define __HAL_DMAH_DISABLE_CH_LOCK(__HANDLE__)    CLEAR_BIT((__HANDLE__)->Instance->CCFGRL, DMAH_CCFGRL_LCEN)

/**
  * @brief  Set channel lock level.
  * @param  __HANDLE__: DMAH handle
  * @param  __LEVEL__   : channel lock level
  *          This parameter can be one of the following values:
  *            @arg DMAH_CH_LOCK_LEVEL_TRANSFER: Over complete DMA transfer
  *            @arg DMAH_CH_LOCK_LEVEL_BLK     : Over complete DMA block transfer
  *            @arg DMAH_CH_LOCK_LEVEL_TRANS   : Over complete DMA transaction
  * @retval None
  */
#define __HAL_DMAH_SET_CH_LOCK_LEVEL(__HANDLE__, __LEVEL__)  MODIFY_REG((__HANDLE__)->Instance->CCFGRL, DMAH_CCFGRL_LCLVL, __LEVEL__)

/**
  * @brief  Set flow contorl mode.
  * @param  __HANDLE__: DMAH handle
  * @param  __MODE__   : flow contorl mode
  *          This parameter can be one of the following values:
  *            @arg DMAH_FC_MODE_0: Source transaction requests are serviced when they occur. 
  *            @arg DMAH_FC_MODE_1: Source transaction requests are not serviced until a destination transaction request occurs.
  * @retval None
  */
#define __HAL_DMAH_SET_FC_MODE(__HANDLE__, __MODE__)  MODIFY_REG((__HANDLE__)->Instance->CCFGRH, DMAH_CCFGRH_FCMODE, __MODE__)

/**
  * @brief  Set Source Gather Count.
  * @param  __HANDLE__: DMAH handle
  * @param  __COUNT__   : Source Gather Count
  * @retval None
  */
#define __HAL_DMAH_SET_SGC(__HANDLE__, __COUNT__)  MODIFY_REG((__HANDLE__)->Instance->SGR, DMAH_SGR_SGC, (__COUNT__ << DMAH_SGR_SGC_Pos))

/**
  * @brief  Set Source Gather Interval.
  * @param  __HANDLE__: DMAH handle
  * @param  __INTERVAL__   : Source Gather Interval
  * @retval None
  */
#define __HAL_DMAH_SET_SGI(__HANDLE__, __INTERVAL__)  MODIFY_REG((__HANDLE__)->Instance->SGR, DMAH_SGR_SGI, (__INTERVAL__ << DMAH_SGR_SGI_Pos))

/**
  * @brief  Set Destination Scatter Count.
  * @param  __HANDLE__: DMAH handle
  * @param  __COUNT__   : Destination Scatter Count
  * @retval None
  */
#define __HAL_DMAH_SET_DSC(__HANDLE__, __COUNT__)  MODIFY_REG((__HANDLE__)->Instance->DSR, DMAH_DSR_DSC, (__COUNT__ << DMAH_DSR_DSC_Pos))

/**
  * @brief  Set Destination Scatter Interval.
  * @param  __HANDLE__: DMAH handle
  * @param  __INTERVAL__   : Destination Scatter Interval
  * @retval None
  */
#define __HAL_DMAH_SET_DSI(__HANDLE__, __INTERVAL__)  MODIFY_REG((__HANDLE__)->Instance->DSR, DMAH_DSR_DSI, (__INTERVAL__ << DMAH_DSR_DSI_Pos))


/* When the macro HAL_DMAH_IT_TRANSACTION_ENABLED is defined, 
   calling the HAL_DMAH_Start_IT function will additionally enable transaction interruption. */
/* #define HAL_DMAH_IT_TRANSACTION_ENABLED */

/**
  * @}
  */

/* Include DMAH HAL Extension module */
#include "py32h859_hal_dmah_ex.h"   

/* Exported functions --------------------------------------------------------*/
/** @addtogroup DMAH_Exported_Functions
  * @{
  */

/** @addtogroup DMAH_Exported_Functions_Group1
  * @{
  */
/* Initialization and de-initialization functions *****************************/
HAL_StatusTypeDef HAL_DMAH_Init(DMAH_HandleTypeDef *hdmah);
HAL_StatusTypeDef HAL_DMAH_DeInit(DMAH_HandleTypeDef *hdmah);
/**
  * @}
  */

/** @addtogroup DMA_Exported_Functions_Group2
  * @{
  */
/* IO operation functions *****************************************************/
HAL_StatusTypeDef HAL_DMAH_Start(DMAH_HandleTypeDef *hdmah, uint32_t SrcAddress, uint32_t DstAddress, uint32_t DataLength);
HAL_StatusTypeDef HAL_DMAH_Start_IT(DMAH_HandleTypeDef *hdmah, uint32_t SrcAddress, uint32_t DstAddress, uint32_t DataLength);
HAL_StatusTypeDef HAL_DMAH_Abort(DMAH_HandleTypeDef *hdmah);
HAL_StatusTypeDef HAL_DMAH_Abort_IT(DMAH_HandleTypeDef *hdmah);
HAL_StatusTypeDef HAL_DMAH_PollForTransfer(DMAH_HandleTypeDef *hdmah, uint32_t CompleteLevel, uint32_t Timeout);
void HAL_DMAH_IRQHandler(DMAH_HandleTypeDef *hdmah);
HAL_StatusTypeDef HAL_DMAH_RegisterCallback(DMAH_HandleTypeDef *hdmah, HAL_DMAH_CallbackIDTypeDef CallbackID, void (* pCallback)( DMAH_HandleTypeDef * _hdmah));
HAL_StatusTypeDef HAL_DMAH_UnRegisterCallback(DMAH_HandleTypeDef *hdmah, HAL_DMAH_CallbackIDTypeDef CallbackID);
void HAL_DMAH_ChannelReq(DMAH_HandleTypeDef *hdmah, uint32_t ReqType, uint32_t ReqNum, uint32_t ReqFunc);

/**
  * @}
  */

/** @addtogroup DMAH_Exported_Functions_Group3
  * @{
  */
/* Peripheral State and Error functions ***************************************/
HAL_DMAH_StateTypeDef HAL_DMAH_GetState(DMAH_HandleTypeDef *hdmah);
uint32_t HAL_DMAH_GetError(DMAH_HandleTypeDef *hdmah);
/**
  * @}
  */

/**
  * @}
  */

/* Private macros ------------------------------------------------------------*/
/** @defgroup DMAH_Private_Macros DMAH Private Macros
  * @{
  */

#define IS_DMAH_DIRECTION(DIRECTION) (((DIRECTION) == DMAH_MEM_TO_MEM_DMAFC ) || \
                                      ((DIRECTION) == DMAH_MEM_TO_PER_DMAFC )  || \
                                      ((DIRECTION) == DMAH_PER_TO_MEM_DMAFC )  || \
                                      ((DIRECTION) == DMAH_PER_TO_PER_DMAFC )  || \
                                      ((DIRECTION) == DMAH_PER_TO_MEM_PERFC )  || \
                                      ((DIRECTION) == DMAH_PER_TO_PER_SPERFC)  || \
                                      ((DIRECTION) == DMAH_MEM_TO_PER_PERFC )  || \
                                      ((DIRECTION) == DMAH_PER_TO_PER_DPERFC))

#define IS_DMAH_SRC_WIDTH(WIDTH)      (((WIDTH) == DMAH_SRC_WIDTH_BYTE) || \
                                      ((WIDTH) == DMAH_SRC_WIDTH_HALFWORD) || \
                                      ((WIDTH) == DMAH_SRC_WIDTH_WORD))
                                     
#define IS_DMAH_DST_WIDTH(WIDTH)      (((WIDTH) == DMAH_DST_WIDTH_BYTE) || \
                                      ((WIDTH) == DMAH_DST_WIDTH_HALFWORD) || \
                                      ((WIDTH) == DMAH_DST_WIDTH_WORD))

#define IS_DMAH_SRC_BURST_LEN(LEN)    (((LEN) == DMAH_SRC_BURST_LEN_1) || \
                                      ((LEN) == DMAH_SRC_BURST_LEN_4) || \
                                      ((LEN) == DMAH_SRC_BURST_LEN_8) || \
                                      ((LEN) == DMAH_SRC_BURST_LEN_16) || \
                                      ((LEN) == DMAH_SRC_BURST_LEN_32) || \
                                      ((LEN) == DMAH_SRC_BURST_LEN_64) || \
                                      ((LEN) == DMAH_SRC_BURST_LEN_128) || \
                                      ((LEN) == DMAH_SRC_BURST_LEN_256))
                                      
#define IS_DMAH_DST_BURST_LEN(LEN)    (((LEN) == DMAH_DST_BURST_LEN_1) || \
                                      ((LEN) == DMAH_DST_BURST_LEN_4) || \
                                      ((LEN) == DMAH_DST_BURST_LEN_8) || \
                                      ((LEN) == DMAH_DST_BURST_LEN_16) || \
                                      ((LEN) == DMAH_DST_BURST_LEN_32) || \
                                      ((LEN) == DMAH_DST_BURST_LEN_64) || \
                                      ((LEN) == DMAH_DST_BURST_LEN_128) || \
                                      ((LEN) == DMAH_DST_BURST_LEN_256))

#define IS_DMAH_SRC_INC(INC)          (((INC) == DMAH_SRC_ADDR_INC) || \
                                      ((INC) == DMAH_SRC_ADDR_DEC) || \
                                      ((INC) == DMAH_SRC_ADDR_FIX))

#define IS_DMAH_DST_INC(INC)          (((INC) == DMAH_DST_ADDR_INC) || \
                                      ((INC) == DMAH_DST_ADDR_DEC) || \
                                      ((INC) == DMAH_DST_ADDR_FIX))

#define IS_DMAH_MODE(MODE)            (((MODE) == DMAH_DMAFC_NORMAL ) || \
                                      ((MODE) == DMAH_DMAFC_CIRCULAR) || \
                                      ((MODE) == DMAH_DMAFC_LLI) || \
                                      ((MODE) == DMAH_PERFC))

#define IS_DMAH_SRC_RELOAD(VALUE)      (((VALUE) == DMAH_SRC_RELOAD_DISABLE) || \
                                       ((VALUE) == DMAH_SRC_RELOAD_ENABLE))

#define IS_DMAH_DST_RELOAD(VALUE)      (((VALUE) == DMAH_DST_RELOAD_DISABLE) || \
                                       ((VALUE) == DMAH_DST_RELOAD_ENABLE))

#define IS_DMAH_SRC_HS(TYPE)          (((TYPE) == DMAH_SRC_HS_TYPE_HARD) || \
                                      ((TYPE) == DMAH_SRC_HS_TYPE_SOFT))

#define IS_DMAH_DST_HS(TYPE)          (((TYPE) == DMAH_DST_HS_TYPE_HARD) || \
                                      ((TYPE) == DMAH_DST_HS_TYPE_SOFT))

#define IS_DMAH_PRIORITY(PRIORITY)      (((PRIORITY) == DMAH_PRIORITY_0 ) || \
                                        ((PRIORITY) == DMAH_PRIORITY_1)  || \
                                        ((PRIORITY) == DMAH_PRIORITY_2)  || \
                                        ((PRIORITY) == DMAH_PRIORITY_3)  || \
                                        ((PRIORITY) == DMAH_PRIORITY_4)  || \
                                        ((PRIORITY) == DMAH_PRIORITY_5)  || \
                                        ((PRIORITY) == DMAH_PRIORITY_6)  || \
                                        ((PRIORITY) == DMAH_PRIORITY_7))

#define IS_DMAH_REQ_TYPE(VALUE)        (((VALUE) == DMAH_REQ_TYPE_SRC ) || \
                                        ((VALUE) == DMAH_REQ_TYPE_DST))

#define IS_DMAH_REQ_NUM(VALUE)          (((VALUE) == DMAH_REQ_NUM_0 ) || \
                                         ((VALUE) == DMAH_REQ_NUM_1 )  || \
                                         ((VALUE) == DMAH_REQ_NUM_2 )  || \
                                         ((VALUE) == DMAH_REQ_NUM_3 )  || \
                                         ((VALUE) == DMAH_REQ_NUM_4 )  || \
                                         ((VALUE) == DMAH_REQ_NUM_5 )  || \
                                         ((VALUE) == DMAH_REQ_NUM_6 )  || \
                                         ((VALUE) == DMAH_REQ_NUM_7 )  || \
                                         ((VALUE) == DMAH_REQ_NUM_8 )  || \
                                         ((VALUE) == DMAH_REQ_NUM_9 )  || \
                                         ((VALUE) == DMAH_REQ_NUM_10)  || \
                                         ((VALUE) == DMAH_REQ_NUM_11)  || \
                                         ((VALUE) == DMAH_REQ_NUM_12)  || \
                                         ((VALUE) == DMAH_REQ_NUM_13)  || \
                                         ((VALUE) == DMAH_REQ_NUM_14)  || \
                                         ((VALUE) == DMAH_REQ_NUM_15))

#define IS_DMAH_REQ_FUNC(VALUE)         ((VALUE) <  DMAH_REQ_FUNC_END)

#define IS_DMAH_BLOCK_MAX_LEN(VALUE)    (((VALUE) >=  1U) && ((VALUE) <= 4095U))

/**
  * @}
  */ 

/* Private functions ---------------------------------------------------------*/

/**
  * @}
  */

/**
  * @}
  */

#ifdef __cplusplus
}
#endif

#endif /* __PY32H859_HAL_DMAH_H */

/************************ (C) COPYRIGHT Puya *****END OF FILE******************/
