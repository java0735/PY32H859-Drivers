/**
  ******************************************************************************
  * @file    py32h859_hal_dmax.h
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
#ifndef __PY32H859_HAL_DMAX_H
#define __PY32H859_HAL_DMAX_H

#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "py32h859_hal_def.h"

/** @addtogroup PY32H859_HAL_Driver
  * @{
  */

/** @addtogroup DMAX
  * @{
  */

/* Exported types ------------------------------------------------------------*/

/** @defgroup DMAX_Exported_Types DMAX Exported Types
  * @{
  */

/**
  * @brief  DMAX Configuration Structure definition
  */
typedef struct __attribute__((packed, aligned(64)))
{
  uint32_t CSAR;
  uint32_t RESERVED1;
  uint32_t CDAR;
  uint32_t RESERVED2;
  uint32_t CBTSR;
  uint32_t RESERVED3;
  uint32_t CLLPR;
  uint32_t RESERVED4;
  uint32_t CCRL;
  uint32_t CCRH;
  uint32_t RESERVED5[2];
  uint32_t CLLPSL;
  uint32_t CLLPSH;
}DMAX_LLITypeDef;

typedef struct
{
  uint32_t Direction;                 /*!< Specifies transfer direction.
                                           This parameter can be a value of @ref DMAX_Data_transfer_direction
                                           @note In DMAX_DMAFC_CIRCULAR、DMAX_DMAFC_NORMAL or DMAX_DMAFC_LLI mode, it can be configured as DMAX_MEM_TO_MEM_DMAFC、
                                                 DMAX_MEM_TO_PER_DMAFC、DMAX_PER_TO_MEM_DMAFC、DMAX_PER_TO_PER_DMAFC.
                                           @note In DMAX_PERFC mode, it can be configured as DMAX_PER_TO_MEM_PERFC、DMAX_PER_TO_PER_SPERFC、DMAX_MEM_TO_PER_PERFC、
                                                 DMAX_PER_TO_PER_DPERFC. */
  
  uint32_t SrcWidth;                  /*!< Specifies source transfer width.
                                           This parameter can be a value of @ref DMAX_Source_Transfer_Width 
                                           @note This configuration is is used for DMAX_DMAFC_CIRCULAR、DMAX_DMAFC_NORMAL、DMAX_PERFC mode and not for DMAX_DMAFC_LLI mode */
  
  uint32_t DstWidth;                  /*!< Specifies destination transfer width.
                                           This parameter can be a value of @ref DMAX_Destination_Transfer_Width
                                           @note This configuration is is used for DMAX_DMAFC_CIRCULAR、DMAX_DMAFC_NORMAL、DMAX_PERFC mode and not for DMAX_DMAFC_LLI mode */
  
  uint32_t SrcBurstLen;               /*!< Specifies source burst transaction length.
                                           This parameter can be a value of @ref DMAX_Source_Burst_Transaction_Length
                                           @note This configuration is for peripheral，not for memory
                                           @note This configuration is is used for DMAX_DMAFC_CIRCULAR、DMAX_DMAFC_NORMAL、DMAX_PERFC mode and not for DMAX_DMAFC_LLI mode */
  
  uint32_t DstBurstLen;               /*!< Specifies destination burst transaction length.
                                           This parameter can be a value of @ref DMAX_Destination_Burst_Transaction_Length 
                                           @note This configuration is for peripheral，not for memory
                                           @note This configuration is is used for DMAX_DMAFC_CIRCULAR、DMAX_DMAFC_NORMAL、DMAX_PERFC mode and not for DMAX_DMAFC_LLI mode */

  uint32_t SrcInc;                    /*!< Specifies source address increment.
                                           This parameter can be a value of @ref DMAX_Source_Address_Increment
                                           @note This configuration is is used for DMAX_DMAFC_CIRCULAR、DMAX_DMAFC_NORMAL、DMAX_PERFC mode and not for DMAX_DMAFC_LLI mode */
  
  uint32_t DstInc;                   /*!< Specifies destination address increment.
                                           This parameter can be a value of @ref DMAX_Destination_Address_Increment
                                           @note This configuration is is used for DMAX_DMAFC_CIRCULAR、DMAX_DMAFC_NORMAL、DMAX_PERFC mode and not for DMAX_DMAFC_LLI mode */
  
  uint32_t Mode;                      /*!< Specifies the operation mode of the DMAX Channelx.
                                           This parameter can be a value of @ref DMAX_mode 
                                           @note In circular mode, the maximum circular transfer length does not exceed 65536.*/
  
  uint32_t SrcBlkType;                /*!< Specifies Source Block Transfer Type.
                                           This parameter can be a value of @ref DMAX_Source_Block_Type
                                           @note This configuration is used for DMAX_DMAFC_CIRCULAR 、DMAX_DMAFC_LLI mode and not for DMAX_DMAFC_NORMAL、DMAX_PERFC mode
                                           @note For DMAX_DMAFC_CIRCULAR mode, SrcBlkType and DstBlkType Cannot be configured to 0 at the same time */
  
  uint32_t DstBlkType;                /*!< Specifies Destination Block Transfer Type.
                                           This parameter can be a value of @ref DMAX_Destination_Block_Type
                                           @note This configuration is used for DMAX_DMAFC_CIRCULAR 、DMAX_DMAFC_LLI mode and not for DMAX_DMAFC_NORMAL、DMAX_PERFC mode
                                           @note For DMAX_DMAFC_CIRCULAR mode, SrcBlkType and DstBlkType Cannot be configured to 0 at the same time */

  
  uint32_t SrcHandshakeType;          /*!< Specifies source handshake type.
                                           This parameter can be a value of @ref DMAX_Source_Handshake_Type
                                           @note This configuration is for peripheral，not for memory */
  
  uint32_t DstHandshakeType;          /*!< Specifies destination handshake type.
                                           This parameter can be a value of @ref DMAX_Destination_Handshake_Type
                                           @note This configuration is for peripheral，not for memory */
  
  uint32_t Priority;                  /*!< Specifies channel priority.
                                           This parameter can be a value of @ref DMAX_Priority_level */
  
  uint32_t BlockMaxLen;               /*!<  Specifies the maximum length of a block.
                                            This parameter must be a number between Min_Data = 1 and Max_Data = 65536.
                                            Macro DMAX_BLOCK_DEFAULT_MAX_LEN is the default maximum length of a block.
                                             @note This configuration is for DMAX_DMAFC_NORMAL mode,not for DMAX_DMAFC_CIRCULAR、DMAX_DMAFC_LLI、DMAX_PERFC mode */
  
  DMAX_LLITypeDef *LLIPTR;            /*!<  Pointer to first LLI.
                                            @note This configuration is is used for DMAX_DMAFC_LLI mode and not for DMAX_DMAFC_CIRCULAR、DMAX_DMAFC_NORMAL、DMAX_PERFC mode */
                                            
  uint32_t LMS;                       /*!<  LLI master interface for the first block.
                                            This parameter can be a value of @ref DMAX_LLI_LMS
                                            @note This configuration is is used for DMAX_DMAFC_LLI mode and not for DMAX_DMAFC_CIRCULAR、DMAX_DMAFC_NORMAL、DMAX_PERFC mode */
} DMAX_InitTypeDef;

/**
  * @brief  HAL DMAX State structures definition
  */
typedef enum
{
  HAL_DMAX_STATE_RESET             = 0x00U,  /*!< DMAX not yet initialized or disabled    */
  HAL_DMAX_STATE_READY             = 0x01U,  /*!< DMAX initialized and ready for use      */
  HAL_DMAX_STATE_BUSY              = 0x02U,  /*!< DMAX process is ongoing                 */
  HAL_DMAX_STATE_TIMEOUT           = 0x03U   /*!< DMAX timeout state                      */
}HAL_DMAX_StateTypeDef;

