/**
  ******************************************************************************
  * @file    py32h859_ll_fsmc.c
  * @author  MCU Application Team
  * @brief   FSMC Low Layer HAL module driver.
  *
  *          This file provides firmware functions to manage the following
  *          functionalities of the Flexible Memory Controller (FSMC) peripheral memories:
  *           + Initialization/de-initialization functions
  *           + Peripheral Control functions
  *           + Peripheral State functions
  *
  @verbatim
  ==============================================================================
                        ##### FSMC peripheral features #####
  ==============================================================================
  [..] The Flexible memory controller (FSMC) includes following memory controllers:
       (+) The NOR/PSRAM memory controller
       (+) The NAND memory controller
       (+) The Synchronous DRAM (SDRAM) controller

  [..] The FSMC functional block makes the interface with synchronous and asynchronous static
       memories and SDRAM memories. Its main purposes are:
       (+) to translate AHB transactions into the appropriate external device protocol
       (+) to meet the access time requirements of the external memory devices

  [..] All external memories share the addresses, data and control signals with the controller.
       Each external device is accessed by means of a unique Chip Select. The FSMC performs
       only one access at a time to an external device.
       The main features of the FSMC controller are the following:
        (+) Interface with static-memory mapped devices including:
           (++) Static random access memory (SRAM)
           (++) Read-only memory (ROM)
           (++) NOR Flash memory/OneNAND Flash memory
           (++) Two banks of NAND Flash memory with ECC hardware to check up to 2 Kbytes of
                data
        (+) Interface with synchronous DRAM (SDRAM) memories
        (+) Independent Chip Select control for each memory bank
        (+) Independent configuration for each memory bank

  @endverbatim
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

/* Includes ------------------------------------------------------------------*/
#include "py32h8xx_hal.h"

/** @addtogroup PY32H859_LL_Driver
  * @{
  */
#if (((defined HAL_NOR_MODULE_ENABLED || defined HAL_SRAM_MODULE_ENABLED)) || defined HAL_NAND_MODULE_ENABLED)

/** @defgroup FSMC_LL  FSMC
  * @brief FSMC driver modules
  * @{
  */
	
/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/

/** @defgroup FSMC_LL_Private_Constants FSMC Private Constants
  * @{
  */
/** @defgroup SMC_LL_Private_Constants SMC Private Constants
  * @{
  */
/* ----------------------- SMC registers bit mask --------------------------- */
/* --- SMC_MB1CR Register ---*/
/* SMC_MB1CR register clear mask */
#define MB1CR_CLEAR_MASK         ((uint32_t)(SMC_MB1CR1_MWID  | SMC_MB1CR1_RBL  | \
                                             SMC_MB1CR1_WBL   | SMC_MB1CR1_ADV  | \
                                             SMC_MB1CR1_BLS   | SMC_MB1CR1_BA))
                                             
/* --- SMC_MB1TR Register ---*/
/* SMC_MB1TR register clear mask */
#define MB1TR_CLEAR_MASK         ((uint32_t)(SMC_MB1TR1_TRC    | SMC_MB1TR1_TWC    | \
                                             SMC_MB1TR1_TCEOE  | SMC_MB1TR1_TWP    | \
                                             SMC_MB1TR1_TPC    | SMC_MB1TR1_TTR    | \
                                             SMC_MB1TR1_WE))
                                             
/* --- SMC_MB2CR Register ---*/
/* SMC_MB2CR register clear mask */
#define MB2CR_CLEAR_MASK         (uint32_t)(SMC_MB2CR1_MWID)

/* --- SMC_MB2TR Register ---*/
/* SMC_MB2TR register clear mask */
#define MB2TR_CLEAR_MASK         ((uint32_t)(SMC_MB2TR1_TRC   | SMC_MB2TR1_TWC    | \
                                             SMC_MB2TR1_TREA  | SMC_MB2TR1_TWP    | \
                                             SMC_MB2TR1_TCLR  | SMC_MB2TR1_TAR    | \
                                             SMC_MB2TR1_TRR))
                                             
/* --- SMC_CMDR Register ---*/
/* SMC_CMDR register clear mask */
#define CMDR_CLEAR_MASK           ((uint32_t)(SMC_CMDR_CS | SMC_CMDR_CMDTYPE | SMC_CMDR_ADDR))

/* --- SMC_ECCCFGR Register ---*/
/* SMC_ECCCFGR register clear mask */
#define ECCCFGR_CLEAR_MASK       ((uint32_t)(SMC_ECCCFGR_PS       | SMC_ECCCFGR_JUMP        | \
                                             SMC_ECCCFGR_A8IGNORE | SMC_ECCCFGR_EXBE | \
                                             SMC_ECCCFGR_EXBS     | SMC_ECCCFGR_MODE))
                                             
/* --- SMC_ECCCMDR1 Register ---*/
/* SMC_ECCCMDR1 register clear mask */
#define ECCCMDR1_CLEAR_MASK       ((uint32_t)(SMC_ECCCMDR1_WC  | SMC_ECCCMDR1_RC   | \
                                              SMC_ECCCMDR1_RCE | SMC_ECCCMDR1_RCEV))
                                              
/* --- SMC_ECCCMDR2 Register ---*/
/* SMC_ECCCMDR2 register clear mask */
#define ECCCMDR2_CLEAR_MASK       ((uint32_t)(SMC_ECCCMDR2_WCC  | SMC_ECCCMDR2_RCC   | \
                                              SMC_ECCCMDR2_RCCE | SMC_ECCCMDR2_RCCEV))
/**
  * @}
  */
/**
  * @}
  */

/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
/* Exported functions --------------------------------------------------------*/

