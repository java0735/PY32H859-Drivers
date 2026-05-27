/**
  ******************************************************************************
  * @file    py32h859_hal_dmax.c
  * @author  MCU Application Team
  * @brief   DMAX HAL module driver.
  *         This file provides firmware functions to manage the following
  *         functionalities of the Direct Memory Access (DMAX) peripheral:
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

/** @defgroup DMAX DMAX
  * @brief DMAX HAL module driver
  * @{
  */

#ifdef HAL_DMAX_MODULE_ENABLED

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/** @addtogroup DMAX_Private_Define DMAX Private Define
  * @{
  */
#define DMAX_ABORT_TIMEOUT     2000U                 /* DMAX abort timeout */
#define DMAX_CH_ERR_IF_MASK    0xF7FE0U              /* Channel error interrupt flag mask */
#define DMAX_CH_ERR_IE_MASK    DMAX_CH_ERR_IF_MASK   /* Channel error interrupt enable mask */
#define DMAX_COM_ERR_IF_MASK   0x107                 /* Commen error interrupt flag mask */
#define DMAX_COM_ERR_IE_MASK   DMAX_COM_ERR_IF_MASK  /* Commen error interrupt enable mask */
/**
  * @}
  */
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
/** @defgroup DMAX_Private_Functions DMAX Private Functions
  * @{
  */
static void DMAX_SetConfig(DMAX_HandleTypeDef *hdmax, uint32_t SrcAddress, uint32_t DstAddress, uint32_t DataLength);
static void DMAX_BlockTransferComplete(DMAX_HandleTypeDef *hdmax);
/**
  * @}
  */
/* Exported functions ---------------------------------------------------------*/

/** @defgroup DMAX_Exported_Functions DMAX Exported Functions
  * @{
  */

/** @defgroup DMAX_Exported_Functions_Group1 Initialization and de-initialization functions
  *  @brief   Initialization and de-initialization functions 
  *
@verbatim
 ===============================================================================
             ##### Initialization and de-initialization functions  #####
 ===============================================================================
    [..]
    This section provides functions allowing to initialize the DMAX Channel source
    and destination addresses, incrementation and data sizes, transfer direction, 
    transfer type, Channel priority value.
    [..]
    The HAL_DMAX_Init() function follows the DMAX configuration procedures as described in
    reference manual.  

@endverbatim
  * @{
  */

HAL_StatusTypeDef HAL_DMAX_Init(DMAX_HandleTypeDef *hdmax)
{
  /* Check the DMAX handle allocation */
  if(hdmax == NULL)
  {
    return HAL_ERROR;
  }
  
  /* Check the parameters */
  assert_param(IS_DMAX_ALL_INSTANCE(hdmax->Instance));
  assert_param(IS_DMAX_MODE(hdmax->Init.Mode));
  assert_param(IS_DMAX_PRIORITY(hdmax->Init.Priority));
  
  hdmax->ChannelIndex = (((uint32_t)hdmax->Instance - (uint32_t)DMAX_Channel1) / ((uint32_t)DMAX_Channel2 - (uint32_t)DMAX_Channel1));
  hdmax->DmaxBaseAddress = DMAX;

  
  /* Change DMAX peripheral state */
  hdmax->State = HAL_DMAX_STATE_BUSY;
  
  if (hdmax->Init.Mode != DMAX_DMAFC_LLI)
  {
    /* Check the parameters */
    assert_param(IS_DMAX_DIRECTION(hdmax->Init.Direction));
    assert_param(IS_DMAX_SRC_WIDTH(hdmax->Init.SrcWidth));
    assert_param(IS_DMAX_DST_WIDTH(hdmax->Init.DstWidth));
    assert_param(IS_DMAX_SRC_INC(hdmax->Init.SrcInc));
    assert_param(IS_DMAX_DST_INC(hdmax->Init.DstInc));
    assert_param(IS_DMAX_BLOCK_MAX_LEN(hdmax->Init.BlockMaxLen));
    
    /* configuration DMAX_CCRLx register */
    MODIFY_REG(hdmax->Instance->CCRL, (DMAX_CCRL_SINC | DMAX_CCRL_DINC | DMAX_CCRL_SWID | DMAX_CCRL_DWID), \
                                         (hdmax->Init.SrcInc | hdmax->Init.DstInc | hdmax->Init.SrcWidth | hdmax->Init.DstWidth));
    
    /* configuration DMAX_CCFGRHx register */
    MODIFY_REG(hdmax->Instance->CCFGRH, (DMAX_CCFGRH_TTFF | DMAX_CCFGRH_PRIOR), (hdmax->Init.Direction | hdmax->Init.Priority));
    
    if (hdmax->Init.Mode == DMAX_DMAFC_CIRCULAR)
    {
      assert_param(IS_DMAX_SRC_BLK_TYPE(hdmax->Init.SrcBlkType));
      assert_param(IS_DMAX_DST_BLK_TYPE(hdmax->Init.DstBlkType));
      
      MODIFY_REG(hdmax->Instance->CCFGRL, (DMAX_CCFGRL_SBTYP | DMAX_CCFGRL_DBTYP), \
                                        (hdmax->Init.SrcBlkType | hdmax->Init.DstBlkType));
    }
    
    /* Configure burst transaction length and handshake */
    if ((hdmax->Init.Direction == DMAX_PER_TO_PER_DMAFC) || (hdmax->Init.Direction == DMAX_PER_TO_PER_SPERFC) || (hdmax->Init.Direction == DMAX_PER_TO_PER_DPERFC))
    {
      /* Check the parameters */
      assert_param(IS_DMAX_SRC_BURST_LEN(hdmax->Init.SrcBurstLen));
      assert_param(IS_DMAX_DST_BURST_LEN(hdmax->Init.DstBurstLen));
      
      assert_param(IS_DMAX_SRC_HS(hdmax->Init.SrcHandshakeType));
      assert_param(IS_DMAX_DST_HS(hdmax->Init.DstHandshakeType));
      
      MODIFY_REG(hdmax->Instance->CCRL, (DMAX_CCRL_SMSIZE | DMAX_CCRL_DMSIZE), (hdmax->Init.SrcBurstLen | hdmax->Init.DstBurstLen));
      
      MODIFY_REG(hdmax->Instance->CCFGRH, (DMAX_CCFGRH_SHSSEL | DMAX_CCFGRH_DHSSEL), \
                                        (hdmax->Init.SrcHandshakeType | hdmax->Init.DstHandshakeType));
    }
    else if ((hdmax->Init.Direction == DMAX_PER_TO_MEM_DMAFC) || (hdmax->Init.Direction == DMAX_PER_TO_MEM_PERFC))
    {
      /* Check the parameters */
      assert_param(IS_DMAX_SRC_BURST_LEN(hdmax->Init.SrcBurstLen));
      
      assert_param(IS_DMAX_SRC_HS(hdmax->Init.SrcHandshakeType));
      
      MODIFY_REG(hdmax->Instance->CCRL, DMAX_CCRL_SMSIZE, hdmax->Init.SrcBurstLen);
      
      MODIFY_REG(hdmax->Instance->CCFGRH, DMAX_CCFGRH_SHSSEL, hdmax->Init.SrcHandshakeType);
    }
    else if ((hdmax->Init.Direction == DMAX_MEM_TO_PER_DMAFC) || (hdmax->Init.Direction == DMAX_MEM_TO_PER_PERFC))
    {
      /* Check the parameters */
      assert_param(IS_DMAX_DST_BURST_LEN(hdmax->Init.DstBurstLen));
      
      assert_param(IS_DMAX_DST_HS(hdmax->Init.DstHandshakeType));
      
      MODIFY_REG(hdmax->Instance->CCRL, DMAX_CCRL_DMSIZE, hdmax->Init.DstBurstLen);
      
      MODIFY_REG(hdmax->Instance->CCFGRH, DMAX_CCFGRH_DHSSEL, hdmax->Init.DstHandshakeType);
    }
  }
  else
  {
    /* Check the parameters */
    assert_param(IS_DMAX_SRC_BLK_TYPE(hdmax->Init.SrcBlkType));
    assert_param(IS_DMAX_DST_BLK_TYPE(hdmax->Init.DstBlkType));
    
    /* Configure LLI mode */
    MODIFY_REG(hdmax->Instance->CLLPR, (DMAX_CLLPR_LOC | DMAX_CLLPR_LMS), \
                (((uint32_t)hdmax->Init.LLIPTR) | hdmax->Init.LMS));
    MODIFY_REG(hdmax->Instance->CCFGRL, (DMAX_CCFGRL_SBTYP | DMAX_CCFGRL_DBTYP), \
                                        (hdmax->Init.SrcBlkType | hdmax->Init.DstBlkType));
    
    /* configuration DMAX_CCFGRHx register */
    if (hdmax->Init.Direction == DMAX_PER_TO_PER_DMAFC)
    {
      /* Check the parameters */
      assert_param(IS_DMAX_SRC_HS(hdmax->Init.SrcHandshakeType));
      assert_param(IS_DMAX_DST_HS(hdmax->Init.DstHandshakeType));
      
      MODIFY_REG(hdmax->Instance->CCFGRH, (DMAX_CCFGRH_SHSSEL | DMAX_CCFGRH_DHSSEL), \
                                        (hdmax->Init.SrcHandshakeType | hdmax->Init.DstHandshakeType));
    }
    else if (hdmax->Init.Direction == DMAX_PER_TO_MEM_DMAFC)
    {
      /* Check the parameters */
      assert_param(IS_DMAX_SRC_HS(hdmax->Init.SrcHandshakeType));
      
      MODIFY_REG(hdmax->Instance->CCFGRH, DMAX_CCFGRH_SHSSEL, hdmax->Init.SrcHandshakeType);
    }
    else if (hdmax->Init.Direction == DMAX_MEM_TO_PER_DMAFC)
    {
      /* Check the parameters */
      assert_param(IS_DMAX_DST_HS(hdmax->Init.DstHandshakeType));
      
      MODIFY_REG(hdmax->Instance->CCFGRH, DMAX_CCFGRH_DHSSEL, hdmax->Init.DstHandshakeType);
    }
    
    MODIFY_REG(hdmax->Instance->CCFGRH, (DMAX_CCFGRH_TTFF | DMAX_CCFGRH_PRIOR), (hdmax->Init.Direction | hdmax->Init.Priority));
  }
  
  /* Initialise the error code */
  hdmax->ErrorCode = HAL_DMAX_ERROR_NONE;

  /* Initialize the DMAX state*/
  hdmax->State = HAL_DMAX_STATE_READY;
  /* Allocate lock resource and initialize it */
  hdmax->Lock = HAL_UNLOCKED;

  return HAL_OK;
}

