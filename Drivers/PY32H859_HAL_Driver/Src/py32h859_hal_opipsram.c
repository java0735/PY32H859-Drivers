/**
  ******************************************************************************
  * @file    py32h859_hal_opipsram.c
  * @author  MCU Application Team
  * @brief   OPIPSRAM HAL module driver.
  *
  @verbatim
 ===============================================================================
  @endverbatim

  ==============================================================================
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

/** @addtogroup OPIPSRAM
  * @{
  */

#ifdef HAL_OPIPSRAM_MODULE_ENABLED

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/** @addtogroup OPIPSRAM_Private_Macros OPIPSRAM Private Macros
  * @{
  */

/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
/** @addtogroup OPIPSRAM_Private_Functions OPIPSRAM Private Functions
  * @{
  */
static HAL_StatusTypeDef OPIPSRAM_DLLDelayCalibration(OPIPSRAM_HandleTypeDef* hopipsram,uint8_t *td_delay, uint8_t *rd_delay);
static void OPIPSRAM_SoftReset(OPIPSRAM_HandleTypeDef* hopipsram);
static HAL_StatusTypeDef OPIPSRAM_DLLReset(OPIPSRAM_HandleTypeDef* hopipsram, uint8_t phase);
static void OPIPSRAM_ClockConfig(OPIPSRAM_HandleTypeDef* hopipsram, FunctionalState flag);
static void OPIPSRAM_SetMemCmd(OPIPSRAM_HandleTypeDef* hopipsram, uint32_t wr_mem, uint32_t rd_mem, uint32_t wr_reg, uint32_t rd_reg);


/* Exported functions --------------------------------------------------------*/

/** @defgroup OPIPSRAM_Exported_Functions OPIPSRAM Exported Functions
  * @{
  */

/** @defgroup OPIPSRAM_Exported_Functions_Group1 Initialization/de-initialization functions
  * @brief    Initialization and Configuration functions
  *
@verbatim
===============================================================================
            ##### Initialization and Configuration functions #####
 ===============================================================================
    [..]
    This subsection provides a set of functions allowing to :
      (+) Initialize the OPIPSRAM.
      (+) De-initialize the OPIPSRAM.

@endverbatim
  * @{
  */


/**
  * @brief  Perform the OPIPSRAM memory Initialization sequence
  * @param  hopipsram pointer to a OPIPSRAM_HandleTypeDef structure that contains
  *                the configuration information for OPIPSRAM module.
  * @param  Timing pointer to a Time_HandleTypeDef structure that contains
  *                the configuration information for OPIPSRAM module.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_OPIPSRAM_Init(OPIPSRAM_HandleTypeDef* hopipsram, OPIPSRAM_TimingTypeDef *Timing)
{
  /* Check the OPI Psram handle allocation */
  if (hopipsram == NULL)
  {
    return HAL_ERROR;
  }

  uint8_t rd_delay = 0x40;
  uint8_t td_delay = 0x40;
  uint32_t WriteDelay = 0;
  HAL_StatusTypeDef PhaseStatus;
  HAL_StatusTypeDef result = HAL_OK;

  /* Check the parameters */
  assert_param(IS_OPIPSRAM_ALL_INSTANCE(hopipsram->Instance));
  assert_param(IS_OPIPSRAM_CLOCK_DIV(hopipsram->Init.ClockDiv));
  assert_param(IS_OPIPSRAM_WRITE_MODE(hopipsram->Init.WriteMode));
  assert_param(IS_OPIPSRAM_READ_MODE(hopipsram->Init.ReadMode));
  assert_param(IS_OPIPSRAM_WRAP_SIZE(hopipsram->Init.WrapSize));
  assert_param(IS_OPIPSRAM_CHIP_SIZE(hopipsram->Init.ChipSize));
  assert_param(IS_OPIPSRAM_READ_LATENCY(hopipsram->Init.ReadLatency));
  assert_param(IS_OPIPSRAM_WRITE_LATENCY(hopipsram->Init.WriteLatency));

#if defined (USE_HAL_OPIPSRAM_REGISTER_CALLBACKS) && (USE_HAL_OPIPSRAM_REGISTER_CALLBACKS == 1U)
      /* Reset Callback pointers in HAL_OPIPSRAM_STATE_RESET only */
      hopipsram->ErrorCallback         = HAL_OPIPSRAM_ErrorCallback;
      hopipsram->TimeOutCallback       = HAL_OPIPSRAM_TimeOutCallback;

      if(hopipsram->MspInitCallback == NULL)
      {
        hopipsram->MspInitCallback = HAL_OPIPSRAM_MspInit;
      }

      /* Init the low level hardware */
      hopipsram->MspInitCallback(hopipsram);
#else
      /* Initialization of the low level hardware */
      HAL_OPIPSRAM_MspInit(hopipsram);