/** @defgroup FSMC_LL_Exported_Functions FSMC Exported Functions
  * @{
  */


/** @defgroup SMC_LL_Exported_Functions_NORSRAM SMC NOR SRAM Exported Functions
  * @brief  NORSRAM Controller functions
  *
  @verbatim
  ==============================================================================
                   ##### How to use NORSRAM device driver #####
  ==============================================================================

  [..]
    This driver contains a set of APIs to interface with the SMC NORSRAM banks in order
    to run the NORSRAM external devices.

    (+) SMC NORSRAM bank reset using the function SMC_NORSRAM_DeInit()
    (+) SMC NORSRAM bank control configuration using the function SMC_NORSRAM_Init()
    (+) SMC NORSRAM bank timing configuration using the function SMC_NORSRAM_Timing_Init()

@endverbatim
  * @{
  */

/** @defgroup SMC_LL_NORSRAM_Exported_Functions_Group1 Initialization and de-initialization functions
  * @brief    Initialization and Configuration functions
  *
  @verbatim
  ==============================================================================
              ##### Initialization and de_initialization functions #####
  ==============================================================================
  [..]
    This section provides functions allowing to:
    (+) Initialize and configure the SMC NORSRAM interface
    (+) De-initialize the SMC NORSRAM interface
    (+) Configure the SMC clock and associated GPIOs

@endverbatim
  * @{
  */

/**
  * @brief  Initialize the SMC_NORSRAM device according to the specified
  *         control parameters in the SMC_NORSRAM_InitTypeDef
  * @param  Device Pointer to NORSRAM device instance
  * @param  Init Pointer to NORSRAM Initialization structure
  * @retval HAL status
  */
HAL_StatusTypeDef  SMC_NORSRAM_Init(SMC_TypeDef *Device, SMC_NORSRAM_InitTypeDef *Init)
{
  uint32_t cr_reg = 0 , cmd_reg = 0 ;

  /* Check the parameters */
  assert_param(IS_SMC_NORSRAM_DEVICE(Device));
  assert_param(IS_SMC_NORSRAM_MEMORY(Init->MemoryType));
  assert_param(IS_SMC_NORSRAM_MEMORY_WIDTH(Init->MemoryDataWidth));
  assert_param(IS_SMC_NORSRAM_READ_BURSTLENGTH(Init->ReadBurstLength));
  assert_param(IS_SMC_NORSRAM_WRITE_BURSTLENGTH(Init->WriteBurstLength));
  assert_param(IS_SMC_NORSRAM_ADDRESS_VALID_SIGNAL(Init->AddressValidSignal));
  assert_param(IS_SMC_NORSRAM_BYTE_LANE_STROBE(Init->ByteLaneStrobe));
  assert_param(IS_SMC_NORSRAM_BURST_ALIGN(Init->BurstAlign));
  assert_param(IS_SMC_NORSRAM_CS(Init->Command.ChipSelect));
  assert_param(IS_SMC_NORSRAM_COMMAND_TYPE(Init->Command.CommandType));
  assert_param(IS_SMC_NORSRAM_ADDRESS(Init->Command.Address));

  SET_BIT(RCC->APBENR1, RCC_APBENR1_SYSCFGEN);
  MODIFY_REG(SYSCFG->CFGR1, SYSCFG_CFGR1_FSMC_MUX, 0U);
  
  /* Set NORSRAM device control parameters */
  if (Init->MemoryType == SMC_MEMORY_TYPE_NOR)
  {
    SET_BIT(SYSCFG->CFGR1, SYSCFG_CFGR1_SMC_NOR_PGM_AUX);
  }
  
  cr_reg = (Init->MemoryDataWidth    | \
            Init->ReadBurstLength    | \
            Init->WriteBurstLength   | \
            Init->AddressValidSignal | \
            Init->ByteLaneStrobe     | \
            Init->BurstAlign);
  
  MODIFY_REG(Device->CR, MB1CR_CLEAR_MASK, cr_reg);
  
  cmd_reg = (Init->Command.ChipSelect  | \
             Init->Command.CommandType | \
             Init->Command.Address);
  
  MODIFY_REG(Device->CMDR, CMDR_CLEAR_MASK, cmd_reg);
  
  return HAL_OK;
}

/**
  * @brief  DeInitialize the SMC_NORSRAM peripheral
  * @param  Device Pointer to NORSRAM device instance
  * @param  ChipSelect NORSRAM Chip Select number
  * @retval HAL status
  */
HAL_StatusTypeDef SMC_NORSRAM_DeInit(SMC_TypeDef *Device, uint32_t ChipSelect)
{
  /* Check the parameters */
  assert_param(IS_SMC_NORSRAM_DEVICE(Device));
  assert_param(IS_SMC_NORSRAM_CS(ChipSelect));

  /* De-initialize the SMC_NORSRAM device */
  if (ChipSelect == SMC_NORSRAM_CHIP_SELECT1)
  {
    Device->CR = 0x70FC0801U;
  }
  else
  {
    Device->CR = 0x74FC0801U;
  }
  
  Device->TR = 0x0002B3CCU;
  
  MODIFY_REG(Device->CMDR, CMDR_CLEAR_MASK, (ChipSelect & SMC_CMDR_CS) | SMC_CMD_UPDATE_REGS);

  return HAL_OK;
}

/**
  * @brief  Initialize the SMC_NORSRAM Timing according to the specified
  *         parameters in the SMC_NORSRAM_TimingTypeDef
  * @param  Device Pointer to NORSRAM device instance
  * @param  Timing Pointer to NORSRAM Timing structure
  * @retval HAL status
  */
