/**
  ******************************************************************************
  * @file    py32h859_hal_dmah.c
  * @author  MCU Application Team
  * @brief   DMAH HAL module driver.
  *         This file provides firmware functions to manage the following
  *         functionalities of the Direct Memory Access (DMAH) peripheral:
  *           + Initialization and de-initialization functions
  *           + IO operation functions
  *           + Peripheral State and errors functions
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

/** @addtogroup PY32H859_HAL_Driver
  * @{
  */

/** @defgroup DMAH DMAH
  * @brief DMAH HAL module driver
  * @{
  */

#ifdef HAL_DMAH_MODULE_ENABLED

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/** @addtogroup DMAH_Private_Define DMAH Private Define
  * @{
  */
#define DMAH_ABORT_TIMEOUT     2000U  /* DMAH abort timeout */
/**
  * @}
  */
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
/** @defgroup DMAH_Private_Functions DMAH Private Functions
  * @{
  */
static void DMAH_SetConfig(DMAH_HandleTypeDef *hdmah, uint32_t SrcAddress, uint32_t DstAddress, uint32_t DataLength);
static void DMAH_BlockTransferComplete(DMAH_HandleTypeDef *hdmah);
/**
  * @}
  */
/* Exported functions ---------------------------------------------------------*/

/** @defgroup DMAH_Exported_Functions DMAH Exported Functions
  * @{
  */

/** @defgroup DMAH_Exported_Functions_Group1 Initialization and de-initialization functions
  *  @brief   Initialization and de-initialization functions 
  *
@verbatim
 ===============================================================================
             ##### Initialization and de-initialization functions  #####
 ===============================================================================
    [..]
    This section provides functions allowing to initialize the DMAH Channel source
    and destination addresses, incrementation and data sizes, transfer direction, 
    transfer type, Channel priority value.
    [..]
    The HAL_DMAH_Init() function follows the DMAH configuration procedures as described in
    reference manual.  

@endverbatim
  * @{
  */

/**
  * @brief  Initialize the DMAH according to the specified
  *         parameters in the DMAH_InitTypeDef and initialize the associated handle.
  * @param  hdmah: Pointer to a DMAH_HandleTypeDef structure that contains
  *               the configuration information for the specified DMAH Channel.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DMAH_Init(DMAH_HandleTypeDef *hdmah)
{
  /* Check the DMAH handle allocation */
  if(hdmah == NULL)
  {
    return HAL_ERROR;
  }
  
  /* Check the parameters */
  assert_param(IS_DMAH_ALL_INSTANCE(hdmah->Instance));
  assert_param(IS_DMAH_MODE(hdmah->Init.Mode));
  assert_param(IS_DMAH_PRIORITY(hdmah->Init.Priority));
  
  hdmah->ChannelIndex = (((uint32_t)hdmah->Instance - (uint32_t)DMAH_Channel1) / ((uint32_t)DMAH_Channel2 - (uint32_t)DMAH_Channel1));
  hdmah->DmahBaseAddress = DMAH;

  
  /* Change DMAH peripheral state */
  hdmah->State = HAL_DMAH_STATE_BUSY;
  
  if (hdmah->Init.Mode != DMAH_DMAFC_LLI)
  {
    /* Check the parameters */
    assert_param(IS_DMAH_DIRECTION(hdmah->Init.Direction));
    assert_param(IS_DMAH_SRC_WIDTH(hdmah->Init.SrcWidth));
    assert_param(IS_DMAH_DST_WIDTH(hdmah->Init.DstWidth));
    assert_param(IS_DMAH_SRC_INC(hdmah->Init.SrcInc));
    assert_param(IS_DMAH_DST_INC(hdmah->Init.DstInc));
    assert_param(IS_DMAH_BLOCK_MAX_LEN(hdmah->Init.BlockMaxLen));
    
    /* configuration DMAH_CCRLx register */
    MODIFY_REG(hdmah->Instance->CCRL, (DMAH_CCRL_TTFC | DMAH_CCRL_SINC | DMAH_CCRL_DINC | DMAH_CCRL_SWID | DMAH_CCRL_DWID), \
                                         (hdmah->Init.Direction | hdmah->Init.SrcInc | hdmah->Init.DstInc | hdmah->Init.SrcWidth | hdmah->Init.DstWidth));
    
    /* configuration DMAH_CCFGRLx register */
    MODIFY_REG(hdmah->Instance->CCFGRL, DMAH_CCFGRL_PRIOR, hdmah->Init.Priority);
    
    if (hdmah->Init.Mode == DMAH_DMAFC_CIRCULAR)
    {
      assert_param(IS_DMAH_SRC_RELOAD(hdmah->Init.SrcReload));
      assert_param(IS_DMAH_DST_RELOAD(hdmah->Init.DstReload));
      
      MODIFY_REG(hdmah->Instance->CCFGRL, (DMAH_CCFGRL_DRELOAD | DMAH_CCFGRL_SRELOAD), \
                                        (hdmah->Init.DstReload | hdmah->Init.SrcReload));
    }
    
    /* Configure burst transaction length and handshake */
    if ((hdmah->Init.Direction == DMAH_PER_TO_PER_DMAFC) || (hdmah->Init.Direction == DMAH_PER_TO_PER_SPERFC) || (hdmah->Init.Direction == DMAH_PER_TO_PER_DPERFC))
    {
      /* Check the parameters */
      assert_param(IS_DMAH_SRC_BURST_LEN(hdmah->Init.SrcBurstLen));
      assert_param(IS_DMAH_DST_BURST_LEN(hdmah->Init.DstBurstLen));
      
      assert_param(IS_DMAH_SRC_HS(hdmah->Init.SrcHandshakeType));
      assert_param(IS_DMAH_DST_HS(hdmah->Init.DstHandshakeType));
      
      MODIFY_REG(hdmah->Instance->CCRL, (DMAH_CCRL_SMSIZE | DMAH_CCRL_DMSIZE), (hdmah->Init.SrcBurstLen | hdmah->Init.DstBurstLen));
      
      MODIFY_REG(hdmah->Instance->CCFGRL, (DMAH_CCFGRL_SHSSEL | DMAH_CCFGRL_DHSSEL), \
                                        (hdmah->Init.SrcHandshakeType | hdmah->Init.DstHandshakeType));
    }
    else if ((hdmah->Init.Direction == DMAH_PER_TO_MEM_DMAFC) || (hdmah->Init.Direction == DMAH_PER_TO_MEM_PERFC))
    {
      /* Check the parameters */
      assert_param(IS_DMAH_SRC_BURST_LEN(hdmah->Init.SrcBurstLen));
      
      assert_param(IS_DMAH_SRC_HS(hdmah->Init.SrcHandshakeType));
      
      MODIFY_REG(hdmah->Instance->CCRL, DMAH_CCRL_SMSIZE, hdmah->Init.SrcBurstLen);
      
      MODIFY_REG(hdmah->Instance->CCFGRL, DMAH_CCFGRL_SHSSEL, hdmah->Init.SrcHandshakeType);
    }
    else if ((hdmah->Init.Direction == DMAH_MEM_TO_PER_DMAFC) || (hdmah->Init.Direction == DMAH_MEM_TO_PER_PERFC))
    {
      /* Check the parameters */
      assert_param(IS_DMAH_DST_BURST_LEN(hdmah->Init.DstBurstLen));
      
      assert_param(IS_DMAH_DST_HS(hdmah->Init.DstHandshakeType));
      
      MODIFY_REG(hdmah->Instance->CCRL, DMAH_CCRL_DMSIZE, hdmah->Init.DstBurstLen);
      
      MODIFY_REG(hdmah->Instance->CCFGRL, DMAH_CCFGRL_DHSSEL, hdmah->Init.DstHandshakeType);
    }
  }
  else
  {
    /* Check the parameters */
    assert_param(IS_DMAH_SRC_RELOAD(hdmah->Init.SrcReload));
    assert_param(IS_DMAH_DST_RELOAD(hdmah->Init.DstReload));
    
    /* Configure LLI mode */
    MODIFY_REG(hdmah->Instance->LLP, (DMAH_LLP_LOC | DMAH_LLP_LMS), \
                (((uint32_t)hdmah->Init.LLIPTR) | hdmah->Init.LMS));
    MODIFY_REG(hdmah->Instance->CCRL, (DMAH_CCRL_LLPSEN | DMAH_CCRL_LLPDEN), \
                                      (hdmah->Init.SrcLLPEn | hdmah->Init.DstLLPEn));
    MODIFY_REG(hdmah->Instance->CCFGRL, (DMAH_CCFGRL_DRELOAD | DMAH_CCFGRL_SRELOAD), \
                                      (hdmah->Init.DstReload | hdmah->Init.SrcReload));
    
    /* configuration DMAH_CCFGRLx register */
    if ((hdmah->Init.LLIPTR->CCRL & DMAH_CCRL_TTFC) == DMAH_PER_TO_PER_DMAFC)
    {
      /* Check the parameters */
      assert_param(IS_DMAH_SRC_HS(hdmah->Init.SrcHandshakeType));
      assert_param(IS_DMAH_DST_HS(hdmah->Init.DstHandshakeType));
      
      MODIFY_REG(hdmah->Instance->CCFGRL, (DMAH_CCFGRL_SHSSEL | DMAH_CCFGRL_DHSSEL), \
                                        (hdmah->Init.SrcHandshakeType | hdmah->Init.DstHandshakeType));
    }
    else if ((hdmah->Init.LLIPTR->CCRL & DMAH_CCRL_TTFC) == DMAH_PER_TO_MEM_DMAFC)
    {
      /* Check the parameters */
      assert_param(IS_DMAH_SRC_HS(hdmah->Init.SrcHandshakeType));
      
      MODIFY_REG(hdmah->Instance->CCFGRL, DMAH_CCFGRL_SHSSEL, hdmah->Init.SrcHandshakeType);
    }
    else if ((hdmah->Init.LLIPTR->CCRL & DMAH_CCRL_TTFC) == DMAH_MEM_TO_PER_DMAFC)
    {
      /* Check the parameters */
      assert_param(IS_DMAH_DST_HS(hdmah->Init.DstHandshakeType));
      
      MODIFY_REG(hdmah->Instance->CCFGRL, DMAH_CCFGRL_DHSSEL, hdmah->Init.DstHandshakeType);
    }
    
    MODIFY_REG(hdmah->Instance->CCFGRL, DMAH_CCFGRL_PRIOR, hdmah->Init.Priority);
  }
  
  /* Initialise the error code */
  hdmah->ErrorCode = HAL_DMAH_ERROR_NONE;

  /* Initialize the DMAH state*/
  hdmah->State = HAL_DMAH_STATE_READY;
  /* Allocate lock resource and initialize it */
  hdmah->Lock = HAL_UNLOCKED;

  return HAL_OK;
}