/**
  * @brief  DeInitialize the DMAX peripheral.
  * @param  hdmax: pointer to a DMAX_HandleTypeDef structure that contains
  *               the configuration information for the specified DMAX Channel.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DMAX_DeInit(DMAX_HandleTypeDef *hdmax)
{
  /* Check the DMAX handle allocation */
  if(hdmax == NULL)
  {
    return HAL_ERROR;
  }
  
  /* Check the parameters */
  assert_param(IS_DMAX_ALL_INSTANCE(hdmax->Instance));
  
  hdmax->ChannelIndex = (((uint32_t)hdmax->Instance - (uint32_t)DMAX_Channel1) / ((uint32_t)DMAX_Channel2 - (uint32_t)DMAX_Channel1));
  hdmax->DmaxBaseAddress = DMAX;
  
  /* Disable the specified DMAX Channel */
  MODIFY_REG(hdmax->DmaxBaseAddress->CERL, ((DMAX_CERL_EN1 | DMAX_CERL_ENWE1) << hdmax->ChannelIndex), (DMAX_CERL_ENWE1 << hdmax->ChannelIndex));
  MODIFY_REG(hdmax->DmaxBaseAddress->CERL, ((DMAX_CERL_SUSP1 | DMAX_CERL_SUSPWE1) << hdmax->ChannelIndex), (DMAX_CERL_SUSPWE1 << hdmax->ChannelIndex));
  MODIFY_REG(hdmax->DmaxBaseAddress->CERH, ((DMAX_CERH_ABORT1 | DMAX_CERH_ABORTWE1) << hdmax->ChannelIndex), (DMAX_CERH_ABORTWE1 << hdmax->ChannelIndex));
  
  /* Reset register */
  /* Annotation code: Prevent affecting other channels */
  /* 
  hdmax->DmaxBaseAddress->COMICR = (DMAX_COMICR_CUDEIF | DMAX_COMICR_CRD2WOEIF | DMAX_COMICR_CWR2ROEIF | DMAX_COMICR_CDEIF);
  hdmax->DmaxBaseAddress->COMISER = 0xFFFFFFFF;
  hdmax->DmaxBaseAddress->COMIER  = 0xFFFFFFFF;
  hdmax->DmaxBaseAddress->RSTR    = 0x00000000U;
  hdmax->DmaxBaseAddress->LPCRL   = 0x0000000FU;
  hdmax->DmaxBaseAddress->LPCRH   = 0x00102040U; */
  hdmax->Instance->CCRL           = 0x00000A00U;
  hdmax->Instance->CCRH           = 0x00000000U;
  hdmax->Instance->CCFGRL         = 0x00000000U;
  hdmax->Instance->CCFGRH         = 0x0000001BU | (hdmax->ChannelIndex << DMAX_CCFGRH_PRIOR_Pos);
  hdmax->Instance->CSAR   = 0x00000000U;
  hdmax->Instance->CDAR   = 0x00000000U;
  hdmax->Instance->CBTSR  = 0x00000000U;
  hdmax->Instance->CLLPR  = 0x00000000U;
  hdmax->Instance->CSHSR  = 0x00000000U;
  hdmax->Instance->CSHDR  = 0x00000000U;
  hdmax->Instance->CBTRR  = 0x00000000U;
  hdmax->Instance->CISER   = 0xFFFFFFFF;
  hdmax->Instance->CIER   = 0xFFFFFFFF;
  hdmax->Instance->CICR   = 0xFFFFFFFF;
  
  /* Clean all callbacks */
  hdmax->XferCpltCallback = NULL;
  hdmax->XferBlockCpltCallback = NULL;
  hdmax->XferSrcTranCpltCallback = NULL;
  hdmax->XferDstTranCpltCallback = NULL;
  hdmax->XferErrorCallback = NULL;
  hdmax->XferAbortCallback = NULL;
  
  hdmax->XferDisableCallback = NULL;
  hdmax->XferSuspendCallback = NULL;
  hdmax->XferSrcSuspendCallback = NULL;
  hdmax->XferLockClearCallback = NULL;

  /* Reset the error code */
  hdmax->ErrorCode = HAL_DMAX_ERROR_NONE;

  /* Reset the DMAX state */
  hdmax->State = HAL_DMAX_STATE_RESET;

  /* Release Lock */
  __HAL_UNLOCK(hdmax);

  return HAL_OK;
}

/**
  * @}
  */

/** @defgroup DMAX_Exported_Functions_Group2 Input and Output operation functions
  *  @brief   Input and Output operation functions
  *
@verbatim
 ===============================================================================
                      #####  IO operation functions  #####
 ===============================================================================
    [..]  This section provides functions allowing to:
      (+) Configure the source, destination address and data length and Start DMAX transfer
      (+) Configure the source, destination address and data length and
          Start DMAX transfer with interrupt
      (+) Abort DMAX transfer
      (+) Poll for transfer complete
      (+) Handle DMAX interrupt request

@endverbatim
  * @{
  */

/**
  * @brief  Start the DMAX Transfer.
  * @param  hdmax: pointer to a DMAX_HandleTypeDef structure that contains
  *               the configuration information for the specified DMAX Channel.
  * @param  SrcAddress: The source memory Buffer address
  * @param  DstAddress: The destination memory Buffer address
  * @param  DataLength: The length of data to be transferred from source to destination
  * @note   In circular mode, the maximum circular transfer length does not exceed 4095.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DMAX_Start(DMAX_HandleTypeDef *hdmax, uint32_t SrcAddress, uint32_t DstAddress, uint32_t DataLength)
{
  HAL_StatusTypeDef status = HAL_OK;

  /* Process locked */
  __HAL_LOCK(hdmax);

  if(HAL_DMAX_STATE_READY == hdmax->State)
  {
    /* Change DMAX peripheral state */
    hdmax->State = HAL_DMAX_STATE_BUSY;
    hdmax->ErrorCode = HAL_DMAX_ERROR_NONE;
            
    /* Disable the specified DMAX Channel */
    MODIFY_REG(hdmax->DmaxBaseAddress->CERL, ((DMAX_CERL_EN1 | DMAX_CERL_ENWE1) << hdmax->ChannelIndex), (DMAX_CERL_ENWE1 << hdmax->ChannelIndex));
    
    /* Configure the source, destination address and the data length & clear flags*/
    DMAX_SetConfig(hdmax, SrcAddress, DstAddress, DataLength);
    
    /* DMAX transfer is not suspended and not aborted*/
    MODIFY_REG(hdmax->DmaxBaseAddress->CERL, ((DMAX_CERL_SUSP1 | DMAX_CERL_SUSPWE1) << hdmax->ChannelIndex), (DMAX_CERL_SUSPWE1 << hdmax->ChannelIndex));
    MODIFY_REG(hdmax->DmaxBaseAddress->CERH, ((DMAX_CERH_ABORT1 | DMAX_CERH_ABORTWE1) << hdmax->ChannelIndex), (DMAX_CERH_ABORTWE1 << hdmax->ChannelIndex));
    
    /* To set the flag bit, enable interrupt status */
    /* Annotation code: Prevent affecting other channels */
    /* CLEAR_BIT(hdmax->DmaxBaseAddress->COMIER, (DMAX_COMIER_DEIE | DMAX_COMIER_WR2ROEIE | DMAX_COMIER_RD2WOEIE | DMAX_COMIER_UDEIE)); */
    SET_BIT(hdmax->DmaxBaseAddress->COMISER, (DMAX_COMISER_DEISE | DMAX_COMISER_WR2ROEISE | DMAX_COMISER_RD2WOEISE | DMAX_COMISER_UDEISE));
    
    CLEAR_BIT(hdmax->Instance->CIER, (DMAX_CIER_TCIE | DMAX_CIER_STRANSCLTIE | DMAX_CIER_DTRANSCLTIE | DMAX_CIER_SDECEIE | \
                                    DMAX_CIER_DDECEIE | DMAX_CIER_SSLVEIE | DMAX_CIER_DSLVEIE | DMAX_CIER_LLIRDDECEIE | DMAX_CIER_LLIWRDECEIE | \
                                    DMAX_CIER_LLIRDSLVEIE | DMAX_CIER_LLIWRSLVEIE | DMAX_CIER_LLIINVAEIE | DMAX_CIER_MULBLKTYPEIE | DMAX_CIER_DECEIE | \
                                    DMAX_CIER_WR2ROEIE | DMAX_CIER_RD2RWOEIE | DMAX_CIER_WRONCHENEIE | DMAX_CIER_CLKCLRIE | DMAX_CIER_SSUSPIE | \
                                    DMAX_CIER_SUSPIE | DMAX_CIER_DISIE | DMAX_CIER_ABORTIE));
    SET_BIT(hdmax->Instance->CISER, (DMAX_CISER_BTCISE | DMAX_CISER_TCISE | DMAX_CISER_STRANSCLTISE | DMAX_CISER_DTRANSCLTISE | DMAX_CISER_SDECEISE | \
                                    DMAX_CISER_DDECEISE | DMAX_CISER_SSLVEISE | DMAX_CISER_DSLVEISE | DMAX_CISER_LLIRDDECEISE | DMAX_CISER_LLIWRDECEISE | \
                                    DMAX_CISER_LLIRDSLVEISE | DMAX_CISER_LLIWRSLVEISE | DMAX_CISER_LLIINVAEISE | DMAX_CISER_MULBLKTYPEISE | DMAX_CISER_DECEISE | \
                                    DMAX_CISER_WR2ROEISE | DMAX_CISER_RD2RWOEISE | DMAX_CISER_WRONCHENEISE | DMAX_CISER_CLKCLRISE | DMAX_CISER_SSUSPISE | \
                                    DMAX_CISER_SUSPISE | DMAX_CISER_DISISE | DMAX_CISER_ABORTISE));
    
    
    if (hdmax->Init.Mode == DMAX_DMAFC_NORMAL)
    {
      /* To enable block interrupt suspend, enable block interrupt */
      SET_BIT(hdmax->Instance->CIER, DMAX_CIER_BTCIE);
      SET_BIT(hdmax->Instance->CCRH, DMAX_CCRH_BTCIE);
      __HAL_DMAX_ENABLE_IT(hdmax);
    }
    else
    {
      /* To disable block interrupt suspend, disable block interrupt */
      CLEAR_BIT(hdmax->Instance->CIER, DMAX_CIER_BTCIE);
      CLEAR_BIT(hdmax->Instance->CCRH, DMAX_CCRH_BTCIE);
      /* Annotation code: Prevent affecting other channels */
      /* __HAL_DMAX_DISABLE_IT(hdmax); */
    }
    
    /* Enable the specified DMAX */
    __HAL_DMAX_ENABLE(hdmax);
    
    /* Enable the specified DMAX Channel */
    SET_BIT(hdmax->DmaxBaseAddress->CERL, ((DMAX_CERL_EN1 | DMAX_CERL_ENWE1) << hdmax->ChannelIndex));
  }
  else
  {
   /* Process Unlocked */
   __HAL_UNLOCK(hdmax);  
   status = HAL_BUSY;
  }  
  return status;
}


