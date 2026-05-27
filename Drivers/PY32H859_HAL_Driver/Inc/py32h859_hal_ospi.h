/**
  ******************************************************************************
  * @file    py32h859_hal_ospi.h
  * @author  MCU Application Team
  * @brief   Header file of OSPI HAL module.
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
#ifndef __PY32H859_HAL_OSPI_H
#define __PY32H859_HAL_OSPI_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "py32h859_hal_def.h"

/** @addtogroup PY32H859_HAL_Driver
  * @{
  */

/** @addtogroup OSPI
  * @{
  */

/* Exported types ------------------------------------------------------------*/
/** @defgroup OSPI_Exported_Types OSPI Exported Types
  * @{
  */

/**
  * @brief  OSPI Init structure definition
  */

typedef struct
{
  uint32_t ClockPrescaler;                 /* Specifies the prescaler factor for generating clock based on the AHB clock.
                                              This parameter can be a vakue of @ref OSPI_BaudratePrescaler*/

  uint32_t ClockMode;                      /* Specifies the Clock Mode. It indicates the level that clock takes between commands.
                                              This parameter can be a value of @ref OSPI_ClockMode */

  uint32_t DualFlash;                      /* Specifies the Dual Flash Mode State
                                              This parameter can be a value of @ref OSPI_DualFlash_Mode */

  uint32_t ReadDelayClocks;                /* Specifies the Delay Clocks  
                                              This parameter can be a number between 0 and 15 */  
  
  uint32_t WELEnable;                      /* Specifies the WEL Enable */

  uint32_t WELCommand;                     /* Specifies the WEL Command */

  uint32_t PollEnable;                     /* Specifies the Poll Enable */

  uint32_t PageSize;                       /*!< Specifies the memory page size. */  

  uint32_t ChipSelectInitTime;             /*!< Specifies Chip Select Init Time */  

  uint32_t ChipSelectDeAssertTime;         /*!< Specifies Chip Select Deasset time   */

  uint32_t ChipSelectAfterTime;            /*!< Specifies Chip Select After Time  */  

} OSPI_InitTypeDef;

/**
  * @brief HAL OSPI State structures definition
  */
typedef enum
{
  HAL_OSPI_STATE_RESET             = 0x00000000U,    /*!< Peripheral not initialized                            */
  HAL_OSPI_STATE_READY             = 0x00000001U,    /*!< Peripheral initialized and ready for use              */
  HAL_OSPI_STATE_BUSY              = 0x00000002U,    /*!< Peripheral in indirect mode and busy                  */
  HAL_OSPI_STATE_BUSY_COMMAND      = 0x00000012U,    /*!< Peripheral in Command ongoing */
  HAL_OSPI_STATE_BUSY_INDIRECT_TX  = 0x00000022U,    /*!< Peripheral in indirect mode with transmission ongoing */
  HAL_OSPI_STATE_BUSY_INDIRECT_RX  = 0x00000042U,    /*!< Peripheral in indirect mode with reception ongoing    */
  HAL_OSPI_STATE_BUSY_STIG_TX      = 0x00000082U,    /*!< Peripheral in stig mode with transmission ongoing     */
  HAL_OSPI_STATE_BUSY_STIG_RX      = 0x00000102U,    /*!< Peripheral in stigh mode with reception ongoing       */
  HAL_OSPI_STATE_BUSY_MEM_MAPPED   = 0x00000202U,    /*!< Peripheral in memory mapped mode ongoing              */
  HAL_OSPI_STATE_BUSY_LEGACY       = 0x00000402U,    /*!< Peripheral in leagay mode ongoing                     */
  HAL_OSPI_STATE_ABORT             = 0x00000004U,    /*!< Peripheral with abort request ongoing                 */
  HAL_OSPI_STATE_ERROR             = 0x00000008U     /*!< Peripheral in error                                   */
} HAL_OSPI_StateTypeDef;

/**
  * @brief  OSPI Handle Structure definition
  */
#if (USE_HAL_OSPI_REGISTER_CALLBACKS == 1)
typedef struct __OSPI_HandleTypeDef
#else
typedef struct
#endif
{
  OSPI_TypeDef               *Instance;        /* OSPI registers base address        */
  OSPI_InitTypeDef           Init;             /* OSPI communication parameters      */
  uint8_t                    *pTxBuffPtr;      /* Pointer to OSPI Tx transfer Buffer */
  __IO uint32_t              TxXferSize;       /* OSPI Tx Transfer size              */
  __IO uint32_t              TxXferCount;      /* OSPI Tx Transfer Counter           */
  uint8_t                    *pRxBuffPtr;      /* Pointer to OSPI Rx transfer Buffer */
  __IO uint32_t              RxXferSize;       /* OSPI Rx Transfer size              */
  __IO uint32_t              RxXferCount;      /* OSPI Rx Transfer Counter           */
  DMA_HandleTypeDef          *hdmarx;          /* OSPI Rx DMA Handle parameters      */
  DMA_HandleTypeDef          *hdmatx;          /* OSPI Tx DMA Handle parameters      */
  __IO HAL_LockTypeDef       Lock;             /* Locking object                     */
  __IO HAL_OSPI_StateTypeDef State;            /* OSPI communication state           */
  __IO uint32_t              ErrorCode;        /* OSPI Error code                    */
  uint32_t                   Timeout;          /* Timeout for the OSPI memory access */
  uint32_t                   Contex;           /* OSPI transfer context */
  uint32_t                   ContexAddr24;     /* Temporarily store the value of register ADDR24 */
#if (USE_HAL_OSPI_REGISTER_CALLBACKS == 1)
  void (* ErrorCallback)        (struct __OSPI_HandleTypeDef *hOSPI);
  void (* AbortCpltCallback)    (struct __OSPI_HandleTypeDef *hOSPI);
  void (* MMFCallback)          (struct __OSPI_HandleTypeDef *hOSPI);
  void (* UDRCallback)          (struct __OSPI_HandleTypeDef *hOSPI);
  void (* IODCallback)          (struct __OSPI_HandleTypeDef *hOSPI);
  void (* IRRCallback)          (struct __OSPI_HandleTypeDef *hOSPI);
  void (* PWRCallback)          (struct __OSPI_HandleTypeDef *hOSPI);
  void (* IADCallback)          (struct __OSPI_HandleTypeDef *hOSPI);
  void (* IXLBCallback)         (struct __OSPI_HandleTypeDef *hOSPI);
  void (* OVRCallback)          (struct __OSPI_HandleTypeDef *hOSPI);
  void (* TXNFCallback)         (struct __OSPI_HandleTypeDef *hOSPI);
  void (* TXFFCallback)         (struct __OSPI_HandleTypeDef *hOSPI);
  void (* RXNECallback)         (struct __OSPI_HandleTypeDef *hOSPI);
  void (* RXFFCallback)         (struct __OSPI_HandleTypeDef *hOSPI);
  void (* ISFCallback)          (struct __OSPI_HandleTypeDef *hOSPI);
  void (* POLLEXPCallback)      (struct __OSPI_HandleTypeDef *hOSPI);
  void (* SREQCallback)         (struct __OSPI_HandleTypeDef *hOSPI);
  void (* RXCRCERRCallback)     (struct __OSPI_HandleTypeDef *hOSPI);
  void (* RXCRCVCallback)       (struct __OSPI_HandleTypeDef *hOSPI);
  void (* TXCRCBCallback)       (struct __OSPI_HandleTypeDef *hOSPI);
  void (* ECCFCallback)         (struct __OSPI_HandleTypeDef *hOSPI);
  void (* MspInitCallback)      (struct __OSPI_HandleTypeDef *hOSPI);
  void (* MspDeInitCallback)    (struct __OSPI_HandleTypeDef *hOSPI);
#endif
} OSPI_HandleTypeDef;

/**
  * @brief  OSPI Command structure definition
  */
typedef struct
{
  uint32_t AccessMode;                /* Specifies the Access Mode
                                         This parameter can be a value of @ref OSPI_ACCESSMODE */
  uint32_t TransferFormat;            /* Specifies the Transfer Format
                                         This parameter can be a value of @ref OSPI_TransferFormat */
  uint32_t InstructionMode;           /* Specifies the Instruction Mode
                                         This parameter can be a value of @ref OSPI_InstructionMode */
  uint32_t InstructionSize;           /* Specifies the Instruction Size
                                         This parameter can be a value of @ref OSPI_InstructionSize */ 
  uint32_t Instruction;               /* Specifies the Instruction to be sent
                                         This parameter can be a value between 0x00 and 0xFF */  
  uint32_t AddressMode;               /* Specifies the Address Mode
                                         This parameter can be a value of @ref OSPI_AddressMode */
  uint32_t AddressSize;               /* Specifies the Address Size
                                         This parameter can be a value of @ref OSPI_AddressSize */
  uint32_t Address;                   /* Specifies the Address to be sent (Size from 1 to 4 bytes according AddressSize)
                                         This parameter can be a value (32-bits) between 0x0 and 0xFFFFFFFF */
  uint32_t AlternateByteMode;         /* Specifies the Alternate Bytes Mode
                                         This parameter can be a value of @ref OSPI_AlternateBytesMode */
  uint32_t AlternateByte;             /* Specifies the Alternate Byte to be sent
                                         This parameter can be a value (8-bits) between 0x0 and 0xFF */
  uint32_t DataMode;                  /* Specifies the Data Mode
                                         This parameter can be a value of @ref OSPI_DataMode */
  uint32_t NbData;                    /* Specifies the number of data to transfer.
                                         This parameter can be any value between 1 and 0xFFFFFFFF */
  uint32_t DdrMode;                   /* Specifies the double data rate mode for address, and data phase
                                         This parameter can be a value of @ref OSPI_DdrMode */
  uint32_t DummyCycles;               /* Specifies the Number of Dummy Cycles.
                                         This parameter can be a number between 0 and 31 */                              
  uint32_t DQSMode;                   /* Specifies the activated DQSMode
                                         This parameter can be a value of @ref OSPI_DQSMode */    
  uint32_t SampleEdge;                /* Specifies the activated DQSMode
                                         This parameter can be a value of @ref OSPI_SAMPLEEDGE */  
  uint32_t AdaptedLoopBackBypass;     /* Specifies the Adapt Loop Back Bypass */ 

  uint32_t DDRTransmitDelay;          /* Specifies the DDR Transmit Delay                                        
                                         This parameter can be a number between 0 and 15 */  
  uint32_t CRCCalculation;            /* Specifies the activated CRC Calculation
                                         This parameter can be a value of @ref OSPI_CRC_CALCULATION */    

  uint32_t CRCCalculationSize;        /* Specifies the activated CRC Calculation Size
                                         This parameter can be a value of @ref OSPI_CRC_CALCULATION_SIZE */  

} OSPI_CommandTypeDef;


