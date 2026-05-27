/**
  ******************************************************************************
  * @file    py32h859_hal_ospi.c
  * @author  MCU Application Team
  * @brief   OSPI HAL module driver.
  *          This file provides firmware functions to manage the following
  *          functionalities of the OSPI interface.
  *
  *
  @verbatim
 ===============================================================================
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

/** @addtogroup PY32H859_HAL_Driver
  * @{
  */

/** @defgroup OSPI OSPI
  * @brief HAL OSPI module driver
  * @{
  */
#ifdef HAL_OSPI_MODULE_ENABLED

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/** @addtogroup OSPI_Private_Macros OSPI Private Macros
  * @{
  */

/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
/** @addtogroup OSPI_Private_Functions OSPI Private Functions
  * @{
  */
static void OSPI_DMAHTxCplt(DMAH_HandleTypeDef *hdma);
static void OSPI_DMAHTxBlockCplt(DMAH_HandleTypeDef *hdma);
static void OSPI_DMAHRxCplt(DMAH_HandleTypeDef *hdma);
static void OSPI_DMAHRxBlockCplt(DMAH_HandleTypeDef *hdma);

static void OSPI_DMAXTxCplt(DMAX_HandleTypeDef *hdma);
static void OSPI_DMAXTxBlockCplt(DMAX_HandleTypeDef *hdma);
static void OSPI_DMAXRxCplt(DMAX_HandleTypeDef *hdma);
static void OSPI_DMAXRxBlockCplt(DMAX_HandleTypeDef *hdma);

static void OSPI_DMAHTxHalfBlockCplt(DMAH_HandleTypeDef *hdma);
static void OSPI_DMAHError(DMAH_HandleTypeDef *hdma);
static void OSPI_DMAXError(DMAX_HandleTypeDef *hdma);
static void OSPI_DMAHAbortCplt(DMAH_HandleTypeDef *hdma);
static void OSPI_DMAXAbortCplt(DMAX_HandleTypeDef *hdma);
HAL_StatusTypeDef OSPI_WaitIdleUntilTimeout(OSPI_HandleTypeDef *hospi, uint32_t tickstart, uint32_t Timeout);
HAL_StatusTypeDef OSPI_WaitFlagStateUntilTimeout(OSPI_HandleTypeDef *hospi, uint32_t Flag, FlagStatus State, uint32_t tickstart, uint32_t Timeout);
static void OSPI_Config(OSPI_HandleTypeDef *hospi, OSPI_CommandTypeDef *cmd);
static void OSPI_WriteBuff(OSPI_HandleTypeDef *hospi, uint8_t *pData, uint32_t dataLen);
void OSPI_ReadBuff(OSPI_HandleTypeDef *hospi, uint8_t *pData, uint32_t dataLen);

static HAL_StatusTypeDef OSPI_DLLConfig(OSPI_HandleTypeDef *hospi,uint32_t CalAddress,uint32_t *data);
static HAL_StatusTypeDef OSPI_DLLWaitResync(OSPI_HandleTypeDef *hospi);

/* Exported functions ---------------------------------------------------------*/

/** @defgroup OSPI_Exported_Functions OSPI Exported Functions
  * @{
  */

/** @defgroup OSPI_Exported_Functions_Group1 Initialization/de-initialization functions
  *  @brief    Initialization and Configuration functions
  *
@verbatim
===============================================================================
            ##### Initialization and Configuration functions #####
 ===============================================================================
    [..]
    This subsection provides a set of functions allowing to :
      (+) Initialize the OSPI.
      (+) De-initialize the OSPI.

@endverbatim
  * @{
  */


/**
  * @brief Initializes the OSPI mode according to the specified parameters
  *        in the OSPI_InitTypeDef and creates the associated handle.
  * @param hospi OSPI handle
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_OSPI_Init(OSPI_HandleTypeDef *hospi)
{
  HAL_StatusTypeDef status = HAL_OK;
  uint32_t tickstart = HAL_GetTick();

  /* Check the OSPI handle allocation */
  if(hospi == NULL)
  {
    return HAL_ERROR;
  }

  /* Check the parameters */
  assert_param(IS_OSPI_ALL_INSTANCE(hospi->Instance));
  assert_param(IS_OSPI_CLOCK_PRESCALER(hospi->Init.ClockPrescaler));
  assert_param(IS_OSPI_CLOCK_MODE(hospi->Init.ClockMode));
  assert_param(IS_OSPI_DUAL_FLASH_MODE(hospi->Init.DualFlash));

  /* Process locked */
  __HAL_LOCK(hospi);

  if(hospi->State == HAL_OSPI_STATE_RESET)
  {
    /* Allocate lock resource and initialize it */
    hospi->Lock = HAL_UNLOCKED;

#if (USE_HAL_OSPI_REGISTER_CALLBACKS == 1)
    /* Reset Callback pointers in HAL_OSPI_STATE_RESET only */
    hospi->ErrorCallback         = HAL_OSPI_ErrorCallback;
    hospi->AbortCpltCallback     = HAL_OSPI_AbortCpltCallback;
    hospi->MMFCallback           = HAL_OSPI_MMFCallback;
    hospi->UDRCallback           = HAL_OSPI_UDRCallback;
    hospi->IODCallback           = HAL_OSPI_IODCallback;
    hospi->IRRCallback           = HAL_OSPI_IRRCallback;
    hospi->PWRCallback           = HAL_OSPI_PWRCallback;
    hospi->IADCallback           = HAL_OSPI_IADCallback;
    hospi->IXLBCallback          = HAL_OSPI_IXLBCallback;
    hospi->OVRCallback           = HAL_OSPI_OVRCallback;
    hospi->TXNFCallback          = HAL_OSPI_TXNFCallback;
    hospi->TXFFCallback          = HAL_OSPI_TXFFCallback;
    hospi->RXNECallback          = HAL_OSPI_RXNECallback;
    hospi->RXFFCallback          = HAL_OSPI_RXFFCallback;
    hospi->ISFCallback           = HAL_OSPI_ISFCallback;
    hospi->POLLEXPCallback       = HAL_OSPI_POLLEXPCallback;
    hospi->SREQCallback          = HAL_OSPI_SREQCallback;
    hospi->RXCRCERRCallback      = HAL_OSPI_RXCRCERRCallback;
    hospi->RXCRCVCallback        = HAL_OSPI_RXCRCVCallback;
    hospi->TXCRCBCallback        = HAL_OSPI_TXCRCBCallback;
    hospi->ECCFCallback          = HAL_OSPI_ECCFCallback;

    if(hospi->MspInitCallback == NULL)
    {
      hospi->MspInitCallback = HAL_OSPI_MspInit;
    }

    /* Init the low level hardware */
    hospi->MspInitCallback(hospi);
#else
    /* Init the low level hardware : GPIO, CLOCK */
    HAL_OSPI_MspInit(hospi);
#endif

    /* Configure the default timeout for the OSPI memory access */
    HAL_OSPI_SetTimeout(hospi, HAL_OSPI_TIMEOUT_DEFAULT_VALUE);
  }
  /* Wait For OSPI Idle */
  status = OSPI_WaitIdleUntilTimeout(hospi, tickstart, hospi->Timeout);

  if(status == HAL_OK)
  {
    if( hospi->Init.DualFlash == OSPI_DUALFLASH_DISABLE )
    {
      HAL_SYSCFG_SetQSPIMode(SYSCFG_QSPI_DUALFLASH_DISABLE);
    }
    else
    {
      HAL_SYSCFG_SetQSPIMode(SYSCFG_QSPI_DUALFLASH_ENABLE);
    }
   
    /* Disable Spi */
    hospi->Instance->CFGR = 0;   
  
    /* Set Prescaler */
    MODIFY_REG(hospi->Instance->CFGR,OSPI_CFGR_BR,hospi->Init.ClockPrescaler);
   
    /* Set CKPHASE/CKPOL */
    MODIFY_REG(hospi->Instance->CFGR, OSPI_CFGR_CKPHASE | OSPI_CFGR_CKPOL, hospi->Init.ClockMode);

    /* Set Read Delay */
    MODIFY_REG(hospi->Instance->RDCCFGR, OSPI_RDCCFGR_DELAY, hospi->Init.ReadDelayClocks<<OSPI_RDCCFGR_DELAY_Pos);

    /* Set CS Size */
    MODIFY_REG(hospi->Instance->DSIZECFGR,OSPI_DSIZECFGR_MSIZE0,OSPI_DSIZECFGR_MSIZE0);

    /* Set Page Size */
    MODIFY_REG(hospi->Instance->DSIZECFGR,OSPI_DSIZECFGR_PSIZE, hospi->Init.PageSize<<OSPI_DSIZECFGR_PSIZE_Pos);
 
    /* Set Time */
    MODIFY_REG(hospi->Instance->DDLYR,OSPI_DDLYR_DAFTER | OSPI_DDLYR_DINIT | OSPI_DDLYR_DNSS, \
              (hospi->Init.ChipSelectAfterTime<<OSPI_DDLYR_DAFTER_Pos) | \
              (hospi->Init.ChipSelectDeAssertTime<<OSPI_DDLYR_DNSS_Pos) | \
              (hospi->Init.ChipSelectInitTime<< OSPI_DDLYR_DINIT_Pos));

    /* Set Sram Size */
    WRITE_REG(hospi->Instance->SPCFGR,OSPI_RECEIVE_SRAM_SIZE);

    if(hospi->Init.PollEnable == DISABLE)
    {
      SET_BIT(hospi->Instance->WCCR,OSPI_WCCR_POLLDIS);
    }
    else
    {
      CLEAR_BIT(hospi->Instance->WCCR,OSPI_WCCR_POLLDIS);      
    }
    if(hospi->Init.WELEnable == DISABLE)
    {
      SET_BIT(hospi->Instance->DIWCFGR,OSPI_DIWCFGR_WDIS);
    }
    else
    {
      CLEAR_BIT(hospi->Instance->DIWCFGR,OSPI_DIWCFGR_WDIS);   
      MODIFY_REG(hospi->Instance->OEUR,OSPI_OEUR_WOPC, hospi->Init.WELCommand << OSPI_OEUR_WOPC_Pos);
    }
 
    SET_BIT(hospi->Instance->CFGR,OSPI_CFGR_SPE);
 
    /* Set OSPI error code to none */
    hospi->ErrorCode = HAL_OSPI_ERROR_NONE;

    /* Initialize the OSPI state */
    hospi->State = HAL_OSPI_STATE_READY;
  }

  /* Release Lock */
  __HAL_UNLOCK(hospi);

  /* Return function status */
  return status;
}

/**
  * @brief Config the Poll
  * @param hospi OSPI handle
  * @param phy phy handle 
  * @param data Cal Data
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_OSPI_PHYConfig(OSPI_HandleTypeDef *hospi,OSPI_PhyTypeDef *phy,uint32_t *data)
{
  if(hospi==NULL)
  {
    return HAL_ERROR;
  }

  HAL_StatusTypeDef status = HAL_OK;
  HAL_StatusTypeDef PhaseStatus = HAL_ERROR;

  uint32_t tickstart = HAL_GetTick();
  uint32_t AccessMode = READ_BIT(hospi->Instance->CFGR,OSPI_CFGR_DACEN | OSPI_CFGR_XIP | OSPI_CFGR_XIPIMM);

  MODIFY_REG(OSPI->RDCCFGR,OSPI_RDCCFGR_DELAY,0);

  SET_BIT(hospi->Instance->CFGR, OSPI_CFGR_PMEN |OSPI_CFGR_DACEN);
  for(int i= 0;i<2;i++)
  {
    __NOP();
  }  
  while((hospi->Instance->CFGR&OSPI_CFGR_DACEN)==0);


  SET_BIT(hospi->Instance->CFGR,OSPI_CFGR_PPEN);

  SET_BIT(hospi->Instance->PMCR,OSPI_PMCR_LOCKMODE);

  if(phy->ByPassMode == ENABLE)
  {
    SET_BIT(hospi->Instance->PMCR,OSPI_PMCR_BYPMODE);
  }
  else
  {
    CLEAR_BIT(hospi->Instance->PMCR,OSPI_PMCR_BYPMODE);
  }

  CLEAR_BIT(hospi->Instance->PCFGR,OSPI_PCFGR_RST);
  CLEAR_BIT(hospi->Instance->PCFGR,OSPI_PCFGR_TXDLLDLY | OSPI_PCFGR_RXDLLDLY);
  OSPI_DLLWaitResync(hospi);

  for(uint32_t i=0;i<=7;i++)
  {
    tickstart = HAL_GetTick();
    CLEAR_BIT(hospi->Instance->PCFGR,OSPI_PCFGR_RST);
    MODIFY_REG(OSPI->PMCR,OSPI_PMCR_PHASESEL,i<<OSPI_PMCR_PHASESEL_Pos);
    SET_BIT(hospi->Instance->PCFGR,OSPI_PCFGR_RST);
    while((HAL_GetTick()-tickstart)<200)
    {
      if((hospi->Instance->DOLR&OSPI_DOLR_DLLLOCK)!=0)
      {
        PhaseStatus = HAL_OK; 
        break;
      }
    }
    if(PhaseStatus == HAL_OK)
    {
      break;
    }
  }
  if(PhaseStatus != HAL_OK)
  {
    return HAL_ERROR;
  }

  CLEAR_BIT(hospi->Instance->PCFGR,OSPI_PCFGR_RST);
  MODIFY_REG(hospi->Instance->PMCR,OSPI_PMCR_INITDLY,phy->InitialDelay<<OSPI_PMCR_INITDLY_Pos);
  if(OSPI_DLLWaitResync(hospi) != HAL_OK)
  {
    return HAL_ERROR;
  }
  
  CLEAR_BIT(hospi->Instance->PCFGR,OSPI_PCFGR_RST);  
  MODIFY_REG(hospi->Instance->PCFGR,OSPI_PCFGR_TXDLLDLY,phy->TxDelay<<OSPI_PCFGR_TXDLLDLY_Pos);
  if(OSPI_DLLWaitResync(hospi) != HAL_OK)
  {
    return HAL_ERROR;
  }

  if(OSPI_DLLConfig(hospi,phy->CalAddress,data) != HAL_OK)
  {
    status = HAL_ERROR;
  }   

  if(AccessMode == OSPI_ACCESSMODE_INDIRECT)
  {
    CLEAR_BIT(hospi->Instance->CFGR,OSPI_CFGR_DACEN);
    CLEAR_BIT(hospi->Instance->CFGR,OSPI_CFGR_PPEN);
  }

  return status;
}

/**
  * @brief Config the Poll
  * @param hospi OSPI handle
  * @param hpoll POLL 
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_OSPI_PollConfig(OSPI_HandleTypeDef *hospi,OSPI_PollTypeDef *hpoll)
{
  HAL_StatusTypeDef status = HAL_OK;

  /* Check the OSPI handle allocation */
  if(hospi == NULL)
  {
    return HAL_ERROR;
  }

  /* Process locked */
  __HAL_LOCK(hospi);
  
  if(status == HAL_OK)
  {
    MODIFY_REG(hospi->Instance->WCCR,OSPI_WCCR_OPCODE | OSPI_WCCR_POLLIDX | OSPI_WCCR_POLLADDREN | \
                OSPI_WCCR_POLLPOL | OSPI_WCCR_POLLDIS | OSPI_WCCR_POLLEXPEN | OSPI_WCCR_POLLCNT | OSPI_WCCR_POLLDLY, \
               (hpoll->OpCode << OSPI_WCCR_OPCODE_Pos) | hpoll->Index << OSPI_WCCR_POLLIDX_Pos |\
                hpoll->AddressEnable | hpoll->Polarity | hpoll->PollDis | hpoll->ExpEn | \
                hpoll->MatchCount << OSPI_WCCR_POLLCNT_Pos | hpoll->Delay<< OSPI_WCCR_POLLDLY_Pos);

    WRITE_REG(hospi->Instance->NOPBER,hpoll->MaxCount);
  
    MODIFY_REG(hospi->Instance->PSR,OSPI_PSR_DSDUMMY,hpoll->Dummy<<OSPI_PSR_DSDUMMY_Pos);
  }

  /* Release Lock */
  __HAL_UNLOCK(hospi);

  /* Return function status */
  return status;
}

/**
  * @brief Config the Wrtie Protect
  * @param hospi OSPI handle
  * @param hwrprot Write Protect 
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_OSPI_WriteProtectConfig(OSPI_HandleTypeDef *hospi,OSPI_WriteProtectTypeDef *hwrprot)
{
  HAL_StatusTypeDef status = HAL_OK;

  /* Check the OSPI handle allocation */
  if(hospi == NULL)
  {
    return HAL_ERROR;
  }

  /* Process locked */
  __HAL_LOCK(hospi);
  
  if(status == HAL_OK)
  {  
    /* Set Block Size */
    MODIFY_REG(hospi->Instance->DSIZECFGR,OSPI_DSIZECFGR_SSSIZE, hwrprot->BlockSize<<OSPI_DSIZECFGR_SSSIZE_Pos);
   
    /* Set Start Address */   
    MODIFY_REG(hospi->Instance->WPL,OSPI_WPL_SSECTOR ,hwrprot->StartAddress);

    /* Set End Address */      
    MODIFY_REG(hospi->Instance->WPU,OSPI_WPU_SSECTOR,hwrprot->EndAddress);    
 
    /* Set Inv and Enable*/ 
    MODIFY_REG(hospi->Instance->WPCR,OSPI_WPCR_INV | OSPI_WPCR_ENB,hwrprot->Inv | hwrprot->Enable);       
  }

  /* Release Lock */
  __HAL_UNLOCK(hospi);

  /* Return function status */
  return status;
}


/**
  * @brief DeInitializes the OSPI peripheral
  * @param hospi OSPI handle
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_OSPI_DeInit(OSPI_HandleTypeDef *hospi)
{
  /* Check the OSPI handle allocation */
  if(hospi == NULL)
  {
    return HAL_ERROR;
  }

  /* Process locked */
  __HAL_LOCK(hospi);

  __HAL_OSPI_DISABLE(hospi);

#if (USE_HAL_OSPI_REGISTER_CALLBACKS == 1)
  if(hospi->MspDeInitCallback == NULL)
  {
    hospi->MspDeInitCallback = HAL_OSPI_MspDeInit;
  }

  /* DeInit the low level hardware */
  hospi->MspDeInitCallback(hospi);
#else
  /* DeInit the low level hardware: GPIO, CLOCK, NVIC... */
  HAL_OSPI_MspDeInit(hospi);
#endif

  /* Set OSPI error code to none */
  hospi->ErrorCode = HAL_OSPI_ERROR_NONE;

  /* Initialize the OSPI state */
  hospi->State = HAL_OSPI_STATE_RESET;

  /* Release Lock */
  __HAL_UNLOCK(hospi);

  return HAL_OK;
}

/**
  * @brief OSPI MSP Init
  * @param hospi OSPI handle
  * @retval None
  */
__weak void HAL_OSPI_MspInit(OSPI_HandleTypeDef *hospi)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hospi);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_OSPI_MspInit can be implemented in the user file
   */
}

/**
  * @brief OSPI MSP DeInit
  * @param hospi OSPI handle
  * @retval None
  */
__weak void HAL_OSPI_MspDeInit(OSPI_HandleTypeDef *hospi)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hospi);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_OSPI_MspDeInit can be implemented in the user file
   */
}

/**
  * @}
  */

/** @defgroup OSPI_Exported_Functions_Group2 IO operation functions
  *  @brief OSPI Transmit/Receive functions
  *
@verbatim
 ===============================================================================
                      ##### IO operation functions #####
 ===============================================================================
       [..]
    This subsection provides a set of functions allowing to :
      (+) Handle the interrupts.
      (+) Handle the command sequence.
      (+) Transmit data in blocking, interrupt or DMA mode.
      (+) Receive data in blocking, interrupt or DMA mode.

@endverbatim
  * @{
  */

