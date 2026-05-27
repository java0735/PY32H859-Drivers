/**
  ******************************************************************************
  * @file    py32h859_ll_fsmc.h
  * @author  MCU Application Team
  * @brief   Header file of FSMC HAL module.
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
#ifndef PY32H859_LL_FSMC_H
#define PY32H859_LL_FSMC_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "py32h859_hal_def.h"

/** @addtogroup PY32H859_LL_Driver
  * @{
  */

/** @addtogroup FSMC_LL
  * @{
  */
/** @defgroup FSMC_LL_Private_Macros FSMC Private Macros
  * @{
  */
/** @addtogroup SMC_LL_Private_Macros SMC Private Macros
  * @{
  */
#define IS_SMC_NORSRAM_CS(__CS__) (((__CS__) == SMC_NORSRAM_CHIP_SELECT1) || \
                                   ((__CS__) == SMC_NORSRAM_CHIP_SELECT2))
#define IS_SMC_NORSRAM_COMMAND_TYPE(__TYPE__) (((__TYPE__) == SMC_CMD_UPDATE_REGS_AND_AXI     ) || \
                                               ((__TYPE__) == SMC_CMD_MODE_REG                ) || \
                                               ((__TYPE__) == SMC_CMD_UPDATE_REGS             ) || \
                                               ((__TYPE__) == SMC_CMD_MODE_REG_AND_UPDATE_REGS))
#define IS_SMC_NORSRAM_ADDRESS(__ADDRESS__) ((__ADDRESS__) <= 0x000FFFFFU)
#define IS_SMC_NORSRAM_MEMORY(__MEMORY__) (((__MEMORY__) == SMC_MEMORY_TYPE_SRAM) || \
                                           ((__MEMORY__) == SMC_MEMORY_TYPE_NOR))
#define IS_SMC_NORSRAM_MEMORY_WIDTH(__WIDTH__) (((__WIDTH__) == SMC_NORSRAM_MEM_BUS_WIDTH_8)  || \
                                                ((__WIDTH__) == SMC_NORSRAM_MEM_BUS_WIDTH_16))
#define IS_SMC_NORSRAM_READ_BURSTLENGTH(__LENGTH__) (((__LENGTH__) == SMC_READ_BURST_LENGTH_BEAT_1    ) || \
                                                     ((__LENGTH__) == SMC_READ_BURST_LENGTH_BEAT_4    ) || \
                                                     ((__LENGTH__) == SMC_READ_BURST_LENGTH_BEAT_8    ) || \
                                                     ((__LENGTH__) == SMC_READ_BURST_LENGTH_BEAT_16   ) || \
                                                     ((__LENGTH__) == SMC_READ_BURST_LENGTH_BEAT_32   ) || \
                                                     ((__LENGTH__) == SMC_READ_BURST_LENGTH_CONTINUOUS))
#define IS_SMC_NORSRAM_WRITE_BURSTLENGTH(__LENGTH__) (((__LENGTH__) == SMC_WRITE_BURST_LENGTH_BEAT_1    ) || \
                                                      ((__LENGTH__) == SMC_WRITE_BURST_LENGTH_BEAT_4    ) || \
                                                      ((__LENGTH__) == SMC_WRITE_BURST_LENGTH_BEAT_8    ) || \
                                                      ((__LENGTH__) == SMC_WRITE_BURST_LENGTH_BEAT_16   ) || \
                                                      ((__LENGTH__) == SMC_WRITE_BURST_LENGTH_BEAT_32   ) || \
                                                      ((__LENGTH__) == SMC_WRITE_BURST_LENGTH_CONTINUOUS))
#define IS_SMC_NORSRAM_ADDRESS_VALID_SIGNAL(__SIGNAL__) (((__SIGNAL__) == SMC_ADDRESS_VALID_SIGNAL_DISABLE) || \
                                                         ((__SIGNAL__) == SMC_ADDRESS_VALID_SIGNAL_ENABLE))
#define IS_SMC_NORSRAM_BYTE_LANE_STROBE(__STROBE__) (((__STROBE__) == SMC_BYTE_LANE_STROBE_EQUAL_CHIP_SELECT_TIMING) || \
                                                     ((__STROBE__) == SMC_BYTE_LANE_STROBE_EQUAL_WRITE_ENABLE_TIMING))
#define IS_SMC_NORSRAM_BURST_ALIGN(__ALIGN__) (((__ALIGN__) == SMC_BURST_ALIGN_BEAT_ANY) || \
                                               ((__ALIGN__) == SMC_BURST_ALIGN_BEAT_32 ) || \
                                               ((__ALIGN__) == SMC_BURST_ALIGN_BEAT_64 ) || \
                                               ((__ALIGN__) == SMC_BURST_ALIGN_BEAT_128) || \
                                               ((__ALIGN__) == SMC_BURST_ALIGN_BEAT_256))
#define IS_SMC_NORSRAM_TRC_TIME(__TIME__)   (((__TIME__) >= 2U) && ((__TIME__) <= 15U))
#define IS_SMC_NORSRAM_TWC_TIME(__TIME__)   (((__TIME__) >= 2U) && ((__TIME__) <= 15U))
#define IS_SMC_NORSRAM_TCEOE_TIME(__TIME__) (((__TIME__) >= 1U) && ((__TIME__) <= 7U))
#define IS_SMC_NORSRAM_TWP_TIME(__TIME__)   (((__TIME__) >= 1U) && ((__TIME__) <= 7U))
#define IS_SMC_NORSRAM_TPC_TIME(__TIME__)   (((__TIME__) >= 1U) && ((__TIME__) <= 7U))
#define IS_SMC_NORSRAM_TTR_TIME(__TIME__)   (((__TIME__) >= 1U) && ((__TIME__) <= 7U))
#define IS_SMC_NORSRAM_WE_TIME(__TIME__)    (((__TIME__) == SMC_WRITE_ENABLE_SIGNAL_DELAY_CYCLE_2) || \
                                             ((__TIME__) == SMC_WRITE_ENABLE_SIGNAL_DELAY_CYCLE_0))
#define IS_SMC_NORSRAM_DEVICE(__INSTANCE__) ((__INSTANCE__) == SMC)
#define IS_SMC_NAND_CS(__CS__) (((__CS__) == SMC_NAND_CHIP_SELECT1) || \
                                ((__CS__) == SMC_NAND_CHIP_SELECT2))
#define IS_SMC_NAND_MEMORY_WIDTH(__WIDTH__) (((__WIDTH__) == SMC_NAND_MEM_BUS_WIDTH_8) || \
                                             ((__WIDTH__) == SMC_NAND_MEM_BUS_WIDTH_16))
#define IS_SMC_NAND_TRC_TIME(__TIME__)  ((__TIME__) >= 2U) && ((__TIME__) <= 15U)
#define IS_SMC_NAND_TWC_TIME(__TIME__)  ((__TIME__) >= 2U) && ((__TIME__) <= 15U)
#define IS_SMC_NAND_TREA_TIME(__TIME__) ((__TIME__) >= 1U) && ((__TIME__) <= 7U)
#define IS_SMC_NAND_TWP_TIME(__TIME__)  ((__TIME__) >= 1U) && ((__TIME__) <= 7U)
#define IS_SMC_NAND_TCLR_TIME(__TIME__) ((__TIME__) >= 0U) && ((__TIME__) <= 7U)
#define IS_SMC_NAND_TAR_TIME(__TIME__)  ((__TIME__) >= 0U) && ((__TIME__) <= 7U)
#define IS_SMC_NAND_TRR_TIME(__TIME__)  ((__TIME__) >= 0U) && ((__TIME__) <= 15U)

#define IS_SMC_NAND_ECC_MODE(__MODE__) (((__MODE__) == SMC_NAND_ECC_MODE_BYPASS) || \
                                        ((__MODE__) == SMC_NAND_ECC_MODE_BUS   ) || \
                                        ((__MODE__) == SMC_NAND_ECC_MODE_MEMORY))
#define IS_SMC_NAND_ECC_PAGE_SIZE(__SIZE__) (((__SIZE__) == SMC_NAND_ECC_PAGE_SIZE_NONE    ) || \
                                             ((__SIZE__) == SMC_NAND_ECC_PAGE_SIZE_512BYTE ) || \
                                             ((__SIZE__) == SMC_NAND_ECC_PAGE_SIZE_1024BYTE) || \
                                             ((__SIZE__) == SMC_NAND_ECC_PAGE_SIZE_2048BYTE))
#define IS_SMC_NAND_ECC_READ_MODE(__MODE__) (((__MODE__) == SMC_NAND_ECC_READ_MODE_BLOCK) || \
                                             ((__MODE__) == SMC_NAND_ECC_READ_MODE_PAGE ))
#define IS_SMC_NAND_ECC_JUMP(__MODE__) (((__MODE__) == SMC_NAND_ECC_JUMP_DISABLE      ) || \
                                        ((__MODE__) == SMC_NAND_ECC_JUMP_COLUMN_CHANGE) || \
                                        ((__MODE__) == SMC_NAND_ECC_JUMP_FULL_COMMAND ))
#define IS_SMC_NAND_ECC_IGNORE_A8(__IGNORE__) (((__IGNORE__) == SMC_NAND_ECC_A8_IGNORE_DISABLE) || \
                                               ((__IGNORE__) == SMC_NAND_ECC_A8_IGNORE_DISABLE))
#define IS_SMC_NAND_ECC_EXTRA_BLOCK(__BLOCK__) (((__BLOCK__) == SMC_NAND_ECC_EXTRA_BLOCK_DISABLE) || \
                                                ((__BLOCK__) == SMC_NAND_ECC_EXTRA_BLOCK_ENABLE))
#define IS_SMC_NAND_ECC_EXTRA_BLOCK_SIZE(__SIZE__) (((__SIZE__) == SMC_NAND_ECC_EXTRA_BLOCK_SIZE_4BYTE ) || \
                                                    ((__SIZE__) == SMC_NAND_ECC_EXTRA_BLOCK_SIZE_8BYTE ) || \
                                                    ((__SIZE__) == SMC_NAND_ECC_EXTRA_BLOCK_SIZE_16BYTE) || \
                                                    ((__SIZE__) == SMC_NAND_ECC_EXTRA_BLOCK_SIZE_32BYTE))