/**
  * @brief  Start the DMAX Transfer with interrupt enabled.
  * @param  hdmax: pointer to a DMAX_HandleTypeDef structure that contains
  *               the configuration information for the specified DMAX Channel.
  * @param  SrcAddress: The source memory Buffer address
  * @param  DstAddress: The destination memory Buffer address
  * @param  DataLength: The length of data to be transferred from source to destination
  * @note   In circular mode, the maximum circular transfer length does not exceed 4095.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DMAX_Start_IT(DMAX_HandleTypeDef *hdmax, uint32_t SrcAddress, uint32_t DstAddress, uint32_t DataLength)
{
  HAL_StatusTypeDef status = HAL_OK;

  /* Process locked */
  __HAL_LOCK(hdmax);
  
  if(HAL_DMAX_STATE_READY == hdmax->State)
  {
    /* Change DMAX peripheral state */
    hdmax->State = HAL_DMAX_STATE_BUSY;
    hdmax->ErrorCode = HAL_DMAX_ERROR_NONE;
    
    /* Disable the specified DMAX Channel */
    MODIFY_REG(hdmax->DmaxBaseAddress->CERL, ((DMAX_CERL_EN1 | DMAX_CERL_ENWE1) << hdmax->ChannelIndex), (DMAX_CERL_ENWE1 << hdmax->ChannelIndex));
    
    /* Configure the source, destination address and the data length & clear flags*/
    DMAX_SetConfig(hdmax, SrcAddress, DstAddress, DataLength);
    
    /* DMAX transfer is not suspended and not aborted*/
    MODIFY_REG(hdmax->DmaxBaseAddress->CERL, ((DMAX_CERL_SUSP1 | DMAX_CERL_SUSPWE1) << hdmax->ChannelIndex), (DMAX_CERL_SUSPWE1 << hdmax->ChannelIndex));
    MODIFY_REG(hdmax->DmaxBaseAddress->CERH, ((DMAX_CERH_ABORT1 | DMAX_CERH_ABORTWE1) << hdmax->ChannelIndex), (DMAX_CERH_ABORTWE1 << hdmax->ChannelIndex));
    
    /* Enable the interrupt */
    SET_BIT(hdmax->DmaxBaseAddress->COMIER, (DMAX_COMIER_DEIE | DMAX_COMIER_WR2ROEIE | DMAX_COMIER_RD2WOEIE | DMAX_COMIER_UDEIE));  //need ?????
    SET_BIT(hdmax->DmaxBaseAddress->COMISER, (DMAX_COMISER_DEISE | DMAX_COMISER_WR2ROEISE | DMAX_COMISER_RD2WOEISE | DMAX_COMISER_UDEISE));
    
    SET_BIT(hdmax->Instance->CIER, (DMAX_CIER_BTCIE | DMAX_CIER_TCIE | DMAX_CIER_SDECEIE | \
                                    DMAX_CIER_DDECEIE | DMAX_CIER_SSLVEIE | DMAX_CIER_DSLVEIE | DMAX_CIER_LLIRDDECEIE | DMAX_CIER_LLIWRDECEIE | \
                                    DMAX_CIER_LLIRDSLVEIE | DMAX_CIER_LLIWRSLVEIE | DMAX_CIER_LLIINVAEIE | DMAX_CIER_MULBLKTYPEIE | DMAX_CIER_DECEIE | \
                                    DMAX_CIER_WR2ROEIE | DMAX_CIER_RD2RWOEIE | DMAX_CIER_WRONCHENEIE | DMAX_CIER_CLKCLRIE | DMAX_CIER_SSUSPIE | \
                                    DMAX_CIER_SUSPIE | DMAX_CIER_DISIE | DMAX_CIER_ABORTIE));
    SET_BIT(hdmax->Instance->CISER, (DMAX_CISER_BTCISE | DMAX_CISER_TCISE | DMAX_CISER_STRANSCLTISE | DMAX_CISER_DTRANSCLTISE | DMAX_CISER_SDECEISE | \
                                    DMAX_CISER_DDECEISE | DMAX_CISER_SSLVEISE | DMAX_CISER_DSLVEISE | DMAX_CISER_LLIRDDECEISE | DMAX_CISER_LLIWRDECEISE | \
                                    DMAX_CISER_LLIRDSLVEISE | DMAX_CISER_LLIWRSLVEISE | DMAX_CISER_LLIINVAEISE | DMAX_CISER_MULBLKTYPEISE | DMAX_CISER_DECEISE | \
                                    DMAX_CISER_WR2ROEISE | DMAX_CISER_RD2RWOEISE | DMAX_CISER_WRONCHENEISE | DMAX_CISER_CLKCLRISE | DMAX_CISER_SSUSPISE | \
                                    DMAX_CISER_SUSPISE | DMAX_CISER_DISISE | DMAX_CISER_ABORTISE));
#ifdef HAL_DMAX_IT_TRANSACTION_ENABLED
   SET_BIT(hdmax->Instance->CIER, (DMAX_CIER_STRANSCLTIE | DMAX_CIER_DTRANSCLTIE));
#endif
                                    
    SET_BIT(hdmax->Instance->CCRH, DMAX_CCRH_BTCIE);
    
    __HAL_DMAX_ENABLE_IT(hdmax);
    
    /* Enable the specified DMAX */
    __HAL_DMAX_ENABLE(hdmax);
    
    /* Enable the specified DMAX Channel */
    SET_BIT(hdmax->DmaxBaseAddress->CERL, ((DMAX_CERL_EN1 | DMAX_CERL_ENWE1) << hdmax->ChannelIndex));
  }
  else
  {      
    /* Process Unlocked */
    __HAL_UNLOCK(hdmax); 

    /* Remain BUSY */
    status = HAL_BUSY;
  }    
  return status;
}

/**
  * @brief  Abort the DMAX Transfer.
  * @param  hdmax: pointer to a DMAX_HandleTypeDef structure that contains
  *               the configuration information for the specified DMAX Channel.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DMAX_Abort(DMAX_HandleTypeDef *hdmax)
{
  uint32_t tickstart;
  HAL_StatusTypeDef status = HAL_OK;
  
  if(hdmax->State != HAL_DMAX_STATE_BUSY)
  {
    /* no transfer ongoing */
    hdmax->ErrorCode = HAL_DMAX_ERROR_NO_XFER;
    
    /* Process Unlocked */
    __HAL_UNLOCK(hdmax);
    
    return HAL_ERROR;
  }
  else
  {
    /* DMAX transfer from the source is suspended */
    SET_BIT(hdmax->DmaxBaseAddress->CERL, ((DMAX_CERL_SUSP1 | DMAX_CERL_SUSPWE1) << hdmax->ChannelIndex));
    
    tickstart = HAL_GetTick();
    
    while(READ_BIT(hdmax->Instance->CISR, DMAX_CISR_SUSPIF) == RESET)
    {
      /* Timeout management */
      if ((HAL_GetTick() - tickstart) >=  DMAX_ABORT_TIMEOUT)
      {
        return HAL_ERROR;
      }
    }
    
    /* Disable DMAX IT */
    CLEAR_BIT(hdmax->Instance->CIER, (DMAX_CIER_BTCIE | DMAX_CIER_TCIE | DMAX_CIER_STRANSCLTIE | DMAX_CIER_DTRANSCLTIE | DMAX_CIER_SDECEIE | \
                                    DMAX_CIER_DDECEIE | DMAX_CIER_SSLVEIE | DMAX_CIER_DSLVEIE | DMAX_CIER_LLIRDDECEIE | DMAX_CIER_LLIWRDECEIE | \
                                    DMAX_CIER_LLIRDSLVEIE | DMAX_CIER_LLIWRSLVEIE | DMAX_CIER_LLIINVAEIE | DMAX_CIER_MULBLKTYPEIE | DMAX_CIER_DECEIE | \
                                    DMAX_CIER_WR2ROEIE | DMAX_CIER_RD2RWOEIE | DMAX_CIER_WRONCHENEIE | DMAX_CIER_CLKCLRIE | DMAX_CIER_SSUSPIE | \
                                    DMAX_CIER_SUSPIE | DMAX_CIER_DISIE | DMAX_CIER_ABORTIE));
    CLEAR_BIT(hdmax->Instance->CISER, (DMAX_CISER_BTCISE | DMAX_CISER_TCISE | DMAX_CISER_STRANSCLTISE | DMAX_CISER_DTRANSCLTISE | DMAX_CISER_SDECEISE | \
                                    DMAX_CISER_DDECEISE | DMAX_CISER_SSLVEISE | DMAX_CISER_DSLVEISE | DMAX_CISER_LLIRDDECEISE | DMAX_CISER_LLIWRDECEISE | \
                                    DMAX_CISER_LLIRDSLVEISE | DMAX_CISER_LLIWRSLVEISE | DMAX_CISER_LLIINVAEISE | DMAX_CISER_MULBLKTYPEISE | DMAX_CISER_DECEISE | \
                                    DMAX_CISER_WR2ROEISE | DMAX_CISER_RD2RWOEISE | DMAX_CISER_WRONCHENEISE | DMAX_CISER_CLKCLRISE | DMAX_CISER_SSUSPISE | \
                                    DMAX_CISER_SUSPISE | DMAX_CISER_DISISE | DMAX_CISER_ABORTISE));
    
    CLEAR_BIT(hdmax->Instance->CCRH, DMAX_CCRH_BTCIE);
      
    /* Disable the channel */
    MODIFY_REG(hdmax->DmaxBaseAddress->CERL, ((DMAX_CERL_EN1 | DMAX_CERL_ENWE1) << hdmax->ChannelIndex), (DMAX_CERL_ENWE1 << hdmax->ChannelIndex));
      
    /* Clear all flags */
    hdmax->Instance->CICR = (DMAX_CICR_CBTCIF | DMAX_CICR_CTCIF | DMAX_CICR_CSTRANSCLTIF | DMAX_CICR_CDTRANSCLTIF | DMAX_CICR_CSDECEIF | \
                                    DMAX_CICR_CDDECEIF | DMAX_CICR_CSSLVEIF | DMAX_CICR_CDSLVEIF | DMAX_CICR_CLLIRDDECEIF | DMAX_CICR_CLLIWRDECEIF | \
                                    DMAX_CICR_CLLIRDSLVEIF | DMAX_CICR_CLLIWRSLVEIF | DMAX_CICR_CLLIINVAEIF | DMAX_CICR_CMULBLKTYPEIF | DMAX_CICR_CDECEIF | \
                                    DMAX_CICR_CWR2ROEIF | DMAX_CICR_CRD2RWOEIF | DMAX_CICR_CWRONCHENEIF | DMAX_CICR_CCLKCLRIF | DMAX_CICR_CSSUSPIF | \
                                    DMAX_CICR_CSUSPIF | DMAX_CICR_CDISIF | DMAX_CICR_CABORTIF);
  }
  /* Change the DMAX state */
  hdmax->State = HAL_DMAX_STATE_READY;

  /* Process Unlocked */
  __HAL_UNLOCK(hdmax);      
  
  return status; 
}