HAL_StatusTypeDef SMC_NORSRAM_Timing_Init(SMC_TypeDef *Device, SMC_NORSRAM_TimingTypeDef *Timing)
{
  uint32_t tr_reg = 0 , cmd_reg = 0 ;

  /* Check the parameters */
  assert_param(IS_SMC_NORSRAM_DEVICE(Device));
  assert_param(IS_SMC_NORSRAM_TRC_TIME(Timing->TRCTime));
  assert_param(IS_SMC_NORSRAM_TWC_TIME(Timing->TWCTime));
  assert_param(IS_SMC_NORSRAM_TCEOE_TIME(Timing->TCEOETime));
  assert_param(IS_SMC_NORSRAM_TWP_TIME(Timing->TWPTime));
  assert_param(IS_SMC_NORSRAM_TPC_TIME(Timing->TPCTime));
  assert_param(IS_SMC_NORSRAM_TTR_TIME(Timing->TTRTime));
  assert_param(IS_SMC_NORSRAM_WE_TIME(Timing->WETime));
  assert_param(IS_SMC_NORSRAM_CS(Timing->Command.ChipSelect));
  assert_param(IS_SMC_NORSRAM_COMMAND_TYPE(Timing->Command.CommandType));
  assert_param(IS_SMC_NORSRAM_ADDRESS(Timing->Command.Address));
  
  tr_reg =((Timing->TRCTime   << SMC_TR_TRC_Pos  ) | \
           (Timing->TWCTime   << SMC_TR_TWC_Pos  ) | \
           (Timing->TCEOETime << SMC_TR_TCEOE_Pos) | \
           (Timing->TWPTime   << SMC_TR_TWP_Pos  ) | \
           (Timing->TPCTime   << SMC_TR_TPC_Pos  ) | \
           (Timing->TTRTime   << SMC_TR_TTR_Pos  ) | \
           Timing->WETime);
  
  MODIFY_REG(Device->TR, MB1TR_CLEAR_MASK, tr_reg);

  cmd_reg =( Timing->Command.ChipSelect    | \
             Timing->Command.CommandType   | \
             Timing->Command.Address);
  
  MODIFY_REG(Device->CMDR, CMDR_CLEAR_MASK, cmd_reg);

  return HAL_OK;
}

/**
  * @}
  */

/**
  * @}
  */


/** @defgroup SMC_LL_Exported_Functions_NAND SMC NAND Exported Functions
  * @brief    NAND Controller functions
  *
  @verbatim
  ==============================================================================
                    ##### How to use NAND device driver #####
  ==============================================================================
  [..]
    This driver contains a set of APIs to interface with the SMC NAND banks in order
    to run the NAND external devices.

    (+) SMC NAND bank reset using the function SMC_NAND_DeInit()
    (+) SMC NAND bank control configuration using the function SMC_NAND_Init()
    (+) SMC NAND bank timing configuration using the function
        SMC_NAND_Timing_Init()
    (+) SMC NAND bank configure ECC correction feature using the functions
        SMC_NAND_ECC_ModeConfig()
    (+) SMC NAND bank get ECC correction code using the function SMC_NAND_GetECCValue()

@endverbatim
  * @{
  */

/** @defgroup SMC_LL_NAND_Exported_Functions_Group1 Initialization and de-initialization functions
 *  @brief    Initialization and Configuration functions
 *
@verbatim
  ==============================================================================
              ##### Initialization and de_initialization functions #####
  ==============================================================================
  [..]
    This section provides functions allowing to:
    (+) Initialize and configure the SMC NAND interface
    (+) De-initialize the SMC NAND interface
    (+) Configure the SMC clock and associated GPIOs

@endverbatim
  * @{
  */

/**
  * @brief  Initializes the SMC_NAND device according to the specified
  *         control parameters in the SMC_NAND_InitTypeDef
  * @param  Device Pointer to NAND device instance
  * @param  Init Pointer to NAND Initialization structure
  * @retval HAL status
  */
HAL_StatusTypeDef SMC_NAND_Init(SMC_TypeDef *Device, SMC_NAND_InitTypeDef *Init)
{
  /* Check the parameters */
  assert_param(IS_SMC_NAND_DEVICE(Device));
  assert_param(IS_SMC_NAND_CS(Init->ChipSelect));
  assert_param(IS_SMC_NAND_MEMORY_WIDTH(Init->MemoryDataWidth));

  SET_BIT(RCC->APBENR1, RCC_APBENR1_SYSCFGEN);
  MODIFY_REG(SYSCFG->CFGR1, SYSCFG_CFGR1_FSMC_MUX, SYSCFG_CFGR1_FSMC_MUX_1);
  
  MODIFY_REG(Device->CR, MB2CR_CLEAR_MASK, Init->MemoryDataWidth);
  
  MODIFY_REG(Device->CMDR, CMDR_CLEAR_MASK, (Init->ChipSelect | SMC_CMD_UPDATE_REGS));

  return HAL_OK;
}

/**
  * @brief  Initializes the SMC_NAND Timing according to the specified
  *         parameters in the SMC_NAND_TimingTypeDef
  * @param  Device Pointer to NAND device instance
  * @param  Timing Pointer to NAND timing structure
  * @param  ChipSelect NAND Chip Select number
  * @retval HAL status
  */