/**
  * @brief  HAL DMAX Error Code structure definition
  */
typedef enum
{
  HAL_DMAX_FULL_TRANSFER           = 0x00U,    /*!< Full transfer     */
}HAL_DMAX_LevelCompleteTypeDef;

/** 
  * @brief  HAL DMAX Callback ID structure definition
  */
typedef enum
{
  HAL_DMAX_XFER_CPLT_CB_ID            = 0x00U,    /*!< DMAX transfer complete     */
  HAL_DMAX_XFER_BLOCK_CPLT_CB_ID      = 0x01U,    /*!< DMAX block transfer complete     */
  HAL_DMAX_XFER_SRCTRAN_CPLT_CB_ID    = 0x02U,    /*!< DMAX source transaction complete     */
  HAL_DMAX_XFER_DSTTRAN_CPLT_CB_ID    = 0x03U,    /*!< DMAX destination transaction complete     */
  HAL_DMAX_XFER_ERROR_CB_ID           = 0x04U,    /*!< Error             */
  HAL_DMAX_XFER_ABORT_CB_ID           = 0x05U,    /*!< Abort             */
  HAL_DMAX_XFER_DIS_CB_ID             = 0x06U,
  HAL_DMAX_XFER_SUSP_CB_ID            = 0x07U,
  HAL_DMAX_XFER_SSUSP_CB_ID           = 0x08U,
  HAL_DMAX_XFER_LKCLR_CB_ID           = 0x09U,
  HAL_DMAX_XFER_ALL_CB_ID             = 0x0AU     /*!< All               */
}HAL_DMAX_CallbackIDTypeDef;

/** 
  * @brief  DMAX handle Structure definition
  */
typedef struct __DMAX_HandleTypeDef
{
  DMAX_Channel_TypeDef   *Instance;                       /*!< Register base address                  */
  
  DMAX_InitTypeDef       Init;                            /*!< DMAX communication parameters           */ 
  
  HAL_LockTypeDef       Lock;                            /*!< DMAX locking object                     */  
  
  HAL_DMAX_StateTypeDef  State;                           /*!< DMAX transfer state                     */
  
  void                  *Parent;                                                      /*!< Parent object state                    */  
  
  void                  (* XferCpltCallback)( struct __DMAX_HandleTypeDef * hdmaxh);          /*!< DMAX transfer complete callback         */
  
  void                  (* XferBlockCpltCallback)( struct __DMAX_HandleTypeDef * hdmaxh);     /*!< DMAX block transfer complete callback         */
  
  void                  (* XferSrcTranCpltCallback)( struct __DMAX_HandleTypeDef * hdmaxh);   /*!< DMAX source transaction complete callback         */
  
  void                  (* XferDstTranCpltCallback)( struct __DMAX_HandleTypeDef * hdmaxh);   /*!< DMAX destination transaction complete callback         */
  
  void                  (* XferErrorCallback)( struct __DMAX_HandleTypeDef * hdmaxh);         /*!< DMA transfer error callback            */

  void                  (* XferAbortCallback)( struct __DMAX_HandleTypeDef * hdmaxh);         /*!< DMAX transfer abort callback            */
  
  void                  (* XferDisableCallback)( struct __DMAX_HandleTypeDef * hdmaxh);         /*!< DMAX channel diable callback            */
  
  void                  (* XferSuspendCallback)( struct __DMAX_HandleTypeDef * hdmaxh);         /*!< DMAX channel suspend callback            */
  
  void                  (* XferSrcSuspendCallback)( struct __DMAX_HandleTypeDef * hdmaxh);         /*!< DMAX channel source suspend callback            */
  
  void                  (* XferLockClearCallback)( struct __DMAX_HandleTypeDef * hdmaxh);         /*!< DMAX channel lock clear callback            */
  
  __IO uint32_t         ErrorCode;                                                    /*!< DMAX Error code                         */

  DMAX_TypeDef            *DmaxBaseAddress;                                             /*!< DMAX Channel Base Address               */
  
  uint32_t               ChannelIndex;                                                /*!< DMAX Channel Index                      */  
  
  __IO uint32_t          BlockNum;                                                    /* Number of blocks to be transfered */
  
  __IO uint32_t          RemainLen;                                                   /* Length remaining to be transfered (not enough for one block length) */

} DMAX_HandleTypeDef;    
/**
  * @}
  */

/* Exported constants --------------------------------------------------------*/

/** @defgroup DMAX_Exported_Constants DMAX Exported Constants
  * @{
  */

/** @defgroup DMAX_Error_Code DMAX Error Code
  * @{
  */
#define HAL_DMAX_ERROR_NONE                     0x00000000U    /*!< No error             */
#define HAL_DMAX_ERROR_TE                       0x00000001U    /*!< Transfer error       */
#define HAL_DMAX_ERROR_NO_XFER                  0x00000002U    /*!< no ongoing transfer  */
#define HAL_DMAX_ERROR_TIMEOUT                  0x00000004U    /*!< Timeout error        */
#define HAL_DMAX_ERROR_NOT_SUPPORTED            0x00000008U    /*!< Not supported mode   */

#define HAL_DMAX_ERROR_CH_WRONCHENE             0x00000010U
#define HAL_DMAX_ERROR_CH_RD2RWOE               0x00000020U
#define HAL_DMAX_ERROR_CH_WR2ROE                0x00000040U
#define HAL_DMAX_ERROR_CH_DECE                  0x00000080U
#define HAL_DMAX_ERROR_CH_MULBLKTYPE            0x00000100U
#define HAL_DMAX_ERROR_CH_LLIINVAE              0x00000200U
#define HAL_DMAX_ERROR_CH_LLIWRSLVE             0x00000400U
#define HAL_DMAX_ERROR_CH_LLIRDSLVE             0x00000800U
#define HAL_DMAX_ERROR_CH_LLIWRDECE             0x00001000U
#define HAL_DMAX_ERROR_CH_LLIRDDECE             0x00002000U
#define HAL_DMAX_ERROR_CH_DSLVE                 0x00004000U
#define HAL_DMAX_ERROR_CH_SSLVE                 0x00008000U
#define HAL_DMAX_ERROR_CH_DDECE                 0x00010000U
#define HAL_DMAX_ERROR_CH_SDECE                 0x00020000U
#define HAL_DMAX_ERROR_COM_UDE                  0x00040000U
#define HAL_DMAX_ERROR_COM_RD2WOE               0x00080000U
#define HAL_DMAX_ERROR_COM_WR2ROE               0x00100000U
#define HAL_DMAX_ERROR_COM_DE                   0x00200000U

/**
  * @}
  */


/** @defgroup DMAX_Data_transfer_direction DMAX Data transfer direction
  * @{
  */
#define DMAX_MEM_TO_MEM_DMAFC     0x00000000U                                      /*!< Memory to memory direction, DMA for flow control */
#define DMAX_MEM_TO_PER_DMAFC     ((uint32_t)DMAX_CCFGRH_TTFF_0)                     /*!< Memory to peripheral direction, DMA for flow control */
#define DMAX_PER_TO_MEM_DMAFC     ((uint32_t)DMAX_CCFGRH_TTFF_1)                     /*!< Peripheral to memory direction, DMA for flow control */
#define DMAX_PER_TO_PER_DMAFC     ((uint32_t)DMAX_CCFGRH_TTFF_1 | DMAX_CCFGRH_TTFF_0)  /*!< Peripheral to Peripheral direction, DMA for flow control */
#define DMAX_PER_TO_MEM_PERFC     ((uint32_t)DMAX_CCFGRH_TTFF_2)                     /*!< Peripheral to memory direction, Peripheral for flow control */
#define DMAX_PER_TO_PER_SPERFC    ((uint32_t)DMAX_CCFGRH_TTFF_2 | DMAX_CCFGRH_TTFF_0)  /*!< Peripheral to Peripheral direction, source Peripheral for flow control */
#define DMAX_MEM_TO_PER_PERFC     ((uint32_t)DMAX_CCFGRH_TTFF_2 | DMAX_CCFGRH_TTFF_1)  /*!< Memory to peripheral direction, Peripheral for flow control */
#define DMAX_PER_TO_PER_DPERFC    ((uint32_t)DMAX_CCFGRH_TTFF)                       /*!< Peripheral to Peripheral direction, destination Peripheral for flow control */
/**
  * @}
  */