/**
  * @brief  OSPI Stig Command structure definition
  */
typedef struct
{
  uint32_t TransferFormat;          /* Specifies the Transfer Format
                                      This parameter can be a value of @ref OSPI_TransferFormat */

  uint32_t InstructionSize;         /* Specifies the Instruction Size
                                       This parameter can be a value of @ref OSPI_InstructionSize */ 

  uint32_t Instruction;             /* Specifies the Instruction to be sent
                                       This parameter can be a value (8-bit) between 0x00 and 0xFF */  

  uint32_t AddressEnable;           /* Specifies the Address Enable or Disable */

  uint32_t AddressSize;             /* Specifies the Address Size
                                       This parameter can be a value of @ref OSPI_AddressSize */

  uint32_t Address;                 /* Specifies the Address to be sent (Size from 1 to 4 bytes according AddressSize)
                                       This parameter can be a value (32-bits) between 0x0 and 0xFFFFFFFF */

  uint32_t AlternateByteMode;       /* Specifies the Alternate Bytes Mode
                                       This parameter can be a value of @ref OSPI_AlternateBytesMode */
  uint32_t AlternateByte;           /* Specifies the Alternate Byte to be sent
                                       This parameter can be a value (8-bits) between 0x0 and 0xFF */
  uint32_t DataMode;                /* Specifies the Data Mode
                                       This parameter can be a value of @ref OSPI_DataMode */
  uint32_t NbData;                  /* Specifies the number of data to transfer.
                                       This parameter can be any value between 1 and 0xFFFFFFFF */
  uint32_t DdrMode;                 /* Specifies the double data rate mode for address, and data phase
                                       This parameter can be a value of @ref OSPI_DdrMode */
  uint32_t DummyCycles;             /* Specifies the Number of Dummy Cycles.
                                       This parameter can be a number between 0 and 31 */                               
  uint32_t DQSMode;                 /* Specifies the activated DQSMode
                                       This parameter can be a value of @ref OSPI_DQSMode */  

  uint32_t SampleEdge;              /* Specifies the activated Sample Eage
                                       This parameter can be a value of @ref OSPI_SAMPLEEDGE */  

  uint32_t AdaptedLoopBackBypass;   /* Specifies the Adapt Loop Back Bypass */ 

  uint32_t DDRTransmitDelay;        /* Specifies the DDR Transmit Delay */ 

} OSPI_StigCommandTypeDef;


/**
  * @brief  OSPI Poll structure definition
  */
typedef struct
{
  uint32_t OpCode;           /* Specifies the Poll OPCODE */

  uint32_t Index;            /* Specifies the Poll Index */

  uint32_t Polarity;         /* Specifies the Poll Polarity 
                                This parameter can be a value of @ref OSPI_POLL_POLARITY */ 

  uint32_t ExpEn;            /* Specifies the Poll Exp Enable 
                                This parameter can be a value of @ref OSPI_POLL_EXP_ENABLE */ 

  uint32_t PollDis;          /* Specifies the Poll Disable 
                                This parameter can be a value of @ref OSPI_POLL_ENABLE */ 

  uint32_t MatchCount;       /* Specifies the Poll Mathch Count */

  uint32_t MaxCount;         /* Specifies the Poll Max Count */

  uint32_t Delay;            /* Specifies the Poll Delay */

  uint32_t AddressEnable;    /* Specifies the Poll Address Enable 
                                This parameter can be a value of @ref OSPI_POLL_ADDRESS_ENABLE */ 

  uint32_t Dummy;            /* Specifies the Poll Dummy */ 
     
} OSPI_PollTypeDef;


/**
  * @brief  OSPI PHY structure definition
  */
typedef struct
{
  uint32_t InitialDelay;          /* Specifies the PHY Inital Delay */

  uint32_t TxDelay;               /* Specifies the PHY TX Delay */

  uint32_t LockMode;              /* Specifies the PHY Lock Mode 
                                     This parameter can be a value of @ref OSPI_DLL_LOCK_MODE */ 

  uint32_t ByPassMode;            /* Specifies the PHY Bypass Mode Enable or Disable */

  uint32_t CalAddress;            /* Specifies the PHY Cal Address */
   
} OSPI_PhyTypeDef;

/**
  * @brief  OSPI Write Protect structure definition
  */
typedef struct
{
  uint32_t BlockSize;           /* Specifies the Block Size @ref OSPI_BYTES_PER_BLOCK */

  uint32_t StartAddress;        /* Specifies the Start Address */

  uint32_t EndAddress;          /* Specifies the End Address */

  uint32_t Inv;                 /* Specifies the Inv 
                                   This parameter can be a value of @ref OSPI_WRITEPROTECT_INV_ */ 
  uint32_t Enable;              /* Specifies the Enable 
                                   This parameter can be a value of @ref OSPI_WRITEPROTECT_ENABLE */ 
     
} OSPI_WriteProtectTypeDef;


#if (USE_HAL_OSPI_REGISTER_CALLBACKS == 1)
/**
  * @brief  HAL OSPI Callback ID enumeration definition
  */
typedef enum
{
  HAL_OSPI_ERROR_CB_ID          = 0x00U,  /*!< OSPI Error Callback ID            */
  HAL_OSPI_ABORT_CB_ID          = 0x01U,  /*!< OSPI Abort Callback ID            */
  HAL_OSPI_MMF_CB_ID            = 0x02U,  /*!< OSPI MMF Callback ID */
  HAL_OSPI_UDR_CB_ID            = 0x03U,  /*!< OSPI UDR Callback ID      */
  HAL_OSPI_IOD_CB_ID            = 0x04U,  /*!< OSPI IOB Callback ID      */
  HAL_OSPI_IRR_CB_ID            = 0x05U,  /*!< OSPI IRR Callback ID */
  HAL_OSPI_PWR_CB_ID            = 0x06U,  /*!< OSPI PWR Callback ID */
  HAL_OSPI_IAD_CB_ID            = 0x07U,  /*!< OSPI IAD Callback ID      */
  HAL_OSPI_IXLB_CB_ID           = 0x08U,  /*!< OSPI IXLB Callback ID      */
  HAL_OSPI_OVR_CB_ID            = 0x09U,  /*!< OSPI OVR Callback ID */
  HAL_OSPI_TXNF_CB_ID           = 0x0AU,  /*!< OSPI TXNF Callback ID */
  HAL_OSPI_TXFF_CB_ID           = 0x0BU,  /*!< OSPI TXFF Callback ID      */
  HAL_OSPI_RXNE_CB_ID           = 0x0CU,  /*!< OSPI RXNE Callback ID      */
  HAL_OSPI_RXFF_CB_ID           = 0x0DU,  /*!< OSPI RXFF Callback ID */
  HAL_OSPI_ISF_CB_ID            = 0x0EU,  /*!< OSPI TISF Callback ID */
  HAL_OSPI_POLLEXP_CB_ID        = 0x0FU,  /*!< OSPI POLLEXP Callback ID      */
  HAL_OSPI_SREQ_CB_ID           = 0x10U,  /*!< OSPI SREQ Callback ID      */
  HAL_OSPI_RXCRCERR_CB_ID       = 0x11U,  /*!< OSPI RXCRCERR Callback ID */
  HAL_OSPI_RXCRCV_CB_ID         = 0x12U,  /*!< OSPI RXCRCV Callback ID */
  HAL_OSPI_TXCRCB_CB_ID         = 0x13U,  /*!< OSPI RXCRCB Callback ID */
  HAL_OSPI_ECCF_CB_ID           = 0x14U,  /*!< OSPI ECCF Callback ID */
  HAL_OSPI_MSP_INIT_CB_ID       = 0x15U,  /*!< OSPI MspInit Callback ID          */
  HAL_OSPI_MSP_DEINIT_CB_ID     = 0x16U   /*!< OSPI MspDeInit Callback ID        */
} HAL_OSPI_CallbackIDTypeDef;

/**
  * @brief  HAL OSPI Callback pointer definition
  */
typedef void (*pOSPI_CallbackTypeDef)(OSPI_HandleTypeDef *hOSPI);
#endif
/**
  * @}
  */

/* Exported constants --------------------------------------------------------*/
/** @defgroup OSPI_Exported_Constants OSPI Exported Constants
  * @{
  */


