/**
  ******************************************************************************
  * @file    py32h859_hal_flash.h
  * @author  MCU Application Team
  * @brief   Header file of FLASH HAL module.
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
#ifndef __PY32H859_HAL_FLASH_H
#define __PY32H859_HAL_FLASH_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "py32h859_hal_def.h"

/** @addtogroup PY32H859_HAL_Driver
  * @{
  */

/** @addtogroup FLASH
  * @{
  */

/* Exported types ------------------------------------------------------------*/
/** @defgroup FLASH_Exported_Types FLASH Exported Types
  * @{
  */

/**
  * @brief  FLASH Erase structure definition
  */
typedef struct
{
  uint32_t TypeErase;        /*!< Mass erase or page erase.
                                  This parameter can be a value of @ref FLASH_Type_Erase */
  uint32_t Banks;            /*!< Select bank to erase.
                                  This parameter must be a value of @ref FLASH_Banks*/
  uint32_t PageAddress;      /*!< PageAdress: Initial FLASH page address to erase when mass erase /sector erase /block erase is disabled
                                  This parameter must be a number between Min_Data = FLASH_BASE and Max_Data = FLASH_END */
  uint32_t NbPages;          /*!< Number of pages to be erased.
                                  This parameter must be a value between 1 and (FLASH_PAGE_NB - value of initial page)*/
  uint32_t SectorAddress;    /*!< SectorAddress: Initial FLASH sector address to erase when mass erase /page erase /block erase is disabled
                                  This parameter must be a number between Min_Data = FLASH_BASE and Max_Data = FLASH_END */    
  uint32_t NbSectors;        /*!< Number of sectors to be erased.
                                  This parameter must be a value between 1 and (FLASH_SECTOR_NB - value of initial sector)*/
  uint32_t BlockAddress;     /*!< BlockAddress: Initial FLASH block address to erase when mass erase /page erase /sector erase is disabled
                                  This parameter must be a number between Min_Data = FLASH_BASE and Max_Data = FLASH_END */    
  uint32_t NbBlocks;         /*!< Number of blocks to be erased.
                                  This parameter must be a value between 1 and (FLASH_BLOCK_NB - value of initial block)*/    
  uint32_t UserDataAddress;  /*!< Select UserData Address to erase.
                                  This parameter must be a value of */
} FLASH_EraseInitTypeDef;

/**
  * @brief  FLASH Option Bytes PROGRAM structure definition
  */
typedef struct
{
  uint32_t  OptionType;         /*!< OptionType: Option byte to be configured.
                                     This parameter can be a value of @ref FLASH_Option_Type */
      
  uint32_t  RDPLevel;           /*!< RDPLevel: Set the read protection level.
                                     This parameter can be a value of @ref FLASH_OB_Read_Protection */

  uint32_t  WRPBlock;           /*!< WRPBlock: This bitfield specifies the block (s) which are write protected.
                                     This parameter can be a combination of @ref FLASH_Option_Bytes_Write_Protection */
  
  uint32_t  USERType;           /*!< User option byte(s) to be configured (used for OPTIONBYTE_USER).
                                     This parameter can be a combination of @ref FLASH_OB_USER_Type */

  uint32_t  USERConfig;         /*!< Value of the user option byte (used for OPTIONBYTE_USER).
                                     This parameter can be a combination of 
                                     @ref FLASH_OB_USER_NRST_STANDBY,
                                     @ref FLASH_OB_USER_NRST_STOP,
                                     @ref FLASH_OB_USER_NRST_MODE,
                                     @ref FLASH_OB_USER_IWDG_STANDBY,
                                     @ref FLASH_OB_USER_IWDG_STOP,
                                     @ref FLASH_OB_USER_IWDG_SW,
                                     @ref FLASH_OB_USER_WWDG_SW,
                                     @ref FLASH_OB_USER_NBOOT0,
                                     @ref FLASH_OB_USER_NSWBOOT0,
                                     @ref FLASH_OB_USER_BFB,
                                     @ref FLASH_OB_USER_BOOT_LOCK,
                                     @ref FLASH_OB_USER_BOR_ENABLE,
                                     @ref FLASH_OB_USER_BOR_LEVEL,
                                     @ref FLASH_OB_USER_SWD_MODE,
                                     @ref FLASH_OB_USER_BKPSRAM_ECC,
                                     @ref FLASH_OB_USER_TCM_ECC,
                                     @ref FLASH_OB_USER_SECURITY  */

  uint32_t  PCROPConfig;        /*!< Configuration of the PCROP (used for OPTIONBYTE_PCROP).
                                     This parameter can be one of @ref FLASH_Banks */  
  uint32_t  PCROPStartAddr;     /*!< PCROP Start address (used for OPTIONBYTE_PCROP).
                                     This parameter must be a value between begin and end of bank
                                     => Be careful of the bank swapping for the address */
  uint32_t  PCROPEndAddr;       /*!< PCROP End address (used for OPTIONBYTE_PCROP).
                                     This parameter must be a value between PCROP Start address and end of bank */

  uint32_t  SecConfig;         /*!< Configuration of the PCROP (used for OPTIONBYTE_PCROP).
                                     This parameter can be one of @ref FLASH_Banks */ 

  uint32_t  SecStartPageNumber;      /*!< SECP Start PageNumbers */

  uint32_t  SecEndPageNumber;        /*!< SECP End PageNumbers */

  uint32_t  NsBootAddr0;             /*!< Ns Boot Address0 */

  uint32_t  NsBootAddr1;             /*!< Ns Boot Address1 */

  uint32_t  OEMKEY1;                 /*!< OEMKEY1 */

  uint32_t  OEMKEY2;                 /*!< OEMKEY2 */

  uint32_t  OtpPage5Data;            /*!< OPT Page 5 */

  uint32_t  OtpPage6Data0_31;        /*!< OPT Page 6 Data 0-31  */

  uint32_t  OtpPage6Data32_63;       /*!< OPT Page 6 Data 32-63  */

  uint32_t  OtpPage7Data0_31;        /*!< OPT Page 7 Data 0-31 */

  uint32_t  OtpPage7Data32_63;       /*!< OPT Page 7 Data 32-63 */


} FLASH_OBProgramInitTypeDef; 

/**
* @brief  FLASH handle Structure definition
*/
typedef struct
{
  HAL_LockTypeDef   Lock;                           /* FLASH locking object */
  uint32_t          ErrorCode;                      /* FLASH error code */
  uint32_t          Busy;                           /* Internal variable to define the current Bank which is erasing or program in IT context */
  uint32_t          ProcedureOnGoing;               /* Internal variable to indicate which procedure is ongoing or not in IT context */
  uint32_t          Address;                        /* Internal variable to save address selected for program in IT context */
  uint32_t          Bank;                           /* Internal variable to save current bank selected during erase in IT context */
  uint32_t          PageOrSectorOrBlock;            /* Internal variable to define the current page or sector or block which is erasing in IT context */
  uint32_t          NbPagesSectorsBlocksToErase;    /* Internal variable to save the remaining pages to erase in IT context */
} FLASH_ProcessTypeDef;