/** @defgroup DMAX_Source_Transfer_Width DMAX Source Transfer Width
  * @{
  */
#define DMAX_SRC_WIDTH_8BITS          0x00000000U                                       /*!< Source transfer width is 8 bits     */
#define DMAX_SRC_WIDTH_16BITS         ((uint32_t)DMAX_CCRL_SWID_0)                      /*!< Source transfer width is 16 bits     */
#define DMAX_SRC_WIDTH_32BITS         ((uint32_t)DMAX_CCRL_SWID_1)                      /*!< Source transfer width is 32 bits     */
#define DMAX_SRC_WIDTH_64BITS         ((uint32_t)(DMAX_CCRL_SWID_1 | DMAX_CCRL_SWID_0)) /*!< Source transfer width is 64 bits     */
/**
  * @}
  */
  
/** @defgroup DMAX_Destination_Transfer_Width DMAX Destination Transfer Width
  * @{
  */
#define DMAX_DST_WIDTH_8BITS       0x00000000U                                      /*!< Destination transfer width is 8 bits     */
#define DMAX_DST_WIDTH_16BITS     ((uint32_t)DMAX_CCRL_DWID_0)                      /*!< Destination transfer width is 16 bits     */
#define DMAX_DST_WIDTH_32BITS     ((uint32_t)DMAX_CCRL_DWID_1)                      /*!< Destination transfer width is 32 bits     */
#define DMAX_DST_WIDTH_64BITS     ((uint32_t)(DMAX_CCRL_DWID_1 | DMAX_CCRL_DWID_0)) /*!< Destination transfer width is 64 bits     */
/**
  * @}
  */
  
/** @defgroup DMAX_Source_Burst_Transaction_Length DMAX Source Burst Transaction Length
  * @{
  */
#define DMAX_SRC_BURST_LEN_1         0x00000000U                                                                /*!< Number of data items to be transferred is 1     */
#define DMAX_SRC_BURST_LEN_4         ((uint32_t)DMAX_CCRL_SMSIZE_0)                                             /*!< Number of data items to be transferred is 4     */
#define DMAX_SRC_BURST_LEN_8         ((uint32_t)DMAX_CCRL_SMSIZE_1)                                             /*!< Number of data items to be transferred is 8     */
#define DMAX_SRC_BURST_LEN_16        ((uint32_t)(DMAX_CCRL_SMSIZE_1 | DMAX_CCRL_SMSIZE_0))                      /*!< Number of data items to be transferred is 16     */
#define DMAX_SRC_BURST_LEN_32        ((uint32_t)DMAX_CCRL_SMSIZE_2)                                             /*!< Number of data items to be transferred is 32     */
#define DMAX_SRC_BURST_LEN_64        ((uint32_t)(DMAX_CCRL_SMSIZE_2 | DMAX_CCRL_SMSIZE_0))                      /*!< Number of data items to be transferred is 64     */
#define DMAX_SRC_BURST_LEN_128       ((uint32_t)(DMAX_CCRL_SMSIZE_2 | DMAX_CCRL_SMSIZE_1))                      /*!< Number of data items to be transferred is 128     */
#define DMAX_SRC_BURST_LEN_256       ((uint32_t)(DMAX_CCRL_SMSIZE_2 | DMAX_CCRL_SMSIZE_1 | DMAX_CCRL_SMSIZE_0)) /*!< Number of data items to be transferred is 256     */
#define DMAX_SRC_BURST_LEN_512       ((uint32_t)DMAX_CCRL_SMSIZE_3)                                             /*!< Number of data items to be transferred is 512     */
#define DMAX_SRC_BURST_LEN_1024      ((uint32_t)(DMAX_CCRL_SMSIZE_3 | DMAX_CCRL_SMSIZE_0))                      /*!< Number of data items to be transferred is 1024     */
/**
  * @}
  */

/** @defgroup DMAX_Destination_Burst_Transaction_Length DMAX Destination Burst Transaction Length
  * @{
  */
#define DMAX_DST_BURST_LEN_1         0x00000000U                                                                /*!< Number of data items to be transferred is 1     */
#define DMAX_DST_BURST_LEN_4         ((uint32_t)DMAX_CCRL_DMSIZE_0)                                             /*!< Number of data items to be transferred is 4     */
#define DMAX_DST_BURST_LEN_8         ((uint32_t)DMAX_CCRL_DMSIZE_1)                                             /*!< Number of data items to be transferred is 8     */
#define DMAX_DST_BURST_LEN_16        ((uint32_t)(DMAX_CCRL_DMSIZE_1 | DMAX_CCRL_DMSIZE_0))                      /*!< Number of data items to be transferred is 16     */
#define DMAX_DST_BURST_LEN_32        ((uint32_t)DMAX_CCRL_DMSIZE_2)                                             /*!< Number of data items to be transferred is 32     */
#define DMAX_DST_BURST_LEN_64        ((uint32_t)(DMAX_CCRL_DMSIZE_2 | DMAX_CCRL_DMSIZE_0))                      /*!< Number of data items to be transferred is 64     */
#define DMAX_DST_BURST_LEN_128       ((uint32_t)(DMAX_CCRL_DMSIZE_2 | DMAX_CCRL_DMSIZE_1))                      /*!< Number of data items to be transferred is 128     */
#define DMAX_DST_BURST_LEN_256       ((uint32_t)(DMAX_CCRL_DMSIZE_2 | DMAX_CCRL_DMSIZE_1 | DMAX_CCRL_DMSIZE_0)) /*!< Number of data items to be transferred is 256     */
#define DMAX_DST_BURST_LEN_512       ((uint32_t)DMAX_CCRL_DMSIZE_3 )                                            /*!< Number of data items to be transferred is 512     */
#define DMAX_DST_BURST_LEN_1024      ((uint32_t)(DMAX_CCRL_DMSIZE_3 | DMAX_CCRL_DMSIZE_0))                      /*!< Number of data items to be transferred is 1024     */
/**
  * @}
  */
  
/** @defgroup DMAX_Source_Address_Increment Source Address Increment
  * @{
  */
#define DMAX_SRC_ADDR_INC            0x00000000U                    /*!< Increments the source address     */
#define DMAX_SRC_ADDR_FIX            ((uint32_t)DMAX_CCRL_SINC)     /*!< No change in the source address     */
/**
  * @}
  */

/** @defgroup DMAX_Destination_Address_Increment Destination Address Increment
  * @{
  */
#define DMAX_DST_ADDR_INC            0x00000000U                    /*!< Increments the destination address     */
#define DMAX_DST_ADDR_FIX            ((uint32_t)DMAX_CCRL_DINC)     /*!< No change in the destination address     */
/**
  * @}
  */
  
/** @defgroup DMAX_mode DMAX mode
  * @{
  */