/**
  * @brief This function handles OSPI interrupt request.
  * @param hospi OSPI handle
  * @retval None.
  */
void HAL_OSPI_IRQHandler(OSPI_HandleTypeDef *hospi)
{
  uint32_t flag           = hospi->Instance->ISR;
  uint32_t itsource       = hospi->Instance->IER;

  /* OctoSPI timeout interrupt occurred --------------------------------------*/
  if (((flag & OSPI_FLAG_MMF) != 0U) && ((itsource & OSPI_IT_MMF) != 0U))
  {
    __HAL_OSPI_CLEAR_FLAG(hospi,OSPI_FLAG_MMF);

    /* MMF callback */
#if defined (USE_HAL_OSPI_REGISTER_CALLBACKS) && (USE_HAL_OSPI_REGISTER_CALLBACKS == 1U)
    hospi->MMFCallback(hospi);
#else
    HAL_OSPI_MMFCallback(hospi);
#endif /* (USE_HAL_OSPI_REGISTER_CALLBACKS) && (USE_HAL_OSPI_REGISTER_CALLBACKS == 1U) */
  }
  /* OctoSPI timeout interrupt occurred --------------------------------------*/
  else if (((flag & OSPI_FLAG_UDR) != 0U) && ((itsource & OSPI_IT_UDR) != 0U))
  {
    __HAL_OSPI_CLEAR_FLAG(hospi,OSPI_FLAG_UDR);

    /* UDR callback */
#if defined (USE_HAL_OSPI_REGISTER_CALLBACKS) && (USE_HAL_OSPI_REGISTER_CALLBACKS == 1U)
    hospi->UDRCallback(hospi);
#else
    HAL_OSPI_UDRCallback(hospi);
#endif /* (USE_HAL_OSPI_REGISTER_CALLBACKS) && (USE_HAL_OSPI_REGISTER_CALLBACKS == 1U) */
  }
  /* OctoSPI timeout interrupt occurred --------------------------------------*/
  else if (((flag & OSPI_FLAG_IOD) != 0U) && ((itsource & OSPI_IT_IOD) != 0U))
  {
    __HAL_OSPI_CLEAR_FLAG(hospi,OSPI_FLAG_IOD);
    __HAL_OSPI_DISABLE_IT(hospi,OSPI_IT_IOD);
   
    hospi->State = HAL_OSPI_STATE_READY;

    /* IOD callback */
#if defined (USE_HAL_OSPI_REGISTER_CALLBACKS) && (USE_HAL_OSPI_REGISTER_CALLBACKS == 1U)
    hospi->IODCallback(hospi);
#else
    HAL_OSPI_IODCallback(hospi);
#endif /* (USE_HAL_OSPI_REGISTER_CALLBACKS) && (USE_HAL_OSPI_REGISTER_CALLBACKS == 1U) */
  }  
  /* OctoSPI timeout interrupt occurred --------------------------------------*/
  else if (((flag & OSPI_FLAG_PWA) != 0U) && ((itsource & OSPI_IT_PWA) != 0U))
  {
    __HAL_OSPI_CLEAR_FLAG(hospi,OSPI_FLAG_PWA);

    /* Timeout callback */
#if defined (USE_HAL_OSPI_REGISTER_CALLBACKS) && (USE_HAL_OSPI_REGISTER_CALLBACKS == 1U)
    hospi->PWACallback(hospi);
#else
    HAL_OSPI_PWACallback(hospi);
#endif /* (USE_HAL_OSPI_REGISTER_CALLBACKS) && (USE_HAL_OSPI_REGISTER_CALLBACKS == 1U) */
  }    
  /* OctoSPI timeout interrupt occurred --------------------------------------*/
  else if (((flag & OSPI_FLAG_IAD) != 0U) && ((itsource & OSPI_IT_IAD) != 0U))
  {
    __HAL_OSPI_CLEAR_FLAG(hospi,OSPI_FLAG_IAD);

    /* IAD callback */
#if defined (USE_HAL_OSPI_REGISTER_CALLBACKS) && (USE_HAL_OSPI_REGISTER_CALLBACKS == 1U)
    hospi->IADCallback(hospi);
#else
    HAL_OSPI_IADCallback(hospi);
#endif /* (USE_HAL_OSPI_REGISTER_CALLBACKS) && (USE_HAL_OSPI_REGISTER_CALLBACKS == 1U) */
  }   
  /* OSPI IXLB interrupt occurred --------------------------------------*/
  else if (((flag & OSPI_FLAG_IXLB) != 0U) && ((itsource & OSPI_IT_IXLB) != 0U))
  {
    if(hospi->State == HAL_OSPI_STATE_BUSY_INDIRECT_RX)
    {
      if(hospi->RxXferCount> (OSPI_RECEIVE_SRAM_SIZE*4))
      {
        OSPI_ReadBuff(hospi,hospi->pRxBuffPtr,OSPI_RECEIVE_SRAM_SIZE*4);
        hospi->pRxBuffPtr += (OSPI_RECEIVE_SRAM_SIZE*4);
        hospi->RxXferCount = hospi->RxXferCount-(OSPI_RECEIVE_SRAM_SIZE*4);
      }
      else
      {
        __HAL_OSPI_CLEAR_FLAG(hospi,OSPI_FLAG_IXLB);
        OSPI_ReadBuff(hospi,hospi->pRxBuffPtr,hospi->RxXferCount);
        hospi->pRxBuffPtr += hospi->RxXferCount;
        hospi->RxXferCount = 0;  
        __HAL_OSPI_CLEAR_FLAG(hospi,OSPI_FLAG_IXLB);
        __HAL_OSPI_DISABLE_IT(hospi,OSPI_IT_IXLB);
        hospi->State = HAL_OSPI_STATE_READY;
      }
    }
    else if(hospi->State == HAL_OSPI_STATE_BUSY_INDIRECT_TX)
    {
      __HAL_OSPI_ENABLE_IT(hospi,OSPI_IT_IOD);
      if(hospi->TxXferCount > (0x100-OSPI_RECEIVE_SRAM_SIZE)*4)
      {
        OSPI_WriteBuff(hospi, hospi->pTxBuffPtr, (0x100-OSPI_RECEIVE_SRAM_SIZE)*4);
        hospi->pTxBuffPtr += OSPI_RECEIVE_SRAM_SIZE*4;
        hospi->TxXferCount -= OSPI_RECEIVE_SRAM_SIZE*4;
      }
      else
      {
        OSPI_WriteBuff(hospi, hospi->pTxBuffPtr, hospi->TxXferCount);
        hospi->pTxBuffPtr += hospi->TxXferCount;
        hospi->TxXferCount = 0;
        __HAL_OSPI_CLEAR_FLAG(hospi,OSPI_FLAG_IXLB);
        __HAL_OSPI_DISABLE_IT(hospi,OSPI_IT_IXLB);
      }
    }

    /* IXLB callback */
#if defined (USE_HAL_OSPI_REGISTER_CALLBACKS) && (USE_HAL_OSPI_REGISTER_CALLBACKS == 1U)
    hospi->IXLBCallback(hospi);
#else
    HAL_OSPI_IXLBCallback(hospi);
#endif /* (USE_HAL_OSPI_REGISTER_CALLBACKS) && (USE_HAL_OSPI_REGISTER_CALLBACKS == 1U) */
  }   
  /* OSPI OVR interrupt occurred --------------------------------------*/
  else if (((flag & OSPI_FLAG_OVR) != 0U) && ((itsource & OSPI_IT_OVR) != 0U))
  {
    __HAL_OSPI_CLEAR_FLAG(hospi,OSPI_FLAG_IAD);

    /* OVR callback */
#if defined (USE_HAL_OSPI_REGISTER_CALLBACKS) && (USE_HAL_OSPI_REGISTER_CALLBACKS == 1U)
    hospi->TimeOutCallback(hospi);
#else
    HAL_OSPI_OVRCallback(hospi);
#endif /* (USE_HAL_OSPI_REGISTER_CALLBACKS) && (USE_HAL_OSPI_REGISTER_CALLBACKS == 1U) */
  }      
  /* OctoSPI timeout interrupt occurred --------------------------------------*/
  else if (((flag & OSPI_FLAG_TXNF) != 0U) && ((itsource & OSPI_IT_TXNF) != 0U))
  {
    __HAL_OSPI_CLEAR_FLAG(hospi,OSPI_FLAG_TXNF);

    /* TXNF callback */
#if defined (USE_HAL_OSPI_REGISTER_CALLBACKS) && (USE_HAL_OSPI_REGISTER_CALLBACKS == 1U)
    hospi->TXNFCallback(hospi);
#else
    HAL_OSPI_TXNFCallback(hospi);
#endif /* (USE_HAL_OSPI_REGISTER_CALLBACKS) && (USE_HAL_OSPI_REGISTER_CALLBACKS == 1U) */
  }  
  /* OSPI timeout interrupt occurred --------------------------------------*/
  else if (((flag & OSPI_FLAG_TXFF) != 0U) && ((itsource & OSPI_IT_TXFF) != 0U))
  {
    __HAL_OSPI_CLEAR_FLAG(hospi,OSPI_FLAG_TXFF);

    /* TXFF callback */
#if defined (USE_HAL_OSPI_REGISTER_CALLBACKS) && (USE_HAL_OSPI_REGISTER_CALLBACKS == 1U)
    hospi->TXFFCallback(hospi);
#else
    HAL_OSPI_TXFFCallback(hospi);
#endif /* (USE_HAL_OSPI_REGISTER_CALLBACKS) && (USE_HAL_OSPI_REGISTER_CALLBACKS == 1U) */
  }  
  /* OSPI RXNE interrupt occurred --------------------------------------*/
  else if (((flag & OSPI_FLAG_RXNE) != 0U) && ((itsource & OSPI_IT_RXNE) != 0U))
  {
    uint8_t *pData;
    pData = hospi->pRxBuffPtr;
    for(uint32_t i=0;i<hospi->RxXferSize/4;i++)
    {   
      *(uint32_t *) pData = *(uint32_t *)(OSPI_DEVICE_BASE);
      pData = pData+4;
    } 
    __HAL_OSPI_CLEAR_FLAG(hospi,OSPI_FLAG_RXNE);
    __HAL_OSPI_DISABLE_IT(hospi,OSPI_IT_RXNE);

    /* RXNE callback */
#if defined (USE_HAL_OSPI_REGISTER_CALLBACKS) && (USE_HAL_OSPI_REGISTER_CALLBACKS == 1U)
    hospi->RXNECallback(hospi);
#else
    HAL_OSPI_RXNECallback(hospi);
#endif /* (USE_HAL_OSPI_REGISTER_CALLBACKS) && (USE_HAL_OSPI_REGISTER_CALLBACKS == 1U) */
  }    
  /* OSPI RXFF interrupt occurred --------------------------------------*/
  else if (((flag & OSPI_FLAG_RXFF) != 0U) && ((itsource & OSPI_IT_RXFF) != 0U))
  {
    __HAL_OSPI_CLEAR_FLAG(hospi,OSPI_FLAG_RXFF);

    /* RXFF callback */
#if defined (USE_HAL_OSPI_REGISTER_CALLBACKS) && (USE_HAL_OSPI_REGISTER_CALLBACKS == 1U)
    hospi->RXFFCallback(hospi);
#else
    HAL_OSPI_RXFFCallback(hospi);
#endif /* (USE_HAL_OSPI_REGISTER_CALLBACKS) && (USE_HAL_OSPI_REGISTER_CALLBACKS == 1U) */
  }    
  /* OSPI ISF interrupt occurred --------------------------------------*/
  else if (((flag & OSPI_FLAG_ISF) != 0U) && ((itsource & OSPI_IT_ISF) != 0U))
  {
    __HAL_OSPI_CLEAR_FLAG(hospi,OSPI_FLAG_ISF);

    /* ISF callback */
#if defined (USE_HAL_OSPI_REGISTER_CALLBACKS) && (USE_HAL_OSPI_REGISTER_CALLBACKS == 1U)
    hospi->TimeOutCallback(hospi);
#else
    HAL_OSPI_ISFCallback(hospi);
#endif /* (USE_HAL_OSPI_REGISTER_CALLBACKS) && (USE_HAL_OSPI_REGISTER_CALLBACKS == 1U) */
  }    
  /* POLLEXP interrupt occurred --------------------------------------*/
  else if (((flag & OSPI_FLAG_POLLEXP) != 0U) && ((itsource & OSPI_IT_POLLEXP) != 0U))
  {
    __HAL_OSPI_CLEAR_FLAG(hospi,OSPI_FLAG_POLLEXP);

    /* POLLEXP callback */
#if defined (USE_HAL_OSPI_REGISTER_CALLBACKS) && (USE_HAL_OSPI_REGISTER_CALLBACKS == 1U)
    hospi->POLLEXPCallback(hospi);
#else
    HAL_OSPI_POLLEXPCallback(hospi);
#endif /* (USE_HAL_OSPI_REGISTER_CALLBACKS) && (USE_HAL_OSPI_REGISTER_CALLBACKS == 1U) */
  }  
  /* OSPI SREQ interrupt occurred --------------------------------------*/
  else if (((flag & OSPI_FLAG_SREQ) != 0U) && ((itsource & OSPI_IT_SREQ) != 0U))
  {
    __HAL_OSPI_CLEAR_FLAG(hospi,OSPI_FLAG_SREQ);
    __HAL_OSPI_DISABLE_IT(hospi,OSPI_IT_SREQ);

    if(hospi->State == HAL_OSPI_STATE_BUSY_COMMAND)
    {
      hospi->State = HAL_OSPI_STATE_READY;
    }
    else if(hospi->State == HAL_OSPI_STATE_BUSY_STIG_TX)
    {
      hospi->State = HAL_OSPI_STATE_READY;
    }
    else if(hospi->State == HAL_OSPI_STATE_BUSY_STIG_RX)
    {
      if(READ_BIT(hospi->Instance->STIGCCR,OSPI_STIGCCR_SMBEN) != 0)
      {
        for(uint32_t i=0;i<hospi->RxXferCount;i++)
        {
          MODIFY_REG(hospi->Instance->STIGCCMR,OSPI_STIGCCMR_MBADDR,i<<OSPI_STIGCCMR_MBADDR_Pos);
          SET_BIT(hospi->Instance->STIGCCMR,OSPI_STIGCCMR_TMBREQ);
          while(READ_BIT(hospi->Instance->STIGCCMR,OSPI_STIGCCMR_MBRIP)!=0);
          *hospi->pRxBuffPtr++ = READ_BIT(hospi->Instance->STIGCCMR,OSPI_STIGCCMR_MBDATA)>>OSPI_STIGCCMR_MBDATA_Pos;
        }          
        CLEAR_BIT(hospi->Instance->STIGCCR,OSPI_STIGCCR_SMBEN);
      }
      else
      {
        uint32_t data = 0 ;
        if(hospi->RxXferCount>4)
        {
          data = hospi->Instance->STIGRDLR;
          *hospi->pRxBuffPtr++ = (uint8_t)(data & 0xFFU);
          *hospi->pRxBuffPtr++ = (uint8_t)((data >> 8U) & 0xFFU);
          *hospi->pRxBuffPtr++ = (uint8_t)((data >> 16U) & 0xFFU);
          *hospi->pRxBuffPtr++ = (uint8_t)((data >> 24U) & 0xFFU);

          data = hospi->Instance->STIGRDUR;

          uint32_t len8 = hospi->RxXferCount - 4;
          data = hospi->Instance->STIGRDLR;
          while (len8--)
          {
            *hospi->pRxBuffPtr++ = (uint8_t)(data & 0xFFU);
            data >>= 8;
          }
        }
        else
        {
          uint32_t len8 = hospi->RxXferCount;
          data = hospi->Instance->STIGRDLR;
          while (len8--)
          {
            *hospi->pRxBuffPtr++ = (uint8_t)(data & 0xFFU);
            data >>= 8;
          }
        }
      }
      hospi->State = HAL_OSPI_STATE_READY;
    }
    else
    {

    }

    /* SREQ callback */
#if defined (USE_HAL_OSPI_REGISTER_CALLBACKS) && (USE_HAL_OSPI_REGISTER_CALLBACKS == 1U)
    hospi->SREQCallback(hospi);
#else
    HAL_OSPI_SREQCallback(hospi);
#endif /* (USE_HAL_OSPI_REGISTER_CALLBACKS) && (USE_HAL_OSPI_REGISTER_CALLBACKS == 1U) */
  }    
  /* OctoSPI timeout interrupt occurred --------------------------------------*/
  else if (((flag & OSPI_FLAG_RXCRCERR) != 0U) && ((itsource & OSPI_IT_RXCRCERR) != 0U))
  {
    __HAL_OSPI_CLEAR_FLAG(hospi,OSPI_FLAG_RXCRCERR);

    /* RXCRCERR callback */
#if defined (USE_HAL_OSPI_REGISTER_CALLBACKS) && (USE_HAL_OSPI_REGISTER_CALLBACKS == 1U)
    hospi->RXCRCERRCallback(hospi);
#else
    HAL_OSPI_RXCRCERRCallback(hospi);
#endif /* (USE_HAL_OSPI_REGISTER_CALLBACKS) && (USE_HAL_OSPI_REGISTER_CALLBACKS == 1U) */
  }    
  /* OctoSPI timeout interrupt occurred --------------------------------------*/
  else if (((flag & OSPI_FLAG_RXCRCV) != 0U) && ((itsource & OSPI_IT_RXCRCV) != 0U))
  {
    __HAL_OSPI_CLEAR_FLAG(hospi,OSPI_FLAG_RXCRCV);

    /* RXCRCV callback */
#if defined (USE_HAL_OSPI_REGISTER_CALLBACKS) && (USE_HAL_OSPI_REGISTER_CALLBACKS == 1U)
    hospi->RXCRCVCallback(hospi);
#else
    HAL_OSPI_RXCRCVCallback(hospi);
#endif /* (USE_HAL_OSPI_REGISTER_CALLBACKS) && (USE_HAL_OSPI_REGISTER_CALLBACKS == 1U) */
  }    
  /* OctoSPI timeout interrupt occurred --------------------------------------*/
  else if (((flag & OSPI_FLAG_TXCRCB) != 0U) && ((itsource & OSPI_IT_TXCRCB) != 0U))
  {
    __HAL_OSPI_CLEAR_FLAG(hospi,OSPI_FLAG_TXCRCB);

    /* TXCRCB callback */
#if defined (USE_HAL_OSPI_REGISTER_CALLBACKS) && (USE_HAL_OSPI_REGISTER_CALLBACKS == 1U)
    hospi->TXCRCBCallback(hospi);
#else
    HAL_OSPI_TXCRCBCallback(hospi);
#endif /* (USE_HAL_OSPI_REGISTER_CALLBACKS) && (USE_HAL_OSPI_REGISTER_CALLBACKS == 1U) */
  }    
  /* OSPI ECCF interrupt occurred --------------------------------------*/
  else if (((flag & OSPI_FLAG_ECCF) != 0U) && ((itsource & OSPI_IT_ECCF) != 0U))
  {
    __HAL_OSPI_CLEAR_FLAG(hospi,OSPI_FLAG_ECCF);

    /* ECCF callback */
#if defined (USE_HAL_OSPI_REGISTER_CALLBACKS) && (USE_HAL_OSPI_REGISTER_CALLBACKS == 1U)
    hospi->ECCFCallback(hospi);
#else
    HAL_OSPI_ECCFCallback(hospi);
#endif /* (USE_HAL_OSPI_REGISTER_CALLBACKS) && (USE_HAL_OSPI_REGISTER_CALLBACKS == 1U) */
  }  
  else
  {
    /* Nothing to do */
  }
}