/**
  * @brief  DeInitialize the DMAH peripheral.
  * @param  hdmah: pointer to a DMAH_HandleTypeDef structure that contains
  *               the configuration information for the specified DMAH Channel.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DMAH_DeInit(DMAH_HandleTypeDef *hdmah)
{
  /* Check the DMAH handle allocation */
  if(hdmah == NULL)
  {
    return HAL_ERROR;
  }
  
  /* Check the parameters */
  assert_param(IS_DMAH_ALL_INSTANCE(hdmah->Instance));
  
  hdmah->ChannelIndex = (((uint32_t)hdmah->Instance - (uint32_t)DMAH_Channel1) / ((uint32_t)DMAH_Channel2 - (uint32_t)DMAH_Channel1));
  hdmah->DmahBaseAddress = DMAH;
  
  /* Disable the specified DMAH Channel */
//  MODIFY_REG(hdmah->DmahBaseAddress->CER, ((DMAH_CER_CEN_0 | DMAH_CER_CENWE_0) << hdmah->ChannelIndex), (DMAH_CER_CENWE_0 << hdmah->ChannelIndex));
  
  /* Reset register */
  hdmah->Instance->CCRL   = 0x00304801U;
  hdmah->Instance->CCRH   = 0x00000002U;
  hdmah->Instance->CCFGRL = 0x00000e10U | (hdmah->ChannelIndex << DMAH_CCFGRL_PRIOR_Pos);
  hdmah->Instance->CCFGRH = 0x00000004U;
  hdmah->Instance->CSAR   = 0x00000000U;
  hdmah->Instance->CDAR   = 0x00000000U;
  hdmah->Instance->LLP    = 0x00000000U;
  hdmah->Instance->SGR    = 0x00000000U;
  hdmah->Instance->DSR    = 0x00000000U;
  
  MODIFY_REG(hdmah->DmahBaseAddress->HBTCIMR, ((DMAH_HBTCIMR_IM_0 | DMAH_HBTCIMR_IMWE_0) << hdmah->ChannelIndex), \
             (DMAH_HBTCIMR_IMWE_0 << hdmah->ChannelIndex));
  MODIFY_REG(hdmah->DmahBaseAddress->TCIMR, ((DMAH_TCIMR_IM_0 | DMAH_TCIMR_IMWE_0) << hdmah->ChannelIndex), \
             (DMAH_TCIMR_IMWE_0 << hdmah->ChannelIndex));
  MODIFY_REG(hdmah->DmahBaseAddress->BTCIMR, ((DMAH_BTCIMR_IM_0 | DMAH_BTCIMR_IMWE_0) << hdmah->ChannelIndex), \
             (DMAH_BTCIMR_IMWE_0 << hdmah->ChannelIndex));
  MODIFY_REG(hdmah->DmahBaseAddress->STIMR, ((DMAH_STIMR_IM_0 | DMAH_STIMR_IMWE_0) << hdmah->ChannelIndex), \
             (DMAH_STIMR_IMWE_0 << hdmah->ChannelIndex));
  MODIFY_REG(hdmah->DmahBaseAddress->DTIMR, ((DMAH_DTIMR_IM_0 | DMAH_DTIMR_IMWE_0) << hdmah->ChannelIndex), \
             (DMAH_DTIMR_IMWE_0 << hdmah->ChannelIndex));
  MODIFY_REG(hdmah->DmahBaseAddress->ERRIMR, ((DMAH_ERRIMR_IM_0 | DMAH_ERRIMR_IMWE_0) << hdmah->ChannelIndex), \
             (DMAH_ERRIMR_IMWE_0 << hdmah->ChannelIndex));

  hdmah->DmahBaseAddress->HBTCICR = (DMAH_HBTCICR_CIF_0 << hdmah->ChannelIndex);
  hdmah->DmahBaseAddress->TCICR   = (DMAH_TCICR_CIF_0 << hdmah->ChannelIndex);
  hdmah->DmahBaseAddress->BTCICR    = (DMAH_BTCICR_CIF_0 << hdmah->ChannelIndex);
  hdmah->DmahBaseAddress->STICR   = (DMAH_STICR_CIF_0 << hdmah->ChannelIndex);
  hdmah->DmahBaseAddress->DTICR   = (DMAH_DTICR_CIF_0 << hdmah->ChannelIndex);
  hdmah->DmahBaseAddress->ERRICR  = (DMAH_ERRICR_CIF_0 << hdmah->ChannelIndex);
  
  MODIFY_REG(hdmah->DmahBaseAddress->SSTRR, ((DMAH_SSTRR_RSRC_0 | DMAH_SSTRR_RSRCWE_0) << hdmah->ChannelIndex), \
             (DMAH_SSTRR_RSRCWE_0 << hdmah->ChannelIndex));
  MODIFY_REG(hdmah->DmahBaseAddress->DSTRR, ((DMAH_DSTRR_RDST_0 | DMAH_DSTRR_RDSTWE_0) << hdmah->ChannelIndex), \
             (DMAH_DSTRR_RDSTWE_0 << hdmah->ChannelIndex));
  MODIFY_REG(hdmah->DmahBaseAddress->SSSGLTRR, ((DMAH_SSSGLTRR_SRSRC_0 | DMAH_SSSGLTRR_SRSRCWE_0) << hdmah->ChannelIndex), \
             (DMAH_SSSGLTRR_SRSRCWE_0 << hdmah->ChannelIndex));
  MODIFY_REG(hdmah->DmahBaseAddress->DSSGLTRR, ((DMAH_DSSGLTRR_SRDST_0 | DMAH_DSSGLTRR_SRDSTWE_0) << hdmah->ChannelIndex), \
             (DMAH_DSSGLTRR_SRDSTWE_0 << hdmah->ChannelIndex));
  MODIFY_REG(hdmah->DmahBaseAddress->SLTRR, ((DMAH_SLTRR_LSRC_0 | DMAH_SLTRR_LSRCWE_0) << hdmah->ChannelIndex), \
             (DMAH_SLTRR_LSRCWE_0 << hdmah->ChannelIndex));
  MODIFY_REG(hdmah->DmahBaseAddress->DLTRR, ((DMAH_DLTRR_LDST_0 | DMAH_DLTRR_LDSTWE_0) << hdmah->ChannelIndex), \
             (DMAH_DLTRR_LDSTWE_0 << hdmah->ChannelIndex));
  
  hdmah->DmahBaseAddress->LPTR  = 0x00000040U;
  
  
  /* Clean all callbacks */
  hdmah->XferCpltCallback = NULL;
  hdmah->XferBlockCpltCallback = NULL;
  hdmah->XferHalfBlockCpltCallback = NULL;
  hdmah->XferSrcTranCpltCallback = NULL;
  hdmah->XferDstTranCpltCallback = NULL;
  hdmah->XferErrorCallback = NULL;
  hdmah->XferAbortCallback = NULL;

  /* Reset the error code */
  hdmah->ErrorCode = HAL_DMAH_ERROR_NONE;

  /* Reset the DMAH state */
  hdmah->State = HAL_DMAH_STATE_RESET;

  /* Release Lock */
  __HAL_UNLOCK(hdmah);

  return HAL_OK;
}


