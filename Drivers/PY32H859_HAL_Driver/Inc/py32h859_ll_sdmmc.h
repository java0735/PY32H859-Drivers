/**
  ******************************************************************************
  * @file    py32h859_ll_sdmmc.h
  * @author  MCU Application Team
  * @brief   Header file of SDMMC HAL module.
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
#ifndef PY32H859_LL_SDMMC_H
#define PY32H859_LL_SDMMC_H

#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "py32h859_hal_def.h"

/** @addtogroup PY32H859_LL_Driver
  * @{
  */

/** @addtogroup SDMMC_LL SDMMC
  * @{
  */ 

/* Exported types ------------------------------------------------------------*/ 
/** @defgroup SDMMC_LL_Exported_Types SDMMC Exported Types
  * @{
  */
  
/** 
  * @brief  SDMMC Configuration Structure definition  
  */
typedef struct
{

  uint32_t CardNum;              /*!< Specify Card Number.
                                      This parameter can be a value of @ref SDMMC_LL_Card_Num           */

  uint32_t BusWide;              /*!< Specifies the SDMMC bus width.
                                      This parameter can be a value of @ref SDMMC_LL_Bus_Wide                   */

  uint32_t ClockDiv;             /*!< Specifies the clock frequency of the SDMMC controller.
                                      This parameter can be a value between Min_Data = 0 and Max_Data = 255 */
  
  uint32_t ClockPowerSave;       /*!< Specifies whether SDMMC Clock output is enabled or
                                      disabled when the bus is idle.
                                      This parameter can be a value of @ref SDMMC_LL_Clock_Power_Save           */
                                      
}SDMMC_InitTypeDef;
  

/** 
  * @brief  SDMMC Command Control structure 
  */
typedef struct                                                                                            
{
  uint32_t CardNum;              /*!< Specify Card Number.
                                      This parameter can be a value of @ref SDMMC_LL_Card_Num           */
  
  uint32_t Argument;            /*!< Specifies the SDMMC command argument which is sent
                                     to a card as part of a command message. If a command
                                     contains an argument, it must be loaded into this register
                                     before writing the command to the command register.              */

  uint32_t CmdIndex;            /*!< Specifies the SDMMC command index. It must be Min_Data = 0 and 
                                     Max_Data = 64                                                    */

  uint32_t Response;            /*!< Specifies the SDMMC response type.
                                     This parameter can be a value of @ref SDMMC_LL_Response_Type         */

  uint32_t WaitPend;            /*!< Specifies whether to wait for the data transfer to before 
                                     sending the command, request is enabled or disabled.
                                     This parameter can be a value of @ref SDMMC_LL_Wait_Pend  */
    
  uint32_t AutoInit;            /*!< Specifies whether Send initialization sequence before sending command.
                                     This parameter can be a value of @ref SDMMC_LL_AutoInit */

  uint32_t CheckCRC;            /*!< Specifies whether Check CRC response.
                                     This parameter can be a value of @ref SDMMC_LL_Check_CRC */

  uint32_t DataTransfer;        /*!< Specifies whether Expected data transfer.
                                     This parameter can be a value of @ref SDMMC_LL_DataTransfer */

  uint32_t CPSM;                /*!< Specifies whether SDMMC Command path state machine (CPSM)
                                     is enabled or disabled.
                                     This parameter can be a value of @ref SDMMC_LL_CPSM_State            */
  
}SDMMC_CmdInitTypeDef;


/** 
  * @brief  SDMMC Data Control structure 
  */
typedef struct
{
  uint32_t DataTimeOut;         /*!< Specifies the data timeout period in card bus clock periods.  */

  uint32_t DataLength;          /*!< Specifies the number of data bytes to be transferred.         */
 
  uint32_t DataBlockSize;       /*!< Specifies the data block size for block transfer.
                                     It must be Min_Data = 0x0 and Max_Data = 0xFFFF    */
 
  uint32_t TransferDir;         /*!< Specifies the data transfer direction, whether the transfer
                                     is a read or write.
                                     This parameter can be a value of @ref SDMMC_LL_Transfer_Direction */
 
  uint32_t TransferMode;        /*!< Specifies whether data transfer is in stream or block mode.
                                     This parameter can be a value of @ref SDMMC_LL_Transfer_Type      */
 
}SDMMC_DataInitTypeDef;


/** 
  * @brief  SDMMC IDMA descriptor structure 
  */
typedef struct
{
  union{
         uint32_t DES0;
         struct
         {
           uint32_t Reserved1    :1;  
           uint32_t DIC          :1;  /* Disable Interrupt on Completion */
           uint32_t LD           :1;  /* Last Descriptor */
           uint32_t FS           :1;  /* First Descriptor */
           uint32_t CH           :1;  /* Second Address Chained */
           uint32_t ER           :1;  /* End of Ring. This is meaningful for only a dual-buffer descriptor structure. */
           uint32_t Reserved2    :24;
           uint32_t CES          :1;  /* Card Error Summary */
           uint32_t OWN          :1;  /* Whether the owner of the descriptor is IDMA */
        }DES0_Bit;
       }DES0_t;
  
  union{
         uint32_t DES1;
         struct
         {
           uint32_t Buff1Size  :13;  /* Buffer 2 Size. This is meaningful for only a dual-buffer descriptor structure. */
           uint32_t Buff2Size  :13;  /* Buffer 1 Size */
        }DES1_Bit;
       }DES1_t;
  
  uint32_t Buff1Addr;               /* Buffer Address Pointer 1  */
  uint32_t Buff2OrNextDesAddr;      /* Buffer Address Pointer 2 or Next Descriptor Address  */
}SDMMC_DesTypeDef;

/** 
  * @brief  SDMMC IDMA Configuration Structure
  */
typedef struct
{
  SDMMC_DesTypeDef *Des;       /*  Address of the first descriptor  */
  
  uint32_t          DSL;       /*!< Descriptor Skip Length.
                                    This parameter between Min=0x01 and Max=0x31
                                    @note This is applicable only for dual buffer structure. */
  
  uint32_t          FixBurst;  /*!< Fixed Burst.
                                    This parameter can be a value of @ref SDMMC_IDMA_LL_FB */
  
  uint32_t          BurstLen;  /*!< Burst size of multiple transaction.
                                    This parameter can be a value of @ref SDMMC_IDMA_LL_BURSTLEN
                                    @note This is applicable only for Fixed Burst. */
  
}SDMMC_IDMA_InitTypeDef;

/** 
  * @brief  DMA handle Structure definition
  */
typedef struct __SDMMC_IDMA_HandleTypeDef
{
  SDMMC_TypeDef            *Instance;        /*!< SDMMC instance                  */
  
  SDMMC_IDMA_InitTypeDef   Init;             /*!< DMA communication parameters           */ 
  
//  HAL_LockTypeDef          Lock;             /*!< DMA locking object                     */  
  
//  HAL_DMA_StateTypeDef     State;            /*!< DMA transfer state                     */
  
  void                  *Parent;             /*!< Parent object state                    */  
  
  void                  (* XferNISCallback)( struct __SDMMC_IDMA_HandleTypeDef * hdma);     /*!< Normal Interrupt Summary Callback. */
  
  void                  (* XferRICallback)( struct __SDMMC_IDMA_HandleTypeDef * hdma);     /*!< Receive Interrupt Callback. */
  
  void                  (* XferTICallback)( struct __SDMMC_IDMA_HandleTypeDef * hdma);     /*!< Transmit Interrupt Callback.  */
  
  void                  (* XferErrorCallback)(struct __SDMMC_IDMA_HandleTypeDef * hdma); /*!< IDMA transfer error callback            */
  
  void                  (* XferAbortCallback)( struct __SDMMC_IDMA_HandleTypeDef * hdma);    /*!< IDMA transfer abort callback */
  
  __IO uint32_t         ErrorCode;                                                    /*!< DMA Error code                         */

} SDMMC_IDMA_HandleTypeDef; 


/**
  * @}
  */
  
/* Exported constants --------------------------------------------------------*/
/** @defgroup SDMMC_LL_Exported_Constants SDMMC Exported Constants
  * @{
  */

/** @defgroup SDMMC_LL_Error_Code SDMMC Error Code
  * @{
  */  
#define SDMMC_ERROR_NONE                     ((uint32_t)0x00000000U)   /*!< No error                                                      */
#define SDMMC_ERROR_CMD_CRC_FAIL             ((uint32_t)0x00000001U)   /*!< Command response received (but CRC check failed)              */
#define SDMMC_ERROR_DATA_CRC_FAIL            ((uint32_t)0x00000002U)   /*!< Data block sent/received (CRC check failed)                   */
#define SDMMC_ERROR_CMD_RSP_TIMEOUT          ((uint32_t)0x00000004U)   /*!< Command response timeout                                      */
#define SDMMC_ERROR_DATA_TIMEOUT             ((uint32_t)0x00000008U)   /*!< Data timeout                                                  */
#define SDMMC_ERROR_FIFO_ERR                 ((uint32_t)0x00000010U)   /*!< FIFO error                                                    */
#define SDMMC_ERROR_CMD_RSP_ERR              ((uint32_t)0x00000020U)   /*!< Command response error                                        */
#define SDMMC_ERROR_ADDR_MISALIGNED          ((uint32_t)0x00000040U)   /*!< Misaligned address                                            */
#define SDMMC_ERROR_BLOCK_LEN_ERR            ((uint32_t)0x00000080U)   /*!< Transferred block length is not allowed for the card or the
                                                                            number of transferred bytes does not match the block length   */
#define SDMMC_ERROR_ERASE_SEQ_ERR            ((uint32_t)0x00000100U)   /*!< An error in the sequence of erase command occurs              */
#define SDMMC_ERROR_BAD_ERASE_PARAM          ((uint32_t)0x00000200U)   /*!< An invalid selection for erase groups                         */
#define SDMMC_ERROR_WRITE_PROT_VIOLATION     ((uint32_t)0x00000400U)   /*!< Attempt to program a write protect block                      */
#define SDMMC_ERROR_LOCK_UNLOCK_FAILED       ((uint32_t)0x00000800U)   /*!< Sequence or password error has been detected in unlock
                                                                            command or if there was an attempt to access a locked card    */
#define SDMMC_ERROR_COM_CRC_FAILED           ((uint32_t)0x00001000U)   /*!< CRC check of the previous command failed                      */
#define SDMMC_ERROR_ILLEGAL_CMD              ((uint32_t)0x00002000U)   /*!< Command is not legal for the card state                       */
#define SDMMC_ERROR_CARD_ECC_FAILED          ((uint32_t)0x00004000U)   /*!< Card internal ECC was applied but failed to correct the data  */
#define SDMMC_ERROR_CC_ERR                   ((uint32_t)0x00008000U)   /*!< Internal card controller error                                */
#define SDMMC_ERROR_GENERAL_UNKNOWN_ERR      ((uint32_t)0x00010000U)   /*!< General or unknown error                                      */
#define SDMMC_ERROR_STREAM_READ_UNDERRUN     ((uint32_t)0x00020000U)   /*!< The card could not sustain data reading in stream rmode       */
#define SDMMC_ERROR_STREAM_WRITE_OVERRUN     ((uint32_t)0x00040000U)   /*!< The card could not sustain data programming in stream mode    */
#define SDMMC_ERROR_CID_CSD_OVERWRITE        ((uint32_t)0x00080000U)   /*!< CID/CSD overwrite error                                       */
#define SDMMC_ERROR_WP_ERASE_SKIP            ((uint32_t)0x00100000U)   /*!< Only partial address space was erased                         */
#define SDMMC_ERROR_CARD_ECC_DISABLED        ((uint32_t)0x00200000U)   /*!< Command has been executed without using internal ECC          */
#define SDMMC_ERROR_ERASE_RESET              ((uint32_t)0x00400000U)   /*!< Erase sequence was cleared before executing because an out
                                                                            of erase sequence command was received                        */