/** @defgroup OSPI_FIFO_SIZE OSPI FIFO SIZE
  * @{
  */
#define OSPI_RECEIVE_SRAM_SIZE    0x80   
/**
  * @}
  */
  
/** @defgroup OSPI_ErrorCode OSPI Error Code
  * @{
  */
#define HAL_OSPI_ERROR_NONE            ((uint32_t)0x00000000U) /*!< No error           */
#define HAL_OSPI_ERROR_TIMEOUT         ((uint32_t)0x00000001U) /*!< Timeout error      */
#define HAL_OSPI_ERROR_TRANSFER        ((uint32_t)0x00000002U) /*!< Transfer error     */
#define HAL_OSPI_ERROR_DMA             ((uint32_t)0x00000004U) /*!< DMA transfer error */
#define HAL_OSPI_ERROR_INVALID_PARAM   ((uint32_t)0x00000008U) /*!< Invalid parameters error */
#if (USE_HAL_OSPI_REGISTER_CALLBACKS == 1)
#define HAL_OSPI_ERROR_INVALID_CALLBACK 0x00000010U /*!< Invalid callback error   */
#endif
/**
  * @}
  */

/** @defgroup OSPI_BaudratePrescaler OSPI Baudrate Prescaler
* @{
*/
#define OSPI_BAUDRATEPRESCALER_2          (0x00000000U)
#define OSPI_BAUDRATEPRESCALER_4          (                                                   OSPI_CFGR_BR_0)
#define OSPI_BAUDRATEPRESCALER_6          (                                  OSPI_CFGR_BR_1                 )
#define OSPI_BAUDRATEPRESCALER_8          (                                  OSPI_CFGR_BR_1 | OSPI_CFGR_BR_0)
#define OSPI_BAUDRATEPRESCALER_10         (                 OSPI_CFGR_BR_2                                  )
#define OSPI_BAUDRATEPRESCALER_12         (                 OSPI_CFGR_BR_2                  | OSPI_CFGR_BR_0)
#define OSPI_BAUDRATEPRESCALER_14         (                 OSPI_CFGR_BR_2 | OSPI_CFGR_BR_1)
#define OSPI_BAUDRATEPRESCALER_16         (                 OSPI_CFGR_BR_2 | OSPI_CFGR_BR_1 | OSPI_CFGR_BR_0)
#define OSPI_BAUDRATEPRESCALER_18         (OSPI_CFGR_BR_3                                                   )
#define OSPI_BAUDRATEPRESCALER_20         (OSPI_CFGR_BR_3                                   | OSPI_CFGR_BR_0)
#define OSPI_BAUDRATEPRESCALER_22         (OSPI_CFGR_BR_3                  | OSPI_CFGR_BR_1                 )
#define OSPI_BAUDRATEPRESCALER_24         (OSPI_CFGR_BR_3                  | OSPI_CFGR_BR_1 | OSPI_CFGR_BR_0)
#define OSPI_BAUDRATEPRESCALER_26         (OSPI_CFGR_BR_3 | OSPI_CFGR_BR_2                                  )
#define OSPI_BAUDRATEPRESCALER_28         (OSPI_CFGR_BR_3 | OSPI_CFGR_BR_2                  | OSPI_CFGR_BR_0)
#define OSPI_BAUDRATEPRESCALER_30         (OSPI_CFGR_BR_3 | OSPI_CFGR_BR_2 | OSPI_CFGR_BR_1                 )
#define OSPI_BAUDRATEPRESCALER_32         (OSPI_CFGR_BR_3 | OSPI_CFGR_BR_2 | OSPI_CFGR_BR_1 | OSPI_CFGR_BR_0)
/**
  * @}
  */

/** @defgroup OSPI_ACCESSMODE OSPI Accessmode
  * @{
  */
#define OSPI_ACCESSMODE_INDIRECT            ((uint32_t)0x00000000U)                         /*!< Access Mode Indirect  */
#define OSPI_ACCESSMODE_DIRECT              ((uint32_t)OSPI_CFGR_DACEN)                     /*!< Access Mode Direct    */
#define OSPI_ACCESSMODE_XIP_NEXTREAD        ((uint32_t)OSPI_CFGR_DACEN | OSPI_CFGR_XIP)     /*!< Access Mode Xip Next Read */
#define OSPI_ACCESSMODE_XIP_IMM             ((uint32_t)OSPI_CFGR_DACEN | OSPI_CFGR_XIPIMM)  /*!< Access Mode Xip Imm      */
/**
  * @}
  */
  
/** @defgroup OSPI_DQSMode  OSPI DQS Mode
  * @{
  */
#define OSPI_DQS_DISABLE                    ((uint32_t)0x00000000U)         /*!< Disable DQS */
#define OSPI_DQS_ENABLE                     ((uint32_t)OSPI_RDCCFGR_DQSEN)  /*!< Enable DQS */
/**
  * @}
  */

/** @defgroup OSPI_ClockMode OSPI Clock Mode
  * @{
  */
#define OSPI_CLOCK_MODE_0         ((uint32_t)0x00000000U)                             /*!<Clk stays low while nCS is released, the first data sampling is the first clock edge*/
#define OSPI_CLOCK_MODE_3         ((uint32_t)(OSPI_CFGR_CKPOL | OSPI_CFGR_CKPHASE))   /*!<Clk goes high while nCS is released, the first data sampling is the second clock edge*/
/**
  * @}
  */
    
/** @defgroup OSPI_TransferFormat OSPI Transfer Format
  * @{
  */
#define OSPI_TRANSFER_FORMAT_SINGLE         ((uint32_t)0x00000000U)                                      /*!<Transfer on single line*/
#define OSPI_TRANSFER_FORMAT_DUAL           ((uint32_t)(OSPI_DIRCFGR_DTYPE_0))                           /*!<Transfer on two lines*/
#define OSPI_TRANSFER_FORMAT_QUAD           ((uint32_t)(OSPI_DIRCFGR_DTYPE_1))                           /*!<Transfer on four lines*/
#define OSPI_TRANSFER_FORMAT_OCTAL          ((uint32_t)(OSPI_DIRCFGR_DTYPE_0 | OSPI_DIRCFGR_DTYPE_1))    /*!<Transfer on eight lines*/
/**
  * @}
  */

/** @defgroup OSPI_InstructionMode OSPI Instruction Mode
* @{
*/
#define OSPI_INSTRUCTION_1_LINE    ((uint32_t)0x00000000)                                       /*!<Instruction on 1 line*/
#define OSPI_INSTRUCTION_2_LINES   ((uint32_t)OSPI_DIRCFGR_ITYPE_0)                             /*!<Instruction on 2 lines*/
#define OSPI_INSTRUCTION_4_LINES   ((uint32_t)OSPI_DIRCFGR_ITYPE_1)                             /*!<Instruction on 4 lines*/
#define OSPI_INSTRUCTION_8_LINES   ((uint32_t)(OSPI_DIRCFGR_ITYPE_0 | OSPI_DIRCFGR_ITYPE_1))    /*!<Instruction on 8 lines*/
/**
  * @}
  */

/** @defgroup OSPI_InstructionSize OSPI Instruction Size
* @{
*/
#define OSPI_INSTRUCTION_8_BITS     ((uint32_t)0x00U)    /*!<Instruction 1 byte*/
#define OSPI_INSTRUCTION_16_BITS    ((uint32_t)0x01U)    /*!<Instruction 2 bytes*/
/**
  * @}
  */

/** @defgroup OSPI_AddressMode OSPI Address Mode
* @{
*/
#define OSPI_ADDRESS_1_LINE        ((uint32_t)0x00000000)                                         /*!<Address on 1 line*/
#define OSPI_ADDRESS_2_LINES       ((uint32_t)OSPI_DIRCFGR_ADTYPE_0)                              /*!<Address on 2 lines*/
#define OSPI_ADDRESS_4_LINES       ((uint32_t)OSPI_DIRCFGR_ADTYPE_1)                              /*!<Address on 4 line*/
#define OSPI_ADDRESS_8_LINES       ((uint32_t)(OSPI_DIRCFGR_ADTYPE_0 | OSPI_DIRCFGR_ADTYPE_1))    /*!<Address on 8 lines*/
/**
  * @}
  */

/** @defgroup OSPI_AddressSize OSPI Address Size
  * @{
  */
#define OSPI_ADDRESS_8_BITS            ((uint32_t)0x00000000)                /*!<8-bit address*/
#define OSPI_ADDRESS_16_BITS           ((uint32_t)OSPI_DSIZECFGR_ADSIZE_1)   /*!<16-bit address*/
#define OSPI_ADDRESS_24_BITS           ((uint32_t)OSPI_DSIZECFGR_ADSIZE_2)   /*!<24-bit address*/
#define OSPI_ADDRESS_32_BITS           ((uint32_t)OSPI_DSIZECFGR_ADSIZE_3)   /*!<32-bit address*/
/**
  * @}
  */

/** @defgroup OSPI_SampleEdge OSPI Sample Edge
  * @{
  */
#define OSPI_SAMPLE_EDGE_FALLING           ((uint32_t)0x00000000)                /*!< Sample on falling edge */
#define OSPI_SAMPLE_EDGE_RISING            ((uint32_t)OSPI_RDCCFGR_SESEL)        /*!< Sample on rising edge */
/**
  * @}
  */

/** @defgroup OSPI_DataMode OSPI data mode
  * @{
  */