/**
  * @brief  Aborts the DMAX Transfer in Interrupt mode.
  * @param  hdmax  : pointer to a DMAX_HandleTypeDef structure that contains
  *                 the configuration information for the specified DMAX Channel.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DMAX_Abort_IT(DMAX_HandleTypeDef *hdmax)
{
  uint32_t tickstart;
  HAL_StatusTypeDef status = HAL_OK;
  
  if(HAL_DMAX_STATE_BUSY != hdmax->State)
  {
    /* no transfer ongoing */
    hdmax->ErrorCode = HAL_DMAX_ERROR_NO_XFER;
        
    status = HAL_ERROR;
  }
  else
  { 
    /* DMAX transfer from the source is suspended */
    SET_BIT(hdmax->DmaxBaseAddress->CERL, ((DMAX_CERL_SUSP1 | DMAX_CERL_SUSPWE1) << hdmax->ChannelIndex));
    
    tickstart = HAL_GetTick();
    
    while(READ_BIT(hdmax->Instance->CISR, DMAX_CISR_SUSPIF) == RESET)
    {
      /* Timeout management */
      if ((HAL_GetTick() - tickstart) >=  DMAX_ABORT_TIMEOUT)
      {
        return HAL_ERROR;
      }
    }
    
    /* Disable DMAX IT */
    CLEAR_BIT(hdmax->Instance->CIER, (DMAX_CIER_BTCIE | DMAX_CIER_TCIE | DMAX_CIER_STRANSCLTIE | DMAX_CIER_DTRANSCLTIE | DMAX_CIER_SDECEIE | \
                                    DMAX_CIER_DDECEIE | DMAX_CIER_SSLVEIE | DMAX_CIER_DSLVEIE | DMAX_CIER_LLIRDDECEIE | DMAX_CIER_LLIWRDECEIE | \
                                    DMAX_CIER_LLIRDSLVEIE | DMAX_CIER_LLIWRSLVEIE | DMAX_CIER_LLIINVAEIE | DMAX_CIER_MULBLKTYPEIE | DMAX_CIER_DECEIE | \
                                    DMAX_CIER_WR2ROEIE | DMAX_CIER_RD2RWOEIE | DMAX_CIER_WRONCHENEIE | DMAX_CIER_CLKCLRIE | DMAX_CIER_SSUSPIE | \
                                    DMAX_CIER_SUSPIE | DMAX_CIER_DISIE | DMAX_CIER_ABORTIE));
    CLEAR_BIT(hdmax->Instance->CISER, (DMAX_CISER_BTCISE | DMAX_CISER_TCISE | DMAX_CISER_STRANSCLTISE | DMAX_CISER_DTRANSCLTISE | DMAX_CISER_SDECEISE | \
                                    DMAX_CISER_DDECEISE | DMAX_CISER_SSLVEISE | DMAX_CISER_DSLVEISE | DMAX_CISER_LLIRDDECEISE | DMAX_CISER_LLIWRDECEISE | \
                                    DMAX_CISER_LLIRDSLVEISE | DMAX_CISER_LLIWRSLVEISE | DMAX_CISER_LLIINVAEISE | DMAX_CISER_MULBLKTYPEISE | DMAX_CISER_DECEISE | \
                                    DMAX_CISER_WR2ROEISE | DMAX_CISER_RD2RWOEISE | DMAX_CISER_WRONCHENEISE | DMAX_CISER_CLKCLRISE | DMAX_CISER_SSUSPISE | \
                                    DMAX_CISER_SUSPISE | DMAX_CISER_DISISE | DMAX_CISER_ABORTISE));
    
    CLEAR_BIT(hdmax->Instance->CCRH, DMAX_CCRH_BTCIE);

    /* Disable the channel */
    MODIFY_REG(hdmax->DmaxBaseAddress->CERL, ((DMAX_CERL_EN1 | DMAX_CERL_ENWE1) << hdmax->ChannelIndex), (DMAX_CERL_ENWE1 << hdmax->ChannelIndex));

    /* Clear all flags */
    hdmax->Instance->CICR = (DMAX_CICR_CBTCIF | DMAX_CICR_CTCIF | DMAX_CICR_CSTRANSCLTIF | DMAX_CICR_CDTRANSCLTIF | DMAX_CICR_CSDECEIF | \
                                    DMAX_CICR_CDDECEIF | DMAX_CICR_CSSLVEIF | DMAX_CICR_CDSLVEIF | DMAX_CICR_CLLIRDDECEIF | DMAX_CICR_CLLIWRDECEIF | \
                                    DMAX_CICR_CLLIRDSLVEIF | DMAX_CICR_CLLIWRSLVEIF | DMAX_CICR_CLLIINVAEIF | DMAX_CICR_CMULBLKTYPEIF | DMAX_CICR_CDECEIF | \
                                    DMAX_CICR_CWR2ROEIF | DMAX_CICR_CRD2RWOEIF | DMAX_CICR_CWRONCHENEIF | DMAX_CICR_CCLKCLRIF | DMAX_CICR_CSSUSPIF | \
                                    DMAX_CICR_CSUSPIF | DMAX_CICR_CDISIF | DMAX_CICR_CABORTIF);

    /* Change the DMAX state */
    hdmax->State = HAL_DMAX_STATE_READY;

    /* Process Unlocked */
    __HAL_UNLOCK(hdmax);

    /* Call User Abort callback */
    if(hdmax->XferAbortCallback != NULL)
    {
      hdmax->XferAbortCallback(hdmax);
    } 
  }
  return status;
}