/**
  * @}
  */

/* Exported constants --------------------------------------------------------*/
/** @defgroup FLASH_Exported_Constants FLASH Exported Constants
  * @{
  */

/** @defgroup FLASH_Error FLASH Error
  * @{
  */
#define HAL_FLASH_ERROR_NONE            0x00000000U
#define HAL_FLASH_ERROR_WRP             FLASH_FLAG_WRPERR
#define HAL_FLASH_ERROR_RD              FLASH_FLAG_RDERR
#define HAL_FLASH_ERROR_OPTV            FLASH_FLAG_OPTVERR
#define HAL_FLASH_ERROR_ECCC            FLASH_FLAG_ECCC
#define HAL_FLASH_ERROR_ECCD            FLASH_FLAG_ECCD
/**
  * @}
  */

/** @defgroup FLASH_Type_Erase FLASH erase type
  * @{
  */
#define FLASH_TYPEERASE_MASSERASE       (FLASH_CR_MER)  /*!<Flash mass erase activation*/
#define FLASH_TYPEERASE_PAGEERASE       (FLASH_CR_PER)  /*!<Flash page erase activation*/
#define FLASH_TYPEERASE_SECTORERASE     (FLASH_CR_SER)  /*!<Flash sector erase activation*/ 
#define FLASH_TYPEERASE_BLOCKERASE      (FLASH_CR_BER)  /*!<Flash block erase activation*/
#define FLASH_TYPEERASE_USERDATAERASE   (FLASH_CR_UPER) /*!<Flash userdata erase activation*/
/**
  * @}
  */

/** @defgroup FLASH_Banks FLASH Banks
  * @{
  */
#define FLASH_BANK_0                     0x00000001U   /*!< Bank0   */
#define FLASH_BANK_1                     0x00000002U   /*!< Bank1   */
#define FLASH_BANK_MSK                  (FLASH_BANK_0 | FLASH_BANK_1) /*!< Bank0 and Bank1 */
/**
  * @}
  */

/** @defgroup FLASH_Option_Type FLASH Option Bytes Type
  * @{
  */
#define OPTIONBYTE_WRP                  0x00000001U     /*!< WRP option byte configuration */
#define OPTIONBYTE_RDP                  0x00000002U     /*!< RDP option byte configuration */
#define OPTIONBYTE_USER                 0x00000004U     /*!< USER option byte configuration */
#define OPTIONBYTE_PCROP                0x00000008U     /*!< PCROP option byte configuration */
#define OPTIONBYTE_SEC                  0x00000010U     /*!< Securable memory option byte configuration */
#define OPTIONBYTE_NSBOOTADDR0          0x00000020U     /*!< NSBOOTADDR0 option byte configuration */
#define OPTIONBYTE_NSBOOTADDR1          0x00000040U     /*!< NSBOOTADDR1 option byte configuration */
#define OPTIONBYTE_OEMKEY1              0x00000080U     /*!< OEMKEY1 option byte configuration */
#define OPTIONBYTE_OEMKEY2              0x00000100U     /*!< OEMKEY2 option byte configuration */

#define OPTIONBYTE_OTP_PAGE5            0x00000200U     /*!< OTP page5 configuration */
#define OPTIONBYTE_OTP_PAGE6_0_31       0x00000400U     /*!< OTP page6 0-31 configuration */
#define OPTIONBYTE_OTP_PAGE6_32_63      0x00000800U     /*!< OTP page6 32-63 configuration */
#define OPTIONBYTE_OTP_PAGE7_0_31       0x00001000U     /*!< OTP page7 0-31 configuration */
#define OPTIONBYTE_OTP_PAGE7_32_63      0x00002000U     /*!< OTP page7 32-63 configuration */
/**
  * @}
  */

/** @defgroup FLASH_OB_Read_Protection FLASH Option Bytes Read Protection
  * @{
  */
#define OB_RDP_LEVEL_0                  ((uint8_t)0xAAU)
#define OB_RDP_LEVEL_1                  ((uint8_t)0x55U)
#define OB_RDP_LEVEL_2                  ((uint8_t)0xCCU)
/**
  * @}
  */

/** @defgroup FLASH_OB_USER_Type FLASH User Option Type
  * @{
  */
#define OB_USER_NRST_STANDBY            FLASH_OPTR1_NRST_STDBY              /*!< Reset generated when entering the standby mode */
#define OB_USER_NRST_STOP               FLASH_OPTR1_NRST_STOP               /*!< Reset generated when entering the stop mode */
#define OB_USER_NRST_MODE               FLASH_OPTR1_NRST_MODE               /*!< Reset pin configuration */
#define OB_USER_IWDG_STANDBY            FLASH_OPTR1_IWDG_STDBY              /*!< Independent watchdog counter freeze in standby mode */
#define OB_USER_IWDG_STOP               FLASH_OPTR1_IWDG_STOP               /*!< Independent watchdog counter freeze in stop mode */
#define OB_USER_IWDG_SW                 FLASH_OPTR1_IWDG_SW                 /*!< Independent watchdog selection */
#define OB_USER_WWDG_SW                 FLASH_OPTR1_WWDG_SW                 /*!< Window watchdog selection */
#define OB_USER_NBOOT0                  FLASH_OPTR1_NBOOT0                  /*!< nBOOT0 option bit */
#define OB_USER_NSWBOOT0                FLASH_OPTR1_NSWBOOT0                /*!< Software BOOT0 */
#define OB_USER_BFB                     FLASH_OPTR1_BFB                     /*!< BFB */
#define OB_USER_BOOT_LOCK               FLASH_OPTR1_BOOT_LOCK               /*!< Force boot from user Flash area bit */
#define OB_USER_BOR_ENABLE              FLASH_OPTR1_BOR_EN                  /*!< BOR Enable */
#define OB_USER_BOR_LEVEL               FLASH_OPTR1_BOR_OPCR                /*!< BOR Level */
#define OB_USER_SWD_MODE                FLASH_OPTR1_SWD_MODE                /*!< SWD Mode */

#define OB_USER_BKPSRAM_ECC             (FLASH_OPTR2_BKPSRAM_ECCEN << 28)   /*!< BKPSRAM ECC */
#define OB_USER_TCM_ECC                 (FLASH_OPTR2_TCM_ECCEN << 28)       /*!< TCM ECC */
#define OB_USER_SECURITY                (FLASH_OPTR2_SECURITY << 28)        /*!< Security */


#define OB_USER_OPTR1_MSK               (OB_USER_NRST_STANDBY  | OB_USER_NRST_STOP | OB_USER_NRST_MODE | \
                                         OB_USER_IWDG_STANDBY      | OB_USER_IWDG_STOP | OB_USER_IWDG_SW | \
                                         OB_USER_WWDG_SW | OB_USER_NBOOT0 | OB_USER_NSWBOOT0 | OB_USER_BFB |\
                                         OB_USER_BOOT_LOCK | OB_USER_BOR_ENABLE | OB_USER_BOR_LEVEL | OB_USER_SWD_MODE)