#define DMAX_DMAFC_NORMAL         0x00000000U                  /*!< DMA for flow control, Normal mode   */
#define DMAX_DMAFC_CIRCULAR       0x00000001U                  /*!< DMA for flow control, Circular mode */
#define DMAX_DMAFC_LLI            0x00000002U                  /*!< DMA for flow control, LLI mode */
#define DMAX_PERFC                0x00000003U                  /*!< Peripheral for flow control */
/**
  * @}
  */
  
/** @defgroup DMAX_Source_Block_Type Source Block Type
  * @{
  */
#define DMAX_SRC_CONTINUE      0x00000000U                       /*!< Contiguous Multiblock Type used for Source Transfer     */
#define DMAX_SRC_RELOAD        ((uint32_t)DMAX_CCFGRL_SBTYP_0)   /*!< Reload Multiblock Type used for Source Transfer     */
#define DMAX_SRC_LL            ((uint32_t)DMAX_CCFGRL_SBTYP)     /*!< Linked List based Multiblock Type used for Source Transfer    */
/**
  * @}
  */
  
/** @defgroup DMAX_Destination_Block_Type Destination Block Type
  * @{
  */
#define DMAX_DST_CONTINUE      0x00000000U                       /*!< Contiguous Multiblock Type used for Destination Transfer     */
#define DMAX_DST_RELOAD        ((uint32_t)DMAX_CCFGRL_DBTYP_0)   /*!< Reload Multiblock Type used for Destination Transfer     */
#define DMAX_DST_LL            ((uint32_t)DMAX_CCFGRL_DBTYP)     /*!< Linked List based Multiblock Type used for Destination Transfer    */
/**
  * @}
  */

/** @defgroup DMAX_Source_Handshake_Type Source Handshake Type
  * @{
  */
#define DMAX_SRC_HS_TYPE_HARD         0x00000000U                     /*!< Select hardware handshake for source    */
#define DMAX_SRC_HS_TYPE_SOFT         ((uint32_t)DMAX_CCFGRH_SHSSEL)  /*!< Select software handshake for source    */
/**
  * @}
  */

/** @defgroup DMAX_Destination_Handshake_Type Destination Handshake Type
  * @{
  */
#define DMAX_DST_HS_TYPE_HARD         0x00000000U                     /*!< Select hardware handshake for destination    */
#define DMAX_DST_HS_TYPE_SOFT         ((uint32_t)DMAX_CCFGRH_DHSSEL)  /*!< Select software handshake for destination    */
/**
  * @}
  */

/** @defgroup DMAX_Priority_level DMAX Priority level
  * @{
  */
#define DMAX_PRIORITY_0             0x00000000U
#define DMAX_PRIORITY_1             ((uint32_t)DMAX_CCFGRH_PRIOR_0)
#define DMAX_PRIORITY_2             ((uint32_t)DMAX_CCFGRH_PRIOR_1)
#define DMAX_PRIORITY_3             ((uint32_t)(DMAX_CCFGRH_PRIOR_1 | DMAX_CCFGRH_PRIOR_0))
#define DMAX_PRIORITY_4             ((uint32_t)DMAX_CCFGRH_PRIOR_2)
#define DMAX_PRIORITY_5             ((uint32_t)(DMAX_CCFGRH_PRIOR_2 | DMAX_CCFGRH_PRIOR_0))
#define DMAX_PRIORITY_6             ((uint32_t)(DMAX_CCFGRH_PRIOR_2 | DMAX_CCFGRH_PRIOR_1))
#define DMAX_PRIORITY_7             ((uint32_t)(DMAX_CCFGRH_PRIOR))
/**
  * @}
  */

/** @defgroup DMAX_Block_Default_Max_Len The default maximum length of a block
  * @{
  */
#define DMAX_BLOCK_DEFAULT_MAX_LEN  65536U     /*!< The default maximum length of a block    */
/**
  * @}
  */

/** @defgroup DMAX_NP_LASTWR_EN Interrupt enable
  * @{
  */
#define DMAX_NP_LW_DIS            0x00000000U                       /*!< Non Posted Last Write Disable */
#define DMAX_NP_LW_EN            ((uint32_t)DMAX_CCRL_NPLWEN)       /*!< Non Posted Last Write Enable */
/**
  * @}
  */

/** @defgroup DMAX_DST_BUS_SEL DESTINATION BUS SELECT
  * @{
  */
#define DMAX_DST_BUS_SYS             0x00000000U                        /*!< Use the system bus as the Destination for channel */
#define DMAX_DST_BUS_TCM             ((uint32_t)DMAX_CCRL_DBUS)         /*!< Use the TCM as the Destination for channel */
/**
  * @}
  */

/** @defgroup DMAX_SRC_BUS_SEL SOURCE BUS SELECT
  * @{
  */
#define DMAX_SRC_BUS_SYS             0x00000000U                        /*!< Use the system bus as the source for channel */
#define DMAX_SRC_BUS_TCM             ((uint32_t)DMAX_CCRL_SBUS)         /*!< Use the TCM as the source for channel */
/**
  * @}
  */

/** @defgroup DMAX_DST_SMS DESTINATION master interface select
  * @{
  */
#define DMAX_DST_MI_1            0x00000000U                        /*!< DESTINATION Master interface 1 */
#define DMAX_DST_MI_2            ((uint32_t)DMAX_CCRL_DMS)          /*!< DESTINATION Master interface 2 */
/**
  * @}
  */

/** @defgroup DMAX_SRC_SMS SOURCE master interface select
  * @{
  */
#define DMAX_SRC_MI_1            0x00000000U                        /*!< Source Master interface 1 */
#define DMAX_SRC_MI_2            ((uint32_t)DMAX_CCRL_SMS)          /*!< Source Master interface 2 */
/**
  * @}
  */


/** @defgroup DMAX_LLI_VALID LLI VALID
  * @{
  */
#define DMAX_LLI_INVALID          0x00000000U
#define DMAX_LLI_VALID            ((uint32_t)DMAX_CCRH_LLIVAD)
/**
  * @}
  */
  
/** @defgroup DMAX_LLI_LAST LLI LAST
  * @{
  */
#define DMAX_LLI_NONLAST          0x00000000U
#define DMAX_LLI_LAST            ((uint32_t)DMAX_CCRH_LLILAST)
/**
  * @}
  */


/** @defgroup DMAX_BTC_IE  Block transfer complete interrupt enable 
  * @{
  */
#define DMAX_BTC_IE_DIS          0x00000000U
#define DMAX_BTC_IE_EN           ((uint32_t)DMAX_CCRH_BTCIE)
/**
  * @}
  */

/** @defgroup DMAX_DST_Burst_LEN Destination Burst Length
  * @{
  */
#define DMAX_DST_BUSRT_LEN_DIS          0x00000000U
#define DMAX_DST_BUSRT_LEN_EN          ((uint32_t)DMAX_CCRH_AWLENEN)
/**
  * @}
  */

/** @defgroup DMAX_SRC_Burst_LEN Source Burst Length
  * @{
  */
#define DMAX_SRC_BUSRT_LEN_DIS          0x00000000U
#define DMAX_SRC_BUSRT_LEN_EN          ((uint32_t)DMAX_CCRH_ARLENEN)
/**
  * @}
  */

/** @defgroup DMAX_LLI_LMS LLI master interface select
  * @{
  */
#define DMAX_LLI_MI_1            0x00000000U                          /*!< LLI Master interface 1 */
#define DMAX_LLI_MI_2            ((uint32_t)DMAX_CLLPR_LMS)           /*!< LLI Master interface 2 */
/**
  * @}
  */

/** @defgroup DMAX_CH_LOCK_LEVEL channel lock level
  * @{
  */
#define DMAX_CH_LOCK_LEVEL_TRANSFER    0x00000000U                         /*!< Over complete DMA transfer */
#define DMAX_CH_LOCK_LEVEL_BLK         ((uint32_t)DMAX_CCFGRH_LCLVL_0)     /*!< Over complete DMA block transfer */
/**
  * @}
  */