#define OSPI_DATA_NONE                 ((uint32_t)0x00U)   /*!<No data*/
#define OSPI_DATA_WRITE                ((uint32_t)0x01U)   /*!<data write mode*/
#define OSPI_DATA_READ                 ((uint32_t)0x02U)   /*!<data read mode*/
/**
  * @}
  */

/** @defgroup OSPI_AlternateBytesMode OSPI Alternate Bytes Mode
* @{
*/
#define OSPI_ALTERNATE_BYTES_DISABLE   0x00000000U         /*!<No send alternate bytes */
#define OSPI_ALTERNATE_BYTES_ENABLE    (0x00000001U)       /*!<Send alternate bytes after ADDR */
/**
  * @}
  */

/** @defgroup OSPI_DualFlash_Mode  OSPI Dual Flash Mode
* @{
*/
#define OSPI_DUALFLASH_DISABLE        ((uint32_t)0x00000000U)   /*!<Single Flash */
#define OSPI_DUALFLASH_ENABLE         ((uint32_t)0x00000001U)   /*!<Dual Flash */
/**
  * @}
  */

/** @defgroup OSPI_DualByte_Mode  OSPI Dual Byte Mode
* @{
*/
#define OSPI_DUALBYTE_DISABLE        ((uint32_t)0x00000000U)          /*!<Dual Byte Disable */
#define OSPI_DUALBYTE_ENABLE         ((uint32_t)OSPI_CFGR_DBOEN)      /*!<Dual Byte Enable */
/**
  * @}
  */

/** @defgroup OSPI_DdrMode OSPI Ddr Mode
  * @{
  */
#define OSPI_DDR_DISABLE              (0x00000000U)          /*!<Double data rate mode disabled */
#define OSPI_DDR_ADDR_DATA            (0x00000001U)          /*!<Double data rate mode enabled on address and data */
#define OSPI_DDR_CMD_ADDR_DATA        (0x00000002U)          /*!<Double data rate mode enabled on command and address and data */
/**
  * @}
  */

/** @defgroup OSPI_CRC_Calculation OSPI CRC Calculation
  * @{
  */
#define OSPI_CRCCALCULATION_DISABLE      (0x00000000U)
#define OSPI_CRCCALCULATION_ENABLE       OSPI_CFGR_CRCEN
/**
  * @}
  */

/** @defgroup OSPI_CRC_CALCULATION_SIZE OSPI CRC Calculation Size
* @{
*/
#define OSPI_CRCCALCULATION_SIZE_4_BYTES          (0x00000000U)
#define OSPI_CRCCALCULATION_SIZE_8_BYTES          (                                            OSPI_MBCFGR_CSIZE_0)
#define OSPI_CRCCALCULATION_SIZE_16_BYTES         (                      OSPI_MBCFGR_CSIZE_1                      )
#define OSPI_CRCCALCULATION_SIZE_32_BYTES         (                      OSPI_MBCFGR_CSIZE_1 | OSPI_MBCFGR_CSIZE_0)
#define OSPI_CRCCALCULATION_SIZE_64_BYTES         (OSPI_MBCFGR_CSIZE_2                                            )
#define OSPI_CRCCALCULATION_SIZE_128_BYTES        (OSPI_MBCFGR_CSIZE_2                       | OSPI_MBCFGR_CSIZE_0)
#define OSPI_CRCCALCULATION_SIZE_256_BYTES        (OSPI_MBCFGR_CSIZE_2 | OSPI_MBCFGR_CSIZE_1                      )
#define OSPI_CRCCALCULATION_SIZE_512_BYTES        (OSPI_MBCFGR_CSIZE_2 | OSPI_MBCFGR_CSIZE_1 | OSPI_MBCFGR_CSIZE_0)
/**
  * @}
  */


/** @defgroup OSPI_POLL_EXP_ENABLE OSPI Poll Exp Enable
  * @{
  */
#define OSPI_POLL_EXP_DISABLE       (0x00000000U)
#define OSPI_POLL_EXP_ENABLE        OSPI_WCCR_POLLEXPEN
/**
  * @}
  */

/** @defgroup OSPI_POLL_POLARITY OSPI Poll Polarity
  * @{
  */
#define OSPI_POLL_POLARITY_DISABLE   (0x00000000U)
#define OSPI_POLL_POLARITY_ENABLE    OSPI_WCCR_POLLPOL
/**
  * @}
  */

/** @defgroup OSPI_POLL_ENABLE  OSPI Poll Enable
  * @{
  */
#define OSPI_POLL_DISABLE           OSPI_WCCR_POLLDIS
#define OSPI_POLL_ENABLE            (0x00000000U)
/**
  * @}
  */

/** @defgroup OSPI_POLL_ADDRESS_ENABLE OSPI Poll Address Enable
  * @{
  */
#define OSPI_POLL_ADDRESS_DISABLE      (0x00000000U)
#define OSPI_POLL_ADDRESS_ENABLE       OSPI_WCCR_POLLADDREN
/**
  * @}
  */



/** @defgroup OSPI_WRITEPROTECT_INV OSPI WriteProtect Inv
  * @{
  */
#define OSPI_WRITEPROTECT_INV_DISABLE      (0x00000000U)
#define OSPI_WRITEPROTECT_INV_ENABLE       OSPI_WPCR_INV
/**
  * @}
  */

/** @defgroup OSPI_WRITEPROTECT_ENABLE OSPI Write Enable
  * @{
  */
#define OSPI_WRITEPROTECT_DISABLE      (0x00000000U)
#define OSPI_WRITEPROTECT_ENABLE       OSPI_WPCR_ENB
/**
  * @}
  */


/** @defgroup OSPI_DLL_LOCK_MODE OSPI DLL Lock Mode
  * @{
  */
#define OSPI_DLL_LOCKMODE_FULLCYCLE_DELAY            (0x00000000U)          /*!<DLL Lock Mode Full Cycle Delay */
#define OSPI_DLL_LOCKMODE_HALFCYCLE_DELAY            (OSPI_PMCR_LOCKMODE)   /*!<DLL Lock Mode Half Cycle Delay */
/**
  * @}
  */