#define IS_SMC_NAND_ECC_COMMAND(__COMMAND__) ((__COMMAND__) <= 0xFFU)

#define IS_SMC_NAND_ECC_COMMAND_VALID(__VALID__) (((__VALID__) == SMC_NAND_ECC_READ_END_COMMAND_INVALID) || \
                                                  ((__VALID__) == SMC_NAND_ECC_READ_END_COMMAND_INVALID) || \
                                                  ((__VALID__) == SMC_NAND_ECC_JUMP_READ_END_COMMAND_INVALID) || \
                                                  ((__VALID__) == SMC_NAND_ECC_JUMP_READ_END_COMMAND_VALID))

#define IS_SMC_NAND_ECC_BLOCK(__NUMBER__) (((__NUMBER__) >= 1U) && ((__NUMBER__) <= 5U))
#define IS_SMC_NAND_DEVICE(__INSTANCE__) ((__INSTANCE__) == SMC)
/**
  * @}
  */
/** @addtogroup SMC_LL_Private_Macros SMC Private Macros
  * @{
  */
#define IS_DMC_READPIPE_DELAY(__DELAY__) (((__DELAY__) == DMC_SDRAM_RPIPE_DELAY_0) || \
                                          ((__DELAY__) == DMC_SDRAM_RPIPE_DELAY_1) || \
                                          ((__DELAY__) == DMC_SDRAM_RPIPE_DELAY_2) || \
                                          ((__DELAY__) == DMC_SDRAM_RPIPE_DELAY_3) || \
                                          ((__DELAY__) == DMC_SDRAM_RPIPE_DELAY_4) || \
                                          ((__DELAY__) == DMC_SDRAM_RPIPE_DELAY_5) || \
                                          ((__DELAY__) == DMC_SDRAM_RPIPE_DELAY_6) || \
                                          ((__DELAY__) == DMC_SDRAM_RPIPE_DELAY_7))
#define IS_DMC_COMMAND_MODE(__COMMAND__) (((__COMMAND__) == DMC_SDRAM_CMD_NORMAL_MODE     ) || \
                                          ((__COMMAND__) == DMC_SDRAM_CMD_INITIALIZE_MODE ) || \
                                          ((__COMMAND__) == DMC_SDRAM_CMD_LOAD_MODE       ) || \
                                          ((__COMMAND__) == DMC_SDRAM_CMD_SELFREFRESH_MODE) || \
                                          ((__COMMAND__) == DMC_SDRAM_CMD_POWERDOWN_MODE  ))
#define IS_DMC_EXITSELFREFRESH_DELAY(__DELAY__) (((__DELAY__) > 0U) && ((__DELAY__) <= 512U))
#define IS_DMC_SELFREFRESH_TIME(__TIME__) (((__TIME__) > 0U) && ((__TIME__) <= 16U))
#define IS_DMC_ROWCYCLE_DELAY(__DELAY__) (((__DELAY__) > 0U) && ((__DELAY__) <= 16U))
#define IS_DMC_WRITE_RECOVERY_TIME(__TIME__) (((__TIME__) > 0U) && ((__TIME__) <= 4U))
#define IS_DMC_RP_DELAY(__DELAY__) (((__DELAY__) > 0U) && ((__DELAY__) <= 8U))
#define IS_DMC_RCD_DELAY(__DELAY__) (((__DELAY__) > 0U) && ((__DELAY__) <= 8U))
#define IS_DMC_RCAR_DELAY(__DELAY__) (((__DELAY__) > 0U) && ((__DELAY__) <= 16U))
#define IS_DMC_AUTOREFRESH_NUMBER(__NUMBER__) (((__NUMBER__) > 0U) && ((__NUMBER__) <= 16U))
#define IS_DMC_CLOCK_CYCLE_NUMBER(__NUMBER__) (((__NUMBER__) > 0U) && ((__NUMBER__) <= 65535U))
#define IS_DMC_REFRESH_RATE(__RATE__) ((__RATE__) <= 65535U)
#define IS_DMC_SDRAM_DEVICE(__INSTANCE__) ((__INSTANCE__) == DMC)
#define IS_DMC_COLUMNBITS_NUMBER(__COLUMN__) (((__COLUMN__) == DMC_SDRAM_COLUMN_BITS_NUM_8 ) || \
                                              ((__COLUMN__) == DMC_SDRAM_COLUMN_BITS_NUM_9 ) || \
                                              ((__COLUMN__) == DMC_SDRAM_COLUMN_BITS_NUM_10) || \
                                              ((__COLUMN__) == DMC_SDRAM_COLUMN_BITS_NUM_11) || \
                                              ((__COLUMN__) == DMC_SDRAM_COLUMN_BITS_NUM_12) || \
                                              ((__COLUMN__) == DMC_SDRAM_COLUMN_BITS_NUM_13) || \
                                              ((__COLUMN__) == DMC_SDRAM_COLUMN_BITS_NUM_14) || \
                                              ((__COLUMN__) == DMC_SDRAM_COLUMN_BITS_NUM_15) || \
                                              ((__COLUMN__) == DMC_SDRAM_COLUMN_BITS_NUM_16))
#define IS_DMC_ROWBITS_NUMBER(__ROW__) (((__ROW__) == DMC_SDRAM_ROW_BITS_NUM_11) || \
                                        ((__ROW__) == DMC_SDRAM_ROW_BITS_NUM_12) || \
                                        ((__ROW__) == DMC_SDRAM_ROW_BITS_NUM_13) || \
                                        ((__ROW__) == DMC_SDRAM_ROW_BITS_NUM_14) || \
                                        ((__ROW__) == DMC_SDRAM_ROW_BITS_NUM_15) || \
                                        ((__ROW__) == DMC_SDRAM_ROW_BITS_NUM_16))
#define IS_DMC_INTERNALBANK_NUMBER(__NUMBER__) (((__NUMBER__) == DMC_SDRAM_INTERN_BANKS_NUM_2) || \
                                                ((__NUMBER__) == DMC_SDRAM_INTERN_BANKS_NUM_4))
#define IS_DMC_CAS_LATENCY(__LATENCY__) (((__LATENCY__) == DMC_SDRAM_CAS_LATENCY_1) || \
                                         ((__LATENCY__) == DMC_SDRAM_CAS_LATENCY_2) || \
                                         ((__LATENCY__) == DMC_SDRAM_CAS_LATENCY_3) || \
                                         ((__LATENCY__) == DMC_SDRAM_CAS_LATENCY_4))
#define IS_DMC_TRIGGER_EDGE(__EDGE__) (((__EDGE__) == DMC_SDRAM_TRIGGER_EDGE_RISING ) || \
                                       ((__EDGE__) == DMC_SDRAM_TRIGGER_EDGE_FALLING))
#define IS_DMC_PRECHARGE_DELAY(__DELAY__) (((__DELAY__) == DMC_SDRAM_PRECHARGE_DELAY_DISABLE) || \
                                           ((__DELAY__) == DMC_SDRAM_PRECHARGE_DELAY_ENABLE ))

#define IS_DMC_REFRESH_BEFORE_SELF_REFRESH(__NUMBER__) (((__NUMBER__) == DMC_SDRAM_REFRESH_ROW_ONE) || \
                                                        ((__NUMBER__) == DMC_SDRAM_REFRESH_ROW_ALL))

#define IS_DMC_REFRESH_AFTER_SELF_REFRESH(__NUMBER__)  (((__NUMBER__) == DMC_SDRAM_REFRESH_ROW_ONE) || \
                                                        ((__NUMBER__) == DMC_SDRAM_REFRESH_ROW_ALL))

#define IS_DMC_OPEN_BANK_NUMBER(__NUMBER__)  (((__NUMBER__) == DMC_SDRAM_OPEN_BANK_NUM_1) || \
                                              ((__NUMBER__) == DMC_SDRAM_OPEN_BANK_NUM_2) || \
                                              ((__NUMBER__) == DMC_SDRAM_OPEN_BANK_NUM_3) || \
                                              ((__NUMBER__) == DMC_SDRAM_OPEN_BANK_NUM_4))

#define IS_DMC_SDRAM_BASE_ADDRESS(__ADDRESS__) ((__ADDRESS__) >= DMC_DEVICE_BASE)

#define IS_DMC_SDRAM_SIZE(__SIZE__) (((__SIZE__) == DMC_SDRAM_SIZE_NONE ) || \
                                     ((__SIZE__) == DMC_SDRAM_SIZE_64KB ) || \
                                     ((__SIZE__) == DMC_SDRAM_SIZE_128KB) || \
                                     ((__SIZE__) == DMC_SDRAM_SIZE_256KB) || \
                                     ((__SIZE__) == DMC_SDRAM_SIZE_512KB) || \
                                     ((__SIZE__) == DMC_SDRAM_SIZE_1MB  ) || \
                                     ((__SIZE__) == DMC_SDRAM_SIZE_2MB  ) || \
                                     ((__SIZE__) == DMC_SDRAM_SIZE_4MB  ) || \
                                     ((__SIZE__) == DMC_SDRAM_SIZE_8MB  ) || \
                                     ((__SIZE__) == DMC_SDRAM_SIZE_16MB ) || \
                                     ((__SIZE__) == DMC_SDRAM_SIZE_32MB ) || \
                                     ((__SIZE__) == DMC_SDRAM_SIZE_64MB ) || \
                                     ((__SIZE__) == DMC_SDRAM_SIZE_128MB))
/**
  * @}
  */
/**
  * @}
  */
/* Exported typedef ----------------------------------------------------------*/

/** @defgroup FSMC_LL_Exported_typedef FSMC Exported Types
  * @{
  */