#define SDMMC_ERROR_AKE_SEQ_ERR              ((uint32_t)0x00800000U)   /*!< Error in sequence of authentication                           */
#define SDMMC_ERROR_INVALID_VOLTRANGE        ((uint32_t)0x01000000U)   /*!< Error in case of invalid voltage range                        */
#define SDMMC_ERROR_ADDR_OUT_OF_RANGE        ((uint32_t)0x02000000U)   /*!< Error when addressed block is out of range                    */
#define SDMMC_ERROR_REQUEST_NOT_APPLICABLE   ((uint32_t)0x04000000U)   /*!< Error when command request is not applicable                  */
#define SDMMC_ERROR_INVALID_PARAMETER        ((uint32_t)0x08000000U)   /*!< the used parameter is not valid                               */
#define SDMMC_ERROR_UNSUPPORTED_FEATURE      ((uint32_t)0x10000000U)   /*!< Error when feature is not insupported                         */
#define SDMMC_ERROR_BUSY                     ((uint32_t)0x20000000U)   /*!< Error when transfer process is busy                           */
#define SDMMC_ERROR_DMA                      ((uint32_t)0x40000000U)   /*!< Error while DMA transfer                                      */
#define SDMMC_ERROR_TIMEOUT                  ((uint32_t)0x80000000U)   /*!< Timeout error                                                 */
/**
  * @}
  */

 /** @defgroup SDMMC_LL_CMD_INDEX SDMMC Commands Index
  * @{
  */  
#define SDMMC_CMD_GO_IDLE_STATE                       ((uint8_t)0U)   /*!< Resets the SD memory card.                                                               */
#define SDMMC_CMD_SEND_OP_COND                        ((uint8_t)1U)   /*!< Sends host capacity support information and activates the card's initialization process. */
#define SDMMC_CMD_ALL_SEND_CID                        ((uint8_t)2U)   /*!< Asks any card connected to the host to send the CID numbers on the CMD line.             */
#define SDMMC_CMD_SET_REL_ADDR                        ((uint8_t)3U)   /*!< Asks the card to publish a new relative address (RCA).                                   */
#define SDMMC_CMD_SET_DSR                             ((uint8_t)4U)   /*!< Programs the DSR of all cards.                                                           */
#define SDMMC_CMD_SDMMC_SEN_OP_COND                   ((uint8_t)5U)   /*!< Sends host capacity support information (HCS) and asks the accessed card to send its
                                                                           operating condition register (OCR) content in the response on the CMD line.                  */
#define SDMMC_CMD_HS_SWITCH                           ((uint8_t)6U)   /*!< Checks switchable function (mode 0) and switch card function (mode 1).                   */
#define SDMMC_CMD_SEL_DESEL_CARD                      ((uint8_t)7U)   /*!< Selects the card by its own relative address and gets deselected by any other address    */
#define SDMMC_CMD_HS_SEND_EXT_CSD                     ((uint8_t)8U)   /*!< Sends SD Memory Card interface condition, which includes host supply voltage information
                                                                           and asks the card whether card supports voltage.                                             */
#define SDMMC_CMD_SEND_CSD                            ((uint8_t)9U)   /*!< Addressed card sends its card specific data (CSD) on the CMD line.                       */
#define SDMMC_CMD_SEND_CID                            ((uint8_t)10U)  /*!< Addressed card sends its card identification (CID) on the CMD line.                      */
#define SDMMC_CMD_READ_DAT_UNTIL_STOP                 ((uint8_t)11U)  /*!< SD card doesn't support it.                                                              */
#define SDMMC_CMD_STOP_TRANSMISSION                   ((uint8_t)12U)  /*!< Forces the card to stop transmission.                                                    */
#define SDMMC_CMD_SEND_STATUS                         ((uint8_t)13U)  /*!< Addressed card sends its status register.                                                */
#define SDMMC_CMD_HS_BUSTEST_READ                     ((uint8_t)14U)  /*!< Reserved                                                                                 */
#define SDMMC_CMD_GO_INACTIVE_STATE                   ((uint8_t)15U)  /*!< Sends an addressed card into the inactive state.                                         */
#define SDMMC_CMD_SET_BLOCKLEN                        ((uint8_t)16U)  /*!< Sets the block length (in bytes for SDSC) for all following block commands
                                                                           (read, write, lock). Default block length is fixed to 512 Bytes. Not effective 
                                                                           for SDHS and SDXC.                                                                       */
#define SDMMC_CMD_READ_SINGLE_BLOCK                   ((uint8_t)17U)  /*!< Reads single block of size selected by SET_BLOCKLEN in case of SDSC, and a block of
                                                                           fixed 512 bytes in case of SDHC and SDXC.                                                */
#define SDMMC_CMD_READ_MULT_BLOCK                     ((uint8_t)18U)  /*!< Continuously transfers data blocks from card to host until interrupted by
                                                                           STOP_TRANSMISSION command.                                                               */
#define SDMMC_CMD_HS_BUSTEST_WRITE                    ((uint8_t)19U)  /*!< 64 bytes tuning pattern is sent for SDR50 and SDR104.                                    */
#define SDMMC_CMD_WRITE_DAT_UNTIL_STOP                ((uint8_t)20U)  /*!< Speed class control command.                                                             */
#define SDMMC_CMD_SET_BLOCK_COUNT                     ((uint8_t)23U)  /*!< Specify block count for CMD18 and CMD25.                                                 */
#define SDMMC_CMD_WRITE_SINGLE_BLOCK                  ((uint8_t)24U)  /*!< Writes single block of size selected by SET_BLOCKLEN in case of SDSC, and a block of
                                                                           fixed 512 bytes in case of SDHC and SDXC.                                                */
#define SDMMC_CMD_WRITE_MULT_BLOCK                    ((uint8_t)25U)  /*!< Continuously writes blocks of data until a STOP_TRANSMISSION follows.                    */
#define SDMMC_CMD_PROG_CID                            ((uint8_t)26U)  /*!< Reserved for manufacturers.                                                              */
#define SDMMC_CMD_PROG_CSD                            ((uint8_t)27U)  /*!< Programming of the programmable bits of the CSD.                                         */
#define SDMMC_CMD_SET_WRITE_PROT                      ((uint8_t)28U)  /*!< Sets the write protection bit of the addressed group.                                    */
#define SDMMC_CMD_CLR_WRITE_PROT                      ((uint8_t)29U)  /*!< Clears the write protection bit of the addressed group.                                  */
#define SDMMC_CMD_SEND_WRITE_PROT                     ((uint8_t)30U)  /*!< Asks the card to send the status of the write protection bits.                           */
#define SDMMC_CMD_SD_ERASE_GRP_START                  ((uint8_t)32U)  /*!< Sets the address of the first write block to be erased. (For SD card only).              */
#define SDMMC_CMD_SD_ERASE_GRP_END                    ((uint8_t)33U)  /*!< Sets the address of the last write block of the continuous range to be erased.           */
#define SDMMC_CMD_ERASE_GRP_START                     ((uint8_t)35U)  /*!< Sets the address of the first write block to be erased. Reserved for each command
                                                                           system set by switch function command (CMD6).                                            */
#define SDMMC_CMD_ERASE_GRP_END                       ((uint8_t)36U)  /*!< Sets the address of the last write block of the continuous range to be erased.
                                                                           Reserved for each command system set by switch function command (CMD6).                  */
#define SDMMC_CMD_ERASE                               ((uint8_t)38U)  /*!< Reserved for SD security applications.                                                   */
#define SDMMC_CMD_FAST_IO                             ((uint8_t)39U)  /*!< SD card doesn't support it (Reserved).                                                   */
#define SDMMC_CMD_GO_IRQ_STATE                        ((uint8_t)40U)  /*!< SD card doesn't support it (Reserved).                                                   */
#define SDMMC_CMD_LOCK_UNLOCK                         ((uint8_t)42U)  /*!< Sets/resets the password or lock/unlock the card. The size of the data block is set by
                                                                           the SET_BLOCK_LEN command.                                                               */
#define SDMMC_CMD_APP_CMD                             ((uint8_t)55U)  /*!< Indicates to the card that the next command is an application specific command rather
                                                                           than a standard command.                                                                 */
#define SDMMC_CMD_GEN_CMD                             ((uint8_t)56U)  /*!< Used either to transfer a data block to the card or to get a data block from the card
                                                                           for general purpose/application specific commands.                                       */
#define SDMMC_CMD_NO_CMD                              ((uint8_t)64U)  /*!< No command                                                                               */
/**
  * @}
  */

 /** @defgroup SDMMC_LL_SPECIFIC_CMD SDMMC Specific commands
   * @brief Following commands are SD Card Specific commands.
   *        SDMMC_APP_CMD should be sent before sending these commands.
   * @{
   */
#define SDMMC_CMD_APP_SD_SET_BUSWIDTH                 ((uint8_t)6U)   /*!< (ACMD6) Defines the data bus width to be used for data transfer. The allowed data bus
                                                                            widths are given in SCR register.                                                       */
#define SDMMC_CMD_SD_APP_STATUS                       ((uint8_t)13U)  /*!< (ACMD13) Sends the SD status.                                                            */
#define SDMMC_CMD_SD_APP_SEND_NUM_WRITE_BLOCKS        ((uint8_t)22U)  /*!< (ACMD22) Sends the number of the written (without errors) write blocks. Responds with
                                                                           32bit+CRC data block.                                                                    */
#define SDMMC_CMD_SD_APP_OP_COND                      ((uint8_t)41U)  /*!< (ACMD41) Sends host capacity support information (HCS) and asks the accessed card to
                                                                           send its operating condition register (OCR) content in the response on the CMD line.     */
#define SDMMC_CMD_SD_APP_SET_CLR_CARD_DETECT          ((uint8_t)42U)  /*!< (ACMD42) Connect/Disconnect the 50 KOhm pull-up resistor on CD/DAT3 (pin 1) of the card  */
#define SDMMC_CMD_SD_APP_SEND_SCR                     ((uint8_t)51U)  /*!< Reads the SD Configuration Register (SCR).                                               */
#define SDMMC_CMD_SDMMC_RW_DIRECT                     ((uint8_t)52U)  /*!< For SD I/O card only, reserved for security specification.                               */
#define SDMMC_CMD_SDMMC_RW_EXTENDED                   ((uint8_t)53U)  /*!< For SD I/O card only, reserved for security specification.                               */
/**
  * @}
  */

 /** @defgroup SDMMC_LL_SPECIFIC_SECURITY_CMD SDMMC Specific security commands
   * @brief Following commands are SD Card Specific security commands.
   *         SDMMC_CMD_APP_CMD should be sent before sending these commands. 
   * @{
   */
#define SDMMC_CMD_SD_APP_GET_MKB                      ((uint8_t)43U)
#define SDMMC_CMD_SD_APP_GET_MID                      ((uint8_t)44U)
#define SDMMC_CMD_SD_APP_SET_CER_RN1                  ((uint8_t)45U)
#define SDMMC_CMD_SD_APP_GET_CER_RN2                  ((uint8_t)46U)
#define SDMMC_CMD_SD_APP_SET_CER_RES2                 ((uint8_t)47U)
#define SDMMC_CMD_SD_APP_GET_CER_RES1                 ((uint8_t)48U)
#define SDMMC_CMD_SD_APP_SECURE_READ_MULTIPLE_BLOCK   ((uint8_t)18U)
#define SDMMC_CMD_SD_APP_SECURE_WRITE_MULTIPLE_BLOCK  ((uint8_t)25U)
#define SDMMC_CMD_SD_APP_SECURE_ERASE                 ((uint8_t)38U)
#define SDMMC_CMD_SD_APP_CHANGE_SECURE_AREA           ((uint8_t)49U)
#define SDMMC_CMD_SD_APP_SECURE_WRITE_MKB             ((uint8_t)48U)
/**
  * @}
  */

 /** @defgroup SDMMC_LL_ERROR_STATUS Masks for errors Card Status R1
   * @brief  Masks for errors Card Status R1 (OCR Register)  
  * @{
  */