/**
  * @}
  */

/** @defgroup DMAH_Exported_Functions_Group2 Input and Output operation functions
  *  @brief   Input and Output operation functions
  *
@verbatim
 ===============================================================================
                      #####  IO operation functions  #####
 ===============================================================================
    [..]  This section provides functions allowing to:
      (+) Configure the source, destination address and data length and Start DMAH transfer
      (+) Configure the source, destination address and data length and
          Start DMAH transfer with interrupt
      (+) Abort DMAH transfer
      (+) Poll for transfer complete
      (+) Handle DMAH interrupt request

@endverbatim
  * @{
  */
/**
  * @brief  Start the DMAH Transfer.
  * @param  hdmah: pointer to a DMAH_HandleTypeDef structure that contains
  *               the configuration information for the specified DMAH Channel.
  * @param  SrcAddress: The source memory Buffer address
  * @param  DstAddress: The destination memory Buffer address
  * @param  DataLength: The length of data to be transferred from source to destination
  * @note   In circular mode, the maximum circular transfer length does not exceed 4095.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DMAH_Start(DMAH_HandleTypeDef *hdmah, uint32_t SrcAddress, uint32_t DstAddress, uint32_t DataLength)
{
  HAL_StatusTypeDef status = HAL_OK;

  /* Process locked */
  __HAL_LOCK(hdmah);

  if(HAL_DMAH_STATE_READY == hdmah->State)
  {
    /* Change DMAH peripheral state */
    hdmah->State = HAL_DMAH_STATE_BUSY;
    hdmah->ErrorCode = HAL_DMAH_ERROR_NONE;
            
    /* Disable the specified DMAH Channel */
    MODIFY_REG(hdmah->DmahBaseAddress->CER, ((DMAH_CER_CEN_0 | DMAH_CER_CENWE_0) << hdmah->ChannelIndex), (DMAH_CER_CENWE_0 << hdmah->ChannelIndex));
    
    /* Configure the source, destination address and the data length & clear flags*/
    DMAH_SetConfig(hdmah, SrcAddress, DstAddress, DataLength);
    
    /* DMAH transfer from the source is not suspended */
    CLEAR_BIT(hdmah->Instance->CCFGRL, DMAH_CCFGRL_CSUSP);
    
    /* To set the flag bit, enable interrupt */
    SET_BIT(hdmah->DmahBaseAddress->HBTCIMR, ((DMAH_HBTCIMR_IMWE_0 | DMAH_HBTCIMR_IM_0) << hdmah->ChannelIndex));
    
    SET_BIT(hdmah->DmahBaseAddress->BTCIMR, ((DMAH_BTCIMR_IMWE_0 | DMAH_BTCIMR_IM_0) << hdmah->ChannelIndex));
    SET_BIT(hdmah->DmahBaseAddress->STIMR, ((DMAH_STIMR_IMWE_0 | DMAH_STIMR_IM_0) << hdmah->ChannelIndex));
    SET_BIT(hdmah->DmahBaseAddress->DTIMR, ((DMAH_DTIMR_IMWE_0 | DMAH_DTIMR_IM_0) << hdmah->ChannelIndex));
    SET_BIT(hdmah->DmahBaseAddress->ERRIMR, ((DMAH_ERRIMR_IMWE_0 | DMAH_ERRIMR_IM_0) << hdmah->ChannelIndex));
    
    if ((hdmah->Init.Mode == DMAH_DMAFC_LLI) | (hdmah->Init.Mode == DMAH_PERFC))
    {
      SET_BIT(hdmah->DmahBaseAddress->TCIMR, ((DMAH_TCIMR_IMWE_0 | DMAH_TCIMR_IM_0) << hdmah->ChannelIndex));
    }
    
    __HAL_DMAH_ENABLE_IT(hdmah);
    
    /* Enable the specified DMAH */
    __HAL_DMAH_ENABLE(hdmah);
    
    /* Enable the specified DMAH Channel */
    SET_BIT(hdmah->DmahBaseAddress->CER, ((DMAH_CER_CENWE_0 | DMAH_CER_CEN_0) << hdmah->ChannelIndex));
  }
  else
  {
   /* Process Unlocked */
   __HAL_UNLOCK(hdmah);  
   status = HAL_BUSY;
  }  
  return status;
}
/**
  * @brief  Start the DMAH Transfer with interrupt enabled.
  * @param  hdmah: pointer to a DMAH_HandleTypeDef structure that contains
  *               the configuration information for the specified DMAH Channel.
  * @param  SrcAddress: The source memory Buffer address
  * @param  DstAddress: The destination memory Buffer address
  * @param  DataLength: The length of data to be transferred from source to destination
  * @note   In circular mode, the maximum circular transfer length does not exceed 4095.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DMAH_Start_IT(DMAH_HandleTypeDef *hdmah, uint32_t SrcAddress, uint32_t DstAddress, uint32_t DataLength)
{
  HAL_StatusTypeDef status = HAL_OK;

  /* Process locked */
  __HAL_LOCK(hdmah);
  
  if(HAL_DMAH_STATE_READY == hdmah->State)
  {
    /* Change DMAH peripheral state */
    hdmah->State = HAL_DMAH_STATE_BUSY;
    hdmah->ErrorCode = HAL_DMAH_ERROR_NONE;
    
    /* Disable the specified DMAH Channel */
    MODIFY_REG(hdmah->DmahBaseAddress->CER, ((DMAH_CER_CEN_0 | DMAH_CER_CENWE_0) << hdmah->ChannelIndex), (DMAH_CER_CENWE_0 << hdmah->ChannelIndex));
    
    /* Configure the source, destination address and the data length & clear flags*/
    DMAH_SetConfig(hdmah, SrcAddress, DstAddress, DataLength);
    
    /* DMAH transfer from the source is not suspended */
    CLEAR_BIT(hdmah->Instance->CCFGRL, DMAH_CCFGRL_CSUSP);
    
    /* Enable the interrupt */
    if(NULL != hdmah->XferHalfBlockCpltCallback)
    {
      /* Enable the Half transfer complete interrupt as well */
      SET_BIT(hdmah->DmahBaseAddress->HBTCIMR, ((DMAH_HBTCIMR_IMWE_0 | DMAH_HBTCIMR_IM_0) << hdmah->ChannelIndex));
    
      SET_BIT(hdmah->DmahBaseAddress->BTCIMR, ((DMAH_BTCIMR_IMWE_0 | DMAH_BTCIMR_IM_0) << hdmah->ChannelIndex));
#ifdef HAL_DMAH_IT_TRANSACTION_ENABLED
      SET_BIT(hdmah->DmahBaseAddress->STIMR, ((DMAH_STIMR_IMWE_0 | DMAH_STIMR_IM_0) << hdmah->ChannelIndex));
      SET_BIT(hdmah->DmahBaseAddress->DTIMR, ((DMAH_DTIMR_IMWE_0 | DMAH_DTIMR_IM_0) << hdmah->ChannelIndex));
#endif
      SET_BIT(hdmah->DmahBaseAddress->ERRIMR, ((DMAH_ERRIMR_IMWE_0 | DMAH_ERRIMR_IM_0) << hdmah->ChannelIndex));
    }
    else
    {
      MODIFY_REG(hdmah->DmahBaseAddress->HBTCIMR, ((DMAH_HBTCIMR_IM_0 | DMAH_HBTCIMR_IMWE_0) << hdmah->ChannelIndex), \
             (DMAH_HBTCIMR_IMWE_0 << hdmah->ChannelIndex));
      
      SET_BIT(hdmah->DmahBaseAddress->BTCIMR, ((DMAH_BTCIMR_IMWE_0 | DMAH_BTCIMR_IM_0) << hdmah->ChannelIndex));
#ifdef HAL_DMAH_IT_TRANSACTION_ENABLED
      SET_BIT(hdmah->DmahBaseAddress->STIMR, ((DMAH_STIMR_IMWE_0 | DMAH_STIMR_IM_0) << hdmah->ChannelIndex));
      SET_BIT(hdmah->DmahBaseAddress->DTIMR, ((DMAH_DTIMR_IMWE_0 | DMAH_DTIMR_IM_0) << hdmah->ChannelIndex));
#endif
      SET_BIT(hdmah->DmahBaseAddress->ERRIMR, ((DMAH_ERRIMR_IMWE_0 | DMAH_ERRIMR_IM_0) << hdmah->ChannelIndex));
    }
    
    if ((hdmah->Init.Mode == DMAH_DMAFC_LLI) | (hdmah->Init.Mode == DMAH_PERFC))
    {
      SET_BIT(hdmah->DmahBaseAddress->TCIMR, ((DMAH_TCIMR_IMWE_0 | DMAH_TCIMR_IM_0) << hdmah->ChannelIndex));
    }
    
    __HAL_DMAH_ENABLE_IT(hdmah);
    
    /* Enable the specified DMAH */
    __HAL_DMAH_ENABLE(hdmah);
    
    /* Enable the specified DMAH Channel */
    SET_BIT(hdmah->DmahBaseAddress->CER, ((DMAH_CER_CENWE_0 | DMAH_CER_CEN_0) << hdmah->ChannelIndex));
  }
  else
  {      
    /* Process Unlocked */
    __HAL_UNLOCK(hdmah); 

    /* Remain BUSY */
    status = HAL_BUSY;
  }    
  return status;
}