typedef struct
{
  uint32_t ChipSelect;                       /*!< Specifies the memory device that will be used.
                                                  This parameter can be a value of @ref SMC_NORSRAM_Chip_Select */
  uint32_t CommandType;                      /*!< Specifies the SMC controller command type.
                                                  This parameter can be a value of @ref SMC_Controller_Command_Type */
  uint32_t Address;                          /*!< Specifies the Address.
                                                  When CommandType is SMC_CMD_UPDATE_REGS_AND_AXI, this parameter can be a number between 
                                                  Min_Data = 0 and Max_Data = 0xFFFF; when CommandType is SMC_CMD_MODE_REG or 
                                                  SMC_CMD_MODE_REG_AND_UPDATE_REGS, this parameter can be a number between Min_Data = 0 
                                                  and Max_Data = 0xFFFFF; when CommandType is SMC_CMD_UPDATE_REGS, this parameter is 
                                                  invalid and it is recommended to assign a value of 0 */
}SMC_CommandTypeDef;
/**
  * @brief  SMC NORSRAM Configuration Structure definition
  */
typedef struct
{
  uint32_t MemoryType;           /*!< Specifies the type of external memory attached to
                                      the corresponding memory device.
                                      This parameter can be a value of @ref SMC_Memory_Type */
  uint32_t MemoryDataWidth;      /*!< Specifies the external memory device width.
                                      This parameter can be a value of @ref SMC_NORSRAM_Data_Width */
  uint32_t ReadBurstLength;      /*!< Specifies the read burst length.
                                      This parameter can be a value of @ref SMC_Read_Burst_Length */
  uint32_t WriteBurstLength;     /*!< Specifies the write burst length.
                                      This parameter can be a value of @ref SMC_Write_Burst_Length */
  uint32_t AddressValidSignal;   /*!< Enables or disables the wait state insertion via address valid signal.
                                      This parameter can be a value of @ref SMC_Address_Valid_Signal */
  uint32_t ByteLaneStrobe;       /*!< Specifies the Byte Lane Strobe timing.
                                      This parameter can be a value of @ref SMC_Byte_Lane_Strobe */
  uint32_t BurstAlign;           /*!< Specifies the Burst align.
                                      This parameter can be a value of @ref SMC_Burst_Align */
  SMC_CommandTypeDef  Command;
}SMC_NORSRAM_InitTypeDef;

/**
  * @brief  SMC NORSRAM Timing parameters structure definition
  */
typedef struct
{
  uint32_t TRCTime  ;  /*!< Defines the number of BUSCLK cycles to configure
                            the duration of the read cycle time.
                            This parameter can be a value between Min_Data = 2 and Max_Data = 15. */
  uint32_t TWCTime  ;  /*!< Defines the number of BUSCLK cycles to configure
                            the duration of the write cycle time.
                            This parameter can be a value between Min_Data = 2 and Max_Data = 15. */
  uint32_t TCEOETime;  /*!< Define the number of BUSCLK cycles used to configure 
                            delay between CE low and OE low.
                            This parameter can be a value between Min_Data = 1 and Max_Data = 7. */
  uint32_t TWPTime  ;  /*!< Defines the number of BUSCLK cycles to configure
                            the duration of the WE low time.
                            This parameter can be a value between Min_Data = 1 and Max_Data = 7. */
  uint32_t TPCTime  ;  /*!< Define the number of BUSCLK cycles used to configure 
                            the page cycle time.
                            This parameter can be a value between Min_Data = 1 and Max_Data = 7. */
  uint32_t TTRTime  ;  /*!< Define the number of BUSCLK cycles used to configure 
                            the turnaround time.
                            This parameter can be a value between Min_Data = 1 and Max_Data = 7. */
  uint32_t WETime;     /*!< Define the number of BUSCLK cycles used to configure 
                            delay between CE low and WE low.
                            This parameter can be a value of @ref SMC_Write_Enable_Signal */
  SMC_CommandTypeDef  Command;
}SMC_NORSRAM_TimingTypeDef;

/**
  * @brief  SMC NAND Configuration Structure definition
  */
typedef struct
{
  uint32_t ChipSelect;         /*!< Specifies the memory device that will be used.
                                    This parameter can be a value of @ref SMC_NAND_Chip_Select */
  uint32_t MemoryDataWidth;    /*!< Specifies the external memory device width.
                                    This parameter can be a value of @ref SMC_NAND_Data_Width */
}SMC_NAND_InitTypeDef;

/**
  * @brief  SMC NAND ECC Configuration Structure definition
  */
typedef struct
{
  uint32_t ECCMode;              /*!< Specifies the NAND ECC mode.
                                      This parameter can be a value of @ref SMC_NAND_ECC_Mode */
  uint32_t ECCPageSize;          /*!< Specifies the NAND ECC page size.
                                      This parameter can be a value of @ref SMC_NAND_ECC_Page_Size */
  uint32_t ECCReadMode;          /*!< Specifies the NAND ECC read mode.
                                      This parameter can be a value of @ref SMC_NAND_ECC_Read_Mode */
  uint32_t ECCJump;              /*!< Specifies the NAND ECC jump mode.
                                      This parameter can be a value of @ref SMC_NAND_ECC_Jump_Mode */
  uint32_t ECCIgnoreA8;          /*!< Specifies the NAND ECC ignore A8.
                                      This parameter can be a value of @ref SMC_NAND_ECC_Ignore_A8 */
  uint32_t ECCExtraBlock;        /*!< Specifies the NAND ECC extra block.
                                      This parameter can be a value of @ref SMC_NAND_ECC_Extra_Block */
  uint32_t ECCExtraBlockSize;    /*!< Specifies the NAND ECC extra block size.
                                      This parameter can be a value of @ref SMC_NAND_ECC_Extra_Block_Size */
}SMC_NAND_ECCTypeDef;

/**
  * @brief  SMC NAND ECC Command Structure definition
  */
typedef struct
{
  uint32_t ECCCommandWrite;        /*!< Define the NAND ECC write command value (default is 0x80).*/
  uint32_t ECCCommandRead;         /*!< Define the NAND ECC read command value (default is 0x00).*/
  uint32_t ECCCommandReadEnd;      /*!< Define the NAND ECC read end command value (default is 0x30).*/
  uint32_t ECCCommandReadEndValid; /*!< Specifies whether the NAND ECC read end command is valid or not.
                                        This parameter can be a value of @ref SMC_NAND_ECC_Read_End_Command_Valid */
}SMC_NAND_ECC_CommandTypeDef;

/**
  * @brief  SMC NAND ECC Jump Command Structure definition
  */
typedef struct
{
  uint32_t ECCJumpCommandWrite;        /*!< Define the NAND ECC jump write command value (default is 0x85).*/
  uint32_t ECCJumpCommandRead;         /*!< Define the NAND ECC jump read command value (default is 0x05).*/
  uint32_t ECCJumpCommandReadEnd;      /*!< Define the NAND ECC jump read end command value (default is 0xE0).*/
  uint32_t ECCJumpCommandReadEndValid; /*!< Specifies whether the NAND ECC jump read end command is valid or not.
                                            This parameter can be a value of @ref SMC_NAND_ECC_Jump_Read_End_Command_Valid */
}SMC_NAND_ECC_Jump_CommandTypeDef;

/**
  * @brief  SMC NAND Timing parameters structure definition
  */
typedef struct
{
  uint32_t TRCTime    ;    /*!< Defines the number of BUSCLK cycles to configure
                                the duration of the read cycle time.
                                This parameter can be a value between Min_Data = 2 and Max_Data = 15. */
  uint32_t TWCTime    ;    /*!< Defines the number of BUSCLK cycles to configure
                                the duration of the write cycle time.
                                This parameter can be a value between Min_Data = 2 and Max_Data = 15. */
  uint32_t TREATime   ;    /*!< Defines the number of BUSCLK cycles to configure
                                delay between CE low and RE low.
                                This parameter can be a value between Min_Data = 1 and Max_Data = 7. */
  uint32_t TWPTime    ;    /*!< Defines the number of BUSCLK cycles to configure
                                the duration of the WE low time.
                                This parameter can be a value between Min_Data = 1 and Max_Data = 7. */
  uint32_t TCLRTime   ;    /*!< Defines the number of BUSCLK cycles to configure
                                delay between command latch low and RE low.
                                This parameter can be a value between Min_Data = 0 and Max_Data = 7. */
  uint32_t TARTime    ;    /*!< Defines the number of BUSCLK cycles to configure
                                delay between address latch low and RE low.
                                This parameter can be a value between Min_Data = 0 and Max_Data = 7. */
  uint32_t TRRTime    ;    /*!< Defines the number of BUSCLK cycles to configure
                                delay between ready low and RE low.
                                This parameter can be a value between Min_Data = 0 and Max_Data = 15. */
}SMC_NAND_TimingTypeDef;

/**
  * @brief  DMC SDRAM Configuration Structure definition
  */
typedef struct
{
  uint32_t ColumnBitsNumber;            /*!< Defines the number of bits of column address.
                                             This parameter can be a value of @ref DMC_SDRAM_Column_Bits_number. */
  uint32_t RowBitsNumber;               /*!< Defines the number of bits of row address.
                                             This parameter can be a value of @ref DMC_SDRAM_Row_Bits_number.    */
  uint32_t TriggerEdge;                 /*!< Defines of trigger edge for DMC output control signal.
                                             This parameter can be a value of @ref DMC_SDRAM_Trigger_Edge.   */
  uint32_t InternalBankNumber;          /*!< Defines the number of the device's internal banks.
                                             This parameter can be of @ref DMC_SDRAM_Internal_Banks_Number.      */
  uint32_t CASLatency;                  /*!< Defines the SDRAM CAS latency in number of memory clock cycles.
                                             This parameter can be a value of @ref DMC_SDRAM_CAS_Latency.        */
  uint32_t ReadPipeDelay;               /*!< Define the delay in system clock cycles on read data path.
                                             This parameter can be a value of @ref DMC_SDRAM_Read_Pipe_Delay.    */
  uint32_t PrechargeDelay;              /*!< Enable the precharge operation delay of SDRAM device.
                                             This parameter can be a value of @ref DMC_SDRAM_Precharge_Delay.   */
  uint32_t RefreshBeforeSelfRefresh;    /*!< Defines the number of refreshes done before putting SDRAM into 
                                             self-refresh mode.
                                             This parameter can be of @ref DMC_SDRAM_Refresh_Row_Number.      */
  uint32_t RefreshAfterSelfRefresh;     /*!< Defines the number of refreshes done after SDRAM is taken out of 
                                             self-refresh mode.
                                             This parameter can be of @ref DMC_SDRAM_Refresh_Row_Number.      */
  uint32_t OpenBanksBumber;             /*!< Defines the number of SDRAM internal banks to be open at any time.
                                             This parameter can be of @ref DMC_SDRAM_Open_Bank_Number.      */
}DMC_SDRAM_InitTypeDef;