/** @defgroup OSPI_BYTES_PER_BLOCK OSPI Block Bytes
* @{
*/
#define OSPI_BYTES_PER_BLOCK_1B            (0x000000000)
#define OSPI_BYTES_PER_BLOCK_2B            (                                                                                                       OSPI_DSIZECFGR_SSSIZE_0)
#define OSPI_BYTES_PER_BLOCK_4B            (                                                                             OSPI_DSIZECFGR_SSSIZE_1                          )
#define OSPI_BYTES_PER_BLOCK_8B            (                                                                             OSPI_DSIZECFGR_SSSIZE_1 | OSPI_DSIZECFGR_SSSIZE_0)            
#define OSPI_BYTES_PER_BLOCK_16B           (                                                   OSPI_DSIZECFGR_SSSIZE_2                                                    )
#define OSPI_BYTES_PER_BLOCK_32B           (                                                   OSPI_DSIZECFGR_SSSIZE_2                           | OSPI_DSIZECFGR_SSSIZE_0)
#define OSPI_BYTES_PER_BLOCK_64B           (                                                   OSPI_DSIZECFGR_SSSIZE_2 | OSPI_DSIZECFGR_SSSIZE_1                          )
#define OSPI_BYTES_PER_BLOCK_128B          (                                                   OSPI_DSIZECFGR_SSSIZE_2 | OSPI_DSIZECFGR_SSSIZE_1 | OSPI_DSIZECFGR_SSSIZE_0)
#define OSPI_BYTES_PER_BLOCK_256B          (                         OSPI_DSIZECFGR_SSSIZE_3                                                                              )
#define OSPI_BYTES_PER_BLOCK_512B          (                         OSPI_DSIZECFGR_SSSIZE_3                                                     | OSPI_DSIZECFGR_SSSIZE_0)
#define OSPI_BYTES_PER_BLOCK_1KB           (                         OSPI_DSIZECFGR_SSSIZE_3                           | OSPI_DSIZECFGR_SSSIZE_1                          )
#define OSPI_BYTES_PER_BLOCK_2KB           (                         OSPI_DSIZECFGR_SSSIZE_3                           | OSPI_DSIZECFGR_SSSIZE_1 | OSPI_DSIZECFGR_SSSIZE_0)
#define OSPI_BYTES_PER_BLOCK_4KB           (                         OSPI_DSIZECFGR_SSSIZE_3 | OSPI_DSIZECFGR_SSSIZE_2                                                    )
#define OSPI_BYTES_PER_BLOCK_8KB           (                         OSPI_DSIZECFGR_SSSIZE_3 | OSPI_DSIZECFGR_SSSIZE_2                           | OSPI_DSIZECFGR_SSSIZE_0)
#define OSPI_BYTES_PER_BLOCK_16KB          (                         OSPI_DSIZECFGR_SSSIZE_3 | OSPI_DSIZECFGR_SSSIZE_2 | OSPI_DSIZECFGR_SSSIZE_1                          )
#define OSPI_BYTES_PER_BLOCK_32KB          (                         OSPI_DSIZECFGR_SSSIZE_3 | OSPI_DSIZECFGR_SSSIZE_2 | OSPI_DSIZECFGR_SSSIZE_1 | OSPI_DSIZECFGR_SSSIZE_0)
#define OSPI_BYTES_PER_BLOCK_64KB          (OSPI_DSIZECFGR_SSSIZE4                                                                                                        )
#define OSPI_BYTES_PER_BLOCK_128KB         (OSPI_DSIZECFGR_SSSIZE4                                                                               | OSPI_DSIZECFGR_SSSIZE_0)
#define OSPI_BYTES_PER_BLOCK_256KB         (OSPI_DSIZECFGR_SSSIZE4                                                     | OSPI_DSIZECFGR_SSSIZE_1                          )
#define OSPI_BYTES_PER_BLOCK_512KB         (OSPI_DSIZECFGR_SSSIZE4                                                     | OSPI_DSIZECFGR_SSSIZE_1 | OSPI_DSIZECFGR_SSSIZE_0) 
#define OSPI_BYTES_PER_BLOCK_1MB           (OSPI_DSIZECFGR_SSSIZE4                           | OSPI_DSIZECFGR_SSSIZE_2                                                    )
#define OSPI_BYTES_PER_BLOCK_2MB           (OSPI_DSIZECFGR_SSSIZE4                           | OSPI_DSIZECFGR_SSSIZE_2                           | OSPI_DSIZECFGR_SSSIZE_0)
#define OSPI_BYTES_PER_BLOCK_4MB           (OSPI_DSIZECFGR_SSSIZE4                           | OSPI_DSIZECFGR_SSSIZE_2 | OSPI_DSIZECFGR_SSSIZE_1                          )
#define OSPI_BYTES_PER_BLOCK_8MB           (OSPI_DSIZECFGR_SSSIZE4                           | OSPI_DSIZECFGR_SSSIZE_2 | OSPI_DSIZECFGR_SSSIZE_1 | OSPI_DSIZECFGR_SSSIZE_0)
#define OSPI_BYTES_PER_BLOCK_16MB          (OSPI_DSIZECFGR_SSSIZE4 | OSPI_DSIZECFGR_SSSIZE_3                                                                              )
#define OSPI_BYTES_PER_BLOCK_32MB          (OSPI_DSIZECFGR_SSSIZE4 | OSPI_DSIZECFGR_SSSIZE_3                                                     | OSPI_DSIZECFGR_SSSIZE_0)
#define OSPI_BYTES_PER_BLOCK_64MB          (OSPI_DSIZECFGR_SSSIZE4 | OSPI_DSIZECFGR_SSSIZE_3                           | OSPI_DSIZECFGR_SSSIZE_1                          )
#define OSPI_BYTES_PER_BLOCK_128MB         (OSPI_DSIZECFGR_SSSIZE4 | OSPI_DSIZECFGR_SSSIZE_3                           | OSPI_DSIZECFGR_SSSIZE_1 | OSPI_DSIZECFGR_SSSIZE_0)
#define OSPI_BYTES_PER_BLOCK_256MB         (OSPI_DSIZECFGR_SSSIZE4 | OSPI_DSIZECFGR_SSSIZE_3 | OSPI_DSIZECFGR_SSSIZE_2                                                    )
#define OSPI_BYTES_PER_BLOCK_512MB         (OSPI_DSIZECFGR_SSSIZE4 | OSPI_DSIZECFGR_SSSIZE_3 | OSPI_DSIZECFGR_SSSIZE_2 |                         | OSPI_DSIZECFGR_SSSIZE_0)
#define OSPI_BYTES_PER_BLOCK_1GB           (OSPI_DSIZECFGR_SSSIZE4 | OSPI_DSIZECFGR_SSSIZE_3 | OSPI_DSIZECFGR_SSSIZE_2 | OSPI_DSIZECFGR_SSSIZE_1                          )
#define OSPI_BYTES_PER_BLOCK_2GB           (OSPI_DSIZECFGR_SSSIZE4 | OSPI_DSIZECFGR_SSSIZE_3 | OSPI_DSIZECFGR_SSSIZE_2 | OSPI_DSIZECFGR_SSSIZE_1 | OSPI_DSIZECFGR_SSSIZE_0)
/**
  * @}
  */

/** @defgroup OSPI_Flags OSPI Flags
  * @{
  */
#define OSPI_FLAG_MMF                      (OSPI_ISR_MMF)          /*!<Mode M Failure */
#define OSPI_FLAG_UDR                      (OSPI_ISR_UDR)          /*!<Underflow Detected */
#define OSPI_FLAG_IOD                      (OSPI_ISR_IOD)          /*!<Indirect Operation Comlete */
#define OSPI_FLAG_IRR                      (OSPI_ISR_IRR)          /*!<Indirect Operation was requested but rejected*/
#define OSPI_FLAG_PWA                      (OSPI_ISR_PWA)          /*!<Write to protected area was attempted and rejected */
#define OSPI_FLAG_IAD                      (OSPI_ISR_IAD)          /*!<Illegal AHB access has been detected */
#define OSPI_FLAG_IXLB                     (OSPI_ISR_IXLB)         /*!<Indirected Transfer Watermark Level Breched */
#define OSPI_FLAG_OVR                      (OSPI_ISR_OVR)          /*!<Receive Overflow*/

#define OSPI_FLAG_TXNF                     (OSPI_ISR_TXNF)         /*!<TX FIFO not full*/
#define OSPI_FLAG_TXFF                     (OSPI_ISR_TXFF)         /*!<TX FIFO full */
#define OSPI_FLAG_RXNE                     (OSPI_ISR_RXNE)         /*!<RX FIFO not empty */
#define OSPI_FLAG_RXFF                     (OSPI_ISR_RXFF)         /*!<RX FIFO full*/
#define OSPI_FLAG_ISF                      (OSPI_ISR_ISF)          /*!<Indirect Read Partition overflow*/
#define OSPI_FLAG_POLLEXP                  (OSPI_ISR_POLLEXP)      /*!<Number of programeed polls cycles is experied*/
#define OSPI_FLAG_SREQ                     (OSPI_ISR_SREQ)         /*!<The controller is ready for getting another STIG request.*/
#define OSPI_FLAG_RXCRCERR                 (OSPI_ISR_RXCRCERR)      /*!<RX CRC data error */
#define OSPI_FLAG_RXCRCV                   (OSPI_ISR_RXCRCV)       /*!<RX CRC data valid*/
#define OSPI_FLAG_TXCRCB                   (OSPI_ISR_TXCRCB)       /*!<TX CRC chunk was broken*/
#define OSPI_FLAG_ECCF                     (OSPI_ISR_ECCF)         /*!<ECC failure*/
/**
  * @}
  */

/** @defgroup OSPI_Interrupts OSPI Interrupts
  * @{
  */
#define OSPI_IT_MMF                      (OSPI_IER_MMFIE)          /*!<Mode M Failure */
#define OSPI_IT_UDR                      (OSPI_IER_UDRIE)          /*!<Underflow Detected */
#define OSPI_IT_IOD                      (OSPI_IER_IODIE)          /*!<Indirect Operation Comlete */
#define OSPI_IT_IRR                      (OSPI_IER_IRRIE)          /*!<Indirect Operation was requested but rejected*/
#define OSPI_IT_PWA                      (OSPI_IER_PWAIE)          /*!<Write to protected area was attempted and rejected */
#define OSPI_IT_IAD                      (OSPI_IER_IADIE)          /*!<Illegal AHB access has been detected */
#define OSPI_IT_IXLB                     (OSPI_IER_IXLBIE)         /*!<Indirected Transfer Watermark Level Breched */
#define OSPI_IT_OVR                      (OSPI_IER_OVRIE)          /*!<Receive Overflow*/

#define OSPI_IT_TXNF                     (OSPI_IER_TXNFIE)         /*!<TX FIFO not full*/
#define OSPI_IT_TXFF                     (OSPI_IER_TXFFIE)         /*!<TX FIFO full */
#define OSPI_IT_RXNE                     (OSPI_IER_RXNEIE)         /*!<RX FIFO not empty */
#define OSPI_IT_RXFF                     (OSPI_IER_RXFFIE)         /*!<RX FIFO full*/
#define OSPI_IT_ISF                      (OSPI_IER_ISFIE)          /*!<Indirect Read Partition overflow*/
#define OSPI_IT_POLLEXP                  (OSPI_IER_POLLEXPIE)      /*!<Number of programeed polls cycles is experied*/
#define OSPI_IT_SREQ                     (OSPI_IER_SREQIE)         /*!<The controller is ready for getting another STIG request.*/
#define OSPI_IT_RXCRCERR                 (OSPI_IER_RXCRCERRIE)     /*!<RX CRC data error */
#define OSPI_IT_RXCRCV                   (OSPI_IER_RXCRCVIE)       /*!<RX CRC data valid*/
#define OSPI_IT_TXCRCB                   (OSPI_IER_TXCRCBIE)       /*!<TX CRC chunk was broken*/
#define OSPI_IT_ECCF                     (OSPI_IER_ECCFIE)         /*!<ECC failure*/

#define OSPI_IT_ALL                      (OSPI_IT_MMF | OSPI_IT_UDR | OSPI_IT_IOD | OSPI_IT_IRR | OSPI_IT_PWA \
                                        | OSPI_IT_IAD | OSPI_IT_IXLB | OSPI_IT_OVR | OSPI_IT_TXNF | OSPI_IT_TXFF \
                                        | OSPI_IT_TXFF | OSPI_IT_RXNE | OSPI_IT_RXFF | OSPI_IT_ISF | OSPI_IT_POLLEXP \
                                        | OSPI_IT_SREQ | OSPI_IT_RXCRCERR | OSPI_IT_RXCRCV | OSPI_IT_TXCRCB | OSPI_IT_ECCF)
/**
  * @}
  */

/** @defgroup OSPI_Timeout_definition OSPI Timeout definition
  * @{
  */
#define HAL_OSPI_TIMEOUT_DEFAULT_VALUE ((uint32_t)5000)/* 5 s */
/**
  * @}
  */

