/**
  ******************************************************************************
  * @file    py32h859_ll_sdmmc.c
  * @author  MCU Application Team
  * @brief   SDMMC Low Layer HAL module driver.
  *          This file provides firmware functions to manage the following 
  *          functionalities of the SDMMC peripheral:
  *           + Initialization/de-initialization functions
  *           + I/O operation functions
  *           + Peripheral Control functions 
  *           + Peripheral State functions
  *         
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
#include "py32h859_ll_sdmmc.h"

#if defined(SDMMC)

/** @addtogroup PY32H859_LL_Driver
  * @{
  */

/** @defgroup SDMMC_LL SDMMC
  * @brief Low layer module for SD
  * @{
  */

#if defined(HAL_SD_MODULE_ENABLED) || defined(HAL_MMC_MODULE_ENABLED)

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
static uint32_t SDMMC_GetCmdError(SDMMC_TypeDef *SDMMCx);
static uint32_t SDMMC_GetCmdResp1(SDMMC_TypeDef *SDMMCx, uint8_t SD_CMD, uint32_t Timeout);
static uint32_t SDMMC_GetCmdResp2(SDMMC_TypeDef *SDMMCx);
static uint32_t SDMMC_GetCmdResp3(SDMMC_TypeDef *SDMMCx);
static uint32_t SDMMC_GetCmdResp7(SDMMC_TypeDef *SDMMCx);
static uint32_t SDMMC_GetCmdResp6(SDMMC_TypeDef *SDMMCx, uint8_t SD_CMD, uint16_t *pRCA);

/* Exported functions --------------------------------------------------------*/

/** @defgroup SDMMC_LL_Exported_Functions SDMMC Low Layer Exported Functions
  * @{
  */

/** @defgroup HAL_SDMMC_LL_Group1 Initialization de-initialization functions 
 *  @brief    Initialization and Configuration functions 
 *
@verbatim    
 ===============================================================================
              ##### Initialization/de-initialization functions #####
 ===============================================================================
    [..]  This section provides functions allowing to:
 
@endverbatim
  * @{
  */

/**
  * @brief  Initializes the SDMMC according to the specified
  *         parameters in the SDMMC_InitTypeDef and create the associated handle.
  * @param  SDMMCx: Pointer to SDMMC register base
  * @param  Init: SDMMC initialization structure   
  * @retval HAL status
  */
HAL_StatusTypeDef SDMMC_Init(SDMMC_TypeDef *SDMMCx, SDMMC_InitTypeDef Init)
{
  /* Check the parameters */
  assert_param(IS_SDMMC_ALL_INSTANCE(SDMMCx));
  assert_param(IS_SDMMC_CLOCK_POWER_SAVE(Init.ClockPowerSave));
  assert_param(IS_SDMMC_BUS_WIDE(Init.BusWide));
  assert_param(IS_SDMMC_CLKDIV(Init.ClockDiv));
  
  MODIFY_REG(SDMMCx->CTR, ((SDMMC_CTR_CWID0_0 | SDMMC_CTR_CWID1_0) << Init.CardNum), (Init.BusWide << Init.CardNum));
  MODIFY_REG(SDMMCx->CER, (SDMMC_CER_LPMODE_0 << Init.CardNum), (Init.ClockPowerSave << Init.CardNum));
  
  SDMMC_SetClock(SDMMCx, Init.CardNum, Init.ClockDiv);

  return HAL_OK;
}

/**
  * @brief  Enables the SDMMC Clock.
  * @param  SDMMCx: Pointer to SDMMC register base.
  * @param  CardNum Card number
  * @retval None
  */
void SDMMC_ClockEnable(SDMMC_TypeDef *SDMMCx, uint32_t CardNum)
{
  SET_BIT(SDMMCx->CER, (SDMMC_CER_CKEN_0 << CardNum));

  /* Wait until start_cmd is cleared or an HLE is set; in case of an HLE, repeat the command */
  SDMMCx->CMD |= (SDMMC_CMD_STARTCMD_Msk | SDMMC_CMD_UPDCK_Msk |SDMMC_CMD_WAITTC_Msk);
  while(SDMMCx->CMD & SDMMC_CMD_STARTCMD_Msk);
}

/**
  * @brief  Disables the SDMMC Clock.
  * @param  SDMMCx: Pointer to SDMMC register base.
  * @param  CardNum Card number
  * @retval None
  */
void SDMMC_ClockDisable(SDMMC_TypeDef *SDMMCx, uint32_t CardNum)
{
  CLEAR_BIT(SDMMCx->CER, (SDMMC_CER_CKEN_0 << CardNum));

  /* Wait until start_cmd is cleared or an HLE is set; in case of an HLE, repeat the command */
  SDMMCx->CMD |= (SDMMC_CMD_STARTCMD_Msk | SDMMC_CMD_UPDCK_Msk |SDMMC_CMD_WAITTC_Msk);
  while(SDMMCx->CMD & SDMMC_CMD_STARTCMD_Msk);
}

/**
  * @brief  The SDMMC loads each of these registers only when the start_cmd bit and the
  *         Update_clk_regs_only bit in the CMD register are set. When a command is successfully loaded, the
  *         SDMMC Controller clears this bit, unless the SDMMC Controller already has another command in the
  *         queue, at which point it gives an HLE (Hardware Locked Error);
  * @param  SDMMCx: Pointer to SDMMC register base.
  * @param  CardNum Card number
  * @param  SDMMC_ClkDiv: clock dividor
  * @retval None
  */
void SDMMC_SetClock(SDMMC_TypeDef *SDMMCx, uint32_t CardNum, uint32_t SDMMC_ClkDiv)
{
  uint32_t tmpreg;
  tmpreg = SDMMCx->CKDR;
  /* 1. Confirm that no card is engaged in any transaction; if there is a transaction, wait until it finishes. */
  while(__SDMMC_IS_CARD_BUSY(SDMMCx));
  /* 2. Stop all clocks by writing xxxx0000 to the CLKENA register. Set the start_cmd,
  *   Update_clk_regs_only, and wait_prvdata_complete bits in the CMD register. Wait until start_cmd is
  *   cleared or an HLE is set; in case of an HLE, repeat the command.
  */
  
  SDMMC_ClockDisable(SDMMCx, CardNum);
  /* 3. Program the CLKDIV and CLKSRC registers, as required. Set the start_cmd, Update_clk_regs_only,
  *    and wait_prvdata_complete bits in the CMD register. Wait until start_cmd is cleared or an HLE is
  *    set; in case of an HLE, repeat the command.
  */
  tmpreg &= ~(SDMMC_CKDR_CKDIV0_Msk);
  tmpreg |= (uint32_t)(SDMMC_ClkDiv & SDMMC_CKDR_CKDIV0_Msk);
  
  /*4. Re-enable all clocks by programming the CLKENA register. Set the start_cmd,
  *   Update_clk_regs_only, and wait_prvdata_complete bits in the CMD register. Wait until start_cmd is
  *   cleared or an HLE is set; in case of an HLE, repeat the command.
  */
  SDMMCx->CKDR = tmpreg;
  SDMMC_ClockEnable(SDMMCx, CardNum);
}


/**
  * @}
  */

/** @defgroup HAL_SDMMC_LL_Group2 IO operation functions 
 *  @brief   Data transfers functions 
 *
@verbatim   
 ===============================================================================
                      ##### I/O operation functions #####
 ===============================================================================  
    [..]
    This subsection provides a set of functions allowing to manage the SDMMC data 
    transfers.

@endverbatim
  * @{
  */

/**
  * @brief  Read data (word) from Rx FIFO in blocking mode (polling) 
  * @param  SDMMCx: Pointer to SDMMC register base
  * @retval HAL status
  */
uint32_t SDMMC_ReadFIFO(SDMMC_TypeDef *SDMMCx)
{
  /* Read data from Rx FIFO */ 
  return (SDMMCx->FIFO);
}

/**
  * @brief  Write data (word) to Tx FIFO in blocking mode (polling) 
  * @param  SDMMCx: Pointer to SDMMC register base
  * @param  pWriteData: pointer to data to write
  * @retval HAL status
  */
HAL_StatusTypeDef SDMMC_WriteFIFO(SDMMC_TypeDef *SDMMCx, uint32_t *pWriteData)
{ 
  /* Write data to FIFO */ 
  SDMMCx->FIFO = *pWriteData;

  return HAL_OK;
}

/**
  * @}
  */

/** @defgroup HAL_SDMMC_LL_Group3 Peripheral Control functions 
 *  @brief   management functions 
 *
@verbatim   
 ===============================================================================
                      ##### Peripheral Control functions #####
 ===============================================================================  
    [..]
    This subsection provides a set of functions allowing to control the SDMMC data 
    transfers.

@endverbatim
  * @{
  */
/**
  * @brief  Configure the SDMMC command path according to the specified parameters in
  *         SDMMC_CmdInitTypeDef structure and send the command 
  * @param  SDMMCx: Pointer to SDMMC register base
  * @param  Command: pointer to a SDMMC_CmdInitTypeDef structure that contains 
  *         the configuration information for the SDMMC command
  * @retval HAL status
  */
HAL_StatusTypeDef SDMMC_SendCommand(SDMMC_TypeDef *SDMMCx, SDMMC_CmdInitTypeDef *Command)
{
  uint32_t tmpreg = 0;
  
  /* Check the parameters */
  assert_param(IS_SDMMC_CMD_INDEX(Command->CmdIndex));
  assert_param(IS_SDMMC_RESPONSE(Command->Response));
  assert_param(IS_SDMMC_WAITPEND(Command->WaitPend));
  assert_param(IS_SDMMC_CPSM(Command->CPSM));
  assert_param(IS_SDMMC_AUTOINIT(Command->AutoInit));
  assert_param(IS_SDMMC_CHECKCRC(Command->CheckCRC));
  assert_param(IS_SDMMC_DATATRANSFER(Command->DataTransfer));

  /* Set the SDMMC Argument value */
  SDMMCx->ARG = Command->Argument;

  /* Set SDMMC command parameters */
  tmpreg |= (uint32_t)(Command->CmdIndex | Command->Response |\
                       Command->WaitPend | Command->AutoInit |\
                       Command->CheckCRC | Command->DataTransfer |\
                       Command->CPSM | ((Command->CardNum) << SDMMC_CMD_CNUM_Pos));
  
  /* Write to SDMMC CMD register */
  MODIFY_REG(SDMMCx->CMD, CMD_CLEAR_MASK, tmpreg); 
  
  return HAL_OK;  
}