/**
  * @brief  DMC SDRAM Chip Select Structure definition
  */
typedef struct
{
  uint32_t ChipSelect1BaseAddress;      /*!< Defines the base address of SDRAM Chip select 1.
                                             This parameter must be within the storage area specified by DMC, 
                                             and the lower 16 bits of this parameter must be 0 (default value 
                                             is 0x90000000). */
  uint32_t ChipSelect1Size;             /*!< Defines the size of SDRAM Chip select 1.
                                             This parameter can be of @ref DMC_SDRAM_Size.      */
  uint32_t ChipSelect2BaseAddress;      /*!< Defines the base address of SDRAM Chip select 2.
                                             This parameter must be within the storage area specified by DMC, 
                                             and the lower 16 bits of this parameter must be 0 (default value 
                                             is 0x98000000). */
  uint32_t ChipSelect2Size;             /*!< Defines the size of SDRAM Chip select 2.
                                             This parameter can be of @ref DMC_SDRAM_Size.      */
}DMC_SDRAM_Chip_SelectTypeDef;

/**
  * @brief DMC SDRAM Timing parameters structure definition
  */
typedef struct
{
  uint32_t ExitSelfRefreshDelay;         /*!< Defines the delay from releasing the self refresh command to
                                              issuing the Activate command in number of memory clock cycles.
                                              This parameter can be a value between Min_Data = 1 and Max_Data = 512  */
  uint32_t SelfRefreshTime;              /*!< Defines the minimum Self Refresh period in number of memory clock
                                              cycles.
                                              This parameter can be a value between Min_Data = 1 and Max_Data = 16  */
  uint32_t RowCycleDelay;                /*!< Defines the delay between the Refresh command and the Activate command
                                              and the delay between two consecutive Refresh commands in number of
                                              memory clock cycles.
                                              This parameter can be a value between Min_Data = 1 and Max_Data = 16  */
  uint32_t WriteRecoveryTime;            /*!< Defines the Write recovery Time in number of memory clock cycles.
                                              This parameter can be a value between Min_Data = 1 and Max_Data = 4  */
  uint32_t RPDelay;                      /*!< Defines the delay between a Precharge Command and an other command
                                              in number of memory clock cycles.
                                              This parameter can be a value between Min_Data = 1 and Max_Data = 8  */
  uint32_t RCDDelay;                     /*!< Defines the delay between the Activate Command and a Read/Write
                                              command in number of memory clock cycles.
                                              This parameter can be a value between Min_Data = 1 and Max_Data = 8  */
  uint32_t RCARDelay;                    /*!< Defines the Auto-refresh period and minimum time between two 
                                              auto-refresh commandsin number of memory clock cycles.
                                              This parameter can be a value between Min_Data = 1 and Max_Data = 16  */
}DMC_SDRAM_TimingTypeDef;

/**
  * @}
  */

/* Exported constants --------------------------------------------------------*/
/** @addtogroup FSMC_LL_Exported_Constants FSMC Exported Constants
  * @{
  */
/* Defines used for Flags */
#define SR_REG_INDEX                     ((uint8_t)1)
#define ECCSR_REG_INDEX                  ((uint8_t)2)

/* Defines used for Flags */
#define IER_REG_INDEX                    ((uint8_t)3)
#define ECCCFGR_REG_INDEX                ((uint8_t)4)

#define NAND_FLAG_MASK                   ((uint8_t)0x1F)
#define NAND_IT_MASK                     ((uint8_t)0x1F)

/** @defgroup SMC_NORSRAM_Chip_Select SMC NORSRAM Chip Select
  * @{
  */
#define SMC_NORSRAM_CHIP_SELECT1           0x00000000UL
#define SMC_NORSRAM_CHIP_SELECT2           SMC_CMDR_CS_0
/**
  * @}
  */

/** @defgroup SMC_NAND_Chip_Select SMC NAND Chip Select
  * @{
  */
#define SMC_NAND_CHIP_SELECT1              (SMC_CMDR_CS_2)
#define SMC_NAND_CHIP_SELECT2              (SMC_CMDR_CS_2 | SMC_CMDR_CS_0)
/**
  * @}
  */

/** @defgroup SMC_Controller_Command_Type SMC Controller Command Type
  * @{
  */
#define SMC_CMD_UPDATE_REGS_AND_AXI       (0x00000000)
#define SMC_CMD_MODE_REG                  (SMC_CMDR_CMDTYPE_0)
#define SMC_CMD_UPDATE_REGS               (SMC_CMDR_CMDTYPE_1)
#define SMC_CMD_MODE_REG_AND_UPDATE_REGS  (SMC_CMDR_CMDTYPE_1 | SMC_CMDR_CMDTYPE_0)
/**
  * @}
  */

/** @defgroup SMC_LL_NOR_SRAM_Controller SMC NOR/SRAM Controller
  * @{
  */
/** @defgroup SMC_NORSRAM_Flag_definition SMC NORSRAM Flag definition
  * @{
  */
/* Flags in the SR register */
#define SMC_FLAG_NORSRAM_INTERRUPT_ENABLE               (SMC_SR_MB1IEF)    /*!< Memory Bank 1 Interrupt Enable flag */
#define SMC_FLAG_NORSRAM_INTERRUPT                      (SMC_SR_MB1IF)     /*!< Memory Bank 1 Interrupt flag */
#define SMC_FLAG_NORSRAM_RAW_INTERRUPT                  (SMC_SR_MB1RIF)    /*!< Memory Bank 1 Raw Interrupt flag */
/**
  * @}
  */
/** @defgroup SMC_Memory_Type SMC Memory Type
  * @{
  */
#define SMC_MEMORY_TYPE_SRAM                    (0x00000000)
#define SMC_MEMORY_TYPE_NOR                     (0x00000001)
/**
  * @}
  */

/** @defgroup SMC_NORSRAM_Interrupt_definition SMC NORSRAM Interrupt definition
  * @{
  */
#define SMC_IT_NORSRAM                          (SMC_IER_MB1IE)
/**
  * @}
  */

/** @defgroup SMC_NORSRAM_Data_Width SMC NORSRAM Data Width
  * @{
  */
#define SMC_NORSRAM_MEM_BUS_WIDTH_8             (0x00000000)
#define SMC_NORSRAM_MEM_BUS_WIDTH_16            (SMC_CR_MWID_0)

/**
  * @}
  */

/** @defgroup SMC_Read_Burst_Length SMC Read Burst Length
  * @{
  */
#define SMC_READ_BURST_LENGTH_BEAT_1            (0x00000000)
#define SMC_READ_BURST_LENGTH_BEAT_4            (SMC_CR_RBL_0)
#define SMC_READ_BURST_LENGTH_BEAT_8            (SMC_CR_RBL_1)
#define SMC_READ_BURST_LENGTH_BEAT_16           (SMC_CR_RBL_1 |SMC_CR_RBL_0)
#define SMC_READ_BURST_LENGTH_BEAT_32           (SMC_CR_RBL_2)
#define SMC_READ_BURST_LENGTH_CONTINUOUS        (SMC_CR_RBL_2 |SMC_CR_RBL_0)
/**
  * @}
  */

/** @defgroup SMC_Write_Burst_Length SMC Write Burst Length
  * @{
  */
#define SMC_WRITE_BURST_LENGTH_BEAT_1            (0x00000000)
#define SMC_WRITE_BURST_LENGTH_BEAT_4            (SMC_CR_WBL_0)
#define SMC_WRITE_BURST_LENGTH_BEAT_8            (SMC_CR_WBL_1)
#define SMC_WRITE_BURST_LENGTH_BEAT_16           (SMC_CR_WBL_1 |SMC_CR_WBL_0)
#define SMC_WRITE_BURST_LENGTH_BEAT_32           (SMC_CR_WBL_2)
#define SMC_WRITE_BURST_LENGTH_CONTINUOUS        (SMC_CR_WBL_2 |SMC_CR_WBL_0)
/**
  * @}
  */

/** @defgroup SMC_Address_Valid_Signal SMC Address Valid Signal
  * @{
  */
#define SMC_ADDRESS_VALID_SIGNAL_DISABLE        (0x00000000)
#define SMC_ADDRESS_VALID_SIGNAL_ENABLE         (SMC_CR_ADV)
/**
  * @}
  */

/** @defgroup SMC_Byte_Lane_Strobe SMC Byte Lane Strobe
  * @{
  */
#define SMC_BYTE_LANE_STROBE_EQUAL_CHIP_SELECT_TIMING   (0x00000000)
#define SMC_BYTE_LANE_STROBE_EQUAL_WRITE_ENABLE_TIMING  (SMC_CR_BLS)
/**
  * @}
  */

/** @defgroup SMC_Burst_Align SMC Burst Align
  * @{
  */
#define SMC_BURST_ALIGN_BEAT_ANY             (0x00000000)
#define SMC_BURST_ALIGN_BEAT_32              (SMC_CR_BA_0)
#define SMC_BURST_ALIGN_BEAT_64              (SMC_CR_BA_1)
#define SMC_BURST_ALIGN_BEAT_128             (SMC_CR_BA_1 | SMC_CR_BA_0)
#define SMC_BURST_ALIGN_BEAT_256             (SMC_CR_BA_2)
/**
  * @}
  */

/** @defgroup SMC_Write_Enable_Signal SMC Write Enable Signal
  * @{
  */
#define SMC_WRITE_ENABLE_SIGNAL_DELAY_CYCLE_2           (0x00000000)
#define SMC_WRITE_ENABLE_SIGNAL_DELAY_CYCLE_0           (SMC_TR_WE)
/**
  * @}
  */