HAL_StatusTypeDef SMC_NAND_Timing_Init(SMC_TypeDef *Device, SMC_NAND_TimingTypeDef *Timing, uint32_t ChipSelect)
{
  uint32_t tr_reg = 0;
  
  /* Check the parameters */
  assert_param(IS_SMC_NAND_DEVICE(Device));
  assert_param(IS_SMC_NAND_TRC_TIME(Timing->TRCTime));
  assert_param(IS_SMC_NAND_TWC_TIME(Timing->TWCTime));
  assert_param(IS_SMC_NAND_TREA_TIME(Timing->TREATime));
  assert_param(IS_SMC_NAND_TWP_TIME(Timing->TWPTime));
  assert_param(IS_SMC_NAND_TCLR_TIME(Timing->TCLRTime));
  assert_param(IS_SMC_NAND_TAR_TIME(Timing->TARTime));
  assert_param(IS_SMC_NAND_TRR_TIME(Timing->TRRTime));
  assert_param(IS_SMC_NAND_CS(ChipSelect));

  tr_reg =((Timing->TRCTime  << SMC_TR_TRC_Pos ) | \
           (Timing->TWCTime  << SMC_TR_TWC_Pos ) | \
           (Timing->TREATime << SMC_TR_TREA_Pos) | \
           (Timing->TWPTime  << SMC_TR_TWP_Pos ) | \
           (Timing->TCLRTime << SMC_TR_TCLR_Pos) | \
           (Timing->TARTime  << SMC_TR_TAR_Pos ) | \
           (Timing->TRRTime  << SMC_TR_TRR_Pos ));
  
  MODIFY_REG(Device->TR, MB2TR_CLEAR_MASK, tr_reg);
  
  MODIFY_REG(Device->CMDR, CMDR_CLEAR_MASK, (ChipSelect | SMC_CMD_UPDATE_REGS));

  return HAL_OK;
}
/**
  * @brief  Initializes the SMC_NAND ECC according to the specified
  *         control parameters in the SMC_NAND_ECCTypeDef
  * @param  Device Pointer to NAND device instance
  * @param  ECC Pointer to NAND ECC structure
  * @retval HAL status
  */
HAL_StatusTypeDef SMC_NAND_ECC_Init(SMC_TypeDef *Device, SMC_NAND_ECCTypeDef *ECC)
{
  uint32_t ecccfgr_reg = 0;
  
  /* Check the parameters */
  assert_param(IS_SMC_NAND_DEVICE(Device));
  assert_param(IS_SMC_NAND_ECC_MODE(ECC->ECCMode));
  assert_param(IS_SMC_NAND_ECC_PAGE_SIZE(ECC->ECCPageSize));
  assert_param(IS_SMC_NAND_ECC_READ_MODE(ECC->ECCReadMode));
  assert_param(IS_SMC_NAND_ECC_JUMP(ECC->ECCJump));
  assert_param(IS_SMC_NAND_ECC_IGNORE_A8(ECC->ECCIgnoreA8));
  assert_param(IS_SMC_NAND_ECC_EXTRA_BLOCK(ECC->ECCExtraBlock));
  assert_param(IS_SMC_NAND_ECC_EXTRA_BLOCK_SIZE(ECC->ECCExtraBlockSize));

  ecccfgr_reg = (ECC->ECCMode           | \
                 ECC->ECCPageSize       | \
                 ECC->ECCReadMode       | \
                 ECC->ECCJump           | \
                 ECC->ECCIgnoreA8       | \
                 ECC->ECCExtraBlock     | \
                 ECC->ECCExtraBlockSize);
  
  MODIFY_REG(Device->ECCCFGR, ECCCFGR_CLEAR_MASK, ecccfgr_reg);
  
  return HAL_OK;
}
/**
  * @brief  Configure the SMC_NAND ECC command to the specified
  *         control parameters in the SMC_NAND_ECC_CommandTypeDef
  * @param  Device Pointer to NAND device instance
  * @param  Command Pointer to NAND ECC Command structure
  * @retval HAL status
  */
HAL_StatusTypeDef SMC_NAND_ECC_Command_Config(SMC_TypeDef *Device, SMC_NAND_ECC_CommandTypeDef *Command)
{
  uint32_t ecccmdr1_reg = 0;
  
  /* Check the parameters */
  assert_param(IS_SMC_NAND_DEVICE(Device));
  assert_param(IS_SMC_NAND_ECC_COMMAND(Command->ECCCommandWrite));
  assert_param(IS_SMC_NAND_ECC_COMMAND(Command->ECCCommandRead));
  assert_param(IS_SMC_NAND_ECC_COMMAND(Command->ECCCommandReadEnd));
  assert_param(IS_SMC_NAND_ECC_COMMAND_VALID(Command->ECCCommandReadEndValid));

  ecccmdr1_reg = (((Command->ECCCommandWrite      ) << SMC_ECCCMDR1_WC_Pos ) | \
                  ((Command->ECCCommandRead       ) << SMC_ECCCMDR1_RC_Pos ) | \
                  ((Command->ECCCommandReadEnd    ) << SMC_ECCCMDR1_RCE_Pos) | \
                  Command->ECCCommandReadEndValid);

  MODIFY_REG(Device->ECCCMDR1, ECCCMDR1_CLEAR_MASK, ecccmdr1_reg);
  
  return HAL_OK;
}
/**
  * @brief  Configure the SMC_NAND ECC Jump command to the specified
  *         control parameters in the SMC_NAND_ECC_Jump_CommandTypeDef
  * @param  Device Pointer to NAND device instance
  * @param  Command Pointer to NAND ECC Jump Command structure
  * @retval HAL status
  */