/**
  * @brief  Return the command index of last command for which response received
  * @param  SDMMCx: Pointer to SDMMC register base
  * @retval Command index of the last command response received
  */
uint8_t SDMMC_GetCommandResponse(SDMMC_TypeDef *SDMMCx)
{
  return (uint8_t)(READ_BIT(SDMMCx->SR, SDMMC_SR_RESPIDX) >> SDMMC_SR_RESPIDX_Pos);
}

/**
  * @brief  Return the response received from the card for the last command
  * @param  SDMMCx: Pointer to SDMMC register base    
  * @param  Response: Specifies the SDMMC response register. 
  *          This parameter can be one of the following values:
  *            @arg SDMMC_RESP1: Response Register 1
  *            @arg SDMMC_RESP2: Response Register 2
  *            @arg SDMMC_RESP3: Response Register 3
  *            @arg SDMMC_RESP4: Response Register 4  
  * @retval The Corresponding response register value
  */
uint32_t SDMMC_GetResponse(SDMMC_TypeDef *SDMMCx, uint32_t Response)
{
  uint32_t tmp;

  /* Check the parameters */
  assert_param(IS_SDMMC_RESP(Response));
  
  /* Get the response */
  tmp = (uint32_t)(&(SDMMCx->RESP0)) + Response;
  
  return (*(__IO uint32_t *) tmp);
}

/**
  * @brief  Configure the SDMMC data path according to the specified 
  *         parameters in the SDMMC_DataInitTypeDef.
  * @param  SDMMCx: Pointer to SDMMC register base  
  * @param  Data : pointer to a SDMMC_DataInitTypeDef structure 
  *         that contains the configuration information for the SDMMC data.
  * @retval HAL status
  */
HAL_StatusTypeDef SDMMC_ConfigData(SDMMC_TypeDef *SDMMCx, SDMMC_DataInitTypeDef* Data)
{  
  /* Check the parameters */
  assert_param(IS_SDMMC_DATA_LENGTH(Data->DataLength));
  assert_param(IS_SDMMC_TIME_OUT(Data->DataTimeOut));
  assert_param(IS_SDMMC_BLOCK_SIZE(Data->DataBlockSize));
  assert_param(IS_SDMMC_TRANSFER_DIR(Data->TransferDir));
  assert_param(IS_SDMMC_TRANSFER_MODE(Data->TransferMode));

  /* Set the SDMMC Data TimeOut value */
  SDMMCx->TOR = (Data->DataTimeOut << 8) | (SDMMCx->TOR & 0xFF);

  /* Set the SDMMC DataLength value */
  SDMMCx->BCR = Data->DataLength;

  /* Set the SDMMC BlockSize value */
  SDMMCx->BSR = Data->DataBlockSize;

  /* Set the SDMMC data configuration parameters */
  MODIFY_REG(SDMMCx->CMD, (SDMMC_CMD_RWSEL | SDMMC_CMD_TMODE), \
                         (Data->TransferDir | Data->TransferMode));

  return HAL_OK;

}

/**
  * @brief  Get the FIFO data Count
  * @param  SDMMCx: Pointer to SDMMC register base 
  * @retval FIFO data Count
  */
uint32_t SDMMC_GetFIFOCount(SDMMC_TypeDef *SDMMCx)
{
  return (uint32_t)((SDMMCx->SR & SDMMC_SR_FCNT) >> SDMMC_SR_FCNT_Pos);
}

/**
  * @brief  Sets the fifo threshold.
  * @param  SDMMCx: Pointer to SDMMC register base   
  * @param  RxWatermark: RX FIFO threshold.
  * @param  TxWatermark: RX FIFO threshold.
  * @retval None
  */
HAL_StatusTypeDef SDMMC_SetFifoThreshold(SDMMC_TypeDef *SDMMCx, uint32_t RxWatermark, uint32_t TxWatermark)
{
  /* Check the parameters */
  assert_param(IS_FIFO_THRESHOLD(RxWatermark, TxWatermark));
  
  MODIFY_REG(SDMMCx->FTR, (SDMMC_FTR_RXWM | SDMMC_FTR_TXWM), (RxWatermark << SDMMC_FTR_RXWM_Pos) + TxWatermark);
  
  return HAL_OK;  
}

/**
  * @}
  */


/** @defgroup HAL_SDMMC_LL_Group4 Command management functions 
 *  @brief   Data transfers functions 
 *
@verbatim   
 ===============================================================================
                   ##### Commands management functions #####
 ===============================================================================  
    [..]
    This subsection provides a set of functions allowing to manage the needed commands.

@endverbatim
  * @{
  */
/**
  * @brief  Send the Data Block Lenght command and check the response
  * @param  SDMMCx: Pointer to SDMMC register base 
  * @param  CardNum: card number
  *         This parameter can be a value of @ref SDMMC_LL_Card_Num
  * @param  BlockSize: Block Size
  * @retval HAL status
  */
uint32_t SDMMC_CmdBlockLength(SDMMC_TypeDef *SDMMCx, uint32_t CardNum, uint32_t BlockSize)
{
  SDMMC_CmdInitTypeDef  sdmmc_cmdinit;
  uint32_t errorstate;
  
  /* Set Block Size for Card */ 
  sdmmc_cmdinit.CardNum          = CardNum;
  sdmmc_cmdinit.Argument         = (uint32_t)BlockSize;
  sdmmc_cmdinit.CmdIndex         = SDMMC_CMD_SET_BLOCKLEN;
  sdmmc_cmdinit.Response         = SDMMC_RESPONSE_SHORT;
  sdmmc_cmdinit.WaitPend         = SDMMC_WAIT_PEND_DISABLE;
  sdmmc_cmdinit.AutoInit         = SDMMC_AUTO_INIT_DISABLE;
  sdmmc_cmdinit.CheckCRC         = SDMMC_CHECK_CRC_ENABLE;
  sdmmc_cmdinit.DataTransfer     = SDMMC_DATA_TRANSFER_DISABLE;
  sdmmc_cmdinit.CPSM             = SDMMC_CPSM_ENABLE;
  (void)SDMMC_SendCommand(SDMMCx, &sdmmc_cmdinit);
  
  /* Check for error conditions */
  errorstate = SDMMC_GetCmdResp1(SDMMCx, SDMMC_CMD_SET_BLOCKLEN, SDMMC_CMDTIMEOUT);

  return errorstate;
}

/**
  * @brief  Send the Read Single Block command and check the response
  * @param  SDMMCx: Pointer to SDMMC register base 
  * @param  ReadAdd: Read Address
  * @retval HAL status
  */
uint32_t SDMMC_CmdReadSingleBlock(SDMMC_TypeDef *SDMMCx, uint32_t CardNum, uint32_t ReadAdd)
{
  SDMMC_CmdInitTypeDef  sdmmc_cmdinit;
  uint32_t errorstate;
  
  /* Set Block Size for Card */ 
  sdmmc_cmdinit.CardNum          = CardNum;
  sdmmc_cmdinit.Argument         = (uint32_t)ReadAdd;
  sdmmc_cmdinit.CmdIndex         = SDMMC_CMD_READ_SINGLE_BLOCK;
  sdmmc_cmdinit.Response         = SDMMC_RESPONSE_SHORT;
  sdmmc_cmdinit.WaitPend         = SDMMC_WAIT_PEND_DISABLE;
  sdmmc_cmdinit.AutoInit         = SDMMC_AUTO_INIT_DISABLE;
  sdmmc_cmdinit.CheckCRC         = SDMMC_CHECK_CRC_ENABLE;
  sdmmc_cmdinit.DataTransfer     = SDMMC_DATA_TRANSFER_ENABLE;
  sdmmc_cmdinit.CPSM             = SDMMC_CPSM_ENABLE;
  (void)SDMMC_SendCommand(SDMMCx, &sdmmc_cmdinit);
  
  /* Check for error conditions */
  errorstate = SDMMC_GetCmdResp1(SDMMCx, SDMMC_CMD_READ_SINGLE_BLOCK, SDMMC_CMDTIMEOUT);

  return errorstate;
}

/**
  * @brief  Send the Read Multi Block command and check the response
  * @param  SDMMCx: Pointer to SDMMC register base
  * @param  ReadAdd: Read Address  
  * @retval HAL status
  */
uint32_t SDMMC_CmdReadMultiBlock(SDMMC_TypeDef *SDMMCx, uint32_t CardNum, uint32_t ReadAdd)
{
  SDMMC_CmdInitTypeDef  sdmmc_cmdinit;
  uint32_t errorstate;
  
  /* Set Block Size for Card */ 
  sdmmc_cmdinit.CardNum          = CardNum;
  sdmmc_cmdinit.Argument         = (uint32_t)ReadAdd;
  sdmmc_cmdinit.CmdIndex         = SDMMC_CMD_READ_MULT_BLOCK;
  sdmmc_cmdinit.Response         = SDMMC_RESPONSE_SHORT;
  sdmmc_cmdinit.WaitPend         = SDMMC_WAIT_PEND_DISABLE;
  sdmmc_cmdinit.AutoInit         = SDMMC_AUTO_INIT_DISABLE;
  sdmmc_cmdinit.CheckCRC         = SDMMC_CHECK_CRC_ENABLE;
  sdmmc_cmdinit.DataTransfer     = SDMMC_DATA_TRANSFER_ENABLE;
  sdmmc_cmdinit.CPSM             = SDMMC_CPSM_ENABLE;
  (void)SDMMC_SendCommand(SDMMCx, &sdmmc_cmdinit);
  
  /* Check for error conditions */
  errorstate = SDMMC_GetCmdResp1(SDMMCx, SDMMC_CMD_READ_MULT_BLOCK, SDMMC_CMDTIMEOUT);

  return errorstate;
}

/**
  * @brief  Send the Write Single Block command and check the response
  * @param  SDMMCx: Pointer to SDMMC register base 
  * @param  WriteAdd: Write Address
  * @retval HAL status
  */