/** @defgroup DMAX_Req_Tpye DMAX request type
  * @{
  */
#define DMAX_REQ_TYPE_SRC  0x0U     /* DMAX request from source peripheral */
#define DMAX_REQ_TYPE_DST  0x1U     /* DMAX request for destination peripheral */
/**
  * @}
  */


/** @defgroup DMAX_Req_Num DMAX request number
  * @{
  */
#define DMAX_REQ_NUM_0  0U
#define DMAX_REQ_NUM_1  1U
#define DMAX_REQ_NUM_2  2U
#define DMAX_REQ_NUM_3  3U
#define DMAX_REQ_NUM_4  4U
#define DMAX_REQ_NUM_5  5U
#define DMAX_REQ_NUM_6  6U
#define DMAX_REQ_NUM_7  7U
#define DMAX_REQ_NUM_8  8U
#define DMAX_REQ_NUM_9  9U
#define DMAX_REQ_NUM_10 10U
#define DMAX_REQ_NUM_11 11U
#define DMAX_REQ_NUM_12 12U
#define DMAX_REQ_NUM_13 13U
#define DMAX_REQ_NUM_14 14U
#define DMAX_REQ_NUM_15 15U

/**
  * @}
  */

/** @defgroup DMAX_Req_Func DMAX request function
  * @{
  */
#define DMAX_REQ_FUNC_ADC1             0U
#define DMAX_REQ_FUNC_ADC2             1U
#define DMAX_REQ_FUNC_DAC1             2U
#define DMAX_REQ_FUNC_DAC2             3U
//#define DMAX_REQ_FUNC_SPI1_RX          4U
//#define DMAX_REQ_FUNC_SPI1_TX          5U
//#define DMAX_REQ_FUNC_SPI2_RX          6U
//#define DMAX_REQ_FUNC_SPI2_TX          7U
//#define DMAX_REQ_FUNC_SPI3_RX          8U
//#define DMAX_REQ_FUNC_SPI3_TX          9U
//#define DMAX_REQ_FUNC_SPI4_RX          10U
//#define DMAX_REQ_FUNC_SPI4_TX          11U
//#define DMAX_REQ_FUNC_SPI5_RX          12U
//#define DMAX_REQ_FUNC_SPI5_TX          13U
#define DMAX_REQ_FUNC_DAO_RX           14U
#define DMAX_REQ_FUNC_DAI_TX           15U
#define DMAX_REQ_FUNC_UART1_RX         16U
#define DMAX_REQ_FUNC_UART1_TX         17U
#define DMAX_REQ_FUNC_UART2_RX         18U
#define DMAX_REQ_FUNC_UART2_TX         19U
#define DMAX_REQ_FUNC_UART3_RX         20U
#define DMAX_REQ_FUNC_UART3_TX         21U
#define DMAX_REQ_FUNC_UART4_RX         22U
#define DMAX_REQ_FUNC_UART4_TX         23U
#define DMAX_REQ_FUNC_USART1_RX        24U
#define DMAX_REQ_FUNC_USART1_TX        25U
#define DMAX_REQ_FUNC_USART2_RX        26U
#define DMAX_REQ_FUNC_USART2_TX        27U
#define DMAX_REQ_FUNC_USART3_RX        28U
#define DMAX_REQ_FUNC_USART3_TX        29U
#define DMAX_REQ_FUNC_USART4_RX        30U
#define DMAX_REQ_FUNC_USART4_TX        31U
#define DMAX_REQ_FUNC_LPUART1_RX       32U
#define DMAX_REQ_FUNC_LPUART1_TX       33U
//#define DMAX_REQ_FUNC_I2C1_RX          34U
//#define DMAX_REQ_FUNC_I2C1_TX          35U
//#define DMAX_REQ_FUNC_I2C2_RX          36U
//#define DMAX_REQ_FUNC_I2C2_TX          37U
//#define DMAX_REQ_FUNC_I2C3_RX          38U
//#define DMAX_REQ_FUNC_I2C3_TX          39U
//#define DMAX_REQ_FUNC_I2C4_RX          40U
//#define DMAX_REQ_FUNC_I2C4_TX          41U
#define DMAX_REQ_FUNC_TIM1_CH1         42U
#define DMAX_REQ_FUNC_TIM1_CH2         43U
#define DMAX_REQ_FUNC_TIM1_CH3         44U
#define DMAX_REQ_FUNC_TIM1_CH4         45U
#define DMAX_REQ_FUNC_TIM1_UP          46U
#define DMAX_REQ_FUNC_TIM1_TRIG        47U
#define DMAX_REQ_FUNC_TIM1_COM         48U
#define DMAX_REQ_FUNC_TIM8_CH1         49U
#define DMAX_REQ_FUNC_TIM8_CH2         50U
#define DMAX_REQ_FUNC_TIM8_CH3         51U
#define DMAX_REQ_FUNC_TIM8_CH4         52U
#define DMAX_REQ_FUNC_TIM8_UP          53U
#define DMAX_REQ_FUNC_TIM8_TRIG        54U
#define DMAX_REQ_FUNC_TIM8_COM         55U
#define DMAX_REQ_FUNC_TIM6_UP          56U
#define DMAX_REQ_FUNC_TIM7_UP          57U
#define DMAX_REQ_FUNC_TIM2_CH1         58U
#define DMAX_REQ_FUNC_TIM2_CH2         59U
#define DMAX_REQ_FUNC_TIM2_CH3         60U
#define DMAX_REQ_FUNC_TIM2_CH4         61U
#define DMAX_REQ_FUNC_TIM2_UP          62U
#define DMAX_REQ_FUNC_TIM2_TRIG        63U
#define DMAX_REQ_FUNC_TIM3_CH1         64U
#define DMAX_REQ_FUNC_TIM3_CH2         65U
#define DMAX_REQ_FUNC_TIM3_CH3         66U
#define DMAX_REQ_FUNC_TIM3_CH4         67U
#define DMAX_REQ_FUNC_TIM3_UP          68U
#define DMAX_REQ_FUNC_TIM3_TRIG        69U
#define DMAX_REQ_FUNC_TIM4_CH1         70U
#define DMAX_REQ_FUNC_TIM4_CH2         71U
#define DMAX_REQ_FUNC_TIM4_CH3         72U
#define DMAX_REQ_FUNC_TIM4_CH4         73U
#define DMAX_REQ_FUNC_TIM4_UP          74U
#define DMAX_REQ_FUNC_TIM4_TRIG        75U
#define DMAX_REQ_FUNC_TIM5_CH1         76U
#define DMAX_REQ_FUNC_TIM5_CH2         77U
#define DMAX_REQ_FUNC_TIM5_CH3         78U
#define DMAX_REQ_FUNC_TIM5_CH4         79U
#define DMAX_REQ_FUNC_TIM5_UP          80U
#define DMAX_REQ_FUNC_TIM5_TRIG        81U
#define DMAX_REQ_FUNC_OSPI_RD          82U
#define DMAX_REQ_FUNC_OSPI_WR          83U
#define DMAX_REQ_FUNC_I3C_HOST_RX      84U
#define DMAX_REQ_FUNC_I3C_HOST_TX      85U
#define DMAX_REQ_FUNC_I3C_SLAVE_RX     86U
#define DMAX_REQ_FUNC_I3C_SLAVE_TX     87U

#define DMAX_REQ_FUNC_END              88U
/**
  * @}
  */



/**
  * @}
  */

/* Exported macros -----------------------------------------------------------*/
/** @defgroup DMAX_Exported_Macros DMAX Exported Macros
  * @{
  */