#define SDMMC_OCR_ADDR_OUT_OF_RANGE        ((uint32_t)0x80000000U)
#define SDMMC_OCR_ADDR_MISALIGNED          ((uint32_t)0x40000000U)
#define SDMMC_OCR_BLOCK_LEN_ERR            ((uint32_t)0x20000000U)
#define SDMMC_OCR_ERASE_SEQ_ERR            ((uint32_t)0x10000000U)
#define SDMMC_OCR_BAD_ERASE_PARAM          ((uint32_t)0x08000000U)
#define SDMMC_OCR_WRITE_PROT_VIOLATION     ((uint32_t)0x04000000U)
#define SDMMC_OCR_LOCK_UNLOCK_FAILED       ((uint32_t)0x01000000U)
#define SDMMC_OCR_COM_CRC_FAILED           ((uint32_t)0x00800000U)
#define SDMMC_OCR_ILLEGAL_CMD              ((uint32_t)0x00400000U)
#define SDMMC_OCR_CARD_ECC_FAILED          ((uint32_t)0x00200000U)
#define SDMMC_OCR_CC_ERROR                 ((uint32_t)0x00100000U)
#define SDMMC_OCR_GENERAL_UNKNOWN_ERROR    ((uint32_t)0x00080000U)
#define SDMMC_OCR_STREAM_READ_UNDERRUN     ((uint32_t)0x00040000U)
#define SDMMC_OCR_STREAM_WRITE_OVERRUN     ((uint32_t)0x00020000U)
#define SDMMC_OCR_CID_CSD_OVERWRITE        ((uint32_t)0x00010000U)
#define SDMMC_OCR_WP_ERASE_SKIP            ((uint32_t)0x00008000U)
#define SDMMC_OCR_CARD_ECC_DISABLED        ((uint32_t)0x00004000U)
#define SDMMC_OCR_ERASE_RESET              ((uint32_t)0x00002000U)
#define SDMMC_OCR_AKE_SEQ_ERROR            ((uint32_t)0x00000008U)
#define SDMMC_OCR_ERRORBITS                ((uint32_t)0xFDFFE008U)
/**
  * @}
  */

 /** @defgroup SDMMC_LL_RESPONSE Masks for R6 Response
  * @{
  */
#define SDMMC_R6_GENERAL_UNKNOWN_ERROR     ((uint32_t)0x00002000U)
#define SDMMC_R6_ILLEGAL_CMD               ((uint32_t)0x00004000U)
#define SDMMC_R6_COM_CRC_FAILED            ((uint32_t)0x00008000U)

#define SDMMC_VOLTAGE_WINDOW_SD            ((uint32_t)0x80100000U)
#define SDMMC_HIGH_CAPACITY                ((uint32_t)0x40000000U)
#define SDMMC_STD_CAPACITY                 ((uint32_t)0x00000000U)
#define SDMMC_CHECK_PATTERN                ((uint32_t)0x000001AAU)
#define SD_SWITCH_1_8V_CAPACITY            ((uint32_t)0x01000000U)

#define SDMMC_MAX_VOLT_TRIAL               ((uint32_t)0x0000FFFFU)

#define SDMMC_MAX_TRIAL                    ((uint32_t)0x0000FFFFU)

#define SDMMC_ALLZERO                      ((uint32_t)0x00000000U)

#define SDMMC_WIDE_BUS_SUPPORT             ((uint32_t)0x00040000U)
#define SDMMC_SINGLE_BUS_SUPPORT           ((uint32_t)0x00010000U)
#define SDMMC_CARD_LOCKED                  ((uint32_t)0x02000000U)

#define SDMMC_DATATIMEOUT                  ((uint32_t)0xFFFFFFFFU)

#define SDMMC_0TO7BITS                     ((uint32_t)0x000000FFU)
#define SDMMC_8TO15BITS                    ((uint32_t)0x0000FF00U)
#define SDMMC_16TO23BITS                   ((uint32_t)0x00FF0000U)
#define SDMMC_24TO31BITS                   ((uint32_t)0xFF000000U)
#define SDMMC_MAX_DATA_LENGTH              ((uint32_t)0x01FFFFFFU)

#define SDMMC_HALFFIFO                     ((uint32_t)0x00000008U)
#define SDMMC_HALFFIFOBYTES                ((uint32_t)0x00000020U)
/**
  * @}
  */

 /** @defgroup SDMMC_LL_CMD_CLASS Command Class supported
  * @{
  */
#define SDMMC_CCCC_ERASE                   ((uint32_t)0x00000020U)

#define SDMMC_CMDTIMEOUT                   ((uint32_t)5000U)        /* Command send and response timeout */
#define SDMMC_MAXERASETIMEOUT              ((uint32_t)63000U)       /* Max erase Timeout 63 s            */
#define SDMMC_STOPTRANSFERTIMEOUT          ((uint32_t)100000000U)   /* Timeout for STOP TRANSMISSION command */
/**
  * @}
  */


/** @defgroup SDMMC_LL_Card_Num Card number
  * @{
  */
#define SDMMC_CARD_Num_0   0
#define SDMMC_CARD_Num_1   1

#define IS_SDMMC_CARD_NUM(NUM) (((NUM) == SDMMC_CARD_Num_0) || ((NUM) == SDMMC_CARD_Num_1))
/**
  * @}
  */

/** @defgroup SDMMC_LL_Clock_Power_Save Clock Power Saving
  * @{
  */
#define SDMMC_CLOCK_POWER_SAVE_DISABLE         ((uint32_t)0x00000000U)
#define SDMMC_CLOCK_POWER_SAVE_ENABLE          SDMMC_CER_LPMODE_0

#define IS_SDMMC_CLOCK_POWER_SAVE(SAVE) (((SAVE) == SDMMC_CLOCK_POWER_SAVE_DISABLE) || \
                                                ((SAVE) == SDMMC_CLOCK_POWER_SAVE_ENABLE))
/**
  * @}
  */

/** @defgroup SDMMC_LL_Bus_Wide Bus Width
  * @{
  */
#define SDMMC_BUS_WIDE_1B                      ((uint32_t)0x00000000U)
#define SDMMC_BUS_WIDE_4B                      SDMMC_CTR_CWID0_0
#define SDMMC_BUS_WIDE_8B                      SDMMC_CTR_CWID1_0

#define IS_SDMMC_BUS_WIDE(WIDE) (((WIDE) == SDMMC_BUS_WIDE_1B) || \
                                        ((WIDE) == SDMMC_BUS_WIDE_4B) || \
                                        ((WIDE) == SDMMC_BUS_WIDE_8B))
/**
  * @}
  */
  
/** @defgroup SDMMC_LL_Clock_Division Clock Division
  * @{
  */
#define IS_SDMMC_CLKDIV(DIV)   ((DIV) <= 0xFFU)
/**
  * @}
  */  
    
/** @defgroup SDMMC_LL_Command_Index Command Index
  * @{
  */
#define IS_SDMMC_CMD_INDEX(INDEX)            ((INDEX) < 0x40U)
/**
  * @}
  */

/** @defgroup SDMMC_LL_Response_Type Response Type
  * @{
  */
#define SDMMC_RESPONSE_NO                    ((uint32_t)0x00000000U)
#define SDMMC_RESPONSE_SHORT                 SDMMC_CMD_RESPEXP
#define SDMMC_RESPONSE_LONG                  (SDMMC_CMD_RESPEXP | SDMMC_CMD_RESPLEN)

#define IS_SDMMC_RESPONSE(RESPONSE) (((RESPONSE) == SDMMC_RESPONSE_NO)    || \
                                            ((RESPONSE) == SDMMC_RESPONSE_SHORT) || \
                                            ((RESPONSE) == SDMMC_RESPONSE_LONG))
/**
  * @}
  */

/** @defgroup SDMMC_LL_Wait_Pend Wait pend config
  * @{
  */
#define SDMMC_WAIT_PEND_DISABLE              ((uint32_t)0x00000000U)
#define SDMMC_WAIT_PEND_ENABLE               SDMMC_CMD_WAITTC 

#define IS_SDMMC_WAITPEND(WAIT)                  (((WAIT) == SDMMC_WAIT_PEND_DISABLE) || \
                                             ((WAIT) == SDMMC_WAIT_PEND_ENABLE))
/**
  * @}
  */

/** @defgroup SDMMC_LL_AutoInit Send initialization sequence (80 clocks)
  * @{
  */
#define SDMMC_AUTO_INIT_DISABLE              ((uint32_t)0x00000000U)
#define SDMMC_AUTO_INIT_ENABLE               SDMMC_CMD_SENDINIT

#define IS_SDMMC_AUTOINIT(AUTOINIT)          (((AUTOINIT) == SDMMC_AUTO_INIT_DISABLE) || \
                                             ((AUTOINIT) == SDMMC_AUTO_INIT_ENABLE))
/**
  * @}
  */

/** @defgroup SDMMC_LL_Check_CRC  Check response crc
  * @{
  */
#define SDMMC_CHECK_CRC_DISABLE              ((uint32_t)0x00000000U)
#define SDMMC_CHECK_CRC_ENABLE               SDMMC_CMD_RCRCCHK

#define IS_SDMMC_CHECKCRC(CHECKCRC)          (((CHECKCRC) == SDMMC_CHECK_CRC_DISABLE) || \
                                             ((CHECKCRC) == SDMMC_CHECK_CRC_ENABLE))
/**
  * @}
  */

/** @defgroup SDMMC_LL_DataTransfer  Expected data transmission
  * @{
  */
#define SDMMC_DATA_TRANSFER_DISABLE          ((uint32_t)0x00000000U)
#define SDMMC_DATA_TRANSFER_ENABLE           SDMMC_CMD_DEXP

#define IS_SDMMC_DATATRANSFER(DEXPECT)       (((DEXPECT) == SDMMC_DATA_TRANSFER_DISABLE) || \
                                             ((DEXPECT) == SDMMC_DATA_TRANSFER_ENABLE))
/**
  * @}
  */

/** @defgroup SDMMC_LL_CPSM_State CPSM State
  * @{
  */
#define SDMMC_CPSM_DISABLE                   ((uint32_t)0x00000000U)
#define SDMMC_CPSM_ENABLE                    SDMMC_CMD_STARTCMD

#define IS_SDMMC_CPSM(CPSM)                  (((CPSM) == SDMMC_CPSM_DISABLE) || \
                                             ((CPSM) == SDMMC_CPSM_ENABLE))
/**
  * @}
  */  

/** @defgroup SDMMC_LL_Response_Registers Response Register
  * @{
  */
#define SDMMC_RESP1                          ((uint32_t)0x00000000U)
#define SDMMC_RESP2                          ((uint32_t)0x00000004U)
#define SDMMC_RESP3                          ((uint32_t)0x00000008U)
#define SDMMC_RESP4                          ((uint32_t)0x0000000CU)

#define IS_SDMMC_RESP(RESP)                  (((RESP) == SDMMC_RESP1) || \
                                             ((RESP) == SDMMC_RESP2) || \
                                             ((RESP) == SDMMC_RESP3) || \
                                             ((RESP) == SDMMC_RESP4))
/**
  * @}
  */

/** @defgroup SDMMC_LL_Data_Length Data Lenght
  * @{
  */
#define IS_SDMMC_DATA_LENGTH(LENGTH) ((LENGTH) <= 0xFFFFFFFFU)
/**
  * @}
  */

/** @defgroup SDMMC_LL_Data_Block_Size  Data Block Size
  * @{
  */
  #define IS_SDMMC_BLOCK_SIZE(SIZE) ((SIZE) < 0x00010000U) 
/**
  * @}
  */

/** @defgroup SDMMC_LL_TIMEOUT  Data Block Size
  * @{
  */
  #define IS_SDMMC_TIME_OUT(TIME) ((TIME) < 0x01000000U) 
/**
  * @}
  */

/** @defgroup SDMMC_LL_Transfer_Direction Transfer Direction
  * @{
  */
#define SDMMC_TRANSFER_DIR_TO_SDMMC            ((uint32_t)0x00000000)
#define SDMMC_TRANSFER_DIR_TO_CARD            SDMMC_CMD_RWSEL

#define IS_SDMMC_TRANSFER_DIR(DIR)            (((DIR) == SDMMC_TRANSFER_DIR_TO_CARD) || \
                                              ((DIR) == SDMMC_TRANSFER_DIR_TO_SDMMC))