HAL_StatusTypeDef SMC_NAND_ECC_Jump_Command_Config(SMC_TypeDef *Device, SMC_NAND_ECC_Jump_CommandTypeDef *Command)
{
  uint32_t ecccmdr2_reg = 0;
  
  /* Check the parameters */
  assert_param(IS_SMC_NAND_DEVICE(Device));
  assert_param(IS_SMC_NAND_ECC_COMMAND(Command->ECCJumpCommandWrite));
  assert_param(IS_SMC_NAND_ECC_COMMAND(Command->ECCJumpCommandRead));
  assert_param(IS_SMC_NAND_ECC_COMMAND(Command->ECCJumpCommandReadEnd));
  assert_param(IS_SMC_NAND_ECC_COMMAND_VALID(Command->ECCJumpCommandReadEndValid));

  ecccmdr2_reg = ((Command->ECCJumpCommandWrite       ) << SMC_ECCCMDR2_WCC_Pos  | \
                  (Command->ECCJumpCommandRead        ) << SMC_ECCCMDR2_RCC_Pos  | \
                  (Command->ECCJumpCommandReadEnd     ) << SMC_ECCCMDR2_RCCE_Pos | \
                  (Command->ECCJumpCommandReadEndValid));

  MODIFY_REG(Device->ECCCMDR2, ECCCMDR2_CLEAR_MASK, ecccmdr2_reg);
  
  return HAL_OK;
}

/**
  * @brief  DeInitializes the SMC_NAND device
  * @param  Device Pointer to NAND device instance
  * @param  ChipSelect NAND Chip Select number
  * @retval HAL status
  */
HAL_StatusTypeDef SMC_NAND_DeInit(SMC_TypeDef *Device, uint32_t ChipSelect)
{
  /* Check the parameters */
  assert_param(IS_SMC_NAND_DEVICE(Device));
  assert_param(IS_SMC_NAND_CS(ChipSelect));

  /* Disable the NAND Bank */
  MODIFY_REG(SYSCFG->CFGR1, SYSCFG_CFGR1_FSMC_MUX, 0U);

  /* De-initialize the NAND */
  if (ChipSelect == SMC_NAND_CHIP_SELECT1)
  {
    Device->CR = 0x78FF0001U;
  }
  else
  {
    Device->CR = 0x7FFF0001U;
  }
  
  Device->TR = 0x0024ABCCU;
  
  MODIFY_REG(Device->CMDR, CMDR_CLEAR_MASK, (ChipSelect & SMC_CMDR_CS) | SMC_CMD_UPDATE_REGS);

  return HAL_OK;
}

/**
  * @brief  DeInitializes the SMC_NAND device
  * @param  Device Pointer to NAND device instance
  * @retval HAL status
  */
HAL_StatusTypeDef SMC_NAND_ECC_DeInit(SMC_TypeDef *Device)
{
  /* Check the parameters */
  assert_param(IS_SMC_NAND_DEVICE(Device));

  /* De-initialize the NAND ECC */
  Device->ECCCFGR = 0x00000000U;
  
  Device->ECCCMDR1 = 0x01300080U;
  
  Device->ECCCMDR2 = 0x01E00585U;

  return HAL_OK;
}

/**
  * @}
  */

/** @defgroup HAL_SMC_NAND_Group2 Peripheral Control functions
  *  @brief   management functions
  *
@verbatim
  ==============================================================================
                       ##### SMC_NAND Control functions #####
  ==============================================================================
  [..]
    This subsection provides a set of functions allowing to control dynamically
    the SMC NAND interface.

@endverbatim
  * @{
  */
/**
  * @brief  Configure dynamically SMC_NAND ECC Mode.
  * @param  Device Pointer to NAND device instance
  * @param  Mode specifies the NAND ECC Mode.
  *          This parameter can be one of the following values:
  *            @arg @ref SMC_NAND_ECC_MODE_BYPASS
  *            @arg @ref SMC_NAND_ECC_MODE_BUS   
  *            @arg @ref SMC_NAND_ECC_MODE_MEMORY
  * @retval HAL status
  */
HAL_StatusTypeDef SMC_NAND_ECC_ModeConfig(SMC_TypeDef *Device, uint32_t Mode)
{
  /* Check the parameters */
  assert_param(IS_SMC_NAND_DEVICE(Device));
  assert_param(IS_SMC_NAND_ECC_MODE(Mode));

  MODIFY_REG(Device->ECCCFGR, SMC_ECCCFGR_MODE, Mode);

  return HAL_OK;
}
/**
  * @brief  Get SMC_NAND ECC value.
  * @param  Device Pointer to NAND device instance
  * @param  ECCBlock NAND ECC Block number (value can be 1, 2, 3, 4, 5)
  * @retval ECC value
  */
uint32_t SMC_NAND_GetECCValue(SMC_TypeDef *Device, uint32_t ECCBlock)
{
  /* Check the parameters */
  assert_param(IS_SMC_NAND_DEVICE(Device));
  assert_param(IS_SMC_NAND_ECC_BLOCK(ECCBlock));

  /* Get the ECCVAL register value */
  return (uint32_t)((*((&(Device->ECCVAL1)) + (ECCBlock - 1U))) & SMC_ECCVAL1_VALUE);
}
/**
  * @brief  Get SMC_NAND ECC Error Location.
  * @param  Device Pointer to NAND device instance
  * @param  ECCBlock NAND ECC Block number (value can be 1, 2, 3, 4, 5)
  * @retval ECC Error Location
  */
uint32_t SMC_NAND_GetECCErrorLocation(SMC_TypeDef *Device, uint32_t ECCBlock)
{
  /* Check the parameters */
  assert_param(IS_SMC_NAND_DEVICE(Device));
  assert_param(IS_SMC_NAND_ECC_BLOCK(ECCBlock));

  /* Return the ECC error location */
  return (uint32_t)((*((&(Device->ECCVAL1)) + (ECCBlock - 1U))) & SMC_ECCVAL1_VALUE);
}
/**
  * @brief  Get SMC_NAND ECC address.
  * @param  Device Pointer to NAND device instance
  * @param  ECCAddressLow Pointer to NAND ECC low address
  * @param  ECCAddressHigh Pointer to NAND ECC high address
  * @retval HAL status
  */