/** @brief  Reset DMAX handle state.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_RESET_HANDLE_STATE(__HANDLE__) ((__HANDLE__)->State = HAL_DMAX_STATE_RESET)

/** @brief  Enable Non-POSTED Last Write.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_ENABLE_NP_LW(__HANDLE__)          SET_BIT(((__HANDLE__)->Instance->CCRL), DMAX_CCRL_NPLWEN)

/** @brief  Disable Non-POSTED Last Write.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_DISABLE_NP_LW(__HANDLE__)         CLEAR_BIT(((__HANDLE__)->Instance->CCRL), DMAX_CCRL_NPLWEN)

/**
  * @brief  Set Destination bus.
  * @param  __HANDLE__: DMAX handle
  * @param  __BUS__   : Destination bus
  *          This parameter can be one of the following values:
  *            @arg DMAX_DST_BUS_SYS:   Use the system bus as the Destination for channel
  *            @arg DMAX_DST_BUS_TCM:   Use the TCM as the Destination for channel
  * @retval None
  */
#define __HAL_DMAX_SET_DST_BUS(__HANDLE__, __BUS__)  MODIFY_REG((__HANDLE__)->Instance->CCRL, DMAX_CCRL_DBUS, __BUS__)

/**
  * @brief  Set Source bus.
  * @param  __HANDLE__: DMAX handle
  * @param  __BUS__   : Source bus
  *          This parameter can be one of the following values:
  *            @arg DMAX_SRC_BUS_SYS: Use the system bus as the Source for channel
  *            @arg DMAX_SRC_BUS_TCM: Use the TCM as the Source for channel
  * @retval None
  */
#define __HAL_DMAX_SET_SRC_BUS(__HANDLE__, __BUS__)  MODIFY_REG((__HANDLE__)->Instance->CCRL, DMAX_CCRL_SBUS, __BUS__)

/**
  * @brief  Set Source master interface.
  * @param  __HANDLE__: DMAX handle
  * @param  __MI__   : master interface
  *          This parameter can be one of the following values:
  *            @arg DMAX_SRC_MI_1: Source Master interface 1
  *            @arg DMAX_SRC_MI_2: Source Master interface 2
  * @retval None
  */
#define __HAL_DMAX_SET_SRC_MI(__HANDLE__, __MI__)  MODIFY_REG((__HANDLE__)->Instance->CCRL, DMAX_CCRL_SMS, __MI__)

/**
  * @brief  Set Destination master interface.
  * @param  __HANDLE__: DMAX handle
  * @param  __MI__   : master interface
  *          This parameter can be one of the following values:
  *            @arg DMAX_DST_MI_1: Destination Master interface 1
  *            @arg DMAX_DST_MI_2: Destination Master interface 2
  * @retval None
  */
#define __HAL_DMAX_SET_DST_MI(__HANDLE__, __MI__)  MODIFY_REG((__HANDLE__)->Instance->CCRL, DMAX_CCRL_DMS, __MI__)


/** @brief  Enable LLI valid.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_ENABLE_LLI_VAD(__HANDLE__)          SET_BIT(((__HANDLE__)->Instance->CCRH), DMAX_CCRH_LLIVAD)

/** @brief  Disable LLI valid.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_DISABLE_LLI_VAD(__HANDLE__)          CLEAR_BIT(((__HANDLE__)->Instance->CCRH), DMAX_CCRH_LLIVAD)

/** @brief  Enable LLI last.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_ENABLE_LLI_LAST(__HANDLE__)          SET_BIT(((__HANDLE__)->Instance->CCRH), DMAX_CCRH_LLILAST)

/** @brief  Disable LLI last.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_DISABLE_LLI_LAST(__HANDLE__)          CLEAR_BIT(((__HANDLE__)->Instance->CCRH), DMAX_CCRH_LLILAST)

/**
  * @brief  Set destination Burst Length.
  * @param  __HANDLE__: DMAX handle
  * @param  __LEN__   : Burst Length
  * @retval None
  */
#define __HAL_DMAX_SET_DST_BUSRT_LEN(__HANDLE__, __LEN__)  MODIFY_REG((__HANDLE__)->Instance->CCRH, DMAX_CCRH_AWLEN, ((__LEN__) << DMAX_CCRH_AWLEN_Pos))

/** @brief  Enable destination Burst Length.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_ENABLE_DST_BUSRT_LEN(__HANDLE__)          SET_BIT(((__HANDLE__)->Instance->CCRH), DMAX_CCRH_AWLENEN)

/** @brief  Disable destination Burst Length.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_DISABLE_DST_BUSRT_LEN(__HANDLE__)         CLEAR_BIT(((__HANDLE__)->Instance->CCRH), DMAX_CCRH_AWLENEN)

/**
  * @brief  Set source Burst Length.
  * @param  __HANDLE__: DMAX handle
  * @param  __LEN__   : Burst Length
  * @retval None
  */
#define __HAL_DMAX_SET_SRC_BUSRT_LEN(__HANDLE__, __LEN__)  MODIFY_REG((__HANDLE__)->Instance->CCRH, DMAX_CCRH_ARLEN, ((__LEN__) << DMAX_CCRH_ARLEN_Pos))

/** @brief  Enable source Burst Length.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_ENABLE_SRC_BUSRT_LEN(__HANDLE__)          SET_BIT(((__HANDLE__)->Instance->CCRH), DMAX_CCRH_ARLENEN)

/** @brief  Disable source Burst Length.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_DISABLE_SRC_BUSRT_LEN(__HANDLE__)          CLEAR_BIT(((__HANDLE__)->Instance->CCRH), DMAX_CCRH_ARLENEN)

/**
  * @brief  Set destination OUTSTANDING request limit.
  * @param  __HANDLE__: DMAX handle
  * @param  __VALUE__   :request limit
  * @retval None
  */
#define __HAL_DMAX_SET_DOSRLMT(__HANDLE__, __VALUE__)  MODIFY_REG((__HANDLE__)->Instance->CCFGRH, DMAX_CCFGRH_DOSRLMT, (__VALUE__) << DMAX_CCFGRH_DOSRLMT_Pos)

/**
  * @brief  Set Source OUTSTANDING request limit.
  * @param  __HANDLE__: DMAX handle
  * @param  __VALUE__   :request limit
  * @retval None
  */
#define __HAL_DMAX_SET_SOSRLMT(__HANDLE__, __VALUE__)  MODIFY_REG((__HANDLE__)->Instance->CCFGRH, DMAX_CCFGRH_SOSRLMT, (__VALUE__) << DMAX_CCFGRH_SOSRLMT_Pos)

/**
  * @brief  Enable channel lock.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_ENABLE_CH_LOCK(__HANDLE__)    SET_BIT((__HANDLE__)->Instance->CCFGRH, DMAX_CCFGRH_LCEN)

/**
  * @brief  Disable channel lock.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_DISABLE_CH_LOCK(__HANDLE__)    CLEAR_BIT((__HANDLE__)->Instance->CCFGRH, DMAX_CCFGRH_LCEN)

/**
  * @brief  Set channel lock level.
  * @param  __HANDLE__: DMAX handle
  * @param  __LEVEL__   : channel lock level
  *          This parameter can be one of the following values:
  *            @arg DMAX_CH_LOCK_LEVEL_TRANSFER: Over complete DMA transfer
  *            @arg DMAX_CH_LOCK_LEVEL_BLK     : Over complete DMA block transfer
  * @retval None
  */
#define __HAL_DMAX_SET_CH_LOCK_LEVEL(__HANDLE__, __LEVEL__)  MODIFY_REG((__HANDLE__)->Instance->CCFGRH, DMAX_CCFGRH_LCLVL, __LEVEL__)