/**
  * @brief Sets the command configuration.
  * @param hospi OSPI handle
  * @param cmd  structure that contains the command configuration information
  * @param Timeout  Time out duration
  * @note   This function is used only in Indirect Read or Write Modes
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_OSPI_Command(OSPI_HandleTypeDef *hospi, OSPI_CommandTypeDef *cmd, uint32_t Timeout)
{
  HAL_StatusTypeDef status = HAL_OK;
  uint32_t tickstart = HAL_GetTick();

  assert_param(IS_OSPI_ACCESS_MODE(cmd->AccessMode));
  assert_param(IS_OSPI_TRANSFER_FORMAT(cmd->TransferFormat));
  assert_param(IS_OSPI_INSTRUCTION_MODE(cmd->InstructionMode));
  assert_param(IS_OSPI_INSTRUCTION(cmd->Instruction));
  assert_param(IS_OSPI_INSTRUCTION_SIZE(cmd->InstructionSize));
  assert_param(IS_OSPI_ADDRESS_MODE(cmd->AddressMode));
  assert_param(IS_OSPI_ADDRESS_SIZE(cmd->AddressSize));
  assert_param(IS_OSPI_ALTERNATE_BYTES_MODE(cmd->AlternateByteMode));
  assert_param(IS_OSPI_ALTERNATE_BYTE(cmd->AlternateByte));
  assert_param(IS_OSPI_DUMMY_CYCLES(cmd->DummyCycles));
  assert_param(IS_OSPI_DATA_MODE(cmd->DataMode));
  assert_param(IS_OSPI_DQS_MODE(cmd->DQSMode));
  assert_param(IS_OSPI_DDR_MODE(cmd->DdrMode)); 

  /* Process locked */
  __HAL_LOCK(hospi);

  if(hospi->State == HAL_OSPI_STATE_READY)
  {
    hospi->ErrorCode = HAL_OSPI_ERROR_NONE;

    /* Update OSPI state */
    hospi->State = HAL_OSPI_STATE_BUSY;

    status = OSPI_WaitIdleUntilTimeout(hospi, tickstart, Timeout);
    
    if (status == HAL_OK)
    {
      /* Call the configuration function  */
      OSPI_Config(hospi, cmd);

      if (cmd->DataMode == OSPI_DATA_NONE)
      {
        /* Wait Idle */
        status = OSPI_WaitIdleUntilTimeout(hospi, tickstart, Timeout);

        if (status == HAL_OK)
        {
          /* Update OSPI state */
          hospi->State = HAL_OSPI_STATE_READY;
        }          
      }
      else
      {
        hospi->State = HAL_OSPI_STATE_READY;            
      }
    }
  }
  else
  {
    status = HAL_BUSY;
  }

  /* Process unlocked */
  __HAL_UNLOCK(hospi);

  /* Return function status */
  return status;
}

/**
  * @brief Stig configuration.
  * @param hospi OSPI handle
  * @param cmd  structure that contains the command configuration information
  * @retval HAL status
  */
static void HAL_OSPI_StigConfig(OSPI_HandleTypeDef *hospi, OSPI_StigCommandTypeDef *cmd)
{
  /* Command Set */
  if(cmd->InstructionSize == OSPI_INSTRUCTION_16_BITS)
  {
    SET_BIT(hospi->Instance->CFGR,OSPI_CFGR_DBOEN);

    /* Set STIG Command */
    MODIFY_REG(hospi->Instance->STIGCCR,OSPI_STIGCCR_OCMD,((cmd->Instruction>>8)&0xff)<<OSPI_STIGCCR_OCMD_Pos); 
   
    MODIFY_REG(hospi->Instance->OELR,OSPI_OELR_ESOPC,((cmd->Instruction)&0xff)<<OSPI_OELR_ESOPC_Pos);
  }
  else
  {
    CLEAR_BIT(hospi->Instance->CFGR,OSPI_CFGR_DBOEN);

    /* Set STIG Command */
    MODIFY_REG(hospi->Instance->STIGCCR,OSPI_STIGCCR_OCMD,cmd->Instruction<<OSPI_STIGCCR_OCMD_Pos); 
  }
 
  if(cmd->TransferFormat == OSPI_TRANSFER_FORMAT_SINGLE)
  {      
    /* Set Instruction Mode */
    MODIFY_REG(hospi->Instance->DIRCFGR,OSPI_DIRCFGR_ITYPE,0x00000000);
  }
  else if (cmd->TransferFormat == OSPI_TRANSFER_FORMAT_DUAL)
  {
    MODIFY_REG(hospi->Instance->DIRCFGR,OSPI_DIRCFGR_ITYPE,OSPI_DIRCFGR_ITYPE_0);
  }
  else if (cmd->TransferFormat == OSPI_TRANSFER_FORMAT_QUAD)
  {
    MODIFY_REG(hospi->Instance->DIRCFGR,OSPI_DIRCFGR_ITYPE,OSPI_DIRCFGR_ITYPE_1);
  }
  else if  (cmd->TransferFormat == OSPI_TRANSFER_FORMAT_OCTAL)
  {
    MODIFY_REG(hospi->Instance->DIRCFGR,OSPI_DIRCFGR_ITYPE,OSPI_DIRCFGR_ITYPE);
  }
  else
  {

  }

  /* Address Set */
  if(cmd->AddressEnable == DISABLE)
  {
    CLEAR_BIT(hospi->Instance->STIGCCR,OSPI_STIGCCR_CAEN);
  }
  else
  {
    SET_BIT(hospi->Instance->STIGCCR,OSPI_STIGCCR_CAEN);      
    if(cmd->AddressSize == OSPI_ADDRESS_8_BITS)
    {
      MODIFY_REG(hospi->Instance->STIGCCR,OSPI_STIGCCR_ADBYTES,0x00000000);
    }
    else if(cmd->AddressSize == OSPI_ADDRESS_16_BITS)
    {
      MODIFY_REG(hospi->Instance->STIGCCR,OSPI_STIGCCR_ADBYTES,OSPI_STIGCCR_ADBYTES_0);
    }
    else if(cmd->AddressSize == OSPI_ADDRESS_24_BITS)
    {
      MODIFY_REG(hospi->Instance->STIGCCR,OSPI_STIGCCR_ADBYTES,OSPI_STIGCCR_ADBYTES_1);
    }
    else if(cmd->AddressSize == OSPI_ADDRESS_32_BITS)
    {
      MODIFY_REG(hospi->Instance->STIGCCR,OSPI_STIGCCR_ADBYTES,OSPI_STIGCCR_ADBYTES);
    }    
    WRITE_REG(hospi->Instance->STIGCAR,cmd->Address);
  }
  
  /* DTR Set */
  if(cmd->DdrMode == OSPI_DDR_CMD_ADDR_DATA)
  {
    SET_BIT(hospi->Instance->CFGR,OSPI_CFGR_DTREN);
    SET_BIT(hospi->Instance->DIRCFGR,OSPI_DIRCFGR_DDREN);
  }
  else if(cmd->DdrMode == OSPI_DDR_ADDR_DATA)  
  {
    CLEAR_BIT(hospi->Instance->CFGR,OSPI_CFGR_DTREN);
    SET_BIT(hospi->Instance->DIRCFGR,OSPI_DIRCFGR_DDREN);
  }
  else
  {
    CLEAR_BIT(hospi->Instance->CFGR,OSPI_CFGR_DTREN);
    CLEAR_BIT(hospi->Instance->DIRCFGR,OSPI_DIRCFGR_DDREN);    
  }

  if(cmd->DataMode == OSPI_DATA_READ)
  {
     SET_BIT(hospi->Instance->STIGCCR,OSPI_STIGCCR_RDEN);   
     CLEAR_BIT(hospi->Instance->STIGCCR,OSPI_STIGCCR_WDEN);

     if(cmd->NbData > 8)
     {
       SET_BIT( hospi->Instance->STIGCCR,OSPI_STIGCCR_SMBEN);
     }
     else
     {
       MODIFY_REG(hospi->Instance->STIGCCR,OSPI_STIGCCR_RDNB,(cmd->NbData-1)<<OSPI_STIGCCR_RDNB_Pos);
       CLEAR_BIT( hospi->Instance->STIGCCR,OSPI_STIGCCR_SMBEN);
     }

     MODIFY_REG(hospi->Instance->STIGCCR,OSPI_STIGCCR_DUMMY,cmd->DummyCycles<<OSPI_STIGCCR_DUMMY_Pos);
     
     if(cmd->AlternateByteMode == OSPI_ALTERNATE_BYTES_DISABLE)
     {
       CLEAR_BIT(hospi->Instance->STIGCCR,OSPI_STIGCCR_MBEN);
     }
     else
     {
       SET_BIT(hospi->Instance->STIGCCR,OSPI_STIGCCR_MBEN); 
       
       MODIFY_REG(hospi->Instance->MBCFGR,OSPI_MBCFGR_MODE,cmd->AlternateByte);           
     }  
     
     if(cmd->AdaptedLoopBackBypass == ENABLE)
     {
       SET_BIT(hospi->Instance->RDCCFGR,OSPI_RDCCFGR_BYPASS);
     }
     else
     {
       CLEAR_BIT(hospi->Instance->RDCCFGR,OSPI_RDCCFGR_BYPASS);          
     }
  
     MODIFY_REG(hospi->Instance->RDCCFGR,OSPI_RDCCFGR_DQSEN,cmd->DQSMode);
     MODIFY_REG(hospi->Instance->RDCCFGR,OSPI_RDCCFGR_SESEL,cmd->SampleEdge);
  }
  else if(cmd->DataMode == OSPI_DATA_WRITE)
  {
     CLEAR_BIT(hospi->Instance->STIGCCR,OSPI_STIGCCR_RDEN);  
     SET_BIT(hospi->Instance->STIGCCR,OSPI_STIGCCR_WDEN);
     MODIFY_REG(hospi->Instance->STIGCCR,OSPI_STIGCCR_WDNB,(cmd->NbData-1)<<OSPI_STIGCCR_WDNB_Pos);
  }
  else if(cmd->DataMode == OSPI_DATA_NONE)
  {
     CLEAR_BIT(hospi->Instance->STIGCCR,OSPI_STIGCCR_RDEN);  
     CLEAR_BIT(hospi->Instance->STIGCCR,OSPI_STIGCCR_WDEN);
  }
  else
  {
  }
  MODIFY_REG(hospi->Instance->RDCCFGR,OSPI_RDCCFGR_DDRDLY,cmd->DDRTransmitDelay<<OSPI_RDCCFGR_DDRDLY_Pos);    
}

/**
  * @brief Sets the Stig command configuration.
  * @param hospi OSPI handle
  * @param cmd  structure that contains the command configuration information
  * @param Timeout  Time out duration
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_OSPI_StigCommand(OSPI_HandleTypeDef *hospi, OSPI_StigCommandTypeDef *cmd, uint32_t Timeout)
{
  HAL_StatusTypeDef status = HAL_OK;
  uint32_t tickstart = HAL_GetTick();

  assert_param(IS_OSPI_TRANSFER_FORMAT(cmd->TransferFormat));
  assert_param(IS_OSPI_INSTRUCTION(cmd->Instruction));
  assert_param(IS_OSPI_INSTRUCTION_SIZE(cmd->InstructionSize));
  assert_param(IS_OSPI_ADDRESS_SIZE(cmd->AddressSize));
  assert_param(IS_OSPI_ALTERNATE_BYTES_MODE(cmd->AlternateByteMode));
  assert_param(IS_OSPI_ALTERNATE_BYTE(cmd->AlternateByte));
  assert_param(IS_OSPI_DUMMY_CYCLES(cmd->DummyCycles));
  assert_param(IS_OSPI_DATA_MODE(cmd->DataMode));
  assert_param(IS_OSPI_DQS_MODE(cmd->DQSMode));
  assert_param(IS_OSPI_DDR_MODE(cmd->DdrMode)); 

  /* Process locked */
  __HAL_LOCK(hospi);

  if(hospi->State == HAL_OSPI_STATE_READY)
  {
    hospi->ErrorCode = HAL_OSPI_ERROR_NONE;

    /* Update OSPI state */
    hospi->State = HAL_OSPI_STATE_BUSY;

    status = OSPI_WaitIdleUntilTimeout(hospi, tickstart, hospi->Timeout);
    
    if (status == HAL_OK)
    { 
      HAL_OSPI_StigConfig(hospi, cmd);
      
      if(cmd->DataMode == OSPI_DATA_NONE)
      {
        SET_BIT(hospi->Instance->STIGCCR,OSPI_STIGCCR_ECMD);
      
        while((hospi->Instance->STIGCCR&OSPI_STIGCCR_ECMDSTAT)!=0)
        {
          /* Check for the Timeout */
          if (Timeout != HAL_MAX_DELAY)
          {
            if((Timeout == 0) || ((HAL_GetTick() - tickstart) > Timeout))
            {
              /* Process unlocked */
              __HAL_UNLOCK(hospi);
              hospi->State     = HAL_OSPI_STATE_ERROR;
              hospi->ErrorCode |= HAL_OSPI_ERROR_TIMEOUT;
              return HAL_ERROR;
            }
          }
        }
      }
      else if(cmd->DataMode == OSPI_DATA_WRITE)
      {
        hospi->TxXferCount = cmd->NbData;
        hospi->TxXferSize  = cmd->NbData;     
      }
      else if(cmd->DataMode == OSPI_DATA_READ)
      {
        hospi->RxXferCount = cmd->NbData;
        hospi->RxXferSize  = cmd->NbData;
      }     
      else
      {
      }
      
      status = OSPI_WaitIdleUntilTimeout(hospi, tickstart, hospi->Timeout);
    }
  }

  /* Process unlocked */
  __HAL_UNLOCK(hospi);

  hospi->State = HAL_OSPI_STATE_READY;

  /* Return function status */
  return status;
}


/**
  * @brief Sets the command configuration it.
  * @param hospi OSPI handle
  * @param cmd  structure that contains the command configuration information
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_OSPI_StigCommand_IT(OSPI_HandleTypeDef *hospi, OSPI_StigCommandTypeDef *cmd)
{
  HAL_StatusTypeDef status = HAL_OK;
  uint32_t tickstart = HAL_GetTick();

  assert_param(IS_OSPI_TRANSFER_FORMAT(cmd->TransferFormat));
  assert_param(IS_OSPI_INSTRUCTION(cmd->Instruction));
  assert_param(IS_OSPI_INSTRUCTION_SIZE(cmd->InstructionSize));
  assert_param(IS_OSPI_ADDRESS_SIZE(cmd->AddressSize));
  assert_param(IS_OSPI_ALTERNATE_BYTES_MODE(cmd->AlternateByteMode));
  assert_param(IS_OSPI_ALTERNATE_BYTE(cmd->AlternateByte));
  assert_param(IS_OSPI_DUMMY_CYCLES(cmd->DummyCycles));
  assert_param(IS_OSPI_DATA_MODE(cmd->DataMode));
  assert_param(IS_OSPI_DQS_MODE(cmd->DQSMode));
  assert_param(IS_OSPI_DDR_MODE(cmd->DdrMode)); 

  /* Process locked */
  __HAL_LOCK(hospi);

  if(hospi->State == HAL_OSPI_STATE_READY)
  {
    hospi->ErrorCode = HAL_OSPI_ERROR_NONE;

    /* Update OSPI state */
    hospi->State = HAL_OSPI_STATE_BUSY_COMMAND;

    status = OSPI_WaitIdleUntilTimeout(hospi, tickstart, hospi->Timeout);
    
    if (status == HAL_OK)
    { 
      HAL_OSPI_StigConfig(hospi, cmd);
      
      if(cmd->DataMode == OSPI_DATA_NONE)
      {
        __HAL_OSPI_ENABLE_IT(hospi,OSPI_IT_SREQ);

        /* Process unlocked */
        __HAL_UNLOCK(hospi);
        
        SET_BIT(hospi->Instance->STIGCCR,OSPI_STIGCCR_ECMD);
      }   
      else
      {
      }
    }
  }

  /* Process unlocked */
  __HAL_UNLOCK(hospi);

  /* Return function status */
  return status;
}

/**
  * @brief Transmit an amount of data in stig mode.
  * @param hospi OSPI handle
  * @param pData pointer to data buffer
  * @param Timeout  Time out duration
  * @note   This function is used only in Indirect Write Mode
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_OSPI_StigTransmit(OSPI_HandleTypeDef *hospi, uint8_t *pData, uint32_t Timeout)
{
  HAL_StatusTypeDef status = HAL_OK;
  uint32_t tickstart = HAL_GetTick();
  uint32_t data = 0;

  /* Process locked */
  __HAL_LOCK(hospi);

  if(hospi->State == HAL_OSPI_STATE_READY)
  {
    hospi->ErrorCode = HAL_OSPI_ERROR_NONE;
 
    hospi->State = HAL_OSPI_STATE_BUSY_STIG_TX;

    if(hospi->TxXferCount > 4)
    {
      data = (uint32_t)(*pData++);
      data |= ((uint32_t)(*pData++) << 8);
      data |= ((uint32_t)(*pData++) << 16);
      data |= ((uint32_t)(*pData++) << 24);
      hospi->Instance->STIGWDLR = data;

      data = 0;

      uint32_t len8 = hospi->TxXferCount-4;
 
      for(uint32_t i=0;i<len8;i++)
      {
        data |= ((uint32_t)(*pData++) << (i*8));
      }
      hospi->Instance->STIGWDUR = data;
    }
    else
    {
      uint32_t len8 = hospi->TxXferCount;
 
      for(uint32_t i=0; i<len8; i++)
      {
        data |= ((uint32_t)(*pData++) << (i*8));
      }
      hospi->Instance->STIGWDLR = data;
    }
    SET_BIT(hospi->Instance->STIGCCR,OSPI_STIGCCR_ECMD);
      
    while((hospi->Instance->STIGCCR&OSPI_STIGCCR_ECMDSTAT)!=0)
    {
      /* Check for the Timeout */
      if (Timeout != HAL_MAX_DELAY)
      {
        if((Timeout == 0) || ((HAL_GetTick() - tickstart) > Timeout))
        {
          /* Process unlocked */
          __HAL_UNLOCK(hospi);
          hospi->State     = HAL_OSPI_STATE_ERROR;
          hospi->ErrorCode |= HAL_OSPI_ERROR_TIMEOUT;
          return HAL_ERROR;
        }
      }
    }
    hospi->State = HAL_OSPI_STATE_READY;
  }

  /* Process unlocked */
  __HAL_UNLOCK(hospi);

  return status;
}