/**
  * @brief  Abort the DMAH Transfer.
  * @param  hdmah: pointer to a DMAH_HandleTypeDef structure that contains
  *               the configuration information for the specified DMAH Channel.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DMAH_Abort(DMAH_HandleTypeDef *hdmah)
{
  uint32_t tickstart;
  HAL_StatusTypeDef status = HAL_OK;
  
  if(hdmah->State != HAL_DMAH_STATE_BUSY)
  {
    /* no transfer ongoing */
    hdmah->ErrorCode = HAL_DMAH_ERROR_NO_XFER;
    
    /* Process Unlocked */
    __HAL_UNLOCK(hdmah);
    
    return HAL_ERROR;
  }
  else
  {
    /* DMAH transfer from the source is suspended */
    SET_BIT(hdmah->Instance->CCFGRL, DMAH_CCFGRL_CSUSP);
    
    tickstart = HAL_GetTick();
    
    /* Wait for FIFO to empty */
    while(READ_BIT(hdmah->Instance->CCFGRL, DMAH_CCFGRL_FE) == RESET)
    {
      /* Timeout management */
      if ((HAL_GetTick() - tickstart) >=  DMAH_ABORT_TIMEOUT)
      {
        return HAL_ERROR;
      }
    }
    
    /* Disable DMAH IT */
    MODIFY_REG(hdmah->DmahBaseAddress->TCIMR, ((DMAH_TCIMR_IM_0 | DMAH_TCIMR_IMWE_0) << hdmah->ChannelIndex), \
               (DMAH_TCIMR_IMWE_0 << hdmah->ChannelIndex));
    MODIFY_REG(hdmah->DmahBaseAddress->BTCIMR, ((DMAH_BTCIMR_IM_0 | DMAH_BTCIMR_IMWE_0) << hdmah->ChannelIndex), \
               (DMAH_BTCIMR_IMWE_0 << hdmah->ChannelIndex));
    MODIFY_REG(hdmah->DmahBaseAddress->HBTCIMR, ((DMAH_HBTCIMR_IM_0 | DMAH_HBTCIMR_IMWE_0) << hdmah->ChannelIndex), \
             (DMAH_HBTCIMR_IMWE_0 << hdmah->ChannelIndex));
    MODIFY_REG(hdmah->DmahBaseAddress->STIMR, ((DMAH_STIMR_IM_0 | DMAH_STIMR_IMWE_0) << hdmah->ChannelIndex), \
               (DMAH_STIMR_IMWE_0 << hdmah->ChannelIndex));
    MODIFY_REG(hdmah->DmahBaseAddress->DTIMR, ((DMAH_DTIMR_IM_0 | DMAH_DTIMR_IMWE_0) << hdmah->ChannelIndex), \
               (DMAH_DTIMR_IMWE_0 << hdmah->ChannelIndex));
    MODIFY_REG(hdmah->DmahBaseAddress->ERRIMR, ((DMAH_ERRIMR_IM_0 | DMAH_ERRIMR_IMWE_0) << hdmah->ChannelIndex), \
               (DMAH_ERRIMR_IMWE_0 << hdmah->ChannelIndex));
    
    __HAL_DMAH_DISABLE_IT(hdmah);
      
    /* Disable the channel */
    MODIFY_REG(hdmah->DmahBaseAddress->CER, ((DMAH_CER_CEN_0 | DMAH_CER_CENWE_0) << hdmah->ChannelIndex), \
               (DMAH_CER_CENWE_0 << hdmah->ChannelIndex));
      
    /* Clear all flags */
    hdmah->DmahBaseAddress->TCICR   = (DMAH_TCICR_CIF_0 << hdmah->ChannelIndex);
    hdmah->DmahBaseAddress->BTCICR    = (DMAH_BTCICR_CIF_0 << hdmah->ChannelIndex);
    hdmah->DmahBaseAddress->HBTCICR = (DMAH_HBTCICR_CIF_0 << hdmah->ChannelIndex);
    hdmah->DmahBaseAddress->STICR   = (DMAH_STICR_CIF_0 << hdmah->ChannelIndex);
    hdmah->DmahBaseAddress->DTICR   = (DMAH_DTICR_CIF_0 << hdmah->ChannelIndex);
    hdmah->DmahBaseAddress->ERRICR  = (DMAH_ERRICR_CIF_0 << hdmah->ChannelIndex);
  }
  /* Change the DMAH state */
  hdmah->State = HAL_DMAH_STATE_READY;

  /* Process Unlocked */
  __HAL_UNLOCK(hdmah);      
  
  return status; 
}

/**
  * @brief  Aborts the DMAH Transfer in Interrupt mode.
  * @param  hdmah  : pointer to a DMAH_HandleTypeDef structure that contains
  *                 the configuration information for the specified DMAH Channel.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DMAH_Abort_IT(DMAH_HandleTypeDef *hdmah)
{
  uint32_t tickstart;
  HAL_StatusTypeDef status = HAL_OK;
  
  if(HAL_DMAH_STATE_BUSY != hdmah->State)
  {
    /* no transfer ongoing */
    hdmah->ErrorCode = HAL_DMAH_ERROR_NO_XFER;
        
    status = HAL_ERROR;
  }
  else
  { 
    /* DMAH transfer from the source is suspended */
    SET_BIT(hdmah->Instance->CCFGRL, DMAH_CCFGRL_CSUSP);
    
    tickstart = HAL_GetTick();
    
    /* Wait for FIFO to empty */
    while(READ_BIT(hdmah->Instance->CCFGRL, DMAH_CCFGRL_FE) == RESET)
    {
      /* Timeout management */
      if ((HAL_GetTick() - tickstart) >=  DMAH_ABORT_TIMEOUT)
      {
        return HAL_ERROR;
      }
    }
    
    /* Disable DMAH IT */
    MODIFY_REG(hdmah->DmahBaseAddress->TCIMR, ((DMAH_TCIMR_IM_0 | DMAH_TCIMR_IMWE_0) << hdmah->ChannelIndex), \
               (DMAH_TCIMR_IMWE_0 << hdmah->ChannelIndex));
    MODIFY_REG(hdmah->DmahBaseAddress->BTCIMR, ((DMAH_BTCIMR_IM_0 | DMAH_BTCIMR_IMWE_0) << hdmah->ChannelIndex), \
               (DMAH_BTCIMR_IMWE_0 << hdmah->ChannelIndex));
    MODIFY_REG(hdmah->DmahBaseAddress->HBTCIMR, ((DMAH_HBTCIMR_IM_0 | DMAH_HBTCIMR_IMWE_0) << hdmah->ChannelIndex), \
             (DMAH_HBTCIMR_IMWE_0 << hdmah->ChannelIndex));
    MODIFY_REG(hdmah->DmahBaseAddress->STIMR, ((DMAH_STIMR_IM_0 | DMAH_STIMR_IMWE_0) << hdmah->ChannelIndex), \
               (DMAH_STIMR_IMWE_0 << hdmah->ChannelIndex));
    MODIFY_REG(hdmah->DmahBaseAddress->DTIMR, ((DMAH_DTIMR_IM_0 | DMAH_DTIMR_IMWE_0) << hdmah->ChannelIndex), \
               (DMAH_DTIMR_IMWE_0 << hdmah->ChannelIndex));
    MODIFY_REG(hdmah->DmahBaseAddress->ERRIMR, ((DMAH_ERRIMR_IM_0 | DMAH_ERRIMR_IMWE_0) << hdmah->ChannelIndex), \
               (DMAH_ERRIMR_IMWE_0 << hdmah->ChannelIndex));
    
    __HAL_DMAH_DISABLE_IT(hdmah);

    /* Disable the channel */
    MODIFY_REG(hdmah->DmahBaseAddress->CER, ((DMAH_CER_CEN_0 | DMAH_CER_CENWE_0) << hdmah->ChannelIndex), \
               (DMAH_CER_CENWE_0 << hdmah->ChannelIndex));

    /* Clear all flags */
    hdmah->DmahBaseAddress->TCICR   = (DMAH_TCICR_CIF_0 << hdmah->ChannelIndex);
    hdmah->DmahBaseAddress->BTCICR    = (DMAH_BTCICR_CIF_0 << hdmah->ChannelIndex);
    hdmah->DmahBaseAddress->HBTCICR = (DMAH_HBTCICR_CIF_0 << hdmah->ChannelIndex);
    hdmah->DmahBaseAddress->STICR   = (DMAH_STICR_CIF_0 << hdmah->ChannelIndex);
    hdmah->DmahBaseAddress->DTICR   = (DMAH_DTICR_CIF_0 << hdmah->ChannelIndex);
    hdmah->DmahBaseAddress->ERRICR  = (DMAH_ERRICR_CIF_0 << hdmah->ChannelIndex);

    /* Change the DMAH state */
    hdmah->State = HAL_DMAH_STATE_READY;

    /* Process Unlocked */
    __HAL_UNLOCK(hdmah);

    /* Call User Abort callback */
    if(hdmah->XferAbortCallback != NULL)
    {
      hdmah->XferAbortCallback(hdmah);
    } 
  }
  return status;
}