HAL_StatusTypeDef SMC_NAND_GetECCAddress(SMC_TypeDef *Device, uint32_t *ECCAddressLow, uint32_t *ECCAddressHigh)
{
  /* Check the parameters */
  assert_param(IS_SMC_NAND_DEVICE(Device));

  /* Get the ECCADDRL register value */
  *ECCAddressLow = (uint32_t)(Device->ECCADDRL);
  
  /* Get the ECCADDRH register value */
  *ECCAddressHigh = (uint32_t)((Device->ECCADDRH) & SMC_ECCADDRH_ADDR);
  
  return HAL_OK;
}
/**
  * @}
  */

/**
  * @}
  */
#endif /* HAL_NOR_MODULE_ENABLED */

#if (defined HAL_SDRAM_MODULE_ENABLED)
/** @defgroup FSMC_LL_Private_Constants FSMC Private Constants
  * @{
  */
/** @defgroup DMC_LL_Private_Constants DMC Private Constants
  * @{
  */
/* ----------------------- DMC registers bit mask --------------------------- */
/* --- DMC_CFGR Register ---*/
/* DMC_CFGR register clear mask */
#define CFGR_CLEAR_MASK           ((uint32_t)(DMC_CFGR_NB | DMC_CFGR_NR | DMC_CFGR_NC | DMC_CFGR_FALLEDGE))

/* --- DMC_CR Register ---*/
/* DMC_CR register clear mask */
#define CR_CLEAR_MASK             ((uint32_t)(DMC_CR_PDLY | DMC_CR_RBSR | DMC_CR_RASR | DMC_CR_RPIPE | DMC_CR_NOB))

/* --- DMC_TR1 Register ---*/
/* DMC_TR1 register clear mask */
#define TR1_CLEAR_MASK           ((uint32_t)(DMC_TR1_TRC  | DMC_TR1_TRAS   | \
                                             DMC_TR1_TRCD | DMC_TR1_TRP    | \
                                             DMC_TR1_TWR  | DMC_TR1_TRCAR  | \
                                             DMC_TR1_TXSR))
                                             
/* --- DMC_TR2 Register ---*/
/* DMC_TR2 register clear mask */
#define TR2_CLEAR_MASK           ((uint32_t)(DMC_TR2_TINIT | DMC_TR2_NRFS))
  
/**
  * @}
  */

/**
  * @}
  */
/** @defgroup DMC_LL_Exported_Functions DMC Exported Functions
  * @{
  */
/** @defgroup DMC_LL_SDRAM SDRAM
  * @brief    SDRAM Controller functions
  *
  @verbatim
  ==============================================================================
                     ##### How to use SDRAM device driver #####
  ==============================================================================
  [..]
    This driver contains a set of APIs to interface with the DMC SDRAM banks in order
    to run the SDRAM external devices.

    (+) DMC SDRAM bank reset using the function DMC_SDRAM_DeInit()
    (+) DMC SDRAM bank control configuration using the function DMC_SDRAM_Init()
    (+) DMC SDRAM bank timing configuration using the function DMC_SDRAM_Timing_Init()
    (+) DMC SDRAM bank send command using the function DMC_SDRAM_SendCommand()

@endverbatim
  * @{
  */

/** @addtogroup DMC_LL_SDRAM_Private_Functions_Group1
  *  @brief    Initialization and Configuration functions
  *
@verbatim
  ==============================================================================
              ##### Initialization and de_initialization functions #####
  ==============================================================================
  [..]
    This section provides functions allowing to:
    (+) Initialize and configure the DMC SDRAM interface
    (+) De-initialize the DMC SDRAM interface
    (+) Configure the DMC clock and associated GPIOs

@endverbatim
  * @{
  */

/**
  * @brief  Initializes the DMC_SDRAM device according to the specified
  *         control parameters in the DMC_SDRAM_InitTypeDef
  * @param  Device Pointer to SDRAM device instance
  * @param  Init Pointer to SDRAM Initialization structure
  * @retval HAL status
  */
HAL_StatusTypeDef DMC_SDRAM_Init(DMC_TypeDef *Device, DMC_SDRAM_InitTypeDef *Init)
{
  uint32_t cfgr_reg = 0;
  uint32_t cr_reg = 0;
  
  /* Check the parameters */
  assert_param(IS_DMC_SDRAM_DEVICE(Device));
  assert_param(IS_DMC_INTERNALBANK_NUMBER(Init->InternalBankNumber));
  assert_param(IS_DMC_ROWBITS_NUMBER(Init->RowBitsNumber));
  assert_param(IS_DMC_COLUMNBITS_NUMBER(Init->ColumnBitsNumber));
  assert_param(IS_DMC_TRIGGER_EDGE(Init->TriggerEdge));
  assert_param(IS_DMC_PRECHARGE_DELAY(Init->PrechargeDelay));
  assert_param(IS_DMC_REFRESH_BEFORE_SELF_REFRESH(Init->RefreshBeforeSelfRefresh));
  assert_param(IS_DMC_REFRESH_AFTER_SELF_REFRESH(Init->RefreshAfterSelfRefresh));
  assert_param(IS_DMC_READPIPE_DELAY(Init->ReadPipeDelay));
  assert_param(IS_DMC_OPEN_BANK_NUMBER(Init->OpenBanksBumber));
  assert_param(IS_DMC_CAS_LATENCY(Init->CASLatency));
  
  SET_BIT(RCC->APBENR1, RCC_APBENR1_SYSCFGEN);
  MODIFY_REG(SYSCFG->CFGR1, SYSCFG_CFGR1_FSMC_MUX, SYSCFG_CFGR1_FSMC_MUX_0);
  
  cfgr_reg = (Init->InternalBankNumber | \
              Init->RowBitsNumber      | \
              Init->ColumnBitsNumber   | \
              Init->TriggerEdge);
  
  MODIFY_REG(Device->CFGR, CFGR_CLEAR_MASK, cfgr_reg);
  
  cr_reg = (Init->PrechargeDelay | \
            Init->RefreshBeforeSelfRefresh      | \
            (Init->RefreshAfterSelfRefresh << 1U)   | \
            Init->ReadPipeDelay | \
            Init->OpenBanksBumber);
  
  MODIFY_REG(Device->CR, CR_CLEAR_MASK, cr_reg);
  
  MODIFY_REG(Device->TR1, DMC_TR1_CAS, Init->CASLatency);
  
  return HAL_OK;
}