/**
  * @}
  */

/* Exported macros -----------------------------------------------------------*/
/** @defgroup OSPI_Exported_Macros OSPI Exported Macros
  * @{
  */

/** @brief Reset OSPI handle state
  * @param  __HANDLE__ OSPI handle.
  * @retval None
  */
#if (USE_HAL_OSPI_REGISTER_CALLBACKS == 1)
#define __HAL_OSPI_RESET_HANDLE_STATE(__HANDLE__)           do {                                              \
                                                                  (__HANDLE__)->State = HAL_OSPI_STATE_RESET; \
                                                                  (__HANDLE__)->MspInitCallback = NULL;       \
                                                                  (__HANDLE__)->MspDeInitCallback = NULL;     \
                                                               } while(0)
#else
#define __HAL_OSPI_RESET_HANDLE_STATE(__HANDLE__)           ((__HANDLE__)->State = HAL_OSPI_STATE_RESET)
#endif


/** @brief  Enable the OSPI peripheral.
  * @param  __HANDLE__ specifies the OSPI Handle.
  * @retval None
  */
#define __HAL_OSPI_ENABLE(__HANDLE__)                       SET_BIT((__HANDLE__)->Instance->CFGR, OSPI_CFGR_SPE)

/** @brief  Disable the OSPI peripheral.
  * @param  __HANDLE__ specifies the OSPI Handle.
  * @retval None
  */
#define __HAL_OSPI_DISABLE(__HANDLE__)                      CLEAR_BIT((__HANDLE__)->Instance->CFGR, OSPI_CFGR_SPE)


/** @brief  Enable the OSPI peripheral.
  * @param  __HANDLE__ specifies the OSPI Handle.
  * @retval None
  */
#define __HAL_OSPI_ENABLE_HOLDPIN(__HANDLE__)               SET_BIT((__HANDLE__)->Instance->CFGR, OSPI_CFGR_HLDPIN)

/** @brief  Disable the OSPI peripheral.
  * @param  __HANDLE__ specifies the OSPI Handle.
  * @retval None
  */
#define __HAL_OSPI_DISABLE_HOLDPIN(__HANDLE__)               CLEAR_BIT((__HANDLE__)->Instance->CFGR, OSPI_CFGR_HLDPIN)


/** @brief  Enable the OSPI peripheral.
  * @param  __HANDLE__ specifies the OSPI Handle.
  * @retval None
  */
#define __HAL_OSPI_ENABLE_RSTPIN(__HANDLE__)                SET_BIT((__HANDLE__)->Instance->CFGR, OSPI_CFGR_RSTPIN)

/** @brief  Disable the OSPI peripheral.
  * @param  __HANDLE__ specifies the OSPI Handle.
  * @retval None
  */
#define __HAL_OSPI_DISABLE_RSTPIN(__HANDLE__)               CLEAR_BIT((__HANDLE__)->Instance->CFGR, OSPI_CFGR_RSTPIN)

/** @brief  Enable the OSPI peripheral.
  * @param  __HANDLE__ specifies the OSPI Handle.
  * @retval None
  */
#define __HAL_OSPI_ENABLE_RSTCFG(__HANDLE__)                SET_BIT((__HANDLE__)->Instance->CFGR, OSPI_CFGR_RSTCFG)

/** @brief  Disable the OSPI peripheral.
  * @param  __HANDLE__ specifies the OSPI Handle.
  * @retval None
  */
#define __HAL_OSPI_DISABLE_RSTCFG(__HANDLE__)               CLEAR_BIT((__HANDLE__)->Instance->CFGR, OSPI_CFGR_RSTCFG)

/** @brief  Enable the OSPI peripheral.
  * @param  __HANDLE__ specifies the OSPI Handle.
  * @retval None
  */
#define __HAL_OSPI_ENABLE_WRPFLASH(__HANDLE__)                SET_BIT((__HANDLE__)->Instance->CFGR, OSPI_CFGR_WRPFLASH)

/** @brief  Disable the OSPI peripheral.
  * @param  __HANDLE__ specifies the OSPI Handle.
  * @retval None
  */
#define __HAL_OSPI_DISABLE_WRPFLASH(__HANDLE__)               CLEAR_BIT((__HANDLE__)->Instance->CFGR, OSPI_CFGR_WRPFLASH)



/** @brief  Enables the specified OSPI interrupt.
  * @param  __HANDLE__ specifies the OSPI Handle.
  * @param  __INTERRUPT__ specifies the OSPI interrupt source to enable.
  *          This parameter can be one of the following values:
  *            @arg OSPI_IT_MMF         : Model Fail
  *            @arg OSPI_IT_UDR         : Underflow Detected
  *            @arg OSPI_IT_IOD         : Indirect Operation Complete
  *            @arg OSPI_IT_IRR         : Indirect operation was requested but could not be accepted
  *            @arg OSPI_IT_PWA         : Write to protected area was attempted and rejected.
  *            @arg OSPI_IT_IAD         : Illegal AHB access has been detected
  *            @arg OSPI_IT_IXLB        : Indirect Transfer Watermark Level Breached
  *            @arg OSPI_IT_OVR         : Receive Overflow
  *            @arg OSPI_IT_TXNF        : TX FIFO not full
  *            @arg OSPI_IT_TXFF        : TX FIFO full
  *            @arg OSPI_IT_RXNE        : RX FIFO not empty
  *            @arg OSPI_IT_RXFF        : RX FIFO full
  *            @arg OSPI_IT_ISF         : Indirect Read Partition overflow
  *            @arg OSPI_IT_POLLEXP     : The maximum number of programmed polls cycles is expired
  *            @arg OSPI_IT_SREQ        : The controller is ready for getting another STIG request.
  *            @arg OSPI_IT_RXCRCERR    : RX CRC data error
  *            @arg OSPI_IT_RXCRCV      : RX CRC data valid
  *            @arg OSPI_IT_RXCRCB      : TX CRC chunk was broken
  *            @arg OSPI_IT_ECCF        : ECC failure
  * @retval None
  */
#define __HAL_OSPI_ENABLE_IT(__HANDLE__, __INTERRUPT__)    SET_BIT(((__HANDLE__)->Instance->IER), (__INTERRUPT__))

/** @brief  Disables the specified OSPI interrupt.
  * @param  __HANDLE__ specifies the OSPI Handle.
  * @param  __INTERRUPT__ specifies the OSPI interrupt source to disable.
  *          This parameter can be one of the following values:
  *            @arg OSPI_IT_MMF         : Model Fail
  *            @arg OSPI_IT_UDR         : Underflow Detected
  *            @arg OSPI_IT_IOD         : Indirect Operation Complete
  *            @arg OSPI_IT_IRR         : Indirect operation was requested but could not be accepted
  *            @arg OSPI_IT_PWA         : Write to protected area was attempted and rejected.
  *            @arg OSPI_IT_IAD         : Illegal AHB access has been detected
  *            @arg OSPI_IT_IXLB        : Indirect Transfer Watermark Level Breached
  *            @arg OSPI_IT_OVR         : Receive Overflow
  *            @arg OSPI_IT_TXNF        : TX FIFO not full
  *            @arg OSPI_IT_TXFF        : TX FIFO full
  *            @arg OSPI_IT_RXNE        : RX FIFO not empty
  *            @arg OSPI_IT_RXFF        : RX FIFO full
  *            @arg OSPI_IT_ISF         : Indirect Read Partition overflow
  *            @arg OSPI_IT_POLLEXP     : The maximum number of programmed polls cycles is expired
  *            @arg OSPI_IT_SREQ        : The controller is ready for getting another STIG request.
  *            @arg OSPI_IT_RXCRCERR    : RX CRC data error
  *            @arg OSPI_IT_RXCRCV      : RX CRC data valid
  *            @arg OSPI_IT_RXCRCB      : TX CRC chunk was broken
  *            @arg OSPI_IT_ECCF        : ECC failure
  * @retval None
  */
#define __HAL_OSPI_DISABLE_IT(__HANDLE__, __INTERRUPT__)     CLEAR_BIT(((__HANDLE__)->Instance->IER), (__INTERRUPT__))

/** @brief  Checks whether the specified OSPI interrupt source is enabled.
  * @param  __HANDLE__ specifies the OSPI Handle.
  * @param  __INTERRUPT__ specifies the OSPI interrupt source to check.
  *          This parameter can be one of the following values:
  *            @arg OSPI_IT_MMF         : Model Fail
  *            @arg OSPI_IT_UDR         : Underflow Detected
  *            @arg OSPI_IT_IOD         : Indirect Operation Complete
  *            @arg OSPI_IT_IRR         : Indirect operation was requested but could not be accepted
  *            @arg OSPI_IT_PWA         : Write to protected area was attempted and rejected.
  *            @arg OSPI_IT_IAD         : Illegal AHB access has been detected
  *            @arg OSPI_IT_IXLB        : Indirect Transfer Watermark Level Breached
  *            @arg OSPI_IT_OVR         : Receive Overflow
  *            @arg OSPI_IT_TXNF        : TX FIFO not full
  *            @arg OSPI_IT_TXFF        : TX FIFO full
  *            @arg OSPI_IT_RXNE        : RX FIFO not empty
  *            @arg OSPI_IT_RXFF        : RX FIFO full
  *            @arg OSPI_IT_ISF         : Indirect Read Partition overflow
  *            @arg OSPI_IT_POLLEXP     : The maximum number of programmed polls cycles is expired
  *            @arg OSPI_IT_SREQ        : The controller is ready for getting another STIG request.
  *            @arg OSPI_IT_RXCRCERR    : RX CRC data error
  *            @arg OSPI_IT_RXCRCV      : RX CRC data valid
  *            @arg OSPI_IT_RXCRCB      : TX CRC chunk was broken
  *            @arg OSPI_IT_ECCF        : ECC failure
  * @retval The new state of __INTERRUPT__ (TRUE or FALSE).
  */