#define OB_USER_OPTR2_MSK               (OB_USER_BKPSRAM_ECC | OB_USER_TCM_ECC | OB_USER_SECURITY)

#define OB_USER_OPTR_MSK                (OB_USER_OPTR1_MSK | OB_USER_OPTR2_MSK)
/**
  * @}
  */

/** @defgroup FLASH_Option_Bytes_Write_Protection FLASH Option Bytes Write Protection
  * @{
  */
#define FLASH_WRPR_BANK0_WRP_0                0x00000001U             /* Write protection of Bank0 Block0 */
#define FLASH_WRPR_BANK0_WRP_1                0x00000002U             /* Write protection of Bank0 Block1 */
#define FLASH_WRPR_BANK0_WRP_2                0x00000004U             /* Write protection of Bank0 Block2 */
#define FLASH_WRPR_BANK0_WRP_3                0x00000008U             /* Write protection of Bank0 Block3 */
#define FLASH_WRPR_BANK0_WRP_4                0x00000010U             /* Write protection of Bank0 Block4 */
#define FLASH_WRPR_BANK0_WRP_5                0x00000020U             /* Write protection of Bank0 Block5 */
#define FLASH_WRPR_BANK0_WRP_6                0x00000040U             /* Write protection of Bank0 Block6 */

#define FLASH_WRPR_BANK1_WRP_0                0x00010000U             /* Write protection of Bank1 Block0 */
#define FLASH_WRPR_BANK1_WRP_1                0x00020000U             /* Write protection of Bank1 Block1 */
#define FLASH_WRPR_BANK1_WRP_2                0x00040000U             /* Write protection of Bank1 Block2 */
#define FLASH_WRPR_BANK1_WRP_3                0x00080000U             /* Write protection of Bank1 Block3 */
#define FLASH_WRPR_BANK1_WRP_4                0x00100000U             /* Write protection of Bank1 Block4 */
#define FLASH_WRPR_BANK1_WRP_5                0x00200000U             /* Write protection of Bank1 Block5 */
#define FLASH_WRPR_BANK1_WRP_6                0x00400000U             /* Write protection of Bank1 Block6 */
#define FLASH_WRPR_BANK1_WRP_7                0x00800000U             /* Write protection of Bank1 Block7 */

#define OB_WRP_BANK0_BLOCK_0                  FLASH_WRPR_BANK0_WRP_0  /* Write protection of Bank0 Block0 */
#define OB_WRP_BANK0_BLOCK_1                  FLASH_WRPR_BANK0_WRP_1  /* Write protection of Bank0 Block1 */
#define OB_WRP_BANK0_BLOCK_2                  FLASH_WRPR_BANK0_WRP_2  /* Write protection of Bank0 Block2 */
#define OB_WRP_BANK0_BLOCK_3                  FLASH_WRPR_BANK0_WRP_3  /* Write protection of Bank0 Block3 */
#define OB_WRP_BANK0_BLOCK_4                  FLASH_WRPR_BANK0_WRP_4  /* Write protection of Bank0 Block4 */
#define OB_WRP_BANK0_BLOCK_5                  FLASH_WRPR_BANK0_WRP_5  /* Write protection of Bank0 Block5 */
#define OB_WRP_BANK0_BLOCK_6                  FLASH_WRPR_BANK0_WRP_6  /* Write protection of Bank0 Block6 */

#define OB_WRP_BANK1_BLOCK_0                  FLASH_WRPR_BANK1_WRP_0  /* Write protection of Bank1 Block0 */
#define OB_WRP_BANK1_BLOCK_1                  FLASH_WRPR_BANK1_WRP_1  /* Write protection of Bank1 Block1 */
#define OB_WRP_BANK1_BLOCK_2                  FLASH_WRPR_BANK1_WRP_2  /* Write protection of Bank1 Block2 */
#define OB_WRP_BANK1_BLOCK_3                  FLASH_WRPR_BANK1_WRP_3  /* Write protection of Bank1 Block3 */
#define OB_WRP_BANK1_BLOCK_4                  FLASH_WRPR_BANK1_WRP_4  /* Write protection of Bank1 Block4 */
#define OB_WRP_BANK1_BLOCK_5                  FLASH_WRPR_BANK1_WRP_5  /* Write protection of Bank1 Block5 */
#define OB_WRP_BANK1_BLOCK_6                  FLASH_WRPR_BANK1_WRP_6  /* Write protection of Bank1 Block6 */
#define OB_WRP_BANK1_BLOCK_7                  FLASH_WRPR_BANK1_WRP_7  /* Write protection of Bank1 Block7 */

#define OB_WRP_BANK0_Pages0to127              OB_WRP_BANK0_BLOCK_0    /* Write protection of Bank0 Block0 */
#define OB_WRP_BANK0_Pages128to255            OB_WRP_BANK0_BLOCK_1    /* Write protection of Bank0 Block1 */
#define OB_WRP_BANK0_Pages256to383            OB_WRP_BANK0_BLOCK_2    /* Write protection of Bank0 Block2 */
#define OB_WRP_BANK0_Pages384to511            OB_WRP_BANK0_BLOCK_3    /* Write protection of Bank0 Block3 */
#define OB_WRP_BANK0_Pages512to639            OB_WRP_BANK0_BLOCK_4    /* Write protection of Bank0 Block4 */
#define OB_WRP_BANK0_Pages640to767            OB_WRP_BANK0_BLOCK_5    /* Write protection of Bank0 Block5 */
#define OB_WRP_BANK0_Pages768to895            OB_WRP_BANK0_BLOCK_6    /* Write protection of Bank0 Block6 */

#define OB_WRP_BANK1_Pages0to127              OB_WRP_BANK1_BLOCK_0    /* Write protection of Bank1 Block0 */
#define OB_WRP_BANK1_Pages128to255            OB_WRP_BANK1_BLOCK_1    /* Write protection of Bank1 Block1 */
#define OB_WRP_BANK1_Pages256to383            OB_WRP_BANK1_BLOCK_2    /* Write protection of Bank1 Block2 */
#define OB_WRP_BANK1_Pages384to511            OB_WRP_BANK1_BLOCK_3    /* Write protection of Bank1 Block3 */
#define OB_WRP_BANK1_Pages512to639            OB_WRP_BANK1_BLOCK_4    /* Write protection of Bank1 Block4 */
#define OB_WRP_BANK1_Pages640to767            OB_WRP_BANK1_BLOCK_5    /* Write protection of Bank1 Block5 */
#define OB_WRP_BANK1_Pages768to895            OB_WRP_BANK1_BLOCK_6    /* Write protection of Bank1 Block6 */
#define OB_WRP_BANK1_Pages896to1023           OB_WRP_BANK1_BLOCK_7    /* Write protection of Bank1 Block7 */

#define OB_WRP_AllPages                       FLASH_WRPR_WRP          /* Write protection of all Blocks */
/**
  * @}
  */
  