/**
  * @brief  Get the specified DMAX channel Completed block transfer size.
  * @param  __HANDLE__: DMAX handle
  * @retval Completed block transfer size
  */
#define __HAL_DMAX_GET_CLT_BLK_SIZE(__HANDLE__)   READ_BIT(((__HANDLE__)->Instance->CSRL), DMAX_CSRL_CBTSIZE)

/**
  * @brief  Get the specified DMAX channel remaining data in FIFO.
  * @param  __HANDLE__: DMAX handle
  * @retval remaining data in FIFO
  */
#define __HAL_DMAX_GET_FIFO_REMAIN_SIZE(__HANDLE__)   READ_BIT(((__HANDLE__)->Instance->CSRH), DMAX_CSRH_DLIF)

/**
  * @brief  Enable Channel Source Software Handshake Last Request.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_ENABLE_SRC_LAST_REQ(__HANDLE__)  SET_BIT((__HANDLE__)->Instance->CSHSR, (DMAX_CSHSR_LSRCWE | DMAX_CSHSR_LSRC))

/**
  * @brief  Disable Channel Source Software Handshake Last Request.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_DISABLE_SRC_LAST_REQ(__HANDLE__)  MODIFY_REG((__HANDLE__)->Instance->CSHSR, \
                                                                 (DMAX_CSHSR_LSRCWE | DMAX_CSHSR_LSRC), DMAX_CSHSR_LSRCWE)

/**
  * @brief  Enable Channel Source Software Handshake Single Request.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_ENABLE_SRC_SINGLE_REQ(__HANDLE__)  SET_BIT((__HANDLE__)->Instance->CSHSR, (DMAX_CSHSR_SRSRC | DMAX_CSHSR_SRSRCWE))

/**
  * @brief  Disable Channel Source Software Handshake Single Request.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_DISABLE_SRC_SINGLE_REQ(__HANDLE__)  MODIFY_REG((__HANDLE__)->Instance->CSHSR, \
                                                                 (DMAX_CSHSR_SRSRC | DMAX_CSHSR_SRSRCWE), DMAX_CSHSR_SRSRCWE)

/**
  * @brief  Enable Channel Source Software Handshake Request.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_ENABLE_SRC_REQ(__HANDLE__)  SET_BIT((__HANDLE__)->Instance->CSHSR, (DMAX_CSHSR_RSRC | DMAX_CSHSR_RSRCWE))

/**
  * @brief  Disable Channel Source Software Handshake Request.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_DISABLE_SRC_REQ(__HANDLE__)  MODIFY_REG((__HANDLE__)->Instance->CSHSR, \
                                                                 (DMAX_CSHSR_RSRC | DMAX_CSHSR_RSRCWE), DMAX_CSHSR_RSRCWE)
/**
  * @brief  Enable Channel Source Software Handshake Last Request.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_ENABLE_DST_LAST_REQ(__HANDLE__)  SET_BIT((__HANDLE__)->Instance->CSHDR, (DMAX_CSHDR_LDSTWE | DMAX_CSHDR_LDST))

/**
  * @brief  Disable Channel Source Software Handshake Last Request.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_DISABLE_DST_LAST_REQ(__HANDLE__)  MODIFY_REG((__HANDLE__)->Instance->CSHDR, \
                                                                 (DMAX_CSHDR_LDSTWE | DMAX_CSHDR_LDST), DMAX_CSHDR_LDSTWE)

/**
  * @brief  Enable Channel Source Software Handshake Single Request.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_ENABLE_DST_SINGLE_REQ(__HANDLE__)  SET_BIT((__HANDLE__)->Instance->CSHDR, (DMAX_CSHDR_SRDST | DMAX_CSHDR_SRDSTWE))

/**
  * @brief  Disable Channel Source Software Handshake Single Request.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_DISABLE_DST_SINGLE_REQ(__HANDLE__)  MODIFY_REG((__HANDLE__)->Instance->CSHDR, \
                                                                 (DMAX_CSHDR_SRDST | DMAX_CSHDR_SRDSTWE), DMAX_CSHDR_SRDSTWE)

/**
  * @brief  Enable Channel Source Software Handshake Request.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_ENABLE_DST_REQ(__HANDLE__)  SET_BIT((__HANDLE__)->Instance->CSHDR, (DMAX_CSHDR_RDST | DMAX_CSHDR_RDSTWE))

/**
  * @brief  Disable Channel Source Software Handshake Request.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_DISABLE_DST_REQ(__HANDLE__)  MODIFY_REG((__HANDLE__)->Instance->CSHDR, \
                                                                 (DMAX_CSHDR_RDST | DMAX_CSHDR_RDSTWE), DMAX_CSHDR_RDSTWE)

/**
  * @brief  Enable Block transfer recovery request during linked list multiblock transfer.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_ENABLE_TRANS_RESUM(__HANDLE__)  SET_BIT((__HANDLE__)->Instance->CBTRR, DMAX_CBTRR_BTRESUM)

/* When the macro HAL_DMAX_IT_TRANSACTION_ENABLED is defined, 
   calling the HAL_DMAX_Start_IT function will additionally enable transaction interruption. */
/* #define HAL_DMAX_IT_TRANSACTION_ENABLED */
/**
  * @}
  */

/* Include DMAX HAL Extension module */
#include "py32h859_hal_dmax_ex.h"   

/* Exported functions --------------------------------------------------------*/
/** @addtogroup DMAX_Exported_Functions
  * @{
  */

/** @addtogroup DMAX_Exported_Functions_Group1
  * @{
  */
/* Initialization and de-initialization functions *****************************/
HAL_StatusTypeDef HAL_DMAX_Init(DMAX_HandleTypeDef *hdmax);
HAL_StatusTypeDef HAL_DMAX_DeInit(DMAX_HandleTypeDef *hdmax);
/**
  * @}
  */

/** @addtogroup DMAX_Exported_Functions_Group2
  * @{
  */
/* IO operation functions *****************************************************/
HAL_StatusTypeDef HAL_DMAX_Start(DMAX_HandleTypeDef *hdmax, uint32_t SrcAddress, uint32_t DstAddress, uint32_t DataLength);
HAL_StatusTypeDef HAL_DMAX_Start_IT(DMAX_HandleTypeDef *hdmax, uint32_t SrcAddress, uint32_t DstAddress, uint32_t DataLength);
HAL_StatusTypeDef HAL_DMAX_Abort(DMAX_HandleTypeDef *hdmax);
HAL_StatusTypeDef HAL_DMAX_Abort_IT(DMAX_HandleTypeDef *hdmax);
HAL_StatusTypeDef HAL_DMAX_PollForTransfer(DMAX_HandleTypeDef *hdmax, uint32_t CompleteLevel, uint32_t Timeout);
void HAL_DMAX_IRQHandler(DMAX_HandleTypeDef *hdmax);
HAL_StatusTypeDef HAL_DMAX_RegisterCallback(DMAX_HandleTypeDef *hdmax, HAL_DMAX_CallbackIDTypeDef CallbackID, void (* pCallback)( DMAX_HandleTypeDef * _hdmax));
HAL_StatusTypeDef HAL_DMAX_UnRegisterCallback(DMAX_HandleTypeDef *hdmax, HAL_DMAX_CallbackIDTypeDef CallbackID);
void HAL_DMAX_ChannelReq(DMAX_HandleTypeDef *hdmax, uint32_t ReqType, uint32_t ReqNum, uint32_t ReqFunc);

/**
  * @}
  */

/** @addtogroup DMAX_Exported_Functions_Group3
  * @{
  */
/* Peripheral State and Error functions ***************************************/
HAL_DMAX_StateTypeDef HAL_DMAX_GetState(DMAX_HandleTypeDef *hdmax);
uint32_t HAL_DMAX_GetError(DMAX_HandleTypeDef *hdmax);
/**
  * @}
  */