#define __HAL_OSPI_GET_IT_SOURCE(__HANDLE__, __INTERRUPT__)  ((READ_BIT((__HANDLE__)->Instance->IER), (__INTERRUPT__)) == (__INTERRUPT__))

/**
  * @brief  Get the selected OSPI's flag status.
  * @param  __HANDLE__ specifies the OSPI Handle.
  * @param  __FLAG__ specifies the OSPI flag to check.
  *          This parameter can be one of the following values:
  *            @arg OSPI_FLAG_MMF         : Model Fail
  *            @arg OSPI_FLAG_UDR         : Underflow Detected
  *            @arg OSPI_FLAG_IOD         : Indirect Operation Complete
  *            @arg OSPI_FLAG_IRR         : Indirect operation was requested but could not be accepted
  *            @arg OSPI_FLAG_PWA         : Write to protected area was attempted and rejected.
  *            @arg OSPI_FLAG_IAD         : Illegal AHB access has been detected
  *            @arg OSPI_FLAG_IXLB        : Indirect Transfer Watermark Level Breached
  *            @arg OSPI_FLAG_OVR         : Receive Overflow
  *            @arg OSPI_FLAG_TXNF        : TX FIFO not full
  *            @arg OSPI_FLAG_TXFF        : TX FIFO full
  *            @arg OSPI_FLAG_RXNE        : RX FIFO not empty
  *            @arg OSPI_FLAG_RXFF        : RX FIFO full
  *            @arg OSPI_FLAG_ISF         : Indirect Read Partition overflow
  *            @arg OSPI_FLAG_POLLEXP     : The maximum number of programmed polls cycles is expired
  *            @arg OSPI_FLAG_SREQ        : The controller is ready for getting another STIG request.
  *            @arg OSPI_FLAG_RXCRCERR    : RX CRC data error
  *            @arg OSPI_FLAG_RXCRCV      : RX CRC data valid
  *            @arg OSPI_FLAG_RXCRCB      : TX CRC chunk was broken
  *            @arg OSPI_FLAG_ECCF        : ECC failure
  * @retval None
  */
#define __HAL_OSPI_GET_FLAG(__HANDLE__, __FLAG__) (((((__HANDLE__)->Instance->ISR) & (__FLAG__)) == (__FLAG__) ) ? SET : RESET)

/** @brief  Clears the specified OSPI's flag status.
  * @param  __HANDLE__ specifies the OSPI Handle.
  * @param  __FLAG__ specifies the OSPI clear register flag that needs to be set
  *          This parameter can be one of the following values:
  *            @arg OSPI_FLAG_MMF         : Model Fail
  *            @arg OSPI_FLAG_UDR         : Underflow Detected
  *            @arg OSPI_FLAG_IOD         : Indirect Operation Complete
  *            @arg OSPI_FLAG_IRR         : Indirect operation was requested but could not be accepted
  *            @arg OSPI_FLAG_PWA         : Write to protected area was attempted and rejected.
  *            @arg OSPI_FLAG_IAD         : Illegal AHB access has been detected
  *            @arg OSPI_FLAG_IXLB        : Indirect Transfer Watermark Level Breached
  *            @arg OSPI_FLAG_OVR         : Receive Overflow
  *            @arg OSPI_FLAG_TXNF        : TX FIFO not full
  *            @arg OSPI_FLAG_TXFF        : TX FIFO full
  *            @arg OSPI_FLAG_RXNE        : RX FIFO not empty
  *            @arg OSPI_FLAG_RXFF        : RX FIFO full
  *            @arg OSPI_FLAG_ISF         : Indirect Read Partition overflow
  *            @arg OSPI_FLAG_POLLEXP     : The maximum number of programmed polls cycles is expired
  *            @arg OSPI_FLAG_SREQ        : The controller is ready for getting another STIG request.
  *            @arg OSPI_FLAG_RXCRCERR    : RX CRC data error
  *            @arg OSPI_FLAG_RXCRCV      : RX CRC data valid
  *            @arg OSPI_FLAG_RXCRCB      : TX CRC chunk was broken
  *            @arg OSPI_FLAG_ECCF        : ECC failure
  * @retval None
  */
#define __HAL_OSPI_CLEAR_FLAG(__HANDLE__, __FLAG__)    (__HANDLE__)->Instance->ISR = (__FLAG__)

/**
  * @}
  */

/* Exported functions --------------------------------------------------------*/
/** @addtogroup OSPI_Exported_Functions
  * @{
  */

/** @addtogroup OSPI_Exported_Functions_Group1
  * @{
  */
/* Initialization/de-initialization functions  ********************************/
HAL_StatusTypeDef     HAL_OSPI_Init     (OSPI_HandleTypeDef *hOSPI);
HAL_StatusTypeDef     HAL_OSPI_DeInit   (OSPI_HandleTypeDef *hOSPI);
void                  HAL_OSPI_MspInit  (OSPI_HandleTypeDef *hOSPI);
void                  HAL_OSPI_MspDeInit(OSPI_HandleTypeDef *hOSPI);
/**
  * @}
  */

/** @addtogroup OSPI_Exported_Functions_Group2
  * @{
  */
/* IO operation functions *****************************************************/
/* OSPI IRQ handler method */
void                  HAL_OSPI_IRQHandler(OSPI_HandleTypeDef *hOSPI);


HAL_StatusTypeDef     HAL_OSPI_PHYConfig(OSPI_HandleTypeDef *hospi,OSPI_PhyTypeDef *phy,uint32_t *data);

HAL_StatusTypeDef     HAL_OSPI_PollConfig(OSPI_HandleTypeDef *hospi,OSPI_PollTypeDef *hpoll);
HAL_StatusTypeDef     HAL_OSPI_WriteProtectConfig(OSPI_HandleTypeDef *hospi,OSPI_WriteProtectTypeDef *hwrprot);


/* OSPI indirect mode */
HAL_StatusTypeDef     HAL_OSPI_Command      (OSPI_HandleTypeDef *hospi, OSPI_CommandTypeDef *cmd, uint32_t Timeout);

HAL_StatusTypeDef     HAL_OSPI_StigCommand      (OSPI_HandleTypeDef *hospi, OSPI_StigCommandTypeDef *cmd, uint32_t Timeout);
HAL_StatusTypeDef     HAL_OSPI_StigCommand_IT      (OSPI_HandleTypeDef *hospi, OSPI_StigCommandTypeDef *cmd);

HAL_StatusTypeDef     HAL_OSPI_StigTransmit     (OSPI_HandleTypeDef *hospi, uint8_t *pData, uint32_t Timeout);
HAL_StatusTypeDef     HAL_OSPI_StigReceive      (OSPI_HandleTypeDef *hospi, uint8_t *pData, uint32_t Timeout);

HAL_StatusTypeDef     HAL_OSPI_StigReceive_IT   (OSPI_HandleTypeDef *hospi, uint8_t *pData);
HAL_StatusTypeDef     HAL_OSPI_StigTransmit_IT  (OSPI_HandleTypeDef *hospi, uint8_t *pData);

HAL_StatusTypeDef HAL_OSPI_LegacyTransmitReceive(OSPI_HandleTypeDef *hospi, uint8_t *pTxData, uint8_t *pRxData, uint16_t Size,
                                          uint32_t Timeout);
HAL_StatusTypeDef     HAL_OSPI_LegacyTransmitReceive_IT(OSPI_HandleTypeDef *hospi, uint8_t *pTxData, uint8_t *pRxData, uint16_t Size);

HAL_StatusTypeDef     HAL_OSPI_Transmit     (OSPI_HandleTypeDef *hospi, uint8_t *pData, uint32_t Timeout);
HAL_StatusTypeDef     HAL_OSPI_Receive      (OSPI_HandleTypeDef *hospi, uint8_t *pData, uint32_t Timeout);
HAL_StatusTypeDef     HAL_OSPI_Command_IT   (OSPI_HandleTypeDef *hospi, OSPI_CommandTypeDef *cmd);
HAL_StatusTypeDef     HAL_OSPI_Transmit_IT  (OSPI_HandleTypeDef *hospi, uint8_t *pData);
HAL_StatusTypeDef     HAL_OSPI_Receive_IT   (OSPI_HandleTypeDef *hospi, uint8_t *pData);
HAL_StatusTypeDef     HAL_OSPI_Transmit_DMA (OSPI_HandleTypeDef *hospi, uint8_t *pData);
HAL_StatusTypeDef     HAL_OSPI_Receive_DMA  (OSPI_HandleTypeDef *hospi, uint8_t *pData);

/* Callback functions in non-blocking modes ***********************************/
void                  HAL_OSPI_ErrorCallback        (OSPI_HandleTypeDef *hospi);
void                  HAL_OSPI_AbortCpltCallback    (OSPI_HandleTypeDef *hospi);

/* OSPI indirect mode */
void                  HAL_OSPI_CmdCpltCallback      (OSPI_HandleTypeDef *hospi);
void                  HAL_OSPI_RxCpltCallback       (OSPI_HandleTypeDef *hospi);
void                  HAL_OSPI_TxCpltCallback       (OSPI_HandleTypeDef *hospi);
void                  HAL_OSPI_RxHalfBlockCpltCallback   (OSPI_HandleTypeDef *hospi);
void                  HAL_OSPI_TxHalfBlockCpltCallback   (OSPI_HandleTypeDef *hospi);