uint32_t SDMMC_CmdWriteSingleBlock(SDMMC_TypeDef *SDMMCx, uint32_t CardNum, uint32_t WriteAdd)
{
  SDMMC_CmdInitTypeDef  sdmmc_cmdinit;
  uint32_t errorstate;
  
  /* Set Block Size for Card */ 
  sdmmc_cmdinit.CardNum          = CardNum;
  sdmmc_cmdinit.Argument         = (uint32_t)WriteAdd;
  sdmmc_cmdinit.CmdIndex         = SDMMC_CMD_WRITE_SINGLE_BLOCK;
  sdmmc_cmdinit.Response         = SDMMC_RESPONSE_SHORT;
  sdmmc_cmdinit.WaitPend         = SDMMC_WAIT_PEND_DISABLE;
  sdmmc_cmdinit.AutoInit         = SDMMC_AUTO_INIT_DISABLE;
  sdmmc_cmdinit.CheckCRC         = SDMMC_CHECK_CRC_ENABLE;
  sdmmc_cmdinit.DataTransfer     = SDMMC_DATA_TRANSFER_ENABLE;
  sdmmc_cmdinit.CPSM             = SDMMC_CPSM_ENABLE;
  (void)SDMMC_SendCommand(SDMMCx, &sdmmc_cmdinit);
  
  /* Check for error conditions */
  errorstate = SDMMC_GetCmdResp1(SDMMCx, SDMMC_CMD_WRITE_SINGLE_BLOCK, SDMMC_CMDTIMEOUT);

  return errorstate;
}

/**
  * @brief  Send the Write Multi Block command and check the response
  * @param  SDMMCx: Pointer to SDMMC register base
  * @param  WriteAdd: Write Address  
  * @retval HAL status
  */
uint32_t SDMMC_CmdWriteMultiBlock(SDMMC_TypeDef *SDMMCx, uint32_t CardNum, uint32_t WriteAdd)
{
  SDMMC_CmdInitTypeDef  sdmmc_cmdinit;
  uint32_t errorstate;
  
  /* Set Block Size for Card */ 
  sdmmc_cmdinit.CardNum          = CardNum;
  sdmmc_cmdinit.Argument         = (uint32_t)WriteAdd;
  sdmmc_cmdinit.CmdIndex         = SDMMC_CMD_WRITE_MULT_BLOCK;
  sdmmc_cmdinit.Response         = SDMMC_RESPONSE_SHORT;
  sdmmc_cmdinit.WaitPend         = SDMMC_WAIT_PEND_DISABLE;
  sdmmc_cmdinit.AutoInit         = SDMMC_AUTO_INIT_DISABLE;
  sdmmc_cmdinit.CheckCRC         = SDMMC_CHECK_CRC_ENABLE;
  sdmmc_cmdinit.DataTransfer     = SDMMC_DATA_TRANSFER_ENABLE;
  sdmmc_cmdinit.CPSM             = SDMMC_CPSM_ENABLE;
  (void)SDMMC_SendCommand(SDMMCx, &sdmmc_cmdinit);
  
  /* Check for error conditions */
  errorstate = SDMMC_GetCmdResp1(SDMMCx, SDMMC_CMD_WRITE_MULT_BLOCK, SDMMC_CMDTIMEOUT);

  return errorstate;
}

/**
  * @brief  Send the Start Address Erase command for SD and check the response
  * @param  SDMMCx: Pointer to SDMMC register base
  * @param  StartAdd: Start Address  
  * @retval HAL status
  */
uint32_t SDMMC_CmdSDEraseStartAdd(SDMMC_TypeDef *SDMMCx, uint32_t CardNum, uint32_t StartAdd)
{
  SDMMC_CmdInitTypeDef  sdmmc_cmdinit;
  uint32_t errorstate;
  
  /* Set Block Size for Card */ 
  sdmmc_cmdinit.CardNum          = CardNum;
  sdmmc_cmdinit.Argument         = (uint32_t)StartAdd;
  sdmmc_cmdinit.CmdIndex         = SDMMC_CMD_SD_ERASE_GRP_START;
  sdmmc_cmdinit.Response         = SDMMC_RESPONSE_SHORT;
  sdmmc_cmdinit.WaitPend         = SDMMC_WAIT_PEND_DISABLE;
  sdmmc_cmdinit.AutoInit         = SDMMC_AUTO_INIT_DISABLE;
  sdmmc_cmdinit.CheckCRC         = SDMMC_CHECK_CRC_ENABLE;
  sdmmc_cmdinit.DataTransfer     = SDMMC_DATA_TRANSFER_DISABLE;
  sdmmc_cmdinit.CPSM             = SDMMC_CPSM_ENABLE;
  (void)SDMMC_SendCommand(SDMMCx, &sdmmc_cmdinit);
  
  /* Check for error conditions */
  errorstate = SDMMC_GetCmdResp1(SDMMCx, SDMMC_CMD_SD_ERASE_GRP_START, SDMMC_CMDTIMEOUT);

  return errorstate;
}

/**
  * @brief  Send the End Address Erase command for SD and check the response
  * @param  SDMMCx: Pointer to SDMMC register base
  * @param  EndAdd: End Address  
  * @retval HAL status
  */
uint32_t SDMMC_CmdSDEraseEndAdd(SDMMC_TypeDef *SDMMCx, uint32_t CardNum, uint32_t EndAdd)
{
  SDMMC_CmdInitTypeDef  sdmmc_cmdinit;
  uint32_t errorstate;
  
  /* Set Block Size for Card */ 
  sdmmc_cmdinit.CardNum          = CardNum;
  sdmmc_cmdinit.Argument         = (uint32_t)EndAdd;
  sdmmc_cmdinit.CmdIndex         = SDMMC_CMD_SD_ERASE_GRP_END;
  sdmmc_cmdinit.Response         = SDMMC_RESPONSE_SHORT;
  sdmmc_cmdinit.WaitPend         = SDMMC_WAIT_PEND_DISABLE;
  sdmmc_cmdinit.AutoInit         = SDMMC_AUTO_INIT_DISABLE;
  sdmmc_cmdinit.CheckCRC         = SDMMC_CHECK_CRC_ENABLE;
  sdmmc_cmdinit.DataTransfer     = SDMMC_DATA_TRANSFER_DISABLE;
  sdmmc_cmdinit.CPSM             = SDMMC_CPSM_ENABLE;
  (void)SDMMC_SendCommand(SDMMCx, &sdmmc_cmdinit);
  
  /* Check for error conditions */
  errorstate = SDMMC_GetCmdResp1(SDMMCx, SDMMC_CMD_SD_ERASE_GRP_END, SDMMC_CMDTIMEOUT);

  return errorstate;
}

/**
  * @brief  Send the Start Address Erase command and check the response
  * @param  SDMMCx: Pointer to SDMMC register base
  * @param  StartAdd: Start Address  
  * @retval HAL status
  */
uint32_t SDMMC_CmdEraseStartAdd(SDMMC_TypeDef *SDMMCx, uint32_t CardNum, uint32_t StartAdd)
{
  SDMMC_CmdInitTypeDef  sdmmc_cmdinit;
  uint32_t errorstate;
  
  /* Set Block Size for Card */ 
  sdmmc_cmdinit.CardNum          = CardNum;
  sdmmc_cmdinit.Argument         = (uint32_t)StartAdd;
  sdmmc_cmdinit.CmdIndex         = SDMMC_CMD_ERASE_GRP_START;
  sdmmc_cmdinit.Response         = SDMMC_RESPONSE_SHORT;
  sdmmc_cmdinit.WaitPend         = SDMMC_WAIT_PEND_DISABLE;
  sdmmc_cmdinit.AutoInit         = SDMMC_AUTO_INIT_DISABLE;
  sdmmc_cmdinit.CheckCRC         = SDMMC_CHECK_CRC_ENABLE;
  sdmmc_cmdinit.DataTransfer     = SDMMC_DATA_TRANSFER_DISABLE;
  sdmmc_cmdinit.CPSM             = SDMMC_CPSM_ENABLE;
  (void)SDMMC_SendCommand(SDMMCx, &sdmmc_cmdinit);
  
  /* Check for error conditions */
  errorstate = SDMMC_GetCmdResp1(SDMMCx, SDMMC_CMD_ERASE_GRP_START, SDMMC_CMDTIMEOUT);

  return errorstate;
}

/**
  * @brief  Send the End Address Erase command and check the response
  * @param  SDMMCx: Pointer to SDMMC register base
  * @param  EndAdd: End Address  
  * @retval HAL status
  */
uint32_t SDMMC_CmdEraseEndAdd(SDMMC_TypeDef *SDMMCx, uint32_t CardNum, uint32_t EndAdd)
{
  SDMMC_CmdInitTypeDef  sdmmc_cmdinit;
  uint32_t errorstate;
  
  /* Set Block Size for Card */ 
  sdmmc_cmdinit.CardNum          = CardNum;
  sdmmc_cmdinit.Argument         = (uint32_t)EndAdd;
  sdmmc_cmdinit.CmdIndex         = SDMMC_CMD_ERASE_GRP_END;
  sdmmc_cmdinit.Response         = SDMMC_RESPONSE_SHORT;
  sdmmc_cmdinit.WaitPend         = SDMMC_WAIT_PEND_DISABLE;
  sdmmc_cmdinit.AutoInit         = SDMMC_AUTO_INIT_DISABLE;
  sdmmc_cmdinit.CheckCRC         = SDMMC_CHECK_CRC_ENABLE;
  sdmmc_cmdinit.DataTransfer     = SDMMC_DATA_TRANSFER_DISABLE;
  sdmmc_cmdinit.CPSM             = SDMMC_CPSM_ENABLE;
  (void)SDMMC_SendCommand(SDMMCx, &sdmmc_cmdinit);
  
  /* Check for error conditions */
  errorstate = SDMMC_GetCmdResp1(SDMMCx, SDMMC_CMD_ERASE_GRP_END, SDMMC_CMDTIMEOUT);

  return errorstate;
}

/**
  * @brief  Send the Erase command and check the response
  * @param  SDMMCx: Pointer to SDMMC register base 
  * @retval HAL status
  */
uint32_t SDMMC_CmdErase(SDMMC_TypeDef *SDMMCx, uint32_t CardNum)
{
  SDMMC_CmdInitTypeDef  sdmmc_cmdinit;
  uint32_t errorstate;
  
  /* Set Block Size for Card */ 
  sdmmc_cmdinit.CardNum          = CardNum;
  sdmmc_cmdinit.Argument         = 0U;
  sdmmc_cmdinit.CmdIndex         = SDMMC_CMD_ERASE;
  sdmmc_cmdinit.Response         = SDMMC_RESPONSE_SHORT;
  sdmmc_cmdinit.WaitPend         = SDMMC_WAIT_PEND_DISABLE;
  sdmmc_cmdinit.AutoInit         = SDMMC_AUTO_INIT_DISABLE;
  sdmmc_cmdinit.CheckCRC         = SDMMC_CHECK_CRC_ENABLE;
  sdmmc_cmdinit.DataTransfer     = SDMMC_DATA_TRANSFER_DISABLE;
  sdmmc_cmdinit.CPSM             = SDMMC_CPSM_ENABLE;
  (void)SDMMC_SendCommand(SDMMCx, &sdmmc_cmdinit);
  
  /* Check for error conditions */
  errorstate = SDMMC_GetCmdResp1(SDMMCx, SDMMC_CMD_ERASE, SDMMC_MAXERASETIMEOUT);

  return errorstate;
}