/**
  * @brief  Polling for transfer complete.
  * @param  hdmah:    pointer to a DMAH_HandleTypeDef structure that contains
  *                  the configuration information for the specified DMAH Channel.
  * @param  CompleteLevel: Specifies the DMAH level complete.
  * @param  Timeout:       Timeout duration.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DMAH_PollForTransfer(DMAH_HandleTypeDef *hdmah, uint32_t CompleteLevel, uint32_t Timeout)
{
  __IO uint32_t *statusReg = NULL;
  uint32_t temp = 0;
  uint32_t tickstart = 0U;

  if(HAL_DMAH_STATE_BUSY != hdmah->State)
  {
    /* no transfer ongoing */
    hdmah->ErrorCode = HAL_DMAH_ERROR_NO_XFER;
    __HAL_UNLOCK(hdmah);
    return HAL_ERROR;
  }
  
  /* Polling mode not supported in circular mode */
  if (hdmah->Init.Mode == DMAH_DMAFC_CIRCULAR)
  {
    hdmah->ErrorCode = HAL_DMAH_ERROR_NOT_SUPPORTED;
    return HAL_ERROR;
  }

  /* Get the level transfer complete flag */
  if(CompleteLevel == HAL_DMAH_FULL_TRANSFER)
  {
    statusReg = &(hdmah->DmahBaseAddress->TCISR);
    
    /* Transfer Complete flag */
    temp = (DMAH_TCISR_IF_0 << hdmah->ChannelIndex);
  }
  else
  {
    statusReg = &(hdmah->DmahBaseAddress->HBTCISR);
    
    /* Half block Transfer Complete flag */
    temp = (DMAH_HBTCISR_IF_0 << hdmah->ChannelIndex);
  }
  
  /* Get tick */
  tickstart = HAL_GetTick();
  
  while(((*statusReg) & temp) == RESET)
  {
    if((CompleteLevel == HAL_DMAH_FULL_TRANSFER) && (hdmah->Init.Mode == DMAH_DMAFC_NORMAL))
    {
      if ((hdmah->DmahBaseAddress->BTCISR & (DMAH_BTCISR_IF_0 << hdmah->ChannelIndex)) != RESET)
      {
        /* Block transfer completion processing*/
        DMAH_BlockTransferComplete(hdmah);
      }
    }
    
    if ((hdmah->DmahBaseAddress->ERRISR & (DMAH_ERRISR_IF_0 << hdmah->ChannelIndex)) != RESET)
    {
      /* When a DMAH transfer error occurs */
      /* A hardware clear of its CH_EN bits is performed */
      /* Clear all flags */
      hdmah->DmahBaseAddress->TCICR   = (DMAH_TCICR_CIF_0 << hdmah->ChannelIndex);
      hdmah->DmahBaseAddress->BTCICR    = (DMAH_BTCICR_CIF_0 << hdmah->ChannelIndex);
      hdmah->DmahBaseAddress->HBTCICR = (DMAH_HBTCICR_CIF_0 << hdmah->ChannelIndex);
      hdmah->DmahBaseAddress->STICR   = (DMAH_STICR_CIF_0 << hdmah->ChannelIndex);
      hdmah->DmahBaseAddress->DTICR   = (DMAH_DTICR_CIF_0 << hdmah->ChannelIndex);
      hdmah->DmahBaseAddress->ERRICR  = (DMAH_ERRICR_CIF_0 << hdmah->ChannelIndex);
      
      /* Update error code */
      SET_BIT(hdmah->ErrorCode, HAL_DMAH_ERROR_TE);

      /* Change the DMAH state */
      hdmah->State= HAL_DMAH_STATE_READY;

      /* Process Unlocked */
      __HAL_UNLOCK(hdmah);

      return HAL_ERROR;
    }
    
    /* Check for the Timeout */
    if(Timeout != HAL_MAX_DELAY)
    {
      if((Timeout == 0U) || ((HAL_GetTick() - tickstart) > Timeout))
      {
        /* Update error code */
        SET_BIT(hdmah->ErrorCode, HAL_DMAH_ERROR_TIMEOUT);

        /* Change the DMAH state */
        hdmah->State = HAL_DMAH_STATE_READY;

        /* Process Unlocked */
        __HAL_UNLOCK(hdmah);

        return HAL_ERROR;
      }
    }
  }
  
  if(CompleteLevel == HAL_DMAH_FULL_TRANSFER)
  {
    /* To do not set the flag bit, disable interrupt */
    MODIFY_REG(hdmah->DmahBaseAddress->TCIMR, ((DMAH_TCIMR_IM_0 | DMAH_TCIMR_IMWE_0) << hdmah->ChannelIndex), \
               (DMAH_TCIMR_IMWE_0 << hdmah->ChannelIndex));
    MODIFY_REG(hdmah->DmahBaseAddress->BTCIMR, ((DMAH_BTCIMR_IM_0 | DMAH_BTCIMR_IMWE_0) << hdmah->ChannelIndex), \
               (DMAH_BTCIMR_IMWE_0 << hdmah->ChannelIndex));
    MODIFY_REG(hdmah->DmahBaseAddress->HBTCIMR, ((DMAH_HBTCIMR_IM_0 | DMAH_HBTCIMR_IMWE_0) << hdmah->ChannelIndex), \
             (DMAH_HBTCIMR_IMWE_0 << hdmah->ChannelIndex));
    MODIFY_REG(hdmah->DmahBaseAddress->STIMR, ((DMAH_STIMR_IM_0 | DMAH_STIMR_IMWE_0) << hdmah->ChannelIndex), \
               (DMAH_STIMR_IMWE_0 << hdmah->ChannelIndex));
    MODIFY_REG(hdmah->DmahBaseAddress->DTIMR, ((DMAH_DTIMR_IM_0 | DMAH_DTIMR_IMWE_0) << hdmah->ChannelIndex), \
               (DMAH_DTIMR_IMWE_0 << hdmah->ChannelIndex));
    MODIFY_REG(hdmah->DmahBaseAddress->ERRIMR, ((DMAH_ERRIMR_IM_0 | DMAH_ERRIMR_IMWE_0) << hdmah->ChannelIndex), \
               (DMAH_ERRIMR_IMWE_0 << hdmah->ChannelIndex));
    
    __HAL_DMAH_DISABLE_IT(hdmah);
    
    /* Clear the transfer complete flag */
    hdmah->DmahBaseAddress->TCICR   = (DMAH_TCICR_CIF_0 << hdmah->ChannelIndex);

    /* The selected Channelx CH_EN bit is cleared (DMAH is disabled and
    all transfers are complete) */
    hdmah->State = HAL_DMAH_STATE_READY;
  }
  else
  {
    /* Clear the half block transfer complete flag */
    hdmah->DmahBaseAddress->HBTCICR = (DMAH_HBTCICR_CIF_0 << hdmah->ChannelIndex);
  }
  
  /* Process unlocked */
  __HAL_UNLOCK(hdmah);

  return HAL_OK;
}

/**
  * @brief  Handles DMAH interrupt request.
  * @param  hdmah: pointer to a DMAH_HandleTypeDef structure that contains
  *               the configuration information for the specified DMAH Channel.  
  * @retval None
  */