#endif /* defined (USE_HAL_OPIPSRAM_REGISTER_CALLBACKS) && (USE_HAL_OPIPSRAM_REGISTER_CALLBACKS == 1U) */

  hopipsram->State = HAL_OPIPSRAM_STATE_RESET;
  
  hopipsram->Device_Addr = (hopipsram->Instance == OPIPSRAM1) ? OPIPSRAM1_DEVICE_BASE : OPIPSRAM2_DEVICE_BASE;

  MODIFY_REG(hopipsram->Instance->OCFGR,OPIPSRAM_OCFGR_TCPH | OPIPSRAM_OCFGR_TCEM | OPIPSRAM_OCFGR_TCSP | OPIPSRAM_OCFGR_TCHD,\
                        (Timing->HoldTime<<OPIPSRAM_OCFGR_TCHD_Pos) | (Timing->SetupTime<<OPIPSRAM_OCFGR_TCSP_Pos ) \
                        | (Timing->LowTime<<OPIPSRAM_OCFGR_TCEM_Pos) | Timing->BurstHighTime);

  /* Modify the Clk Div */
  MODIFY_REG(hopipsram->Instance->CKCFGR, OPIPSRAM_CKCFGR_CKDIV, hopipsram->Init.ClockDiv);

  /* Modify the Chip Size */
  MODIFY_REG(hopipsram->Instance->CCFGR,OPIPSRAM_CCFGR_CSIZE,hopipsram->Init.ChipSize);

  if(hopipsram->Init.WriteLatency == OPIPSRAM_WRITE_LATENCY_3)
  {
    WriteDelay = 2;
  }
  else if(hopipsram->Init.WriteLatency == OPIPSRAM_WRITE_LATENCY_4)
  {
    WriteDelay = 3;
  }
  else if(hopipsram->Init.WriteLatency == OPIPSRAM_WRITE_LATENCY_5)
  {
    WriteDelay = 4;
  }
  else if(hopipsram->Init.WriteLatency == OPIPSRAM_WRITE_LATENCY_6)
  {
    WriteDelay = 5;
  }
  else if(hopipsram->Init.WriteLatency == OPIPSRAM_WRITE_LATENCY_7)
  {
    WriteDelay = 6;
  }

  MODIFY_REG(hopipsram->Instance->OWAIT,OPIPSRAM_OWAIT_MWWAIT,WriteDelay <<OPIPSRAM_OWAIT_MWWAIT_Pos);

  __HAL_OPIPSRAM_ENABLE_IT(hopipsram,OPIPSRAM_IT_TO);

   /* Reset DLL */
  for(uint8_t i = 0; i <= 7; i++)
  {
    PhaseStatus = OPIPSRAM_DLLReset(hopipsram, i);
    if(PhaseStatus == HAL_OK)
    {
      break;
    }
  }

  if(PhaseStatus != HAL_OK)
  {
    return HAL_ERROR;
  }

  if(hopipsram->Init.CalibrationEnable == ENABLE)
  {    
    result = OPIPSRAM_DLLDelayCalibration(hopipsram,&td_delay, &rd_delay);
  
    if(result != HAL_OK)
    {
      return HAL_ERROR;
    }
  }
  else
  {
    td_delay = hopipsram->Init.TxDelayValue;
    rd_delay = hopipsram->Init.RxDelayValue;
  }

  /* Set The WR Delay */
  MODIFY_REG(hopipsram->Instance->DDLYR, OPIPSRAM_DDLYR_WRDLY, td_delay << OPIPSRAM_DDLYR_WRDLY_Pos);

  /* Set the RD Delay */
  MODIFY_REG(hopipsram->Instance->DDLYR, OPIPSRAM_DDLYR_RDDLY, rd_delay << OPIPSRAM_DDLYR_RDDLY_Pos);
  
  /* DLL resync command  */
  SET_BIT(hopipsram->Instance->DLLRESYNC, OPIPSRAM_DLLRESYNC_DLLRESYNC);   
  
  OPIPSRAM_ClockConfig(hopipsram, ENABLE);
  
  OPIPSRAM_SoftReset(hopipsram);
  
  /* Set the Commnd */
  OPIPSRAM_SetMemCmd(hopipsram, hopipsram->Init.WriteMode, hopipsram->Init.ReadMode, OPIPSRAM_WRITE_REG_CMD, OPIPSRAM_READ_REG_CMD);
  
  /* Set Read Latency */ 
  hopipsram->Instance->MR0 = hopipsram->Init.ReadLatency; 
  
  /* Set PasrMode and Write Latency */
  hopipsram->Instance->MR4 = (hopipsram->Init.PasrMode | hopipsram->Init.WriteLatency); 
  
  /* Set MR8 */
  MODIFY_REG(hopipsram->Instance->MR8, (OPIPSRAM_MR8_BL | OPIPSRAM_MR8_BT | OPIPSRAM_MR8_RBX), \
                  (hopipsram->Init.WrapSize | hopipsram->Init.RBXEnable) );
  
  /* Set Prefetch */
  if(hopipsram->Init.PrefetchEnable == ENABLE)
  {
    MODIFY_REG(hopipsram->Instance->PREFT,OPIPSRAM_PREFT_PREFTCNT,hopipsram->Init.PrefetchCount << OPIPSRAM_PREFT_PREFTCNT_Pos);
    SET_BIT(hopipsram->Instance->PREFT,OPIPSRAM_PREFT_PREFTEN);
  } 
  else 
  {
    CLEAR_BIT(hopipsram->Instance->PREFT,OPIPSRAM_PREFT_PREFTEN);
  }
  hopipsram->State = HAL_OPIPSRAM_STATE_READY;
  return HAL_OK;
}