/**
  * @brief  Initializes the DMC_SDRAM device timing according to the specified
  *         parameters in the DMC_SDRAM_TimingTypeDef
  * @param  Device Pointer to SDRAM device instance
  * @param  Timing Pointer to SDRAM Timing structure
  * @retval HAL status
  */
HAL_StatusTypeDef DMC_SDRAM_Timing_Init(DMC_TypeDef *Device, DMC_SDRAM_TimingTypeDef *Timing)
{
  uint32_t tr1_reg = 0;
  /* Check the parameters */
  assert_param(IS_DMC_SDRAM_DEVICE(Device));
  assert_param(IS_DMC_SELFREFRESH_TIME(Timing->SelfRefreshTime));
  assert_param(IS_DMC_RCD_DELAY(Timing->RCDDelay));
  assert_param(IS_DMC_RP_DELAY(Timing->RPDelay));
  assert_param(IS_DMC_WRITE_RECOVERY_TIME(Timing->WriteRecoveryTime));
  assert_param(IS_DMC_RCAR_DELAY(Timing->RCARDelay));
  assert_param(IS_DMC_EXITSELFREFRESH_DELAY(Timing->ExitSelfRefreshDelay));
  assert_param(IS_DMC_ROWCYCLE_DELAY(Timing->RowCycleDelay));

  tr1_reg = ((((Timing->SelfRefreshTime) - 1U)      << DMC_TR1_TRAS_Pos)  | \
             (((Timing->RCDDelay) - 1U)             << DMC_TR1_TRCD_Pos)  | \
             (((Timing->RPDelay) - 1U)              << DMC_TR1_TRP_Pos)   | \
             (((Timing->WriteRecoveryTime) - 1U)    << DMC_TR1_TWR_Pos)   | \
             (((Timing->RCARDelay) - 1U)            << DMC_TR1_TRCAR_Pos) | \
             (((Timing->ExitSelfRefreshDelay) - 1U) << DMC_TR1_TXSR_Pos)  | \
             (((Timing->RowCycleDelay) - 1U)        << DMC_TR1_TRC_Pos));
  
  MODIFY_REG(Device->TR1, TR1_CLEAR_MASK, tr1_reg);
  
  return HAL_OK;
}

/**
  * @brief  Configure the DMC_SDRAM device according to the specified
  *         control parameters in the DMC_SDRAM_Chip_SelectTypeDef
  * @param  Device Pointer to SDRAM device instance
  * @param  ChipSelect Pointer to SDRAM Chip Select structure
  * @retval HAL status
  */
HAL_StatusTypeDef DMC_SDRAM_Chip_Select_Config(DMC_TypeDef *Device, DMC_SDRAM_Chip_SelectTypeDef *ChipSelect)
{
  /* Check the parameters */
  assert_param(IS_DMC_SDRAM_DEVICE(Device));
  assert_param(IS_DMC_SDRAM_BASE_ADDRESS(ChipSelect->ChipSelect1BaseAddress));
  assert_param(IS_DMC_SDRAM_SIZE(ChipSelect->ChipSelect1Size));
  assert_param(IS_DMC_SDRAM_BASE_ADDRESS(ChipSelect->ChipSelect2BaseAddress));
  assert_param(IS_DMC_SDRAM_SIZE(ChipSelect->ChipSelect2Size));

  MODIFY_REG(Device->CSLR1, DMC_CSLR1_CS1ADDRH, (ChipSelect->ChipSelect1BaseAddress & DMC_CSLR1_CS1ADDRH));
  MODIFY_REG(Device->MSKR1, DMC_MSKR1_MS, (ChipSelect->ChipSelect1Size));
  MODIFY_REG(Device->CSLR2, DMC_CSLR2_CS2ADDRH, (ChipSelect->ChipSelect2BaseAddress & DMC_CSLR2_CS2ADDRH));
  MODIFY_REG(Device->MSKR2, DMC_MSKR2_MS, (ChipSelect->ChipSelect2Size));
  
  return HAL_OK;
}

/**
  * @brief  DeInitializes the DMC_SDRAM peripheral
  * @param  Device Pointer to SDRAM device instance
  * @retval HAL status
  */
HAL_StatusTypeDef DMC_SDRAM_DeInit(DMC_TypeDef *Device)
{
  /* Check the parameters */
  assert_param(IS_DMC_SDRAM_DEVICE(Device));

  MODIFY_REG(SYSCFG->CFGR1, SYSCFG_CFGR1_FSMC_MUX, 0U);
  
  /* De-initialize the SDRAM device */
  Device->CFGR = 0x00141188U;
  Device->CR   = 0x00003008U;
  Device->TR1  = 0x016A948DU;
  Device->TR2  = 0x00070008U;

  return HAL_OK;
}