void HAL_DMAH_IRQHandler(DMAH_HandleTypeDef *hdmah)
{
  /* Source transaction completion interrupt management ******************************/
  if (((hdmah->DmahBaseAddress->STISR & (DMAH_STISR_IF_0 << hdmah->ChannelIndex)) != RESET) && \
      ((hdmah->DmahBaseAddress->STIMR & (DMAH_STIMR_IM_0 << hdmah->ChannelIndex)) != RESET))
  {
    /* Clear source transaction completion interrupt flag */
    hdmah->DmahBaseAddress->STICR = (DMAH_STICR_CIF_0 << hdmah->ChannelIndex);
    
    if (hdmah->XferSrcTranCpltCallback != NULL)
    {
      /* DMAH source transaction complete callback */
      hdmah->XferSrcTranCpltCallback(hdmah);
    }
  }
  /* Destination transaction completion interrupt management ******************************/
  else if (((hdmah->DmahBaseAddress->DTISR & (DMAH_DTISR_IF_0 << hdmah->ChannelIndex)) != RESET) && \
      ((hdmah->DmahBaseAddress->DTIMR & (DMAH_DTIMR_IM_0 << hdmah->ChannelIndex)) != RESET))
  {
    /* Clear Destination transaction completion interrupt flag */
    hdmah->DmahBaseAddress->DTICR = (DMAH_DTICR_CIF_0 << hdmah->ChannelIndex);
    
    if (hdmah->XferDstTranCpltCallback != NULL)
    {
      /* DMAH  destination  transaction complete callback */
      hdmah->XferDstTranCpltCallback(hdmah);
    }
  }
  /* Half-block transfer completion interrupt management ******************************/
  else if (((hdmah->DmahBaseAddress->HBTCISR & (DMAH_HBTCISR_IF_0 << hdmah->ChannelIndex)) != RESET) && \
      ((hdmah->DmahBaseAddress->HBTCIMR & (DMAH_HBTCIMR_IM_0 << hdmah->ChannelIndex)) != RESET))
  {
    /* Clear Half-block transfer completion interrupt flag */
    hdmah->DmahBaseAddress->HBTCICR = (DMAH_HBTCICR_CIF_0 << hdmah->ChannelIndex);
    
    if (hdmah->XferHalfBlockCpltCallback != NULL)
    {
      /* DMAH half block transfer complete callback */
      hdmah->XferHalfBlockCpltCallback(hdmah);
    }
  }
  /* Block transfer completion interrupt management ******************************/
  else if (((hdmah->DmahBaseAddress->BTCISR & (DMAH_BTCISR_IF_0 << hdmah->ChannelIndex)) != RESET) && \
      ((hdmah->DmahBaseAddress->BTCIMR & (DMAH_BTCIMR_IM_0 << hdmah->ChannelIndex)) != RESET))
  {
    DMAH_BlockTransferComplete(hdmah);
  }
  /* Transfer Complete Interrupt management ******************************/
  else if (((hdmah->DmahBaseAddress->TCISR & (DMAH_TCISR_IF_0 << hdmah->ChannelIndex)) != RESET) && \
      ((hdmah->DmahBaseAddress->TCIMR & (DMAH_TCIMR_IM_0 << hdmah->ChannelIndex)) != RESET))
  {
    /* Disable interrupts */
    MODIFY_REG(hdmah->DmahBaseAddress->TCIMR, ((DMAH_TCIMR_IM_0 | DMAH_TCIMR_IMWE_0) << hdmah->ChannelIndex), \
               (DMAH_TCIMR_IMWE_0 << hdmah->ChannelIndex));
    MODIFY_REG(hdmah->DmahBaseAddress->BTCIMR, ((DMAH_BTCIMR_IM_0 | DMAH_BTCIMR_IMWE_0) << hdmah->ChannelIndex), \
               (DMAH_BTCIMR_IMWE_0 << hdmah->ChannelIndex));
    MODIFY_REG(hdmah->DmahBaseAddress->HBTCIMR, ((DMAH_HBTCIMR_IM_0 | DMAH_HBTCIMR_IMWE_0) << hdmah->ChannelIndex), \
             (DMAH_HBTCIMR_IMWE_0 << hdmah->ChannelIndex));
    MODIFY_REG(hdmah->DmahBaseAddress->STIMR, ((DMAH_STIMR_IM_0 | DMAH_STIMR_IMWE_0) << hdmah->ChannelIndex), \
               (DMAH_STIMR_IMWE_0 << hdmah->ChannelIndex));
    MODIFY_REG(hdmah->DmahBaseAddress->DTIMR, ((DMAH_DTIMR_IM_0 | DMAH_DTIMR_IMWE_0) << hdmah->ChannelIndex), \
               (DMAH_DTIMR_IMWE_0 << hdmah->ChannelIndex));
    MODIFY_REG(hdmah->DmahBaseAddress->ERRIMR, ((DMAH_ERRIMR_IM_0 | DMAH_ERRIMR_IMWE_0) << hdmah->ChannelIndex), \
               (DMAH_ERRIMR_IMWE_0 << hdmah->ChannelIndex));
    
    __HAL_DMAH_DISABLE_IT(hdmah);
    
    /* Change the DMAH state */
    hdmah->State = HAL_DMAH_STATE_READY;
    
    /* Clear the transfer complete flag */
    hdmah->DmahBaseAddress->TCICR   = (DMAH_TCICR_CIF_0 << hdmah->ChannelIndex);
#ifndef HAL_DMAH_IT_TRANSACTION_ENABLED
   hdmah->DmahBaseAddress->STICR = (DMAH_STICR_CIF_0 << hdmah->ChannelIndex);
   hdmah->DmahBaseAddress->DTICR = (DMAH_DTICR_CIF_0 << hdmah->ChannelIndex);
#endif
    
    /* Process Unlocked */
    __HAL_UNLOCK(hdmah);

    if(hdmah->XferCpltCallback != NULL)
    {
      /* Transfer complete callback */
      hdmah->XferCpltCallback(hdmah);
    }
  }
  /* Transfer Error Interrupt management ******************************/
  else if (((hdmah->DmahBaseAddress->ERRISR & (DMAH_ERRISR_IF_0 << hdmah->ChannelIndex)) != RESET) && \
      ((hdmah->DmahBaseAddress->ERRIMR & (DMAH_ERRIMR_IM_0 << hdmah->ChannelIndex)) != RESET))
  {
    /* When a DMAH transfer error occurs */
    /* A hardware clear of its CH_EN bits is performed */
    /* Disable ALL DMAH IT */
    MODIFY_REG(hdmah->DmahBaseAddress->TCIMR, ((DMAH_TCIMR_IM_0 | DMAH_TCIMR_IMWE_0) << hdmah->ChannelIndex), \
               (DMAH_TCIMR_IMWE_0 << hdmah->ChannelIndex));
    MODIFY_REG(hdmah->DmahBaseAddress->BTCIMR, ((DMAH_BTCIMR_IM_0 | DMAH_BTCIMR_IMWE_0) << hdmah->ChannelIndex), \
               (DMAH_BTCIMR_IMWE_0 << hdmah->ChannelIndex));
    MODIFY_REG(hdmah->DmahBaseAddress->HBTCIMR, ((DMAH_HBTCIMR_IM_0 | DMAH_HBTCIMR_IMWE_0) << hdmah->ChannelIndex), \
             (DMAH_HBTCIMR_IMWE_0 << hdmah->ChannelIndex));
    MODIFY_REG(hdmah->DmahBaseAddress->STIMR, ((DMAH_STIMR_IM_0 | DMAH_STIMR_IMWE_0) << hdmah->ChannelIndex), \
               (DMAH_STIMR_IMWE_0 << hdmah->ChannelIndex));
    MODIFY_REG(hdmah->DmahBaseAddress->DTIMR, ((DMAH_DTIMR_IM_0 | DMAH_DTIMR_IMWE_0) << hdmah->ChannelIndex), \
               (DMAH_DTIMR_IMWE_0 << hdmah->ChannelIndex));
    MODIFY_REG(hdmah->DmahBaseAddress->ERRIMR, ((DMAH_ERRIMR_IM_0 | DMAH_ERRIMR_IMWE_0) << hdmah->ChannelIndex), \
               (DMAH_ERRIMR_IMWE_0 << hdmah->ChannelIndex));
    
    __HAL_DMAH_DISABLE_IT(hdmah);

    /* Clear all flags */
    hdmah->DmahBaseAddress->TCICR   = (DMAH_TCICR_CIF_0 << hdmah->ChannelIndex);
    hdmah->DmahBaseAddress->BTCICR    = (DMAH_BTCICR_CIF_0 << hdmah->ChannelIndex);
    hdmah->DmahBaseAddress->HBTCICR = (DMAH_HBTCICR_CIF_0 << hdmah->ChannelIndex);
    hdmah->DmahBaseAddress->STICR   = (DMAH_STICR_CIF_0 << hdmah->ChannelIndex);
    hdmah->DmahBaseAddress->DTICR   = (DMAH_DTICR_CIF_0 << hdmah->ChannelIndex);
    hdmah->DmahBaseAddress->ERRICR  = (DMAH_ERRICR_CIF_0 << hdmah->ChannelIndex);

    /* Update error code */
    hdmah->ErrorCode = HAL_DMAH_ERROR_TE;

    /* Change the DMAH state */
    hdmah->State = HAL_DMAH_STATE_READY;

    /* Process Unlocked */
    __HAL_UNLOCK(hdmah);

    if (hdmah->XferErrorCallback != NULL)
    {
      /* Transfer error callback */
      hdmah->XferErrorCallback(hdmah);
    }
  }
  return;
}