/**
  * @brief Receive an amount of data in stig mode
  * @param hospi OSPI handle
  * @param pData pointer to data buffer
  * @param Timeout  Time out duration
  * @note   This function is used only in Indirect Read Mode
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_OSPI_StigReceive(OSPI_HandleTypeDef *hospi, uint8_t *pData, uint32_t Timeout)
{
  HAL_StatusTypeDef status = HAL_OK;
  uint32_t tickstart = HAL_GetTick();
  
  __IO uint32_t data = 0;

  /* Process locked */
  __HAL_LOCK(hospi);

  if(hospi->State == HAL_OSPI_STATE_READY)
  {
    hospi->ErrorCode = HAL_OSPI_ERROR_NONE;

    hospi->State = HAL_OSPI_STATE_BUSY_STIG_RX;

    if((pData != NULL) && (hospi->RxXferCount != 0) && (hospi->RxXferSize != 0) && (hospi->RxXferSize<17))
    {
      hospi->pRxBuffPtr = pData;

      SET_BIT(hospi->Instance->STIGCCR,OSPI_STIGCCR_ECMD);
      
      while((hospi->Instance->STIGCCR&OSPI_STIGCCR_ECMDSTAT)!=0)
      {
        /* Check for the Timeout */
        if (Timeout != HAL_MAX_DELAY)
        {
          if((Timeout == 0) || ((HAL_GetTick() - tickstart) > Timeout))
          {
            hospi->State     = HAL_OSPI_STATE_ERROR;
            hospi->ErrorCode |= HAL_OSPI_ERROR_TIMEOUT;
            return HAL_ERROR;
          }
        }
      }
      if(READ_BIT(hospi->Instance->STIGCCR,OSPI_STIGCCR_SMBEN)!=0)
      {
        for(uint32_t i=0;i<hospi->RxXferCount;i++)
        {
          MODIFY_REG(hospi->Instance->STIGCCMR,OSPI_STIGCCMR_MBADDR,i<<OSPI_STIGCCMR_MBADDR_Pos);
          SET_BIT(hospi->Instance->STIGCCMR,OSPI_STIGCCMR_TMBREQ);
          while(READ_BIT(hospi->Instance->STIGCCMR,OSPI_STIGCCMR_MBRIP)!=0);
          *pData++ = READ_BIT(hospi->Instance->STIGCCMR,OSPI_STIGCCMR_MBDATA)>>OSPI_STIGCCMR_MBDATA_Pos;
        }          
        CLEAR_BIT(hospi->Instance->STIGCCR,OSPI_STIGCCR_SMBEN);
      }
      else
      {
        if(hospi->RxXferCount>4)
        {
          data = hospi->Instance->STIGRDLR;
          *pData++ = (uint8_t)(data & 0xFFU);
          *pData++ = (uint8_t)((data >> 8U) & 0xFFU);
          *pData++ = (uint8_t)((data >> 16U) & 0xFFU);
          *pData++ = (uint8_t)((data >> 24U) & 0xFFU);

          data = hospi->Instance->STIGRDUR;

          uint32_t len8 = hospi->RxXferCount - 4;
          data = hospi->Instance->STIGRDLR;
          while (len8--)
          {
            *pData++ = (uint8_t)(data & 0xFFU);
            data >>= 8;
          }
        }
        else
        {
          uint32_t len8 = hospi->RxXferCount;
          data = hospi->Instance->STIGRDLR;
          while (len8--)
          {
            *pData++ = (uint8_t)(data & 0xFFU);
            data >>= 8;
          }
        }
      }
      
      if(status == HAL_OK)
      {
        /* Update OSPI state */
        hospi->State = HAL_OSPI_STATE_READY;
      }
    }
    else
    {
      hospi->ErrorCode |= HAL_OSPI_ERROR_INVALID_PARAM;
      status = HAL_ERROR;
    }
  }
  else
  {
    status = HAL_BUSY;
  }

  /* Process unlocked */
  __HAL_UNLOCK(hospi);

  return status;
}

/**
  * @brief Transmit an amount of data in stig mode it.
  * @param hospi OSPI handle
  * @param pData pointer to data buffer
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_OSPI_StigTransmit_IT(OSPI_HandleTypeDef *hospi, uint8_t *pData)
{
  HAL_StatusTypeDef status = HAL_OK;
  uint32_t data = 0;

  /* Process locked */
  __HAL_LOCK(hospi);

  if(hospi->State == HAL_OSPI_STATE_READY)
  {
    hospi->ErrorCode = HAL_OSPI_ERROR_NONE;
 
    hospi->State = HAL_OSPI_STATE_BUSY_STIG_TX;

    if((pData != NULL) && (hospi->TxXferCount != 0) && (hospi->TxXferSize != 0) && (hospi->TxXferSize<9))
    {
      if(hospi->TxXferCount > 4)
      {
        data = (uint32_t)(*pData++);
        data |= ((uint32_t)(*pData++) << 8);
        data |= ((uint32_t)(*pData++) << 16);
        data |= ((uint32_t)(*pData++) << 24);
        hospi->Instance->STIGWDLR = data;

        data = 0;

        uint32_t len8 = hospi->TxXferCount-4;
   
        for(uint32_t i=0;i<len8;i++)
        {
          data |=  ((uint32_t)(*pData++) << (i*8));
        }
        hospi->Instance->STIGWDUR = data;
      }
      else
      {
        uint32_t len8 = hospi->TxXferCount;
   
        for(uint32_t i=0;i<len8;i++)
        {
          data |=  ((uint32_t)(*pData++) << (i*8));
        }
        hospi->Instance->STIGWDLR = data;
      }
     
      __HAL_OSPI_ENABLE_IT(hospi,OSPI_IT_SREQ);
       /* Process unlocked */
      __HAL_UNLOCK(hospi); 
      SET_BIT(hospi->Instance->STIGCCR,OSPI_STIGCCR_ECMD);
    }
    else
    {
      hospi->ErrorCode |= HAL_OSPI_ERROR_INVALID_PARAM;
      status = HAL_ERROR;
    }
  }
  else
  {
    status = HAL_BUSY;
  }

  /* Process unlocked */
  __HAL_UNLOCK(hospi);

  return status;
}

/**
  * @brief Receive an amount of data in stig mode it
  * @param hospi OSPI handle
  * @param pData pointer to data buffer
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_OSPI_StigReceive_IT(OSPI_HandleTypeDef *hospi, uint8_t *pData)
{
  HAL_StatusTypeDef status = HAL_OK;
  
  /* Process locked */
  __HAL_LOCK(hospi);

  if(hospi->State == HAL_OSPI_STATE_READY)
  {
    hospi->ErrorCode = HAL_OSPI_ERROR_NONE;

    hospi->State = HAL_OSPI_STATE_BUSY_STIG_RX;

    if((pData != NULL) && (hospi->RxXferCount != 0) && (hospi->RxXferSize != 0) && (hospi->RxXferSize<17))
    {
      hospi->pRxBuffPtr = pData;
      __HAL_OSPI_CLEAR_FLAG(hospi,OSPI_FLAG_SREQ); 
      __HAL_OSPI_ENABLE_IT(hospi,OSPI_IT_SREQ);    

     /* Process unlocked */
     __HAL_UNLOCK(hospi);

     SET_BIT(hospi->Instance->STIGCCR,OSPI_STIGCCR_ECMD);
    }
    else
    {
      hospi->ErrorCode |= HAL_OSPI_ERROR_INVALID_PARAM;
      status = HAL_ERROR;
     /* Process unlocked */
     __HAL_UNLOCK(hospi);
    }
  }
  else
  {
    status = HAL_BUSY;

    /* Process unlocked */
    __HAL_UNLOCK(hospi);
  }



  return status;
}

/**
  * @brief Transmit an amount of data in indirect mode.
  * @param hospi OSPI handle
  * @param pData pointer to data buffer
  * @param Timeout  Time out duration
  * @note   This function is used only in Indirect Write Mode
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_OSPI_Transmit(OSPI_HandleTypeDef *hospi, uint8_t *pData, uint32_t Timeout)
{
  HAL_StatusTypeDef status = HAL_OK;
  uint32_t tickstart = HAL_GetTick();

  /* Process locked */
  __HAL_LOCK(hospi);

  if(hospi->State == HAL_OSPI_STATE_READY)
  {
    hospi->ErrorCode = HAL_OSPI_ERROR_NONE;
    hospi->State = HAL_OSPI_STATE_BUSY_INDIRECT_TX;

    SET_BIT(hospi->Instance->INDWXCR,OSPI_INDWXCR_START);
   
    hospi->pTxBuffPtr = pData;
    while(hospi->TxXferCount > 0)
    {
      if(hospi->TxXferCount >= (0x100-OSPI_RECEIVE_SRAM_SIZE)*4)
      {
        while(READ_BIT(hospi->Instance->SFR,OSPI_SFR_SFIWR) != 0)
        {
          /* Check for the Timeout */
          if (Timeout != HAL_MAX_DELAY)
          {
            if((Timeout == 0) || ((HAL_GetTick() - tickstart) > Timeout))
            {
              hospi->State     = HAL_OSPI_STATE_ERROR;
              hospi->ErrorCode |= HAL_OSPI_ERROR_TIMEOUT;
              return HAL_ERROR;
            }
          }
        }

        OSPI_WriteBuff(hospi, hospi->pTxBuffPtr,(0x100-OSPI_RECEIVE_SRAM_SIZE)*4);

        hospi->pTxBuffPtr  += (0x100-OSPI_RECEIVE_SRAM_SIZE)*4;     
        hospi->TxXferCount -= (0x100-OSPI_RECEIVE_SRAM_SIZE)*4;
      }
      else
      {
        while(READ_BIT(hospi->Instance->SFR,OSPI_SFR_SFIWR) != 0)
        {
          /* Check for the Timeout */
          if (Timeout != HAL_MAX_DELAY)
          {
            if((Timeout == 0) || ((HAL_GetTick() - tickstart) > Timeout))
            {
              hospi->State     = HAL_OSPI_STATE_ERROR;
              hospi->ErrorCode |= HAL_OSPI_ERROR_TIMEOUT;
              return HAL_ERROR;
            }
          }
        }

        OSPI_WriteBuff(hospi, hospi->pTxBuffPtr, hospi->TxXferCount);

        hospi->pTxBuffPtr  += hospi->TxXferCount;     
        hospi->TxXferCount = 0;

      }
    }
  }

  while(READ_BIT(hospi->Instance->SFR,OSPI_SFR_SFIWR) !=0 )
  {
    /* Check for the Timeout */
    if (Timeout != HAL_MAX_DELAY)
    {
      if((Timeout == 0) || ((HAL_GetTick() - tickstart) > Timeout))
      {
        hospi->State     = HAL_OSPI_STATE_ERROR;
        hospi->ErrorCode |= HAL_OSPI_ERROR_TIMEOUT;

        /* Process unlocked */
        __HAL_UNLOCK(hospi);

        return HAL_ERROR;
      }
    }
  }
  status = OSPI_WaitIdleUntilTimeout(hospi, tickstart, hospi->Timeout);
   
  hospi->State = HAL_OSPI_STATE_READY;

  /* Process unlocked */
  __HAL_UNLOCK(hospi);

  return status;
}



/**
  * @brief Receive an amount of data in indirect mode
  * @param hospi OSPI handle
  * @param pData pointer to data buffer
  * @param Timeout  Time out duration
  * @note   This function is used only in Indirect Read Mode
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_OSPI_Receive(OSPI_HandleTypeDef *hospi, uint8_t *pData, uint32_t Timeout)
{
  HAL_StatusTypeDef status = HAL_OK;
  uint32_t tickstart = HAL_GetTick();

  /* Process locked */
  __HAL_LOCK(hospi);

  if(hospi->State == HAL_OSPI_STATE_READY)
  {
    hospi->ErrorCode = HAL_OSPI_ERROR_NONE;

    if((pData != NULL) && (hospi->RxXferCount != 0) && (hospi->RxXferSize != 0))
    {
      /* Update state */
      hospi->State = HAL_OSPI_STATE_BUSY_INDIRECT_RX;

      hospi->pRxBuffPtr = pData;
   
      SET_BIT(hospi->Instance->INDRXCR,OSPI_INDRXCR_START);

      if(status == HAL_OK)
      {   
        while(hospi->RxXferCount != 0)
        {
          if(hospi->RxXferCount >= (OSPI_RECEIVE_SRAM_SIZE*4))
          {
            while(READ_BIT(hospi->Instance->SFR,OSPI_SFR_SFIRD) != OSPI_RECEIVE_SRAM_SIZE)
            {
              /* Check for the Timeout */
              if (Timeout != HAL_MAX_DELAY)
              {
                if((Timeout == 0) || ((HAL_GetTick() - tickstart) > Timeout))
                {
                  hospi->State     = HAL_OSPI_STATE_ERROR;
                  hospi->ErrorCode |= HAL_OSPI_ERROR_TIMEOUT;
                  return HAL_ERROR;
                }
              }
            }
            OSPI_ReadBuff(hospi, hospi->pRxBuffPtr, OSPI_RECEIVE_SRAM_SIZE * 4);
            hospi->pRxBuffPtr += (OSPI_RECEIVE_SRAM_SIZE*4);
            hospi->RxXferCount = hospi->RxXferCount-(OSPI_RECEIVE_SRAM_SIZE*4);
          }
          else
          {
            if((hospi->RxXferCount%4)==0)
            {
              while(READ_BIT(hospi->Instance->SFR,OSPI_SFR_SFIRD) != (hospi->RxXferCount/4))
              {
                /* Check for the Timeout */
                if (Timeout != HAL_MAX_DELAY)
                {
                  if((Timeout == 0) || ((HAL_GetTick() - tickstart) > Timeout))
                  {
                    hospi->State     = HAL_OSPI_STATE_ERROR;
                    hospi->ErrorCode |= HAL_OSPI_ERROR_TIMEOUT;

                    /* Process unlocked */
                    __HAL_UNLOCK(hospi);

                    return HAL_ERROR;
                  }
                }
              }
            }
            else
            {
              while(READ_BIT(hospi->Instance->SFR,OSPI_SFR_SFIRD) != ((hospi->RxXferCount/4)+1))
              {
                /* Check for the Timeout */
                if (Timeout != HAL_MAX_DELAY)
                {
                  if((Timeout == 0) || ((HAL_GetTick() - tickstart) > Timeout))
                  {
                    hospi->State     = HAL_OSPI_STATE_ERROR;
                    hospi->ErrorCode |= HAL_OSPI_ERROR_TIMEOUT;

                    /* Process unlocked */
                    __HAL_UNLOCK(hospi);

                    return HAL_ERROR;
                  }
                }
              }
            }
            OSPI_ReadBuff(hospi, hospi->pRxBuffPtr, hospi->RxXferCount);
            hospi->pRxBuffPtr += hospi->RxXferCount;
            hospi->RxXferCount = 0;
          }
        }
      }
      
      if(status == HAL_OK)
      {
        /* Update OSPI state */
        hospi->State = HAL_OSPI_STATE_READY;
      }
    }
    else
    {
      hospi->ErrorCode |= HAL_OSPI_ERROR_INVALID_PARAM;
      status = HAL_ERROR;
    }
  }
  else
  {
    status = HAL_BUSY;
  }

  /* Process unlocked */
  __HAL_UNLOCK(hospi);

  return status;
}

/**
  * @brief Legacy Transmit Receive
  * @param hospi OSPI handle
  * @param pTxData pointer to data buffer
  * @param pRxData pointer to data buffer
  * @param Size Size to Transmit Receive
  * @param Timeout  Time out duration
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_OSPI_LegacyTransmitReceive(OSPI_HandleTypeDef *hospi, uint8_t *pTxData, uint8_t *pRxData, uint16_t Size,
                                          uint32_t Timeout)
{
  if((Size > 32) || (Size%4 != 0) || (Size == 0))
  {
    return HAL_ERROR;
  }

  HAL_StatusTypeDef status = HAL_OK;
  uint32_t tickstart = HAL_GetTick();

  SET_BIT(OSPI->CFGR,OSPI_CFGR_DACEN);
  SET_BIT(OSPI->CFGR,OSPI_CFGR_LIMEN);

  /* Process locked */
  __HAL_LOCK(hospi);

  __HAL_OSPI_ENABLE_IT(hospi,OSPI_IT_RXFF);
  __HAL_OSPI_ENABLE_IT(hospi,OSPI_IT_RXNE);
  __HAL_OSPI_ENABLE_IT(hospi,OSPI_IT_TXFF);
  __HAL_OSPI_ENABLE_IT(hospi,OSPI_IT_TXNF);

  __HAL_OSPI_CLEAR_FLAG(hospi,OSPI_FLAG_RXFF);
  __HAL_OSPI_CLEAR_FLAG(hospi,OSPI_FLAG_RXNE);
  __HAL_OSPI_CLEAR_FLAG(hospi,OSPI_FLAG_TXFF);
  __HAL_OSPI_CLEAR_FLAG(hospi,OSPI_FLAG_TXNF);


  WRITE_REG(hospi->Instance->TXTR,0);
  WRITE_REG(hospi->Instance->RXTR,Size-1);

  if(hospi->State == HAL_OSPI_STATE_READY)
  {
    hospi->State = HAL_OSPI_STATE_BUSY_LEGACY;
    hospi->ErrorCode = HAL_OSPI_ERROR_NONE;
 
    for(int i=0;i<Size/4;i++)
    {    
      *(uint32_t *)(OSPI_DEVICE_BASE) = *(uint32_t *)pTxData;
      pTxData+=4;
    }
   
    OSPI_WaitFlagStateUntilTimeout(hospi,OSPI_FLAG_RXNE,SET,tickstart,Timeout);

    for(int i=0;i<Size/4;i++)
    {   
      *(uint32_t *)pRxData  = *(uint32_t *)(OSPI_DEVICE_BASE);
      pRxData+=4;
    }
  }

  __HAL_OSPI_CLEAR_FLAG(hospi,OSPI_FLAG_RXFF);
  __HAL_OSPI_CLEAR_FLAG(hospi,OSPI_FLAG_RXNE);
  __HAL_OSPI_CLEAR_FLAG(hospi,OSPI_FLAG_TXFF);
  __HAL_OSPI_CLEAR_FLAG(hospi,OSPI_FLAG_TXNF);

  __HAL_OSPI_DISABLE_IT(hospi,OSPI_IT_RXFF);
  __HAL_OSPI_DISABLE_IT(hospi,OSPI_IT_RXNE);
  __HAL_OSPI_DISABLE_IT(hospi,OSPI_IT_TXFF);
  __HAL_OSPI_DISABLE_IT(hospi,OSPI_IT_TXNF);

   hospi->State = HAL_OSPI_STATE_READY;

  /* Process unlocked */
  __HAL_UNLOCK(hospi);

  return status;
}


/**
  * @brief Legacy Transmit Receive In IT
  * @param hospi OSPI handle
  * @param pTxData pointer to data buffer
  * @param pRxData pointer to data buffer
  * @param Size  Size to Transmit Receive
  * @note   This function is used only in Indirect Write Mode
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_OSPI_LegacyTransmitReceive_IT(OSPI_HandleTypeDef *hospi, uint8_t *pTxData, uint8_t *pRxData, uint16_t Size)
{
  if((Size > 32) || (Size%4 != 0) || (Size == 0))
  {
    return HAL_ERROR;
  }

  HAL_StatusTypeDef status = HAL_OK;

  hospi->pRxBuffPtr = pRxData;
  hospi->RxXferSize = Size;

  SET_BIT(OSPI->CFGR,OSPI_CFGR_DACEN);
  SET_BIT(OSPI->CFGR,OSPI_CFGR_LIMEN);

  /* Process locked */
  __HAL_LOCK(hospi);

  __HAL_OSPI_CLEAR_FLAG(hospi,OSPI_FLAG_RXFF);
  __HAL_OSPI_CLEAR_FLAG(hospi,OSPI_FLAG_RXNE);
  __HAL_OSPI_CLEAR_FLAG(hospi,OSPI_FLAG_TXFF);
  __HAL_OSPI_CLEAR_FLAG(hospi,OSPI_FLAG_TXNF);
  
  __HAL_OSPI_ENABLE_IT(hospi,OSPI_IT_RXNE);

  WRITE_REG(hospi->Instance->TXTR,0);
  WRITE_REG(hospi->Instance->RXTR,Size-1);

  if(hospi->State == HAL_OSPI_STATE_READY)
  {
    hospi->State = HAL_OSPI_STATE_BUSY_LEGACY;
    hospi->ErrorCode = HAL_OSPI_ERROR_NONE;
 
    for(int i=0;i<Size/4;i++)
    {    
      *(uint32_t *)(OSPI_DEVICE_BASE) = *(uint32_t *)pTxData;
      pTxData+=4;
    }
  }
  /* Process unlocked */
  __HAL_UNLOCK(hospi);

  return status;
}