#if (USE_HAL_OSPI_REGISTER_CALLBACKS == 1)
/* OSPI callback registering/unregistering */
HAL_StatusTypeDef     HAL_OSPI_RegisterCallback     (OSPI_HandleTypeDef *hOSPI, HAL_OSPI_CallbackIDTypeDef CallbackId, pOSPI_CallbackTypeDef pCallback);
HAL_StatusTypeDef     HAL_OSPI_UnRegisterCallback   (OSPI_HandleTypeDef *hOSPI, HAL_OSPI_CallbackIDTypeDef CallbackId);
#endif
/**
  * @}
  */

/** @addtogroup OSPI_Exported_Functions_Group3
  * @{
  */
/* Peripheral Control and State functions  ************************************/
HAL_OSPI_StateTypeDef HAL_OSPI_GetState        (OSPI_HandleTypeDef *hOSPI);
uint32_t              HAL_OSPI_GetError        (OSPI_HandleTypeDef *hOSPI);
HAL_StatusTypeDef     HAL_OSPI_Abort           (OSPI_HandleTypeDef *hOSPI);
HAL_StatusTypeDef     HAL_OSPI_Abort_IT        (OSPI_HandleTypeDef *hOSPI);
void                  HAL_OSPI_SetTimeout      (OSPI_HandleTypeDef *hOSPI, uint32_t Timeout);
/**
  * @}
  */
void                  HAL_OSPI_MMFCallback       (OSPI_HandleTypeDef *hospi);
void                  HAL_OSPI_UDRCallback       (OSPI_HandleTypeDef *hospi);
void                  HAL_OSPI_IODCallback       (OSPI_HandleTypeDef *hospi);
void                  HAL_OSPI_IRRCallback       (OSPI_HandleTypeDef *hospi);
void                  HAL_OSPI_PWACallback       (OSPI_HandleTypeDef *hospi);
void                  HAL_OSPI_IADCallback       (OSPI_HandleTypeDef *hospi);
void                  HAL_OSPI_IXLBCallback      (OSPI_HandleTypeDef *hospi);
void                  HAL_OSPI_OVRCallback       (OSPI_HandleTypeDef *hospi);
void                  HAL_OSPI_TXNFCallback      (OSPI_HandleTypeDef *hospi);
void                  HAL_OSPI_TXFFCallback      (OSPI_HandleTypeDef *hospi);
void                  HAL_OSPI_RXNECallback      (OSPI_HandleTypeDef *hospi);
void                  HAL_OSPI_RXFFCallback      (OSPI_HandleTypeDef *hospi);
void                  HAL_OSPI_ISFCallback       (OSPI_HandleTypeDef *hospi);
void                  HAL_OSPI_POLLEXPCallback   (OSPI_HandleTypeDef *hospi);
void                  HAL_OSPI_SREQCallback      (OSPI_HandleTypeDef *hospi);
void                  HAL_OSPI_RXCRCERRCallback  (OSPI_HandleTypeDef *hospi);
void                  HAL_OSPI_RXCRCVCallback    (OSPI_HandleTypeDef *hospi);
void                  HAL_OSPI_TXCRCBCallback    (OSPI_HandleTypeDef *hospi);
void                  HAL_OSPI_ECCFCallback      (OSPI_HandleTypeDef *hospi);

/**
  * @}
  */

/* Private macros ------------------------------------------------------------*/
/** @defgroup OSPI_Private_Macros OSPI Private Macros
  * @{
  */

#define IS_OSPI_CLOCK_PRESCALER(PRESCALER)  (((PRESCALER) == OSPI_BAUDRATEPRESCALER_2) || \
                                             ((PRESCALER) == OSPI_BAUDRATEPRESCALER_4) || \
                                             ((PRESCALER) == OSPI_BAUDRATEPRESCALER_6) || \
                                             ((PRESCALER) == OSPI_BAUDRATEPRESCALER_8) || \
                                             ((PRESCALER) == OSPI_BAUDRATEPRESCALER_10) || \
                                             ((PRESCALER) == OSPI_BAUDRATEPRESCALER_12) || \
                                             ((PRESCALER) == OSPI_BAUDRATEPRESCALER_14) || \
                                             ((PRESCALER) == OSPI_BAUDRATEPRESCALER_16) || \
                                             ((PRESCALER) == OSPI_BAUDRATEPRESCALER_18) || \
                                             ((PRESCALER) == OSPI_BAUDRATEPRESCALER_20) || \
                                             ((PRESCALER) == OSPI_BAUDRATEPRESCALER_22) || \
                                             ((PRESCALER) == OSPI_BAUDRATEPRESCALER_24) || \
                                             ((PRESCALER) == OSPI_BAUDRATEPRESCALER_26) || \
                                             ((PRESCALER) == OSPI_BAUDRATEPRESCALER_28) || \
                                             ((PRESCALER) == OSPI_BAUDRATEPRESCALER_30) || \
                                             ((PRESCALER) == OSPI_BAUDRATEPRESCALER_32))


#define IS_OSPI_CLOCK_MODE(CLKMODE)         (((CLKMODE) == OSPI_CLOCK_MODE_0) || \
                                             ((CLKMODE) == OSPI_CLOCK_MODE_3))


#define IS_OSPI_DUAL_FLASH_MODE(MODE)    (((MODE) == OSPI_DUALFLASH_ENABLE) || \
                                          ((MODE) == OSPI_DUALFLASH_DISABLE))

#define IS_OSPI_ACCESS_MODE(MODE)        (((MODE) == OSPI_ACCESSMODE_INDIRECT)|| \
                                          ((MODE) == OSPI_ACCESSMODE_DIRECT) || \
                                          ((MODE) == OSPI_ACCESSMODE_XIP_NEXTREAD) || \
                                          ((MODE) == OSPI_ACCESSMODE_XIP_IMM))


#define IS_OSPI_INSTRUCTION(INSTRUCTION)    ((INSTRUCTION) <= 0xFF)


#define IS_OSPI_TRANSFER_FORMAT(LENGTH)     (((LENGTH) == OSPI_TRANSFER_FORMAT_SINGLE)|| \
                                              ((LENGTH) == OSPI_TRANSFER_FORMAT_DUAL) || \
                                              ((LENGTH) == OSPI_TRANSFER_FORMAT_QUAD) || \
                                              ((LENGTH) == OSPI_TRANSFER_FORMAT_OCTAL))

#define IS_OSPI_INSTRUCTION_SIZE(LENGTH)   (((LENGTH) == OSPI_INSTRUCTION_8_BITS)|| \
                                            ((LENGTH) == OSPI_INSTRUCTION_16_BITS))

#define IS_OSPI_ADDRESS_SIZE(ADDR_SIZE)     (((ADDR_SIZE) == OSPI_ADDRESS_8_BITS)  || \
                                             ((ADDR_SIZE) == OSPI_ADDRESS_16_BITS) || \
                                             ((ADDR_SIZE) == OSPI_ADDRESS_24_BITS) || \
                                             ((ADDR_SIZE) == OSPI_ADDRESS_32_BITS))

#define IS_OSPI_DUMMY_CYCLES(DCY)           ((DCY) <= 63)

#define IS_OSPI_INSTRUCTION_MODE(MODE)      (((MODE) == OSPI_INSTRUCTION_1_LINE)  || \
                                             ((MODE) == OSPI_INSTRUCTION_2_LINES)  || \
                                             ((MODE) == OSPI_INSTRUCTION_4_LINES)  || \
                                             ((MODE) == OSPI_INSTRUCTION_8_LINES))

#define IS_OSPI_ADDRESS_MODE(MODE)          (((MODE) == OSPI_ADDRESS_1_LINE)  || \
                                             ((MODE) == OSPI_ADDRESS_2_LINES)  || \
                                             ((MODE) == OSPI_ADDRESS_4_LINES)  || \
                                             ((MODE) == OSPI_ADDRESS_8_LINES))

#define IS_OSPI_ALTERNATE_BYTES_MODE(MODE)  (((MODE) == OSPI_ALTERNATE_BYTES_DISABLE) || \
                                             ((MODE) == OSPI_ALTERNATE_BYTES_ENABLE))

#define IS_OSPI_ALTERNATE_BYTE(ALT)         ((ALT) <= 0xFF)

#define IS_OSPI_DATA_MODE(MODE)             (((MODE) == OSPI_DATA_NONE)    || \
                                             ((MODE) == OSPI_DATA_WRITE)   || \
                                             ((MODE) == OSPI_DATA_READ))

#define IS_OSPI_DDR_MODE(DDR_MODE)          (((DDR_MODE) == OSPI_DDR_DISABLE)    || \
                                             ((DDR_MODE) == OSPI_DDR_ADDR_DATA)  || \
                                             ((DDR_MODE) == OSPI_DDR_CMD_ADDR_DATA))

#define IS_OSPI_DQS_MODE(MODE)              (((MODE) == OSPI_DQS_ENABLE) || \
                                             ((MODE) == OSPI_DQS_DISABLE))

/**
  * @}
  */

/* Private functions ---------------------------------------------------------*/
/** @defgroup OSPI_Private_Functions OSPI Private Functions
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

#ifdef __cplusplus
}
#endif

#endif /* __PY32H859_HAL_OSPI_H */

/************************ (C) COPYRIGHT Puya *****END OF FILE******************/