/**
  * @brief  Send the Stop Transfer command and check the response.
  * @param  SDMMCx: Pointer to SDMMC register base 
  * @retval HAL status
  */
uint32_t SDMMC_CmdStopTransfer(SDMMC_TypeDef *SDMMCx, uint32_t CardNum)
{
  SDMMC_CmdInitTypeDef  sdmmc_cmdinit;
  uint32_t errorstate;
  
  /* Send CMD12 STOP_TRANSMISSION  */
  sdmmc_cmdinit.CardNum          = CardNum;
  sdmmc_cmdinit.Argument         = 0U;
  sdmmc_cmdinit.CmdIndex         = SDMMC_CMD_STOP_TRANSMISSION;
  sdmmc_cmdinit.Response         = SDMMC_RESPONSE_SHORT;
  sdmmc_cmdinit.WaitPend         = SDMMC_WAIT_PEND_DISABLE;
  sdmmc_cmdinit.AutoInit         = SDMMC_AUTO_INIT_DISABLE;
  sdmmc_cmdinit.CheckCRC         = SDMMC_CHECK_CRC_ENABLE;
  sdmmc_cmdinit.DataTransfer     = SDMMC_DATA_TRANSFER_DISABLE;
  sdmmc_cmdinit.CPSM             = SDMMC_CPSM_ENABLE;
  (void)SDMMC_SendCommand(SDMMCx, &sdmmc_cmdinit);
  
  /* Check for error conditions */
  errorstate = SDMMC_GetCmdResp1(SDMMCx, SDMMC_CMD_STOP_TRANSMISSION, SDMMC_STOPTRANSFERTIMEOUT);

  return errorstate;
}

/**
  * @brief  Send the Select Deselect command and check the response.
  * @param  SDMMCx: Pointer to SDMMC register base 
  * @param  Addr: Address of the card to be selected  
  * @retval HAL status
  */
uint32_t SDMMC_CmdSelDesel(SDMMC_TypeDef *SDMMCx, uint32_t CardNum, uint64_t Addr)
{
  SDMMC_CmdInitTypeDef  sdmmc_cmdinit;
  uint32_t errorstate;
  
  /* Send CMD7 SDMMC_SEL_DESEL_CARD */
  sdmmc_cmdinit.CardNum          = CardNum;
  sdmmc_cmdinit.Argument         = (uint32_t)Addr;
  sdmmc_cmdinit.CmdIndex         = SDMMC_CMD_SEL_DESEL_CARD;
  sdmmc_cmdinit.Response         = SDMMC_RESPONSE_SHORT;
  sdmmc_cmdinit.WaitPend         = SDMMC_WAIT_PEND_DISABLE;
  sdmmc_cmdinit.AutoInit         = SDMMC_AUTO_INIT_DISABLE;
  sdmmc_cmdinit.CheckCRC         = SDMMC_CHECK_CRC_ENABLE;
  sdmmc_cmdinit.DataTransfer     = SDMMC_DATA_TRANSFER_DISABLE;
  sdmmc_cmdinit.CPSM             = SDMMC_CPSM_ENABLE;
  (void)SDMMC_SendCommand(SDMMCx, &sdmmc_cmdinit);
  
  /* Check for error conditions */
  errorstate = SDMMC_GetCmdResp1(SDMMCx, SDMMC_CMD_SEL_DESEL_CARD, SDMMC_CMDTIMEOUT);

  return errorstate;
}

/**
  * @brief  Send the Go Idle State command and check the response.
  * @param  SDMMCx: Pointer to SDMMC register base 
  * @retval HAL status
  */
uint32_t SDMMC_CmdGoIdleState(SDMMC_TypeDef *SDMMCx, uint32_t CardNum)
{
  SDMMC_CmdInitTypeDef  sdmmc_cmdinit;
  uint32_t errorstate;
  
  sdmmc_cmdinit.CardNum          = CardNum;
  sdmmc_cmdinit.Argument         = 0U;
  sdmmc_cmdinit.CmdIndex         = SDMMC_CMD_GO_IDLE_STATE;
  sdmmc_cmdinit.Response         = SDMMC_RESPONSE_NO;
  sdmmc_cmdinit.WaitPend         = SDMMC_WAIT_PEND_DISABLE;
  sdmmc_cmdinit.AutoInit         = SDMMC_AUTO_INIT_ENABLE;
  sdmmc_cmdinit.CheckCRC         = SDMMC_CHECK_CRC_DISABLE;
  sdmmc_cmdinit.DataTransfer     = SDMMC_DATA_TRANSFER_DISABLE;
  sdmmc_cmdinit.CPSM             = SDMMC_CPSM_ENABLE;
  (void)SDMMC_SendCommand(SDMMCx, &sdmmc_cmdinit);
  
  /* Check for error conditions */
  errorstate = SDMMC_GetCmdError(SDMMCx);

  return errorstate;
}

/**
  * @brief  Send the Operating Condition command and check the response.
  * @param  SDMMCx: Pointer to SDMMC register base 
  * @retval HAL status
  */
uint32_t SDMMC_CmdOperCond(SDMMC_TypeDef *SDMMCx, uint32_t CardNum)
{
  SDMMC_CmdInitTypeDef  sdmmc_cmdinit;
  uint32_t errorstate;
  
  /* Send CMD8 to verify SD card interface operating condition */
  /* Argument: - [31:12]: Reserved (shall be set to '0')
  - [11:8]: Supply Voltage (VHS) 0x1 (Range: 2.7-3.6 V)
  - [7:0]: Check Pattern (recommended 0xAA) */
  /* CMD Response: R7 */
  sdmmc_cmdinit.CardNum          = CardNum;
  sdmmc_cmdinit.Argument         = SDMMC_CHECK_PATTERN;
  sdmmc_cmdinit.CmdIndex         = SDMMC_CMD_HS_SEND_EXT_CSD;
  sdmmc_cmdinit.Response         = SDMMC_RESPONSE_SHORT;
  sdmmc_cmdinit.WaitPend         = SDMMC_WAIT_PEND_DISABLE;
  sdmmc_cmdinit.AutoInit         = SDMMC_AUTO_INIT_DISABLE;
  sdmmc_cmdinit.CheckCRC         = SDMMC_CHECK_CRC_ENABLE;
  sdmmc_cmdinit.DataTransfer     = SDMMC_DATA_TRANSFER_DISABLE;
  sdmmc_cmdinit.CPSM             = SDMMC_CPSM_ENABLE;
  (void)SDMMC_SendCommand(SDMMCx, &sdmmc_cmdinit);
  
  /* Check for error conditions */
  errorstate = SDMMC_GetCmdResp7(SDMMCx);

  return errorstate;
}

/**
  * @brief  Send the Application command to verify that that the next command 
  *         is an application specific com-mand rather than a standard command
  *         and check the response.
  * @param  SDMMCx: Pointer to SDMMC register base 
  * @param  Argument: Command Argument 
  * @retval HAL status
  */
uint32_t SDMMC_CmdAppCommand(SDMMC_TypeDef *SDMMCx, uint32_t CardNum, uint32_t Argument)
{
  SDMMC_CmdInitTypeDef  sdmmc_cmdinit;
  uint32_t errorstate;
  
  sdmmc_cmdinit.CardNum          = CardNum;
  sdmmc_cmdinit.Argument         = (uint32_t)Argument;
  sdmmc_cmdinit.CmdIndex         = SDMMC_CMD_APP_CMD;
  sdmmc_cmdinit.Response         = SDMMC_RESPONSE_SHORT;
  sdmmc_cmdinit.WaitPend         = SDMMC_WAIT_PEND_DISABLE;
  sdmmc_cmdinit.AutoInit         = SDMMC_AUTO_INIT_DISABLE;
  sdmmc_cmdinit.CheckCRC         = SDMMC_CHECK_CRC_ENABLE;
  sdmmc_cmdinit.DataTransfer     = SDMMC_DATA_TRANSFER_DISABLE;
  sdmmc_cmdinit.CPSM             = SDMMC_CPSM_ENABLE;
  (void)SDMMC_SendCommand(SDMMCx, &sdmmc_cmdinit);
  
  /* Check for error conditions */
  /* If there is a HAL_ERROR, it is a MMC card, else
  it is a SD card: SD card 2.0 (voltage range mismatch)
     or SD card 1.x */
  errorstate = SDMMC_GetCmdResp1(SDMMCx, SDMMC_CMD_APP_CMD, SDMMC_CMDTIMEOUT);

  return errorstate;
}

/**
  * @brief  Send the command asking the accessed card to send its operating 
  *         condition register (OCR)
  * @param  SDMMCx: Pointer to SDMMC register base 
  * @param  Argument: Command Argument
  * @retval HAL status
  */
uint32_t SDMMC_CmdAppOperCommand(SDMMC_TypeDef *SDMMCx, uint32_t CardNum, uint32_t Argument)
{
  SDMMC_CmdInitTypeDef  sdmmc_cmdinit;
  uint32_t errorstate;
  
  sdmmc_cmdinit.CardNum          = CardNum;
  sdmmc_cmdinit.Argument         = SDMMC_VOLTAGE_WINDOW_SD | Argument;
  sdmmc_cmdinit.CmdIndex         = SDMMC_CMD_SD_APP_OP_COND;
  sdmmc_cmdinit.Response         = SDMMC_RESPONSE_SHORT;
  sdmmc_cmdinit.WaitPend         = SDMMC_WAIT_PEND_DISABLE;
  sdmmc_cmdinit.AutoInit         = SDMMC_AUTO_INIT_DISABLE;
  sdmmc_cmdinit.CheckCRC         = SDMMC_CHECK_CRC_DISABLE;
  sdmmc_cmdinit.DataTransfer     = SDMMC_DATA_TRANSFER_DISABLE;
  sdmmc_cmdinit.CPSM             = SDMMC_CPSM_ENABLE;
  (void)SDMMC_SendCommand(SDMMCx, &sdmmc_cmdinit);
  
  /* Check for error conditions */
  errorstate = SDMMC_GetCmdResp3(SDMMCx);

  return errorstate;
}