/**
  * @}
  */

/** @defgroup SDMMC_LL_Transfer_Type Transfer Type
  * @{
  */
#define SDMMC_TRANSFER_MODE_BLOCK             ((uint32_t)0x00000000U)
#define SDMMC_TRANSFER_MODE_STREAM            SDMMC_CMD_TMODE

#define IS_SDMMC_TRANSFER_MODE(MODE)          (((MODE) == SDMMC_TRANSFER_MODE_BLOCK) || \
                                              ((MODE) == SDMMC_TRANSFER_MODE_STREAM))
/**
  * @}
  */

/** @defgroup SDMMC_LL_FIFO_Threshold FIFO Threshold
  * @{
  */
#define IS_FIFO_THRESHOLD(RX_THRESHOLD, TX_THRESHOLD) (((RX_THRESHOLD) <= 512U) &&\
                                                       ((TX_THRESHOLD) <= 512U))
/**
  * @}
  */

/** @defgroup SDMMC_LL_Interrupt_sources Interrupt Sources
  * @{
  */
#define SDMMC_IT_CAD                         SDMMC_IMR_IM_0 
#define SDMMC_IT_RE                          SDMMC_IMR_IM_1 
#define SDMMC_IT_CD                          SDMMC_IMR_IM_2 
#define SDMMC_IT_DTO                         SDMMC_IMR_IM_3 
#define SDMMC_IT_TXDR                        SDMMC_IMR_IM_4 
#define SDMMC_IT_RXDR                        SDMMC_IMR_IM_5 
#define SDMMC_IT_RCRC                        SDMMC_IMR_IM_6 
#define SDMMC_IT_DCRC                        SDMMC_IMR_IM_7 
#define SDMMC_IT_RTO                         SDMMC_IMR_IM_8 
#define SDMMC_IT_DRTO                        SDMMC_IMR_IM_9 
#define SDMMC_IT_HTO                         SDMMC_IMR_IM_10
#define SDMMC_IT_FRUN                        SDMMC_IMR_IM_11
#define SDMMC_IT_HLE                         SDMMC_IMR_IM_12
#define SDMMC_IT_SBE_BCI                     SDMMC_IMR_IM_13
#define SDMMC_IT_ACD                         SDMMC_IMR_IM_14
#define SDMMC_IT_EBE                         SDMMC_IMR_IM_15
#define SDMMC_IT_SDMMC0                      SDMMC_IMR_SDIM_0
#define SDMMC_IT_SDMMC1                      SDMMC_IMR_SDIM_1
/**
  * @}
  */ 

/** @defgroup SDMMC_LL_Flags Flags
  * @{
  */
#define SDMMC_FLAG_CAD                      SDMMC_RISR_RAWIF_0 
#define SDMMC_FLAG_RE                       SDMMC_RISR_RAWIF_1 
#define SDMMC_FLAG_CD                       SDMMC_RISR_RAWIF_2 
#define SDMMC_FLAG_DTO                      SDMMC_RISR_RAWIF_3 
#define SDMMC_FLAG_TXDR                     SDMMC_RISR_RAWIF_4 
#define SDMMC_FLAG_RXDR                     SDMMC_RISR_RAWIF_5 
#define SDMMC_FLAG_RCRC                     SDMMC_RISR_RAWIF_6 
#define SDMMC_FLAG_DCRC                     SDMMC_RISR_RAWIF_7 
#define SDMMC_FLAG_RTO                      SDMMC_RISR_RAWIF_8 
#define SDMMC_FLAG_DRTO                     SDMMC_RISR_RAWIF_9
#define SDMMC_FLAG_HTO                      SDMMC_RISR_RAWIF_10
#define SDMMC_FLAG_FRUN                     SDMMC_RISR_RAWIF_11
#define SDMMC_FLAG_HLE                      SDMMC_RISR_RAWIF_12
#define SDMMC_FLAG_SBE_BCI                  SDMMC_RISR_RAWIF_13
#define SDMMC_FLAG_ACD                      SDMMC_RISR_RAWIF_14
#define SDMMC_FLAG_EBE                      SDMMC_RISR_RAWIF_15
#define SDMMC_FLAG_SDMMC0                   SDMMC_RISR_SDRAWIF_0
#define SDMMC_FLAG_SDMMC1                   SDMMC_RISR_SDRAWIF_1

#define SDMMC_MASK_FLAG_CAD                 SDMMC_FLAG_CAD    
#define SDMMC_MASK_FLAG_RE                  SDMMC_FLAG_RE     
#define SDMMC_MASK_FLAG_CD                  SDMMC_FLAG_CD     
#define SDMMC_MASK_FLAG_DTO                 SDMMC_FLAG_DTO    
#define SDMMC_MASK_FLAG_TXDR                SDMMC_FLAG_TXDR   
#define SDMMC_MASK_FLAG_RXDR                SDMMC_FLAG_RXDR   
#define SDMMC_MASK_FLAG_RCRC                SDMMC_FLAG_RCRC   
#define SDMMC_MASK_FLAG_DCRC                SDMMC_FLAG_DCRC   
#define SDMMC_MASK_FLAG_RTO                 SDMMC_FLAG_RTO    
#define SDMMC_MASK_FLAG_DRTO                SDMMC_FLAG_DRTO   
#define SDMMC_MASK_FLAG_HTO                 SDMMC_FLAG_HTO    
#define SDMMC_MASK_FLAG_FRUN                SDMMC_FLAG_FRUN   
#define SDMMC_MASK_FLAG_HLE                 SDMMC_FLAG_HLE    
#define SDMMC_MASK_FLAG_SBE_BCI             SDMMC_FLAG_SBE_BCI
#define SDMMC_MASK_FLAG_ACD                 SDMMC_FLAG_ACD    
#define SDMMC_MASK_FLAG_EBE                 SDMMC_FLAG_EBE    
#define SDMMC_MASK_FLAG_SDMMC0              SDMMC_FLAG_SDMMC0 
#define SDMMC_MASK_FLAG_SDMMC1              SDMMC_FLAG_SDMMC1 



#define SDMMC_STATIC_FLAGS                   ((uint32_t)(SDMMC_FLAG_CAD | SDMMC_FLAG_RE | SDMMC_FLAG_CD | SDMMC_FLAG_DTO |\
                                                        SDMMC_FLAG_TXDR | SDMMC_FLAG_RXDR | SDMMC_FLAG_RCRC | SDMMC_FLAG_DCRC |\
                                                        SDMMC_FLAG_RTO  | SDMMC_FLAG_DRTO | SDMMC_FLAG_HTO |\
                                                        SDMMC_FLAG_FRUN |SDMMC_FLAG_HLE | SDMMC_FLAG_SBE_BCI | SDMMC_FLAG_ACD |\
                                                        SDMMC_FLAG_EBE | SDMMC_FLAG_SDMMC0 | SDMMC_FLAG_SDMMC1))  

#define SDMMC_STATIC_CMD_FLAGS               ((uint32_t)(SDMMC_FLAG_CAD | SDMMC_FLAG_RE | SDMMC_FLAG_CD |\
                                                        SDMMC_FLAG_RCRC | SDMMC_FLAG_RTO | SDMMC_FLAG_HTO |\
                                                        SDMMC_FLAG_HLE | SDMMC_FLAG_SBE_BCI | SDMMC_FLAG_ACD))

#define SDMMC_STATIC_DATA_FLAGS              ((uint32_t)(SDMMC_FLAG_DTO | SDMMC_FLAG_TXDR | SDMMC_FLAG_RXDR | SDMMC_FLAG_DCRC |\
                                                        SDMMC_FLAG_DRTO | SDMMC_FLAG_HTO | SDMMC_FLAG_FRUN |\
                                                        SDMMC_FLAG_HLE | SDMMC_FLAG_SBE_BCI | SDMMC_FLAG_EBE))
/**
  * @}
  */

/** @defgroup SDMMC_LL_CMD_FSM_STATES Command FSM states
  * @{
  */
#define SDMMC_IDLE                (0U<< SDMMC_SR_CMDSTAT_Pos)
#define SDMMC_SEND_INIT           (1U << SDMMC_SR_CMDSTAT_Pos)
#define SDMMC_TX_CMD_START_BIT    (2U << SDMMC_SR_CMDSTAT_Pos)
#define SDMMC_TX_CMD_TX_BIT       (3U << SDMMC_SR_CMDSTAT_Pos)
#define SDMMC_TX_CMD_IDX_ARG      (4U << SDMMC_SR_CMDSTAT_Pos)
#define SDMMC_TX_CMD_CRC7         (5U << SDMMC_SR_CMDSTAT_Pos)
#define SDMMC_TX_CMD_END_BIT      (6U << SDMMC_SR_CMDSTAT_Pos)
#define SDMMC_RX_RESP_START_BIT   (7U << SDMMC_SR_CMDSTAT_Pos)
#define SDMMC_RX_RESP_IRQ_RESP    (8U << SDMMC_SR_CMDSTAT_Pos)
#define SDMMC_RX_RESP_TX_BIT      (9U  << SDMMC_SR_CMDSTAT_Pos)
#define SDMMC_RX_RESP_CMD_IDX     (10U << SDMMC_SR_CMDSTAT_Pos)
#define SDMMC_RX_RESP_DATA        (11U << SDMMC_SR_CMDSTAT_Pos)
#define SDMMC_RX_RESP_CRC7        (12U << SDMMC_SR_CMDSTAT_Pos)
#define SDMMC_RX_RESP_END_BIT     (13U << SDMMC_SR_CMDSTAT_Pos)
#define SDMMC_CMD_PATH_WAIT_NCC   (14U << SDMMC_SR_CMDSTAT_Pos)
#define SDMMC_WAIT                (15U << SDMMC_SR_CMDSTAT_Pos)

/**
  * @}
  */

/** @defgroup SDMMC_IDMA_LL_FB Fixed Burst
  * @{
  */
#define SDMMC_IDMA_FB_DIS        ((uint32_t)0x00000000U)
#define SDMMC_IDMA_FB_EN         SDMMC_BMR_FB
/**
  * @}
  */

/** @defgroup SDMMC_IDMA_LL_BURSTLEN Burst length
  * @{
  */
#define SDMMC_IDMA_BURST_LEN_1         0x00000000U                                            
#define SDMMC_IDMA_BURST_LEN_4         ((uint32_t)SDMMC_FTR_TRANSSIZE_0)                         
#define SDMMC_IDMA_BURST_LEN_8         ((uint32_t)SDMMC_FTR_TRANSSIZE_1)                         
#define SDMMC_IDMA_BURST_LEN_16        ((uint32_t)(SDMMC_FTR_TRANSSIZE_1 | SDMMC_FTR_TRANSSIZE_0))  
#define SDMMC_IDMA_BURST_LEN_32        ((uint32_t)SDMMC_FTR_TRANSSIZE_2)                         
#define SDMMC_IDMA_BURST_LEN_64        ((uint32_t)(SDMMC_FTR_TRANSSIZE_2 | SDMMC_FTR_TRANSSIZE_0))  
#define SDMMC_IDMA_BURST_LEN_128       ((uint32_t)(SDMMC_FTR_TRANSSIZE_2 | SDMMC_FTR_TRANSSIZE_1))  
#define SDMMC_IDMA_BURST_LEN_256       ((uint32_t)(SDMMC_FTR_TRANSSIZE))                         
/**
  * @}
  */

/** @defgroup SDMMC_IDMA_LL_Interrupt_sources Interrupt Sources
  * @{
  */
#define SDMMC_IDMA_IT_TI      SDMMC_IDIER_TIE
#define SDMMC_IDMA_IT_RI      SDMMC_IDIER_RIE
#define SDMMC_IDMA_IT_FBE     SDMMC_IDIER_FBEIE
#define SDMMC_IDMA_IT_DU      SDMMC_IDIER_DUIE
#define SDMMC_IDMA_IT_CES     SDMMC_IDIER_CESIE
#define SDMMC_IDMA_IT_NIS     SDMMC_IDIER_NIE
#define SDMMC_IDMA_IT_AIS     SDMMC_IDIER_AIE
/**
  * @}
  */ 