/**
  * @brief  Handle OPIPSRAM interrupt request.
  * @param  hopipsram : OPIPSRAM handle
  * @retval None
  */
void HAL_OSIPSRAM_IRQHandler(OPIPSRAM_HandleTypeDef *hopipsram)
{
  uint32_t flag           = hopipsram->Instance->TIMEOUT;
  uint32_t itsource       = hopipsram->Instance->TIMEOUT;

  /* OPIPSRAM timeout interrupt occurred --------------------------------------*/
  if (((flag & OPIPSRAM_FLAG_TO) != 0U) && ((itsource & OPIPSRAM_IT_TO) != 0U))
  {
    CLEAR_BIT(hopipsram->Instance->CKCFGR,OPIPSRAM_CKCFGR_CKEN | OPIPSRAM_CKCFGR_CSEN);
    __NOP();     __NOP();     __NOP();     __NOP();
    SET_BIT(hopipsram->Instance->CKCFGR,OPIPSRAM_CKCFGR_CKEN | OPIPSRAM_CKCFGR_CSEN);
    
    /* Clear flag */   
    __HAL_OPIPSRAM_CLEAR_FLAG(hopipsram,OPIPSRAM_FLAG_TO);

    if(hopipsram->State == HAL_OPIPSRAM_STATE_READY)
    {
    /* Timeout callback */
#if defined (USE_HAL_OPIPSRAM_REGISTER_CALLBACKS) && (USE_HAL_OPIPSRAM_REGISTER_CALLBACKS == 1U)
      hopipsram->TimeOutCallback(hopipsram);
#else
      HAL_OPIPSRAM_TimeOutCallback(hopipsram);
#endif /* (USE_HAL_OPIPSRAM_REGISTER_CALLBACKS) && (USE_HAL_OPIPSRAM_REGISTER_CALLBACKS == 1U) */
    }
  }
  else
  {
    /* Nothing to do */
  }
}

/**
  * @brief  Timeout callback.
  * @param  hopipsram : OPIPSRAM handle
  * @retval None
  */
__weak void HAL_OPIPSRAM_TimeOutCallback(OPIPSRAM_HandleTypeDef *hopipsram)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hopipsram);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_OPIPSRAM_TimeOutCallback could be implemented in the user file
   */
}

/**
  * @brief  Vendor ID
  * @param  hopipsram : pointer to a OPIPSRAM_HandleTypeDef structure that contains
  * @retval id
  */
uint8_t HAL_OPIPSRAM_VendorID(OPIPSRAM_HandleTypeDef* hopipsram)
{
  uint8_t vendor_id;
  vendor_id = hopipsram->Instance->MR1;
  return vendor_id;
}

/**
  * @brief  Enter Half Sleep.
  * @param  hopipsram : pointer to a OPIPSRAM_HandleTypeDef structure that contains
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_OPIPSRAM_EnterHalfSleep(OPIPSRAM_HandleTypeDef* hopipsram)
{
  uint32_t Timeout = 5; 
  uint32_t Tickstart = HAL_GetTick();
  /* MR6 Config */
  hopipsram->Instance->MR6 = OPIPSRAM_ULP_MODE_HALF_SLEEP; 
  
  while((hopipsram->Instance->OSR & OPIPSRAM_OSR_HSENTRY) != OPIPSRAM_OSR_HSENTRY)
  {
    if((HAL_GetTick() - Tickstart) > Timeout)
    {
      return HAL_ERROR;
    }
  }
  return HAL_OK;
}

/**
  * @brief  Exit Half Sleep.
  * @param  hopipsram : pointer to a OPIPSRAM_HandleTypeDef structure that contains
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_OPIPSRAM_ExitHalfSleep(OPIPSRAM_HandleTypeDef* hopipsram)
{
  uint32_t Timeout = 5; 
  uint32_t Tickstart = HAL_GetTick();
  /* MR6 Config */
  hopipsram->Instance->LER = OPIPSRAM_LER_LPEXIT;  
  
  while((hopipsram->Instance->OSR & OPIPSRAM_OSR_HSEXIT) != OPIPSRAM_OSR_HSEXIT)
  {
    if((HAL_GetTick() - Tickstart) > Timeout)
    {
      return HAL_ERROR;
    }
  }
  return HAL_OK;
}