/**
  * @brief  Send an amount of data in interrupt mode
  * @param  hospi OSPI handle
  * @param  pData pointer to data buffer
  * @note   This function is used only in Indirect Write Mode
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_OSPI_Transmit_IT(OSPI_HandleTypeDef *hospi, uint8_t *pData)
{
  HAL_StatusTypeDef status = HAL_OK;

  /* Process locked */
  __HAL_LOCK(hospi);

  if(hospi->State == HAL_OSPI_STATE_READY)
  {
    hospi->ErrorCode = HAL_OSPI_ERROR_NONE;

    if((pData != NULL) && (hospi->TxXferCount != 0) && (hospi->TxXferSize != 0))
    {
      /* Update state */
      hospi->State = HAL_OSPI_STATE_BUSY_INDIRECT_TX;

      hospi->pTxBuffPtr = pData;

      WRITE_REG(hospi->Instance->INDWXWM, 0x1);

      __HAL_OSPI_CLEAR_FLAG(hospi,OSPI_FLAG_IXLB); 
      __HAL_OSPI_ENABLE_IT(hospi,OSPI_IT_IXLB);

      /* Process unlocked */
      __HAL_UNLOCK(hospi);

      SET_BIT(hospi->Instance->INDWXCR,OSPI_INDWXCR_START);
    }
    else
    {
      hospi->ErrorCode |= HAL_OSPI_ERROR_INVALID_PARAM;
      status = HAL_ERROR;

      /* Process unlocked */
      __HAL_UNLOCK(hospi);
    }
  }
  else
  {
    status = HAL_BUSY;

    /* Process unlocked */
    __HAL_UNLOCK(hospi);
  }

  return status;
}

/**
  * @brief  Receive an amount of data in no-blocking mode with Interrupt
  * @param  hospi OSPI handle
  * @param  pData pointer to data buffer
  * @note   This function is used only in Indirect Read Mode
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_OSPI_Receive_IT(OSPI_HandleTypeDef *hospi, uint8_t *pData)
{
  HAL_StatusTypeDef status = HAL_OK;

  /* Process locked */
  __HAL_LOCK(hospi);

  if(hospi->State == HAL_OSPI_STATE_READY)
  {
    hospi->ErrorCode = HAL_OSPI_ERROR_NONE;

    if((pData != NULL) && (hospi->RxXferCount != 0) && (hospi->RxXferSize != 0))
    {
      hospi->pRxBuffPtr = pData;
 
      /* Update state */
      hospi->State = HAL_OSPI_STATE_BUSY_INDIRECT_RX;

      __HAL_OSPI_CLEAR_FLAG(hospi,OSPI_FLAG_IXLB);
      __HAL_OSPI_ENABLE_IT(hospi, OSPI_IT_IXLB);

      WRITE_REG(hospi->Instance->INDRXWM, OSPI_RECEIVE_SRAM_SIZE*4);

      /* Process unlocked */
      __HAL_UNLOCK(hospi);

      SET_BIT(hospi->Instance->INDRXCR,OSPI_INDRXCR_START);
    }
    else
    {
      hospi->ErrorCode |= HAL_OSPI_ERROR_INVALID_PARAM;
      status = HAL_ERROR;

      /* Process unlocked */
      __HAL_UNLOCK(hospi);
    }
  }
  else
  {
    status = HAL_BUSY;

    /* Process unlocked */
    __HAL_UNLOCK(hospi);
  }

  return status;
}

/**
  * @brief  Sends an amount of data in non blocking mode with DMA.
  * @param  hospi OSPI handle
  * @param  pData pointer to data buffer
  * @note   This function is used only in Indirect Write Mode
  * @note   If DMA peripheral access is configured as halfword, the number
  *         of data and the fifo threshold should be aligned on halfword
  * @note   If DMA peripheral access is configured as word, the number
  *         of data and the fifo threshold should be aligned on word
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_OSPI_Transmit_DMA(OSPI_HandleTypeDef *hospi, uint8_t *pData)
{
  HAL_StatusTypeDef status = HAL_OK;
  
  /* Process locked */
  __HAL_LOCK(hospi);

  if(hospi->State == HAL_OSPI_STATE_READY)
  {
    /* Clear the error code */
    hospi->ErrorCode = HAL_OSPI_ERROR_NONE;

    if((pData != NULL) && (hospi->TxXferCount != 0) && (hospi->TxXferSize != 0))
    {
      if(hospi->hdmatx->hdmax != NULL)
      {
        /* Configure counters of the handle */
        if ((hospi->hdmatx->hdmax->Init.DstWidth == DMAX_DST_WIDTH_64BITS) && ((hospi->TxXferSize % 8U) == 0U))
        {
          hospi->TxXferCount = (hospi->TxXferSize >> 3U);
          MODIFY_REG(hospi->Instance->DMACFGR,OSPI_DMACFGR_BBYTES,OSPI_DMACFGR_BBYTES_1 | OSPI_DMACFGR_BBYTES_0);
        }
        /* Configure counters of the handle */
        else if ((hospi->hdmatx->hdmax->Init.DstWidth == DMAX_DST_WIDTH_32BITS) && ((hospi->TxXferSize % 4U) == 0U))
        {
          hospi->TxXferCount = (hospi->TxXferSize >> 2U);
          MODIFY_REG(hospi->Instance->DMACFGR,OSPI_DMACFGR_BBYTES,OSPI_DMACFGR_BBYTES_1);
        }
        else if((hospi->hdmatx->hdmax->Init.DstWidth == DMAX_DST_WIDTH_16BITS)&&((hospi->TxXferSize % 2U) == 0U) )
        {
          hospi->TxXferCount = (hospi->TxXferSize >> 1U );    
          MODIFY_REG(hospi->Instance->DMACFGR,OSPI_DMACFGR_BBYTES,OSPI_DMACFGR_BBYTES_0);
        }    
        else if(hospi->hdmatx->hdmax->Init.DstWidth == DMAX_DST_WIDTH_8BITS)
        {
          hospi->TxXferCount = (hospi->TxXferSize);
          MODIFY_REG(hospi->Instance->DMACFGR,OSPI_DMACFGR_BBYTES,0);
        }      
        else
        {
          /* The number of data is not aligned on word
          => no transfer possible with DMA peripheral access configured as word */
          hospi->ErrorCode |= HAL_OSPI_ERROR_INVALID_PARAM;
          status = HAL_ERROR;

          /* Process unlocked */
          __HAL_UNLOCK(hospi);
        }
      }
      else
      {
        /* Configure counters of the handle */
        if ((hospi->hdmatx->hdmah->Init.DstWidth == DMAH_DST_WIDTH_WORD) && ((hospi->TxXferSize % 4U) == 0U))
        {
          hospi->TxXferCount = (hospi->TxXferSize >> 2U);
          MODIFY_REG(hospi->Instance->DMACFGR,OSPI_DMACFGR_BBYTES,OSPI_DMACFGR_BBYTES_1);
        }
        else if((hospi->hdmatx->hdmah->Init.DstWidth == DMAH_DST_WIDTH_HALFWORD)&&((hospi->TxXferSize % 2U) == 0U) )
        {
          hospi->TxXferCount = (hospi->TxXferSize >> 1U );     
          MODIFY_REG(hospi->Instance->DMACFGR,OSPI_DMACFGR_BBYTES,OSPI_DMACFGR_BBYTES_0);
        }    
        else if(hospi->hdmatx->hdmah->Init.DstWidth == DMAH_DST_WIDTH_BYTE)
        {
          hospi->TxXferCount = (hospi->TxXferSize);
          MODIFY_REG(hospi->Instance->DMACFGR,OSPI_DMACFGR_BBYTES,0);
        }      
        else
        {
          /* The number of data is not aligned on word
          => no transfer possible with DMA peripheral access configured as word */
          hospi->ErrorCode |= HAL_OSPI_ERROR_INVALID_PARAM;
          status = HAL_ERROR;

          /* Process unlocked */
          __HAL_UNLOCK(hospi);
        }
      }
     
      if (status == HAL_OK)
      {
        /* Update state */
        hospi->State = HAL_OSPI_STATE_BUSY_INDIRECT_TX;

        /* Configure size and pointer of the handle */
        hospi->TxXferSize = hospi->TxXferCount;
        hospi->pTxBuffPtr = pData;

        if(hospi->hdmatx->hdmax != NULL)
        {
          /* Set the OSPI DMA transfer complete callback */
          hospi->hdmatx->hdmax->XferCpltCallback            = OSPI_DMAXTxCplt;

          /* Set the OSPI DMA Block transfer complete callback */
          hospi->hdmatx->hdmax->XferBlockCpltCallback       = OSPI_DMAXTxBlockCplt;

          /* Set the DMA error callback */
          hospi->hdmatx->hdmax->XferErrorCallback           = OSPI_DMAXError;

          /* Set the DMA abort callback */
          hospi->hdmatx->hdmax->XferAbortCallback           = NULL;
        }
        else
        {
          /* Set the OSPI DMA transfer complete callback */
          hospi->hdmatx->hdmah->XferCpltCallback            = OSPI_DMAHTxCplt;

          /* Set the OSPI DMA Half Block transfer Half complete callback */
          hospi->hdmatx->hdmah->XferHalfBlockCpltCallback   = OSPI_DMAHTxHalfBlockCplt;

          /* Set the OSPI DMA Block transfer complete callback */
          hospi->hdmatx->hdmah->XferBlockCpltCallback       = OSPI_DMAHTxBlockCplt;
          
          /* Set the DMA error callback */
          hospi->hdmatx->hdmah->XferErrorCallback           = OSPI_DMAHError;

          /* Set the DMA abort callback */
          hospi->hdmatx->hdmah->XferAbortCallback           = NULL;
        }

        __HAL_OSPI_ENABLE_IT(hospi,OSPI_IT_IOD);

        SET_BIT(hospi->Instance->CFGR, OSPI_CFGR_DMAEN);
        SET_BIT(hospi->Instance->INDWXCR,OSPI_INDWXCR_START);

        /* Enable the OSPI transmit DMA */
        if(HAL_DMA_Start_IT(hospi->hdmatx, (uint32_t)pData, OSPI_DEVICE_BASE, hospi->TxXferCount) == HAL_OK)
        {
          /* Process unlocked */
          __HAL_UNLOCK(hospi);

        }
        else
        {
          status = HAL_ERROR;
          hospi->ErrorCode |= HAL_OSPI_ERROR_DMA;
          hospi->State = HAL_OSPI_STATE_READY;

          /* Process unlocked */
          __HAL_UNLOCK(hospi);
        }
      }
    }
    else
    {
      status = HAL_ERROR;
      hospi->ErrorCode |= HAL_OSPI_ERROR_INVALID_PARAM;

      /* Process unlocked */
      __HAL_UNLOCK(hospi);
    }
  }
  else
  {
    status = HAL_BUSY;

    /* Process unlocked */
    __HAL_UNLOCK(hospi);
  }

  return status;
}

/**
  * @brief  Receives an amount of data in non blocking mode with DMA.
  * @param  hospi OSPI handle
  * @param  pData pointer to data buffer.
  * @note   This function is used only in Indirect Read Mode
  * @note   If DMA peripheral access is configured as halfword, the number
  *         of data and the fifo threshold should be aligned on halfword
  * @note   If DMA peripheral access is configured as word, the number
  *         of data and the fifo threshold should be aligned on word
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_OSPI_Receive_DMA(OSPI_HandleTypeDef *hospi, uint8_t *pData)
{
  HAL_StatusTypeDef status = HAL_OK;

  /* Process locked */
  __HAL_LOCK(hospi);

  if(hospi->State == HAL_OSPI_STATE_READY)
  {
    /* Clear the error code */
    hospi->ErrorCode = HAL_OSPI_ERROR_NONE;

    if((pData != NULL) && (hospi->RxXferCount != 0) && (hospi->RxXferSize != 0))
    {
      if(hospi->hdmarx->hdmax != NULL)
      {
        /* Configure counters of the handle */
        if ((hospi->hdmarx->hdmax->Init.SrcWidth == DMAX_SRC_WIDTH_64BITS) && ((hospi->RxXferSize % 8U) == 0U))
        {
          hospi->RxXferCount = (hospi->RxXferSize >> 3U);
          MODIFY_REG(hospi->Instance->DMACFGR,OSPI_DMACFGR_BBYTES,OSPI_DMACFGR_BBYTES_1 | OSPI_DMACFGR_BBYTES_0);
        }
        /* Configure counters of the handle */
        else if ((hospi->hdmarx->hdmax->Init.SrcWidth == DMAX_SRC_WIDTH_32BITS) && ((hospi->RxXferSize % 4U) == 0U))
        {
          hospi->RxXferCount = (hospi->RxXferSize >> 2U);
          MODIFY_REG(hospi->Instance->DMACFGR,OSPI_DMACFGR_BBYTES,OSPI_DMACFGR_BBYTES_1);
        }
        /* Configure counters of the handle */
        else if ((hospi->hdmarx->hdmax->Init.SrcWidth == DMAX_SRC_WIDTH_16BITS) && ((hospi->RxXferSize % 2U) == 0U))
        {
          hospi->RxXferCount = (hospi->RxXferSize >> 1U);
          MODIFY_REG(hospi->Instance->DMACFGR,OSPI_DMACFGR_BBYTES,OSPI_DMACFGR_BBYTES_0);
        }
        /* Configure counters of the handle */
        else if (hospi->hdmarx->hdmax->Init.SrcWidth == DMAX_SRC_WIDTH_8BITS)
        {
          hospi->RxXferCount = hospi->RxXferSize;
          MODIFY_REG(hospi->Instance->DMACFGR,OSPI_DMACFGR_BBYTES,0);
        } 
        else
        {
          /* The number of data is not aligned on word
             => no transfer possible with DMA peripheral access configured as word */
          hospi->ErrorCode |= HAL_OSPI_ERROR_INVALID_PARAM;
          status = HAL_ERROR;

          /* Process unlocked */
          __HAL_UNLOCK(hospi);
        }
      }
      else
      {
        /* Configure counters of the handle */
        if ((hospi->hdmarx->hdmah->Init.SrcWidth == DMAH_SRC_WIDTH_WORD) && ((hospi->RxXferSize % 4U) == 0U))
        {
          hospi->RxXferCount = (hospi->RxXferSize >> 2U);
          MODIFY_REG(hospi->Instance->DMACFGR,OSPI_DMACFGR_BBYTES,OSPI_DMACFGR_BBYTES_1);
        }
        /* Configure counters of the handle */
        else if ((hospi->hdmarx->hdmah->Init.SrcWidth == DMAH_SRC_WIDTH_HALFWORD) && ((hospi->RxXferSize % 2U) == 0U))
        {
          hospi->RxXferCount = (hospi->RxXferSize >> 1U);
          MODIFY_REG(hospi->Instance->DMACFGR,OSPI_DMACFGR_BBYTES,OSPI_DMACFGR_BBYTES_0);
        }
        /* Configure counters of the handle */
        else if (hospi->hdmarx->hdmah->Init.SrcWidth == DMAH_SRC_WIDTH_BYTE)
        {
          hospi->RxXferCount = hospi->RxXferSize;
          MODIFY_REG(hospi->Instance->DMACFGR,OSPI_DMACFGR_BBYTES,0);
        } 
        else
        {
          /* The number of data is not aligned on word
             => no transfer possible with DMA peripheral access configured as word */
          hospi->ErrorCode |= HAL_OSPI_ERROR_INVALID_PARAM;
          status = HAL_ERROR;

          /* Process unlocked */
          __HAL_UNLOCK(hospi);
        }
      }

      if (status == HAL_OK)
      {
        /* Update state */
        hospi->State = HAL_OSPI_STATE_BUSY_INDIRECT_RX;

        /* Configure size and pointer of the handle */
        hospi->RxXferSize = hospi->RxXferCount;
        hospi->pRxBuffPtr = pData;

        if(hospi->hdmarx->hdmax != NULL)
        {
          /* Set the UART DMA transfer complete callback */
          hospi->hdmarx->hdmax->XferCpltCallback            = OSPI_DMAXRxCplt;

          /* Set the UART DMA Block transfer complete callback */
          hospi->hdmarx->hdmax->XferBlockCpltCallback       = OSPI_DMAXRxBlockCplt;

          /* Set the DMA error callback */
          hospi->hdmarx->hdmax->XferErrorCallback           = OSPI_DMAXError;

          /* Set the DMA abort callback */
          hospi->hdmarx->hdmax->XferAbortCallback           = NULL;
        }
        else
        {
          /* Set the UART DMA transfer complete callback */
          hospi->hdmarx->hdmah->XferCpltCallback            = OSPI_DMAHRxCplt;

          /* Set the UART DMA Block transfer complete callback */
          hospi->hdmarx->hdmah->XferBlockCpltCallback       = OSPI_DMAHRxBlockCplt;
        
          /* Set the DMA error callback */
          hospi->hdmarx->hdmah->XferErrorCallback           = OSPI_DMAHError;

          /* Set the DMA abort callback */
          hospi->hdmarx->hdmah->XferAbortCallback           = NULL;
        }

        SET_BIT(hospi->Instance->CFGR,OSPI_CFGR_DMAEN);  
        SET_BIT(hospi->Instance->INDRXCR,OSPI_INDRXCR_START); 

        if (HAL_DMA_Start_IT(hospi->hdmarx, (OSPI_DEVICE_BASE), (uint32_t)pData, hospi->RxXferSize) == HAL_OK)
        {
          /* Process unlocked */
          __HAL_UNLOCK(hospi);
        } 
      }
    }
    else
    {
      hospi->ErrorCode |= HAL_OSPI_ERROR_INVALID_PARAM;
      status = HAL_ERROR;

      /* Process unlocked */
      __HAL_UNLOCK(hospi);
    }
  }
  else
  {
    status = HAL_BUSY;

    /* Process unlocked */
    __HAL_UNLOCK(hospi);
  }

  return status;
}

/**
  * @brief  Transfer Error callbacks
  * @param  hospi OSPI handle
  * @retval None
  */
__weak void HAL_OSPI_ErrorCallback(OSPI_HandleTypeDef *hospi)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hospi);

  /* NOTE : This function Should not be modified, when the callback is needed,
            the HAL_OSPI_ErrorCallback could be implemented in the user file
   */
}

/**
  * @brief  Abort completed callback.
  * @param  hospi OSPI handle
  * @retval None
  */
__weak void HAL_OSPI_AbortCpltCallback(OSPI_HandleTypeDef *hospi)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hospi);

  /* NOTE: This function should not be modified, when the callback is needed,
           the HAL_OSPI_AbortCpltCallback could be implemented in the user file
   */
}

/**
  * @brief  Command completed callback.
  * @param  hospi OSPI handle
  * @retval None
  */
__weak void HAL_OSPI_CmdCpltCallback(OSPI_HandleTypeDef *hospi)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hospi);

  /* NOTE: This function Should not be modified, when the callback is needed,
           the HAL_OSPI_CmdCpltCallback could be implemented in the user file
   */
}

/**
  * @brief  Rx Transfer completed callbacks.
  * @param  hospi OSPI handle
  * @retval None
  */
__weak void HAL_OSPI_RxCpltCallback(OSPI_HandleTypeDef *hospi)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hospi);

  /* NOTE: This function Should not be modified, when the callback is needed,
           the HAL_OSPI_RxCpltCallback could be implemented in the user file
   */
}

/**
  * @brief  Tx Transfer completed callbacks.
  * @param  hospi OSPI handle
  * @retval None
  */
__weak void HAL_OSPI_TxCpltCallback(OSPI_HandleTypeDef *hospi)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hospi);

  /* NOTE: This function Should not be modified, when the callback is needed,
           the HAL_OSPI_TxCpltCallback could be implemented in the user file
   */
}