/** @defgroup SMC_NAND_ECC_Read_End_Command_Valid SMC NAND ECC Read End Command Valid
  * @{
  */
#define SMC_NAND_ECC_READ_END_COMMAND_INVALID           (0x00000000)
#define SMC_NAND_ECC_READ_END_COMMAND_VALID             (SMC_ECCCMDR1_RCEV)
/**
  * @}
  */

/** @defgroup SMC_NAND_ECC_Jump_Read_End_Command_Valid SMC NAND ECC Jump Read End Command Valid
  * @{
  */
#define SMC_NAND_ECC_JUMP_READ_END_COMMAND_INVALID           (0x00000000)
#define SMC_NAND_ECC_JUMP_READ_END_COMMAND_VALID             (SMC_ECCCMDR2_RCCEV)
/**
  * @}
  */

/**
  * @}
  */


/** @defgroup SMC_LL_NAND_Controller SMC NAND Controller
  * @{
  */
/** @defgroup SMC_NAND_Flag_definition SMC NAND Flag definition
  * @{
  */
/* Flags in the SR register */
#define SMC_FLAG_NAND_INTERRUPT_ENABLE                  ((SR_REG_INDEX << 5U) | SMC_SR_MB2IEF_Pos)    /*!< Memory Bank 2 interrupt enable flag */
#define SMC_FLAG_NAND_INTERRUPT                         ((SR_REG_INDEX << 5U) | SMC_SR_MB2IF_Pos)     /*!< Memory Bank 2 interrupt flag */
#define SMC_FLAG_NAND_RAW_INTERRUPT                     ((SR_REG_INDEX << 5U) | SMC_SR_MB2RIF_Pos)    /*!< Memory Bank 2 Raw interrupt flag */
#define SMC_FLAG_NAND_ECC_INTERRUPT_ENABLE              ((SR_REG_INDEX << 5U) | SMC_SR_ECCIEF_Pos)    /*!< Memory Bank 2 ECC interrupt Enable flag */
#define SMC_FLAG_NAND_ECC_INTERRUPT                     ((SR_REG_INDEX << 5U) | SMC_SR_ECCIF_Pos)     /*!< Memory Bank 2 ECC interrupt flag */
#define SMC_FLAG_NAND_ECC_RAW_INTERRUPT                 ((SR_REG_INDEX << 5U) | SMC_SR_ECCRIF_Pos)    /*!< Memory Bank 2 ECC Raw interrupt flag */

/* Flags in the ECCSR register */
#define SMC_FLAG_NAND_ECC_BLOCK1_RAW_INTERRUPTT         ((ECCSR_REG_INDEX << 5U) | SMC_ECCSR_B1IFC_Pos)            /*!< Memory Bank 2 ECC block1 raw interrupt flag */
#define SMC_FLAG_NAND_ECC_BLOCK2_RAW_INTERRUPTT         ((ECCSR_REG_INDEX << 5U) | SMC_ECCSR_B2IFC_Pos)            /*!< Memory Bank 2 ECC block2 raw interrupt flag */
#define SMC_FLAG_NAND_ECC_BLOCK3_RAW_INTERRUPTT         ((ECCSR_REG_INDEX << 5U) | SMC_ECCSR_B3IFC_Pos)            /*!< Memory Bank 2 ECC block3 raw interrupt flag */
#define SMC_FLAG_NAND_ECC_BLOCK4_RAW_INTERRUPTT         ((ECCSR_REG_INDEX << 5U) | SMC_ECCSR_B4IFC_Pos)            /*!< Memory Bank 2 ECC block4 raw interrupt flag */
#define SMC_FLAG_NAND_ECC_BLOCK5_RAW_INTERRUPTT         ((ECCSR_REG_INDEX << 5U) | SMC_ECCSR_EXBIFC_Pos)           /*!< Memory Bank 2 ECC block5 raw interrupt flag */
#define SMC_FLAG_NAND_ECC_ABORT_INTERRUPTT              ((ECCSR_REG_INDEX << 5U) | SMC_ECCSR_ABTIFC_Pos)           /*!< Memory Bank 2 ECC abort Interrupt flag */
#define SMC_FLAG_NAND_ECC_BUSY                          ((ECCSR_REG_INDEX << 5U) | SMC_ECCSR_BSY_Pos)              /*!< Memory Bank 2 ECC busy flag */
#define SMC_FLAG_NAND_ECC_READ_NOT_WRITE                ((ECCSR_REG_INDEX << 5U) | SMC_ECCSR_RNW_Pos)              /*!< Memory Bank 2 ECC read not write flag */
#define SMC_FLAG_NAND_ECC_VALUE1_VALID                  ((ECCSR_REG_INDEX << 5U) | SMC_ECCSR_VALID_Pos)            /*!< Memory Bank 2 ECC value1 valid flag */
#define SMC_FLAG_NAND_ECC_VALUE2_VALID                  ((ECCSR_REG_INDEX << 5U) | (SMC_ECCSR_VALID_Pos + 1U))     /*!< Memory Bank 2 ECC value2 valid flag */
#define SMC_FLAG_NAND_ECC_VALUE3_VALID                  ((ECCSR_REG_INDEX << 5U) | (SMC_ECCSR_VALID_Pos + 2U))     /*!< Memory Bank 2 ECC value3 valid flag */
#define SMC_FLAG_NAND_ECC_VALUE4_VALID                  ((ECCSR_REG_INDEX << 5U) | (SMC_ECCSR_VALID_Pos + 3U))     /*!< Memory Bank 2 ECC value4 valid flag */
#define SMC_FLAG_NAND_ECC_VALUE5_VALID                  ((ECCSR_REG_INDEX << 5U) | (SMC_ECCSR_VALID_Pos + 4U))     /*!< Memory Bank 2 ECC value5 valid flag */
#define SMC_FLAG_NAND_ECC_BLOCK1_FAIL                   ((ECCSR_REG_INDEX << 5U) | SMC_ECCSR_FAIL_Pos)             /*!< Memory Bank 2 ECC block1 fail flag */
#define SMC_FLAG_NAND_ECC_BLOCK2_FAIL                   ((ECCSR_REG_INDEX << 5U) | (SMC_ECCSR_FAIL_Pos + 1U))      /*!< Memory Bank 2 ECC block2 fail flag */
#define SMC_FLAG_NAND_ECC_BLOCK3_FAIL                   ((ECCSR_REG_INDEX << 5U) | (SMC_ECCSR_FAIL_Pos + 2U))      /*!< Memory Bank 2 ECC block3 fail flag */
#define SMC_FLAG_NAND_ECC_BLOCK4_FAIL                   ((ECCSR_REG_INDEX << 5U) | (SMC_ECCSR_FAIL_Pos + 3U))      /*!< Memory Bank 2 ECC block4 fail flag */
#define SMC_FLAG_NAND_ECC_BLOCK5_FAIL                   ((ECCSR_REG_INDEX << 5U) | (SMC_ECCSR_FAIL_Pos + 4U))      /*!< Memory Bank 2 ECC block5 fail flag */
#define SMC_FLAG_NAND_ECC_BLOCK1_CORRECTABLE            ((ECCSR_REG_INDEX << 5U) | SMC_ECCSR_CORRECT_Pos)          /*!< Memory Bank 2 ECC block1 correctable flag */
#define SMC_FLAG_NAND_ECC_BLOCK2_CORRECTABLE            ((ECCSR_REG_INDEX << 5U) | (SMC_ECCSR_CORRECT_Pos + 1U))   /*!< Memory Bank 2 ECC block2 correctable flag */
#define SMC_FLAG_NAND_ECC_BLOCK3_CORRECTABLE            ((ECCSR_REG_INDEX << 5U) | (SMC_ECCSR_CORRECT_Pos + 2U))   /*!< Memory Bank 2 ECC block3 correctable flag */
#define SMC_FLAG_NAND_ECC_BLOCK4_CORRECTABLE            ((ECCSR_REG_INDEX << 5U) | (SMC_ECCSR_CORRECT_Pos + 3U))   /*!< Memory Bank 2 ECC block4 correctable flag */
#define SMC_FLAG_NAND_ECC_BLOCK5_CORRECTABLE            ((ECCSR_REG_INDEX << 5U) | (SMC_ECCSR_CORRECT_Pos + 4U))   /*!< Memory Bank 2 ECC block5 correctable flag */
#define SMC_FLAG_NAND_ECC_BLOCK1_READ                   ((ECCSR_REG_INDEX << 5U) | SMC_ECCSR_READ_Pos)             /*!< Memory Bank 2 ECC block1 read flag */
#define SMC_FLAG_NAND_ECC_BLOCK2_READ                   ((ECCSR_REG_INDEX << 5U) | (SMC_ECCSR_READ_Pos + 1U))      /*!< Memory Bank 2 ECC block2 read flag */
#define SMC_FLAG_NAND_ECC_BLOCK3_READ                   ((ECCSR_REG_INDEX << 5U) | (SMC_ECCSR_READ_Pos + 2U))      /*!< Memory Bank 2 ECC block3 read flag */
#define SMC_FLAG_NAND_ECC_BLOCK4_READ                   ((ECCSR_REG_INDEX << 5U) | (SMC_ECCSR_READ_Pos + 3U))      /*!< Memory Bank 2 ECC block4 read flag */
#define SMC_FLAG_NAND_ECC_BLOCK5_READ                   ((ECCSR_REG_INDEX << 5U) | (SMC_ECCSR_READ_Pos + 4U))      /*!< Memory Bank 2 ECC block5 read flag */
/**
  * @}
  */

/** @defgroup SMC_NAND_ECC_Last_Status SMC NAND ECC Last Status
  * @{
  */
#define SMC_LAST_STATUS_NAND_ECC_SUCCESSFUL                (0x00000000)
#define SMC_LAST_STATUS_NAND_ECC_ADDRESS_UNALIGN_OR_EXCEED (SMC_ECCSR_LASTSTS_0)
#define SMC_LAST_STATUS_NAND_ECC_BLOCK_INCOMPLETE          (SMC_ECCSR_LASTSTS_1)
#define SMC_LAST_STATUS_NAND_ECC_JUMP                      (SMC_ECCSR_LASTSTS_1 | SMC_ECCSR_LASTSTS_0)
/**
  * @}
  */