/** @defgroup SDMMC_IDMA_LL_Flags IDMA Flags
  * @{
  */
#define SDMMC_IDMA_FLAG_TI                     SDMMC_IDSR_TIF
#define SDMMC_IDMA_FLAG_RI                     SDMMC_IDSR_RIF
#define SDMMC_IDMA_FLAG_FBE                    SDMMC_IDSR_FBEIF
#define SDMMC_IDMA_FLAG_DU                     SDMMC_IDSR_DUIF
#define SDMMC_IDMA_FLAG_CES                    SDMMC_IDSR_CESIF
#define SDMMC_IDMA_FLAG_NIS                    SDMMC_IDSR_NISIF
#define SDMMC_IDMA_FLAG_AIS                    SDMMC_IDSR_AISIF

/**
  * @}
  */

/** @defgroup SDMMC_IDMA_LL_Error_Code IDMA Error Code
  * @{
  */
#define SDMMC_IDMA_ERROR_NONE                  0x00000000U
#define SDMMC_IDMA_ERROR_FBE                   0x00000001U
#define SDMMC_IDMA_ERROR_DU                    0x00000002U
#define SDMMC_IDMA_ERROR_CES                   0x00000004U
#define SDMMC_IDMA_ERROR_AIS                   0x00000008U
/**
  * @}
  */

/** @defgroup SDMMC_IDMA_FSM DMAC FSM present state
  * @{
  */
#define SDMMC_IDMA_IDLE           (0U<< SDMMC_IDSR_FSM_Pos)
#define SDMMC_IDMA_SUSPEND        (1U << SDMMC_IDSR_FSM_Pos)
#define SDMMC_IDMA_DESC_RD        (2U << SDMMC_IDSR_FSM_Pos)
#define SDMMC_IDMA_DESC_CHK       (3U << SDMMC_IDSR_FSM_Pos)
#define SDMMC_IDMA_RD_REQ_WAIT    (4U << SDMMC_IDSR_FSM_Pos)
#define SDMMC_IDMA_WR_REQ_WAIT    (5U << SDMMC_IDSR_FSM_Pos)
#define SDMMC_IDMA_RD             (6U << SDMMC_IDSR_FSM_Pos)
#define SDMMC_IDMA_WR             (7U << SDMMC_IDSR_FSM_Pos)
#define SDMMC_IDMA_DESC_CLOSE     (8U << SDMMC_IDSR_FSM_Pos)
/**
  * @}
  */
  
/** @defgroup SDMMC_IDMA_FBE_CODE Fatal Bus Error Code.
  * @{
  */
#define SDMMC_IDMA_ABORT_RX_DURING_TX       ((uint32_t)SDMMC_IDSR_FBECODE_0)
#define SDMMC_IDMA_ABORT_RX_DURING_RX       ((uint32_t)SDMMC_IDSR_FBECODE_1)
/**
  * @}
  */

/**
  * @}
  */
  
/* Exported macro ------------------------------------------------------------*/
/** @defgroup SDMMC_LL_Exported_macros SDMMC Exported Macros
  * @{
  */

/** @defgroup SDMMC_LL_Register Bits And Addresses Definitions
  * @brief SDMMC_LL registers bit address in the alias region
  * @{
  */
/* ---------------------- SDMMC registers bit mask --------------------------- */
/* --- CMD Register ---*/
/* CMD Register clear mask */
#define CMD_CLEAR_MASK           ((uint32_t)(SDMMC_CMD_CMDIDX_Msk | SDMMC_CMD_RESPEXP_Msk |\
                                             SDMMC_CMD_RESPLEN_Msk  | SDMMC_CMD_RCRCCHK_Msk |\
                                             SDMMC_CMD_DEXP_Msk  | SDMMC_CMD_WAITTC_Msk |\
                                             SDMMC_CMD_STARTCMD_Msk | SDMMC_CMD_SENDINIT_Msk |\
                                             SDMMC_CMD_UPDCK_Msk | SDMMC_CMD_CNUM_Msk))

/* SDMMC Initialization Frequency (400KHz max) */
#define SDMMC_INIT_CLK_DIV     (SystemCoreClock/(((RCC->CFGR3 & RCC_CFGR3_SDMMCPRE) >> RCC_CFGR3_SDMMCPRE_Pos)  + 1)/(400000<<1))   /* SystemCoreClock/ SDMMC_PRE/ (SDMMC_INIT_CLK_DIV * 2) < 400KHz */

/* SDMMC Data Transfer Frequency (25MHz max) */
#define SDMMC_TRANSFER_CLK_DIV ((uint8_t)0x5)
/**
  * @}
  */

/** @defgroup SDMMC_LL_Interrupt_Clock Interrupt And Clock Configuration
 *  @brief macros to handle interrupts and specific clock configurations
 * @{
 */
 
/**
  * @brief  Enable the SDMMC device.
  * @param  __INSTANCE__: SDMMC Instance
  * @param  __CARDNUM__: Card Number
  *          This parameter can be one or a combination of the following values:
  *            @arg SDMMC_CARD_Num_0 Card number 0
  *            @arg SDMMC_CARD_Num_1 Card number 1
  * @retval None
  */
#define __SDMMC_ENABLE(__INSTANCE__, __CARDNUM__)  SET_BIT((__INSTANCE__)->CER, (SDMMC_CER_CKEN_0 << __CARDNUM__))

/**
  * @brief  Disable the SDMMC device.
  * @param  __INSTANCE__: SDMMC Instance
  * @param  __CARDNUM__: Card Number
  *          This parameter can be one or a combination of the following values:
  *            @arg SDMMC_CARD_Num_0 Card number 0
  *            @arg SDMMC_CARD_Num_1 Card number 1
  * @retval None
  */
#define __SDMMC_DISABLE(__INSTANCE__, __CARDNUM__)  CLEAR_BIT((__INSTANCE__)->CER, (SDMMC_CER_CKEN_0 << __CARDNUM__))
/**
  * @brief  Enable the SDMMC DMA transfer.
  * @param  __INSTANCE__: SDMMC Instance  
  * @retval None
  */
#define __SDMMC_DMA_ENABLE(__INSTANCE__)  SET_BIT((__INSTANCE__)->CR, SDMMC_CR_DMACEN)

/**
  * @brief  Disable the SDMMC DMA transfer.
  * @param  __INSTANCE__: SDMMC Instance   
  * @retval None
  */
#define __SDMMC_DMA_DISABLE(__INSTANCE__)  CLEAR_BIT((__INSTANCE__)->CR, SDMMC_CR_DMACEN)

/**
  * @brief  Enable the SDMMC auto send stop command.
  * @param  __INSTANCE__: SDMMC Instance  
  * @retval None
  */
#define __SDMMC_AUTO_STOP_CMD_ENABLE(__INSTANCE__)  SET_BIT((__INSTANCE__)->CMD, SDMMC_CMD_AUTOSTOP)

/**
  * @brief  Disable the SDMMC auto send stop command.
  * @param  __INSTANCE__: SDMMC Instance  
  * @retval None
  */
#define __SDMMC_AUTO_STOP_CMD_DISABLE(__INSTANCE__)  CLEAR_BIT((__INSTANCE__)->CMD, SDMMC_CMD_AUTOSTOP)

/**
  * @brief  Whether AutoStop is enable.
  * @param  __INSTANCE__: SDMMC Instance   
  * @retval State of bit (1 or 0).
  */
#define __SDMMC_IS_ENABLE_AUTO_STOP(__INSTANCE__)  (((__INSTANCE__)->CMD & SDMMC_CMD_AUTOSTOP) == SDMMC_CMD_AUTOSTOP)

/**
  * @brief  Whether card is busy.
  * @param  __INSTANCE__: SDMMC Instance   
  * @retval State of bit (1 or 0).
  */
#define __SDMMC_IS_CARD_BUSY(__INSTANCE__)  (((__INSTANCE__)->SR & SDMMC_SR_DBUSY) == SDMMC_SR_DBUSY)

/**
  * @brief  Whether FIFO is empty.
  * @param  __INSTANCE__: SDMMC Instance   
  * @retval State of bit (1 or 0).
  */
#define __SDMMC_IS_FIFO_EMPTY(__INSTANCE__)  (((__INSTANCE__)->SR & SDMMC_SR_FE) == SDMMC_SR_FE)

/**
  * @brief  Whether FIFO is full.
  * @param  __INSTANCE__: SDMMC Instance   
  * @retval State of bit (1 or 0).
  */
#define __SDMMC_IS_FIFO_FULL(__INSTANCE__)  (((__INSTANCE__)->SR & SDMMC_SR_FF) == SDMMC_SR_FF)

/**
  * @brief  Enable SDMMC global interrupt.
  * @param  __INSTANCE__: SDMMC Instance   
  * @retval None
  */
#define __SDMMC_ENABLE_GLOBAL_IT(__INSTANCE__)  SET_BIT((__INSTANCE__)->CR, SDMMC_CR_IE)

/**
  * @brief  Disable SDMMC global interrupt.
  * @param  __INSTANCE__: SDMMC Instance   
  * @retval None
  */
#define __SDMMC_DISABLE_GLOBAL_IT(__INSTANCE__)  CLEAR_BIT((__INSTANCE__)->CR, SDMMC_CR_IE)

/**
  * @brief  Enable the SDMMC device interrupt.
  * @param  __INSTANCE__ : Pointer to SDMMC register base  
  * @param  __INTERRUPT__ : specifies the SDMMC interrupt sources to be enabled.
  *         This parameter can be one or a combination of the following values:
  *            @arg SDMMC_IT_CAD     Card detect interrupt
  *            @arg SDMMC_IT_RE      Response error interrupt
  *            @arg SDMMC_IT_CD      Command completion interrupt
  *            @arg SDMMC_IT_DTO     Data transfer completion interrupt
  *            @arg SDMMC_IT_TXDR    Transmit FIFO request interrupt
  *            @arg SDMMC_IT_RXDR    Received FIFO request interrupt
  *            @arg SDMMC_IT_RCRC    Command response CRC check error interrupt
  *            @arg SDMMC_IT_DCRC    Data CRC check error interrupt
  *            @arg SDMMC_IT_RTO     Command response timeout interrupt
  *            @arg SDMMC_IT_DRTO    Data timeout interrupt
  *            @arg SDMMC_IT_HTO     Host timeout interrupt
  *            @arg SDMMC_IT_FRUN    FIFO underrun interrupt
  *            @arg SDMMC_IT_HLE     Hardware lock write interrupt
  *            @arg SDMMC_IT_SBE_BCI Start bit error interrupt/Busy Clear Interrupt
  *            @arg SDMMC_IT_ACD     Automatic command completion interrupt
  *            @arg SDMMC_IT_EBE     End-bit error (read)/Write no CRC
  *            @arg SDMMC_IT_SDMMC0  Detect SDMMC card 0 interrupt
  *            @arg SDMMC_IT_SDMMC1  Detect SDMMC card 1 interrupt
  * @retval None
  */
#define __SDMMC_ENABLE_IT(__INSTANCE__, __INTERRUPT__)  ((__INSTANCE__)->IMR |= (__INTERRUPT__))

/**
  * @brief  Disable the SDMMC device interrupt.
  * @param  __INSTANCE__ : Pointer to SDMMC register base   
  * @param  __INTERRUPT__ : specifies the SDMMC interrupt sources to be disabled.
  *          This parameter can be one or a combination of the following values:
  *            @arg SDMMC_IT_CAD     Card detect interrupt
  *            @arg SDMMC_IT_RE      Response error interrupt
  *            @arg SDMMC_IT_CD      Command completion interrupt
  *            @arg SDMMC_IT_DTO     Data transfer completion interrupt
  *            @arg SDMMC_IT_TXDR    Transmit FIFO request interrupt
  *            @arg SDMMC_IT_RXDR    Received FIFO request interrupt
  *            @arg SDMMC_IT_RCRC    Command response CRC check error interrupt
  *            @arg SDMMC_IT_DCRC    Data CRC check error interrupt
  *            @arg SDMMC_IT_RTO     Command response timeout interrupt
  *            @arg SDMMC_IT_DRTO    Data timeout interrupt
  *            @arg SDMMC_IT_HTO     Host timeout interrupt
  *            @arg SDMMC_IT_FRUN    FIFO underrun interrupt
  *            @arg SDMMC_IT_HLE     Hardware lock write interrupt
  *            @arg SDMMC_IT_SBE_BCI Start bit error interrupt/Busy Clear Interrupt
  *            @arg SDMMC_IT_ACD     Automatic command completion interrupt
  *            @arg SDMMC_IT_EBE     End-bit error (read)/Write no CRC
  *            @arg SDMMC_IT_SDMMC0  Detect SDMMC card 0 interrupt
  *            @arg SDMMC_IT_SDMMC1  Detect SDMMC card 1 interrupt
  * @retval None
  */