/**
  * @brief  Enter Deep Power Down.
  * @param  hopipsram :  pointer to a OPIPSRAM_HandleTypeDef structure that contains
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_OPIPSRAM_EnterDeepPowerDown(OPIPSRAM_HandleTypeDef* hopipsram)
{
  uint32_t Timeout = 5; 
  uint32_t Tickstart = HAL_GetTick();
  /* MR6 Config */
  hopipsram->Instance->MR6 = OPIPSRAM_ULP_MODE_DEEP_POWERDOWN;  /* MR0 */
  
  while((hopipsram->Instance->OSR & OPIPSRAM_OSR_DPDENTRY) != OPIPSRAM_OSR_DPDENTRY)
  {
    if((HAL_GetTick() - Tickstart) > Timeout)
    {
      return HAL_ERROR;
    }
  }
  return HAL_OK;
}

/**
  * @brief  Exit Deep Power Down.
  * @param  hopipsram : pointer to a OPIPSRAM_HandleTypeDef structure that contains
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_OPIPSRAM_ExitDeepPowerDown(OPIPSRAM_HandleTypeDef* hopipsram)
{
  uint32_t Timeout = 5;
  uint32_t Tickstart = HAL_GetTick();
  /* MR6 Config */
  hopipsram->Instance->LER= OPIPSRAM_LER_LPEXIT;  
  
  while((hopipsram->Instance->OSR & OPIPSRAM_OSR_DPDENTRY) != OPIPSRAM_OSR_DPDENTRY)
  {
    if((HAL_GetTick() - Tickstart) > Timeout)
    {
      return HAL_ERROR;
    }
  }
  return HAL_OK;
}

/**
  * @brief  Delay Nop
  * @param  us
  * @retval HAL status
  */
static void OPIPSRAM_DelayNop(uint32_t us)
{
  /* Calculate the value required for a delay of macro-defined(Delay) */
  uint32_t RatioNops = us * (SystemCoreClock / 1000000U) / 4;

  for(uint32_t i=0; i<RatioNops;i++)
  {
    __NOP();
  }
}

/**
  * @brief  CS Clock Enable.
  * @param  hopipsram   : pointer to a OPIPSRAM_HandleTypeDef structure that contains
  * @param  State   :  Enable or Disable
  * @retval HAL status
  */
static void OPIPSRAM_ClockConfig(OPIPSRAM_HandleTypeDef* hopipsram, FunctionalState State)
{
  if(State == ENABLE)
  {
    /* Enable Clock */
    SET_BIT(hopipsram->Instance->CKCFGR, OPIPSRAM_CKCFGR_CKEN);
    /* Enable CS */
    SET_BIT(hopipsram->Instance->CKCFGR, OPIPSRAM_CKCFGR_CSEN);
  } 
  else
  {
    /* Disable Clock */
    CLEAR_BIT(hopipsram->Instance->CKCFGR, OPIPSRAM_CKCFGR_CKEN);
    /* Disable CS */
    CLEAR_BIT(hopipsram->Instance->CKCFGR, OPIPSRAM_CKCFGR_CSEN);
  }
}

/**
  * @brief  DLL Reset
  * @param  hopipsram :  pointer to a OPIPSRAM_HandleTypeDef structure that contains
  * @param  phase   :  Phase
  * @retval HAL status
  */
static HAL_StatusTypeDef OPIPSRAM_DLLReset(OPIPSRAM_HandleTypeDef* hopipsram, uint8_t phase)
{
  uint32_t Timeout = 200;
  uint32_t Tickstart = HAL_GetTick();
  OPIPSRAM_ClockConfig(hopipsram, DISABLE);
  
  MODIFY_REG(hopipsram->Instance->DMCR, OPIPSRAM_DMCR_PHASESEL, phase << OPIPSRAM_DMCR_PHASESEL_Pos);
  
  /* Step1: Write 0 */
  CLEAR_BIT(hopipsram->Instance->DLLRSTN, OPIPSRAM_DLLRSTN_DLLRSTN);   /* Reset DLL */
  /* Step2: Check if dll is lock_done */
  while((hopipsram->Instance->LDR & OPIPSRAM_LDR_LOCKDONE) != OPIPSRAM_LDR_LOCKDONE)
  {
    if((HAL_GetTick() - Tickstart) > Timeout)
    {
      return HAL_ERROR;
    }
  }
  return HAL_OK;
}