/**
  * @brief  Rx Half Block Transfer completed callbacks.
  * @param  hospi OSPI handle
  * @retval None
  */
__weak void HAL_OSPI_RxHalfBlockCpltCallback(OSPI_HandleTypeDef *hospi)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hospi);

  /* NOTE: This function Should not be modified, when the callback is needed,
           the HAL_OSPI_RxHalfCpltCallback could be implemented in the user file
   */
}

/**
  * @brief  Tx Half Block Transfer completed callbacks.
  * @param  hospi OSPI handle
  * @retval None
  */
__weak void HAL_OSPI_TxHalfBlockCpltCallback(OSPI_HandleTypeDef *hospi)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hospi);

  /* NOTE: This function Should not be modified, when the callback is needed,
           the HAL_OSPI_TxHalfCpltCallback could be implemented in the user file
   */
}

/**
  * @brief  Rx Block Transfer completed callbacks.
  * @param  hospi OSPI handle
  * @retval None
  */
__weak void HAL_OSPI_RxBlockCpltCallback(OSPI_HandleTypeDef *hospi)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hospi);

  /* NOTE: This function Should not be modified, when the callback is needed,
           the HAL_OSPI_RxBlockCpltCallback could be implemented in the user file
   */
}

/**
  * @brief  Tx Block Transfer completed callbacks.
  * @param  hospi OSPI handle
  * @retval None
  */
__weak void HAL_OSPI_TxBlockCpltCallback(OSPI_HandleTypeDef *hospi)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hospi);

  /* NOTE: This function Should not be modified, when the callback is needed,
           the HAL_OSPI_TxBlockCpltCallback could be implemented in the user file
   */
}

/**
  * @brief  MMF callback.
  * @param  hospi : OSPI handle
  * @retval None
  */
__weak void HAL_OSPI_MMFCallback(OSPI_HandleTypeDef *hospi)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hospi);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_OSPI_MMFCallback could be implemented in the user file
   */
}

/**
  * @brief  UDR callback.
  * @param  hospi : OSPI handle
  * @retval None
  */
__weak void HAL_OSPI_UDRCallback(OSPI_HandleTypeDef *hospi)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hospi);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_OSPI_UDRCallback could be implemented in the user file
   */
}

/**
  * @brief  IOD callback.
  * @param  hospi : OSPI handle
  * @retval None
  */
__weak void HAL_OSPI_IODCallback(OSPI_HandleTypeDef *hospi)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hospi);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_OSPI_IODCallback could be implemented in the user file
   */
}

/**
  * @brief  IRR callback.
  * @param  hospi : OSPI handle
  * @retval None
  */
__weak void HAL_OSPI_IRRCallback(OSPI_HandleTypeDef *hospi)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hospi);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_OSPI_IRRCallback could be implemented in the user file
   */
}

/**
  * @brief  PWA callback.
  * @param  hospi : OSPI handle
  * @retval None
  */
__weak void HAL_OSPI_PWACallback(OSPI_HandleTypeDef *hospi)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hospi);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_OSPI_PWACallback could be implemented in the user file
   */
}

/**
  * @brief  IAD callback.
  * @param  hospi : OSPI handle
  * @retval None
  */
__weak void HAL_OSPI_IADCallback(OSPI_HandleTypeDef *hospi)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hospi);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_OSPI_IADCallback could be implemented in the user file
   */
}

/**
  * @brief  IXLB callback.
  * @param  hospi : OSPI handle
  * @retval None
  */
__weak void HAL_OSPI_IXLBCallback(OSPI_HandleTypeDef *hospi)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hospi);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_OSPI_IXLBCallback could be implemented in the user file
   */
}

/**
  * @brief  OVR callback.
  * @param  hospi : OSPI handle
  * @retval None
  */
__weak void HAL_OSPI_OVRCallback(OSPI_HandleTypeDef *hospi)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hospi);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_OSPI_OVRCallback could be implemented in the user file
   */
}

/**
  * @brief  TXNF callback.
  * @param  hospi : OSPI handle
  * @retval None
  */
__weak void HAL_OSPI_TXNFCallback(OSPI_HandleTypeDef *hospi)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hospi);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_OSPI_TXNFCallback could be implemented in the user file
   */
}

/**
  * @brief  TXFF callback.
  * @param  hospi : OSPI handle
  * @retval None
  */
__weak void HAL_OSPI_TXFFCallback(OSPI_HandleTypeDef *hospi)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hospi);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_OSPI_TXFFCallback could be implemented in the user file
   */
}

/**
  * @brief  RXNE callback.
  * @param  hospi : OSPI handle
  * @retval None
  */
__weak void HAL_OSPI_RXNECallback(OSPI_HandleTypeDef *hospi)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hospi);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_OSPI_RXNECallback could be implemented in the user file
   */
}

/**
  * @brief  RXFF callback.
  * @param  hospi : OSPI handle
  * @retval None
  */
__weak void HAL_OSPI_RXFFCallback(OSPI_HandleTypeDef *hospi)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hospi);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_OSPI_RXFFCallback could be implemented in the user file
   */
}

/**
  * @brief  ISF callback.
  * @param  hospi : OSPI handle
  * @retval None
  */
__weak void HAL_OSPI_ISFCallback(OSPI_HandleTypeDef *hospi)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hospi);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_OSPI_ISFCallback could be implemented in the user file
   */
}

/**
  * @brief  POLLEXP callback.
  * @param  hospi : OSPI handle
  * @retval None
  */
__weak void HAL_OSPI_POLLEXPCallback(OSPI_HandleTypeDef *hospi)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hospi);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_OSPI_POLLEXPCallback could be implemented in the user file
   */
}

/**
  * @brief  SREQ callback.
  * @param  hospi : OSPI handle
  * @retval None
  */
__weak void HAL_OSPI_SREQCallback(OSPI_HandleTypeDef *hospi)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hospi);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_OSPI_SREQCallback could be implemented in the user file
   */
}

/**
  * @brief  RXCRCERR callback.
  * @param  hospi : OSPI handle
  * @retval None
  */
__weak void HAL_OSPI_RXCRCERRCallback(OSPI_HandleTypeDef *hospi)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hospi);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_OSPI_RXCRCERRCallback could be implemented in the user file
   */
}

/**
  * @brief  RXCRCV callback.
  * @param  hospi : OSPI handle
  * @retval None
  */
__weak void HAL_OSPI_RXCRCVCallback(OSPI_HandleTypeDef *hospi)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hospi);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_OSPI_RXCRCVCallback could be implemented in the user file
   */
}


/**
  * @brief  TXCRCB callback.
  * @param  hospi : OSPI handle
  * @retval None
  */
__weak void HAL_OSPI_TXCRCBCallback(OSPI_HandleTypeDef *hospi)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hospi);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_OSPI_TXCRCBCallback could be implemented in the user file
   */
}

/**
  * @brief  ECCF callback.
  * @param  hospi : OSPI handle
  * @retval None
  */
__weak void HAL_OSPI_ECCFCallback(OSPI_HandleTypeDef *hospi)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hospi);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_OSPI_ECCFCallback could be implemented in the user file
   */
}

#if (USE_HAL_OSPI_REGISTER_CALLBACKS == 1)
/**
  * @brief  Register a User OSPI Callback
  *         To be used instead of the weak (surcharged) predefined callback
  * @param hospi : OSPI handle
  * @param CallbackId : ID of the callback to be registered
  *        This parameter can be one of the following values:
  *          @arg @ref HAL_OSPI_ERROR_CB_ID          OSPI Error Callback ID
  *          @arg @ref HAL_OSPI_ABORT_CB_ID          OSPI Abort Callback ID
  *          @arg @ref HAL_OSPI_MMF_CB_ID            OSPI MMF Callback ID
  *          @arg @ref HAL_OSPI_UDR_CB_ID            OSPI UDR Callback ID
  *          @arg @ref HAL_OSPI_IOD_CB_ID            OSPI IOD Callback ID
  *          @arg @ref HAL_OSPI_IRR_CB_ID            OSPI IRR Callback ID
  *          @arg @ref HAL_OSPI_PWR_CB_ID            OSPI PWR Callback ID
  *          @arg @ref HAL_OSPI_IAD_CB_ID            OSPI IAD Callback ID
  *          @arg @ref HAL_OSPI_IXLB_CB_ID           OSPI IXLB Callback ID
  *          @arg @ref HAL_OSPI_OVR_CB_ID            OSPI OVR Callback ID
  *          @arg @ref HAL_OSPI_TXNF_CB_ID           OSPI TXNF Callback ID
  *          @arg @ref HAL_OSPI_TXFF_CB_ID           OSPI TXFF Callback ID
  *          @arg @ref HAL_OSPI_RXNE_CB_ID           OSPI RXNE Callback ID
  *          @arg @ref HAL_OSPI_RXFF_CB_ID           OSPI RXFF Complete Callback ID
  *          @arg @ref HAL_OSPI_ISF_CB_ID            OSPI ISF Callback ID
  *          @arg @ref HAL_OSPI_POLLEXP_CB_ID        OSPI POLLEXP Callback ID
  *          @arg @ref HAL_OSPI_SREQ_CB_ID           OSPI SREQ Callback ID
  *          @arg @ref HAL_OSPI_RXCRCERR_CB_ID       OSPI RXCRCERR Callback ID
  *          @arg @ref HAL_OSPI_RXCRCV_CPLT_CB_ID    OSPI RXCRCV Callback ID
  *          @arg @ref HAL_OSPI_RXCRCB_CPLT_CB_ID    OSPI RXCRCB Callback ID
  *          @arg @ref HAL_OSPI_ECCF_CPLT_CB_ID      OSPI ECCF Callback ID
  *          @arg @ref HAL_OSPI_MSP_INIT_CB_ID       OSPI MspInit callback ID
  *          @arg @ref HAL_OSPI_MSP_DEINIT_CB_ID     OSPI MspDeInit callback ID
  * @param pCallback : pointer to the Callback function
  * @retval status
  */
HAL_StatusTypeDef HAL_OSPI_RegisterCallback (OSPI_HandleTypeDef *hospi, HAL_OSPI_CallbackIDTypeDef CallbackId, pOSPI_CallbackTypeDef pCallback)
{
  HAL_StatusTypeDef status = HAL_OK;

  if(pCallback == NULL)
  {
    /* Update the error code */
    hospi->ErrorCode |= HAL_OSPI_ERROR_INVALID_CALLBACK;
    return HAL_ERROR;
  }

  /* Process locked */
  __HAL_LOCK(hospi);

  if(hospi->State == HAL_OSPI_STATE_READY)
  {
    switch (CallbackId)
    {
    case  HAL_OSPI_ERROR_CB_ID :
      hospi->ErrorCallback = pCallback;
      break;
    case HAL_OSPI_ABORT_CB_ID :
      hospi->AbortCpltCallback = pCallback;
      break;
    case HAL_OSPI_MMF_CB_ID :
      hospi->MMFCallback = pCallback;
      break;
    case HAL_OSPI_UDR_CB_ID :
      hospi->UDRCallback = pCallback;
      break;
    case HAL_OSPI_IOD_CB_ID :
      hospi->IODCallback = pCallback;
      break;
    case HAL_OSPI_IRR_CB_ID :
      hospi->IRRCallback = pCallback;
      break;
    case HAL_OSPI_PWR_CB_ID :
      hospi->PWRCallback = pCallback;
      break;
    case HAL_OSPI_IAD_CB_ID :
      hospi->IADCallback = pCallback;
      break;
    case HAL_OSPI_IXLB_CB_ID :
      hospi->IXLBCallback = pCallback;
      break;
    case HAL_OSPI_OVR_CB_ID :
      hospi->OVRCallback = pCallback;
      break;
    case HAL_OSPI_TXNF_CB_ID :
      hospi->TXNFCallback = pCallback;
      break;
    case HAL_OSPI_TXFF_CB_ID :
      hospi->TXFFCallback = pCallback;
      break;
    case HAL_OSPI_RXNE_CB_ID :
      hospi->RXNECallback = pCallback;
      break;
    case HAL_OSPI_RXFF_CB_ID :
      hospi->RXFFCallback = pCallback;
      break;
    case HAL_OSPI_ISF_CB_ID :
      hospi->ISFCallback = pCallback;
      break;
    case HAL_OSPI_POLLEXP_CB_ID :
      hospi->POLLEXPCallback = pCallback;
      break;
    case HAL_OSPI_SREQ_CB_ID :
      hospi->SREQCallback = pCallback;
      break;
    case HAL_OSPI_RXCRCERR_CB_ID :
      hospi->RXCRCERRCallback = pCallback;
      break;
    case HAL_OSPI_RXCRCV_CB_ID :
      hospi->RXCRCVCallback = pCallback;
      break;
    case HAL_OSPI_TXCRCB_CB_ID :
      hospi->TXCRCBCallback = pCallback;
      break;
    case HAL_OSPI_ECCF_CPLT_CB_ID :
      hospi->ECCFCallback = pCallback;
      break;
    case HAL_OSPI_MSP_INIT_CB_ID :
      hospi->MspInitCallback = pCallback;
      break;
    case HAL_OSPI_MSP_DEINIT_CB_ID :
      hospi->MspDeInitCallback = pCallback;
      break;
    default :
      /* Update the error code */
      hospi->ErrorCode |= HAL_OSPI_ERROR_INVALID_CALLBACK;
      /* update return status */
      status =  HAL_ERROR;
      break;
    }
  }
  else if (hospi->State == HAL_OSPI_STATE_RESET)
  {
    switch (CallbackId)
    {
    case HAL_OSPI_MSP_INIT_CB_ID :
      hospi->MspInitCallback = pCallback;
      break;
    case HAL_OSPI_MSP_DEINIT_CB_ID :
      hospi->MspDeInitCallback = pCallback;
      break;
    default :
      /* Update the error code */
      hospi->ErrorCode |= HAL_OSPI_ERROR_INVALID_CALLBACK;
      /* update return status */
      status =  HAL_ERROR;
      break;
    }
  }
  else
  {
    /* Update the error code */
    hospi->ErrorCode |= HAL_OSPI_ERROR_INVALID_CALLBACK;
    /* update return status */
    status =  HAL_ERROR;
  }

  /* Release Lock */
  __HAL_UNLOCK(hospi);
  return status;
}

/**
  * @brief  Unregister a User OSPI Callback
  *         OSPI Callback is redirected to the weak (surcharged) predefined callback
  * @param hospi : OSPI handle
  * @param CallbackId : ID of the callback to be unregistered
  *        This parameter can be one of the following values:
  *          @arg @ref HAL_OSPI_ERROR_CB_ID          OSPI Error Callback ID
  *          @arg @ref HAL_OSPI_ABORT_CB_ID          OSPI Abort Callback ID
  *          @arg @ref HAL_OSPI_CMD_CPLT_CB_ID       OSPI Command Complete Callback ID
  *          @arg @ref HAL_OSPI_RX_CPLT_CB_ID        OSPI Rx Complete Callback ID
  *          @arg @ref HAL_OSPI_TX_CPLT_CB_ID        OSPI Tx Complete Callback ID
  *          @arg @ref HAL_OSPI_RX_HALFBLOCK_CPLT_CB_ID   OSPI Rx Half Block Callback ID
  *          @arg @ref HAL_OSPI_TX_HALFBLOCK_CPLT_CB_ID   OSPI Tx Half Block Callback ID
  *          @arg @ref HAL_OSPI_MSP_INIT_CB_ID       OSPI MspInit callback ID
  *          @arg @ref HAL_OSPI_MSP_DEINIT_CB_ID     OSPI MspDeInit callback ID
  * @retval status
  */
HAL_StatusTypeDef HAL_OSPI_UnRegisterCallback (OSPI_HandleTypeDef *hospi, HAL_OSPI_CallbackIDTypeDef CallbackId)
{
  HAL_StatusTypeDef status = HAL_OK;

  /* Process locked */
  __HAL_LOCK(hospi);

  if(hospi->State == HAL_OSPI_STATE_READY)
  {
    switch (CallbackId)
    {
    case  HAL_OSPI_ERROR_CB_ID :
      hospi->ErrorCallback = HAL_OSPI_ErrorCallback;
      break;
    case HAL_OSPI_ABORT_CB_ID :
      hospi->AbortCpltCallback = HAL_OSPI_AbortCpltCallback;
      break;
    case HAL_OSPI_CMD_CPLT_CB_ID :
      hospi->CmdCpltCallback = HAL_OSPI_CmdCpltCallback;
      break;
    case HAL_OSPI_RX_CPLT_CB_ID :
      hospi->RxCpltCallback = HAL_OSPI_RxCpltCallback;
      break;
    case HAL_OSPI_TX_CPLT_CB_ID :
      hospi->TxCpltCallback = HAL_OSPI_TxCpltCallback;
      break;
    case HAL_OSPI_RX_HALFBLOCK_CPLT_CB_ID :
      hospi->RxHalfBlockCallback = HAL_OSPI_RxHalfBlockCallback;
      break;
    case HAL_OSPI_TX_HALFBLOCK_CPLT_CB_ID :
      hospi->TxHalfBlockCallback = HAL_OSPI_TxHalfBlockCallback;
      break;
    case HAL_OSPI_MMF_CB_ID :
      hospi->RMMFCallback = HAL_OSPI_MMFCallback;
      break;
    case HAL_OSPI_UDR_CB_ID :
      hospi->UDRCallback = HAL_OSPI_IDRCallback;
      break;
    case HAL_OSPI_IOD_CB_ID :
      hospi->IODkCallback = HAL_OSPI_IODCallback;
      break;
    case HAL_OSPI_IRR_CB_ID :
      hospi->IRRCallback = HAL_OSPI_IRRCallback;
      break;
    case HAL_OSPI_PWA_CB_ID :
      hospi->PWACallback = HAL_OSPI_PWA_Callback;
      break;
    case HAL_OSPI_IAD_CB_ID :
      hospi->IADCallback = HAL_OSPI_IAD_Callback;
      break;
    case HAL_OSPI_IXLB_CB_ID :
      hospi->IXLBCallback = HAL_OSPI_IXLB_Callback;
      break;
    case HAL_OSPI_OVR_CB_ID :
      hospi->OVRBlockCallback = HAL_OSPI_OVR_Callback;
      break;
    case HAL_OSPI_TXNF_CB_ID :
      hospi->TXNFCallback = HAL_OSPI_TXNF_Callback;
      break;
    case HAL_OSPI_TXFF_CB_ID :
      hospi->TXFFCallback = HAL_OSPI_TXFFCallback;
      break;
    case HAL_OSPI_RXNE_CB_ID :
      hospi->RXNECallback = HAL_OSPI_RXNECallback;
      break;
    case HAL_OSPI_RXFF_CB_ID :
      hospi->RXFFCallback = HAL_OSPI_RXFFCallback;
      break;
    case HAL_OSPI_ISF_CB_ID :
      hospi->ISFCallback = HAL_OSPI_ISFCallback;
      break;
    case HAL_OSPI_POLLEXP_CPLT_CB_ID :
      hospi->POLLEXPCallback = HAL_OSPI_POLLEXPCallback;
      break;
    case HAL_OSPI_SREQ_CB_ID :
      hospi->SREQCallback = HAL_OSPI_SREQCallback;
      break;
    case HAL_OSPI_RXCRCERR_CB_ID :
      hospi->RXCRCERRCallback = HAL_OSPI_RXCRCERRCallback;
      break;
    case HAL_OSPI_RXCRCV_CB_ID :
      hospi->RXCRCVallback = HAL_OSPI_RXCRCVCallback;
      break;
    case HAL_OSPI_TXCRCB_CB_ID :
      hospi->TXCRCBCallback = HAL_OSPI_TXCRCBCallback;
      break;
    case HAL_OSPI_ECCF_CB_ID :
      hospi->ECCFCallback = HAL_OSPI_ECCFCallback;
      break;
    case HAL_OSPI_MSP_INIT_CB_ID :
      hospi->MspInitCallback = HAL_OSPI_MspInit;
      break;
    case HAL_OSPI_MSP_DEINIT_CB_ID :
      hospi->MspDeInitCallback = HAL_OSPI_MspDeInit;
      break;
    default :
      /* Update the error code */
      hospi->ErrorCode |= HAL_OSPI_ERROR_INVALID_CALLBACK;
      /* update return status */
      status =  HAL_ERROR;
      break;
    }
  }
  else if (hospi->State == HAL_OSPI_STATE_RESET)
  {
    switch (CallbackId)
    {
    case HAL_OSPI_MSP_INIT_CB_ID :
      hospi->MspInitCallback = HAL_OSPI_MspInit;
      break;
    case HAL_OSPI_MSP_DEINIT_CB_ID :
      hospi->MspDeInitCallback = HAL_OSPI_MspDeInit;
      break;
    default :
      /* Update the error code */
      hospi->ErrorCode |= HAL_OSPI_ERROR_INVALID_CALLBACK;
      /* update return status */
      status =  HAL_ERROR;
      break;
    }
  }
  else
  {
    /* Update the error code */
    hospi->ErrorCode |= HAL_OSPI_ERROR_INVALID_CALLBACK;
    /* update return status */
    status =  HAL_ERROR;
  }

  /* Release Lock */
  __HAL_UNLOCK(hospi);
  return status;
}
#endif