/** @defgroup SMC_NAND_Data_Width SMC NAND Data Width
  * @{
  */
#define SMC_NAND_MEM_BUS_WIDTH_8                (0x00000000)
#define SMC_NAND_MEM_BUS_WIDTH_16               (SMC_CR_MWID_0)
/**
  * @}
  */

/** @defgroup SMC_NAND_Interrupt_definition SMC NAND Interrupt definition
  * @{
  */
#define SMC_IT_NAND                             ((IER_REG_INDEX << 5U) | SMC_IER_MB2IE_Pos)
#define SMC_IT_NAND_ECC                         ((IER_REG_INDEX << 5U) | SMC_IER_ECCIE_Pos)
#define SMC_IT_NAND_ECC_ABORT                   ((ECCCFGR_REG_INDEX << 5U) | SMC_ECCCFGR_ABTIE_Pos)
#define SMC_IT_NAND_ECC_PASS                    ((ECCCFGR_REG_INDEX << 5U) | SMC_ECCCFGR_PASSIE_Pos)
/**
  * @}
  */

/** @defgroup SMC_NAND_ECC_Mode SMC NAND ECC Mode
  * @{
  */
#define SMC_NAND_ECC_MODE_BYPASS    0x00000000UL
#define SMC_NAND_ECC_MODE_BUS       SMC_ECCCFGR_MODE_0
#define SMC_NAND_ECC_MODE_MEMORY    SMC_ECCCFGR_MODE_1
/**
  * @}
  */

/** @defgroup SMC_NAND_ECC_Page_Size SMC NAND ECC Page Size
  * @{
  */
#define SMC_NAND_ECC_PAGE_SIZE_NONE                      (0x00000000)
#define SMC_NAND_ECC_PAGE_SIZE_512BYTE                   (SMC_ECCCFGR_PS_0)
#define SMC_NAND_ECC_PAGE_SIZE_1024BYTE                  (SMC_ECCCFGR_PS_1)
#define SMC_NAND_ECC_PAGE_SIZE_2048BYTE                  (SMC_ECCCFGR_PS_1 | SMC_ECCCFGR_PS_0)
/**
  * @}
  */
/** @defgroup SMC_NAND_ECC_Read_Mode SMC NAND ECC Read Mode
  * @{
  */
#define SMC_NAND_ECC_READ_MODE_BLOCK            (0x00000000)
#define SMC_NAND_ECC_READ_MODE_PAGE             (SMC_ECCCFGR_READEND)
/**
  * @}
  */

/** @defgroup SMC_NAND_ECC_Jump_Mode SMC NAND ECC Jump Mode
  * @{
  */
#define SMC_NAND_ECC_JUMP_DISABLE          (0x00000000)
#define SMC_NAND_ECC_JUMP_COLUMN_CHANGE    (SMC_ECCCFGR_JUMP_0)
#define SMC_NAND_ECC_JUMP_FULL_COMMAND     (SMC_ECCCFGR_JUMP_1)
/**
  * @}
  */

/** @defgroup SMC_NAND_ECC_Ignore_A8 SMC NAND ECC Ignore A8
  * @{
  */
#define SMC_NAND_ECC_A8_IGNORE_DISABLE      (0x00000000)
#define SMC_NAND_ECC_A8_IGNORE_ENABLE       (SMC_ECCCFGR_A8IGNORE)
/**
  * @}
  */
  
/** @defgroup SMC_NAND_ECC_Extra_Block SMC NAND ECC Extra Block
  * @{
  */
#define SMC_NAND_ECC_EXTRA_BLOCK_DISABLE      (0x00000000)
#define SMC_NAND_ECC_EXTRA_BLOCK_ENABLE       (SMC_ECCCFGR_EXBE)
/**
  * @}
  */
  
/** @defgroup SMC_NAND_ECC_Extra_Block_Size SMC NAND ECC Extra Block Size
  * @{
  */
#define SMC_NAND_ECC_EXTRA_BLOCK_SIZE_4BYTE   (0x00000000)
#define SMC_NAND_ECC_EXTRA_BLOCK_SIZE_8BYTE   (SMC_ECCCFGR_EXBS_0)
#define SMC_NAND_ECC_EXTRA_BLOCK_SIZE_16BYTE  (SMC_ECCCFGR_EXBS_1)
#define SMC_NAND_ECC_EXTRA_BLOCK_SIZE_32BYTE  (SMC_ECCCFGR_EXBS_1 |SMC_ECCCFGR_EXBS_0)
/**
  * @}
  */
  
/**
  * @}
  */

/** @defgroup DMC_LL_SDRAM_Controller DMC SDRAM Controller
  * @{
  */

/** @defgroup DMC_SDRAM_Trigger_Edge DMC SDRAM Edge
  * @{
  */
#define DMC_SDRAM_TRIGGER_EDGE_RISING                         (0x00000000)
#define DMC_SDRAM_TRIGGER_EDGE_FALLING                        DMC_CFGR_FALLEDGE
/**
  * @}
  */
/** @defgroup DMC_SDRAM_Column_Bits_number DMC SDRAM Column Bits number
  * @{
  */
#define DMC_SDRAM_COLUMN_BITS_NUM_8             (DMC_CFGR_NC_2 | DMC_CFGR_NC_1 | DMC_CFGR_NC_0)
#define DMC_SDRAM_COLUMN_BITS_NUM_9             (DMC_CFGR_NC_3)
#define DMC_SDRAM_COLUMN_BITS_NUM_10            (DMC_CFGR_NC_3 | DMC_CFGR_NC_0)
#define DMC_SDRAM_COLUMN_BITS_NUM_11            (DMC_CFGR_NC_3 | DMC_CFGR_NC_1)
#define DMC_SDRAM_COLUMN_BITS_NUM_12            (DMC_CFGR_NC_3 | DMC_CFGR_NC_1 | DMC_CFGR_NC_0)
#define DMC_SDRAM_COLUMN_BITS_NUM_13            (DMC_CFGR_NC_3 | DMC_CFGR_NC_2)
#define DMC_SDRAM_COLUMN_BITS_NUM_14            (DMC_CFGR_NC_3 | DMC_CFGR_NC_2 | DMC_CFGR_NC_0)
#define DMC_SDRAM_COLUMN_BITS_NUM_15            (DMC_CFGR_NC_3 | DMC_CFGR_NC_2 | DMC_CFGR_NC_1)
#define DMC_SDRAM_COLUMN_BITS_NUM_16            (DMC_CFGR_NC_3 | DMC_CFGR_NC_2 | DMC_CFGR_NC_1 | DMC_CFGR_NC_0)
/**
  * @}
  */

/** @defgroup DMC_SDRAM_Row_Bits_number DMC SDRAM Row Bits number
  * @{
  */
#define DMC_SDRAM_ROW_BITS_NUM_11               (DMC_CFGR_NR_3 | DMC_CFGR_NR_1)
#define DMC_SDRAM_ROW_BITS_NUM_12               (DMC_CFGR_NR_3 | DMC_CFGR_NR_1 | DMC_CFGR_NR_0)
#define DMC_SDRAM_ROW_BITS_NUM_13               (DMC_CFGR_NR_3 | DMC_CFGR_NR_2)
#define DMC_SDRAM_ROW_BITS_NUM_14               (DMC_CFGR_NR_3 | DMC_CFGR_NR_2 | DMC_CFGR_NR_0)
#define DMC_SDRAM_ROW_BITS_NUM_15               (DMC_CFGR_NR_3 | DMC_CFGR_NR_2 | DMC_CFGR_NR_1)
#define DMC_SDRAM_ROW_BITS_NUM_16               (DMC_CFGR_NR_3 | DMC_CFGR_NR_2 | DMC_CFGR_NR_1 | DMC_CFGR_NR_0)
/**
  * @}
  */

/** @defgroup DMC_SDRAM_Internal_Banks_Number DMC SDRAM Internal Banks Number
  * @{
  */
#define DMC_SDRAM_INTERN_BANKS_NUM_2            (0x00000000)
#define DMC_SDRAM_INTERN_BANKS_NUM_4            DMC_CFGR_NB
/**
  * @}
  */

/** @defgroup DMC_SDRAM_CAS_Latency DMC SDRAM CAS Latency
  * @{
  */
#define DMC_SDRAM_CAS_LATENCY_1                 (0x00000000)
#define DMC_SDRAM_CAS_LATENCY_2                 (DMC_TR1_CAS_0)
#define DMC_SDRAM_CAS_LATENCY_3                 (DMC_TR1_CAS_1)
#define DMC_SDRAM_CAS_LATENCY_4                 (DMC_TR1_CAS_1 | DMC_TR1_CAS_0)
/**
  * @}
  */

/** @defgroup DMC_SDRAM_Read_Pipe_Delay DMC SDRAM Read Pipe Delay
  * @{
  */
#define DMC_SDRAM_RPIPE_DELAY_0                 (0x00000000)
#define DMC_SDRAM_RPIPE_DELAY_1                 (DMC_CR_RPIPE_0)
#define DMC_SDRAM_RPIPE_DELAY_2                 (DMC_CR_RPIPE_1)
#define DMC_SDRAM_RPIPE_DELAY_3                 (DMC_CR_RPIPE_1 | DMC_CR_RPIPE_0)
#define DMC_SDRAM_RPIPE_DELAY_4                 (DMC_CR_RPIPE_2)
#define DMC_SDRAM_RPIPE_DELAY_5                 (DMC_CR_RPIPE_2 | DMC_CR_RPIPE_0)
#define DMC_SDRAM_RPIPE_DELAY_6                 (DMC_CR_RPIPE_2 | DMC_CR_RPIPE_1)
#define DMC_SDRAM_RPIPE_DELAY_7                 (DMC_CR_RPIPE_2 | DMC_CR_RPIPE_1 | DMC_CR_RPIPE_0)
/**
  * @}
  */
/** @defgroup DMC_SDRAM_Precharge_Delay DMC SDRAM Precharge Delay
  * @{
  */