/**
  * @brief  Polling for transfer complete.
  * @param  hdmax:    pointer to a DMAX_HandleTypeDef structure that contains
  *                  the configuration information for the specified DMAX Channel.
  * @param  CompleteLevel: Specifies the DMAX level complete.
  * @param  Timeout:       Timeout duration.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DMAX_PollForTransfer(DMAX_HandleTypeDef *hdmax, uint32_t CompleteLevel, uint32_t Timeout)
{
  uint32_t error = 0;
  __IO uint32_t *statusReg = NULL;
  uint32_t temp = 0;
  uint32_t tickstart = 0U;

  if(HAL_DMAX_STATE_BUSY != hdmax->State)
  {
    /* no transfer ongoing */
    hdmax->ErrorCode = HAL_DMAX_ERROR_NO_XFER;
    __HAL_UNLOCK(hdmax);
    return HAL_ERROR;
  }
  
  /* Polling mode not supported in circular mode */
  if (hdmax->Init.Mode == DMAX_DMAFC_CIRCULAR)
  {
    hdmax->ErrorCode = HAL_DMAX_ERROR_NOT_SUPPORTED;
    return HAL_ERROR;
  }

  /* Get the level transfer complete flag */
  if(CompleteLevel == HAL_DMAX_FULL_TRANSFER)
  {
    statusReg = &(hdmax->Instance->CISR);
    
    /* Transfer Complete flag */
    temp = DMAX_CISR_TCIF;
  }
  else
  {
    
  }
  
  /* Get tick */
  tickstart = HAL_GetTick();
  
  while(((*statusReg) & temp) == RESET)
  {
    if((CompleteLevel == HAL_DMAX_FULL_TRANSFER) && (hdmax->Init.Mode == DMAX_DMAFC_NORMAL))
    {
      if ((hdmax->Instance->CISR & DMAX_CISR_BTCIF) != RESET)
      {
        /* Block transfer completion processing*/
        DMAX_BlockTransferComplete(hdmax);
      }
    }
    
    if (((hdmax->Instance->CISR & DMAX_CH_ERR_IF_MASK) != RESET) || ((hdmax->DmaxBaseAddress->COMISR & DMAX_COM_ERR_IF_MASK) != RESET))
    {
      if((hdmax->Instance->CISR & DMAX_CISR_WRONCHENEIF) != RESET)
      {
        error |= HAL_DMAX_ERROR_CH_WRONCHENE;
        hdmax->Instance->CICR = DMAX_CICR_CWRONCHENEIF;
      }
      
      if((hdmax->Instance->CISR & DMAX_CISR_RD2RWOEIF) != RESET)
      {
        error |= HAL_DMAX_ERROR_CH_RD2RWOE;
        hdmax->Instance->CICR = DMAX_CICR_CRD2RWOEIF;
      }
      
      if((hdmax->Instance->CISR & DMAX_CISR_WR2ROEIF) != RESET)
      {
        error |= HAL_DMAX_ERROR_CH_WR2ROE;
        hdmax->Instance->CICR = DMAX_CICR_CWR2ROEIF;
      }
      
      if((hdmax->Instance->CISR & DMAX_CISR_DECEIF) != RESET)
      {
        error |= HAL_DMAX_ERROR_CH_DECE;
        hdmax->Instance->CICR = DMAX_CICR_CDECEIF;
      }
      
      if((hdmax->Instance->CISR & DMAX_CISR_MULBLKTYPEIF) != RESET)
      {
        error |= HAL_DMAX_ERROR_CH_MULBLKTYPE;
        hdmax->Instance->CICR = DMAX_CICR_CMULBLKTYPEIF;
      }
      
      if((hdmax->Instance->CISR & DMAX_CISR_LLIINVAEIF) != RESET)
      {
        error |= HAL_DMAX_ERROR_CH_LLIINVAE;
        hdmax->Instance->CICR = DMAX_CICR_CLLIINVAEIF;
      }
      
      if((hdmax->Instance->CISR & DMAX_CISR_LLIWRSLVEIF) != RESET)
      {
        error |= HAL_DMAX_ERROR_CH_LLIWRSLVE;
        hdmax->Instance->CICR = DMAX_CICR_CLLIWRSLVEIF;
      }
      
      if((hdmax->Instance->CISR & DMAX_CISR_LLIRDSLVEIF) != RESET)
      {
        error |= HAL_DMAX_ERROR_CH_LLIRDSLVE;
        hdmax->Instance->CICR = DMAX_CICR_CLLIRDSLVEIF;
      }
      
      if((hdmax->Instance->CISR & DMAX_CISR_LLIWRDECEIF) != RESET)
      {
        error |= HAL_DMAX_ERROR_CH_LLIWRDECE;
        hdmax->Instance->CICR = DMAX_CICR_CLLIWRDECEIF;
      }
      
      if((hdmax->Instance->CISR & DMAX_CISR_LLIRDDECEIF) != RESET)
      {
        error |= HAL_DMAX_ERROR_CH_LLIRDDECE;
        hdmax->Instance->CICR = DMAX_CICR_CLLIRDDECEIF;
      }
      
      if((hdmax->Instance->CISR & DMAX_CISR_DSLVEIF) != RESET)
      {
        error |= HAL_DMAX_ERROR_CH_DSLVE;
        hdmax->Instance->CICR = DMAX_CICR_CDSLVEIF;
      }
      
      if((hdmax->Instance->CISR & DMAX_CISR_SSLVEIF) != RESET)
      {
        error |= HAL_DMAX_ERROR_CH_SSLVE;
        hdmax->Instance->CICR = DMAX_CICR_CSSLVEIF;
      }
      
      if((hdmax->Instance->CISR & DMAX_CISR_DDECEIF) != RESET)
      {
        error |= HAL_DMAX_ERROR_CH_DDECE;
        hdmax->Instance->CICR = DMAX_CICR_CDDECEIF;
      }
      
      if((hdmax->Instance->CISR & DMAX_CISR_SDECEIF) != RESET)
      {
        error |= HAL_DMAX_ERROR_CH_SDECE;
        hdmax->Instance->CICR = DMAX_CICR_CSDECEIF;
      }
      
      if((hdmax->DmaxBaseAddress->COMISR & DMAX_COMISR_UDEIF) != RESET)
      {
        error |= HAL_DMAX_ERROR_COM_UDE;
        hdmax->DmaxBaseAddress->COMICR = DMAX_COMICR_CUDEIF;
      }
      
      if((hdmax->DmaxBaseAddress->COMISR & DMAX_COMISR_RD2WOEIF) != RESET)
      {
        error |= HAL_DMAX_ERROR_COM_RD2WOE;
        hdmax->DmaxBaseAddress->COMICR = DMAX_COMICR_CRD2WOEIF;
      }
      
      if((hdmax->DmaxBaseAddress->COMISR & DMAX_COMISR_WR2ROEIF) != RESET)
      {
        error |= HAL_DMAX_ERROR_COM_WR2ROE;
        hdmax->DmaxBaseAddress->COMICR = DMAX_COMICR_CWR2ROEIF;
      }
      
      if((hdmax->DmaxBaseAddress->COMISR & DMAX_COMISR_DEIF) != RESET)
      {
        error |= HAL_DMAX_ERROR_COM_DE;
        hdmax->DmaxBaseAddress->COMICR = DMAX_COMICR_CDEIF;
      }
      
      /* When a DMAX transfer error occurs */
      /* A hardware clear of its CH_EN bits is performed */
      /* Clear all flags */
      hdmax->Instance->CICR = (DMAX_CICR_CBTCIF | DMAX_CICR_CTCIF | DMAX_CICR_CSTRANSCLTIF | DMAX_CICR_CDTRANSCLTIF | DMAX_CICR_CSDECEIF | \
                                    DMAX_CICR_CCLKCLRIF | DMAX_CICR_CSSUSPIF | DMAX_CICR_CSUSPIF | DMAX_CICR_CDISIF | DMAX_CICR_CABORTIF);
      
      /* Update error code */
      SET_BIT(hdmax->ErrorCode, error);
      
      /* Change the DMAX state */
      hdmax->State= HAL_DMAX_STATE_READY;

      /* Process Unlocked */
      __HAL_UNLOCK(hdmax);

      return HAL_ERROR;
    }
    
    /* Check for the Timeout */
    if(Timeout != HAL_MAX_DELAY)
    {
      if((Timeout == 0U) || ((HAL_GetTick() - tickstart) > Timeout))
      {
        /* Update error code */
        SET_BIT(hdmax->ErrorCode, HAL_DMAX_ERROR_TIMEOUT);

        /* Change the DMAX state */
        hdmax->State = HAL_DMAX_STATE_READY;

        /* Process Unlocked */
        __HAL_UNLOCK(hdmax);

        return HAL_ERROR;
      }
    }
  }
  
  if(CompleteLevel == HAL_DMAX_FULL_TRANSFER)
  {
    /* To do not set the flag bit, disable interrupt */
    CLEAR_BIT(hdmax->Instance->CIER, (DMAX_CIER_BTCIE | DMAX_CIER_TCIE | DMAX_CIER_STRANSCLTIE | DMAX_CIER_DTRANSCLTIE | \
                                      DMAX_CIER_CLKCLRIE | DMAX_CIER_SSUSPIE | DMAX_CIER_SUSPIE | DMAX_CIER_DISIE | DMAX_CIER_ABORTIE));
    CLEAR_BIT(hdmax->Instance->CISER, (DMAX_CISER_BTCISE | DMAX_CISER_TCISE | DMAX_CISER_STRANSCLTISE | DMAX_CISER_DTRANSCLTISE | \
                                       DMAX_CISER_CLKCLRISE | DMAX_CISER_SSUSPISE | DMAX_CISER_SUSPISE | DMAX_CISER_DISISE | DMAX_CISER_ABORTISE));
    CLEAR_BIT(hdmax->Instance->CCRH, DMAX_CCRH_BTCIE);
    
    /* Clear the transfer complete flag */
    hdmax->Instance->CICR = DMAX_CICR_CTCIF;

    /* The selected Channelx CH_EN bit is cleared (DMAX is disabled and
    all transfers are complete) */
    hdmax->State = HAL_DMAX_STATE_READY;
  }
  else
  {
    
  }
  
  /* Process unlocked */
  __HAL_UNLOCK(hdmax);

  return HAL_OK;
}

/**
  * @brief  Handles DMAX interrupt request.
  * @param  hdmax: pointer to a DMAX_HandleTypeDef structure that contains
  *               the configuration information for the specified DMAX Channel.  
  * @retval None
  */