/** @defgroup FLASH_Type_Program FLASH type program
  * @{
  */
#define FLASH_TYPEPROGRAM_PAGE          FLASH_CR_PG  /*!<Program bytes at a specified address.*/  
/**
  * @}
  */

/** @defgroup FLASH_OB_USER_NRST_STANDBY FLASH Option Bytes User Reset On Standby
  * @{
  */
#define OB_STANDBY_RST                  0x00000000U                         /*!< Reset generated when entering the standby mode */
#define OB_STANDBY_NORST                FLASH_OPTR1_NRST_STDBY              /*!< No reset generated when entering the standby mode */
/**
  * @}
  */

/** @defgroup FLASH_OB_USER_NRST_STOP FLASH Option Bytes NRST_STOP
  * @{
  */
#define OB_STOP_RST                       0x00000000U                       /*!< Reset generated when entering Stop mode */
#define OB_STOP_NORST                     FLASH_OPTR1_NRST_STOP             /*!< No reset generated when entering Stop mode*/
/**
  * @}
  */

/** @defgroup FLASH_OB_USER_NRST_MODE FLASH Option Bytes User NRST mode bit
  * @{
  */
#define OB_NRST_MODE_RESET_INPUT_OUTPUT   (0x00000000)                      /*!< Reset pin is in reset input and output mode */
#define OB_NRST_MODE_RESET_INPUT_ONLY     (FLASH_OPTR1_NRST_MODE_0)         /*!< Reset pin is in reset input mode only */
#define OB_NRST_MODE_GPIO                 (FLASH_OPTR1_NRST_MODE_1)         /*!< Reset pin is in GPIO mode only */
/**
  * @}
  */

/** @defgroup FLASH_OB_USER_IWDG_STANDBY FLASH Option Bytes User IWDG Mode On Standby
  * @{
  */
#define OB_IWDG_STDBY_FREEZE              0x00000000U                       /*!< Independent watchdog counter is frozen in Standby mode */
#define OB_IWDG_STDBY_RUN                 FLASH_OPTR1_IWDG_STDBY            /*!< Independent watchdog counter is running in Standby mode */
/**
  * @}
  */

/** @defgroup FLASH_OB_USER_IWDG_STOP FLASH Option Bytes User IWDG Mode On Stop
  * @{
  */
#define OB_IWDG_STOP_FREEZE               0x00000000U                       /*!< Independent watchdog counter is frozen in Stop mode */
#define OB_IWDG_STOP_RUN                  FLASH_OPTR1_IWDG_STOP             /*!< Independent watchdog counter is running in Stop mode */
/**
  * @}
  */

/** @defgroup FLASH_OB_USER_IWDG_SW FLASH Option Bytes IWatchdog
  * @{
  */
#define OB_IWDG_HW                        0x00000000U                       /*!< Hardware IWDG selected */
#define OB_IWDG_SW                        FLASH_OPTR1_IWDG_SW               /*!< Software IWDG selected */
/**
  * @}
  */

/** @defgroup FLASH_OB_USER_WWDG_SW FLASH Option Bytes User WWDG Type
  * @{
  */
#define OB_WWDG_HW                        0x00000000U                       /*!< Hardware window watchdog */
#define OB_WWDG_SW                        FLASH_OPTR1_WWDG_SW               /*!< Software window watchdog */
/**
  * @}
  */

/** @defgroup FLASH_OB_USER_NBOOT0 FLASH Option Bytes User nBOOT0 option bit
  * @{
  */
#define OB_NBOOT0_RESET                   0x00000000U                       /*!< nBOOT0 = 0 */
#define OB_NBOOT0_SET                     (FLASH_OPTR1_NBOOT0)              /*!< nBOOT0 = 1 */
/**
  * @}
  */

/** @defgroup FLASH_OB_USER_NSWBOOT0 FLASH Option Bytes User Software BOOT0
  * @{
  */
#define OB_BOOT0_FROM_OB                  0x00000000U                       /*!< BOOT0 taken from the option bit nBOOT0 */
#define OB_BOOT0_FROM_PIN                 (FLASH_OPTR1_NSWBOOT0)            /*!< BOOT0 taken from BOOT0 pin */
/**
  * @}
  */
  
/** @defgroup FLASH_OB_USER_BFB FLASH Option Bytes User BFB Mode
  * @{
  */
#define OB_BFB_START_BANK0                0x00000000U              /*!< FLASH start from BANK0 */
#define OB_BFB_START_BANK1                FLASH_OPTR1_BFB          /*!< FLASH start from BANK1 */
/**
  * @}
  */

/** @defgroup FLASH_OB_USER_BOOT_LOCK FLASH Option Bytes User Boot Lock
  * @{
  */
#define OB_BOOT_FROM_IO                   0x00000000U                    /*!< FLASH start from IO/Option */
#define OB_BOOT_FROM_FLASH                FLASH_OPTR1_BOOT_LOCK          /*!< FLASH start from Flash */
/**
  * @}
  */

/** @defgroup FLASH_OB_USER_BOR_ENABLE FLASH Option Bytes User BOR ENABLE
  * @{
  */
#define OB_BOR_DISABLE                0x00000000U                 /*!< Bor Disable */
#define OB_BOR_ENABLE                 FLASH_OPTR1_BOR_EN          /*!< Bor Enable */
/**
  * @}
  */

/** @defgroup FLASH_OB_USER_BOR_LEVEL FLASH Option Bytes User BOR Level
  * @{
  */
#define OB_BOR_LEVEL_0               (0x00000000U)                                        /*!< BOR Level 0 Rise 1.8 Fall 1.7 */
#define OB_BOR_LEVEL_1               (FLASH_OPTR1_BOR_OPCR_0)                             /*!< BOR Level 1 Rise 2.0 Fall 1.9 */
#define OB_BOR_LEVEL_2               (FLASH_OPTR1_BOR_OPCR_1)                             /*!< BOR Level 2 Rise 2.2 Fall 2.1 */
#define OB_BOR_LEVEL_3               (FLASH_OPTR1_BOR_OPCR_1 | FLASH_OPTR1_BOR_OPCR_0)    /*!< BOR Level 3 Rise 2.4 Fall 2.4 */
#define OB_BOR_LEVEL_4               (FLASH_OPTR1_BOR_OPCR_2)                             /*!< BOR Level 4 Rise 2.6 Fall 2.5 */
#define OB_BOR_LEVEL_5               (FLASH_OPTR1_BOR_OPCR_2 | FLASH_OPTR1_BOR_OPCR_0)    /*!< BOR Level 5 Rise 2.8 Fall 2.7 */
#define OB_BOR_LEVEL_6               (FLASH_OPTR1_BOR_OPCR_2 | FLASH_OPTR1_BOR_OPCR_1)    /*!< BOR Level 6 Rise 3.0 Fall 2.9 */
/**
  * @}
  */

/** @defgroup FLASH_OB_USER_SWD_MODE FLASH Option Bytes User Swd Mode
  * @{
  */