#define DMC_SDRAM_PRECHARGE_DELAY_DISABLE       (0x00000000)
#define DMC_SDRAM_PRECHARGE_DELAY_ENABLE        DMC_CR_PDLY
/**
  * @}
  */
/** @defgroup DMC_SDRAM_Refresh_Row_Number DMC SDRAM Refresh Row Number
  * @{
  */
#define DMC_SDRAM_REFRESH_ROW_ONE              (0x00000000)
#define DMC_SDRAM_REFRESH_ROW_ALL               DMC_CR_RBSR
/**
  * @}
  */
/** @defgroup DMC_SDRAM_Open_Bank_Number DMC SDRAM Open Bank Number
  * @{
  */
#define DMC_SDRAM_OPEN_BANK_NUM_1            (0x00000000)
#define DMC_SDRAM_OPEN_BANK_NUM_2            (DMC_CR_NOB_0)
#define DMC_SDRAM_OPEN_BANK_NUM_3            (DMC_CR_NOB_1)
#define DMC_SDRAM_OPEN_BANK_NUM_4            (DMC_CR_NOB_1 | DMC_CR_NOB_0)
/**
  * @}
  */
/** @defgroup DMC_SDRAM_Command_Mode DMC SDRAM Command Mode
  * @{
  */
#define DMC_SDRAM_CMD_NORMAL_MODE               (0x00000000)
#define DMC_SDRAM_CMD_INITIALIZE_MODE           DMC_CR_INITIALIZE
#define DMC_SDRAM_CMD_LOAD_MODE                 DMC_CR_MODEREG
#define DMC_SDRAM_CMD_SELFREFRESH_MODE          DMC_CR_SR
#define DMC_SDRAM_CMD_POWERDOWN_MODE            DMC_CR_PDMODE
/**
  * @}
  */

/** @defgroup DMC_SDRAM_Size DMC SDRAM Size
  * @{
  */
#define DMC_SDRAM_SIZE_NONE                      (0x00000000)
#define DMC_SDRAM_SIZE_64KB                      (DMC_MSKR1_MS_0)
#define DMC_SDRAM_SIZE_128KB                     (DMC_MSKR1_MS_1)
#define DMC_SDRAM_SIZE_256KB                     (DMC_MSKR1_MS_1 | DMC_MSKR1_MS_0)
#define DMC_SDRAM_SIZE_512KB                     (DMC_MSKR1_MS_2)
#define DMC_SDRAM_SIZE_1MB                       (DMC_MSKR1_MS_2 | DMC_MSKR1_MS_0)
#define DMC_SDRAM_SIZE_2MB                       (DMC_MSKR1_MS_2 | DMC_MSKR1_MS_1)
#define DMC_SDRAM_SIZE_4MB                       (DMC_MSKR1_MS_2 | DMC_MSKR1_MS_1 | DMC_MSKR1_MS_0)
#define DMC_SDRAM_SIZE_8MB                       (DMC_MSKR1_MS_3)
#define DMC_SDRAM_SIZE_16MB                      (DMC_MSKR1_MS_3 | DMC_MSKR1_MS_0)
#define DMC_SDRAM_SIZE_32MB                      (DMC_MSKR1_MS_3 | DMC_MSKR1_MS_1)
#define DMC_SDRAM_SIZE_64MB                      (DMC_MSKR1_MS_3 | DMC_MSKR1_MS_1 | DMC_MSKR1_MS_0)
#define DMC_SDRAM_SIZE_128MB                     (DMC_MSKR1_MS_3 | DMC_MSKR1_MS_2)

/**
  * @}
  */

/** @defgroup DMC_SDRAM_Mode_Status DMC SDRAM Mode Status
  * @{
  */
#define DMC_SDRAM_NORMAL_MODE                   DMC_SDRAM_CMD_NORMAL_MODE     
#define DMC_SDRAM_INITIALIZE_MODE               DMC_SDRAM_CMD_INITIALIZE_MODE 
#define DMC_SDRAM_LOAD_MODE                     DMC_SDRAM_CMD_LOAD_MODE       
#define DMC_SDRAM_SELF_REFRESH_MODE             DMC_SDRAM_CMD_SELFREFRESH_MODE
#define DMC_SDRAM_POWER_DOWN_MODE               DMC_SDRAM_CMD_POWERDOWN_MODE  
/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */
  
/* Private macro -------------------------------------------------------------*/
/** @defgroup FSMC_LL_Private_Macros FSMC Private Macros
  * @{
  */
/** @defgroup SMC_LL_NOR_Macros SMC NOR/SRAM Macros
  * @brief macros to handle NOR device enable/disable and read/write operations
  * @{
  */

/**
  * @brief  Enable the NORSRAM device interrupt.
  * @param  __INTERRUPT__ SMC_NORSRAM interrupt
  *         This parameter can be one of the following values:
  *            @arg SMC_IT_NORSRAM: NORSRAM Interrupt.
  * @retval None
  */
#define __SMC_NORSRAM_ENABLE_IT(__INTERRUPT__)  (SMC->IER |= (__INTERRUPT__))

/**
  * @brief  Disable the NORSRAM device interrupt.
  * @param  __INTERRUPT__ SMC_NORSRAM interrupt
  *         This parameter can be one of the following values:
  *            @arg SMC_IT_NORSRAM: NORSRAM Interrupt.
  * @retval None
  */
#define __SMC_NORSRAM_DISABLE_IT(__INTERRUPT__) (SMC->ICR |= (__INTERRUPT__))

/**
  * @brief  Get flag of the NORSRAM device.
  * @param  __FLAG__     SMC_NORSRAM flag
  *         This parameter can be one of the following values:
  *            @arg SMC_FLAG_NORSRAM_INTERRUPT_ENABLE: Interrupt Enable flag.
  *            @arg SMC_FLAG_NORSRAM_INTERRUPT: Interrupt flag.
  *            @arg SMC_FLAG_NORSRAM_RAW_INTERRUPT: Raw Interrupt flag.
  * @retval The state of FLAG (SET or RESET).
  */
#define __SMC_NORSRAM_GET_FLAG(__FLAG__) ((SMC->SR &(__FLAG__)) == (__FLAG__))
/**
  * @brief  Clear flag of the NORSRAM device.
  * @param  __FLAG__     SMC_NORSRAM flag
  *         This parameter can be one of the following values:
  *            @arg SMC_FLAG_NORSRAM_INTERRUPT                : Interrupt flag.
  * @retval None
  */
#define __SMC_NORSRAM_CLEAR_FLAG(__FLAG__) (SMC->ICR |= (__FLAG__))
/**
  * @}
  */

/** @defgroup SMC_LL_NAND_Interrupt SMC NAND Interrupt
  * @brief macros to handle NAND interrupts
  * @{
  */

/**
  * @brief  Enable the NAND device interrupt.
  * @param  __INTERRUPT__ SMC_NAND interrupt
  *         This parameter can be one of the following values:
  *            @arg SMC_IT_NAND            NAND Interrupt.
  *            @arg SMC_IT_NAND_ECC        NAND ECC Interrupt.
  *            @arg SMC_IT_NAND_ECC_ABORT  NAND ECC abort Interrupt.
  *            @arg SMC_IT_NAND_ECC_PASS   NAND ECC pass Interrupt.
  * @retval None
  */

#define __SMC_NAND_ENABLE_IT(__INTERRUPT__) \
                                            do { \
                                                if ((((__INTERRUPT__) >> 5U) == IER_REG_INDEX)) { \
                                                    SMC->IER |= (1U << ((__INTERRUPT__) & NAND_IT_MASK)); \
                                                } else { \
                                                    SMC->ECCCFGR |= (1U << ((__INTERRUPT__) & NAND_IT_MASK)); \
                                                } \
                                            } while(0)
/**
  * @brief  Disable the NAND device interrupt.
  * @param  __INTERRUPT__ SMC_NAND interrupt
  *         This parameter can be one of the following values:
  *            @arg SMC_IT_NAND            NAND Interrupt.
  *            @arg SMC_IT_NAND_ECC        NAND ECC Interrupt.
  *            @arg SMC_IT_NAND_ECC_ABORT  NAND ECC abort Interrupt.
  *            @arg SMC_IT_NAND_ECC_PASS   NAND ECC pass Interrupt.
  * @retval None
  */
#define __SMC_NAND_DISABLE_IT(__INTERRUPT__) \
                                            do { \
                                                if ((((__INTERRUPT__) >> 5U) == IER_REG_INDEX)) { \
                                                    SMC->ICR |= (1U << ((__INTERRUPT__) & NAND_IT_MASK)); \
                                                } else { \
                                                    CLEAR_BIT(SMC->ECCCFGR, (1U << ((__INTERRUPT__) & NAND_IT_MASK))); \
                                                } \
                                            } while(0)