/**
  * @brief  Set MEM CMD
  * @param  hopipsram  :  pointer to a OPIPSRAM_HandleTypeDef structure that contains
  * @param  wr_mem  :  Write mem
  * @param  rd_mem  :  Read Mem
  * @param  wr_reg  :  Write Reg
  * @param  rd_reg  :  Read Reg
  * @retval HAL status
  */
static void OPIPSRAM_SetMemCmd(OPIPSRAM_HandleTypeDef* hopipsram, uint32_t wr_mem, uint32_t rd_mem, uint32_t wr_reg, uint32_t rd_reg)
{
  uint32_t tmp = 0;
  /* Set Mem Write Mode*/
  MODIFY_REG(tmp, OPIPSRAM_MCR_WMCMD, wr_mem);
  /* Set Mem Read Mode*/
  MODIFY_REG(tmp, OPIPSRAM_MCR_RMCMD, rd_mem);
  /* Set Reg Write Mode*/
  MODIFY_REG(tmp, OPIPSRAM_MCR_WRCMD, wr_reg);
  /* Set Reg Read Mode*/
  MODIFY_REG(tmp, OPIPSRAM_MCR_RRCMD, rd_reg);
  hopipsram->Instance->MCR = tmp;
}

/**
  * @brief  Soft reset
  * @param  hopipsram :  pointer to a OPIPSRAM_HandleTypeDef structure that contains
  * @retval HAL status
  */
static void OPIPSRAM_SoftReset(OPIPSRAM_HandleTypeDef* hopipsram)
{
  OPIPSRAM_SetMemCmd(hopipsram, OPIPSRAM_WRITE_MEM_CMD_LINEAR, OPIPSRAM_READ_MEM_CMD_LINEAR, OPIPSRAM_WRITE_REG_CMD_RESET, OPIPSRAM_READ_REG_CMD_RESET);
  hopipsram->Instance->MR0 = 0x0;  /* just send the reset cmd */
  OPIPSRAM_DelayNop(3); /* 3us */
  
}

/**
  * @brief  Read Check Data
  * @param  hopipsram :  pointer to a OPIPSRAM_HandleTypeDef structure that contains
  * @retval HAL status
  */
static HAL_StatusTypeDef OPIPSRAM_ReadCheckData(OPIPSRAM_HandleTypeDef* hopipsram)
{
  uint32_t expect_data[6] = {0xA55A6996, 0x5AA59669, 0xA5A55A5A, 0xFF00FF00, 0x00FF00FF, 0x12345678};
  uint32_t read_data;
  uint32_t addr = hopipsram->Device_Addr;
  uint8_t i;
  for(i = 0; i < 6; i++)
  {
    *(uint32_t *)(addr + i * 4 + hopipsram->Init.CalibrationAddress) = expect_data[i];
    read_data = *(uint32_t *)(addr + i * 4+ hopipsram->Init.CalibrationAddress);
    if(read_data != expect_data[i])
    {
      return HAL_ERROR;
    }
  }
  return HAL_OK;
}

/**
  * @brief  DLL Calibration
  * @param  hopipsram  :  pointer to a OPIPSRAM_HandleTypeDef structure that contains.
  * @param  td_delay : Write Delay.  
  * @param  rd_delay : Read Detect.
  * @retval None
  */