#define OB_SWD_SWDIO_PA11_SWCLK_PA12        0x00000000U                                         /*!< SWDIO：PA11  SWCLK：PA12 */
#define OB_SWD_SWDIO_PA13_SWCLK_PA14        FLASH_OPTR1_SWD_MODE_0                              /*!< SWDIO：PA13  SWCLK：PA14 */
#define OB_SWD_SWDIO_PA13_SWCLK_PA12        FLASH_OPTR1_SWD_MODE_1                              /*!< SWDIO：PA13  SWCLK：PA12 */
#define OB_SWD_SWDIO_PA11_SWCLK_PA14        (FLASH_OPTR1_SWD_MODE_0 | FLASH_OPTR1_SWD_MODE_1 )  /*!< SWDIO：PA11  SWCLK：PA14 */
/**
  * @}
  */

/** @defgroup FLASH_OB_USER_BKPSRAM_ECC FLASH Option Bytes User BKPSRAM ECC
  * @{
  */
#define OB_BKPSRAM_ECC_DISABLE            0x00000000U                        /*!< BKPSRAM ECC Disable */
#define OB_BKPSRAM_ECC_ENABLE             (FLASH_OPTR2_BKPSRAM_ECCEN << 28)  /*!< BPKSRAM ECC Enable */
/**
  * @}
  */

/** @defgroup FLASH_OB_USER_TCM_ECC FLASH Option Bytes User TCM ECC
  * @{
  */
#define OB_TCM_ECC_DISABLE                0x00000000U                    /*!< TCM ECC Disable */
#define OB_TCM_ECC_ENABLE                 (FLASH_OPTR2_TCM_ECCEN << 28)  /*!< TCM ECC Enable */
/**
  * @}
  */

/** @defgroup FLASH_OB_USER_SECURITY FLASH Option Bytes User Security
  * @{
  */ 
#define OB_BOOT_NSBOOTADD                 0x00000000U                    /*!< BOOT from NSWBOOTADD0/1 */
#define OB_BOOT_RSS                       (FLASH_OPTR2_SECURITY << 28)   /*!< BOOT from RSS */
/**
  * @}
  */

/** @defgroup FLASH_Latency FLASH Latency
  * @{
  */
#define FLASH_LATENCY_0             (0x00000000UL)                                                     /*!< FLASH 0 wait state HCLK<=25M */
#define FLASH_LATENCY_1             (                      FLASH_ACR_LATENCY_0                      )  /*!< FLASH 1 wait state 25M<HCLK<=50M*/
#define FLASH_LATENCY_3             (                      FLASH_ACR_LATENCY_1                      )  /*!< FLASH 3 wait state 50M<HCLK<=75M*/
#define FLASH_LATENCY_4             (                      FLASH_ACR_LATENCY_1 | FLASH_ACR_LATENCY_0)  /*!< FLASH 4 wait state 75M<HCLK<=100M*/
#define FLASH_LATENCY_5             (FLASH_ACR_LATENCY_2                                            )  /*!< FLASH 5 wait state 100M<HCLK<=125M*/
#define FLASH_LATENCY_6             (FLASH_ACR_LATENCY_2                       | FLASH_ACR_LATENCY_0)  /*!< FLASH 6 wait state 125M<HCLK<=150M*/
#define FLASH_LATENCY_7             (FLASH_ACR_LATENCY_2 | FLASH_ACR_LATENCY_1                      )  /*!< FLASH 7 wait state 150M<HCLK<=175M*/
#define FLASH_LATENCY_8             (FLASH_ACR_LATENCY_2 | FLASH_ACR_LATENCY_1 | FLASH_ACR_LATENCY_0)  /*!< FLASH 8 wait state 175M<HCLK<=200M*/
#define FLASH_LATENCY_9             (FLASH_ACR_LATENCY_3)                                              /*!< FLASH 9 wait state 200M<HCLK<=210M*/
/**
  * @}
  */

/** @defgroup FLASH_Flags FLASH Flags Definition
  * @{
  */
#define FLASH_FLAG_EOP                    FLASH_SR_EOP           /*!< FLASH End of operation flag */
#define FLASH_FLAG_WRPERR                 FLASH_SR_WRPERR        /*!< FLASH Write protection error flag */
#define FLASH_FLAG_RDERR0                 FLASH_SR_RDERR0        /*!< FLASH Bank0 Pcrop error flag */
#define FLASH_FLAG_RDERR1                 FLASH_SR_RDERR1        /*!< FLASH Bank1 Pcrop error flag */
#define FLASH_FLAG_OPTWERR                FLASH_SR_OPTWERR       /*!< FLASH Option write error flag */
#define FLASH_FLAG_OPTVERR                FLASH_SR_OPTVERR       /*!< FLASH Option validity error flag */
#define FLASH_FLAG_BSY0                   FLASH_SR_BSY0          /*!< FLASH Operation Busy0 flag */
#define FLASH_FLAG_BSY1                   FLASH_SR_BSY1          /*!< FLASH Operation Busy1 flag */
#define FLASH_FLAG_OEM1LOCK               FLASH_SR_OEM1LOCK      /*!< FLASH Operation OEM1 Lock flag */
#define FLASH_FLAG_USRLOCK0               FLASH_SR_USRLOCK0      /*!< FLASH Operation User Lock0 flag */
#define FLASH_FLAG_USRLOCK1               FLASH_SR_USRLOCK1      /*!< FLASH Operation User Lock1 flag */
#define FLASH_FLAG_USRLOCK2               FLASH_SR_USRLOCK2      /*!< FLASH Operation User Lock2 flag */
#define FLASH_FLAG_USRLOCK3               FLASH_SR_USRLOCK3      /*!< FLASH Operation User Lock3 flag */
#define FLASH_FLAG_USRLOCK4               FLASH_SR_USRLOCK4      /*!< FLASH Operation User Lock4 flag */

#define FLASH_FLAG_ECCC                   FLASH_ECCR_ECCC    /*!< FLASH ECC correction */
#define FLASH_FLAG_ECCD                   FLASH_ECCR_ECCD    /*!< FLASH ECC detection */

#define FLASH_FLAG_SR_ERRORS              (FLASH_FLAG_WRPERR | FLASH_FLAG_RDERR0 | FLASH_FLAG_RDERR1 | FLASH_FLAG_OPTVERR)
#define FLASH_FLAG_ECCR_ERRORS            (FLASH_FLAG_ECCC   | FLASH_FLAG_ECCD)

#define FLASH_FLAG_ALL_ERRORS             (FLASH_FLAG_SR_ERRORS | FLASH_FLAG_ECCR_ERRORS)
/**
  * @}
  */

/** @defgroup FLASH_Interrupt_definition FLASH Interrupts Definition
  * @brief FLASH Interrupt definition
  * @{
  */