/**
  * @brief  Send the Bus Width command and check the response.
  * @param  SDMMCx: Pointer to SDMMC register base 
  * @param  BusWidth: BusWidth
  * @retval HAL status
  */
uint32_t SDMMC_CmdBusWidth(SDMMC_TypeDef *SDMMCx, uint32_t CardNum, uint32_t BusWidth)
{
  SDMMC_CmdInitTypeDef  sdmmc_cmdinit;
  uint32_t errorstate;
  
  sdmmc_cmdinit.CardNum          = CardNum;
  sdmmc_cmdinit.Argument         = (uint32_t)BusWidth;
  sdmmc_cmdinit.CmdIndex         = SDMMC_CMD_APP_SD_SET_BUSWIDTH;
  sdmmc_cmdinit.Response         = SDMMC_RESPONSE_SHORT;
  sdmmc_cmdinit.WaitPend         = SDMMC_WAIT_PEND_DISABLE;
  sdmmc_cmdinit.AutoInit         = SDMMC_AUTO_INIT_DISABLE;
  sdmmc_cmdinit.CheckCRC         = SDMMC_CHECK_CRC_ENABLE;
  sdmmc_cmdinit.DataTransfer     = SDMMC_DATA_TRANSFER_DISABLE;
  sdmmc_cmdinit.CPSM             = SDMMC_CPSM_ENABLE;
  (void)SDMMC_SendCommand(SDMMCx, &sdmmc_cmdinit);
  
  /* Check for error conditions */
  errorstate = SDMMC_GetCmdResp1(SDMMCx, SDMMC_CMD_APP_SD_SET_BUSWIDTH, SDMMC_CMDTIMEOUT);

  return errorstate;
}

/**
  * @brief  Send the Send SCR command and check the response.
  * @param  SDMMCx: Pointer to SDMMC register base 
  * @retval HAL status
  */
uint32_t SDMMC_CmdSendSCR(SDMMC_TypeDef *SDMMCx, uint32_t CardNum)
{
  SDMMC_CmdInitTypeDef  sdmmc_cmdinit;
  uint32_t errorstate;
  
  /* Send CMD51 SD_APP_SEND_SCR */
  sdmmc_cmdinit.CardNum          = CardNum;
  sdmmc_cmdinit.Argument         = 0U;
  sdmmc_cmdinit.CmdIndex         = SDMMC_CMD_SD_APP_SEND_SCR;
  sdmmc_cmdinit.Response         = SDMMC_RESPONSE_SHORT;
  sdmmc_cmdinit.WaitPend         = SDMMC_WAIT_PEND_DISABLE;
  sdmmc_cmdinit.AutoInit         = SDMMC_AUTO_INIT_DISABLE;
  sdmmc_cmdinit.CheckCRC         = SDMMC_CHECK_CRC_ENABLE;
  sdmmc_cmdinit.DataTransfer     = SDMMC_DATA_TRANSFER_ENABLE;
  sdmmc_cmdinit.CPSM             = SDMMC_CPSM_ENABLE;
  (void)SDMMC_SendCommand(SDMMCx, &sdmmc_cmdinit);
  
  /* Check for error conditions */
  errorstate = SDMMC_GetCmdResp1(SDMMCx, SDMMC_CMD_SD_APP_SEND_SCR, SDMMC_CMDTIMEOUT);

  return errorstate;
}

/**
  * @brief  Send the Send CID command and check the response.
  * @param  SDMMCx: Pointer to SDMMC register base 
  * @retval HAL status
  */
uint32_t SDMMC_CmdSendCID(SDMMC_TypeDef *SDMMCx, uint32_t CardNum)
{
  SDMMC_CmdInitTypeDef  sdmmc_cmdinit;
  uint32_t errorstate;
  
  /* Send CMD2 ALL_SEND_CID */
  sdmmc_cmdinit.CardNum          = CardNum;
  sdmmc_cmdinit.Argument         = 0U;
  sdmmc_cmdinit.CmdIndex         = SDMMC_CMD_ALL_SEND_CID;
  sdmmc_cmdinit.Response         = SDMMC_RESPONSE_LONG;
  sdmmc_cmdinit.WaitPend         = SDMMC_WAIT_PEND_DISABLE;
  sdmmc_cmdinit.AutoInit         = SDMMC_AUTO_INIT_DISABLE;
  sdmmc_cmdinit.CheckCRC         = SDMMC_CHECK_CRC_ENABLE;
  sdmmc_cmdinit.DataTransfer     = SDMMC_DATA_TRANSFER_DISABLE;
  sdmmc_cmdinit.CPSM             = SDMMC_CPSM_ENABLE;
  (void)SDMMC_SendCommand(SDMMCx, &sdmmc_cmdinit);
  
  /* Check for error conditions */
  errorstate = SDMMC_GetCmdResp2(SDMMCx);

  return errorstate;
}

/**
  * @brief  Send the Send CSD command and check the response.
  * @param  SDMMCx: Pointer to SDMMC register base 
  * @param  Argument: Command Argument
  * @retval HAL status
  */
uint32_t SDMMC_CmdSendCSD(SDMMC_TypeDef *SDMMCx, uint32_t CardNum, uint32_t Argument)
{
  SDMMC_CmdInitTypeDef  sdmmc_cmdinit;
  uint32_t errorstate;
  
  /* Send CMD9 SEND_CSD */
  sdmmc_cmdinit.CardNum          = CardNum;
  sdmmc_cmdinit.Argument         = Argument;
  sdmmc_cmdinit.CmdIndex         = SDMMC_CMD_SEND_CSD;
  sdmmc_cmdinit.Response         = SDMMC_RESPONSE_LONG;
  sdmmc_cmdinit.WaitPend         = SDMMC_WAIT_PEND_DISABLE;
  sdmmc_cmdinit.AutoInit         = SDMMC_AUTO_INIT_DISABLE;
  sdmmc_cmdinit.CheckCRC         = SDMMC_CHECK_CRC_ENABLE;
  sdmmc_cmdinit.DataTransfer     = SDMMC_DATA_TRANSFER_DISABLE;
  sdmmc_cmdinit.CPSM             = SDMMC_CPSM_ENABLE;
  (void)SDMMC_SendCommand(SDMMCx, &sdmmc_cmdinit);
  
  /* Check for error conditions */
  errorstate = SDMMC_GetCmdResp2(SDMMCx);

  return errorstate;
}

/**
  * @brief  Send the Send CSD command and check the response.
  * @param  SDMMCx: Pointer to SDMMC register base 
  * @param  pRCA: Card RCA  
  * @retval HAL status
  */
uint32_t SDMMC_CmdSetRelAdd(SDMMC_TypeDef *SDMMCx, uint32_t CardNum, uint16_t *pRCA)
{
  SDMMC_CmdInitTypeDef  sdmmc_cmdinit;
  uint32_t errorstate;
  
  /* Send CMD3 SD_CMD_SET_REL_ADDR */
  sdmmc_cmdinit.CardNum          = CardNum;
  sdmmc_cmdinit.Argument         = 0U;
  sdmmc_cmdinit.CmdIndex         = SDMMC_CMD_SET_REL_ADDR;
  sdmmc_cmdinit.Response         = SDMMC_RESPONSE_SHORT;
  sdmmc_cmdinit.WaitPend         = SDMMC_WAIT_PEND_DISABLE;
  sdmmc_cmdinit.AutoInit         = SDMMC_AUTO_INIT_DISABLE;
  sdmmc_cmdinit.CheckCRC         = SDMMC_CHECK_CRC_ENABLE;
  sdmmc_cmdinit.DataTransfer     = SDMMC_DATA_TRANSFER_DISABLE;
  sdmmc_cmdinit.CPSM             = SDMMC_CPSM_ENABLE;
  (void)SDMMC_SendCommand(SDMMCx, &sdmmc_cmdinit);
  
  /* Check for error conditions */
  errorstate = SDMMC_GetCmdResp6(SDMMCx, SDMMC_CMD_SET_REL_ADDR, pRCA);

  return errorstate;
}

/**
  * @brief  Send the Status command and check the response.
  * @param  SDMMCx: Pointer to SDMMC register base 
  * @param  Argument: Command Argument
  * @retval HAL status
  */
uint32_t SDMMC_CmdSendStatus(SDMMC_TypeDef *SDMMCx, uint32_t CardNum, uint32_t Argument)
{
  SDMMC_CmdInitTypeDef  sdmmc_cmdinit;
  uint32_t errorstate;
  
  sdmmc_cmdinit.CardNum          = CardNum;
  sdmmc_cmdinit.Argument         = Argument;
  sdmmc_cmdinit.CmdIndex         = SDMMC_CMD_SEND_STATUS;
  sdmmc_cmdinit.Response         = SDMMC_RESPONSE_SHORT;
  sdmmc_cmdinit.WaitPend         = SDMMC_WAIT_PEND_DISABLE;
  sdmmc_cmdinit.AutoInit         = SDMMC_AUTO_INIT_DISABLE;
  sdmmc_cmdinit.CheckCRC         = SDMMC_CHECK_CRC_ENABLE;
  sdmmc_cmdinit.DataTransfer     = SDMMC_DATA_TRANSFER_DISABLE;
  sdmmc_cmdinit.CPSM             = SDMMC_CPSM_ENABLE;
  (void)SDMMC_SendCommand(SDMMCx, &sdmmc_cmdinit);
  
  /* Check for error conditions */
  errorstate = SDMMC_GetCmdResp1(SDMMCx, SDMMC_CMD_SEND_STATUS, SDMMC_CMDTIMEOUT);

  return errorstate;
}

/**
  * @brief  Send the Status register command and check the response.
  * @param  SDMMCx: Pointer to SDMMC register base 
  * @retval HAL status
  */
uint32_t SDMMC_CmdStatusRegister(SDMMC_TypeDef *SDMMCx, uint32_t CardNum)
{
  SDMMC_CmdInitTypeDef  sdmmc_cmdinit;
  uint32_t errorstate;
  
  sdmmc_cmdinit.CardNum          = CardNum;
  sdmmc_cmdinit.Argument         = 0U;
  sdmmc_cmdinit.CmdIndex         = SDMMC_CMD_SD_APP_STATUS;
  sdmmc_cmdinit.Response         = SDMMC_RESPONSE_SHORT;
  sdmmc_cmdinit.WaitPend         = SDMMC_WAIT_PEND_DISABLE;
  sdmmc_cmdinit.AutoInit         = SDMMC_AUTO_INIT_DISABLE;
  sdmmc_cmdinit.CheckCRC         = SDMMC_CHECK_CRC_ENABLE;
  sdmmc_cmdinit.DataTransfer     = SDMMC_DATA_TRANSFER_ENABLE;
  sdmmc_cmdinit.CPSM             = SDMMC_CPSM_ENABLE;
  (void)SDMMC_SendCommand(SDMMCx, &sdmmc_cmdinit);
  
  /* Check for error conditions */
  errorstate = SDMMC_GetCmdResp1(SDMMCx, SDMMC_CMD_SD_APP_STATUS, SDMMC_CMDTIMEOUT);

  return errorstate;
}