static HAL_StatusTypeDef OPIPSRAM_DLLDelayCalibration(OPIPSRAM_HandleTypeDef* hopipsram,uint8_t *td_delay, uint8_t *rd_delay)
{
  __IO  uint16_t i;
  __IO  uint32_t Max_Steps = 180;
  __IO  uint8_t  calibration_status[180]= {0};
  __IO  uint8_t  max_elements = 0, curr_elements = 0;
  __IO  uint8_t  max_start = 0, curr_start = 0;
  __IO  uint8_t  previous_calibration_status =1;
  __IO  uint16_t success_count = 0;
  __IO  uint32_t SuccessTXCount[180] = {0};
  __IO  uint32_t TxPassed = 0;
  
  SET_BIT(hopipsram->Instance->CKCFGR, OPIPSRAM_CKCFGR_CKEN);
  SET_BIT(hopipsram->Instance->CKCFGR, OPIPSRAM_CKCFGR_CSEN);

  for(uint32_t txvalue=179;txvalue>0;txvalue--)
  {
    success_count=0;
    MODIFY_REG(hopipsram->Instance->DDLYR, OPIPSRAM_DDLYR_WRDLY, txvalue << OPIPSRAM_DDLYR_WRDLY_Pos);
    
    for(uint32_t rxvalue = 0; rxvalue < Max_Steps; rxvalue++)
    {      
      /* Set RD DLL Delay */
      MODIFY_REG(hopipsram->Instance->DDLYR, OPIPSRAM_DDLYR_RDDLY, rxvalue << OPIPSRAM_DDLYR_RDDLY_Pos);
      
      /* DLL resync command */
      SET_BIT(hopipsram->Instance->DLLRESYNC, OPIPSRAM_DLLRESYNC_DLLRESYNC); 
           
      /* Set MEM_CMD */
      OPIPSRAM_SetMemCmd(hopipsram, OPIPSRAM_WRITE_MEM_CMD_LINEAR, OPIPSRAM_READ_MEM_CMD_LINEAR, OPIPSRAM_WRITE_REG_CMD, OPIPSRAM_READ_REG_CMD);
      
      /* MR0 Set latency */ 
      hopipsram->Instance->MR0 = hopipsram->Init.ReadLatency; 
      
      /* MR4 Set PASR MEM Area */
      hopipsram->Instance->MR4 = (hopipsram->Init.PasrMode | hopipsram->Init.WriteLatency); 
      
      /* MR8 Set Wrap */    
      MODIFY_REG(hopipsram->Instance->MR8, (OPIPSRAM_MR8_BL | OPIPSRAM_MR8_BT | OPIPSRAM_MR8_RBX), \
                      (hopipsram->Init.WrapSize | hopipsram->Init.RBXEnable) ); 
      
      calibration_status[rxvalue] = OPIPSRAM_ReadCheckData(hopipsram);  /* Report the data */
      
      /* Note the Success Count */
      if(calibration_status[rxvalue] == HAL_OK)
      {
        success_count++;
      }
    }

    SuccessTXCount[txvalue]=success_count;

    if(success_count>0x40)
    {
      TxPassed = 1;
     *td_delay = txvalue;
      break;
    }
  }

  if(TxPassed == 0)
  {  
    /* Default Fail */
    curr_elements = 0;
    previous_calibration_status = 1;
    
    for(uint32_t i = 0; i < Max_Steps; i++)
    {
      if (SuccessTXCount[i] != 0)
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
      previous_calibration_status = (SuccessTXCount[i]==0);
    }
    
    if (max_elements < curr_elements)
    {
      max_elements = curr_elements;
      max_start = curr_start;
    }  
      *td_delay = max_start+(max_elements/2);
   }

  MODIFY_REG(hopipsram->Instance->DDLYR,OPIPSRAM_DDLYR_WRDLY,*td_delay <<OPIPSRAM_DDLYR_WRDLY_Pos);

  SET_BIT(hopipsram->Instance->DLLRESYNC, OPIPSRAM_DLLRESYNC_DLLRESYNC); 

  SET_BIT(hopipsram->Instance->CKCFGR, OPIPSRAM_CKCFGR_CKEN);
  /* Enable CS */
  SET_BIT(hopipsram->Instance->CKCFGR, OPIPSRAM_CKCFGR_CSEN);
  success_count = 0;
  for (uint32_t rxvalue = 0; rxvalue < Max_Steps; rxvalue++)
  {  
    /* Set MEM_CMD */
    OPIPSRAM_SetMemCmd(hopipsram, OPIPSRAM_WRITE_MEM_CMD_LINEAR, OPIPSRAM_READ_MEM_CMD_LINEAR, OPIPSRAM_WRITE_REG_CMD, OPIPSRAM_READ_REG_CMD);
      
    /* MR0 Set latency */ 
    hopipsram->Instance->MR0 = hopipsram->Init.ReadLatency; 
      
    /* MR4 Set PASR MEM Area */
    hopipsram->Instance->MR4 = (hopipsram->Init.PasrMode | hopipsram->Init.WriteLatency); 
      
    /* MR8 Set Wrap */    
    MODIFY_REG(hopipsram->Instance->MR8, (OPIPSRAM_MR8_BL | OPIPSRAM_MR8_BT | OPIPSRAM_MR8_RBX), \
                      (hopipsram->Init.WrapSize | hopipsram->Init.RBXEnable) ); 

    /* Set RX clock delay */   
    MODIFY_REG(hopipsram->Instance->DDLYR, OPIPSRAM_DDLYR_RDDLY, rxvalue << OPIPSRAM_DDLYR_RDDLY_Pos);
    SET_BIT(hopipsram->Instance->DLLRESYNC, OPIPSRAM_DLLRESYNC_DLLRESYNC); 
    calibration_status[rxvalue] = OPIPSRAM_ReadCheckData(hopipsram);  /* Report the data */
    if (calibration_status[rxvalue] == HAL_OK)
    {
      success_count++;
    } 
  }

  if (success_count == 0)
  {
    return HAL_ERROR;
  }
    
  previous_calibration_status = 1;
  curr_elements = 0;
  max_start = 0;
  curr_start = 0;
  success_count = 0;
  max_elements = 0;

  for(i = 0; i < Max_Steps; i++)
  {
    if(calibration_status[i] == HAL_OK)  /* Current success */
    {
      curr_elements++;  /* Success count */
      if(previous_calibration_status) /* if fail, start again */
      {
        curr_start = i;  /* Mark */
      }
    }
    else /* Current Fail */
    {
      if(previous_calibration_status == 0) /* If Last is pass */
      {
        if(max_elements < curr_elements) /* if length larger */
        {
          max_elements = curr_elements;
          max_start = curr_start;  /* remark the start */
        }
        curr_elements = 0; /* Clear the length */
      }
    }
    previous_calibration_status = calibration_status[i];/* Mark the pre value */
  }
  
  if(max_elements < curr_elements) 
  {
    max_elements = curr_elements;
    max_start = curr_start;  
  }
  *rd_delay =  max_start + max_elements / 2;    


  MODIFY_REG(hopipsram->Instance->DDLYR,OPIPSRAM_DDLYR_RDDLY,*rd_delay <<OPIPSRAM_DDLYR_RDDLY_Pos);

  SET_BIT(hopipsram->Instance->DLLRESYNC, OPIPSRAM_DLLRESYNC_DLLRESYNC); 

  SET_BIT(hopipsram->Instance->CKCFGR, OPIPSRAM_CKCFGR_CKEN);
  /* Enable CS */
  SET_BIT(hopipsram->Instance->CKCFGR, OPIPSRAM_CKCFGR_CSEN);
  success_count = 0;
  for (uint32_t txvalue = 0; txvalue < Max_Steps; txvalue++)
  {  
    /* Set MEM_CMD */
    OPIPSRAM_SetMemCmd(hopipsram, OPIPSRAM_WRITE_MEM_CMD_LINEAR, OPIPSRAM_READ_MEM_CMD_LINEAR, OPIPSRAM_WRITE_REG_CMD, OPIPSRAM_READ_REG_CMD);
      
    /* MR0 Set latency */ 
    hopipsram->Instance->MR0 = hopipsram->Init.ReadLatency; 
      
    /* MR4 Set PASR MEM Area */
    hopipsram->Instance->MR4 = (hopipsram->Init.PasrMode | hopipsram->Init.WriteLatency); 
      
    /* MR8 Set Wrap */    
    MODIFY_REG(hopipsram->Instance->MR8, (OPIPSRAM_MR8_BL | OPIPSRAM_MR8_BT | OPIPSRAM_MR8_RBX), \
                      (hopipsram->Init.WrapSize | hopipsram->Init.RBXEnable) ); 

    /* Set RX clock delay */   
    MODIFY_REG(hopipsram->Instance->DDLYR, OPIPSRAM_DDLYR_WRDLY, txvalue << OPIPSRAM_DDLYR_WRDLY_Pos);
    SET_BIT(hopipsram->Instance->DLLRESYNC, OPIPSRAM_DLLRESYNC_DLLRESYNC); 
    calibration_status[txvalue] = OPIPSRAM_ReadCheckData(hopipsram);  /* Report the data */
    if (calibration_status[txvalue] == HAL_OK)
    {
      success_count++;
    } 
  }

  if (success_count == 0)
  {
    return HAL_ERROR;
  }
    
  previous_calibration_status = 1;
  curr_elements = 0;
  max_start = 0;
  curr_start = 0;
  success_count = 0;
  max_elements = 0;

  for(i = 0; i < Max_Steps; i++)
  {
    if(calibration_status[i] == HAL_OK)  /* Current success */
    {
      curr_elements++;  /* Success count */
      if(previous_calibration_status) /* if fail, start again */
      {
        curr_start = i;  /* Mark */
      }
    }
    else /* Current Fail */
    {
      if(previous_calibration_status == 0) /* If Last is pass */
      {
        if(max_elements < curr_elements) /* if length larger */
        {
          max_elements = curr_elements;
          max_start = curr_start;  /* remark the start */
        }
        curr_elements = 0; /* Clear the length */
      }
    }
    previous_calibration_status = calibration_status[i];/* Mark the pre value */
  }
  
  if(max_elements < curr_elements) 
  {
    max_elements = curr_elements;
    max_start = curr_start;  
  }

  *td_delay =  max_start + max_elements / 2;   


  MODIFY_REG(hopipsram->Instance->DDLYR,OPIPSRAM_DDLYR_WRDLY,*td_delay <<OPIPSRAM_DDLYR_WRDLY_Pos);

  SET_BIT(hopipsram->Instance->DLLRESYNC, OPIPSRAM_DLLRESYNC_DLLRESYNC); 

  SET_BIT(hopipsram->Instance->CKCFGR, OPIPSRAM_CKCFGR_CKEN);
  /* Enable CS */
  SET_BIT(hopipsram->Instance->CKCFGR, OPIPSRAM_CKCFGR_CSEN);
  success_count = 0;
  for (uint32_t rxvalue = 0; rxvalue < Max_Steps; rxvalue++)
  {  
    /* Set MEM_CMD */
    OPIPSRAM_SetMemCmd(hopipsram, OPIPSRAM_WRITE_MEM_CMD_LINEAR, OPIPSRAM_READ_MEM_CMD_LINEAR, OPIPSRAM_WRITE_REG_CMD, OPIPSRAM_READ_REG_CMD);
      
    /* MR0 Set latency */ 
    hopipsram->Instance->MR0 = hopipsram->Init.ReadLatency; 
      
    /* MR4 Set PASR MEM Area */
    hopipsram->Instance->MR4 = (hopipsram->Init.PasrMode | hopipsram->Init.WriteLatency); 
      
    /* MR8 Set Wrap */    
    MODIFY_REG(hopipsram->Instance->MR8, (OPIPSRAM_MR8_BL | OPIPSRAM_MR8_BT | OPIPSRAM_MR8_RBX), \
                      (hopipsram->Init.WrapSize | hopipsram->Init.RBXEnable) ); 

    /* Set RX clock delay */   
    MODIFY_REG(hopipsram->Instance->DDLYR, OPIPSRAM_DDLYR_RDDLY, rxvalue << OPIPSRAM_DDLYR_RDDLY_Pos);
    SET_BIT(hopipsram->Instance->DLLRESYNC, OPIPSRAM_DLLRESYNC_DLLRESYNC); 
    calibration_status[rxvalue] = OPIPSRAM_ReadCheckData(hopipsram);  /* Report the data */
    if (calibration_status[rxvalue] == HAL_OK)
    {
      success_count++;
    } 
  }

  if (success_count == 0)
  {
    return HAL_ERROR;
  }
    
  previous_calibration_status = 1;
  curr_elements = 0;
  max_start = 0;
  curr_start = 0;
  success_count = 0;
  max_elements = 0;

  for(i = 0; i < Max_Steps; i++)
  {
    if(calibration_status[i] == HAL_OK)  /* Current success */
    {
      curr_elements++;  /* Success count */
      if(previous_calibration_status) /* if fail, start again */
      {
        curr_start = i;  /* Mark */
      }
    }
    else /* Current Fail */
    {
      if(previous_calibration_status == 0) /* If Last is pass */
      {
        if(max_elements < curr_elements) /* if length larger */
        {
          max_elements = curr_elements;
          max_start = curr_start;  /* remark the start */
        }
        curr_elements = 0; /* Clear the length */
      }
    }
    previous_calibration_status = calibration_status[i];/* Mark the pre value */
  }
  
  if(max_elements < curr_elements) 
  {
    max_elements = curr_elements;
    max_start = curr_start;  
  }
  *rd_delay =  max_start + max_elements / 2;    

  return HAL_OK; 
} 