/**
  * @}
  */

/** @defgroup OSPI_Exported_Functions_Group3 Peripheral Control and State functions
  *  @brief   OSPI control and State functions
  *
@verbatim
 ===============================================================================
                  ##### Peripheral Control and State functions #####
 ===============================================================================
    [..]
    This subsection provides a set of functions allowing to :
      (+) Check in run-time the state of the driver.
      (+) Check the error code set during last operation.
      (+) Abort any operation.
.....
@endverbatim
  * @{
  */

/**
  * @brief  Return the OSPI handle state.
  * @param  hospi OSPI handle
  * @retval HAL state
  */
HAL_OSPI_StateTypeDef HAL_OSPI_GetState(OSPI_HandleTypeDef *hospi)
{
  /* Return OSPI handle state */
  return hospi->State;
}

/**
* @brief  Return the OSPI error code
* @param  hospi OSPI handle
* @retval OSPI Error Code
*/
uint32_t HAL_OSPI_GetError(OSPI_HandleTypeDef *hospi)
{
  return hospi->ErrorCode;
}

/**
* @brief  Abort the current transmission
* @param  hospi OSPI handle
* @retval HAL status
*/
HAL_StatusTypeDef HAL_OSPI_Abort(OSPI_HandleTypeDef *hospi)
{
  HAL_StatusTypeDef status = HAL_OK;
  uint32_t tickstart = HAL_GetTick();
  
  /* Check if the state is in one of the busy states */
  if ((hospi->State & 0x2) != 0)
  {
    /* Process unlocked */
    __HAL_UNLOCK(hospi);

    if ((hospi->Instance->CFGR & OSPI_CFGR_DMAEN)!= RESET)
    {
      /* Abort DMA channel */
      if (hospi->State == HAL_OSPI_STATE_BUSY_INDIRECT_RX)
      {
        status = HAL_DMA_Abort(hospi->hdmarx);
      }
      else if (hospi->State == HAL_OSPI_STATE_BUSY_INDIRECT_TX)
      {
        status = HAL_DMA_Abort(hospi->hdmatx);
      }
      /* Disable the DMA transfer by clearing the DMAEN bit in the OSPI CR register */
      CLEAR_BIT(hospi->Instance->CFGR, OSPI_CFGR_DMAEN);

      if(status != HAL_OK)
      {
        hospi->ErrorCode |= HAL_OSPI_ERROR_DMA;
      }
    }

    if(hospi->State == HAL_OSPI_STATE_BUSY_INDIRECT_RX)
    {
      hospi->Instance->INDRXCR |=  OSPI_INDRXCR_CANCEL;
    }
    else if(hospi->State == HAL_OSPI_STATE_BUSY_INDIRECT_TX)
    {
      hospi->Instance->INDWXCR |=  OSPI_INDWXCR_CANCEL;
    }
    else
    {
    }

    /* Wait until IDLE flag is set to go back in idle state */
    status = OSPI_WaitIdleUntilTimeout(hospi, tickstart, hospi->Timeout);

    if(status == HAL_OK)
    {
      /* Update state */
      hospi->State = HAL_OSPI_STATE_READY;
    }
  }

  return status;
}

/**
* @brief  Abort the current transmission (non-blocking function)
* @param  hospi OSPI handle
* @retval HAL status
*/
HAL_StatusTypeDef HAL_OSPI_Abort_IT(OSPI_HandleTypeDef *hospi)
{
  HAL_StatusTypeDef status = HAL_OK;
  uint32_t tickstart = HAL_GetTick();

  /* Check if the state is in one of the busy states */
  if ((hospi->State & 0x2) != 0)
  {
    /* Process unlocked */
    __HAL_UNLOCK(hospi);

    /* Disable all interrupts */
    __HAL_OSPI_DISABLE_IT(hospi, OSPI_IT_ALL);

    if ((hospi->Instance->CFGR & OSPI_CFGR_DMAEN)!= RESET)
    {
      if( hospi->hdmatx->hdmax != NULL)
      {
        hospi->hdmatx->hdmax->XferAbortCallback = OSPI_DMAXAbortCplt;
      }
      else
      {
        hospi->hdmatx->hdmah->XferAbortCallback = OSPI_DMAHAbortCplt;
      }

      if (hospi->State == HAL_OSPI_STATE_BUSY_INDIRECT_RX)
      {
        status = HAL_DMA_Abort_IT(hospi->hdmarx);
      }
      else if (hospi->State == HAL_OSPI_STATE_BUSY_INDIRECT_TX)
      {
        status = HAL_DMA_Abort_IT(hospi->hdmatx);
      }
      /* Disable the DMA transfer by clearing the DMAEN bit in the OSPI CR register */
      CLEAR_BIT(hospi->Instance->CFGR, OSPI_CFGR_DMAEN);
      if (status != HAL_OK)
      {
        /* Change state of OSPI */
        hospi->State = HAL_OSPI_STATE_READY;

        /* Abort Complete callback */
#if (USE_HAL_OSPI_REGISTER_CALLBACKS == 1)
        hospi->AbortCpltCallback(hospi);
#else
        HAL_OSPI_AbortCpltCallback(hospi);
#endif
      }
    }

    if(hospi->State == HAL_OSPI_STATE_BUSY_INDIRECT_RX)
    {
      hospi->Instance->INDRXCR |=  OSPI_INDRXCR_CANCEL;
    }
    else if(hospi->State == HAL_OSPI_STATE_BUSY_INDIRECT_TX)
    {
      hospi->Instance->INDWXCR |=  OSPI_INDWXCR_CANCEL;
    }
    else
    {
    }

    /* Wait until IDLE flag is set to go back in idle state */
    status = OSPI_WaitIdleUntilTimeout(hospi, tickstart, hospi->Timeout);

    if(status == HAL_OK)
    {
      /* Update state */
      hospi->State = HAL_OSPI_STATE_READY;
    }
  }

  return status;
}

/** @brief Set OSPI timeout
  * @param  hospi OSPI handle.
  * @param  Timeout Timeout for the OSPI memory access.
  * @retval None
  */
void HAL_OSPI_SetTimeout(OSPI_HandleTypeDef *hospi, uint32_t Timeout)
{
  hospi->Timeout = Timeout;
}

/**
  * @}
  */

/* Private functions ---------------------------------------------------------*/

/**
  * @brief  DMA OSPI receive process complete callback.
  * @param  hdma DMA handle
  * @retval None
  */
static void OSPI_DMAHRxCplt(DMAH_HandleTypeDef *hdma)
{
  OSPI_HandleTypeDef* hospi = ( OSPI_HandleTypeDef* )(hdma->Parent);
  hospi->RxXferCount = 0;

  CLEAR_BIT(hospi->Instance->CFGR,OSPI_CFGR_DMAEN);

  /* Change state of OSPI */
  hospi->State = HAL_OSPI_STATE_READY;
}

static void OSPI_DMAXRxCplt(DMAX_HandleTypeDef *hdma)
{
  OSPI_HandleTypeDef* hospi = ( OSPI_HandleTypeDef* )(hdma->Parent);
  hospi->RxXferCount = 0;

  CLEAR_BIT(hospi->Instance->CFGR,OSPI_CFGR_DMAEN);

  /* Change state of OSPI */
  hospi->State = HAL_OSPI_STATE_READY;
}

/**
  * @brief  DMA OSPI transmit process complete callback.
  * @param  hdma DMA handle
  * @retval None
  */
static void OSPI_DMAHTxCplt(DMAH_HandleTypeDef *hdma)
{
  OSPI_HandleTypeDef* hospi = ( OSPI_HandleTypeDef* )((hdma)->Parent);
  hospi->TxXferCount = 0;

  CLEAR_BIT(hospi->Instance->CFGR,OSPI_CFGR_DMAEN);
  
  __HAL_OSPI_ENABLE_IT(hospi, OSPI_IT_IOD);  
}

/**
  * @brief  DMA OSPI transmit process complete callback.
  * @param  hdma DMA handle
  * @retval None
  */
static void OSPI_DMAXTxCplt(DMAX_HandleTypeDef *hdma)
{
  OSPI_HandleTypeDef* hospi = ( OSPI_HandleTypeDef* )((hdma)->Parent);
  hospi->TxXferCount = 0;

  CLEAR_BIT(hospi->Instance->CFGR,OSPI_CFGR_DMAEN);

  __HAL_OSPI_ENABLE_IT(hospi, OSPI_IT_IOD);  
}

static void OSPI_DMAHRxBlockCplt(DMAH_HandleTypeDef *hdma)
{
  OSPI_HandleTypeDef* hospi = ( OSPI_HandleTypeDef* )((hdma)->Parent);

#if (USE_HAL_OSPI_REGISTER_CALLBACKS == 1)
  hospi->RxHalfCpltCallback(hospi);
#else
  HAL_OSPI_RxBlockCpltCallback(hospi);
#endif
}

/**
  * @brief  DMA OSPI receive process half block complete callback
  * @param  hdma  DMA handle
  * @retval None
  */
static void OSPI_DMAXRxBlockCplt(DMAX_HandleTypeDef *hdma)
{
  OSPI_HandleTypeDef* hospi = ( OSPI_HandleTypeDef* )((hdma)->Parent);

#if (USE_HAL_OSPI_REGISTER_CALLBACKS == 1)
  hospi->RxHalfCpltCallback(hospi);
#else
  HAL_OSPI_RxBlockCpltCallback(hospi);
#endif
}


static void OSPI_DMAHTxBlockCplt(DMAH_HandleTypeDef *hdma)
{
  OSPI_HandleTypeDef* hospi = ( OSPI_HandleTypeDef* )((hdma)->Parent);

#if (USE_HAL_OSPI_REGISTER_CALLBACKS == 1)
  hospi->RxHalfCpltCallback(hospi);
#else
  HAL_OSPI_TxBlockCpltCallback(hospi);
#endif
}

/**
  * @brief  DMA OSPI receive process half block complete callback
  * @param  hdma  DMA handle
  * @retval None
  */
static void OSPI_DMAXTxBlockCplt(DMAX_HandleTypeDef *hdma)
{
  OSPI_HandleTypeDef* hospi = ( OSPI_HandleTypeDef* )((hdma)->Parent);

#if (USE_HAL_OSPI_REGISTER_CALLBACKS == 1)
  hospi->RxHalfCpltCallback(hospi);
#else
  HAL_OSPI_RxBlockCpltCallback(hospi);
#endif
}

/**
  * @brief  DMA OSPI transmit process half block complete callback
  * @param  hdma  DMA handle
  * @retval None
  */
static void OSPI_DMAHTxHalfBlockCplt(DMAH_HandleTypeDef *hdma)
{
  OSPI_HandleTypeDef* hospi = ( OSPI_HandleTypeDef* )((hdma)->Parent);

#if (USE_HAL_OSPI_REGISTER_CALLBACKS == 1)
  hospi->TxHalfCpltCallback(hospi);
#else
  HAL_OSPI_TxHalfBlockCpltCallback(hospi);
#endif
}

/**
  * @brief  DMA OSPI communication error callback.
  * @param  hdma DMA handle
  * @retval None
  */
static void OSPI_DMAHError(DMAH_HandleTypeDef *hdma)
{
  OSPI_HandleTypeDef* hospi = ( OSPI_HandleTypeDef* )((hdma)->Parent);

  hospi->RxXferCount = 0;
  hospi->TxXferCount = 0;
  hospi->ErrorCode   |= HAL_OSPI_ERROR_DMA;

  /* Disable the DMA transfer by clearing the DMAEN bit in the OSPI CFGR register */
  CLEAR_BIT(hospi->Instance->CFGR, OSPI_CFGR_DMAEN);

  /* Abort the OSPI */
  HAL_OSPI_Abort_IT(hospi);
}

/**
  * @brief  DMA OSPI communication error callback.
  * @param  hdma DMA handle
  * @retval None
  */
static void OSPI_DMAXError(DMAX_HandleTypeDef *hdma)
{
  OSPI_HandleTypeDef* hospi = ( OSPI_HandleTypeDef* )((hdma)->Parent);

  hospi->RxXferCount = 0;
  hospi->TxXferCount = 0;
  hospi->ErrorCode   |= HAL_OSPI_ERROR_DMA;

  /* Disable the DMA transfer by clearing the DMAEN bit in the OSPI CR register */
  CLEAR_BIT(hospi->Instance->CFGR, OSPI_CFGR_DMAEN);

  /* Abort the OSPI */
  HAL_OSPI_Abort_IT(hospi);
}

/**
  * @brief  DMA OSPI abort complete callback.
  * @param  hdma DMA handle
  * @retval None
  */
static void OSPI_DMAHAbortCplt(DMAH_HandleTypeDef *hdma)
{
  OSPI_HandleTypeDef* hospi = ( OSPI_HandleTypeDef* )((hdma)->Parent);

  hospi->RxXferCount = 0;
  hospi->TxXferCount = 0;

  if(hospi->State == HAL_OSPI_STATE_ABORT)
  {

  }
  else
  {
    /* DMA Abort called due to a transfer error interrupt */
    /* Change state of OSPI */
    hospi->State = HAL_OSPI_STATE_READY;

    /* Error callback */
#if (USE_HAL_OSPI_REGISTER_CALLBACKS == 1)
    hospi->ErrorCallback(hospi);
#else
    HAL_OSPI_ErrorCallback(hospi);
#endif
  }
}

/**
  * @brief  DMA OSPI abort complete callback.
  * @param  hdma DMA handle
  * @retval None
  */
static void OSPI_DMAXAbortCplt(DMAX_HandleTypeDef *hdma)
{
  OSPI_HandleTypeDef* hospi = ( OSPI_HandleTypeDef* )((hdma)->Parent);

  hospi->RxXferCount = 0;
  hospi->TxXferCount = 0;

  if(hospi->State == HAL_OSPI_STATE_ABORT)
  {

  }
  else
  {
    /* DMA Abort called due to a transfer error interrupt */
    /* Change state of OSPI */
    hospi->State = HAL_OSPI_STATE_READY;

    /* Error callback */
#if (USE_HAL_OSPI_REGISTER_CALLBACKS == 1)
    hospi->ErrorCallback(hospi);
#else
    HAL_OSPI_ErrorCallback(hospi);
#endif
  }
}

/**
  * @brief  Wait for a flag state until timeout.
  * @param  hospi OSPI handle
  * @param  Flag Flag checked
  * @param  State Value of the flag expected
  * @param  tickstart Start tick value
  * @param  Timeout Duration of the time out
  * @retval HAL status
  */
HAL_StatusTypeDef OSPI_WaitFlagStateUntilTimeout(OSPI_HandleTypeDef *hospi, uint32_t Flag,
    FlagStatus State, uint32_t tickstart, uint32_t Timeout)
{
  /* Wait until flag is in expected state */
  while((__HAL_OSPI_GET_FLAG(hospi, Flag)) != State)
  {
    /* Check for the Timeout */
    if (Timeout != HAL_MAX_DELAY)
    {
      if((Timeout == 0) || ((HAL_GetTick() - tickstart) > Timeout))
      {
        hospi->State     = HAL_OSPI_STATE_ERROR;
        hospi->ErrorCode |= HAL_OSPI_ERROR_TIMEOUT;

        return HAL_ERROR;
      }
    }
  }
  return HAL_OK;
}

/**
  * @brief  Wait for Idle until timeout.
  * @param  hospi OSPI handle
  * @param  tickstart Start tick value
  * @param  Timeout Duration of the time out
  * @retval HAL status
  */
HAL_StatusTypeDef OSPI_WaitIdleUntilTimeout(OSPI_HandleTypeDef *hospi, uint32_t tickstart, uint32_t Timeout)
{
  /* Wait until flag is in expected state */
  while((hospi->Instance->CFGR&OSPI_CFGR_IDLE)==0)
  {
    /* Check for the Timeout */
    if (Timeout != HAL_MAX_DELAY)
    {
      if((Timeout == 0) || ((HAL_GetTick() - tickstart) > Timeout))
      {
        hospi->State     = HAL_OSPI_STATE_ERROR;
        hospi->ErrorCode |= HAL_OSPI_ERROR_TIMEOUT;

        return HAL_ERROR;
      }
    }
  }
  return HAL_OK;
}

/**
  * @brief  Configure the communication registers.
  * @param  hospi OSPI handle
  * @param  cmd structure that contains the command configuration information
  * @retval None
  */