/**
  * @brief  Sends host capacity support information and activates the card's 
  *         initialization process. Send SDMMC_CMD_SEND_OP_COND command
  * @param  SDMMCx: Pointer to SDMMC register base 
  * @param Argument: Argument used for the command
  * @retval HAL status
  */
uint32_t SDMMC_CmdOpCondition(SDMMC_TypeDef *SDMMCx, uint32_t CardNum, uint32_t Argument)
{
  SDMMC_CmdInitTypeDef  sdmmc_cmdinit;
  uint32_t errorstate;
  
  sdmmc_cmdinit.CardNum          = CardNum;
  sdmmc_cmdinit.Argument         = Argument;
  sdmmc_cmdinit.CmdIndex         = SDMMC_CMD_SEND_OP_COND;
  sdmmc_cmdinit.Response         = SDMMC_RESPONSE_SHORT;
  sdmmc_cmdinit.WaitPend         = SDMMC_WAIT_PEND_DISABLE;
  sdmmc_cmdinit.AutoInit         = SDMMC_AUTO_INIT_DISABLE;
  sdmmc_cmdinit.CheckCRC         = SDMMC_CHECK_CRC_ENABLE;
  sdmmc_cmdinit.DataTransfer     = SDMMC_DATA_TRANSFER_DISABLE;
  sdmmc_cmdinit.CPSM             = SDMMC_CPSM_ENABLE;
  (void)SDMMC_SendCommand(SDMMCx, &sdmmc_cmdinit);
  
  /* Check for error conditions */
  errorstate = SDMMC_GetCmdResp3(SDMMCx);

  return errorstate;
}

/**
  * @brief  Checks switchable function and switch card function. SDMMC_CMD_HS_SWITCH comand
  * @param  SDMMCx: Pointer to SDMMC register base 
  * @param Argument: Argument used for the command
  * @retval HAL status
  */
uint32_t SDMMC_CmdSwitch(SDMMC_TypeDef *SDMMCx, uint32_t CardNum, uint32_t Argument)
{
  SDMMC_CmdInitTypeDef  sdmmc_cmdinit;
  uint32_t errorstate;
  
  /* Send CMD6 to activate SDR50 Mode and Power Limit 1.44W */
  /* CMD Response: R1 */
  sdmmc_cmdinit.CardNum          = CardNum;
  sdmmc_cmdinit.Argument         = Argument; /* SDMMC_SDR25_SWITCH_PATTERN */
  sdmmc_cmdinit.CmdIndex         = SDMMC_CMD_HS_SWITCH;
  sdmmc_cmdinit.Response         = SDMMC_RESPONSE_SHORT;
  sdmmc_cmdinit.WaitPend         = SDMMC_WAIT_PEND_DISABLE;
  sdmmc_cmdinit.AutoInit         = SDMMC_AUTO_INIT_DISABLE;
  sdmmc_cmdinit.CheckCRC         = SDMMC_CHECK_CRC_ENABLE;
  sdmmc_cmdinit.DataTransfer     = SDMMC_DATA_TRANSFER_DISABLE;
  sdmmc_cmdinit.CPSM             = SDMMC_CPSM_ENABLE;
  (void)SDMMC_SendCommand(SDMMCx, &sdmmc_cmdinit);
  
  /* Check for error conditions */
  errorstate = SDMMC_GetCmdResp1(SDMMCx, SDMMC_CMD_HS_SWITCH, SDMMC_CMDTIMEOUT);

  return errorstate;
}

/**
  * @}
  */

/** @defgroup HAL_SDMMC_LL_Group5 IDMA functions 
 *  @brief   IDMA functions 
 *
  * @{
  */
/**
  * @brief  Initialize the IDMA 
  * @param  SDMMCx: Pointer to SDMMC register base 
  * @param  Init:  initialization structure 
  * @retval none
  */
HAL_StatusTypeDef SDMMC_IDMA_Init(SDMMC_IDMA_HandleTypeDef *hdma)
{
  /* Configure Descriptor List Base Address */
  hdma->Instance->DBAR = (uint32_t)hdma->Init.Des;
  
  /*  */
  if (hdma->Init.Des->DES0_t.DES0_Bit.CH == 0)
  {
    MODIFY_REG(hdma->Instance->BMR, SDMMC_BMR_DSL, (hdma->Init.DSL << SDMMC_BMR_DSL_Pos));
  }
  
  /* Configure Fixed Burst */
  MODIFY_REG(hdma->Instance->BMR, SDMMC_BMR_FB, hdma->Init.FixBurst);
  
  /* Configure Burst length */
  if (hdma->Init.FixBurst == SDMMC_IDMA_FB_EN)
  {
    MODIFY_REG(hdma->Instance->FTR, SDMMC_FTR_TRANSSIZE, hdma->Init.BurstLen);
  }
  
  return HAL_OK;
}

/**
  * @brief  Start the IDMA Transfer with interrupt enabled.
  * @param  SDMMCx: Pointer to SDMMC register base 
  * @retval none
  */
HAL_StatusTypeDef SDMMC_IDMA_Start_IT(SDMMC_IDMA_HandleTypeDef *hdma)
{
  /* Disable the IDMA */
  __SDMMC_IDMA_DISABLE(hdma->Instance);
  
  
  __SDMMC_IDMA_ENABLE_IT(hdma->Instance, (SDMMC_IDMA_IT_TI | SDMMC_IDMA_IT_RI | SDMMC_IDMA_IT_FBE | \
                                 SDMMC_IDMA_IT_DU | SDMMC_IDMA_IT_CES | SDMMC_IDMA_IT_NIS | SDMMC_IDMA_IT_AIS));
  
  /* Enable the IDMA */
  __SDMMC_IDMA_ENABLE(hdma->Instance);
  
  return HAL_OK;
}

/**
  * @brief  Handles IDMA interrupt request.
  * @param  SDMMCx: Pointer to SDMMC register base
  * @retval None
  */
void SDMMC_IDMA_IRQHandler(SDMMC_IDMA_HandleTypeDef *hdma)
{
  uint32_t errorCode = SDMMC_IDMA_ERROR_NONE;
  if ((__SDMMC_IDMA_GET_FLAG(hdma->Instance, SDMMC_IDMA_FLAG_TI) != RESET) && (__SDMMC_IDMA_IT_IS_ENABLED(hdma->Instance, SDMMC_IDMA_IT_TI) != RESET))
  {
    __SDMMC_IDMA_CLEAR_FLAG(hdma->Instance, SDMMC_IDMA_FLAG_TI);
    
    if (hdma->XferTICallback != NULL)
    {
      hdma->XferTICallback(hdma);
    }
  }
  
  if ((__SDMMC_IDMA_GET_FLAG(hdma->Instance, SDMMC_IDMA_FLAG_RI) != RESET) && (__SDMMC_IDMA_IT_IS_ENABLED(hdma->Instance, SDMMC_IDMA_IT_RI) != RESET))
  {
    __SDMMC_IDMA_CLEAR_FLAG(hdma->Instance, SDMMC_IDMA_FLAG_RI);
    
    if (hdma->XferRICallback != NULL)
    {
      hdma->XferRICallback(hdma);
    }
  }
  
  if ((__SDMMC_IDMA_GET_FLAG(hdma->Instance, SDMMC_IDMA_FLAG_NIS) != RESET) && (__SDMMC_IDMA_IT_IS_ENABLED(hdma->Instance, SDMMC_IDMA_IT_NIS) != RESET))
  {
    __SDMMC_IDMA_CLEAR_FLAG(hdma->Instance, SDMMC_IDMA_FLAG_NIS);
    
    if (hdma->XferNISCallback != NULL)
    {
      hdma->XferNISCallback(hdma);
    }
  }
  
  if ((__SDMMC_IDMA_GET_FLAG(hdma->Instance, (SDMMC_IDMA_FLAG_FBE | SDMMC_IDMA_FLAG_DU | SDMMC_IDMA_FLAG_CES | SDMMC_IDMA_FLAG_AIS )) != RESET) && \
      (__SDMMC_IDMA_IT_IS_ENABLED(hdma->Instance, (SDMMC_IDMA_IT_FBE | SDMMC_IDMA_IT_DU | SDMMC_IDMA_IT_CES | SDMMC_IDMA_IT_AIS) != RESET)))
  {
    if ((__SDMMC_IDMA_GET_FLAG(hdma->Instance, SDMMC_IDMA_FLAG_FBE) != RESET) && (__SDMMC_IDMA_IT_IS_ENABLED(hdma->Instance, SDMMC_IDMA_IT_FBE) != RESET))
    {
      __SDMMC_IDMA_CLEAR_FLAG(hdma->Instance, SDMMC_IDMA_FLAG_FBE);
      
      errorCode |= SDMMC_IDMA_ERROR_FBE;
    }
    
    if ((__SDMMC_IDMA_GET_FLAG(hdma->Instance, SDMMC_IDMA_FLAG_DU) != RESET) && (__SDMMC_IDMA_IT_IS_ENABLED(hdma->Instance, SDMMC_IDMA_IT_DU) != RESET))
    {
      __SDMMC_IDMA_CLEAR_FLAG(hdma->Instance, SDMMC_IDMA_FLAG_DU);
      
      errorCode |= SDMMC_IDMA_ERROR_DU;
    }
    
    if ((__SDMMC_IDMA_GET_FLAG(hdma->Instance, SDMMC_IDMA_FLAG_CES) != RESET) && (__SDMMC_IDMA_IT_IS_ENABLED(hdma->Instance, SDMMC_IDMA_IT_CES) != RESET))
    {
      __SDMMC_IDMA_CLEAR_FLAG(hdma->Instance, SDMMC_IDMA_FLAG_CES);
      
      errorCode |= SDMMC_IDMA_ERROR_CES;
    }
    
    if ((__SDMMC_IDMA_GET_FLAG(hdma->Instance, SDMMC_IDMA_FLAG_AIS) != RESET) && (__SDMMC_IDMA_IT_IS_ENABLED(hdma->Instance, SDMMC_IDMA_IT_AIS) != RESET))
    {
      __SDMMC_IDMA_CLEAR_FLAG(hdma->Instance, SDMMC_IDMA_FLAG_AIS);
      
      errorCode |= SDMMC_IDMA_ERROR_AIS;
    }
    
    hdma->ErrorCode = errorCode;
    
    if (hdma->XferErrorCallback != NULL)
    {
      hdma->XferErrorCallback(hdma);
    }
  }
}