/**
  * @}
  */

/** @addtogroup DMC_LL_SDRAMPrivate_Functions_Group2
  *  @brief   management functions
  *
@verbatim
  ==============================================================================
                      ##### DMC_SDRAM Control functions #####
  ==============================================================================
  [..]
    This subsection provides a set of functions allowing to control dynamically
    the DMC SDRAM interface.

@endverbatim
  * @{
  */


/**
  * @brief  Send Command to the DMC SDRAM bank
  * @param  Device Pointer to SDRAM device instance
  * @param  CommandMode specifies the SDRAM command mode.
  *            @arg @ref DMC_SDRAM_CMD_NORMAL_MODE      
  *            @arg @ref DMC_SDRAM_CMD_INITIALIZE_MODE  
  *            @arg @ref DMC_SDRAM_CMD_LOAD_MODE        
  *            @arg @ref DMC_SDRAM_CMD_SELFREFRESH_MODE 
  *            @arg @ref DMC_SDRAM_CMD_POWERDOWN_MODE   
  * @param  Timeout Timeout wait value
  * @retval HAL state
  */
HAL_StatusTypeDef DMC_SDRAM_SendCommand(DMC_TypeDef *Device, uint32_t CommandMode, uint32_t Timeout)
{
  uint32_t cr_reg;
  /* Check the parameters */
  assert_param(IS_DMC_SDRAM_DEVICE(Device));
  assert_param(IS_DMC_COMMAND_MODE(CommandMode));

  cr_reg = (DMC_CR_INITIALIZE | DMC_CR_SR | \
            DMC_CR_PDMODE | DMC_CR_MODEREG);
  /* Set command register */
  MODIFY_REG(Device->CR, cr_reg, CommandMode);
  
  /* Prevent unused argument(s) compilation warning */
  UNUSED(Timeout);
  return HAL_OK;
}
/**
  * @brief  Program the SDRAM Memory Refresh rate.
  * @param  Device Pointer to SDRAM device instance
  * @param  RefreshRate The SDRAM refresh rate value.
  * @retval HAL state
  */
HAL_StatusTypeDef DMC_SDRAM_ProgramRefreshRate(DMC_TypeDef *Device, uint32_t RefreshRate)
{
  /* Check the parameters */
  assert_param(IS_DMC_SDRAM_DEVICE(Device));
  assert_param(IS_DMC_REFRESH_RATE(RefreshRate));

  /* Set the refresh rate in command register */
  MODIFY_REG(Device->RTR, DMC_RTR_COUNT, (RefreshRate << DMC_RTR_COUNT_Pos));

  return HAL_OK;
}

/**
  * @brief  Set the number of consecutive SDRAM memory auto-refresh commands during initialization sequence.
  * @param  Device Pointer to SDRAM device instance
  * @param  AutoRefreshNumber Specifies the auto Refresh number.
  * @retval HAL state
  */
HAL_StatusTypeDef DMC_SDRAM_SetInitAutoRefreshNumber(DMC_TypeDef *Device, uint32_t AutoRefreshNumber)
{
  /* Check the parameters */
  assert_param(IS_DMC_SDRAM_DEVICE(Device));
  assert_param(IS_DMC_AUTOREFRESH_NUMBER(AutoRefreshNumber));

  /* Set the Auto-refresh number in command register */
  MODIFY_REG(Device->TR2, DMC_TR2_NRFS, ((AutoRefreshNumber - 1U) << DMC_TR2_NRFS_Pos));

  return HAL_OK;
}

/**
  * @brief  Set the number of clock cycles to hold SDRAM inputs stable after power up, before issuing
  *         any commands..
  * @param  Device Pointer to SDRAM device instance
  * @param  ClockCycleNumber Specifies the clock cycles number.
  * @retval HAL state
  */
HAL_StatusTypeDef DMC_SDRAM_SetInitClockCycleNumber(DMC_TypeDef *Device, uint32_t ClockCycleNumber)
{
  /* Check the parameters */
  assert_param(IS_DMC_SDRAM_DEVICE(Device));
  assert_param(IS_DMC_CLOCK_CYCLE_NUMBER(ClockCycleNumber));

  /* Set the clock cycles */
  MODIFY_REG(Device->TR2, DMC_TR2_TINIT, (ClockCycleNumber << DMC_TR2_TINIT_Pos));

  return HAL_OK;
}

/**
  * @brief  Returns the indicated DMC SDRAM bank mode status.
  * @param  Device Pointer to SDRAM device instance
  * @retval The DMC SDRAM bank mode status, could be on of the following values:
  *         DMC_SDRAM_NORMAL_MODE, DMC_SDRAM_SELF_REFRESH_MODE ,
  *         DMC_SDRAM_POWER_DOWN_MODE, DMC_SDRAM_INITIALIZE_MODE or
  *         DMC_SDRAM_LOAD_MODE.
  */
uint32_t DMC_SDRAM_GetModeStatus(DMC_TypeDef *Device)
{
  /* Check the parameters */
  assert_param(IS_DMC_SDRAM_DEVICE(Device));

  /* Return the mode status */
  return ((uint32_t)(Device->CR & (DMC_CR_SRF | DMC_CR_PDMODE | DMC_CR_INITIALIZE | DMC_CR_MODEREG)));
}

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
#endif /* HAL_SDRAM_MODULE_ENABLED */
/**
  * @}
  */

/************************ (C) COPYRIGHT Puya *****END OF FILE****/