void HAL_DMAX_IRQHandler(DMAX_HandleTypeDef *hdmax)
{
  uint32_t error      = HAL_DMAX_ERROR_NONE;
  
  /* Source transaction completion interrupt management ******************************/
  if (((hdmax->Instance->CISR & DMAX_CISR_STRANSCLTIF) != RESET) && \
      ((hdmax->Instance->CIER & DMAX_CIER_STRANSCLTIE) != RESET))
  {
    /* Clear source transaction completion interrupt flag */
    hdmax->Instance->CICR = DMAX_CICR_CSTRANSCLTIF;
    
    if (hdmax->XferSrcTranCpltCallback != NULL)
    {
      /* DMAX source transaction complete callback */
      hdmax->XferSrcTranCpltCallback(hdmax);
    }
  }
  /* Destination transaction completion interrupt management ******************************/
  else if (((hdmax->Instance->CISR & DMAX_CISR_DTRANSCLTIF) != RESET) && \
      ((hdmax->Instance->CIER & DMAX_CIER_DTRANSCLTIE) != RESET))
  {
    /* Clear Destination transaction completion interrupt flag */
    hdmax->Instance->CICR = DMAX_CICR_CDTRANSCLTIF;
    
    if (hdmax->XferDstTranCpltCallback != NULL)
    {
      /* DMAX  destination  transaction complete callback */
      hdmax->XferDstTranCpltCallback(hdmax);
    }
  }
  /* Block transfer completion interrupt management ******************************/
  else if (((hdmax->Instance->CISR & DMAX_CISR_BTCIF) != RESET) && \
      ((hdmax->Instance->CIER & DMAX_CIER_BTCIE) != RESET))
  {
    DMAX_BlockTransferComplete(hdmax);
  }
  /* Transfer Complete Interrupt management ******************************/
  else if (((hdmax->Instance->CISR & DMAX_CISR_TCIF) != RESET) && \
      ((hdmax->Instance->CIER & DMAX_CIER_TCIE) != RESET))
  {
    if ((hdmax->BlockNum == 0) && (hdmax->RemainLen == 0))
    {
      /* Disable interrupts */
      CLEAR_BIT(hdmax->Instance->CIER, (DMAX_CIER_BTCIE | DMAX_CIER_TCIE | DMAX_CIER_STRANSCLTIE | DMAX_CIER_DTRANSCLTIE | DMAX_CIER_SDECEIE | \
                                      DMAX_CIER_DDECEIE | DMAX_CIER_SSLVEIE | DMAX_CIER_DSLVEIE | DMAX_CIER_LLIRDDECEIE | DMAX_CIER_LLIWRDECEIE | \
                                      DMAX_CIER_LLIRDSLVEIE | DMAX_CIER_LLIWRSLVEIE | DMAX_CIER_LLIINVAEIE | DMAX_CIER_MULBLKTYPEIE | DMAX_CIER_DECEIE | \
                                      DMAX_CIER_WR2ROEIE | DMAX_CIER_RD2RWOEIE | DMAX_CIER_WRONCHENEIE | DMAX_CIER_CLKCLRIE | DMAX_CIER_SSUSPIE | \
                                      DMAX_CIER_SUSPIE | DMAX_CIER_DISIE | DMAX_CIER_ABORTIE));
      CLEAR_BIT(hdmax->Instance->CISER, (DMAX_CISER_BTCISE | DMAX_CISER_TCISE | DMAX_CISER_STRANSCLTISE | DMAX_CISER_DTRANSCLTISE | DMAX_CISER_SDECEISE | \
                                      DMAX_CISER_DDECEISE | DMAX_CISER_SSLVEISE | DMAX_CISER_DSLVEISE | DMAX_CISER_LLIRDDECEISE | DMAX_CISER_LLIWRDECEISE | \
                                      DMAX_CISER_LLIRDSLVEISE | DMAX_CISER_LLIWRSLVEISE | DMAX_CISER_LLIINVAEISE | DMAX_CISER_MULBLKTYPEISE | DMAX_CISER_DECEISE | \
                                      DMAX_CISER_WR2ROEISE | DMAX_CISER_RD2RWOEISE | DMAX_CISER_WRONCHENEISE | DMAX_CISER_CLKCLRISE | DMAX_CISER_SSUSPISE | \
                                      DMAX_CISER_SUSPISE | DMAX_CISER_DISISE | DMAX_CISER_ABORTISE));
      
      CLEAR_BIT(hdmax->Instance->CCRH, DMAX_CCRH_BTCIE);
      
      /* Change the DMAX state */
      hdmax->State = HAL_DMAX_STATE_READY;
      
      /* Clear the transfer complete flag */
      hdmax->Instance->CICR = DMAX_CICR_CTCIF;
      
      /* Process Unlocked */
      __HAL_UNLOCK(hdmax);

      if(hdmax->XferCpltCallback != NULL)
      {
        /* Transfer complete callback */
        hdmax->XferCpltCallback(hdmax);
      }
    }
    else
    {
      /* Clear the transfer complete flag */
      hdmax->Instance->CICR = DMAX_CICR_CTCIF;
    }
#ifndef HAL_DMAX_IT_TRANSACTION_ENABLED
    hdmax->Instance->CICR = DMAX_CICR_CSTRANSCLTIF;
    hdmax->Instance->CICR = DMAX_CICR_CDTRANSCLTIF;
#endif
  }
  else if (((hdmax->Instance->CISR & DMAX_CISR_ABORTIF) != RESET) && \
      ((hdmax->Instance->CIER & DMAX_CIER_ABORTIE) != RESET))
  {
    hdmax->Instance->CICR = DMAX_CICR_CABORTIF;
    
    if (hdmax->XferAbortCallback != NULL)
    {
      hdmax->XferAbortCallback(hdmax);
    }
  }
  else if (((hdmax->Instance->CISR & DMAX_CISR_DISIF) != RESET) && \
      ((hdmax->Instance->CIER & DMAX_CIER_DISIE) != RESET))
  {
    hdmax->Instance->CICR = DMAX_CICR_CDISIF;
    
    if (hdmax->XferDisableCallback != NULL)
    {
      hdmax->XferDisableCallback(hdmax);
    }
  }
  else if (((hdmax->Instance->CISR & DMAX_CISR_SUSPIF) != RESET) && \
      ((hdmax->Instance->CIER & DMAX_CIER_SUSPIE) != RESET))
  {
    hdmax->Instance->CICR = DMAX_CICR_CSUSPIF;
    
    if (hdmax->XferSuspendCallback != NULL)
    {
      hdmax->XferSuspendCallback(hdmax);
    }
  }
  else if (((hdmax->Instance->CISR & DMAX_CISR_SSUSPIF) != RESET) && \
      ((hdmax->Instance->CIER & DMAX_CIER_SSUSPIE) != RESET))
  {
    hdmax->Instance->CICR = DMAX_CICR_CSSUSPIF;
    
    if (hdmax->XferSrcSuspendCallback != NULL)
    {
      hdmax->XferSrcSuspendCallback(hdmax);
    }
  }
  else if (((hdmax->Instance->CISR & DMAX_CISR_CLKCLRIF) != RESET) && \
      ((hdmax->Instance->CIER & DMAX_CIER_CLKCLRIE) != RESET))
  {
    hdmax->Instance->CICR = DMAX_CICR_CCLKCLRIF;
    
    if (hdmax->XferLockClearCallback != NULL)
    {
      hdmax->XferLockClearCallback(hdmax);
    }
  }
  /* Transfer Error Interrupt management ******************************/
  else if ((((hdmax->Instance->CISR & DMAX_CH_ERR_IF_MASK) != RESET) &&((hdmax->Instance->CIER &  DMAX_CH_ERR_IE_MASK) != RESET)) ||
           (((hdmax->DmaxBaseAddress->COMISR & DMAX_COM_ERR_IF_MASK) != RESET) &&((hdmax->DmaxBaseAddress->COMIER &  DMAX_COM_ERR_IE_MASK) != RESET)))
  {
    if(((hdmax->Instance->CISR & DMAX_CISR_WRONCHENEIF) != RESET) &&((hdmax->Instance->CIER &  DMAX_CIER_WRONCHENEIE) != RESET))
    {
      error |= HAL_DMAX_ERROR_CH_WRONCHENE;
      hdmax->Instance->CICR = DMAX_CICR_CWRONCHENEIF;
    }
    
    if(((hdmax->Instance->CISR & DMAX_CISR_RD2RWOEIF) != RESET) &&((hdmax->Instance->CIER &  DMAX_CIER_RD2RWOEIE) != RESET))
    {
      error |= HAL_DMAX_ERROR_CH_RD2RWOE;
      hdmax->Instance->CICR = DMAX_CICR_CRD2RWOEIF;
    }
    
    if(((hdmax->Instance->CISR & DMAX_CISR_WR2ROEIF) != RESET) &&((hdmax->Instance->CIER &  DMAX_CIER_WR2ROEIE) != RESET))
    {
      error |= HAL_DMAX_ERROR_CH_WR2ROE;
      hdmax->Instance->CICR = DMAX_CICR_CWR2ROEIF;
    }
    
    if(((hdmax->Instance->CISR & DMAX_CISR_DECEIF) != RESET) &&((hdmax->Instance->CIER &  DMAX_CIER_DECEIE) != RESET))
    {
      error |= HAL_DMAX_ERROR_CH_DECE;
      hdmax->Instance->CICR = DMAX_CICR_CDECEIF;
    }
    
    if(((hdmax->Instance->CISR & DMAX_CISR_MULBLKTYPEIF) != RESET) &&((hdmax->Instance->CIER &  DMAX_CIER_MULBLKTYPEIE) != RESET))
    {
      error |= HAL_DMAX_ERROR_CH_MULBLKTYPE;
      hdmax->Instance->CICR = DMAX_CICR_CMULBLKTYPEIF;
    }
    
    if(((hdmax->Instance->CISR & DMAX_CISR_LLIINVAEIF) != RESET) &&((hdmax->Instance->CIER &  DMAX_CIER_LLIINVAEIE) != RESET))
    {
      error |= HAL_DMAX_ERROR_CH_LLIINVAE;
      hdmax->Instance->CICR = DMAX_CICR_CLLIINVAEIF;
    }
    
    if(((hdmax->Instance->CISR & DMAX_CISR_LLIWRSLVEIF) != RESET) &&((hdmax->Instance->CIER &  DMAX_CIER_LLIWRSLVEIE) != RESET))
    {
      error |= HAL_DMAX_ERROR_CH_LLIWRSLVE;
      hdmax->Instance->CICR = DMAX_CICR_CLLIWRSLVEIF;
    }
    
    if(((hdmax->Instance->CISR & DMAX_CISR_LLIRDSLVEIF) != RESET) &&((hdmax->Instance->CIER &  DMAX_CIER_LLIRDSLVEIE) != RESET))
    {
      error |= HAL_DMAX_ERROR_CH_LLIRDSLVE;
      hdmax->Instance->CICR = DMAX_CICR_CLLIRDSLVEIF;
    }
    
    if(((hdmax->Instance->CISR & DMAX_CISR_LLIWRDECEIF) != RESET) &&((hdmax->Instance->CIER &  DMAX_CIER_LLIWRDECEIE) != RESET))
    {
      error |= HAL_DMAX_ERROR_CH_LLIWRDECE;
      hdmax->Instance->CICR = DMAX_CICR_CLLIWRDECEIF;
    }
    
    if(((hdmax->Instance->CISR & DMAX_CISR_LLIRDDECEIF) != RESET) &&((hdmax->Instance->CIER &  DMAX_CIER_LLIRDDECEIE) != RESET))
    {
      error |= HAL_DMAX_ERROR_CH_LLIRDDECE;
      hdmax->Instance->CICR = DMAX_CICR_CLLIRDDECEIF;
    }
    
    if(((hdmax->Instance->CISR & DMAX_CISR_DSLVEIF) != RESET) &&((hdmax->Instance->CIER &  DMAX_CIER_DSLVEIE) != RESET))
    {
      error |= HAL_DMAX_ERROR_CH_DSLVE;
      hdmax->Instance->CICR = DMAX_CICR_CDSLVEIF;
    }
    
    if(((hdmax->Instance->CISR & DMAX_CISR_SSLVEIF) != RESET) &&((hdmax->Instance->CIER &  DMAX_CIER_SSLVEIE) != RESET))
    {
      error |= HAL_DMAX_ERROR_CH_SSLVE;
      hdmax->Instance->CICR = DMAX_CICR_CSSLVEIF;
    }
    
    if(((hdmax->Instance->CISR & DMAX_CISR_DDECEIF) != RESET) &&((hdmax->Instance->CIER &  DMAX_CIER_DDECEIE) != RESET))
    {
      error |= HAL_DMAX_ERROR_CH_DDECE;
      hdmax->Instance->CICR = DMAX_CICR_CDDECEIF;
    }
    
    if(((hdmax->Instance->CISR & DMAX_CISR_SDECEIF) != RESET) &&((hdmax->Instance->CIER &  DMAX_CIER_SDECEIE) != RESET))
    {
      error |= HAL_DMAX_ERROR_CH_SDECE;
      hdmax->Instance->CICR = DMAX_CICR_CSDECEIF;
    }
    
    if(((hdmax->DmaxBaseAddress->COMISR & DMAX_COMISR_UDEIF) != RESET) &&((hdmax->DmaxBaseAddress->COMIER &  DMAX_COMIER_UDEIE) != RESET))
    {
      error |= HAL_DMAX_ERROR_COM_UDE;
      hdmax->DmaxBaseAddress->COMICR = DMAX_COMICR_CUDEIF;
    }
    
    if(((hdmax->DmaxBaseAddress->COMISR & DMAX_COMISR_RD2WOEIF) != RESET) &&((hdmax->DmaxBaseAddress->COMIER &  DMAX_COMIER_RD2WOEIE) != RESET))
    {
      error |= HAL_DMAX_ERROR_COM_RD2WOE;
      hdmax->DmaxBaseAddress->COMICR = DMAX_COMICR_CRD2WOEIF;
    }
    
    if(((hdmax->DmaxBaseAddress->COMISR & DMAX_COMISR_WR2ROEIF) != RESET) &&((hdmax->DmaxBaseAddress->COMIER &  DMAX_COMIER_WR2ROEIE) != RESET))
    {
      error |= HAL_DMAX_ERROR_COM_WR2ROE;
      hdmax->DmaxBaseAddress->COMICR = DMAX_COMICR_CWR2ROEIF;
    }
    
    if(((hdmax->DmaxBaseAddress->COMISR & DMAX_COMISR_DEIF) != RESET) &&((hdmax->DmaxBaseAddress->COMIER &  DMAX_COMIER_DEIE) != RESET))
    {
      error |= HAL_DMAX_ERROR_COM_DE;
      hdmax->DmaxBaseAddress->COMICR = DMAX_COMICR_CDEIF;
    }
    
    /* When a DMAX transfer error occurs */
    /* A hardware clear of its CH_EN bits is performed */
    /* Disable ALL DMAX IT */
    CLEAR_BIT(hdmax->Instance->CIER, (DMAX_CIER_BTCIE | DMAX_CIER_TCIE | DMAX_CIER_STRANSCLTIE | DMAX_CIER_DTRANSCLTIE | \
                                      DMAX_CIER_CLKCLRIE | DMAX_CIER_SSUSPIE | DMAX_CIER_SUSPIE | DMAX_CIER_DISIE | DMAX_CIER_ABORTIE));
    CLEAR_BIT(hdmax->Instance->CISER, (DMAX_CISER_BTCISE | DMAX_CISER_TCISE | DMAX_CISER_STRANSCLTISE | DMAX_CISER_DTRANSCLTISE | \
                                       DMAX_CISER_CLKCLRISE | DMAX_CISER_SSUSPISE | DMAX_CISER_SUSPISE | DMAX_CISER_DISISE | DMAX_CISER_ABORTISE));
    CLEAR_BIT(hdmax->Instance->CCRH, DMAX_CCRH_BTCIE);

    /* Clear all flags */
    hdmax->Instance->CICR = (DMAX_CICR_CBTCIF | DMAX_CICR_CTCIF | DMAX_CICR_CSTRANSCLTIF | DMAX_CICR_CDTRANSCLTIF | DMAX_CICR_CSDECEIF | \
                                    DMAX_CICR_CCLKCLRIF | DMAX_CICR_CSSUSPIF | DMAX_CICR_CSUSPIF | DMAX_CICR_CDISIF | DMAX_CICR_CABORTIF);

    /* Update error code */
    hdmax->ErrorCode = error;

    /* Change the DMAX state */
    hdmax->State = HAL_DMAX_STATE_READY;

    /* Process Unlocked */
    __HAL_UNLOCK(hdmax);

    if (hdmax->XferErrorCallback != NULL)
    {
      /* Transfer error callback */
      hdmax->XferErrorCallback(hdmax);
    }
  }
  return;
}