/**
  * @brief  Aborts the DMA Transfer in Interrupt mode.
  * @param  hdma  : pointer to a DMA_HandleTypeDef structure that contains
  *                 the configuration information for the specified DMA Channel.
  * @retval HAL status
  */
HAL_StatusTypeDef SDMMC_IDMA_Abort_IT(SDMMC_IDMA_HandleTypeDef *hdma)
{  
  HAL_StatusTypeDef status = HAL_OK;
  

  __SDMMC_IDMA_DISABLE_IT(hdma->Instance, (SDMMC_IDMA_IT_TI | SDMMC_IDMA_IT_RI | SDMMC_IDMA_IT_FBE | \
                                 SDMMC_IDMA_IT_DU | SDMMC_IDMA_IT_CES | SDMMC_IDMA_IT_NIS | SDMMC_IDMA_IT_AIS));
  
  /* Disable the IDMA */
  __SDMMC_IDMA_DISABLE(hdma->Instance);
  
  /* Clear all flags */
  __SDMMC_IDMA_CLEAR_FLAG(hdma->Instance, (SDMMC_IDMA_FLAG_TI | SDMMC_IDMA_FLAG_RI | SDMMC_IDMA_FLAG_FBE | \
                                 SDMMC_IDMA_FLAG_DU | SDMMC_IDMA_FLAG_CES | SDMMC_IDMA_FLAG_NIS | SDMMC_IDMA_FLAG_AIS));

    /* Call User Abort callback */
    if(hdma->XferAbortCallback != NULL)
    {
      hdma->XferAbortCallback(hdma);
    } 
  
  return status;
}

/**
  * @brief  Abort the DMA Transfer.
  * @param  hdma: pointer to a DMA_HandleTypeDef structure that contains
  *               the configuration information for the specified DMA Channel.
  * @retval HAL status
  */
HAL_StatusTypeDef SDMMC_IDMA_Abort(SDMMC_IDMA_HandleTypeDef *hdma)
{
  HAL_StatusTypeDef status = HAL_OK;
  

  __SDMMC_IDMA_DISABLE_IT(hdma->Instance, (SDMMC_IDMA_IT_TI | SDMMC_IDMA_IT_RI | SDMMC_IDMA_IT_FBE | \
                                 SDMMC_IDMA_IT_DU | SDMMC_IDMA_IT_CES | SDMMC_IDMA_IT_NIS | SDMMC_IDMA_IT_AIS));
  
  /* Disable the IDMA */
  __SDMMC_IDMA_DISABLE(hdma->Instance);
  
  /* Clear all flags */
  __SDMMC_IDMA_CLEAR_FLAG(hdma->Instance, (SDMMC_IDMA_FLAG_TI | SDMMC_IDMA_FLAG_RI | SDMMC_IDMA_FLAG_FBE | \
                                 SDMMC_IDMA_FLAG_DU | SDMMC_IDMA_FLAG_CES | SDMMC_IDMA_FLAG_NIS | SDMMC_IDMA_FLAG_AIS));
  
  return status;
}

/**
  * @}
  */

/* Private function ----------------------------------------------------------*/  
/** @addtogroup SD_Private_Functions
  * @{
  */

/**
  * @brief  Checks for error conditions for CMD0.
  * @param  SDMMCx: SD handle
  * @retval SD Card error state
  */
static uint32_t SDMMC_GetCmdError(SDMMC_TypeDef *SDMMCx)
{
  /* 8 is the number of required instructions cycles for the below loop statement.
  The SDMMC_CMDTIMEOUT is expressed in ms */
  register uint32_t count = SDMMC_CMDTIMEOUT * (SystemCoreClock / 8U /1000U);
  
  do
  {
    if (count-- == 0U)
    {
      return SDMMC_ERROR_TIMEOUT;
    }
    
  }while(!__SDMMC_GET_FLAG(SDMMCx, SDMMC_FLAG_CD));
  
  /* Clear all the static flags */
  __SDMMC_CLEAR_FLAG(SDMMCx, SDMMC_STATIC_CMD_FLAGS);
  
  return SDMMC_ERROR_NONE;
}

/**
  * @brief  Checks for error conditions for R1 response.
  * @param  SDMMCx: SD handle
  * @param  SD_CMD: The sent command index
  * @param  Timeout: time out  
  * @retval SD Card error state
  */
static uint32_t SDMMC_GetCmdResp1(SDMMC_TypeDef *SDMMCx, uint8_t SD_CMD, uint32_t Timeout)
{
  uint32_t response_r1;
  uint32_t sta_reg;
  
  /* 8 is the number of required instructions cycles for the below loop statement.
  The Timeout is expressed in ms */
  register uint32_t count = Timeout * (SystemCoreClock / 8U /1000U);
  
  do
  {
    if (count-- == 0U)
    {
      return SDMMC_ERROR_TIMEOUT;
    }
    sta_reg = SDMMCx->RISR;
  }while((sta_reg & (SDMMC_FLAG_RE | SDMMC_FLAG_CD | SDMMC_FLAG_RCRC | SDMMC_FLAG_RTO)) == 0U);
    
  if(__SDMMC_GET_FLAG(SDMMCx, SDMMC_FLAG_RTO))
  {
    __SDMMC_CLEAR_FLAG(SDMMCx, SDMMC_FLAG_RTO);
    
    return SDMMC_ERROR_CMD_RSP_TIMEOUT;
  }
  else if(__SDMMC_GET_FLAG(SDMMCx, SDMMC_FLAG_RCRC))
  {
    __SDMMC_CLEAR_FLAG(SDMMCx, SDMMC_FLAG_RCRC);
    
    return SDMMC_ERROR_CMD_CRC_FAIL;
  }
  else if(__SDMMC_GET_FLAG(SDMMCx, SDMMC_FLAG_RE))
  {
    __SDMMC_CLEAR_FLAG(SDMMCx, SDMMC_FLAG_RE);
    
    return SDMMC_ERROR_CMD_RSP_ERR;
  }
  else
  {
    /* Nothing to do */
  }
  
  /* Check response received is of desired command */
  if(SDMMC_GetCommandResponse(SDMMCx) != SD_CMD)
  {
    return SDMMC_ERROR_CMD_CRC_FAIL;
  }
  
  /* Clear all the static flags */
  __SDMMC_CLEAR_FLAG(SDMMCx, SDMMC_STATIC_CMD_FLAGS);
  
  /* We have received response, retrieve it for analysis  */
  response_r1 = SDMMC_GetResponse(SDMMCx, SDMMC_RESP1);
  
  if((response_r1 & SDMMC_OCR_ERRORBITS) == SDMMC_ALLZERO)
  {
    return SDMMC_ERROR_NONE;
  }
  else if((response_r1 & SDMMC_OCR_ADDR_OUT_OF_RANGE) == SDMMC_OCR_ADDR_OUT_OF_RANGE)
  {
    return SDMMC_ERROR_ADDR_OUT_OF_RANGE;
  }
  else if((response_r1 & SDMMC_OCR_ADDR_MISALIGNED) == SDMMC_OCR_ADDR_MISALIGNED)
  {
    return SDMMC_ERROR_ADDR_MISALIGNED;
  }
  else if((response_r1 & SDMMC_OCR_BLOCK_LEN_ERR) == SDMMC_OCR_BLOCK_LEN_ERR)
  {
    return SDMMC_ERROR_BLOCK_LEN_ERR;
  }
  else if((response_r1 & SDMMC_OCR_ERASE_SEQ_ERR) == SDMMC_OCR_ERASE_SEQ_ERR)
  {
    return SDMMC_ERROR_ERASE_SEQ_ERR;
  }
  else if((response_r1 & SDMMC_OCR_BAD_ERASE_PARAM) == SDMMC_OCR_BAD_ERASE_PARAM)
  {
    return SDMMC_ERROR_BAD_ERASE_PARAM;
  }
  else if((response_r1 & SDMMC_OCR_WRITE_PROT_VIOLATION) == SDMMC_OCR_WRITE_PROT_VIOLATION)
  {
    return SDMMC_ERROR_WRITE_PROT_VIOLATION;
  }
  else if((response_r1 & SDMMC_OCR_LOCK_UNLOCK_FAILED) == SDMMC_OCR_LOCK_UNLOCK_FAILED)
  {
    return SDMMC_ERROR_LOCK_UNLOCK_FAILED;
  }
  else if((response_r1 & SDMMC_OCR_COM_CRC_FAILED) == SDMMC_OCR_COM_CRC_FAILED)
  {
    return SDMMC_ERROR_COM_CRC_FAILED;
  }
  else if((response_r1 & SDMMC_OCR_ILLEGAL_CMD) == SDMMC_OCR_ILLEGAL_CMD)
  {
    return SDMMC_ERROR_ILLEGAL_CMD;
  }
  else if((response_r1 & SDMMC_OCR_CARD_ECC_FAILED) == SDMMC_OCR_CARD_ECC_FAILED)
  {
    return SDMMC_ERROR_CARD_ECC_FAILED;
  }
  else if((response_r1 & SDMMC_OCR_CC_ERROR) == SDMMC_OCR_CC_ERROR)
  {
    return SDMMC_ERROR_CC_ERR;
  }
  else if((response_r1 & SDMMC_OCR_STREAM_READ_UNDERRUN) == SDMMC_OCR_STREAM_READ_UNDERRUN)
  {
    return SDMMC_ERROR_STREAM_READ_UNDERRUN;
  }
  else if((response_r1 & SDMMC_OCR_STREAM_WRITE_OVERRUN) == SDMMC_OCR_STREAM_WRITE_OVERRUN)
  {
    return SDMMC_ERROR_STREAM_WRITE_OVERRUN;
  }
  else if((response_r1 & SDMMC_OCR_CID_CSD_OVERWRITE) == SDMMC_OCR_CID_CSD_OVERWRITE)
  {
    return SDMMC_ERROR_CID_CSD_OVERWRITE;
  }
  else if((response_r1 & SDMMC_OCR_WP_ERASE_SKIP) == SDMMC_OCR_WP_ERASE_SKIP)
  {
    return SDMMC_ERROR_WP_ERASE_SKIP;
  }
  else if((response_r1 & SDMMC_OCR_CARD_ECC_DISABLED) == SDMMC_OCR_CARD_ECC_DISABLED)
  {
    return SDMMC_ERROR_CARD_ECC_DISABLED;
  }
  else if((response_r1 & SDMMC_OCR_ERASE_RESET) == SDMMC_OCR_ERASE_RESET)
  {
    return SDMMC_ERROR_ERASE_RESET;
  }
  else if((response_r1 & SDMMC_OCR_AKE_SEQ_ERROR) == SDMMC_OCR_AKE_SEQ_ERROR)
  {
    return SDMMC_ERROR_AKE_SEQ_ERR;
  }
  else
  {
    return SDMMC_ERROR_GENERAL_UNKNOWN_ERR;
  }
}