/**
  * @brief De-Initialize the OPIPSRAM peripheral.
  * @param hopipsram OPIPSRAM handle
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_OPIPSRAM_DeInit(OPIPSRAM_HandleTypeDef *hopipsram)
{
  /* Check the QSPI handle allocation */
  if(hopipsram == NULL)
  {
    return HAL_ERROR;
  }

#if (USE_HAL_OPIPSRAM_REGISTER_CALLBACKS == 1)
  if(hqspi->MspDeInitCallback == NULL)
  {
    hqspi->MspDeInitCallback = HAL_OPIPSRAM_MspDeInit;
  }

  /* DeInit the low level hardware */
  hqspi->MspDeInitCallback(hqspi);
#else
  /* DeInit the low level hardware: GPIO, CLOCK, NVIC... */
  HAL_OPIPSRAM_MspDeInit(hopipsram);
#endif

  /* Set OPIPSRAM error code to none */
  hopipsram->ErrorCode = HAL_OPIPSRAM_ERROR_NONE;

  /* Initialize the QSPI state */
  hopipsram->State = HAL_OPIPSRAM_STATE_RESET;

  return HAL_OK;
}

/**
  * @brief Initialize the OPIPSRAM MSP.
  * @param hopipsram OPIPSRAM handle
  * @retval None
  */
__weak void HAL_OPIPSRAM_MspInit(OPIPSRAM_HandleTypeDef *hopipsram)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hopipsram);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_OPIPSRAM_MspInit can be implemented in the user file
   */
}

/**
  * @brief DeInitialize the OPIPSRAM MSP.
  * @param hopipsram OPIPSRAM handle
  * @retval None
  */
__weak void HAL_OPIPSRAM_MspDeInit(OPIPSRAM_HandleTypeDef *hopipsram)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hopipsram);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_OPIPSRAM_MspDeInit can be implemented in the user file
   */
}

/**
  * @}
  */

#endif /* HAL_OPIPSRAM_MODULE_ENABLED */
/**
  * @}
  */

/**
  * @}
  */

/************************ (C) COPYRIGHT Puya *****END OF FILE******************/