/**
  * @brief Register callbacks
  * @param hdmah: pointer to a DMAH_HandleTypeDef structure that contains
  *              the configuration information for the specified DMAH Channel.
  * @param CallbackID: User Callback identifer
  *                    a HAL_DMAH_CallbackIDTypeDef ENUM as parameter.
  * @param pCallback: pointer to private callbacsk function which has pointer to 
  *                   a DMAH_HandleTypeDef structure as parameter.
  * @retval HAL status
  */                          
HAL_StatusTypeDef HAL_DMAH_RegisterCallback(DMAH_HandleTypeDef *hdmah, HAL_DMAH_CallbackIDTypeDef CallbackID, void (* pCallback)( DMAH_HandleTypeDef * _hdmah))
{
  HAL_StatusTypeDef status = HAL_OK;
  
  /* Process locked */
  __HAL_LOCK(hdmah);
  
  if(HAL_DMAH_STATE_READY == hdmah->State)
  {
    switch (CallbackID)
    {
    case  HAL_DMAH_XFER_CPLT_CB_ID:
      hdmah->XferCpltCallback = pCallback;
      break;
      
    case  HAL_DMAH_XFER_BLOCK_CPLT_CB_ID:
      hdmah->XferBlockCpltCallback = pCallback;
      break;
    
    case  HAL_DMAH_XFER_HALFBLOCK_CPLT_CB_ID:
      hdmah->XferHalfBlockCpltCallback = pCallback;
      break;
    
    case  HAL_DMAH_XFER_SRCTRAN_CPLT_CB_ID:
      hdmah->XferSrcTranCpltCallback = pCallback;
      break;
    
    case  HAL_DMAH_XFER_DSTTRAN_CPLT_CB_ID:
      hdmah->XferDstTranCpltCallback = pCallback;
      break;

    case  HAL_DMAH_XFER_ERROR_CB_ID:
      hdmah->XferErrorCallback = pCallback;
      break;         
      
    case  HAL_DMAH_XFER_ABORT_CB_ID:
      hdmah->XferAbortCallback = pCallback;
      break; 
      
    default:
      status = HAL_ERROR;
      break;
    }
  }
  else
  {
    status = HAL_ERROR;
  } 
  
  /* Release Lock */
  __HAL_UNLOCK(hdmah);
  
  return status;
}

/**
  * @brief UnRegister callbacks
  * @param hdmah: pointer to a DMAH_HandleTypeDef structure that contains
  *              the configuration information for the specified DMAH Channel.
  * @param CallbackID: User Callback identifer
  *                    a HAL_DMAH_CallbackIDTypeDef ENUM as parameter.
  * @retval HAL status
  */              
HAL_StatusTypeDef HAL_DMAH_UnRegisterCallback(DMAH_HandleTypeDef *hdmah, HAL_DMAH_CallbackIDTypeDef CallbackID)
{
  HAL_StatusTypeDef status = HAL_OK;

  /* Process locked */
  __HAL_LOCK(hdmah);
  
  if(HAL_DMAH_STATE_READY == hdmah->State)
  {
    switch (CallbackID)
    {
    case  HAL_DMAH_XFER_CPLT_CB_ID:
      hdmah->XferCpltCallback = NULL;
      break;
      
    case  HAL_DMAH_XFER_BLOCK_CPLT_CB_ID:
      hdmah->XferBlockCpltCallback = NULL;
      break;
    
    case  HAL_DMAH_XFER_HALFBLOCK_CPLT_CB_ID:
      hdmah->XferHalfBlockCpltCallback = NULL;
      break;
    
    case  HAL_DMAH_XFER_SRCTRAN_CPLT_CB_ID:
      hdmah->XferSrcTranCpltCallback = NULL;
      break;
    
    case  HAL_DMAH_XFER_DSTTRAN_CPLT_CB_ID:
      hdmah->XferDstTranCpltCallback = NULL;
      break;

    case  HAL_DMAH_XFER_ERROR_CB_ID:
      hdmah->XferErrorCallback = NULL;
      break;         

    case  HAL_DMAH_XFER_ABORT_CB_ID:
      hdmah->XferAbortCallback = NULL;
      break; 

    case   HAL_DMAH_XFER_ALL_CB_ID:
      hdmah->XferCpltCallback = NULL;
      hdmah->XferBlockCpltCallback = NULL;
      hdmah->XferHalfBlockCpltCallback = NULL;
      hdmah->XferSrcTranCpltCallback = NULL;
      hdmah->XferDstTranCpltCallback = NULL;
      hdmah->XferErrorCallback = NULL;
      hdmah->XferAbortCallback = NULL;
      break; 

    default:
      status = HAL_ERROR;
      break;
    }
  }
  else
  {
    status = HAL_ERROR;
  } 
  
  /* Release Lock */
  __HAL_UNLOCK(hdmah);
  
  return status;
}

/**
  * @brief  Set DMAH Channel Request.
  * @param  hdmah: pointer to a DMAH_HandleTypeDef structure that contains
  *               the configuration information for the specified DMAH Channel.
  * @param  ReqType: DMAH request type
            This parameter can be a value of @arg DMAH_Req_Tpye.
  * @param  ReqNum: DMAH request number
            This parameter can be a value of @arg DMAH_Req_Num.
  * @param  ReqFunc: DMAH request function
            This parameter can be a value of @arg DMAH_Req_Func.
  * @note   This function needs to be called to configure DMAH requests 
  *         only when the peripheral (non memory) is configured as hardware handshake.
  * @retval None
  */
void HAL_DMAH_ChannelReq(DMAH_HandleTypeDef *hdmah, uint32_t ReqType, uint32_t ReqNum, uint32_t ReqFunc)
{
  assert_param(IS_DMAH_REQ_TYPE(ReqType));
  assert_param(IS_DMAH_REQ_NUM(ReqNum));
  assert_param(IS_DMAH_REQ_FUNC(ReqFunc));
  
  /* Configuration request number */
  if(ReqType == DMAH_REQ_TYPE_SRC)
  {
    MODIFY_REG(hdmah->Instance->CCFGRH, DMAH_CCFGRH_SPER, (ReqNum << DMAH_CCFGRH_SPER_Pos));
  }
  else
  {
    MODIFY_REG(hdmah->Instance->CCFGRH, DMAH_CCFGRH_DPER, (ReqNum << DMAH_CCFGRH_DPER_Pos));
  }
  
  /* Configure the requested functionality */
  MODIFY_REG((SYSCFG->DMAH_MAP[(ReqNum >> 2)]), (0x7F << (8u * (ReqNum & 0x03u))), (ReqFunc << (8u * (ReqNum & 0x03u))));
}



/**
  * @}
  */

/** @defgroup DMAH_Exported_Functions_Group3 Peripheral State and Errors functions
  *  @brief    Peripheral State and Errors functions
  *
@verbatim
 ===============================================================================
            ##### Peripheral State and Errors functions #####
 ===============================================================================  
    [..]
    This subsection provides functions allowing to
      (+) Check the DMAH state
      (+) Get error code

@endverbatim
  * @{
  */

/**
  * @brief  Return the DMAH hande state.
  * @param  hdmah: pointer to a DMAH_HandleTypeDef structure that contains
  *               the configuration information for the specified DMAH Channel.
  * @retval HAL state
  */
HAL_DMAH_StateTypeDef HAL_DMAH_GetState(DMAH_HandleTypeDef *hdmah)
{
  /* Return DMAH handle state */
  return hdmah->State;
}

/**
  * @brief  Return the DMAH error code.
  * @param  hdmah : pointer to a DMAH_HandleTypeDef structure that contains
  *              the configuration information for the specified DMAH Channel.
  * @retval DMAH Error Code
  */
uint32_t HAL_DMAH_GetError(DMAH_HandleTypeDef *hdmah)
{
  return hdmah->ErrorCode;
}

/**
  * @}
  */

/**
  * @}
  */

/** @addtogroup DMAH_Private_Functions
  * @{
  */

/**
  * @brief  Sets the DMAH Transfer parameter.
  * @param  hdmah:       pointer to a DMAH_HandleTypeDef structure that contains
  *                     the configuration information for the specified DMAH Channel.
  * @param  SrcAddress: The source memory Buffer address
  * @param  DstAddress: The destination memory Buffer address
  * @param  DataLength: The length of data to be transferred from source to destination
  * @retval None
  */