/**
  * @brief  Get flag status of the NAND device.
  * @param  __FLAG__     SMC_NAND flag
  *         This parameter can be one of the following values:
  *            @arg SMC_FLAG_NAND_INTERRUPT_ENABLE         : interrupt enable flag.
  *            @arg SMC_FLAG_NAND_INTERRUPT                : interrupt flag.
  *            @arg SMC_FLAG_NAND_RAW_INTERRUPT            : Raw interrupt flag.
  *            @arg SMC_FLAG_NAND_ECC_INTERRUPT_ENABLE     : ECC interrupt Enable flag.
  *            @arg SMC_FLAG_NAND_ECC_INTERRUPT            : ECC interrupt flag.
  *            @arg SMC_FLAG_NAND_ECC_RAW_INTERRUPT        : ECC Raw interrupt flag.
  *            @arg SMC_FLAG_NAND_ECC_BLOCK1_RAW_INTERRUPTT: ECC block1 raw interrupt flag.
  *            @arg SMC_FLAG_NAND_ECC_BLOCK2_RAW_INTERRUPTT: ECC block2 raw interrupt flag.
  *            @arg SMC_FLAG_NAND_ECC_BLOCK3_RAW_INTERRUPTT: ECC block3 raw interrupt flag.
  *            @arg SMC_FLAG_NAND_ECC_BLOCK4_RAW_INTERRUPTT: ECC block4 raw interrupt flag.
  *            @arg SMC_FLAG_NAND_ECC_BLOCK5_RAW_INTERRUPTT: ECC block5 raw interrupt flag.
  *            @arg SMC_FLAG_NAND_ECC_ABORT_INTERRUPTT     : ECC abort Interrupt flag.
  *            @arg SMC_FLAG_NAND_ECC_BUSY                 : ECC busy flag.
  *            @arg SMC_FLAG_NAND_ECC_READ_NOT_WRITE       : ECC read not write flag.
  *            @arg SMC_FLAG_NAND_ECC_VALUE1_VALID         : ECC value1 valid flag.
  *            @arg SMC_FLAG_NAND_ECC_VALUE2_VALID         : ECC value2 valid flag.
  *            @arg SMC_FLAG_NAND_ECC_VALUE3_VALID         : ECC value3 valid flag.
  *            @arg SMC_FLAG_NAND_ECC_VALUE4_VALID         : ECC value4 valid flag.
  *            @arg SMC_FLAG_NAND_ECC_VALUE5_VALID         : ECC value5 valid flag.
  *            @arg SMC_FLAG_NAND_ECC_BLOCK1_FAIL          : ECC block1 fail flag.
  *            @arg SMC_FLAG_NAND_ECC_BLOCK2_FAIL          : ECC block2 fail flag.
  *            @arg SMC_FLAG_NAND_ECC_BLOCK3_FAIL          : ECC block3 fail flag.
  *            @arg SMC_FLAG_NAND_ECC_BLOCK4_FAIL          : ECC block4 fail flag.
  *            @arg SMC_FLAG_NAND_ECC_BLOCK5_FAIL          : ECC block5 fail flag.
  *            @arg SMC_FLAG_NAND_ECC_BLOCK1_CORRECTABLE   : ECC block1 correctable flag.
  *            @arg SMC_FLAG_NAND_ECC_BLOCK2_CORRECTABLE   : ECC block2 correctable flag.
  *            @arg SMC_FLAG_NAND_ECC_BLOCK3_CORRECTABLE   : ECC block3 correctable flag.
  *            @arg SMC_FLAG_NAND_ECC_BLOCK4_CORRECTABLE   : ECC block4 correctable flag.
  *            @arg SMC_FLAG_NAND_ECC_BLOCK5_CORRECTABLE   : ECC block5 correctable flag.
  *            @arg SMC_FLAG_NAND_ECC_BLOCK1_READ          : ECC block1 read flag.
  *            @arg SMC_FLAG_NAND_ECC_BLOCK2_READ          : ECC block2 read flag.
  *            @arg SMC_FLAG_NAND_ECC_BLOCK3_READ          : ECC block3 read flag.
  *            @arg SMC_FLAG_NAND_ECC_BLOCK4_READ          : ECC block4 read flag.
  *            @arg SMC_FLAG_NAND_ECC_BLOCK5_READ          : ECC block5 read flag.
  * @retval The state of FLAG (SET or RESET).
  */

#define __SMC_NAND_GET_FLAG(__FLAG__) (((((((__FLAG__) >> 5U) == SR_REG_INDEX)? SMC->SR : SMC->ECCSR) & \
                                       (1U << ((__FLAG__) & NAND_FLAG_MASK))) != RESET) ? 1U : 0U)

/**
  * @brief  Clear flag of the NAND device.
  * @param  __FLAG__     SMC_NAND flag
  *         This parameter can be one of the following values:
  *            @arg SMC_FLAG_NAND_INTERRUPT                : Interrupt flag.
  *            @arg SMC_FLAG_NAND_ECC_BLOCK1_RAW_INTERRUPTT: ECC block1 raw interrupt flag.
  *            @arg SMC_FLAG_NAND_ECC_BLOCK2_RAW_INTERRUPTT: ECC block2 raw interrupt flag.
  *            @arg SMC_FLAG_NAND_ECC_BLOCK3_RAW_INTERRUPTT: ECC block3 raw interrupt flag.
  *            @arg SMC_FLAG_NAND_ECC_BLOCK4_RAW_INTERRUPTT: ECC block4 raw interrupt flag.
  *            @arg SMC_FLAG_NAND_ECC_BLOCK5_RAW_INTERRUPTT: ECC block5 raw interrupt flag.
  *            @arg SMC_FLAG_NAND_ECC_ABORT_INTERRUPTT     : ECC abort Interrupt flag.
  * @retval None
  */
#define __SMC_NAND_CLEAR_FLAG(__FLAG__) ((((__FLAG__) >> 5U) == SR_REG_INDEX)? (SMC->ICR |= (1U << ((__FLAG__) & NAND_FLAG_MASK))) : (SMC->ECCSR |= (1U << ((__FLAG__) & NAND_FLAG_MASK))))

/**
  * @brief  Get last status of the NAND device.
  * @retval The last status can be one of the following values:
  *             @arg @ref SMC_LAST_STATUS_NAND_ECC_SUCCESSFUL                 Successful calculation
  *             @arg @ref SMC_LAST_STATUS_NAND_ECC_ADDRESS_UNALIGN_OR_EXCEED  Address unalign or exceed
  *             @arg @ref SMC_LAST_STATUS_NAND_ECC_BLOCK_INCOMPLETE           Data stop after block Incomplete
  *             @arg @ref SMC_LAST_STATUS_NAND_ECC_JUMP                       Data stopped but values not read/written because of ecc_jump value
  */
#define __SMC_NAND_GET_ECC_LAST_STATUS() (READ_BIT(SMC->ECCSR, SMC_ECCSR_LASTSTS))

/**
  * @}
  */

/* Private functions ---------------------------------------------------------*/
/** @defgroup SMC_LL_Private_Functions SMC Private Functions
  *  @{
  */

/** @defgroup SMC_LL_NORSRAM  NOR SRAM
  *  @{
  */
/** @defgroup SMC_LL_NORSRAM_Private_Functions_Group1 NOR SRAM Initialization/de-initialization functions
  *  @{
  */
HAL_StatusTypeDef SMC_NORSRAM_Init(SMC_TypeDef *Device, SMC_NORSRAM_InitTypeDef *Init);
HAL_StatusTypeDef SMC_NORSRAM_Timing_Init(SMC_TypeDef *Device, SMC_NORSRAM_TimingTypeDef *Timing);
HAL_StatusTypeDef SMC_NORSRAM_DeInit(SMC_TypeDef *Device, uint32_t ChipSelect);
/**
  * @}
  */
/**
  * @}
  */

/** @defgroup SMC_LL_NAND NAND
  *  @{
  */
/** @defgroup SMC_LL_NAND_Private_Functions_Group1 NAND Initialization/de-initialization functions
  *  @{
  */
HAL_StatusTypeDef  SMC_NAND_Init(SMC_TypeDef *Device, SMC_NAND_InitTypeDef *Init);
HAL_StatusTypeDef  SMC_NAND_Timing_Init(SMC_TypeDef *Device, SMC_NAND_TimingTypeDef *Timing, uint32_t ChipSelect);
HAL_StatusTypeDef  SMC_NAND_ECC_Init(SMC_TypeDef *Device, SMC_NAND_ECCTypeDef *ECC);
HAL_StatusTypeDef  SMC_NAND_DeInit(SMC_TypeDef *Device, uint32_t Bank);
HAL_StatusTypeDef SMC_NAND_ECC_DeInit(SMC_TypeDef *Device);
/**
  * @}
  */

/** @defgroup SMC_LL_NAND_Private_Functions_Group2 NAND Control functions
  *  @{
  */;
HAL_StatusTypeDef  SMC_NAND_ECC_ModeConfig(SMC_TypeDef *Device, uint32_t Mode);
uint32_t           SMC_NAND_GetECCValue(SMC_TypeDef *Device, uint32_t ECCBlock);
uint32_t           SMC_NAND_GetECCErrorLocation(SMC_TypeDef *Device, uint32_t ECCBlock);
HAL_StatusTypeDef  SMC_NAND_GetECCAddress(SMC_TypeDef *Device, uint32_t *ECCAddressLow, uint32_t *ECCAddressHigh);
/**
  * @}
  */
/**
  * @}
  */
/**
  * @}
  */

/** @defgroup DMC_LL_Private_Functions DMC Private Functions
  *  @{
  */

/** @defgroup DMC_LL_SDRAM SDRAM
  *  @{
  */
/** @defgroup DMC_LL_SDRAM_Private_Functions_Group1 SDRAM Initialization/de-initialization functions
  *  @{
  */
HAL_StatusTypeDef  DMC_SDRAM_Init(DMC_TypeDef *Device, DMC_SDRAM_InitTypeDef *Init);
HAL_StatusTypeDef  DMC_SDRAM_Timing_Init(DMC_TypeDef *Device, DMC_SDRAM_TimingTypeDef *Timing);
HAL_StatusTypeDef  DMC_SDRAM_Chip_Select_Config(DMC_TypeDef *Device, DMC_SDRAM_Chip_SelectTypeDef *ChipSelect);
HAL_StatusTypeDef  DMC_SDRAM_DeInit(DMC_TypeDef *Device);
/**
  * @}
  */

/** @defgroup DMC_LL_SDRAM_Private_Functions_Group2 SDRAM Control functions
  *  @{
  */
HAL_StatusTypeDef  DMC_SDRAM_SendCommand(DMC_TypeDef *Device, uint32_t CommandMode, uint32_t Timeout);
HAL_StatusTypeDef  DMC_SDRAM_ProgramRefreshRate(DMC_TypeDef *Device, uint32_t RefreshRate);
HAL_StatusTypeDef  DMC_SDRAM_SetInitAutoRefreshNumber(DMC_TypeDef *Device, uint32_t AutoRefreshNumber);
HAL_StatusTypeDef  DMC_SDRAM_SetInitClockCycleNumber(DMC_TypeDef *Device, uint32_t ClockCycleNumber);
uint32_t           DMC_SDRAM_GetModeStatus(DMC_TypeDef *Device);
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

/**
  * @}
  */

/**
  * @}
  */
#ifdef __cplusplus
}
#endif

#endif /* PY32H859_LL_FSMC_H */

/************************ (C) COPYRIGHT Puya *****END OF FILE****/