#define __SDMMC_DISABLE_IT(__INSTANCE__, __INTERRUPT__)  ((__INSTANCE__)->IMR &= ~(__INTERRUPT__))

/**
  * @brief  Checks whether the specified SDMMC flag is set or not. 
  * @param  __INSTANCE__ : Pointer to SDMMC register base   
  * @param  __FLAG__: specifies the flag to check. 
  *          This parameter can be one of the following values:
  *            @arg SDMMC_FLAG_CAD     Card detect interrupt
  *            @arg SDMMC_FLAG_RE      Response error interrupt
  *            @arg SDMMC_FLAG_CD      Command completion interrupt
  *            @arg SDMMC_FLAG_DTO     Data transfer completion interrupt
  *            @arg SDMMC_FLAG_TXDR    Transmit FIFO request interrupt
  *            @arg SDMMC_FLAG_RXDR    Received FIFO request interrupt
  *            @arg SDMMC_FLAG_RCRC    Command response CRC check error interrupt
  *            @arg SDMMC_FLAG_DCRC    Data CRC check error interrupt
  *            @arg SDMMC_FLAG_RTO     Command response timeout interrupt
  *            @arg SDMMC_FLAG_DRTO    Data timeout interrupt
  *            @arg SDMMC_FLAG_HTO     Host timeout interrupt
  *            @arg SDMMC_FLAG_FRUN    FIFO underrun interrupt
  *            @arg SDMMC_FLAG_HLE     Hardware lock write interrupt
  *            @arg SDMMC_FLAG_SBE_BCI Start bit error interrupt/Busy Clear Interrupt
  *            @arg SDMMC_FLAG_ACD     Automatic command completion interrupt
  *            @arg SDMMC_FLAG_EBE     End-bit error (read)/Write no CRC
  *            @arg SDMMC_FLAG_SDMMC0  Detect SDMMC card 0 interrupt
  *            @arg SDMMC_FLAG_SDMMC1  Detect SDMMC card 1 interrupt
  * @retval The new state of SDMMC_FLAG (SET or RESET).
  */
#define __SDMMC_GET_FLAG(__INSTANCE__, __FLAG__)  (((__INSTANCE__)->RISR &(__FLAG__)) != 0U)

/**
  * @brief  Checks whether the specified SDMMC masked flag is set or not. 
  * @param  __INSTANCE__ : Pointer to SDMMC register base   
  * @param  __FLAG__: specifies the flag to check. 
  *          This parameter can be one of the following values:
  *            @arg SDMMC_MASK_FLAG_CAD     Card detect interrupt
  *            @arg SDMMC_MASK_FLAG_RE      Response error interrupt
  *            @arg SDMMC_MASK_FLAG_CD      Command completion interrupt
  *            @arg SDMMC_MASK_FLAG_DTO     Data transfer completion interrupt
  *            @arg SDMMC_MASK_FLAG_TXDR    Transmit FIFO request interrupt
  *            @arg SDMMC_MASK_FLAG_RXDR    Received FIFO request interrupt
  *            @arg SDMMC_MASK_FLAG_RCRC    Command response CRC check error interrupt
  *            @arg SDMMC_MASK_FLAG_DCRC    Data CRC check error interrupt
  *            @arg SDMMC_MASK_FLAG_RTO     Command response timeout interrupt
  *            @arg SDMMC_MASK_FLAG_DRTO    Data timeout interrupt
  *            @arg SDMMC_MASK_FLAG_HTO     Host timeout interrupt
  *            @arg SDMMC_MASK_FLAG_FRUN    FIFO underrun interrupt
  *            @arg SDMMC_MASK_FLAG_HLE     Hardware lock write interrupt
  *            @arg SDMMC_MASK_FLAG_SBE_BCI Start bit error interrupt/Busy Clear Interrupt
  *            @arg SDMMC_MASK_FLAG_ACD     Automatic command completion interrupt
  *            @arg SDMMC_MASK_FLAG_EBE     End-bit error (read)/Write no CRC
  *            @arg SDMMC_MASK_FLAG_SDMMC0  Detect SDMMC card 0 interrupt
  *            @arg SDMMC_MASK_FLAG_SDMMC1  Detect SDMMC card 1 interrupt
  * @retval The new state of SDMMC_FLAG (SET or RESET).
  */
#define __SDMMC_GET_MASK_FLAG(__INSTANCE__, __FLAG__)  (((__INSTANCE__)->MISR &(__FLAG__)) != 0U)

/**
  * @brief  Clears the SDMMC specified flags.
  * @param  __INSTANCE__ : Pointer to SDMMC register base  
  * @param  __FLAG__: specifies the flag to clear.  
  *          This parameter can be one or a combination of the following values:
  *            @arg SDMMC_FLAG_CAD     Card detect interrupt
  *            @arg SDMMC_FLAG_RE      Response error interrupt
  *            @arg SDMMC_FLAG_CD      Command completion interrupt
  *            @arg SDMMC_FLAG_DTO     Data transfer completion interrupt
  *            @arg SDMMC_FLAG_TXDR    Transmit FIFO request interrupt
  *            @arg SDMMC_FLAG_RXDR    Received FIFO request interrupt
  *            @arg SDMMC_FLAG_RCRC    Command response CRC check error interrupt
  *            @arg SDMMC_FLAG_DCRC    Data CRC check error interrupt
  *            @arg SDMMC_FLAG_RTO     Command response timeout interrupt
  *            @arg SDMMC_FLAG_DRTO    Data timeout interrupt
  *            @arg SDMMC_FLAG_HTO     Host timeout interrupt
  *            @arg SDMMC_FLAG_FRUN    FIFO underrun interrupt
  *            @arg SDMMC_FLAG_HLE     Hardware lock write interrupt
  *            @arg SDMMC_FLAG_SBE_BCI Start bit error interrupt/Busy Clear Interrupt
  *            @arg SDMMC_FLAG_ACD     Automatic command completion interrupt
  *            @arg SDMMC_FLAG_EBE     End-bit error (read)/Write no CRC
  *            @arg SDMMC_FLAG_SDMMC0  Detect SDMMC card 0 interrupt
  *            @arg SDMMC_FLAG_SDMMC1  Detect SDMMC card 1 interrupt
  * @retval None
  */
#define __SDMMC_CLEAR_FLAG(__INSTANCE__, __FLAG__)  ((__INSTANCE__)->RISR = (__FLAG__))
  
/**
  * @brief  Enables the SDMMC card to suspend queues.
  * @retval None
  */    
#define __SDMMC_PEND_QUEUSE(__INSTANCE__)         SET_BIT((__INSTANCE__)->CR, SDMMC_CR_ABORTRD)

/**
  * @brief  Send automatic IRQ response.
  * @retval None
  */    
#define __SDMMC_SEND_IRQ(__INSTANCE__)            SET_BIT((__INSTANCE__)->CR, SDMMC_CR_IRQRESP)

/**
  * @brief  Send read wait to SDMMC card
  * @retval None
  */    
#define __SDMMC_SEND_READ_WAIT(__INSTANCE__)      SET_BIT((__INSTANCE__)->CR, SDMMC_CR_RDWAIT)

/**
  * @brief  Reset DMA
  * @retval None
  */    
#define __SDMMC_DMA_RESET(__INSTANCE__)      SET_BIT((__INSTANCE__)->CR, SDMMC_CR_DMARST)

/**
  * @brief  Reset FIFO
  * @retval None
  */    
#define __SDMMC_FIFO_RESET(__INSTANCE__)      SET_BIT((__INSTANCE__)->CR, SDMMC_CR_FRST)

/**
  * @brief  Reset SDMMC controller
  * @retval None
  */    
#define __SDMMC_RESET(__INSTANCE__)      SET_BIT((__INSTANCE__)->CR, SDMMC_CR_RST)

/**
  * @brief  Send CCSD to CE-ATA.
  * @retval None
  */    
#define __SDMMC_CEATA_SEND_CCSD(__INSTANCE__)    SET_BIT((__INSTANCE__)->CR, SDMMC_CR_CCSD)
  
/**
  * @brief  Automatically send STOP after sending CCSD to CE-ATA.
  * @retval None
  */    
#define __SDMMC_CEATA_SEND_STOP(__INSTANCE__)    SET_BIT((__INSTANCE__)->CR, SDMMC_CR_AUTOSTOP)

/**
  * @brief  Enable the CE-ATA interrupt.
  * @retval None
  */    
#define __SDMMC_CEATA_ENABLE_IT(__INSTANCE__)    SET_BIT((__INSTANCE__)->CMD, SDMMC_CMD_CCSEXP)

/**
  * @brief  Disable the CE-ATA interrupt.
  * @retval None
  */  
#define __SDMMC_CEATA_DISABLE_IT(__INSTANCE__)   CLEAR_BIT((__INSTANCE__)->CMD, SDMMC_CMD_CCSEXP)

/**
  * @brief  Enable send CE-ATA command (CMD61).
  * @retval None
  */  
#define __SDMMC_CEATA_SENDCMD_ENABLE(__INSTANCE__)   SET_BIT((__INSTANCE__)->CMD, SDMMC_CMD_STARTCMD)

/**
  * @brief  Disable send CE-ATA command (CMD61).
  * @retval None
  */  
#define __SDMMC_CEATA_SENDCMD_DISABLE(__INSTANCE__)   CLEAR_BIT((__INSTANCE__)->CMD, SDMMC_CMD_STARTCMD)

/**
  * @brief  CMD and DATA sent to card bypassing HOLD Register
  * @retval None
  */  
#define __SDMMC_HOLDREG_BYPASS_ENABLE(__INSTANCE__)   CLEAR_BIT((__INSTANCE__)->CMD, SDMMC_CMD_UHREG)

/**
  * @brief  CMD and DATA sent to card through the HOLD Register
  * @retval None
  */  
#define __SDMMC_HOLDREG_BYPASS_DISABLE(__INSTANCE__)   SET_BIT((__INSTANCE__)->CMD, SDMMC_CMD_UHREG)

/**
  * @brief Host is performing read access (RW_REG or RW_BLK) towards CE-ATA device.
  * @retval None
  */  
#define __SDMMC_READ_CEATA_ENABLE(__INSTANCE__)   SET_BIT((__INSTANCE__)->CMD, SDMMC_CMD_RDCEATA)

/**
  * @brief Host is not performing read access (RW_REG or RW_BLK) towards CE-ATA device
  * @retval None
  */  
#define __SDMMC_READ_CEATA_DISABLE(__INSTANCE__)   CLEAR_BIT((__INSTANCE__)->CMD, SDMMC_CMD_RDCEATA)

/**
  * @brief Stop or abort command intended to stop current data transfer in progress.
  * @retval None
  */  
#define __SDMMC_STOP_ABORT_ENABLE(__INSTANCE__)   SET_BIT((__INSTANCE__)->CMD, SDMMC_CMD_STOPABORTCMD)

/**
  * @brief Neither stop nor abort command to stop current data transfer in progress.
  * @retval None
  */  
#define __SDMMC_STOP_ABORT_DISABLE(__INSTANCE__)   CLEAR_BIT((__INSTANCE__)->CMD, SDMMC_CMD_STOPABORTCMD)


/**
  * @brief  Checks whether the DMA request signal state is set or not. 
  * @retval SET or RESET.
  */