/**
  * @brief Register callbacks
  * @param hdmax: pointer to a DMAX_HandleTypeDef structure that contains
  *              the configuration information for the specified DMAX Channel.
  * @param CallbackID: User Callback identifer
  *                    a HAL_DMAX_CallbackIDTypeDef ENUM as parameter.
  * @param pCallback: pointer to private callbacsk function which has pointer to 
  *                   a DMAX_HandleTypeDef structure as parameter.
  * @retval HAL status
  */                          
HAL_StatusTypeDef HAL_DMAX_RegisterCallback(DMAX_HandleTypeDef *hdmax, HAL_DMAX_CallbackIDTypeDef CallbackID, void (* pCallback)( DMAX_HandleTypeDef * _hdmax))
{
  HAL_StatusTypeDef status = HAL_OK;
  
  /* Process locked */
  __HAL_LOCK(hdmax);
  
  if(HAL_DMAX_STATE_READY == hdmax->State)
  {
    switch (CallbackID)
    {
    case  HAL_DMAX_XFER_CPLT_CB_ID:
      hdmax->XferCpltCallback = pCallback;
      break;
      
    case  HAL_DMAX_XFER_BLOCK_CPLT_CB_ID:
      hdmax->XferBlockCpltCallback = pCallback;
      break;
    
    case  HAL_DMAX_XFER_SRCTRAN_CPLT_CB_ID:
      hdmax->XferSrcTranCpltCallback = pCallback;
      break;
    
    case  HAL_DMAX_XFER_DSTTRAN_CPLT_CB_ID:
      hdmax->XferDstTranCpltCallback = pCallback;
      break;

    case  HAL_DMAX_XFER_ERROR_CB_ID:
      hdmax->XferErrorCallback = pCallback;
      break;         
      
    case  HAL_DMAX_XFER_ABORT_CB_ID:
      hdmax->XferAbortCallback = pCallback;
      break;
    
    case  HAL_DMAX_XFER_DIS_CB_ID:
      hdmax->XferDisableCallback = pCallback;
      break; 
    
    case  HAL_DMAX_XFER_SUSP_CB_ID:
      hdmax->XferSuspendCallback = pCallback;
      break; 
    
    case  HAL_DMAX_XFER_SSUSP_CB_ID:
      hdmax->XferSrcSuspendCallback = pCallback;
      break; 
    
    case  HAL_DMAX_XFER_LKCLR_CB_ID:
      hdmax->XferLockClearCallback = pCallback;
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
  __HAL_UNLOCK(hdmax);
  
  return status;
}

/**
  * @brief UnRegister callbacks
  * @param hdmax: pointer to a DMAX_HandleTypeDef structure that contains
  *              the configuration information for the specified DMAX Channel.
  * @param CallbackID: User Callback identifer
  *                    a HAL_DMAX_CallbackIDTypeDef ENUM as parameter.
  * @retval HAL status
  */              
HAL_StatusTypeDef HAL_DMAX_UnRegisterCallback(DMAX_HandleTypeDef *hdmax, HAL_DMAX_CallbackIDTypeDef CallbackID)
{
  HAL_StatusTypeDef status = HAL_OK;

  /* Process locked */
  __HAL_LOCK(hdmax);
  
  if(HAL_DMAX_STATE_READY == hdmax->State)
  {
    switch (CallbackID)
    {
    case  HAL_DMAX_XFER_CPLT_CB_ID:
      hdmax->XferCpltCallback = NULL;
      break;
      
    case  HAL_DMAX_XFER_BLOCK_CPLT_CB_ID:
      hdmax->XferBlockCpltCallback = NULL;
      break;
    
    case  HAL_DMAX_XFER_SRCTRAN_CPLT_CB_ID:
      hdmax->XferSrcTranCpltCallback = NULL;
      break;
    
    case  HAL_DMAX_XFER_DSTTRAN_CPLT_CB_ID:
      hdmax->XferDstTranCpltCallback = NULL;
      break;

    case  HAL_DMAX_XFER_ERROR_CB_ID:
      hdmax->XferErrorCallback = NULL;
      break;         

    case  HAL_DMAX_XFER_ABORT_CB_ID:
      hdmax->XferAbortCallback = NULL;
      break; 
    
    case  HAL_DMAX_XFER_DIS_CB_ID:
      hdmax->XferDisableCallback = NULL;
      break; 
    
    case  HAL_DMAX_XFER_SUSP_CB_ID:
      hdmax->XferSuspendCallback = NULL;
      break; 
    
    case  HAL_DMAX_XFER_SSUSP_CB_ID:
      hdmax->XferSrcSuspendCallback = NULL;
      break; 
    
    case  HAL_DMAX_XFER_LKCLR_CB_ID:
      hdmax->XferLockClearCallback = NULL;
      break; 
    

    case   HAL_DMAX_XFER_ALL_CB_ID:
      hdmax->XferCpltCallback = NULL;
      hdmax->XferBlockCpltCallback = NULL;
      hdmax->XferSrcTranCpltCallback = NULL;
      hdmax->XferDstTranCpltCallback = NULL;
      hdmax->XferErrorCallback = NULL;
      hdmax->XferAbortCallback = NULL;
      hdmax->XferDisableCallback = NULL;
      hdmax->XferSuspendCallback = NULL;
      hdmax->XferSrcSuspendCallback = NULL;
      hdmax->XferLockClearCallback = NULL;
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
  __HAL_UNLOCK(hdmax);
  
  return status;
}

/**
  * @brief  Set DMAX Channel Request.
  * @param  hdmax: pointer to a DMAX_HandleTypeDef structure that contains
  *               the configuration information for the specified DMAX Channel.
  * @param  ReqType: DMAX request type
            This parameter can be a value of @arg DMAX_Req_Tpye.
  * @param  ReqNum: DMAX request number
            This parameter can be a value of @arg DMAX_Req_Num.
  * @param  ReqFunc: DMAX request function
            This parameter can be a value of @arg DMAX_Req_Func.
  * @note   This function needs to be called to configure DMAX requests 
  *         only when the peripheral (non memory) is configured as hardware handshake.
  * @retval None
  */
void HAL_DMAX_ChannelReq(DMAX_HandleTypeDef *hdmax, uint32_t ReqType, uint32_t ReqNum, uint32_t ReqFunc)
{
  assert_param(IS_DMAX_REQ_TYPE(ReqType));
  assert_param(IS_DMAX_REQ_NUM(ReqNum));
  assert_param(IS_DMAX_REQ_FUNC(ReqFunc));
  
  /* Configuration request number */
  if(ReqType == DMAX_REQ_TYPE_SRC)
  {
    MODIFY_REG(hdmax->Instance->CCFGRH, DMAX_CCFGRH_SPER, (ReqNum << DMAX_CCFGRH_SPER_Pos));
  }
  else
  {
    MODIFY_REG(hdmax->Instance->CCFGRH, DMAX_CCFGRH_DPER, (ReqNum << DMAX_CCFGRH_DPER_Pos));
  }
  
  /* Configure the requested functionality */
  MODIFY_REG((SYSCFG->DMAX_MAP[(ReqNum >> 2)]), (0x7F << (8u * (ReqNum & 0x03u))), (ReqFunc << (8u * (ReqNum & 0x03u))));
}


/**
  * @}
  */

/** @defgroup DMAX_Exported_Functions_Group3 Peripheral State and Errors functions
  *  @brief    Peripheral State and Errors functions
  *
@verbatim
 ===============================================================================
            ##### Peripheral State and Errors functions #####
 ===============================================================================  
    [..]
    This subsection provides functions allowing to
      (+) Check the DMAX state
      (+) Get error code

@endverbatim
  * @{
  */

/**
  * @brief  Return the DMAX hande state.
  * @param  hdmax: pointer to a DMAX_HandleTypeDef structure that contains
  *               the configuration information for the specified DMAX Channel.
  * @retval HAL state
  */
HAL_DMAX_StateTypeDef HAL_DMAX_GetState(DMAX_HandleTypeDef *hdmax)
{
  /* Return DMAX handle state */
  return hdmax->State;
}

/**
  * @brief  Return the DMAX error code.
  * @param  hdmax : pointer to a DMAX_HandleTypeDef structure that contains
  *              the configuration information for the specified DMAX Channel.
  * @retval DMAX Error Code
  */
uint32_t HAL_DMAX_GetError(DMAX_HandleTypeDef *hdmax)
{
  return hdmax->ErrorCode;
}

/**
  * @}
  */

/**
  * @}
  */

/** @addtogroup DMAX_Private_Functions
  * @{
  */

/**
  * @brief  Sets the DMAX Transfer parameter.
  * @param  hdmax:       pointer to a DMAX_HandleTypeDef structure that contains
  *                     the configuration information for the specified DMAX Channel.
  * @param  SrcAddress: The source memory Buffer address
  * @param  DstAddress: The destination memory Buffer address
  * @param  DataLength: The length of data to be transferred from source to destination
  * @retval None
  */
static void DMAX_SetConfig(DMAX_HandleTypeDef *hdmax, uint32_t SrcAddress, uint32_t DstAddress, uint32_t DataLength)
{
  /* Clear all flags */  
  hdmax->Instance->CICR = (DMAX_CICR_CBTCIF | DMAX_CICR_CTCIF | DMAX_CICR_CSTRANSCLTIF | DMAX_CICR_CDTRANSCLTIF | DMAX_CICR_CSDECEIF | \
                           DMAX_CICR_CDDECEIF | DMAX_CICR_CSSLVEIF | DMAX_CICR_CDSLVEIF | DMAX_CICR_CLLIRDDECEIF | DMAX_CICR_CLLIWRDECEIF | \
                           DMAX_CICR_CLLIRDSLVEIF | DMAX_CICR_CLLIWRSLVEIF | DMAX_CICR_CLLIINVAEIF | DMAX_CICR_CMULBLKTYPEIF | DMAX_CICR_CDECEIF | \
                           DMAX_CICR_CWR2ROEIF | DMAX_CICR_CRD2RWOEIF | DMAX_CICR_CWRONCHENEIF | DMAX_CICR_CCLKCLRIF | DMAX_CICR_CSSUSPIF | \
                           DMAX_CICR_CSUSPIF | DMAX_CICR_CDISIF | DMAX_CICR_CABORTIF);
  
  if (hdmax->Init.Mode != DMAX_DMAFC_LLI)
  {
    if (hdmax->Init.Mode == DMAX_DMAFC_CIRCULAR)
    {
      MODIFY_REG(hdmax->Instance->CBTSR, DMAX_CBTSR_BSIZE, (DataLength - 1)); /* Set block length */
    }
    else if (hdmax->Init.Mode == DMAX_DMAFC_NORMAL)
    {
      /* Transferred in 1 single block */
      if (DataLength <= hdmax->Init.BlockMaxLen)
      {
        CLEAR_BIT(hdmax->Instance->CCFGRL, (DMAX_CCFGRL_SBTYP | DMAX_CCFGRL_DBTYP));
        
        MODIFY_REG(hdmax->Instance->CBTSR, DMAX_CBTSR_BSIZE, (DataLength - 1)); /* Set block length */
        hdmax->BlockNum = 1;  /* Number of blocks to be transfered */
        hdmax->RemainLen = 0; /* Length remaining to be transfered (not enough for one block length) */
      }
      /* Transferred in 2 single blocks */
      else if (DataLength < (hdmax->Init.BlockMaxLen * 2))
      {
        CLEAR_BIT(hdmax->Instance->CCFGRL, (DMAX_CCFGRL_SBTYP | DMAX_CCFGRL_DBTYP));
        
        MODIFY_REG(hdmax->Instance->CBTSR, DMAX_CBTSR_BSIZE, (hdmax->Init.BlockMaxLen - 1)); /* Set block length */
        hdmax->BlockNum = 1;                                    /* Number of blocks to be transfered */
        hdmax->RemainLen = DataLength % hdmax->Init.BlockMaxLen;  /* Length remaining to be transfered (not enough for one block length) */
      }
      else
      {
        /* If the source address increment and the destination address increment are not fixed,
              the transfer is carried out according to multiple single blocks. */
        if ((hdmax->Init.SrcInc != DMAX_SRC_ADDR_FIX) && (hdmax->Init.DstInc != DMAX_DST_ADDR_FIX))
        {
          CLEAR_BIT(hdmax->Instance->CCFGRL, (DMAX_CCFGRL_SBTYP | DMAX_CCFGRL_DBTYP));
        }
        /*  Transferred in multiple blocks  */
        else
        {
          if (hdmax->Init.SrcInc != DMAX_SRC_ADDR_FIX)
          {
            /* Address increment is not fixed, address configuration is continuous */
            CLEAR_BIT(hdmax->Instance->CCFGRL, DMAX_CCFGRL_SBTYP);
          }
          else
          {
            /* Address increment is fixed, address configuration is reloaded */
            MODIFY_REG(hdmax->Instance->CCFGRL, DMAX_CCFGRL_SBTYP, DMAX_CCFGRL_SBTYP_0);
            
          }
          
          if (hdmax->Init.DstInc != DMAX_DST_ADDR_FIX)
          {
            /* Address increment is not fixed, address configuration is continuous */
            CLEAR_BIT(hdmax->Instance->CCFGRL, DMAX_CCFGRL_DBTYP);
          }
          else
          {
            /* Address increment is fixed, address configuration is reloaded */
            MODIFY_REG(hdmax->Instance->CCFGRL, DMAX_CCFGRL_DBTYP, DMAX_CCFGRL_DBTYP_0);
          }
        }
        
        
        MODIFY_REG(hdmax->Instance->CBTSR, DMAX_CBTSR_BSIZE, (hdmax->Init.BlockMaxLen - 1)); /* Set block length */
        hdmax->BlockNum = DataLength / hdmax->Init.BlockMaxLen;   /* Number of blocks to be transfered */
        hdmax->RemainLen = DataLength % hdmax->Init.BlockMaxLen;  /* Length remaining to be transfered (not enough for one block length) */
      }
    }
    
    /* Configure DMAX Channel source and destination address */
    hdmax->Instance->CSAR = SrcAddress;
    hdmax->Instance->CDAR = DstAddress;
  }
  else
  {
    /* In LLI mode, address configuration is required for addresses that do not load linked 
    list information . */
    if (hdmax->Init.SrcBlkType != DMAX_SRC_LL)
    {
      hdmax->Instance->CSAR = SrcAddress;
    }
    
    if (hdmax->Init.DstBlkType != DMAX_DST_LL)
    {
      hdmax->Instance->CDAR = DstAddress;
    }
  }
}

/**
  * @brief  Handle block transfer complete.
  * @param  hdmax:       pointer to a DMAX_HandleTypeDef structure that contains
  *                     the configuration information for the specified DMAX Channel.
  * @retval None
  */
static void DMAX_BlockTransferComplete(DMAX_HandleTypeDef *hdmax)
{
  uint32_t temp = 0;
  if (hdmax->Init.Mode == DMAX_DMAFC_NORMAL)
  {
    hdmax->BlockNum--;
    
    /* At least two blocks(block size: hdmax->Init.BlockMaxLen) need to be transferred */
    if (hdmax->BlockNum >= 1)
    {
      /* If the source address increment and the destination address increment are not fixed,
            the transfer is carried out according to multiple single blocks. */
      if ((hdmax->Init.SrcInc != DMAX_SRC_ADDR_FIX) && (hdmax->Init.DstInc != DMAX_DST_ADDR_FIX))
      {
          /*  Clear DMAX block transfer complete flag  */
          hdmax->Instance->CICR    = DMAX_CICR_CBTCIF;
        
          /* Clear DMAX transfer complete flag */
          hdmax->Instance->CICR    = DMAX_CICR_CTCIF;

          if(hdmax->XferBlockCpltCallback != NULL)  
          {
            /* DMAX block transfer complete callback */
            hdmax->XferBlockCpltCallback(hdmax);
          }
          
          SET_BIT(hdmax->DmaxBaseAddress->CERL, ((DMAX_CERL_ENWE1 | DMAX_CERL_EN1) << hdmax->ChannelIndex)); /* Enable CHANNEL */
          return;
      }
      else
      {
      }
    }
    
    if ((hdmax->BlockNum == 0) && (hdmax->RemainLen != 0))
    {
      /* For the completion of the last block of multi-block transfer, clearing these two
         bits will end the transfer and generate TC interrupt. */
      CLEAR_BIT(hdmax->Instance->CCFGRL, (DMAX_CCFGRL_SBTYP | DMAX_CCFGRL_DBTYP));
      
      /*  Clear DMAX block transfer complete flag  */
      hdmax->Instance->CICR    = DMAX_CICR_CBTCIF;
    
      /* Clear DMAX transfer complete flag */
      hdmax->Instance->CICR    = DMAX_CICR_CTCIF;
      
      if(hdmax->XferBlockCpltCallback != NULL)  
      {
        /* DMAX block transfer complete callback */
        hdmax->XferBlockCpltCallback(hdmax);
      }
      
      /* Adjust the block length to the remaining length and transfer as a single block */
      temp =  hdmax->RemainLen;
      MODIFY_REG(hdmax->Instance->CBTSR, DMAX_CBTSR_BSIZE, (temp - 1)); /* Set block length */
      hdmax->BlockNum = 1;  /* Number of blocks to be transfered */
      hdmax->RemainLen = 0; /* Length remaining to be transfered */
      SET_BIT(hdmax->DmaxBaseAddress->CERL, ((DMAX_CERL_ENWE1 | DMAX_CERL_EN1) << hdmax->ChannelIndex)); /* Enable CHANNEL */
      return;
    }
    
    if ((hdmax->BlockNum == 0) && (hdmax->RemainLen == 0))
    {
      /* For the completion of the last block of multi-block transfer, clearing these two
         bits will end the transfer and generate TC interrupt. */
      CLEAR_BIT(hdmax->Instance->CCFGRL, (DMAX_CCFGRL_SBTYP | DMAX_CCFGRL_DBTYP));
    }
  }
  
  /*  Clear DMAX block transfer complete flag  */
  if(hdmax->XferBlockCpltCallback != NULL)  
  {
    /* DMAX block transfer complete callback */
    hdmax->XferBlockCpltCallback(hdmax);
  }
  
  hdmax->Instance->CICR    = DMAX_CICR_CBTCIF;
}


/**
  * @}
  */

#endif /* HAL_DMAX_MODULE_ENABLED */
/**
  * @}
  */

/**
  * @}
  */

/************************ (C) COPYRIGHT Puya *****END OF FILE******************/