#define FLASH_IT_EOP                      FLASH_CR_EOPIE               /*!< End of FLASH Operation Interrupt source */
#define FLASH_IT_OPERR                    FLASH_CR_ERRIE               /*!< Error Interrupt source */
#define FLASH_IT_RDERR0                   FLASH_CR_RDERR0IE            /*!< PCROP Read Error Interrupt source*/
#define FLASH_IT_RDERR1                   FLASH_CR_RDERR1IE            /*!< PCROP Read Error Interrupt source*/
#define FLASH_IT_ECCC                     (FLASH_ECCR_ECCCIE >> 24U)   /*!< ECC Correction Interrupt source */




/**
  * @}
  */

/**
  * @}
  */

/* Exported macros -----------------------------------------------------------*/
/** @defgroup FLASH_Exported_Macros FLASH Exported Macros
  *  @brief macros to control FLASH features
  *  @{
  */

/**
  * @brief  Set the FLASH Latency.
  * @param  __LATENCY__ FLASH Latency
  *         This parameter can be one of the following values :
  *     @arg @ref FLASH_LATENCY_0 FLASH Zero wait state
  *     @arg @ref FLASH_LATENCY_1 FLASH One wait state
  *     @arg @ref FLASH_LATENCY_3 LASH Three wait states
  *     @arg @ref FLASH_LATENCY_4 FLASH Four wait states
  *     @arg @ref FLASH_LATENCY_5 FLASH Five wait states
  *     @arg @ref FLASH_LATENCY_6 FLASH Six wait states
  *     @arg @ref FLASH_LATENCY_7 FLASH Seven wait states
  *     @arg @ref FLASH_LATENCY_8 FLASH Eight wait states
  *     @arg @ref FLASH_LATENCY_9 FLASH Nine wait states
  * @retval None
  */
#define __HAL_FLASH_SET_LATENCY(__LATENCY__)    MODIFY_REG(FLASH->ACR, FLASH_ACR_LATENCY, (__LATENCY__))

/**
  * @brief  Get the FLASH Latency.
  * @retval FLASH Latency
  *         Returned value can be one of the following values :
  *     @arg @ref FLASH_LATENCY_0 FLASH Zero wait state
  *     @arg @ref FLASH_LATENCY_1 FLASH One wait state
  *     @arg @ref FLASH_LATENCY_3 LASH Three wait states
  *     @arg @ref FLASH_LATENCY_4 FLASH Four wait states
  *     @arg @ref FLASH_LATENCY_5 FLASH Five wait states
  *     @arg @ref FLASH_LATENCY_6 FLASH Six wait states
  *     @arg @ref FLASH_LATENCY_7 FLASH Seven wait states
  *     @arg @ref FLASH_LATENCY_8 FLASH Eight wait states
  *     @arg @ref FLASH_LATENCY_9 FLASH Nine wait states
  */
#define __HAL_FLASH_GET_LATENCY()               READ_BIT(FLASH->ACR, FLASH_ACR_LATENCY)

/** @defgroup FLASH_Interrupt FLASH Interrupts Macros
 *  @brief macros to handle FLASH interrupts
 * @{
 */

/**
  * @brief  Enable the specified FLASH interrupt.
  * @param  __INTERRUPT__ FLASH interrupt
  *         This parameter can be any combination of the following values:
  *     @arg @ref FLASH_IT_EOP End of FLASH Operation Interrupt
  *     @arg @ref FLASH_IT_OPERR Error Interrupt
  *     @arg @ref FLASH_IT_RDERR0 PCROP0 Read Error Interrupt
  *     @arg @ref FLASH_IT_RDERR1 PCROP1 Read Error Interrupt
  *     @arg @ref FLASH_IT_ECCC  ECC Correction Interrupt
  * @retval none
  */
#define __HAL_FLASH_ENABLE_IT(__INTERRUPT__)    do { if(((__INTERRUPT__) & FLASH_IT_ECCC) != 0U) { SET_BIT(FLASH->ECCR, FLASH_ECCR_ECCCIE); }\
                                                     if(((__INTERRUPT__) & (~FLASH_IT_ECCC)) != 0U) { SET_BIT(FLASH->CR, ((__INTERRUPT__) & (~FLASH_IT_ECCC))); }\
                                                   } while (0)

/**
  * @brief  Disable the specified FLASH interrupt.
  * @param  __INTERRUPT__ FLASH interrupt
  *         This parameter can be any combination of the following values:
  *     @arg @ref FLASH_IT_EOP End of FLASH Operation Interrupt
  *     @arg @ref FLASH_IT_OPERR Error Interrupt
  *     @arg @ref FLASH_IT_RDERR0 PCROP0 Read Error Interrupt
  *     @arg @ref FLASH_IT_RDERR1 PCROP1 Read Error Interrupt
  *     @arg @ref FLASH_IT_ECCC  ECC Correction Interrupt
  * @retval none
  */
#define __HAL_FLASH_DISABLE_IT(__INTERRUPT__)   do { if(((__INTERRUPT__) & FLASH_IT_ECCC) != 0U) { CLEAR_BIT(FLASH->ECCR, FLASH_ECCR_ECCCIE); }\
                                                     if(((__INTERRUPT__) & (~FLASH_IT_ECCC)) != 0U) { CLEAR_BIT(FLASH->CR, ((__INTERRUPT__) & (~FLASH_IT_ECCC))); }\
                                                   } while (0)

/**
  * @brief  Check whether the specified FLASH flag is set or not.
  * @param  __FLAG__ specifies the FLASH flag to check.
  *   This parameter can be one of the following values:
  *     @arg @ref FLASH_FLAG_EOP FLASH End of Operation flag
  *     @arg @ref FLASH_FLAG_WRPERR FLASH Write protection error flag
  *     @arg @ref FLASH_FLAG_RDERR0 FLASH Read 0 protection error flag
  *     @arg @ref FLASH_FLAG_RDERR1 FLASH Read 1 protection error flag
  *     @arg @ref FLASH_FLAG_OPTVERR FLASH Option validity error flag
  *     @arg @ref FLASH_FLAG_ECCC FLASH one ECC error has been detected and corrected
  *     @arg @ref FLASH_FLAG_ECCD FLASH two ECC errors have been detected
  * @retval The new state of FLASH_FLAG (SET or RESET).
  */
#define __HAL_FLASH_GET_FLAG(__FLAG__)          ((((__FLAG__) & FLASH_FLAG_ECCR_ERRORS) != 0U) ? \
                                                 (READ_BIT(FLASH->ECCR, (__FLAG__)) == (__FLAG__)) : \
                                                 (READ_BIT(FLASH->SR,   (__FLAG__)) == (__FLAG__)))

/**
  * @brief  Clear the FLASHs pending flags.
  * @param  __FLAG__ specifies the FLASH flags to clear.
  *   This parameter can be any combination of the following values:
  *     @arg @ref FLASH_FLAG_EOP FLASH End of Operation flag
  *     @arg @ref FLASH_FLAG_WRPERR FLASH Write protection error flag
  *     @arg @ref FLASH_FLAG_RDERR0 FLASH Read 0 protection error flag
  *     @arg @ref FLASH_FLAG_RDERR1 FLASH Read 1 protection error flag
  *     @arg @ref FLASH_FLAG_OPTVERR FLASH Option validity error flag
  *     @arg @ref FLASH_FLAG_ECCC FLASH one ECC error has been detected and corrected
  *     @arg @ref FLASH_FLAG_ECCD FLASH two ECC errors have been detected
  * @retval None
  */