static void DMAH_SetConfig(DMAH_HandleTypeDef *hdmah, uint32_t SrcAddress, uint32_t DstAddress, uint32_t DataLength)
{
  /* Clear all flags */
  hdmah->DmahBaseAddress->TCICR   = (DMAH_TCICR_CIF_0 << hdmah->ChannelIndex);
  hdmah->DmahBaseAddress->BTCICR  = (DMAH_BTCICR_CIF_0 << hdmah->ChannelIndex);
  hdmah->DmahBaseAddress->HBTCICR = (DMAH_HBTCICR_CIF_0 << hdmah->ChannelIndex);
  hdmah->DmahBaseAddress->STICR   = (DMAH_STICR_CIF_0 << hdmah->ChannelIndex);
  hdmah->DmahBaseAddress->DTICR   = (DMAH_DTICR_CIF_0 << hdmah->ChannelIndex);
  hdmah->DmahBaseAddress->ERRICR  = (DMAH_ERRICR_CIF_0 << hdmah->ChannelIndex);
  
  if (hdmah->Init.Mode != DMAH_DMAFC_LLI)
  {
    if (hdmah->Init.Mode == DMAH_DMAFC_CIRCULAR)
    {
      MODIFY_REG(hdmah->Instance->CCRH, DMAH_CCRH_BSIZE, DataLength); /* Set block length */
    }
    else if (hdmah->Init.Mode == DMAH_DMAFC_NORMAL)
    {
      /* Transferred in 1 single block */
      if (DataLength <= hdmah->Init.BlockMaxLen)
      {
        CLEAR_BIT(hdmah->Instance->CCFGRL, (DMAH_CCFGRL_DRELOAD | DMAH_CCFGRL_SRELOAD));
        
        MODIFY_REG(hdmah->Instance->CCRH, DMAH_CCRH_BSIZE, DataLength); /* Set block length */
        hdmah->BlockNum = 1;  /* Number of blocks to be transfered */
        hdmah->RemainLen = 0; /* Length remaining to be transfered (not enough for one block length) */
      }
      /* Transferred in 2 single blocks */
      else if (DataLength < (hdmah->Init.BlockMaxLen * 2))
      {
        CLEAR_BIT(hdmah->Instance->CCFGRL, (DMAH_CCFGRL_DRELOAD | DMAH_CCFGRL_SRELOAD));
        
        MODIFY_REG(hdmah->Instance->CCRH, DMAH_CCRH_BSIZE, hdmah->Init.BlockMaxLen); /* Set block length */
        hdmah->BlockNum = 1;                                    /* Number of blocks to be transfered */
        hdmah->RemainLen = DataLength % hdmah->Init.BlockMaxLen;  /* Length remaining to be transfered (not enough for one block length) */
      }
      else
      {
        /* If the source address increment and the destination address increment are not fixed,
              the transfer is carried out according to multiple single blocks. */
        if ((hdmah->Init.SrcInc != DMAH_SRC_ADDR_FIX) && (hdmah->Init.DstInc != DMAH_DST_ADDR_FIX))
        {
          CLEAR_BIT(hdmah->Instance->CCFGRL, (DMAH_CCFGRL_DRELOAD | DMAH_CCFGRL_SRELOAD));
        }
        /*  Transferred in multiple blocks  */
        else
        {
          if (hdmah->Init.SrcInc != DMAH_SRC_ADDR_FIX)
          {
            /* Address increment is not fixed, address configuration is continuous */
            CLEAR_BIT(hdmah->Instance->CCFGRL, DMAH_CCFGRL_SRELOAD);
          }
          else
          {
            /* Address increment is fixed, address configuration is reloaded */
            SET_BIT(hdmah->Instance->CCFGRL, DMAH_CCFGRL_SRELOAD);
          }
          
          if (hdmah->Init.DstInc != DMAH_DST_ADDR_FIX)
          {
            /* Address increment is not fixed, address configuration is continuous */
            CLEAR_BIT(hdmah->Instance->CCFGRL, DMAH_CCFGRL_DRELOAD);
          }
          else
          {
            /* Address increment is fixed, address configuration is reloaded */
            SET_BIT(hdmah->Instance->CCFGRL, DMAH_CCFGRL_DRELOAD);
          }
        }
        
        
        MODIFY_REG(hdmah->Instance->CCRH, DMAH_CCRH_BSIZE, hdmah->Init.BlockMaxLen); /* Set block length */
        hdmah->BlockNum = DataLength / hdmah->Init.BlockMaxLen;   /* Number of blocks to be transfered */
        hdmah->RemainLen = DataLength % hdmah->Init.BlockMaxLen;  /* Length remaining to be transfered (not enough for one block length) */
      }
    }
    
    /* Configure DMAH Channel source and destination address */
    hdmah->Instance->CSAR = SrcAddress;
    hdmah->Instance->CDAR = DstAddress;
  }
  else
  {
    /* In LLI mode, CCRLx.LLPSEN and CCRLx.LLPDEN are not 0 at the same time, 
    and address configuration is required for addresses that do not load linked 
    list information (LLPSEN or LLPDEN is 0). */
    if (hdmah->Init.SrcLLPEn == 0)
    {
      hdmah->Instance->CSAR = SrcAddress;
    }
    
    if (hdmah->Init.DstLLPEn == 0)
    {
      hdmah->Instance->CDAR = DstAddress;
    }
  }
}

/**
  * @brief  Handle block transfer complete.
  * @param  hdmah:       pointer to a DMAH_HandleTypeDef structure that contains
  *                     the configuration information for the specified DMAH Channel.
  * @retval None
  */
static void DMAH_BlockTransferComplete(DMAH_HandleTypeDef *hdmah)
{
  uint32_t temp = 0;
  if (hdmah->Init.Mode == DMAH_DMAFC_NORMAL)
  {
    hdmah->BlockNum--;
    
    /* At least two blocks(block size: hdmah->Init.BlockMaxLen) need to be transferred */
    if (hdmah->BlockNum >= 1)
    {
      /* If the source address increment and the destination address increment are not fixed,
            the transfer is carried out according to multiple single blocks. */
      if ((hdmah->Init.SrcInc != DMAH_SRC_ADDR_FIX) && (hdmah->Init.DstInc != DMAH_DST_ADDR_FIX))
      {
          /* Clear DMAH transfer complete flag */
          hdmah->DmahBaseAddress->TCICR   = (DMAH_TCICR_CIF_0 << hdmah->ChannelIndex);
          
          /*  Clear DMAH block transfer complete flag  */
          hdmah->DmahBaseAddress->BTCICR    = (DMAH_BTCICR_CIF_0 << hdmah->ChannelIndex);
          
          if(hdmah->XferBlockCpltCallback != NULL)  
          {
            /* DMAH block transfer complete callback */
            hdmah->XferBlockCpltCallback(hdmah);
          }
          
          SET_BIT(hdmah->DmahBaseAddress->CER, ((DMAH_CER_CENWE_0 | DMAH_CER_CEN_0) << hdmah->ChannelIndex)); /* Enable CHANNEL */
          return;
      }
      else
      {
        if (hdmah->BlockNum == 1)
        {
          /*  The next block is the last block of the multiblock transfer,so disable automatic reload of
              source address and destination address. */
          CLEAR_BIT(hdmah->Instance->CCFGRL, (DMAH_CCFGRL_SRELOAD | DMAH_CCFGRL_DRELOAD));
        }
      }
    }
    
    if ((hdmah->BlockNum == 0) && (hdmah->RemainLen != 0))
    {
      /* Clear DMAH transfer complete flag */
      hdmah->DmahBaseAddress->TCICR   = (DMAH_TCICR_CIF_0 << hdmah->ChannelIndex);
      
      /*  Clear DMAH block transfer complete flag  */
      hdmah->DmahBaseAddress->BTCICR    = (DMAH_BTCICR_CIF_0 << hdmah->ChannelIndex);
      
      if(hdmah->XferBlockCpltCallback != NULL)  
      {
        /* DMAH block transfer complete callback */
        hdmah->XferBlockCpltCallback(hdmah);
      }
      
      /* Adjust the block length to the remaining length and transfer as a single block */
      temp =  hdmah->RemainLen;
      MODIFY_REG(hdmah->Instance->CCRH, DMAH_CCRH_BSIZE, temp); /* Set block length */
      hdmah->BlockNum = 1;  /* Number of blocks to be transfered */
      hdmah->RemainLen = 0; /* Length remaining to be transfered */
      SET_BIT(hdmah->DmahBaseAddress->CER, ((DMAH_CER_CENWE_0 | DMAH_CER_CEN_0) << hdmah->ChannelIndex)); /* Enable CHANNEL */
      return;
    }
    
    if ((hdmah->BlockNum == 0) && (hdmah->RemainLen == 0))
    {
      /* Data transfer complete, final processing at DMAH transfer completion interrupt */
      SET_BIT(hdmah->DmahBaseAddress->TCIMR, ((DMAH_TCIMR_IMWE_0 | DMAH_TCIMR_IM_0) << hdmah->ChannelIndex));
    }
  }
  
  /*  Clear DMAH block transfer complete flag  */
  if(hdmah->XferBlockCpltCallback != NULL)  
  {
    /* DMAH block transfer complete callback */
    hdmah->XferBlockCpltCallback(hdmah);
  }
  
  hdmah->DmahBaseAddress->BTCICR    = (DMAH_BTCICR_CIF_0 << hdmah->ChannelIndex);
}


/**
  * @}
  */

#endif /* HAL_DMAH_MODULE_ENABLED */
/**
  * @}
  */

/**
  * @}
  */

/************************ (C) COPYRIGHT Puya *****END OF FILE******************/