static void OSPI_Config(OSPI_HandleTypeDef *hospi, OSPI_CommandTypeDef *cmd)
{
  if(cmd->DQSMode == OSPI_DQS_ENABLE)
  {
    SET_BIT(hospi->Instance->RDCCFGR,OSPI_RDCCFGR_DQSEN);
  }
  else
  {
    CLEAR_BIT(hospi->Instance->RDCCFGR,OSPI_RDCCFGR_DQSEN);
  }

  if(cmd->CRCCalculation == OSPI_CRCCALCULATION_ENABLE)
  {
    SET_BIT(hospi->Instance->CFGR,OSPI_CFGR_CRCEN);
    SET_BIT(hospi->Instance->MBCFGR,OSPI_MBCFGR_CRCOEN);
    MODIFY_REG(hospi->Instance->MBCFGR,OSPI_MBCFGR_CSIZE,cmd->CRCCalculationSize);
  }
  else
  {
    CLEAR_BIT(hospi->Instance->CFGR,OSPI_CFGR_CRCEN);
    CLEAR_BIT(hospi->Instance->MBCFGR,OSPI_MBCFGR_CRCOEN);
  }
  
  /* config data region */
  if (cmd->DataMode == OSPI_DATA_WRITE)
  {
     WRITE_REG(hospi->Instance->SPCFGR,OSPI_RECEIVE_SRAM_SIZE);
     
     /* Command Set */
     MODIFY_REG(hospi->Instance->DIRCFGR,OSPI_DIRCFGR_ITYPE,cmd->InstructionMode);
    
     if(cmd->InstructionSize == OSPI_INSTRUCTION_16_BITS)
     {
       SET_BIT(hospi->Instance->CFGR,OSPI_CFGR_DBOEN);
  
       MODIFY_REG(hospi->Instance->OELR,OSPI_OELR_EWOPC,(cmd->Instruction & 0xff)  <<OSPI_OELR_EWOPC_Pos);
      
       MODIFY_REG(hospi->Instance->DIWCFGR,OSPI_DIWCFGR_WROPC,((cmd->Instruction>>8)&0xff) <<OSPI_DIWCFGR_WROPC_Pos); 
     }
     else
     {
       CLEAR_BIT(hospi->Instance->CFGR,OSPI_CFGR_DBOEN); 
       MODIFY_REG(hospi->Instance->DIWCFGR,OSPI_DIWCFGR_WROPC,cmd->Instruction<<OSPI_DIWCFGR_WROPC_Pos); 
     }
 
     /* Address Set */
     if(cmd->AddressSize == OSPI_ADDRESS_8_BITS)
     {
       MODIFY_REG(hospi->Instance->DSIZECFGR,OSPI_DSIZECFGR_ADSIZE,0x00);
     }
     else if(cmd->AddressSize == OSPI_ADDRESS_16_BITS)
     {
       MODIFY_REG(hospi->Instance->DSIZECFGR,OSPI_DSIZECFGR_ADSIZE,OSPI_DSIZECFGR_ADSIZE_0);
     }
     else if(cmd->AddressSize == OSPI_ADDRESS_24_BITS)
     {
       MODIFY_REG(hospi->Instance->DSIZECFGR,OSPI_DSIZECFGR_ADSIZE,OSPI_DSIZECFGR_ADSIZE_1);
     }
     else if(cmd->AddressSize == OSPI_ADDRESS_32_BITS)  
     {
       MODIFY_REG(hospi->Instance->DSIZECFGR,OSPI_DSIZECFGR_ADSIZE,OSPI_DSIZECFGR_ADSIZE_0 | OSPI_DSIZECFGR_ADSIZE_1);
     }    
     else
     {

     }  

     MODIFY_REG(hospi->Instance->DIWCFGR,OSPI_DIWCFGR_ADTYPE,  cmd->AddressMode );
     MODIFY_REG(hospi->Instance->DIWCFGR,OSPI_DIWCFGR_DTYPE,   cmd->TransferFormat);   
     MODIFY_REG(hospi->Instance->DIWCFGR,OSPI_DIWCFGR_DUMMY,   cmd->DummyCycles<<OSPI_DIWCFGR_DUMMY_Pos);  

    /* Dtr Set */
    if(cmd->DdrMode == OSPI_DDR_CMD_ADDR_DATA)
    {
      SET_BIT(hospi->Instance->CFGR,OSPI_CFGR_DTREN);
      SET_BIT(hospi->Instance->DIRCFGR,OSPI_DIRCFGR_DDREN);
    }
    else if(cmd->DdrMode == OSPI_DDR_ADDR_DATA)  
    {
      CLEAR_BIT(hospi->Instance->CFGR,OSPI_CFGR_DTREN);
      SET_BIT(hospi->Instance->DIRCFGR,OSPI_DIRCFGR_DDREN);
    }
    else
    {
      CLEAR_BIT(hospi->Instance->CFGR,OSPI_CFGR_DTREN);
      CLEAR_BIT(hospi->Instance->DIRCFGR,OSPI_DIRCFGR_DDREN);    
    }
    if(cmd->AccessMode == OSPI_ACCESSMODE_INDIRECT)
    {
      WRITE_REG(hospi->Instance->INDWXS,cmd->Address);
      WRITE_REG(hospi->Instance->INDWXNB,cmd->NbData);

      /* Configure counters and size of the handle */
      hospi->TxXferCount = cmd->NbData;
      hospi->TxXferSize  = cmd->NbData;
    }
  }
  else if (cmd->DataMode == OSPI_DATA_READ)
  {
     WRITE_REG(hospi->Instance->SPCFGR,OSPI_RECEIVE_SRAM_SIZE-1);

     /* Command Set */
     MODIFY_REG(hospi->Instance->DIRCFGR,OSPI_DIRCFGR_ITYPE,   cmd->InstructionMode);
    
     if(cmd->InstructionSize == OSPI_INSTRUCTION_16_BITS)
     {
       SET_BIT(hospi->Instance->CFGR,OSPI_CFGR_DBOEN);    
       MODIFY_REG(hospi->Instance->OELR,OSPI_OELR_EROPC,(cmd->Instruction & 0xff)  <<OSPI_OELR_EROPC_Pos);         
       MODIFY_REG(hospi->Instance->DIRCFGR,OSPI_DIRCFGR_RONXIP,   (cmd->Instruction>>8)&0xff); 
     }
     else
     {
       CLEAR_BIT(hospi->Instance->CFGR,OSPI_CFGR_DBOEN); 
       MODIFY_REG(hospi->Instance->DIRCFGR,OSPI_DIRCFGR_RONXIP,   cmd->Instruction&0xff); 
     }
             
     /* Address Set */
     if(cmd->AddressSize == OSPI_ADDRESS_8_BITS)
     {
       MODIFY_REG(hospi->Instance->DSIZECFGR,OSPI_DSIZECFGR_ADSIZE,0x00);
     }
     else if(cmd->AddressSize == OSPI_ADDRESS_16_BITS)
     {
       MODIFY_REG(hospi->Instance->DSIZECFGR,OSPI_DSIZECFGR_ADSIZE,OSPI_DSIZECFGR_ADSIZE_0);
     }
     else if(cmd->AddressSize == OSPI_ADDRESS_24_BITS)
     {
       MODIFY_REG(hospi->Instance->DSIZECFGR,OSPI_DSIZECFGR_ADSIZE,OSPI_DSIZECFGR_ADSIZE_1);
     }
     else if(cmd->AddressSize == OSPI_ADDRESS_32_BITS)  
     {
       MODIFY_REG(hospi->Instance->DSIZECFGR,OSPI_DSIZECFGR_ADSIZE,OSPI_DSIZECFGR_ADSIZE_0  | OSPI_DSIZECFGR_ADSIZE_1);
     }    
     else
     {
     }  

     MODIFY_REG(hospi->Instance->DIRCFGR,OSPI_DIRCFGR_ADTYPE,  cmd->AddressMode );
     MODIFY_REG(hospi->Instance->DIRCFGR,OSPI_DIRCFGR_DTYPE,   cmd->TransferFormat);       
     MODIFY_REG(hospi->Instance->DIRCFGR,OSPI_DIRCFGR_DUMMY,   cmd->DummyCycles<<OSPI_DIRCFGR_DUMMY_Pos); 

     if(cmd->AlternateByteMode == OSPI_ALTERNATE_BYTES_DISABLE)
     {
       CLEAR_BIT(hospi->Instance->DIRCFGR,OSPI_DIRCFGR_MBEN);
     }
     else
     {
       SET_BIT(hospi->Instance->DIRCFGR,OSPI_DIRCFGR_MBEN);
       MODIFY_REG(hospi->Instance->MBCFGR,OSPI_MBCFGR_MODE,cmd->AlternateByte<<OSPI_MBCFGR_MODE_Pos);
     }

     /* Dtr Set */
     if(cmd->DdrMode == OSPI_DDR_CMD_ADDR_DATA)
     {
       SET_BIT(hospi->Instance->CFGR,OSPI_CFGR_DTREN);
       SET_BIT(hospi->Instance->DIRCFGR,OSPI_DIRCFGR_DDREN);
     }
     else if(cmd->DdrMode == OSPI_DDR_ADDR_DATA)  
     {
       CLEAR_BIT(hospi->Instance->CFGR,OSPI_CFGR_DTREN);
       SET_BIT(hospi->Instance->DIRCFGR,OSPI_DIRCFGR_DDREN);
     }
     else
     {
       CLEAR_BIT(hospi->Instance->CFGR,OSPI_CFGR_DTREN);
       CLEAR_BIT(hospi->Instance->DIRCFGR,OSPI_DIRCFGR_DDREN);    
     }

     MODIFY_REG(hospi->Instance->RDCCFGR,OSPI_RDCCFGR_SESEL,cmd->SampleEdge);     

     if(cmd->AdaptedLoopBackBypass == ENABLE)
     {
       SET_BIT(hospi->Instance->RDCCFGR,OSPI_RDCCFGR_BYPASS);
     }
     else
     {
       CLEAR_BIT(hospi->Instance->RDCCFGR,OSPI_RDCCFGR_BYPASS);          
     }
     
     if(cmd->AccessMode == OSPI_ACCESSMODE_INDIRECT)
     {
       CLEAR_BIT(hospi->Instance->CFGR,OSPI_CFGR_PPEN);
       WRITE_REG(hospi->Instance->INDRXS,cmd->Address);
       WRITE_REG(hospi->Instance->INDRXNB,cmd->NbData);

       /* Configure counters and size of the handle */
       hospi->RxXferCount = cmd->NbData;
       hospi->RxXferSize  = cmd->NbData;
     }
  } 
  else
  {
  } 

  MODIFY_REG(hospi->Instance->CFGR, OSPI_CFGR_DACEN | OSPI_CFGR_XIP | OSPI_CFGR_XIPIMM,cmd->AccessMode);
  if(cmd->AccessMode != OSPI_ACCESSMODE_INDIRECT)
  {
    for(int i= 0;i<2;i++)
    {
      __NOP();
    } 
    while((hospi->Instance->CFGR&OSPI_CFGR_DACEN)==0);
  }
  MODIFY_REG(hospi->Instance->RDCCFGR,OSPI_RDCCFGR_DDRDLY,cmd->DDRTransmitDelay<<OSPI_RDCCFGR_DDRDLY_Pos);

}

/**
  * @brief  Write data to FIFO.
  * @param  hospi OSPI handle
  * @param  pData Data buffer pointer
  * @param  dataLen Number of bytes to be written
  * @retval None
  */
void OSPI_WriteBuff(OSPI_HandleTypeDef *hospi, uint8_t *pData, uint32_t dataLen)
{
  UNUSED(hospi);
  uint8_t len32 = dataLen/4;
  uint8_t len8 = dataLen%4;
  uint8_t i = 0 ;
  uint32_t data = 0;

  for(i=0; i<len32; i++)
  {
    if(i==len32-1)
    {
      __HAL_OSPI_CLEAR_FLAG(hospi,OSPI_FLAG_IXLB);     
    }
    *(uint32_t *) OSPI_DEVICE_BASE = *(uint32_t *)(pData);
    pData+=4;
  }
  data = 0;
  if(len8>0)
  {
    for(int i=0;i<len8;i++)
    {
      data |=  ((uint32_t)(*pData++) << (i*8));
    }
    *(uint32_t *) OSPI_DEVICE_BASE = data;
  }
}

/**
  * @brief  Read data
  * @param  hospi OSPI handle
  * @param  pData Data buffer pointer
  * @param  dataLen Number of bytes to be written
  * @retval None
  */
void OSPI_ReadBuff(OSPI_HandleTypeDef *hospi, uint8_t *pData, uint32_t dataLen)
{
   UNUSED(hospi);
   uint32_t data;
   uint32_t len8 = dataLen%4;  
   uint32_t len32 = dataLen/4;
  
  for(uint32_t i=0; i<len32; i++)
  {
    if(i==len32-1)
    {
      __HAL_OSPI_CLEAR_FLAG(hospi,OSPI_FLAG_IXLB);      
    }
    *(uint32_t *)pData = *(uint32_t *) OSPI_DEVICE_BASE;
    pData+=4;
    
  }
  if (len8 != 0)
  {
    data = *(uint32_t *) OSPI_DEVICE_BASE;
    while (len8--)
    {
      *pData++ = (uint8_t)(data & 0xFFU);
      data >>= 8;
    }
  }
}

/**
  * @brief  DLL Wait Resync.
  * @param  hospi OSPI handle
  * @retval None
  */
static HAL_StatusTypeDef OSPI_DLLWaitResync(OSPI_HandleTypeDef *hospi)
{
  uint32_t tickstart = HAL_GetTick();
  SET_BIT(hospi->Instance->PCFGR,OSPI_PCFGR_RST);
  tickstart = HAL_GetTick();
  while((hospi->Instance->DOLR&OSPI_DOLR_DLLLOCK)==0)
  {
    if(HAL_GetTick()-tickstart>2000)
    {
      return HAL_ERROR;
    }
  }
  SET_BIT(hospi->Instance->PCFGR,OSPI_PCFGR_RESYNC);
  return HAL_OK;
}

/**
  * @brief  DLL Get Data
  * @param  calibration_status calibration status
  * @param  maxstart max start
  * @param  maxelements max elements
  * @retval None
  */
static void OSPI_DLLGetData(uint8_t *calibration_status,uint8_t *maxstart,uint8_t *maxelements)
{
  uint32_t previous_calibration_status = 1;
  uint32_t curr_elements = 0;
  uint32_t max_start = 0;
  uint32_t curr_start = 0;
  uint32_t max_elements = 0;
  for(uint32_t i = 0; i < 127; i++)
  {
    if (calibration_status[i] == 0)
    {
      curr_elements++;
      if (previous_calibration_status)
      {
        curr_start = i;
      }
    }
    else 
    {
      if (previous_calibration_status == 0)
      {
        if (max_elements < curr_elements)
        {
          max_elements = curr_elements;
          max_start = curr_start;
        }
        curr_elements = 0;
      }
    }
    previous_calibration_status = calibration_status[i];
  }
  
  if (max_elements < curr_elements)
  {
    max_elements = curr_elements;
    max_start = curr_start;
  }
  *maxstart = max_start;
  *maxelements = max_elements;
}

/**
  * @brief  DLL Data Check
  * @param  CalData Cal Data
  * @param  CalAddess Cal Address
  * @retval None
  */
static uint32_t OSPI_DLLDataCheck(uint32_t *CalData,uint32_t CalAddess)
{
  uint32_t dataread = 0;
  for(uint32_t j=0;j<32;j++)
  {
    dataread = *(uint32_t *)(OSPI_DEVICE_BASE+CalAddess+j*4);
    if(dataread != *(CalData+j*1))
    {
      return 1;
    }      
  } 
  return 0;
}

/**
  * @brief  DLL Config
  * @param  hospi OSPI handle
  * @param  CalAddress Cal Address
  * @param  CalData Cal Data
  * @retval None
  */
static HAL_StatusTypeDef OSPI_DLLConfig(OSPI_HandleTypeDef *hospi,uint32_t CalAddress,uint32_t *CalData) 
{
  UNUSED(hospi);
  
  uint8_t calibration_status[128] = {0};
  uint8_t max_elements =0 ;
  uint8_t max_start = 0 ;
  uint32_t Max_Steps = 128;
  __IO uint8_t successCount = 0;
  __IO uint8_t readerror = 0;
  __IO uint32_t rd_delay = 0;
  __IO uint32_t td_delay = 0;
  __IO uint32_t SuccessTXCount[128] = {0};
  __IO uint32_t TxPassed = 0;

  for(uint32_t txvalue=0;txvalue<Max_Steps;txvalue++)
  {
    successCount = 0;

    CLEAR_BIT(hospi->Instance->PCFGR,OSPI_PCFGR_RST);    
    MODIFY_REG(hospi->Instance->PCFGR,OSPI_PCFGR_TXDLLDLY,txvalue<<OSPI_PCFGR_TXDLLDLY_Pos);
    OSPI_DLLWaitResync(hospi);

    for (uint32_t rxdelay = 0; rxdelay < Max_Steps; rxdelay++)
    {
      /* Set RX clock delay */  
      CLEAR_BIT(hospi->Instance->PCFGR,OSPI_PCFGR_RST);     
      MODIFY_REG(hospi->Instance->PCFGR,OSPI_PCFGR_RXDLLDLY,rxdelay);
      OSPI_DLLWaitResync(hospi);
      
      readerror=OSPI_DLLDataCheck(CalData,CalAddress);
     
      if(readerror == 1 )
      {
        calibration_status[rxdelay]  = 1; 
      }
      else 
      {
        calibration_status[rxdelay]  = 0; 
      }    

      if (calibration_status[rxdelay] == 0)
      {
        successCount++;
      } 
    }
    SuccessTXCount[txvalue]=successCount;

    if(successCount>0x50)
    {
      TxPassed = 1;
      td_delay = txvalue;
      break;
    }
  }
  
  if(TxPassed == 0)
  {  
    uint32_t TxPassedNumber = 0 ;
    for(uint32_t i=0;i<Max_Steps;i++)
    {
      if(SuccessTXCount[i]!=0x00)
      {
        TxPassedNumber++;
      }
      calibration_status[i]=(SuccessTXCount[i]==0x00);   
    }
    if(TxPassedNumber == 0)
    {
      return HAL_ERROR;
    }

    OSPI_DLLGetData(calibration_status,&max_start,&max_elements);
    td_delay = max_start+(max_elements/2);
   }

  /* Cal RX Delay */
  CLEAR_BIT(hospi->Instance->PCFGR,OSPI_PCFGR_RST);
  MODIFY_REG(hospi->Instance->PCFGR,OSPI_PCFGR_TXDLLDLY,td_delay<<OSPI_PCFGR_TXDLLDLY_Pos);
  OSPI_DLLWaitResync(hospi);

  successCount = 0;
  for(uint32_t i = 0; i < Max_Steps; i++)
  {
    /* Set RX clock delay */  
    CLEAR_BIT(hospi->Instance->PCFGR,OSPI_PCFGR_RST);  
    MODIFY_REG(hospi->Instance->PCFGR,OSPI_PCFGR_RXDLLDLY,i);
    OSPI_DLLWaitResync(hospi);

    readerror=OSPI_DLLDataCheck(CalData,CalAddress); 
   
    if(readerror == 1 )
    {
      calibration_status[i]  = 1; 
    }
    else 
    {
      calibration_status[i]  = 0; 
    }    

    if (calibration_status[i] == 0)
    {
      successCount++;
    } 
  }

  if (successCount == 0)
  {
    return HAL_ERROR;
  }
    
  OSPI_DLLGetData(calibration_status,&max_start,&max_elements);
    
  rd_delay = max_start+(max_elements/2);

  CLEAR_BIT(hospi->Instance->PCFGR,OSPI_PCFGR_RST);

  MODIFY_REG(hospi->Instance->PCFGR,OSPI_PCFGR_RXDLLDLY,rd_delay<<OSPI_PCFGR_RXDLLDLY_Pos);

  OSPI_DLLWaitResync(hospi);

  /* Cal TX Delay */
  successCount = 0;
  for (uint32_t i = 0; i < Max_Steps; i++)
  {
    /* Set RX clock delay */  
    CLEAR_BIT(hospi->Instance->PCFGR,OSPI_PCFGR_RST);  
    MODIFY_REG(hospi->Instance->PCFGR,OSPI_PCFGR_TXDLLDLY,i<<OSPI_PCFGR_TXDLLDLY_Pos);
    OSPI_DLLWaitResync(hospi);

    readerror=OSPI_DLLDataCheck(CalData,CalAddress); 
    
    if(readerror == 1 )
    {
      calibration_status[i]  = 1; 
    }
    else 
    {
      calibration_status[i]  = 0; 
    }    

    if (calibration_status[i] == 0)
    {
      successCount++;
    } 
  }

  if (successCount == 0)
  {
    return HAL_ERROR;
  }
    
  OSPI_DLLGetData(calibration_status,&max_start,&max_elements);
    
  td_delay = max_start+(max_elements/2);

  CLEAR_BIT(hospi->Instance->PCFGR,OSPI_PCFGR_RST);

  MODIFY_REG(hospi->Instance->PCFGR,OSPI_PCFGR_TXDLLDLY,td_delay<<OSPI_PCFGR_TXDLLDLY_Pos);

  OSPI_DLLWaitResync(hospi);

  return HAL_OK;
}


/**
  * @}
  */

#endif /* HAL_OSPI_MODULE_ENABLED */
/**
  * @}
  */

/**
  * @}
  */

/************************ (C) COPYRIGHT Puya *****END OF FILE******************/