#define __HAL_FLASH_CLEAR_FLAG(__FLAG__)        do { if(((__FLAG__) & FLASH_FLAG_ECCR_ERRORS) != 0U) { SET_BIT(FLASH->ECCR, ((__FLAG__) & FLASH_FLAG_ECCR_ERRORS)); }\
                                                     if(((__FLAG__) & ~(FLASH_FLAG_ECCR_ERRORS)) != 0U) { WRITE_REG(FLASH->SR, ((__FLAG__) & ~(FLASH_FLAG_ECCR_ERRORS))); }\
                                                   } while (0)

/**
  * @}
  */

/**
  * @}
  */
/* Include FLASH HAL Extended module */
#include "py32h859_hal_flash_ex.h"

/* Exported variables --------------------------------------------------------*/
/** @defgroup FLASH_Exported_Variables FLASH Exported Variables
  * @{
  */
extern FLASH_ProcessTypeDef pFlash;
/**
  * @}
  */

/* Exported functions --------------------------------------------------------*/
/** @addtogroup FLASH_Exported_Functions
  * @{
  */

/* Program operation functions  ***********************************************/
/** @addtogroup FLASH_Exported_Functions_Group1
  * @{
  */
HAL_StatusTypeDef  HAL_FLASH_Program(uint32_t TypeProgram, uint32_t Address, uint32_t *DataAddr );
HAL_StatusTypeDef  HAL_FLASH_UserDataProgram(uint32_t TypeProgram, uint32_t Address, uint32_t *DataAddr );

HAL_StatusTypeDef  HAL_FLASH_Program_IT(uint32_t TypeProgram, uint32_t Address, uint32_t *DataAddr);
HAL_StatusTypeDef  HAL_FLASH_PageProgram(uint32_t Address, uint32_t *DataAddr );
HAL_StatusTypeDef  HAL_FLASH_PageProgram_IT(uint32_t Address, uint32_t *DataAddr);
/* FLASH IRQ handler method */
void               HAL_FLASH_IRQHandler(void);
/* Callbacks in non blocking modes */
void               HAL_FLASH_EndOfOperationCallback(uint32_t ReturnValue);
void               HAL_FLASH_OperationErrorCallback(uint32_t ReturnValue);

#define HAL_FLASH_Erase        HAL_FLASHEx_Erase
#define HAL_FLASH_Erase_IT     HAL_FLASHEx_Erase_IT
#define HAL_FLASH_OBProgram    HAL_FLASHEx_OBProgram
/**
  * @}
  */

/* Peripheral Control functions  **********************************************/
/** @addtogroup FLASH_Exported_Functions_Group2
  * @{
  */
HAL_StatusTypeDef  HAL_FLASH_Unlock(void);
HAL_StatusTypeDef  HAL_FLASH_Lock(void);
/* Option bytes control */
HAL_StatusTypeDef  HAL_FLASH_OB_Unlock(void);
HAL_StatusTypeDef  HAL_FLASH_OB_Lock(void);
HAL_StatusTypeDef  HAL_FLASH_OB_Launch(void);

void               HAL_FLASH_OBGetConfig(FLASH_OBProgramInitTypeDef *pOBInit);
HAL_StatusTypeDef  HAL_FLASH_OB_RDP_LevelConfig(uint8_t ReadProtectLevel);
HAL_StatusTypeDef  HAL_FLASHEx_OBProgram(FLASH_OBProgramInitTypeDef *pOBInit);
HAL_StatusTypeDef  HAL_FLASH_OB_RDPConfig(uint32_t RDPLevel);


/**
  * @}
  */

/* Peripheral State functions  ************************************************/
/** @addtogroup FLASH_Exported_Functions_Group3
  * @{
  */
uint32_t HAL_FLASH_GetError(void);
uint32_t HAL_FLASH_ECCCheckStatus(void);
/**
  * @}
  */

/**
  * @}
  */

/* Private types --------------------------------------------------------*/
/** @defgroup FLASH_Private_types FLASH Private Types
  * @{
  */
HAL_StatusTypeDef  FLASH_WaitForLastOperation(uint32_t Timeout);

/**
  * @}
  */

/* Private constants --------------------------------------------------------*/
/** @defgroup FLASH_Private_Constants FLASH Private Constants
  * @{
  */
#define FLASH_TIMEOUT_VALUE             1000U          /*!< FLASH Execution Timeout, 1 s */

#define FLASH_TYPENONE                  0x00000000U    /*!< No Programmation Procedure On Going */

#define FLASH_FLAG_SR_ERROR             (FLASH_FLAG_OPTVERR  | FLASH_FLAG_WRPERR | FLASH_FLAG_RDERR)     /*!< All SR error flags */

#define FLASH_FLAG_SR_CLEAR             (FLASH_FLAG_SR_ERROR | FLASH_SR_EOP)
/**
  * @}
  */

/* Private macros ------------------------------------------------------------*/
/** @defgroup FLASH_Private_Macros FLASH Private Macros
 *  @{
 */
#define IS_FLASH_TYPEERASE(__VALUE__)                 (((__VALUE__) == FLASH_TYPEERASE_PAGEERASE)   || \
                                                       ((__VALUE__) == FLASH_TYPEERASE_SECTORERASE) || \
                                                       ((__VALUE__) == FLASH_TYPEERASE_BLOCKERASE)  || \
                                                       ((__VALUE__) == FLASH_TYPEERASE_MASSERASE)  || \
                                                       ((__VALUE__) == FLASH_TYPEERASE_USERDATAERASE))

#define IS_FLASH_BANK(__BANK__)                       (((__BANK__) == FLASH_BANK_0)  || \
                                                       ((__BANK__) == FLASH_BANK_1)  || \
                                                       ((__BANK__) == FLASH_BANK_MSK))

#define IS_FLASH_BANK_EXCLUSIVE(__BANK__)             (((__BANK__) == FLASH_BANK_0)  || \
                                                       ((__BANK__) == FLASH_BANK_1))
                                            
#define IS_FLASH_MAIN_MEM_ADDRESS(__ADDRESS__)        (((__ADDRESS__) >= (FLASH_BASE)) && ((__ADDRESS__) <= (FLASH_BASE + FLASH_SIZE - 1UL)))

#define IS_FLASH_PROGRAM_MAIN_MEM_ADDRESS(__ADDRESS__) (((__ADDRESS__) >= (FLASH_BASE)) && ((__ADDRESS__) <= (FLASH_BASE + FLASH_SIZE - 512UL)))

#define IS_FLASH_PROGRAM_ADDRESS(__ADDRESS__)         (IS_FLASH_PROGRAM_MAIN_MEM_ADDRESS(__ADDRESS__))