/**
  * @brief  Checks for error conditions for R2 (CID or CSD) response.
  * @param  SDMMCx: SD handle
  * @retval SD Card error state
  */
static uint32_t SDMMC_GetCmdResp2(SDMMC_TypeDef *SDMMCx)
{
  uint32_t sta_reg;
  /* 8 is the number of required instructions cycles for the below loop statement.
  The SDMMC_CMDTIMEOUT is expressed in ms */
  register uint32_t count = SDMMC_CMDTIMEOUT * (SystemCoreClock / 8U /1000U);
  
  do
  {
    if (count-- == 0U)
    {
      return SDMMC_ERROR_TIMEOUT;
    }
    sta_reg = SDMMCx->RISR;
  }while((sta_reg & (SDMMC_FLAG_RE | SDMMC_FLAG_CD | SDMMC_FLAG_RCRC | SDMMC_FLAG_RTO)) == 0U);
    
  if(__SDMMC_GET_FLAG(SDMMCx, SDMMC_FLAG_RTO))
  {
    __SDMMC_CLEAR_FLAG(SDMMCx, SDMMC_FLAG_RTO);
    
    return SDMMC_ERROR_CMD_RSP_TIMEOUT;
  }
  else if(__SDMMC_GET_FLAG(SDMMCx, SDMMC_FLAG_RCRC))
  {
    __SDMMC_CLEAR_FLAG(SDMMCx, SDMMC_FLAG_RCRC);
    
    return SDMMC_ERROR_CMD_CRC_FAIL;
  }
  else if(__SDMMC_GET_FLAG(SDMMCx, SDMMC_FLAG_RE))
  {
    __SDMMC_CLEAR_FLAG(SDMMCx, SDMMC_FLAG_RE);
    
    return SDMMC_ERROR_CMD_RSP_ERR;
  }
  else
  {
    /* No error flag set */
    /* Clear all the static flags */
    __SDMMC_CLEAR_FLAG(SDMMCx, SDMMC_STATIC_CMD_FLAGS);
  }

  return SDMMC_ERROR_NONE;
}

/**
  * @brief  Checks for error conditions for R3 (OCR) response.
  * @param  SDMMCx: SD handle
  * @retval SD Card error state
  */
static uint32_t SDMMC_GetCmdResp3(SDMMC_TypeDef *SDMMCx)
{
  uint32_t sta_reg;
  /* 8 is the number of required instructions cycles for the below loop statement.
  The SDMMC_CMDTIMEOUT is expressed in ms */
  register uint32_t count = SDMMC_CMDTIMEOUT * (SystemCoreClock / 8U /1000U);
  
  do
  {
    if (count-- == 0U)
    {
      return SDMMC_ERROR_TIMEOUT;
    }
    sta_reg = SDMMCx->RISR;
  }while((sta_reg & (SDMMC_FLAG_RE | SDMMC_FLAG_CD | SDMMC_FLAG_RTO)) == 0U);
  
  if(__SDMMC_GET_FLAG(SDMMCx, SDMMC_FLAG_RE))
  {
    __SDMMC_CLEAR_FLAG(SDMMCx, SDMMC_FLAG_RE);
    
    return SDMMC_ERROR_CMD_RSP_ERR;
  }
  else if(__SDMMC_GET_FLAG(SDMMCx, SDMMC_FLAG_RTO))
  {
    __SDMMC_CLEAR_FLAG(SDMMCx, SDMMC_FLAG_RTO);
    
    return SDMMC_ERROR_CMD_RSP_TIMEOUT;
  }
  else
  {
    /* No error flag set */
    /* Clear all the static flags */
    __SDMMC_CLEAR_FLAG(SDMMCx, SDMMC_STATIC_CMD_FLAGS);
  }
  
  return SDMMC_ERROR_NONE;
}

/**
  * @brief  Checks for error conditions for R6 (RCA) response.
  * @param  SDMMCx: SD handle
  * @param  SD_CMD: The sent command index
  * @param  pRCA: Pointer to the variable that will contain the SD card relative 
  *         address RCA   
  * @retval SD Card error state
  */
static uint32_t SDMMC_GetCmdResp6(SDMMC_TypeDef *SDMMCx, uint8_t SD_CMD, uint16_t *pRCA)
{
  uint32_t response_r1;
  uint32_t sta_reg;

  /* 8 is the number of required instructions cycles for the below loop statement.
  The SDMMC_CMDTIMEOUT is expressed in ms */
  register uint32_t count = SDMMC_CMDTIMEOUT * (SystemCoreClock / 8U /1000U);
  
  do
  {
    if (count-- == 0U)
    {
      return SDMMC_ERROR_TIMEOUT;
    }
    sta_reg = SDMMCx->RISR;
  }while((sta_reg & (SDMMC_FLAG_RE | SDMMC_FLAG_CD | SDMMC_FLAG_RCRC | SDMMC_FLAG_RTO)) == 0U);
    
  if(__SDMMC_GET_FLAG(SDMMCx, SDMMC_FLAG_RTO))
  {
    __SDMMC_CLEAR_FLAG(SDMMCx, SDMMC_FLAG_RTO);
    
    return SDMMC_ERROR_CMD_RSP_TIMEOUT;
  }
  else if(__SDMMC_GET_FLAG(SDMMCx, SDMMC_FLAG_RCRC))
  {
    __SDMMC_CLEAR_FLAG(SDMMCx, SDMMC_FLAG_RCRC);
    
    return SDMMC_ERROR_CMD_CRC_FAIL;
  }
  else if(__SDMMC_GET_FLAG(SDMMCx, SDMMC_FLAG_RE))
  {
    __SDMMC_CLEAR_FLAG(SDMMCx, SDMMC_FLAG_RE);
    
    return SDMMC_ERROR_CMD_RSP_ERR;
  }
  else
  {

  }
  
  /* Check response received is of desired command */
  if(SDMMC_GetCommandResponse(SDMMCx) != SD_CMD)
  {
    return SDMMC_ERROR_CMD_CRC_FAIL;
  }
  
  /* Clear all the static flags */
  __SDMMC_CLEAR_FLAG(SDMMCx, SDMMC_STATIC_CMD_FLAGS);
  
  /* We have received response, retrieve it.  */
  response_r1 = SDMMC_GetResponse(SDMMCx, SDMMC_RESP1);
  
  if((response_r1 & (SDMMC_R6_GENERAL_UNKNOWN_ERROR | SDMMC_R6_ILLEGAL_CMD | SDMMC_R6_COM_CRC_FAILED)) == SDMMC_ALLZERO)
  {
    *pRCA = (uint16_t) (response_r1 >> 16);
    
    return SDMMC_ERROR_NONE;
  }
  else if((response_r1 & SDMMC_R6_ILLEGAL_CMD) == SDMMC_R6_ILLEGAL_CMD)
  {
    return SDMMC_ERROR_ILLEGAL_CMD;
  }
  else if((response_r1 & SDMMC_R6_COM_CRC_FAILED) == SDMMC_R6_COM_CRC_FAILED)
  {
    return SDMMC_ERROR_COM_CRC_FAILED;
  }
  else
  {
    return SDMMC_ERROR_GENERAL_UNKNOWN_ERR;
  }
}

/**
  * @brief  Checks for error conditions for R7 response.
  * @param  SDMMCx: SD handle
  * @retval SD Card error state
  */
static uint32_t SDMMC_GetCmdResp7(SDMMC_TypeDef *SDMMCx)
{
  uint32_t sta_reg;
  /* 8 is the number of required instructions cycles for the below loop statement.
  The SDMMC_CMDTIMEOUT is expressed in ms */
  register uint32_t count = SDMMC_CMDTIMEOUT * (SystemCoreClock / 8U /1000U);
  
  do
  {
    if (count-- == 0U)
    {
      return SDMMC_ERROR_TIMEOUT;
    }
    sta_reg = SDMMCx->RISR;
  }while((sta_reg & (SDMMC_FLAG_RE | SDMMC_FLAG_CD | SDMMC_FLAG_RCRC | SDMMC_FLAG_RTO)) == 0U);
  
  if(__SDMMC_GET_FLAG(SDMMCx, SDMMC_FLAG_RE))
  {
    __SDMMC_CLEAR_FLAG(SDMMCx, SDMMC_FLAG_RE);
    
    return SDMMC_ERROR_CMD_RSP_ERR;
  }
  else if(__SDMMC_GET_FLAG(SDMMCx, SDMMC_FLAG_RCRC))
  {
    __SDMMC_CLEAR_FLAG(SDMMCx, SDMMC_FLAG_RCRC);
    
    return SDMMC_ERROR_CMD_CRC_FAIL;
  }
  else if(__SDMMC_GET_FLAG(SDMMCx, SDMMC_FLAG_RTO))
  {
    __SDMMC_CLEAR_FLAG(SDMMCx, SDMMC_FLAG_RTO);
    
    return SDMMC_ERROR_CMD_RSP_TIMEOUT;
  }
  else
  {
    /* Nothing to do */
  }
  
  if(__SDMMC_GET_FLAG(SDMMCx, SDMMC_FLAG_CD))
  {
    /* Card is SD V2.0 compliant */
    __SDMMC_CLEAR_FLAG(SDMMCx, SDMMC_FLAG_CD);
  }
  
  return SDMMC_ERROR_NONE;
  
}


/**
  * @}
  */

#endif /* HAL_SD_MODULE_ENABLED || HAL_MMC_MODULE_ENABLED */
/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

#endif /* SDMMC */

/************************ (C) COPYRIGHT Puya *****END OF FILE****/