/**
  * @}
  */

/* Private macros ------------------------------------------------------------*/
/** @defgroup DMAX_Private_Macros DMAX Private Macros
  * @{
  */
  
#define IS_DMAX_DIRECTION(DIRECTION) (((DIRECTION) == DMAX_MEM_TO_MEM_DMAFC ) || \
                                      ((DIRECTION) == DMAX_MEM_TO_PER_DMAFC )  || \
                                      ((DIRECTION) == DMAX_PER_TO_MEM_DMAFC )  || \
                                      ((DIRECTION) == DMAX_PER_TO_PER_DMAFC )  || \
                                      ((DIRECTION) == DMAX_PER_TO_MEM_PERFC )  || \
                                      ((DIRECTION) == DMAX_PER_TO_PER_SPERFC)  || \
                                      ((DIRECTION) == DMAX_MEM_TO_PER_PERFC )  || \
                                      ((DIRECTION) == DMAX_PER_TO_PER_DPERFC))

#define IS_DMAX_SRC_WIDTH(WIDTH)      (((WIDTH) == DMAX_SRC_WIDTH_8BITS) || \
                                       ((WIDTH) == DMAX_SRC_WIDTH_16BITS) || \
                                       ((WIDTH) == DMAX_SRC_WIDTH_32BITS) || \
                                       ((WIDTH) == DMAX_SRC_WIDTH_64BITS))
                                     
#define IS_DMAX_DST_WIDTH(WIDTH)      (((WIDTH) == DMAX_DST_WIDTH_8BITS) || \
                                       ((WIDTH) == DMAX_DST_WIDTH_16BITS) || \
                                       ((WIDTH) == DMAX_DST_WIDTH_32BITS) || \
                                       ((WIDTH) == DMAX_DST_WIDTH_64BITS))

#define IS_DMAX_SRC_BURST_LEN(LEN)    (((LEN) == DMAX_SRC_BURST_LEN_1) || \
                                      ((LEN) == DMAX_SRC_BURST_LEN_4) || \
                                      ((LEN) == DMAX_SRC_BURST_LEN_8) || \
                                      ((LEN) == DMAX_SRC_BURST_LEN_16) || \
                                      ((LEN) == DMAX_SRC_BURST_LEN_32) || \
                                      ((LEN) == DMAX_SRC_BURST_LEN_64) || \
                                      ((LEN) == DMAX_SRC_BURST_LEN_128) || \
                                      ((LEN) == DMAX_SRC_BURST_LEN_256) || \
                                      ((LEN) == DMAX_SRC_BURST_LEN_512) || \
                                      ((LEN) == DMAX_SRC_BURST_LEN_1024))
                                      
#define IS_DMAX_DST_BURST_LEN(LEN)    (((LEN) == DMAX_DST_BURST_LEN_1) || \
                                      ((LEN) == DMAX_DST_BURST_LEN_4) || \
                                      ((LEN) == DMAX_DST_BURST_LEN_8) || \
                                      ((LEN) == DMAX_DST_BURST_LEN_16) || \
                                      ((LEN) == DMAX_DST_BURST_LEN_32) || \
                                      ((LEN) == DMAX_DST_BURST_LEN_64) || \
                                      ((LEN) == DMAX_DST_BURST_LEN_128) || \
                                      ((LEN) == DMAX_DST_BURST_LEN_256) || \
                                      ((LEN) == DMAX_DST_BURST_LEN_512) || \
                                      ((LEN) == DMAX_DST_BURST_LEN_1024))

#define IS_DMAX_SRC_INC(INC)          (((INC) == DMAX_SRC_ADDR_INC) || \
                                      ((INC) == DMAX_SRC_ADDR_FIX))

#define IS_DMAX_DST_INC(INC)          (((INC) == DMAX_DST_ADDR_INC) || \
                                      ((INC) == DMAX_DST_ADDR_FIX))

#define IS_DMAX_MODE(MODE)            (((MODE) == DMAX_DMAFC_NORMAL ) || \
                                      ((MODE) == DMAX_DMAFC_CIRCULAR) || \
                                      ((MODE) == DMAX_DMAFC_LLI) || \
                                      ((MODE) == DMAX_PERFC))

#define IS_DMAX_SRC_BLK_TYPE(VALUE)   (((VALUE) == DMAX_SRC_CONTINUE) || \
                                       ((VALUE) == DMAX_SRC_RELOAD) || \
                                       ((VALUE) == DMAX_SRC_LL))

#define IS_DMAX_DST_BLK_TYPE(VALUE)   (((VALUE) == DMAX_DST_CONTINUE) || \
                                       ((VALUE) == DMAX_DST_RELOAD) || \
                                       ((VALUE) == DMAX_DST_LL))

#define IS_DMAX_SRC_HS(TYPE)          (((TYPE) == DMAX_SRC_HS_TYPE_HARD) || \
                                      ((TYPE) == DMAX_SRC_HS_TYPE_SOFT))

#define IS_DMAX_DST_HS(TYPE)          (((TYPE) == DMAX_DST_HS_TYPE_HARD) || \
                                      ((TYPE) == DMAX_DST_HS_TYPE_SOFT))

#define IS_DMAX_PRIORITY(PRIORITY)      (((PRIORITY) == DMAX_PRIORITY_0 ) || \
                                        ((PRIORITY) == DMAX_PRIORITY_1)  || \
                                        ((PRIORITY) == DMAX_PRIORITY_2)  || \
                                        ((PRIORITY) == DMAX_PRIORITY_3)  || \
                                        ((PRIORITY) == DMAX_PRIORITY_4)  || \
                                        ((PRIORITY) == DMAX_PRIORITY_5)  || \
                                        ((PRIORITY) == DMAX_PRIORITY_6)  || \
                                        ((PRIORITY) == DMAX_PRIORITY_7))

#define IS_DMAX_REQ_TYPE(VALUE)        (((VALUE) == DMAX_REQ_TYPE_SRC ) || \
                                        ((VALUE) == DMAX_REQ_TYPE_DST))

#define IS_DMAX_REQ_NUM(VALUE)          (((VALUE) == DMAX_REQ_NUM_0 ) || \
                                         ((VALUE) == DMAX_REQ_NUM_1 )  || \
                                         ((VALUE) == DMAX_REQ_NUM_2 )  || \
                                         ((VALUE) == DMAX_REQ_NUM_3 )  || \
                                         ((VALUE) == DMAX_REQ_NUM_4 )  || \
                                         ((VALUE) == DMAX_REQ_NUM_5 )  || \
                                         ((VALUE) == DMAX_REQ_NUM_6 )  || \
                                         ((VALUE) == DMAX_REQ_NUM_7 )  || \
                                         ((VALUE) == DMAX_REQ_NUM_8 )  || \
                                         ((VALUE) == DMAX_REQ_NUM_9 )  || \
                                         ((VALUE) == DMAX_REQ_NUM_10)  || \
                                         ((VALUE) == DMAX_REQ_NUM_11)  || \
                                         ((VALUE) == DMAX_REQ_NUM_12)  || \
                                         ((VALUE) == DMAX_REQ_NUM_13)  || \
                                         ((VALUE) == DMAX_REQ_NUM_14)  || \
                                         ((VALUE) == DMAX_REQ_NUM_15))

#define IS_DMAX_REQ_FUNC(VALUE)         ((VALUE) <  DMAX_REQ_FUNC_END)

#define IS_DMAX_BLOCK_MAX_LEN(VALUE)    (((VALUE) >=  1U) && ((VALUE) <= 65536U))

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

#endif /* __PY32H859_HAL_DMAX_H */

/************************ (C) COPYRIGHT Puya *****END OF FILE******************/