#define IS_FLASH_NB_PAGES(__ADDRESS__, __VALUE__)     (((__ADDRESS__) >= (FLASH_BASE)) && ((__ADDRESS__ + ((__VALUE__*FLASH_PAGE_SIZE)) - 1) <= (FLASH_BASE + FLASH_SIZE - 1UL))&&(__VALUE__ >0 ))

#define IS_FLASH_NB_SECTORS(__ADDRESS__, __VALUE__)   (((__ADDRESS__) >= (FLASH_BASE)) && ((__ADDRESS__ + ((__VALUE__*FLASH_SECTOR_SIZE)) - 1) <= (FLASH_BASE + FLASH_SIZE - 1UL))&&(__VALUE__>0 ))

#define IS_FLASH_NB_BLOCKS(__ADDRESS__, __VALUE__)    (((__ADDRESS__) >= (FLASH_BASE)) && ((__ADDRESS__ + ((__VALUE__*FLASH_BLOCK_SIZE)) - 1) <= (FLASH_BASE + FLASH_SIZE - 1UL)) &&(__VALUE__ >0 ))

#define IS_FLASH_PAGE(__PAGE__)                       ((__PAGE__) < FLASH_PAGE_NB)

#define IS_OPTIONBYTE(__VALUE__)                      (((__VALUE__) <= (OPTIONBYTE_WRP | OPTIONBYTE_RDP | OPTIONBYTE_USER | OPTIONBYTE_PCROP \
                                                                       | OPTIONBYTE_SEC | OPTIONBYTE_NSBOOTADDR0 | OPTIONBYTE_NSBOOTADDR1 \
                                                                       | OPTIONBYTE_OEMKEY1 | OPTIONBYTE_OEMKEY2 | OPTIONBYTE_OTP_PAGE5 \
                                                                       | OPTIONBYTE_OTP_PAGE6_0_31 | OPTIONBYTE_OTP_PAGE6_32_63 \
                                                                       | OPTIONBYTE_OTP_PAGE7_0_31 | OPTIONBYTE_OTP_PAGE7_32_63)))

#define IS_FLASH_TYPEPROGRAM(__VALUE__)               ((__VALUE__) == FLASH_TYPEPROGRAM_PAGE)

#define IS_OB_WRPAREA(__VALUE__)                      (((__VALUE__) == OB_WRP_BANK0_BLOCK_0) || \
                                                       ((__VALUE__) == OB_WRP_BANK0_BLOCK_1) || \
                                                       ((__VALUE__) == OB_WRP_BANK0_BLOCK_2) || \
                                                       ((__VALUE__) == OB_WRP_BANK0_BLOCK_3) || \
                                                       ((__VALUE__) == OB_WRP_BANK0_BLOCK_4) || \
                                                       ((__VALUE__) == OB_WRP_BANK0_BLOCK_5) || \
                                                       ((__VALUE__) == OB_WRP_BANK0_BLOCK_6) || \
                                                       ((__VALUE__) == OB_WRP_BANK1_BLOCK_0) || \
                                                       ((__VALUE__) == OB_WRP_BANK1_BLOCK_1) || \
                                                       ((__VALUE__) == OB_WRP_BANK1_BLOCK_2) || \
                                                       ((__VALUE__) == OB_WRP_BANK1_BLOCK_3) || \
                                                       ((__VALUE__) == OB_WRP_BANK1_BLOCK_4) || \
                                                       ((__VALUE__) == OB_WRP_BANK1_BLOCK_5) || \
                                                       ((__VALUE__) == OB_WRP_BANK1_BLOCK_6) || \
                                                       ((__VALUE__) == OB_WRP_BANK1_BLOCK_7))

#define IS_OB_BOOT_LOCK(__VALUE__)                    (((__VALUE__) == OB_BOOT_LOCK_ENABLE) || \
                                                       ((__VALUE__) == OB_BOOT_LOCK_DISABLE))

#define IS_OB_RDP_LEVEL(__LEVEL__)                     (((__LEVEL__) == OB_RDP_LEVEL_0) || \
                                                        ((__LEVEL__) == OB_RDP_LEVEL_1) || \
                                                        ((__LEVEL__) == OB_RDP_LEVEL_2))



#define IS_OB_USER_CONFIG(__TYPE__,__CONFIG__)         ((~(__TYPE__) & (__CONFIG__)) == 0x00U)

#define IS_OB_USER_STOP(__VALUE__)                    (((__VALUE__) == OB_STOP_RST) || \
                                                       ((__VALUE__) == OB_STOP_NORST))

#define IS_OB_USER_STANDBY(__VALUE__)                 (((__VALUE__) == OB_STANDBY_RST) || \
                                                       ((__VALUE__) == OB_STANDBY_NORST))

#define IS_OB_USER_IWDG(__VALUE__)                    (((__VALUE__) == OB_IWDG_HW) || \
                                                       ((__VALUE__) == OB_IWDG_SW))

#define IS_OB_USER_IWDG_STOP(__VALUE__)               (((__VALUE__) == OB_IWDG_STOP_FREEZE) || \
                                                       ((__VALUE__) == OB_IWDG_STOP_RUN))

#define IS_OB_USER_IWDG_STDBY(__VALUE__)              (((__VALUE__) == OB_IWDG_STDBY_FREEZE) || \
                                                       ((__VALUE__) == OB_IWDG_STDBY_RUN))

#define IS_OB_USER_WWDG(__VALUE__)                    (((__VALUE__) == OB_WWDG_HW) || \
                                                       ((__VALUE__) == OB_WWDG_SW))
                                                       
#define IS_OB_USER_BFB(__VALUE__)                     (((__VALUE__) == OB_BFB_START_BANK0) || \
                                                       ((__VALUE__) == OB_BFB_START_BANK1))

#define IS_OB_USER_BOOT1(__VALUE__)                   (((__VALUE__) == OB_BOOT1_SRAM) || \
                                                       ((__VALUE__) == OB_BOOT1_SYSTEM))

#define IS_OB_USER_SWBOOT0(__VALUE__)                 (((__VALUE__) == OB_BOOT0_FROM_OB) || \
                                                       ((__VALUE__) == OB_BOOT0_FROM_PIN))

#define IS_OB_USER_BOOT0(__VALUE__)                   (((__VALUE__) == OB_NBOOT0_RESET) || \
                                                       ((__VALUE__) == OB_NBOOT0_SET))


#define IS_FLASH_LATENCY(__LATENCY__)                  (((__LATENCY__) == FLASH_LATENCY_0)  || \
                                                        ((__LATENCY__) == FLASH_LATENCY_1)  || \
                                                        ((__LATENCY__) == FLASH_LATENCY_3)  || \
                                                        ((__LATENCY__) == FLASH_LATENCY_4)  || \
                                                        ((__LATENCY__) == FLASH_LATENCY_5)  || \
                                                        ((__LATENCY__) == FLASH_LATENCY_6)  || \
                                                        ((__LATENCY__) == FLASH_LATENCY_7))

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

#endif /* __PY32H859_HAL_FLASH_H */

/************************ (C) COPYRIGHT Puya *****END OF FILE******************/