#define __SDMMC_GET_DMA_REQ(__INSTANCE__)  (((__INSTANCE__)->SR &(SDMMC_SR_DMAREQ)) != 0U)


/**
  * @brief  Checks whether the DMA acknowledge signal state is set or not. 
  * @retval SET or RESET.
  */
#define __SDMMC_GET_DMA_ACK(__INSTANCE__)  (((__INSTANCE__)->SR &(SDMMC_SR_DMAACK)) != 0U)

/**
  * @brief  Checks whether the Data transmit or receive state-machine is busy or not. 
  * @retval SET or RESET.
  */
#define __SDMMC_DATA_MC_IS_BUSY(__INSTANCE__)  (((__INSTANCE__)->SR &(SDMMC_SR_DSMC)) != 0U)

/**
  * @brief  Checks whether the card is present or not. 
  * @retval SET or RESET.
  */
#define __SDMMC_CARD_IS_PRESENT(__INSTANCE__)  (((__INSTANCE__)->SR &(SDMMC_SR_D3STAT)) != 0U)

/**
  * @brief  Get Command FSM states. 
  * @param  __INSTANCE__ : Pointer to SDMMC register base
  * @retval Command FSM states.
  * This parameter can be one of the following values:
  *            @arg SDMMC_IDLE                Idle
  *            @arg SDMMC_SEND_INIT           Send init sequence
  *            @arg SDMMC_TX_CMD_START_BIT    Tx cmd start bit
  *            @arg SDMMC_TX_CMD_TX_BIT       Tx cmd tx bit
  *            @arg SDMMC_TX_CMD_IDX_ARG      Tx cmd index + arg
  *            @arg SDMMC_TX_CMD_CRC7         Tx cmd crc7
  *            @arg SDMMC_TX_CMD_END_BIT      Tx cmd end bit
  *            @arg SDMMC_RX_RESP_START_BITRx resp start bit
  *            @arg SDMMC_RX_RESP_IRQ_RESP    Rx resp IRQ response
  *            @arg SDMMC_RX_RESP_TX_BIT      Rx resp tx bit
  *            @arg SDMMC_RX_RESP_CMD_IDX     Rx resp cmd idx
  *            @arg SDMMC_RX_RESP_DATA        Rx resp data
  *            @arg SDMMC_RX_RESP_CRC7        Rx resp crc7
  *            @arg SDMMC_RX_RESP_END_BIT     Rx resp end bit
  *            @arg SDMMC_CMD_PATH_WAIT_NCC   Cmd path wait NCC
  *            @arg SDMMC_WAIT                Wait; CMD-to-response turnaround
  */
#define __SDMMC_GET_CMD_STATE(__INSTANCE__)  ((__INSTANCE__)->SR &(SDMMC_SR_CMDSTAT))

/**
  * @brief  Checks whether FIFO reached Transmit watermark level or not. 
  * @retval SET or RESET.
  */
#define __SDMMC_IS_TX_WM(__INSTANCE__)  (((__INSTANCE__)->SR &(SDMMC_SR_FTXWM)) != 0U)

/**
  * @brief  Checks whether FIFO reached Receive watermark level or not. 
  * @retval SET or RESET.
  */
#define __SDMMC_IS_RX_WM(__INSTANCE__)  (((__INSTANCE__)->SR &(SDMMC_SR_FRXWM)) != 0U)

/**
  * @brief  Get value on card_detect_n input ports 
  * @param  __INSTANCE__ : Pointer to SDMMC register base
  * @param  __CARDNUM__ : Card number
  *         This parameter can be one of the following values:
  *            @arg SDMMC_CARD_Num_0   Card number 0
  *            @arg SDMMC_CARD_Num_1   Card number 1
  * @retval value on card_detect_n input ports.
  */
#define __SDMMC_GET_CARD_DETECT_N(__INSTANCE__, __CARDNUM__)  (((__INSTANCE__)->CDR &(__CARDNUM__)) << __CARDNUM__)

/**
  * @brief  Get Number of bytes transferred by CIU unit to card.
  * @param  __INSTANCE__ : Pointer to SDMMC register base
  * @retval Number of bytes transferred by CIU unit to card.
  */
#define __SDMMC_GET_TRANS_CARD_BYTE_COUNT(__INSTANCE__)  ((__INSTANCE__)->TCBCNTR)

/**
  * @brief  Get Number of bytes transferred between Host/DMA memory and BIU FIFO.
  * @param  __INSTANCE__ : Pointer to SDMMC register base
  * @retval Number of bytes transferred between Host/DMA memory and BIU FIFO.
  */
#define __SDMMC_GET_TRANS_FIFO_BYTE_COUNT(__INSTANCE__)  ((__INSTANCE__)->TBBCNTR)


/**
  * @brief  Set Number of host clocks (clk) used by debounce filter logic
  * @param  __INSTANCE__ : Pointer to SDMMC register base
  * @param  __DCNT__ : Number of host clocks (clk) used by debounce filter logic
  * @retval None.
  */
#define __SDMMC_SET_DEBOUNCE_COUNT(__INSTANCE__, __DCNT__)  MODIFY_REG((__INSTANCE__)->DCR, SDMMC_DCR_DCNT, __DCNT__)

/**
  * @brief  Enable card reset.
  * @param  __INSTANCE__ : Pointer to SDMMC register base
  * @param  __CARDNUM__ : Card number
  *         This parameter can be one of the following values:
  *            @arg SDMMC_CARD_Num_0   Card number 0
  *            @arg SDMMC_CARD_Num_1   Card number 1
  * @retval None
  */
#define __SDMMC_CARD_RESET_ENABLE(__INSTANCE__, __CARDNUM__)  SET_BIT((__INSTANCE__)->RSTR, (SDMMC_RSTR_CRST_0 << __CARDNUM__))

/**
  * @brief  Disable card reset.
  * @param  __INSTANCE__ : Pointer to SDMMC register base
  * @param  __CARDNUM__ : Card number
  *         This parameter can be one of the following values:
  *            @arg SDMMC_CARD_Num_0   Card number 0
  *            @arg SDMMC_CARD_Num_1   Card number 1
  * @retval None
  */
#define __SDMMC_CARD_RESET_DISABLE(__INSTANCE__, __CARDNUM__)  CLEAR_BIT((__INSTANCE__)->RSTR, (SDMMC_RSTR_CRST_0 << __CARDNUM__))

/**
  * @brief  Set Card Threshold size
  * @param  __INSTANCE__ : Pointer to SDMMC register base
  * @param  __THR__ : Card Threshold size
  * @retval None.
  */
#define __SDMMC_SET_CARD_THR(__INSTANCE__, __THR__)  MODIFY_REG((__INSTANCE__)->CTCR, SDMMC_CTCR_CTHR, (__THR__) << SDMMC_CTCR_CTHR_Pos)

/**
  * @brief Enable Busy Clear Interrupt.
  * @retval None
  */  
#define __SDMMC_BSYCLRINT_ENABLE(__INSTANCE__)   SET_BIT((__INSTANCE__)->CTCR, SDMMC_CTCR_BCIE)

/**
  * @brief Disable Busy Clear Interrupt.
  * @retval None
  */  
#define __SDMMC_BSYCLRINT_DISABLE(__INSTANCE__)   CLEAR_BIT((__INSTANCE__)->CTCR, SDMMC_CTCR_BCIE)

/**
  * @brief Enable Card Read Threshold.
  * @retval None
  */  
#define __SDMMC_CARD_READ_THR_ENABLE(__INSTANCE__)   SET_BIT((__INSTANCE__)->CTCR, SDMMC_CTCR_CRTHREN)

/**
  * @brief Disable Card Read Threshold.
  * @retval None
  */  
#define __SDMMC_CARD_READ_THR_DISABLE(__INSTANCE__)   CLEAR_BIT((__INSTANCE__)->CTCR, SDMMC_CTCR_CRTHREN)

/**
  * @brief  Enable IDMA.
  * @retval None
  */  
#define __SDMMC_IDMA_ENABLE(__INSTANCE__) SET_BIT((__INSTANCE__)->BMR, SDMMC_BMR_DE)

/**
  * @brief  Disable IDMA.
  * @retval None
  */  
#define __SDMMC_IDMA_DISABLE(__INSTANCE__) CLEAR_BIT((__INSTANCE__)->BMR, SDMMC_BMR_DE)

/**
  * @brief  Enable the SDMMC IDMA interrupt.
  * @param  __INSTANCE__ : Pointer to SDMMC register base  
  * @param  __INTERRUPT__ : specifies the SDMMC IDMA interrupt sources to be enabled.
  *         This parameter can be one or a combination of the following values:
  *            @arg SDMMC_IDMA_IT_TI    Transmit Interrupt Enable
  *            @arg SDMMC_IDMA_IT_RI    Receive Interrupt Enable
  *            @arg SDMMC_IDMA_IT_FBE   Fatal Bus Error Enable
  *            @arg SDMMC_IDMA_IT_DU    Descriptor Unavailable Interrupt
  *            @arg SDMMC_IDMA_IT_CES   Card Error summary Interrupt Enable
  *            @arg SDMMC_IDMA_IT_NIS   Normal Interrupt Summary Enable
  *            @arg SDMMC_IDMA_IT_AIS   Abnormal Interrupt Summary Enable
  * @retval None
  */
#define __SDMMC_IDMA_ENABLE_IT(__INSTANCE__, __INTERRUPT__)  ((__INSTANCE__)->IDIER |= (__INTERRUPT__))

/**
  * @brief  Disable the SDMMC IDMA interrupt.
  * @param  __INSTANCE__ : Pointer to SDMMC register base  
  * @param  __INTERRUPT__ : specifies the SDMMC IDMA interrupt sources to be enabled.
  *         This parameter can be one or a combination of the following values:
  *            @arg SDMMC_IDMA_IT_TI    Transmit Interrupt Enable
  *            @arg SDMMC_IDMA_IT_RI    Receive Interrupt Enable
  *            @arg SDMMC_IDMA_IT_FBE   Fatal Bus Error Enable
  *            @arg SDMMC_IDMA_IT_DU    Descriptor Unavailable Interrupt
  *            @arg SDMMC_IDMA_IT_CES   Card Error summary Interrupt Enable
  *            @arg SDMMC_IDMA_IT_NIS   Normal Interrupt Summary Enable
  *            @arg SDMMC_IDMA_IT_AIS   Abnormal Interrupt Summary Enable
  * @retval None
  */
#define __SDMMC_IDMA_DISABLE_IT(__INSTANCE__, __INTERRUPT__)  ((__INSTANCE__)->IDIER &= ~(__INTERRUPT__))

/**
  * @brief  Check if interrupt of SDMMC IDMA is enabled.
  * @param  __INSTANCE__ : Pointer to SDMMC register base  
  * @param  __INTERRUPT__ : specifies the SDMMC IDMA interrupt sources to be checked.
  *         This parameter can be one or a combination of the following values:
  *            @arg SDMMC_IDMA_IT_TI    Transmit Interrupt Enable
  *            @arg SDMMC_IDMA_IT_RI    Receive Interrupt Enable
  *            @arg SDMMC_IDMA_IT_FBE   Fatal Bus Error Enable
  *            @arg SDMMC_IDMA_IT_DU    Descriptor Unavailable Interrupt
  *            @arg SDMMC_IDMA_IT_CES   Card Error summary Interrupt Enable
  *            @arg SDMMC_IDMA_IT_NIS   Normal Interrupt Summary Enable
  *            @arg SDMMC_IDMA_IT_AIS   Abnormal Interrupt Summary Enable
  * @retval None
  */
#define __SDMMC_IDMA_IT_IS_ENABLED(__INSTANCE__, __INTERRUPT__)  (READ_BIT((__INSTANCE__)->IDIER, (__INTERRUPT__)) == (__INTERRUPT__))

/**
  * @brief  Checks whether the specified SDMMC IDMA flag is set or not. 
  * @param  __INSTANCE__ : Pointer to SDMMC register base   
  * @param  __FLAG__: specifies the flag to check. 
  *          This parameter can be one of the following values:
  *            @arg SDMMC_IDMA_FLAG_TI   Transmit Interrupt
  *            @arg SDMMC_IDMA_FLAG_RI   Receive Interrupt
  *            @arg SDMMC_IDMA_FLAG_FBE  Fatal Bus Error Interrupt
  *            @arg SDMMC_IDMA_FLAG_DU   Descriptor Unavailable Interrupt
  *            @arg SDMMC_IDMA_FLAG_CES  Card Error Summary
  *            @arg SDMMC_IDMA_FLAG_NIS  Normal Interrupt Summary
  *            @arg SDMMC_IDMA_FLAG_AIS  Abnormal Interrupt Summary
  * @retval The new state of SDMMC_FLAG (SET or RESET).
  */
#define __SDMMC_IDMA_GET_FLAG(__INSTANCE__, __FLAG__)  (((__INSTANCE__)->IDSR &(__FLAG__)) != 0U)

/**
  * @brief  Clears the SDMMC IDMA specified flags.
  * @param  __INSTANCE__ : Pointer to SDMMC register base  
  * @param  __FLAG__: specifies the flag to clear.  
  *          This parameter can be one or a combination of the following values:
  *            @arg SDMMC_IDMA_FLAG_TI   Transmit Interrupt
  *            @arg SDMMC_IDMA_FLAG_RI   Receive Interrupt
  *            @arg SDMMC_IDMA_FLAG_FBE  Fatal Bus Error Interrupt
  *            @arg SDMMC_IDMA_FLAG_DU   Descriptor Unavailable Interrupt
  *            @arg SDMMC_IDMA_FLAG_CES  Card Error Summary
  *            @arg SDMMC_IDMA_FLAG_NIS  Normal Interrupt Summary
  *            @arg SDMMC_IDMA_FLAG_AIS  Abnormal Interrupt Summary
  * @retval None
  */
#define __SDMMC_IDMA_CLEAR_FLAG(__INSTANCE__, __FLAG__)  ((__INSTANCE__)->IDSR = (__FLAG__))

/**
  * @brief  Get IDMA Programmable Burst Length.
  * @param  __INSTANCE__ : Pointer to SDMMC register base   
  * @retval Programmable Burst Length.
  */
#define __SDMMC_IDMA_GET_PBL(__INSTANCE__)  ((__INSTANCE__)->BMR & SDMMC_BMR_PBL)

/**
  * @brief  Software Reset. When set, the DMA Controller resets all its internal registers.
  * @param  __INSTANCE__ : Pointer to SDMMC register base   
  * @retval None
  */
#define __SDMMC_IDMA_RESET(__INSTANCE__)  SET_BIT((__INSTANCE__)->BMR, SDMMC_BMR_SWR)

/**
  * @brief  IDMA Poll Demand.
  * @param  __INSTANCE__ : Pointer to SDMMC register base   
  * @retval None
  */
#define __SDMMC_IDMA_POLL_DEMAND(__INSTANCE__)  ((__INSTANCE__)->PDR = 0xFF)

/**
  * @brief  Get DMAC FSM present state.
  * @param  __INSTANCE__ : Pointer to SDMMC register base   
  * @retval DMAC FSM present state.
  *         This parameter can be one or a combination of the following values:
  *            @arg SDMMC_IDMA_IDLE          DMA_IDLE
  *            @arg SDMMC_IDMA_SUSPEND       DMA_SUSPEND
  *            @arg SDMMC_IDMA_DESC_RD       DESC_RD
  *            @arg SDMMC_IDMA_DESC_CHK      DESC_CHK
  *            @arg SDMMC_IDMA_RD_REQ_WAIT   DMA_RD_REQ_WAIT
  *            @arg SDMMC_IDMA_WR_REQ_WAIT   DMA_WR_REQ_WAIT
  *            @arg SDMMC_IDMA_RD            DMA_RD
  *            @arg SDMMC_IDMA_WR            DMA_WR
  *            @arg SDMMC_IDMA_DESC_CLOSE    DESC_CLOSE
  */
#define __SDMMC_IDMA_GET_FSM(__INSTANCE__)  ((__INSTANCE__)->IDSR &(SDMMC_IDSR_FSM))

/**
  * @brief  Get DMAC Fatal Bus Error Code.
  * @param  __INSTANCE__ : Pointer to SDMMC register base   
  * @retval DMAC FSM present state.
  *         This parameter can be one or a combination of the following values:
  *            @arg SDMMC_IDMA_ABORT_RX_DURING_TX Host Abort received during transmission
  *            @arg SDMMC_IDMA_ABORT_RX_DURING_RX Host Abort received during reception
  */
#define __SDMMC_IDMA_GET_FBE_CODE(__INSTANCE__)  ((__INSTANCE__)->IDSR &(SDMMC_IDSR_FBECODE))

/**
  * @brief  Get start address of the current descriptor.
  * @param  __INSTANCE__ : Pointer to SDMMC register base   
  * @retval start address of the current descriptor.
  */
#define __SDMMC_IDMA_GET_DES_ADDR(__INSTANCE__)  ((__INSTANCE__)->DAR)

/**
  * @brief  Get the current Data Buffer Address.
  * @param  __INSTANCE__ : Pointer to SDMMC register base   
  * @retval the current Data Buffer Address.
  */
#define __SDMMC_IDMA_GET_BUF_ADDR(__INSTANCE__)  ((__INSTANCE__)->BAR)


/**
  * @}
  */
   
/**
  * @}
  */

/* Exported functions --------------------------------------------------------*/
/** @addtogroup SDMMC_LL_Exported_Functions
  * @{
  */
  
/* Initialization/de-initialization functions  **********************************/
/** @addtogroup HAL_SDMMC_LL_Group1
  * @{
  */
HAL_StatusTypeDef SDMMC_Init(SDMMC_TypeDef *SDMMCx, SDMMC_InitTypeDef Init);
void SDMMC_ClockEnable(SDMMC_TypeDef *SDMMCx, uint32_t CardNum);
void SDMMC_ClockDisable(SDMMC_TypeDef *SDMMCx, uint32_t CardNum);
void SDMMC_SetClock(SDMMC_TypeDef *SDMMCx, uint32_t CardNum, uint32_t SDMMC_ClkDiv);
/**
  * @}
  */
  
/* I/O operation functions  *****************************************************/
/** @addtogroup HAL_SDMMC_LL_Group2
  * @{
  */
uint32_t SDMMC_ReadFIFO(SDMMC_TypeDef *SDMMCx);
HAL_StatusTypeDef SDMMC_WriteFIFO(SDMMC_TypeDef *SDMMCx, uint32_t *pWriteData);
/**
  * @}
  */
  
/* Peripheral Control functions  ************************************************/
/** @addtogroup HAL_SDMMC_LL_Group3
  * @{
  */
HAL_StatusTypeDef SDMMC_SendCommand(SDMMC_TypeDef *SDMMCx, SDMMC_CmdInitTypeDef *Command);
uint8_t SDMMC_GetCommandResponse(SDMMC_TypeDef *SDMMCx);
uint32_t SDMMC_GetResponse(SDMMC_TypeDef *SDMMCx, uint32_t Response);
HAL_StatusTypeDef SDMMC_ConfigData(SDMMC_TypeDef *SDMMCx, SDMMC_DataInitTypeDef* Data);
uint32_t SDMMC_GetFIFOCount(SDMMC_TypeDef *SDMMCx);
HAL_StatusTypeDef SDMMC_SetFifoThreshold(SDMMC_TypeDef *SDMMCx, uint32_t RxWatermark, uint32_t TxWatermark);
/**
  * @}
  */

/* Command management functions  ************************************************/
/** @addtogroup HAL_SDMMC_LL_Group4
  * @{
  */
uint32_t SDMMC_CmdBlockLength(SDMMC_TypeDef *SDMMCx, uint32_t CardNum, uint32_t BlockSize);
uint32_t SDMMC_CmdReadSingleBlock(SDMMC_TypeDef *SDMMCx, uint32_t CardNum, uint32_t ReadAdd);
uint32_t SDMMC_CmdReadMultiBlock(SDMMC_TypeDef *SDMMCx, uint32_t CardNum, uint32_t ReadAdd);
uint32_t SDMMC_CmdWriteSingleBlock(SDMMC_TypeDef *SDMMCx, uint32_t CardNum, uint32_t WriteAdd);
uint32_t SDMMC_CmdWriteMultiBlock(SDMMC_TypeDef *SDMMCx, uint32_t CardNum, uint32_t WriteAdd);
uint32_t SDMMC_CmdSDEraseStartAdd(SDMMC_TypeDef *SDMMCx, uint32_t CardNum, uint32_t StartAdd);
uint32_t SDMMC_CmdSDEraseEndAdd(SDMMC_TypeDef *SDMMCx, uint32_t CardNum, uint32_t EndAdd);
uint32_t SDMMC_CmdEraseStartAdd(SDMMC_TypeDef *SDMMCx, uint32_t CardNum, uint32_t StartAdd);
uint32_t SDMMC_CmdEraseEndAdd(SDMMC_TypeDef *SDMMCx, uint32_t CardNum, uint32_t EndAdd);
uint32_t SDMMC_CmdErase(SDMMC_TypeDef *SDMMCx,uint32_t CardNum);
uint32_t SDMMC_CmdStopTransfer(SDMMC_TypeDef *SDMMCx, uint32_t CardNum);
uint32_t SDMMC_CmdSelDesel(SDMMC_TypeDef *SDMMCx, uint32_t CardNum, uint64_t Addr);
uint32_t SDMMC_CmdGoIdleState(SDMMC_TypeDef *SDMMCx, uint32_t CardNum);
uint32_t SDMMC_CmdOperCond(SDMMC_TypeDef *SDMMCx, uint32_t CardNum);
uint32_t SDMMC_CmdAppCommand(SDMMC_TypeDef *SDMMCx, uint32_t CardNum, uint32_t Argument);
uint32_t SDMMC_CmdAppOperCommand(SDMMC_TypeDef *SDMMCx,  uint32_t CardNum, uint32_t Argument);
uint32_t SDMMC_CmdBusWidth(SDMMC_TypeDef *SDMMCx,  uint32_t CardNum, uint32_t BusWidth);
uint32_t SDMMC_CmdSendSCR(SDMMC_TypeDef *SDMMCx, uint32_t CardNum);
uint32_t SDMMC_CmdSendCID(SDMMC_TypeDef *SDMMCx, uint32_t CardNum);
uint32_t SDMMC_CmdSendCSD(SDMMC_TypeDef *SDMMCx, uint32_t CardNum, uint32_t Argument);
uint32_t SDMMC_CmdSetRelAdd(SDMMC_TypeDef *SDMMCx, uint32_t CardNum, uint16_t *pRCA);
uint32_t SDMMC_CmdSendStatus(SDMMC_TypeDef *SDMMCx, uint32_t CardNum, uint32_t Argument);
uint32_t SDMMC_CmdStatusRegister(SDMMC_TypeDef *SDMMCx, uint32_t CardNum);
uint32_t SDMMC_CmdOpCondition(SDMMC_TypeDef *SDMMCx, uint32_t CardNum, uint32_t Argument);
uint32_t SDMMC_CmdSwitch(SDMMC_TypeDef *SDMMCx, uint32_t CardNum, uint32_t Argument);
/**
  * @}
  */

/* Command management functions  ************************************************/
/** @addtogroup HAL_SDMMC_LL_Group5
  * @{
  */
HAL_StatusTypeDef SDMMC_IDMA_Init(SDMMC_IDMA_HandleTypeDef *hdma);
HAL_StatusTypeDef SDMMC_IDMA_Start_IT(SDMMC_IDMA_HandleTypeDef *hdma);
void SDMMC_IDMA_IRQHandler(SDMMC_IDMA_HandleTypeDef *hdma);
HAL_StatusTypeDef SDMMC_IDMA_Abort_IT(SDMMC_IDMA_HandleTypeDef *hdma);
HAL_StatusTypeDef SDMMC_IDMA_Abort(SDMMC_IDMA_HandleTypeDef *hdma);
/**
  * @}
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

#endif /* PY32H859_LL_SDMMC_H */

/************************ (C) COPYRIGHT Puya *****END OF FILE****/
