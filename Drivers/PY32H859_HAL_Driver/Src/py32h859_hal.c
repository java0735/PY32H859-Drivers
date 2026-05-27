/**
  ******************************************************************************
  * @file    py32h859_hal.c
  * @author  MCU Application Team
  * @brief   HAL module driver.
  *          This is the common part of the HAL initialization
  *
  @verbatim
  ==============================================================================
                     ##### How to use this driver #####
  ==============================================================================
    [..]
    The common HAL driver contains a set of generic and common APIs that can be
    used by the PPP peripheral drivers and the user to start using the HAL.
    [..]
    The HAL contains two APIs' categories:
         (+) Common HAL APIs
         (+) Services HAL APIs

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

/** @defgroup HAL HAL
  * @brief HAL module driver.
  * @{
  */

#ifdef HAL_MODULE_ENABLED

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/

/** @defgroup HAL_Private_Constants HAL Private Constants
  * @{
  */
/**
 * @brief PY32H859 HAL Driver version number V0.0.1
   */
#define __PY32H859_HAL_VERSION_MAIN   (0x00U) /*!< [31:24] main version */
#define __PY32H859_HAL_VERSION_SUB1   (0x00U) /*!< [23:16] sub1 version */
#define __PY32H859_HAL_VERSION_SUB2   (0x01U) /*!< [15:8]  sub2 version */
#define __PY32H859_HAL_VERSION_RC     (0x00U) /*!< [7:0]  release candidate */
#define __PY32H859_HAL_VERSION         ((__PY32H859_HAL_VERSION_MAIN << 24)\
                                        |(__PY32H859_HAL_VERSION_SUB1 << 16)\
                                        |(__PY32H859_HAL_VERSION_SUB2 << 8 )\
                                        |(__PY32H859_HAL_VERSION_RC))

#define IDCODE_DEVID_MASK    0x00000FFFU

/**
  * @}
  */

/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/

/** @defgroup HAL_Exported_Variables  HAL Exported Variables
  * @{
  */
__IO uint32_t uwTick;
uint32_t uwTickPrio = (1UL << __NVIC_PRIO_BITS); /* Invalid PRIO */
uint32_t uwTickFreq = HAL_TICK_FREQ_DEFAULT;  /* 1KHz */
/**
  * @}
  */
/* Private function prototypes -----------------------------------------------*/
/* Exported functions ---------------------------------------------------------*/

/** @defgroup HAL_Exported_Functions HAL Exported Functions
  * @{
  */

/** @defgroup HAL_Exported_Functions_Group1 Initialization and de-initialization Functions
 *  @brief    Initialization and de-initialization functions
 *
@verbatim
 ===============================================================================
              ##### Initialization and de-initialization functions #####
 ===============================================================================
   [..]  This section provides functions allowing to:
      (+) Initializes the Flash interface, the NVIC allocation and initial clock
          configuration. It initializes the systick also when timeout is needed
          and the backup domain when enabled.
      (+) de-Initializes common part of the HAL.
      (+) Configure The time base source to have 1ms time base with a dedicated
          Tick interrupt priority.
        (++) SysTick timer is used by default as source of time base, but user
             can eventually implement his proper time base source (a general purpose
             timer for example or other time source), keeping in mind that Time base
             duration should be kept 1ms since PPP_TIMEOUT_VALUEs are defined and
             handled in milliseconds basis.
        (++) Time base configuration function (HAL_InitTick ()) is called automatically
             at the beginning of the program after reset by HAL_Init() or at any time
             when clock is configured, by HAL_RCC_ClockConfig().
        (++) Source of time base is configured  to generate interrupts at regular
             time intervals. Care must be taken if HAL_Delay() is called from a
             peripheral ISR process, the Tick interrupt line must have higher priority
            (numerically lower) than the peripheral interrupt. Otherwise the caller
            ISR process will be blocked.
       (++) functions affecting time base configurations are declared as __weak
             to make  override possible  in case of other  implementations in user file.
@endverbatim
  * @{
  */

/**
  * @brief  This function is used to initialize the HAL Library; it must be the first
  *         instruction to be executed in the main program (before to call any other
  *         HAL function), it performs the following:
  *           Configure the Flash prefetch.
  *           Configures the SysTick to generate an interrupt each 1 millisecond,
  *           which is clocked by the HSI (at this stage, the clock is not yet
  *           configured and thus the system is running from the internal HSI at 16 MHz).
  *           Set NVIC Group Priority to 4.
  *           Calls the HAL_MspInit() callback function defined in user file
  *           "py32h859_hal_msp.c" to do the global low level hardware initialization
  *
  * @note   SysTick is used as time base for the HAL_Delay() function, the application
  *         need to ensure that the SysTick time base is always set to 1 millisecond
  *         to have correct HAL operation.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_Init(void)
{
  HAL_StatusTypeDef  status = HAL_OK;
  /* Set Interrupt Group Priority */
  HAL_NVIC_SetPriorityGrouping(NVIC_PRIORITYGROUP_4);
  
  /* Update the SystemCoreClock global variable */
//  SystemCoreClock = HAL_RCC_GetSysClockFreq() / (((RCC->CFGR & RCC_CFGR_BUSPRE) >> RCC_CFGR_BUSPRE_Pos) + 1U);
  
  /* Select BUSCLK as SysTick clock source */
  HAL_SYSTICK_CLKSourceConfig(SYSTICK_CLKSOURCE_BUSCLK);
  
  /* Use SysTick as time base source and configure 1ms tick (default clock after Reset is HSI) */
  if (HAL_InitTick(TICK_INT_PRIORITY) != HAL_OK)
  {
    status = HAL_ERROR;
  }
  else
  {
    /* Init the low level hardware */
    HAL_MspInit();
  }

  /* Return function status */
  return status;
}

/**
  * @brief This function de-Initializes common part of the HAL and stops the systick.
  *        of time base.
  * @note This function is optional.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DeInit(void)
{
  /* Reset of all peripherals */
//  __HAL_RCC_APB1_FORCE_RESET();
//  __HAL_RCC_APB1_RELEASE_RESET();

//  __HAL_RCC_APB2_FORCE_RESET();
//  __HAL_RCC_APB2_RELEASE_RESET();
//  
//  __HAL_RCC_AHB_FORCE_RESET();
//  __HAL_RCC_AHB_RELEASE_RESET();
//  
//  __HAL_RCC_IOP_FORCE_RESET();
//  __HAL_RCC_IOP_RELEASE_RESET();

  /* De-Init the low level hardware */
  HAL_MspDeInit();

  /* Return function status */
  return HAL_OK;
}

/**
  * @brief  Initialize the MSP.
  * @retval None
  */
__weak void HAL_MspInit(void)
{
  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_MspInit could be implemented in the user file
   */
}

/**
  * @brief  DeInitializes the MSP.
  * @retval None
  */
__weak void HAL_MspDeInit(void)
{
  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_MspDeInit could be implemented in the user file
   */
}

/**
  * @brief This function configures the source of the time base.
  *        The time source is configured  to have 1ms time base with a dedicated
  *        Tick interrupt priority.
  * @note This function is called  automatically at the beginning of program after
  *       reset by HAL_Init() or at any time when clock is reconfigured  by HAL_RCC_ClockConfig().
  * @note In the default implementation, SysTick timer is the source of time base.
  *       It is used to generate interrupts at regular time intervals.
  *       Care must be taken if HAL_Delay() is called from a peripheral ISR process,
  *       The SysTick interrupt must have higher priority (numerically lower)
  *       than the peripheral interrupt. Otherwise the caller ISR process will be blocked.
  *       The function is declared as __weak  to be overwritten  in case of other
  *       implementation  in user file.
  * @param TickPriority Tick interrupt priority.
  * @retval HAL status
  */
__weak HAL_StatusTypeDef HAL_InitTick(uint32_t TickPriority)
{
  uint32_t ticknumber = 0U;
  uint32_t systicksel;

  /* Check uwTickFreq for MisraC 2012 (even if uwTickFreq is a enum type that don't take the value zero)*/
  if ((uint32_t)uwTickFreq == 0UL)
  {
    return HAL_ERROR;
  }

  /* Check Clock source to calculate the tickNumber */
  if (READ_BIT(SysTick->CTRL, SysTick_CTRL_CLKSOURCE_Msk) == SysTick_CTRL_CLKSOURCE_Msk)
  {
    /* HCLK selected as SysTick clock source */
    ticknumber = SystemCoreClock / (1000UL / (uint32_t)uwTickFreq);
  }
  else
  {
    systicksel = HAL_SYSTICK_GetCLKSourceConfig();
    switch (systicksel)
    {
      /* BUSCLK_DIV16 selected as SysTick clock source */
      case SYSTICK_CLKSOURCE_BUSCLK_DIV16:
        /* Calculate tick value */
        ticknumber = (SystemCoreClock / (16000UL / (uint32_t)uwTickFreq));
        break;
      /* LSI selected as SysTick clock source */
      case SYSTICK_CLKSOURCE_LSI:
        /* Calculate tick value */
        ticknumber = (LSI_VALUE / (1000UL / (uint32_t)uwTickFreq));
        break;
      /* LSE selected as SysTick clock source */
      case SYSTICK_CLKSOURCE_LSE:
        /* Calculate tick value */
        ticknumber = (LSE_VALUE / (1000UL / (uint32_t)uwTickFreq));
        break;
      default:
        /* Nothing to do */
        break;
    }
  }
  
  /* Configure the SysTick to have interrupt in 1ms time basis*/
  if (HAL_SYSTICK_Config(ticknumber) > 0U)
  {
    return HAL_ERROR;
  }

  /* Configure the SysTick IRQ priority */
  if (TickPriority < (1UL << __NVIC_PRIO_BITS))
  {
    HAL_NVIC_SetPriority(SysTick_IRQn, TickPriority, 0U);
    uwTickPrio = TickPriority;
  }
  else
  {
    return HAL_ERROR;
  }

  /* Return function status */
  return HAL_OK;
}

/**
  * @}
  */

/** @defgroup HAL_Exported_Functions_Group2 HAL Control functions
  *  @brief    HAL Control functions
  *
@verbatim
 ===============================================================================
                      ##### HAL Control functions #####
 ===============================================================================
    [..]  This section provides functions allowing to:
      (+) Provide a tick value in millisecond
      (+) Provide a blocking delay in millisecond
      (+) Suspend the time base source interrupt
      (+) Resume the time base source interrupt
      (+) Get the HAL API driver version
      (+) Get the device identifier
      (+) Get the device revision identifier
@endverbatim
  * @{
  */

/**
  * @brief This function is called to increment  a global variable "uwTick"
  *        used as application time base.
  * @note In the default implementation, this variable is incremented each 1ms
  *       in SysTick ISR.
  * @note This function is declared as __weak to be overwritten in case of other
  *      implementations in user file.
  * @retval None
  */
__weak void HAL_IncTick(void)
{
  uwTick += uwTickFreq;
}

/**
  * @brief Provides a tick value in millisecond.
  * @note  This function is declared as __weak to be overwritten in case of other
  *       implementations in user file.
  * @retval tick value
  */
__weak uint32_t HAL_GetTick(void)
{
  return uwTick;
}

/**
  * @brief This function returns a tick priority.
  * @retval tick priority
  */
uint32_t HAL_GetTickPrio(void)
{
  return uwTickPrio;
}

/**
  * @brief Set new tick Freq.
  * @retval status
  */
HAL_StatusTypeDef HAL_SetTickFreq(uint32_t Freq)
{
  HAL_StatusTypeDef status  = HAL_OK;
  uint32_t prevTickFreq;

  assert_param(IS_TICKFREQ(Freq));

  if (uwTickFreq != Freq)
  {
    /* Back up uwTickFreq frequency */
    prevTickFreq = uwTickFreq;

    /* Update uwTickFreq global variable used by HAL_InitTick() */
    uwTickFreq = Freq;

    /* Apply the new tick Freq  */
    status = HAL_InitTick(uwTickPrio);

    if (status != HAL_OK)
    {
      /* Restore previous tick frequency */
      uwTickFreq = prevTickFreq;
    }
  }

  return status;
}
/**
  * @brief Return tick frequency.
  * @retval tick period in Hz
  */
uint32_t HAL_GetTickFreq(void)
{
  return uwTickFreq;
}

/**
  * @brief This function provides minimum delay (in milliseconds) based
  *        on variable incremented.
  * @note In the default implementation , SysTick timer is the source of time base.
  *       It is used to generate interrupts at regular time intervals where uwTick
  *       is incremented.
  * @note This function is declared as __weak to be overwritten in case of other
  *       implementations in user file.
  * @param Delay specifies the delay time length, in milliseconds.
  * @retval None
  */
__weak void HAL_Delay(uint32_t Delay)
{
  uint32_t tickstart = HAL_GetTick();
  uint32_t wait = Delay;

  /* Add a freq to guarantee minimum wait */
  if (wait < HAL_MAX_DELAY)
  {
    wait += (uint32_t)(uwTickFreq);
  }

  while ((HAL_GetTick() - tickstart) < wait)
  {
  }
}

/**
  * @brief Suspend Tick increment.
  * @note In the default implementation , SysTick timer is the source of time base. It is
  *       used to generate interrupts at regular time intervals. Once HAL_SuspendTick()
  *       is called, the SysTick interrupt will be disabled and so Tick increment
  *       is suspended.
  * @note This function is declared as __weak to be overwritten in case of other
  *       implementations in user file.
  * @retval None
  */
__weak void HAL_SuspendTick(void)
{
  /* Disable SysTick Interrupt */
  CLEAR_BIT(SysTick->CTRL, SysTick_CTRL_TICKINT_Msk);
}

/**
  * @brief Resume Tick increment.
  * @note In the default implementation , SysTick timer is the source of time base. It is
  *       used to generate interrupts at regular time intervals. Once HAL_ResumeTick()
  *       is called, the SysTick interrupt will be enabled and so Tick increment
  *       is resumed.
  * @note This function is declared as __weak to be overwritten in case of other
  *       implementations in user file.
  * @retval None
  */
__weak void HAL_ResumeTick(void)
{
  /* Enable SysTick Interrupt */
  SET_BIT(SysTick->CTRL, SysTick_CTRL_TICKINT_Msk);
}

/**
  * @brief  Returns the HAL revision
  * @retval version 0xXYZR (8bits for each decimal, R for RC)
  */
uint32_t HAL_GetHalVersion(void)
{
  return __PY32H859_HAL_VERSION;
}

/**
  * @brief Returns the device revision identifier.
  * @retval Device revision identifier
  */
//uint32_t HAL_GetREVID(void)
//{
//  return ((DBGMCU->IDCODE) >> DBG_IDCODE_REV_ID_Pos);
//}

///**
//  * @brief  Returns the device identifier.
//  * @retval Device identifier
//  */
//uint32_t HAL_GetDEVID(void)
//{
//  return ((DBGMCU->IDCODE) & IDCODE_DEVID_MASK);
//}

///**
//  * @brief  Returns first word of the unique device identifier (UID based on 512 Bytes)
//  * @param  WordNumber Word number to read, this parameter must be a number between 
//            Min_Data = 0 and Max_Data = 127
//  * @retval Device identifier
//  */
//uint32_t HAL_GetUID(uint8_t WordNumber)
//{
//   return(READ_REG(*((uint32_t *)(UID_BASE + WordNumber * 4U))));
//}
///**
//  * @}
//  */

///** @defgroup HAL_Exported_Functions_Group3 HAL Debug functions
//  *  @brief    HAL Debug functions
//  *
//@verbatim
// ===============================================================================
//                      ##### HAL Debug functions #####
// ===============================================================================
//    [..]  This section provides functions allowing to:
//      (+) Enable/Disable Debug module during SLEEP mode
//      (+) Enable/Disable Debug module during STOP modes
//      (+) Enable/Disable Debug module during STANDBY mode

//@endverbatim
//  * @{
//  */

///**
//  * @brief  Enable the Debug Module during SLEEP mode
//  * @retval None
//  */
//void HAL_DBGMCU_EnableDBGSleepMode(void)
//{
//  SET_BIT(DBGMCU->CR, DBG_CR_DBG_SLEEP);
//}

///**
//  * @brief  Disable the Debug Module during SLEEP mode
//  * @retval None
//  */
//void HAL_DBGMCU_DisableDBGSleepMode(void)
//{
//  CLEAR_BIT(DBGMCU->CR, DBG_CR_DBG_SLEEP);
//}

///**
//  * @brief  Enable the Debug Module during STOP mode
//  * @retval None
//  */
//void HAL_DBGMCU_EnableDBGStopMode(void)
//{
//  SET_BIT(DBGMCU->CR, DBG_CR_DBG_STOP);
//}

///**
//  * @brief  Disable the Debug Module during STOP mode
//  * @retval None
//  */
//void HAL_DBGMCU_DisableDBGStopMode(void)
//{
//  CLEAR_BIT(DBGMCU->CR, DBG_CR_DBG_STOP);
//}

///**
//  * @brief  Enable the Debug Module during STANDBY mode
//  * @retval None
//  */
//void HAL_DBGMCU_EnableDBGStandbyMode(void)
//{
//  SET_BIT(DBGMCU->CR, DBG_CR_DBG_STDBY);
//}

///**
//  * @brief  Disable the Debug Module during STANDBY mode
//  * @retval None
//  */
//void HAL_DBGMCU_DisableDBGStandbyMode(void)
//{
//  CLEAR_BIT(DBGMCU->CR, DBG_CR_DBG_STDBY);
//}

///**
//  * @}
//  */

///** @defgroup HAL_Exported_Functions_Group4 HAL SYSCFG configuration functions
//  *  @brief    HAL SYSCFG configuration functions
//  *
//@verbatim
// ===============================================================================
//                      ##### HAL SYSCFG configuration functions #####
// ===============================================================================
//    [..]  This section provides functions allowing to:

//@endverbatim
//  * @{
//  */

///**
//  * @brief  Get memory mapping at address 0x00000000
//  * @retval Returned value can be one of the following values:
//  *         @arg @ref SYSCFG_BOOT_MAINFLASH
//  *         @arg @ref SYSCFG_BOOT_SYSTEMFLASH
//  *         @arg @ref SYSCFG_BOOT_SRAM_ITCM
//  */
//uint32_t HAL_SYSCFG_GetRemapMemory(void)
//{
//  return (uint32_t)(READ_BIT(SYSCFG->CFGR1, SYSCFG_CFGR1_BOOT_MODE));
//}

///**
//  * @brief  Set Ethernet physical interface.
//  * @param  Interface This parameter can be one of the following values:
//  *         @arg @ref SYSCFG_ETH_PHY_MII
//  *         @arg @ref SYSCFG_ETH_PHY_RMII
//  * @retval None
//  */
//void HAL_SYSCFG_SetETHPhysicalInterface(uint32_t Interface)
//{
//  MODIFY_REG(SYSCFG->CFGR1, SYSCFG_CFGR1_ETH_PHYSEL, Interface);
//}

///**
//  * @brief  Get Ethernet physical interface.
//  * @retval Returned value can be one of the following values:
//  *         @arg @ref SYSCFG_ETH_PHY_MII
//  *         @arg @ref SYSCFG_ETH_PHY_RMII
//  */
//uint32_t HAL_SYSCFG_GetETHPhysicalInterface(void)
//{
//  return (uint32_t)(READ_BIT(SYSCFG->CFGR1, SYSCFG_CFGR1_ETH_PHYSEL));
//}

///**
//  * @brief  Set FSMC Mux
//  * @param  Mux This parameter can be one of the following values:
//  *         @arg @ref SYSCFG_FSMC_MUX_SRAM
//  *         @arg @ref SYSCFG_FSMC_MUX_SDRAM
//  *         @arg @ref SYSCFG_FSMC_MUX_NAND
//  * @retval None
//  */
//void HAL_SYSCFG_SetFSMCMux(uint32_t Mux)
//{
//  MODIFY_REG(SYSCFG->CFGR1, SYSCFG_CFGR1_FSMC_MUX, Mux);
//}

///**
//  * @brief  Get FSMC Mux
//  * @retval Returned value can be one of the following values:
//  *         @arg @ref SYSCFG_FSMC_MUX_SRAM
//  *         @arg @ref SYSCFG_FSMC_MUX_SDRAM
//  *         @arg @ref SYSCFG_FSMC_MUX_NAND
//  */
//uint32_t HAL_SYSCFG_GetFSMCMux(void)
//{
//  return (uint32_t)(READ_BIT(SYSCFG->CFGR1, SYSCFG_CFGR1_FSMC_MUX));
//}

///**
//  * @brief  Set QSPI Mode
//  * @param  Mode This parameter can be one of the following values:
//  *         @arg @ref SYSCFG_QSPI_DUALFLASH_DISABLE
//  *         @arg @ref SYSCFG_QSPI_DUALFLASH_ENABLE
//  * @retval None
//  */
//void HAL_SYSCFG_SetQSPIMode(uint32_t Mode)
//{
//  MODIFY_REG(SYSCFG->CFGR1, SYSCFG_CFGR1_QUAD_QSPI_MODE, Mode);
//}

///**
//  * @brief  Get QSPI Mode
//  * @retval Returned value can be one of the following values:
//  *         @arg @ref SYSCFG_QSPI_DUALFLASH_DISABLE
//  *         @arg @ref SYSCFG_QSPI_DUALFLASH_ENABLE
//  */
//uint32_t HAL_SYSCFG_GetQSPIMode(void)
//{
//  return (uint32_t)(READ_BIT(SYSCFG->CFGR1, SYSCFG_CFGR1_QUAD_QSPI_MODE));
//}

///**
//  * @brief  Enable analog filter of I2C related IO
//  * @note   Depending on devices and packages, some IOs may not be available.
//  *         Refer to device datasheet for IOs availability.
//  * @param  I2CAnalogFilter This parameter can be a combination of the following values:
//  *         @arg @ref SYSCFG_I2C_FILTER_I2C1
//  *         @arg @ref SYSCFG_I2C_FILTER_I2C2
//  *         @arg @ref SYSCFG_I2C_FILTER_I2C3
//  *         @arg @ref SYSCFG_I2C_FILTER_I2C4
//  * @retval None
//  */
//void HAL_SYSCFG_EnableI2CAnalogFilter(uint32_t I2CAnalogFilter)
//{    
//  SET_BIT(SYSCFG->I2C_IOCFG,I2CAnalogFilter);
//}

///**
//  * @brief  Disable analog filter of I2C related IO
//  * @note   Depending on devices and packages, some IOs may not be available.
//  *         Refer to device datasheet for IOs availability.
//  * @param  I2CAnalogFilter This parameter can be a combination of the following values:
//  *         @arg @ref SYSCFG_I2C_FILTER_I2C1
//  *         @arg @ref SYSCFG_I2C_FILTER_I2C2
//  *         @arg @ref SYSCFG_I2C_FILTER_I2C3
//  *         @arg @ref SYSCFG_I2C_FILTER_I2C4
//  * @retval None
//  */
//void HAL_SYSCFG_DisableI2CAnalogFilter(uint32_t I2CAnalogFilter)
//{
//  CLEAR_BIT(SYSCFG->I2C_IOCFG,I2CAnalogFilter);
//}


///**
//  * @brief  Set I3C Slave Mode
//  * @param  Mode This parameter can be one of the following values:
//  *         @arg @ref SYSCFG_I3CSLAVE_MODE_I3C_I2C
//  *         @arg @ref SYSCFG_I3CSLAVE_MODE_I2C
//  * @retval None
//  */
//void HAL_SYSCFG_SetI3CSlaveMode(uint32_t Mode)
//{
//  MODIFY_REG(SYSCFG->MIPI_I3C_CFG1, SYSCFG_MIPI_I3C_CFG1_I3CS_MODE_I2C, Mode);
//}

///**
//  * @brief  Get I3C Slave Mode
//  * @param  None
//  * @retval Returned value can be one of the following values:
//  *         @arg @ref SYSCFG_I3CSLAVE_MODE_I3C_I2C
//  *         @arg @ref SYSCFG_I3CSLAVE_MODE_I2C
//  */
//uint32_t HAL_SYSCFG_GetI3CSlaveMode()
//{
//  return READ_BIT(SYSCFG->MIPI_I3C_CFG1, SYSCFG_MIPI_I3C_CFG1_I3CS_MODE_I2C);
//}

///**
//  * @brief  Enable I3C Slave Static Address
//  * @param  Speed
//  * @retval None
//  */
//void HAL_SYSCFG_EnableI3CSlaveStaticAddress()
//{    
//  SET_BIT(SYSCFG->MIPI_I3C_CFG1,SYSCFG_MIPI_I3C_CFG1_I3CS_STATIC_ADDR_EN);
//}

///**
//  * @brief  Disable I3C Slave Static Address
//  * @param  None
//  * @retval None
//  */
//void HAL_SYSCFG_DisableI3CSlaveStaticAddress()
//{    
//  CLEAR_BIT(SYSCFG->MIPI_I3C_CFG1,SYSCFG_MIPI_I3C_CFG1_I3CS_STATIC_ADDR_EN);
//}

///**
//  * @brief  Set I3C Slave Active Mode
//  * @param  Mode This parameter can be one of the following values:
//  *         @arg @ref SYSCFG_I3CSLAVE_ACTIVEMODE_INACTIVE
//  *         @arg @ref SYSCFG_I3CSLAVE_ACTIVEMODE_FULLACIIVE
//  *         @arg @ref SYSCFG_I3CSLAVE_ACTIVEMODE_TEMPORARYACIIVE
//  * @retval None
//  */
//void HAL_SYSCFG_SetI3CSlaveActiveMode(uint32_t Mode)
//{
//  MODIFY_REG(SYSCFG->MIPI_I3C_CFG1, SYSCFG_MIPI_I3C_CFG1_I3CS_ACT_MODE, Mode);
//}

///**
//  * @brief  Get I3C Slave Active Mode
//  * @param  None
//  * @retval Returned value can be one of the following values:
//  *         @arg @ref SYSCFG_I3CSLAVE_ACTIVEMODE_INACTIVE
//  *         @arg @ref SYSCFG_I3CSLAVE_ACTIVEMODE_FULLACIIVE
//  *         @arg @ref SYSCFG_I3CSLAVE_ACTIVEMODE_TEMPORARYACIIVE
//  */
//uint32_t HAL_SYSCFG_GetI3CSlaveActiveMode()
//{
//  return READ_BIT(SYSCFG->MIPI_I3C_CFG1, SYSCFG_MIPI_I3C_CFG1_I3CS_ACT_MODE);
//}


///**
//  * @brief  Set I3C Pending Interrupt
//  * @param  PendingInterrput This parameter can be one of the following values:
//  *         @arg @ref SYSCFG_I3C_PENDING_INTERRUPT_0
//  *         @arg @ref SYSCFG_I3C_PENDING_INTERRUPT_1
//  *         @arg @ref SYSCFG_I3C_PENDING_INTERRUPT_2
//  *         @arg @ref SYSCFG_I3C_PENDING_INTERRUPT_3
//  * @retval None
//  */
//void HAL_SYSCFG_SetI3CPendingInt(uint32_t PendingInterrput)
//{
//  MODIFY_REG(SYSCFG->MIPI_I3C_CFG1, SYSCFG_MIPI_I3C_CFG1_I3C_PENDING_INT, PendingInterrput);
//}

///**
//  * @brief  Get I3C Pending Interrupt
//  * @param  None
//  * @retval Returned value can be one of the following values:
//  *         @arg @ref SYSCFG_I3C_PENDING_INTERRUPT_0
//  *         @arg @ref SYSCFG_I3C_PENDING_INTERRUPT_1
//  *         @arg @ref SYSCFG_I3C_PENDING_INTERRUPT_2
//  *         @arg @ref SYSCFG_I3C_PENDING_INTERRUPT_3
//  */
//uint32_t HAL_SYSCFG_GetI3CPendingInt()
//{
//  return READ_BIT(SYSCFG->MIPI_I3C_CFG1, SYSCFG_MIPI_I3C_CFG1_I3C_PENDING_INT);
//}


///**
//  * @brief  Set I3C Slave Device Characteristic
//  * @param  Value
//  * @retval None
//  */
//void HAL_SYSCFG_SetI3CSlaveDeviceCharacteristic(uint32_t Value)
//{
//  MODIFY_REG(SYSCFG->MIPI_I3C_CFG1, SYSCFG_MIPI_I3C_CFG1_I3CS_DCR, Value<<SYSCFG_MIPI_I3C_CFG1_I3CS_DCR_Pos);
//}

///**
//  * @brief  Get I3C Slave Device Characteristic
//  * @retval Returned value can be 
//  */
//uint32_t HAL_SYSCFG_GetI3CSlaveDeviceCharacteristic(void)
//{
//  return ((READ_BIT(SYSCFG->MIPI_I3C_CFG1, SYSCFG_MIPI_I3C_CFG1_I3CS_DCR))>>SYSCFG_MIPI_I3C_CFG1_I3CS_DCR_Pos);
//}

///**
//  * @brief  Set I3C Max Read Speed
//  * @param  Speed 
//  * @retval None
//  */
//void HAL_SYSCFG_SetI3CSlaveMaxRdSpeed(uint32_t Speed)
//{    
//  MODIFY_REG(SYSCFG->MIPI_I3C_CFG1,SYSCFG_MIPI_I3C_CFG1_I3CS_MAX_RD_SPEED,Speed<<SYSCFG_MIPI_I3C_CFG1_I3CS_MAX_RD_SPEED_Pos);
//}

///**
//  * @brief  Get I3C Max Read Speed
//  * @param  None 
//  * @retval None
//  */
//uint32_t HAL_SYSCFG_GetI3CSlaveMaxRdSpeed()
//{    
//  return (READ_BIT(SYSCFG->MIPI_I3C_CFG1,SYSCFG_MIPI_I3C_CFG1_I3CS_MAX_RD_SPEED) >> SYSCFG_MIPI_I3C_CFG1_I3CS_MAX_RD_SPEED_Pos);
//}

///**
//  * @brief  Set I3C Max Write Speed
//  * @param  Speed
//  * @retval None
//  */
//void HAL_SYSCFG_SetI3CSlaveMaxWrSpeed(uint32_t Speed)
//{    
//  MODIFY_REG(SYSCFG->MIPI_I3C_CFG1,SYSCFG_MIPI_I3C_CFG1_I3CS_MAX_WR_SPEED,Speed<<SYSCFG_MIPI_I3C_CFG1_I3CS_MAX_WR_SPEED_Pos);
//}

///**
//  * @brief  Set I3C Max Write Speed
//  * @param  Speed
//  * @retval None
//  */
//uint32_t HAL_SYSCFG_GetI3CSlaveMaxWrSpeed()
//{    
//  return (READ_BIT(SYSCFG->MIPI_I3C_CFG1,SYSCFG_MIPI_I3C_CFG1_I3CS_MAX_WR_SPEED) >> SYSCFG_MIPI_I3C_CFG1_I3CS_MAX_WR_SPEED_Pos) ;
//}

///**
//  * @brief  Set I3C Slave Clock Data Turn Time
//  * @param  Time Turn Time
//  * @retval None
//  */
//void HAL_SYSCFG_SetI3CSlaveClockDataTurnTime(uint32_t Time)
//{    
//  MODIFY_REG(SYSCFG->MIPI_I3C_CFG1,SYSCFG_MIPI_I3C_CFG1_I3CS_CLK_DATA_TURN_TIME,Time<<SYSCFG_MIPI_I3C_CFG1_I3CS_CLK_DATA_TURN_TIME_Pos);
//}

///**
//  * @brief  Get I3C Slave Clock Data Turn Time
//  * @param  None 
//  * @retval None
//  */
//uint32_t HAL_SYSCFG_GetI3CSlaveClockDataTurnTime()
//{    
//  return (READ_BIT(SYSCFG->MIPI_I3C_CFG1,SYSCFG_MIPI_I3C_CFG1_I3CS_CLK_DATA_TURN_TIME) >> SYSCFG_MIPI_I3C_CFG1_I3CS_CLK_DATA_TURN_TIME_Pos);
//}

///**
//  * @brief  Enable I3C Slave Static Address
//  * @param  None
//  * @retval None
//  */
//void HAL_SYSCFG_EnableI3CSlavetTestMode()
//{    
//  SET_BIT(SYSCFG->MIPI_I3C_CFG1,SYSCFG_MIPI_I3C_CFG1_I3CS_TEST_MODE);
//}

///**
//  * @brief  Disable I3C Slave Static Address
//  * @param  None
//  * @retval None
//  */
//void HAL_SYSCFG_DisableI3CSlaveTestMode()
//{    
//  CLEAR_BIT(SYSCFG->MIPI_I3C_CFG1,SYSCFG_MIPI_I3C_CFG1_I3CS_TEST_MODE);
//}

///**
//  * @brief  Set I3C Slave Static Address
//  * @param  Address : Static Address 
//  * @retval None
//  */
//void HAL_SYSCFG_SetI3CSlaveStaticAddress(uint32_t Address)
//{    
//  MODIFY_REG(SYSCFG->MIPI_I3C_CFG2,SYSCFG_MIPI_I3C_CFG2_I3CS_STATIC_ADDR,Address<<SYSCFG_MIPI_I3C_CFG2_I3CS_STATIC_ADDR_Pos);
//}

///**
//  * @brief  Get I3C Slave Static Address
//  * @param  None 
//  * @retval None
//  */
//uint32_t HAL_SYSCFG_GetI3CSlaveStaticAddress()
//{    
//  return (READ_BIT(SYSCFG->MIPI_I3C_CFG2,SYSCFG_MIPI_I3C_CFG2_I3CS_STATIC_ADDR) >> SYSCFG_MIPI_I3C_CFG2_I3CS_STATIC_ADDR_Pos);
//}


///**
//  * @brief  Enable analog filter of I3C related IO
//  * @note   Depending on devices and packages, some IOs may not be available.
//  *         Refer to device datasheet for IOs availability.
//  * @param  I3CFilter This parameter can be a combination of the following values:
//  *         @arg @ref SYSCFG_I3C_FILTER_SLAVESCL
//  *         @arg @ref SYSCFG_I3C_FILTER_SLAVESDA
//  *         @arg @ref SYSCFG_I3C_FILTER_MASTERSCL
//  *         @arg @ref SYSCFG_I3C_FILTER_MASTERSDA
//  * @retval None
//  */
//void HAL_SYSCFG_EnableI3CFilter(uint32_t I3CFilter)
//{    
//  SET_BIT(SYSCFG->MIPI_I3C_CFG2,I3CFilter);
//}

///**
//  * @brief  Disable analog filter of I3C related IO
//  * @note   Depending on devices and packages, some IOs may not be available.
//  *         Refer to device datasheet for IOs availability.
//  * @param  I3CFilter This parameter can be one of the following values:
//  *         @arg @ref SYSCFG_I3C_FILTER_SLAVESCL
//  *         @arg @ref SYSCFG_I3C_FILTER_SLAVESDA
//  *         @arg @ref SYSCFG_I3C_FILTER_MASTERSCL
//  *         @arg @ref SYSCFG_I3C_FILTER_MASTERSDA
//  * @retval None
//  */
//void HAL_SYSCFG_DisableI3CFilter(uint32_t I3CFilter)
//{
//  CLEAR_BIT(SYSCFG->MIPI_I3C_CFG2,I3CFilter);
//}

/**
  * @brief  Set I3C Slave Scl Filter Source
  * @note   Depending on devices and packages, some IOs may not be available.
  *         Refer to device datasheet for IOs availability.
  * @param  I3CFilter This parameter can be one of the following values:
  *         @arg @ref SYSCFG_I3C_FILTER_SLAVESCL_AUTO
  *         @arg @ref SYSCFG_I3C_FILTER_SLAVESCL_SYSCFG
  * @retval None
  */
//void HAL_SYSCFG_SetI3CSlaveSclFilterSource(uint32_t I3CFilter)
//{    
//  MODIFY_REG(SYSCFG->MIPI_I3C_CFG2, SYSCFG_MIPI_I3C_CFG2_I3CS_SCL_FLTSEL ,I3CFilter);
//}

///**
//  * @brief  Get I3C Slave Scl Filter Source
//  * @note   Depending on devices and packages, some IOs may not be available.
//  *         Refer to device datasheet for IOs availability.
//  * @param  I3CFilter This parameter can be one of the following values:
//  *         @arg @ref SYSCFG_I3C_FILTER_SLAVESDA_AUTO
//  *         @arg @ref SYSCFG_I3C_FILTER_SLAVESDA_SYSCFG
//  * @retval None
//  */
//void HAL_SYSCFG_SetI3CSlaveSdaFilterSource(uint32_t I3CFilter)
//{    
//  MODIFY_REG(SYSCFG->MIPI_I3C_CFG2,SYSCFG_MIPI_I3C_CFG2_I3CS_SDA_FLTSEL,I3CFilter);
//}

///**
//  * @brief  Set I3C Master Scl Filter Source
//  * @note   Depending on devices and packages, some IOs may not be available.
//  *         Refer to device datasheet for IOs availability.
//  * @param  I3CFilter This parameter can be one of the following values:
//  *         @arg @ref SYSCFG_I3C_FILTER_MASTERSCL_AUTO
//  *         @arg @ref SYSCFG_I3C_FILTER_MASTERSCL_SYSCFG
//  * @retval None
//  */
//void HAL_SYSCFG_SetI3CMasterSclFilterSource(uint32_t I3CFilter)
//{    
//  MODIFY_REG(SYSCFG->MIPI_I3C_CFG2,SYSCFG_MIPI_I3C_CFG2_I3CM_SCL_FLTSEL,I3CFilter);
//}

///**
//  * @brief  Get I3C Master Scl Filter Source
//  * @note   Depending on devices and packages, some IOs may not be available.
//  *         Refer to device datasheet for IOs availability.
//  * @param  I3CFilter This parameter can be one of the following values:
//  *         @arg @ref SYSCFG_I3C_FILTER_MASTERSDA_AUTO
//  *         @arg @ref SYSCFG_I3C_FILTER_MASTERSDA_SYSCFG
//  * @retval None
//  */
//void HAL_SYSCFG_SetI3CMasterSdaFilterSource(uint32_t I3CFilter)
//{    
//  MODIFY_REG(SYSCFG->MIPI_I3C_CFG2,SYSCFG_MIPI_I3C_CFG2_I3CM_SDA_FLTSEL,I3CFilter);
//}

///**
//  * @brief Set SMC Address Mask
//  * @param  AddrMask 
//  * @retval None
//  */
//void HAL_SYSCFG_SetSMCAddrMask(uint32_t AddrMask)
//{    
//  MODIFY_REG(SYSCFG->SMC_CFG1,SYSCFG_SMC_CFG1_ADDR_MSK,AddrMask);
//}

///**
//  * @brief Get SMC Address Mask
//  * @param  None 
//  * @retval None
//  */
//uint32_t HAL_SYSCFG_GetSMCAddrMask()
//{    
//  return (uint32_t)(READ_BIT(SYSCFG->SMC_CFG1, SYSCFG_SMC_CFG1_ADDR_MSK));
//}

///**
//  * @brief  Set SMC Address Match
//  * @param  AddrMatch 
//  * @retval None
//  */
//void HAL_SYSCFG_SetSMCAddrMatch(uint32_t AddrMatch)
//{    
//  MODIFY_REG(SYSCFG->SMC_CFG2,SYSCFG_SMC_CFG2_ADDR_MATCH,AddrMatch);
//}

///**
//  * @brief Get SMC Address Match
//  * @param  None 
//  * @retval None
//  */
//uint32_t HAL_SYSCFG_GetSMCAddrMatch()
//{    
//  return (uint32_t)(READ_BIT(SYSCFG->SMC_CFG2, SYSCFG_SMC_CFG2_ADDR_MATCH));
//}

///**
//  * @brief  Enable DSI Dpi Update
//  * @param  None
//  * @retval None
//  */
//void HAL_SYSCFG_EnableDSIDpiUpdate()
//{    
//  SET_BIT(SYSCFG->DSI_CFG,SYSCFG_DSI_CFG_DSI_DPIUPPDATECFG);
//}

///**
//  * @brief  Disable DSI Dpi Update
//  * @param  None
//  * @retval None
//  */
//void HAL_SYSCFG_DisableDSIDpiUpdate()
//{    
//  CLEAR_BIT(SYSCFG->DSI_CFG,SYSCFG_DSI_CFG_DSI_DPIUPPDATECFG);
//}

///**
//  * @brief  Enable DSI Force Rx Mode
//  * @param  None
//  * @retval None
//  */
//void HAL_SYSCFG_EnableDSIForceRxMode()
//{    
//  SET_BIT(SYSCFG->DSI_CFG,SYSCFG_DSI_CFG_DSI_FORCE_RX_MODE);
//}

///**
//  * @brief  Disable DSI Force Rx Mode
//  * @param  None
//  * @retval None
//  */
//void HAL_SYSCFG_DisableDSIForceRxMode()
//{    
//  CLEAR_BIT(SYSCFG->DSI_CFG,SYSCFG_DSI_CFG_DSI_FORCE_RX_MODE);
//}

///**
//  * @brief  Enable DSI Force TX Stop Mode
//  * @param  TxLan This parameter can be a combination of the following values:
//  *         @arg @ref SYSCFG_DSI_TX_LAN0
//  *         @arg @ref SYSCFG_DSI_TX_LAN1
//  *         @arg @ref SYSCFG_DSI_TX_LAN2
//  *         @arg @ref SYSCFG_DSI_TX_LAN3
//  * @retval None
//  */
//void HAL_SYSCFG_EnableDSIForceTxStopMode(uint32_t TxLan)
//{    
//  SET_BIT(SYSCFG->DSI_CFG,TxLan);
//}

///**
//  * @brief  Disable DSI Force TX Stop Mode
//  * @param  TxLan This parameter can be a combination of the following values:
//  *         @arg @ref SYSCFG_DSI_TX_LAN0
//  *         @arg @ref SYSCFG_DSI_TX_LAN1
//  *         @arg @ref SYSCFG_DSI_TX_LAN2
//  *         @arg @ref SYSCFG_DSI_TX_LAN3
//  * @retval None
//  */
//void HAL_SYSCFG_DisableDSIForceTxStopMode(uint32_t TxLan)
//{    
//  CLEAR_BIT(SYSCFG->DSI_CFG,TxLan);
//}

///**
//  * @brief  Disable Dsi Turn
//  * @retval None
//  */
//void HAL_SYSCFG_DisableDSITurn()
//{
//  SET_BIT(SYSCFG->DSI_CFG,SYSCFG_DSI_CFG_DSI_TURN_DISABLE);
//}

///**
//  * @brief  Enable Dsi Turn
//  * @param  None
//  * @retval None
//  */
//void HAL_SYSCFG_EnableDSITurn()
//{
//  CLEAR_BIT(SYSCFG->DSI_CFG,SYSCFG_DSI_CFG_DSI_TURN_DISABLE);
//}

///**
//  * @brief  Enable DSI LVDS
//  * @retval None
//  */
//void HAL_SYSCFG_EnableDSILvds()
//{    
//  SET_BIT(SYSCFG->DSI_CFG,SYSCFG_DSI_CFG_DSI_LVDS_ENABLE);
//}

///**
//  * @brief  Disable DSI LVDS
//  * @retval None
//  */
//void HAL_SYSCFG_DisableDSILvds()
//{    
//  CLEAR_BIT(SYSCFG->DSI_CFG,SYSCFG_DSI_CFG_DSI_LVDS_ENABLE);
//}

///**
//  * @brief  Enable DMC clear sr dp
//  * @param  None
//  * @retval None
//  */
//void HAL_SYSCFG_EnableDMCClearSrDp()
//{    
//  SET_BIT(SYSCFG->DMC_CFG,SYSCFG_DMC_CFG_DMC_CLEAR_SR_DP);
//}

///**
//  * @brief  Disable DMC clear sr dp
//  * @retval None
//  */
//void HAL_SYSCFG_DisableDMCClearSrDp()
//{    
//  CLEAR_BIT(SYSCFG->DMC_CFG,SYSCFG_DMC_CFG_DMC_CLEAR_SR_DP);
//}

///**
//  * @brief  Enable Dmc Power Down
//  * @retval None
//  */
//void HAL_SYSCFG_EnableDMCPowerDown()
//{    
//  SET_BIT(SYSCFG->DMC_CFG,SYSCFG_DMC_CFG_DMC_POWER_DOWN);
//}

///**
//  * @brief  Disable Dmc Power Down
//  * @retval None
//  */
//void HAL_SYSCFG_DisableDMCPowerDown()
//{    
//  CLEAR_BIT(SYSCFG->DMC_CFG,SYSCFG_DMC_CFG_DMC_POWER_DOWN);
//}

///**
//  * @brief  Set usbhs utmi suspend soft
//  * @param  Sel This parameter can be one of the following values:
//  *         @arg @ref SYSCFG_USBHS_SUSPEND_SOFT_LOW
//  *         @arg @ref SYSCFG_USBHS_SUSPEND_SOFT_HIGH
//  * @retval None
//  */
//void HAL_SYSCFG_SetUSBHSUtmiSuspendmSoft(uint32_t Sel)
//{
//  MODIFY_REG(SYSCFG->USBHS_CFG, SYSCFG_USBHS_CFG_USBHS_UTMI_SUSPENDM_SOFT, Sel);
//}

///**
//  * @brief  Get usbhs utmi suspend soft
//  * @param  None
//  * @retval Returned value can be one of the following values:
//  *         @arg @ref SYSCFG_USBHS_SUSPEND_SOFT_LOW
//  *         @arg @ref SYSCFG_USBHS_SUSPEND_SOFT_HIGH
//  */
//uint32_t HAL_SYSCFG_GetUSBHSUtmiSuspendmSoft(void)
//{
//  return (uint32_t)(READ_BIT(SYSCFG->USBHS_CFG, SYSCFG_USBHS_CFG_USBHS_UTMI_SUSPENDM_SOFT));
//}

///**
//  * @brief  Set usbhs utmi suspend select
//  * @param  Sel This parameter can be one of the following values:
//  *         @arg @ref SYSCFG_USBHS_SUSPEND_SEL_HARDWARE
//  *         @arg @ref SYSCFG_USBHS_SUSPEND_SEL_SOFTWARE
//  * @retval None
//  */
//void HAL_SYSCFG_SetUSBHSUtmiSuspendmSel(uint32_t Sel)
//{
//  MODIFY_REG(SYSCFG->USBHS_CFG, SYSCFG_USBHS_CFG_USBHS_UTMI_SUSPENDM_SEL, Sel);
//}

///**
//  * @brief  Get usbhs utmi suspend select
//  * @param  None
//  * @retval Returned value can be one of the following values:
//  *         @arg @ref SYSCFG_USBHS_SUSPEND_SEL_HARDWARE
//  *         @arg @ref SYSCFG_USBHS_SUSPEND_SEL_SOFTWARE
//  */
//uint32_t HAL_SYSCFG_GetUSBHSUtmiSuspendmSel(void)
//{
//  return (uint32_t)(READ_BIT(SYSCFG->USBHS_CFG, SYSCFG_USBHS_CFG_USBHS_UTMI_SUSPENDM_SEL));
//}


///**
//  * @brief  Enable USBHS SOF out
//  * @param  None
//  * @retval None
//  */
//void HAL_SYSCFG_EnableUSBHSSOFPadOut()
//{
//  SET_BIT(SYSCFG->USBHS_CFG, SYSCFG_USBHS_CFG_USBHS_SOF_PAD_OUT_OE);
//}

///**
//  * @brief Disable USBHS SOF out
//  * @param  None
//  * @retval None
//  */
//void HAL_SYSCFG_DisableUSBHSSOFPadOut()
//{
//  CLEAR_BIT(SYSCFG->USBHS_CFG, SYSCFG_USBHS_CFG_USBHS_SOF_PAD_OUT_OE);
//}

///**
//  * @brief  Set DAO Interface Connection
//  * @param  Connection This parameter can be one of the following values:
//  *         @arg @ref SYSCFG_DAO_INTERFACE_CONNTECTION_MASTER
//  *         @arg @ref SYSCFG_DAO_INTERFACE_CONNTECTION_IO
//  * @retval None
//  */
//void HAL_SYSCFG_SetDAOInterfaceConnection(uint32_t Connection)
//{
//  MODIFY_REG(SYSCFG->DAI_DAO_CFG, SYSCFG_DAI_DAO_CFG_DAO_SEL, Connection);
//}

///**
//  * @brief  Get DAO Interface Connection
//  * @param  None
//  * @retval Returned value can be one of the following values:
//  *         @arg @ref SYSCFG_DAO_INTERFACE_CONNTECTION_MASTER
//  *         @arg @ref SYSCFG_DAO_INTERFACE_CONNTECTION_IO
//  */
//uint32_t HAL_SYSCFG_GetDAOInterfaceConnection(void)
//{
//  return (uint32_t)(READ_BIT(SYSCFG->DAI_DAO_CFG, SYSCFG_DAI_DAO_CFG_DAO_SEL));
//}

///**
//  * @brief  Set DAI Interface Connection
//  * @param  Connection This parameter can be one of the following values:
//  *         @arg @ref SYSCFG_DAI_INTERFACE_CONNTECTION_MASTER
//  *         @arg @ref SYSCFG_DAI_INTERFACE_CONNTECTION_IO
//  * @retval None
//  */
//void HAL_SYSCFG_SetDAIInterfaceConnection(uint32_t Connection)
//{
//  MODIFY_REG(SYSCFG->DAI_DAO_CFG, SYSCFG_DAI_DAO_CFG_DAI_SEL, Connection);
//}

///**
//  * @brief  Get DAI Interface Connection
//  * @param  None
//  * @retval Returned value can be one of the following values:
//  *         @arg @ref SYSCFG_DAI_INTERFACE_CONNTECTION_MASTER
//  *         @arg @ref SYSCFG_DAI_INTERFACE_CONNTECTION_IO
//  */
//uint32_t HAL_SYSCFG_GetDAIInterfaceConnection(void)
//{
//  return (uint32_t)(READ_BIT(SYSCFG->DAI_DAO_CFG, SYSCFG_DAI_DAO_CFG_DAI_SEL));
//}


///**
//  * @brief  Set Vrefbuf Voltage
//  * @param  Voltage This parameter can be one of the following values:
//  *         @arg @ref SYSCFG_VREFBUF_1P024V
//  *         @arg @ref SYSCFG_VREFBUF_1P5V
//  *         @arg @ref SYSCFG_VREFBUF_2P048V
//  *         @arg @ref SYSCFG_VREFBUF_2P5V
//  *         @arg @ref SYSCFG_VREFBUF_2P9V
//  * @retval None
//  */
//void HAL_SYSCFG_SetVrefbuf(uint32_t Voltage)
//{
//  MODIFY_REG(SYSCFG->VREFBUF_CFG, SYSCFG_VREFBUF_CFG_VREFBUF_OUT_SEL, Voltage);
//}

///**
//  * @brief  Get Vrefbuf Voltage
//  * @param  None
//  * @retval Returned value can be one of the following values:
//  *         @arg @ref SYSCFG_VREFBUF_1P024V
//  *         @arg @ref SYSCFG_VREFBUF_1P5V
//  *         @arg @ref SYSCFG_VREFBUF_2P048V
//  *         @arg @ref SYSCFG_VREFBUF_2P5V
//  *         @arg @ref SYSCFG_VREFBUF_2P9V
//  */
//uint32_t HAL_SYSCFG_GetVrefbuf(void)
//{
//  return (uint32_t)(READ_BIT(SYSCFG->VREFBUF_CFG, SYSCFG_VREFBUF_CFG_VREFBUF_OUT_SEL));
//}

///**
//  * @brief  Enable Vrefbuf
//  * @param  None
//  * @retval None
//  */
//void HAL_SYSCFG_EnableVrefbuf()
//{    
//  SET_BIT(SYSCFG->VREFBUF_CFG,SYSCFG_VREFBUF_CFG_VREFBUF_EN);
//}

///**
//  * @brief  Disable Vrefbuf
//  * @param  None
//  * @retval None
//  */
//void HAL_SYSCFG_DisableVrefbuf()
//{
//  CLEAR_BIT(SYSCFG->VREFBUF_CFG, SYSCFG_VREFBUF_CFG_VREFBUF_EN);
//}


///**
//  * @brief  Enable Vrefint
//  * @param  None
//  * @retval None
//  */
//void HAL_SYSCFG_EnableVrefint()
//{    
//  SET_BIT(SYSCFG->DCDC_CFG,SYSCFG_DCDC_CFG_VREFINT_EN);
//}

///**
//  * @brief  Disable Vrefint
//  * @param  None
//  * @retval None
//  */
//void HAL_SYSCFG_DisableVrefint()
//{
//  CLEAR_BIT(SYSCFG->DCDC_CFG, SYSCFG_DCDC_CFG_VREFINT_EN);
//}

///**
//  * @brief  Enable TS
//  * @param  None
//  * @retval None
//  */
//void HAL_SYSCFG_EnableTS()
//{    
//  SET_BIT(SYSCFG->DCDC_CFG,SYSCFG_DCDC_CFG_TS_EN);
//}

///**
//  * @brief  Disable TS
//  * @param  None
//  * @retval None
//  */
//void HAL_SYSCFG_DisableTS()
//{
//  CLEAR_BIT(SYSCFG->DCDC_CFG, SYSCFG_DCDC_CFG_TS_EN);
//}

///**
//  * @brief  Enable PFM Counter
//  * @param  None
//  * @retval None
//  */
//void HAL_SYSCFG_EnablePFMCounter()
//{    
//  SET_BIT(SYSCFG->DCDC_CFG,SYSCFG_DCDC_CFG_DCDC_PFM_COUNTER_EN);
//}

///**
//  * @brief  Enable PFM Counter
//  * @param  None
//  * @retval None
//  */
//void HAL_SYSCFG_DisablePFMCounter()
//{
//  CLEAR_BIT(SYSCFG->DCDC_CFG, SYSCFG_DCDC_CFG_DCDC_PFM_COUNTER_EN);
//}

///**
//  * @brief  Set SRAM5 Psw
//  * @param  Control This parameter can be one of the following values:
//  *         @arg @ref SYSCFG_SRAM5_PSW_POWERUP
//  *         @arg @ref SYSCFG_SRAM5_PSW_POWERDOWN
//  * @retval None
//  */
//void HAL_SYSCFG_SetSRAM5PswControl(uint32_t Control)
//{
//  MODIFY_REG(SYSCFG->SRAM_PWR_CTRL, SYSCFG_SRAM_PWR_CTRL_SRAM5_PGEN, Control);
//}

///**
//  * @brief  Get SRAM5 Psw
//  * @param  None
//  * @retval Returned value can be one of the following values:
//  *         @arg @ref SYSCFG_SRAM5_PSW_POWERUP
//  *         @arg @ref SYSCFG_SRAM5_PSW_POWERDOWN
//  */
//uint32_t HAL_SYSCFG_GetSRAM5PswControl(void)
//{
//  return (uint32_t)(READ_BIT(SYSCFG->SRAM_PWR_CTRL, SYSCFG_SRAM_PWR_CTRL_SRAM5_PGEN));
//}

///**
//  * @brief  Set SRAM5 Mode
//  * @param  Mode This parameter can be one of the following values:
//  *         @arg @ref SYSCFG_SRAM5_MODE_RETENTION
//  *         @arg @ref SYSCFG_SRAM5_MODE_NORMAL
//  * @retval None
//  */
//void HAL_SYSCFG_SetSRAM5Mode(uint32_t Mode)
//{
//  MODIFY_REG(SYSCFG->SRAM_PWR_CTRL, SYSCFG_SRAM_PWR_CTRL_SRAM5_RETN, Mode);
//}

///**
//  * @brief  Get SRAM5 Mode
//  * @param  None
//  * @retval Returned value can be one of the following values:
//  *         @arg @ref SYSCFG_SRAM5_MODE_RETENTION
//  *         @arg @ref SYSCFG_SRAM5_MODE_NORMAL
//  */
//uint32_t HAL_SYSCFG_GetSRAM5Mode(void)
//{
//  return (uint32_t)(READ_BIT(SYSCFG->SRAM_PWR_CTRL, SYSCFG_SRAM_PWR_CTRL_SRAM5_RETN));
//}

///**
//  * @brief  Enable Core Sram Assist Write
//  * @param  None
//  * @retval None
//  */
//void HAL_SYSCFG_EnableCoreSRAMAssistWrite()
//{    
//  SET_BIT(SYSCFG->SRAM_ASSIST_CTRL,SYSCFG_SRAM_ASSIST_CTRL_CORE_WABL);
//}

///**
//  * @brief  Disable Core Sram Assist Write
//  * @param  None
//  * @retval None
//  */
//void HAL_SYSCFG_DisableCoreSRAMAssistWrite()
//{
//  CLEAR_BIT(SYSCFG->SRAM_ASSIST_CTRL,SYSCFG_SRAM_ASSIST_CTRL_CORE_WABL);
//}

///**
//  * @brief  Set Core Sram Assist Write
//  * @param  Margin This parameter can be one of the following values:
//  *         @arg @ref SYSCFG_CORESRAM_ASSISTWRITE_MARGIN_MIN
//  *         @arg @ref SYSCFG_CORESRAM_ASSISTWRITE_MARGIN_INC
//  *         @arg @ref SYSCFG_CORESRAM_ASSISTWRITE_MARGIN_MIN_DELAY_INC
//  *         @arg @ref SYSCFG_CORESRAM_ASSISTWRITE_MARGIN_INC_DELAY_INC
//  * @retval None
//  */
//void HAL_SYSCFG_SetCoreSRAMAssistWrite(uint32_t Margin)
//{
//  MODIFY_REG(SYSCFG->SRAM_ASSIST_CTRL, SYSCFG_SRAM_ASSIST_CTRL_CORE_WABLM, Margin);
//}

///**
//  * @brief  Get Core Sram Assist Write
//  * @param  None
//  * @retval Returned value can be one of the following values:
//  *         @arg @ref SYSCFG_CORESRAM_ASSISTWRITE_MARGIN_MIN
//  *         @arg @ref SYSCFG_CORESRAM_ASSISTWRITE_MARGIN_INC
//  *         @arg @ref SYSCFG_CORESRAM_ASSISTWRITE_MARGIN_MIN_DELAY_INC
//  *         @arg @ref SYSCFG_CORESRAM_ASSISTWRITE_MARGIN_INC_DELAY_INC
//  */
//uint32_t HAL_SYSCFG_GetCoreSRAMAssistWrite(void)
//{
//  return (uint32_t)(READ_BIT(SYSCFG->SRAM_ASSIST_CTRL, SYSCFG_SRAM_ASSIST_CTRL_CORE_WABLM));
//}

///**
//  * @brief  Enable Core Sram Assist Read
//  * @param  None
//  * @retval None
//  */
//void HAL_SYSCFG_EnableCoreSRAMAssistRead()
//{    
//  SET_BIT(SYSCFG->SRAM_ASSIST_CTRL,SYSCFG_SRAM_ASSIST_CTRL_CORE_RAWL);
//}

///**
//  * @brief  Disable Core Sram Assist Read
//  * @param  None
//  * @retval None
//  */
//void HAL_SYSCFG_DisableCoreSRAMAssistRead()
//{
//  CLEAR_BIT(SYSCFG->SRAM_ASSIST_CTRL,SYSCFG_SRAM_ASSIST_CTRL_CORE_RAWL);
//}

///**
//  * @brief Set Core Sram Assist Read
//  * @param  Margin This parameter can be one of the following values:
//  *         @arg @ref SYSCFG_CORESRAM_ASSISTREAD_MARGIN_NO
//  *         @arg @ref SYSCFG_CORESRAM_ASSISTREAD_MARGIN_MIN
//  *         @arg @ref SYSCFG_CORESRAM_ASSISTREAD_MARGIN_MEDIUM
//  *         @arg @ref SYSCFG_CORESRAM_ASSISTREAD_MARGIN_MAX
//  * @retval None
//  */
//void HAL_SYSCFG_SetCoreSRAMAssistRead(uint32_t Margin)
//{
//  MODIFY_REG(SYSCFG->SRAM_ASSIST_CTRL, SYSCFG_SRAM_ASSIST_CTRL_CORE_RAWLM, Margin);
//}

///**
//  * @brief  Get Core Sram Assist Read
//  * @param  None
//  * @retval Returned value can be one of the following values:
//  *         @arg @ref SYSCFG_CORESRAM_ASSISTREAD_MARGIN_NO
//  *         @arg @ref SYSCFG_CORESRAM_ASSISTREAD_MARGIN_MIN
//  *         @arg @ref SYSCFG_CORESRAM_ASSISTREAD_MARGIN_MEDIUM
//  *         @arg @ref SYSCFG_CORESRAM_ASSISTREAD_MARGIN_MAX
//  */
//uint32_t HAL_SYSCFG_GetCoreSRAMAssistRead(void)
//{
//  return (uint32_t)(READ_BIT(SYSCFG->SRAM_ASSIST_CTRL, SYSCFG_SRAM_ASSIST_CTRL_CORE_RAWLM));
//}

///**
//  * @brief  Enable Peri Sram Assist Write
//  * @param  None
//  * @retval None
//  */
//void HAL_SYSCFG_EnablePeriSRAMAssistWrite()
//{    
//  SET_BIT(SYSCFG->SRAM_ASSIST_CTRL,SYSCFG_SRAM_ASSIST_CTRL_PERI_WABL);
//}

///**
//  * @brief  Disable Peri Sram Assist Write
//  * @param  None
//  * @retval None
//  */
//void HAL_SYSCFG_DisablePeriSRAMAssistWrite()
//{
//  CLEAR_BIT(SYSCFG->SRAM_ASSIST_CTRL,SYSCFG_SRAM_ASSIST_CTRL_PERI_WABL);
//}

///**
//  * @brief  Set Peri Sram Assist Write
//  * @param  Margin This parameter can be one of the following values:
//  *         @arg @ref SYSCFG_PERISRAM_ASSISTWRITE_MARGIN_MIN
//  *         @arg @ref SYSCFG_PERISRAM_ASSISTWRITE_MARGIN_INC
//  *         @arg @ref SYSCFG_PERISRAM_ASSISTWRITE_MARGIN_MIN_DELAY_INC
//  *         @arg @ref SYSCFG_PERISRAM_ASSISTWRITE_MARGIN_INC_DELAY_INC
//  * @retval None
//  */
//void HAL_SYSCFG_SetPeriSRAMAssistWrite(uint32_t Margin)
//{
//  MODIFY_REG(SYSCFG->SRAM_ASSIST_CTRL, SYSCFG_SRAM_ASSIST_CTRL_PERI_WABLM, Margin);
//}

///**
//  * @brief  Get Peri Sram Assist Write
//  * @param  None
//  * @retval Returned value can be one of the following values:
//  *         @arg @ref SYSCFG_PERISRAM_ASSISTWRITE_MARGIN_MIN
//  *         @arg @ref SYSCFG_PERISRAM_ASSISTWRITE_MARGIN_INC
//  *         @arg @ref SYSCFG_PERISRAM_ASSISTWRITE_MARGIN_MIN_DELAY_INC
//  *         @arg @ref SYSCFG_PERISRAM_ASSISTWRITE_MARGIN_INC_DELAY_INC
//  */
//uint32_t HAL_SYSCFG_GetPeriSRAMAssistWrite(void)
//{
//  return (uint32_t)(READ_BIT(SYSCFG->SRAM_ASSIST_CTRL, SYSCFG_SRAM_ASSIST_CTRL_PERI_WABLM));
//}

///**
//  * @brief  Enable Peri Sram Assist Read
//  * @param  None
//  * @retval None
//  */
//void HAL_SYSCFG_EnablePeriSRAMAssistRead()
//{    
//  SET_BIT(SYSCFG->SRAM_ASSIST_CTRL,SYSCFG_SRAM_ASSIST_CTRL_PERI_RAWL);
//}

///**
//  * @brief  Disable Peri Sram Assist Read
//  * @param  None
//  * @retval None
//  */
//void HAL_SYSCFG_DisablePeriSRAMAssistRead()
//{
//  CLEAR_BIT(SYSCFG->SRAM_ASSIST_CTRL,SYSCFG_SRAM_ASSIST_CTRL_PERI_RAWL);
//}

///**
//  * @brief  Set Peri Sram Assist Read
//  * @param  Margin This parameter can be one of the following values:
//  *         @arg @ref SYSCFG_PERISRAM_ASSISTREAD_MARGIN_NO
//  *         @arg @ref SYSCFG_PERISRAM_ASSISTREAD_MARGIN_MIN
//  *         @arg @ref SYSCFG_PERISRAM_ASSISTREAD_MARGIN_MEDIUM
//  *         @arg @ref SYSCFG_PERISRAM_ASSISTREAD_MARGIN_MAX
//  * @retval None
//  */
//void HAL_SYSCFG_SetPeriSRAMAssistRead(uint32_t Margin)
//{
//  MODIFY_REG(SYSCFG->SRAM_ASSIST_CTRL, SYSCFG_SRAM_ASSIST_CTRL_PERI_RAWLM, Margin);
//}

///**
//  * @brief  Get Core Peri Assist Read
//  * @param  None
//  * @retval Returned value can be one of the following values:
//  *         @arg @ref SYSCFG_PERISRAM_ASSISTREAD_MARGIN_NO
//  *         @arg @ref SYSCFG_PERISRAM_ASSISTREAD_MARGIN_MIN
//  *         @arg @ref SYSCFG_PERISRAM_ASSISTREAD_MARGIN_MEDIUM
//  *         @arg @ref SYSCFG_PERISRAM_ASSISTREAD_MARGIN_MAX
//  */
//uint32_t HAL_SYSCFG_GetPeriSRAMAssistRead(void)
//{
//  return (uint32_t)(READ_BIT(SYSCFG->SRAM_ASSIST_CTRL, SYSCFG_SRAM_ASSIST_CTRL_PERI_RAWLM));
//}

///**
//  * @brief  Enable Vddk Sram Assist Write
//  * @param  None
//  * @retval None
//  */
//void HAL_SYSCFG_EnableVddkSRAMAssistWrite()
//{    
//  SET_BIT(SYSCFG->SRAM_ASSIST_CTRL,SYSCFG_SRAM_ASSIST_CTRL_VDDK_WABL);
//}

///**
//  * @brief  Disable Vddk Sram Assist Write
//  * @param  None
//  * @retval None
//  */
//void HAL_SYSCFG_DisableVddkSRAMAssistWrite()
//{
//  CLEAR_BIT(SYSCFG->SRAM_ASSIST_CTRL,SYSCFG_SRAM_ASSIST_CTRL_VDDK_WABL);
//}

///**
//  * @brief  Set Vddk Sram Assist Write
//  * @param  Margin This parameter can be one of the following values:
//  *         @arg @ref SYSCFG_VDDKSRAM_ASSISTWRITE_MARGIN_MIN
//  *         @arg @ref SYSCFG_VDDKSRAM_ASSISTWRITE_MARGIN_INC
//  *         @arg @ref SYSCFG_VDDKSRAM_ASSISTWRITE_MARGIN_MIN_DELAY_INC
//  *         @arg @ref SYSCFG_VDDKSRAM_ASSISTWRITE_MARGIN_INC_DELAY_INC
//  * @retval None
//  */
//void HAL_SYSCFG_SetVddkSRAMAssistWrite(uint32_t Margin)
//{
//  MODIFY_REG(SYSCFG->SRAM_ASSIST_CTRL, SYSCFG_SRAM_ASSIST_CTRL_VDDK_WABLM, Margin);
//}

///**
//  * @brief  Get Vddk Sram Assist Write
//  * @param  None
//  * @retval Returned value can be one of the following values:
//  *         @arg @ref SYSCFG_VDDKSRAM_ASSISTWRITE_MARGIN_MIN
//  *         @arg @ref SYSCFG_VDDKSRAM_ASSISTWRITE_MARGIN_INC
//  *         @arg @ref SYSCFG_VDDKSRAM_ASSISTWRITE_MARGIN_MIN_DELAY_INC
//  *         @arg @ref SYSCFG_VDDKSRAM_ASSISTWRITE_MARGIN_INC_DELAY_INC
//  */
//uint32_t HAL_SYSCFG_GetVddkSRAMAssistWrite(void)
//{
//  return (uint32_t)(READ_BIT(SYSCFG->SRAM_ASSIST_CTRL, SYSCFG_SRAM_ASSIST_CTRL_VDDK_WABLM));
//}

///**
//  * @brief  Enable Vddk Sram Assist Read
//  * @param  None
//  * @retval None
//  */
//void HAL_SYSCFG_EnableVddkSRAMAssistRead()
//{    
//  SET_BIT(SYSCFG->SRAM_ASSIST_CTRL,SYSCFG_SRAM_ASSIST_CTRL_VDDK_RAWL);
//}

///**
//  * @brief  Disable Vddk Sram Assist Read
//  * @param  None
//  * @retval None
//  */
//void HAL_SYSCFG_DisableVddkSRAMAssistRead()
//{
//  CLEAR_BIT(SYSCFG->SRAM_ASSIST_CTRL,SYSCFG_SRAM_ASSIST_CTRL_VDDK_RAWL);
//}

///**
//  * @brief  Set Core Vddk Assist Read
//  * @param  Margin This parameter can be one of the following values:
//  *         @arg @ref SYSCFG_VDDKSRAM_ASSISTREAD_MARGIN_NO
//  *         @arg @ref SYSCFG_VDDKSRAM_ASSISTREAD_MARGIN_MIN
//  *         @arg @ref SYSCFG_VDDKSRAM_ASSISTREAD_MARGIN_MEDIUM
//  *         @arg @ref SYSCFG_VDDKSRAM_ASSISTREAD_MARGIN_MAX
//  * @retval None
//  */
//void HAL_SYSCFG_SetVddkSRAMAssistRead(uint32_t Margin)
//{
//  MODIFY_REG(SYSCFG->SRAM_ASSIST_CTRL, SYSCFG_SRAM_ASSIST_CTRL_VDDK_RAWLM, Margin);
//}

///**
//  * @brief  Get Core Vddk Assist Read
//  * @param  None
//  * @retval Returned value can be one of the following values:
//  *         @arg @ref SYSCFG_VDDKSRAM_ASSISTREAD_MARGIN_NO
//  *         @arg @ref SYSCFG_VDDKSRAM_ASSISTREAD_MARGIN_MIN
//  *         @arg @ref SYSCFG_VDDKSRAM_ASSISTREAD_MARGIN_MEDIUM
//  *         @arg @ref SYSCFG_VDDKSRAM_ASSISTREAD_MARGIN_MAX
//  */
//uint32_t HAL_SYSCFG_GetVddkSRAMAssistRead(void)
//{
//  return (uint32_t)(READ_BIT(SYSCFG->SRAM_ASSIST_CTRL, SYSCFG_SRAM_ASSIST_CTRL_VDDK_RAWLM));
//}

///**
//  * @brief  Enable Media Sram Assist Write
//  * @param  None
//  * @retval None
//  */
//void HAL_SYSCFG_EnableMediaSRAMAssistWrite()
//{    
//  SET_BIT(SYSCFG->SRAM_ASSIST_CTRL,SYSCFG_SRAM_ASSIST_CTRL_MEDIA_WABL);
//}

///**
//  * @brief  Disable Media Sram Assist Write
//  * @param  None
//  * @retval None
//  */
//void HAL_SYSCFG_DisableMediaSRAMAssistWrite()
//{
//  CLEAR_BIT(SYSCFG->SRAM_ASSIST_CTRL,SYSCFG_SRAM_ASSIST_CTRL_MEDIA_WABL);
//}

///**
//  * @brief  Set Media Sram Assist Write
//  * @param  Margin This parameter can be one of the following values:
//  *         @arg @ref SYSCFG_MEDIASRAM_ASSISTWRITE_MARGIN_MIN
//  *         @arg @ref SYSCFG_MEDIASRAM_ASSISTWRITE_MARGIN_INC
//  *         @arg @ref SYSCFG_MEDIASRAM_ASSISTWRITE_MARGIN_MIN_DELAY_INC
//  *         @arg @ref SYSCFG_MEDIASRAM_ASSISTWRITE_MARGIN_INC_DELAY_INC
//  * @retval None
//  */
//void HAL_SYSCFG_SetMediaSRAMAssistWrite(uint32_t Margin)
//{
//  MODIFY_REG(SYSCFG->SRAM_ASSIST_CTRL, SYSCFG_SRAM_ASSIST_CTRL_MEDIA_WABLM, Margin);
//}

///**
//  * @brief  Get Media Sram Assist Write
//  * @param  None
//  * @retval Returned value can be one of the following values:
//  *         @arg @ref SYSCFG_MEDIASRAM_ASSISTWRITE_MARGIN_MIN
//  *         @arg @ref SYSCFG_MEDIASRAM_ASSISTWRITE_MARGIN_INC
//  *         @arg @ref SYSCFG_MEDIASRAM_ASSISTWRITE_MARGIN_MIN_DELAY_INC
//  *         @arg @ref SYSCFG_MEDIASRAM_ASSISTWRITE_MARGIN_INC_DELAY_INC
//  */
//uint32_t HAL_SYSCFG_GetMediaSRAMAssistWrite(void)
//{
//  return (uint32_t)(READ_BIT(SYSCFG->SRAM_ASSIST_CTRL, SYSCFG_SRAM_ASSIST_CTRL_MEDIA_WABLM));
//}

///**
//  * @brief  Enable Media Sram Assist Read
//  * @param  None
//  * @retval None
//  */
//void HAL_SYSCFG_EnableMediaSRAMAssistRead()
//{    
//  SET_BIT(SYSCFG->SRAM_ASSIST_CTRL,SYSCFG_SRAM_ASSIST_CTRL_MEDIA_RAWL);
//}

///**
//  * @brief  Disable Media Sram Assist Read
//  * @param  None
//  * @retval None
//  */
//void HAL_SYSCFG_DisableMediaSRAMAssistRead()
//{
//  CLEAR_BIT(SYSCFG->SRAM_ASSIST_CTRL,SYSCFG_SRAM_ASSIST_CTRL_MEDIA_RAWL);
//}

///**
//  * @brief  Set Media Sram Assist Read
//  * @param  Margin This parameter can be one of the following values:
//  *         @arg @ref SYSCFG_MEDIASRAM_ASSISTREAD_MARGIN_NO
//  *         @arg @ref SYSCFG_MEDIASRAM_ASSISTREAD_MARGIN_MIN
//  *         @arg @ref SYSCFG_EMDIASRAM_ASSISTREAD_MARGIN_MEDIUM
//  *         @arg @ref SYSCFG_MEDIASRAM_ASSISTREAD_MARGIN_MAX
//  * @retval None
//  */
//void HAL_SYSCFG_SetMediaSRAMAssistRead(uint32_t Margin)
//{
//  MODIFY_REG(SYSCFG->SRAM_ASSIST_CTRL, SYSCFG_SRAM_ASSIST_CTRL_MEDIA_RAWLM, Margin);
//}

///**
//  * @brief  Get Media Sram Assist Read
//  * @param  None
//  * @retval Returned value can be one of the following values:
//  *         @arg @ref SYSCFG_MEDIASRAM_ASSISTREAD_MARGIN_NO
//  *         @arg @ref SYSCFG_MEDIASRAM_ASSISTREAD_MARGIN_MIN
//  *         @arg @ref SYSCFG_EMDIASRAM_ASSISTREAD_MARGIN_MEDIUM
//  *         @arg @ref SYSCFG_MEDIASRAM_ASSISTREAD_MARGIN_MAX
//  */
//uint32_t HAL_SYSCFG_GetMediaSRAMAssistRead(void)
//{
//  return (uint32_t)(READ_BIT(SYSCFG->SRAM_ASSIST_CTRL, SYSCFG_SRAM_ASSIST_CTRL_MEDIA_RAWLM));
//}

///**
//  * @brief  Set I3C Slave PID L
//  * @param  Pid : Pid Value 
//  * @retval None
//  */
//void HAL_SYSCFG_SetI3CSlavePIDL(uint32_t Pid)
//{
//  MODIFY_REG(SYSCFG->I3C_SLV_PID_L, SYSCFG_I3C_SLV_PID_L_PID_L, Pid);
//}

///**
//  * @brief  Get I3C Slave PID L
//  * @param  None
//  * @retval Returned value 
//  */
//uint32_t HAL_SYSCFG_GetI3CSlavePIDL(void)
//{
//  return (uint32_t)(READ_BIT(SYSCFG->I3C_SLV_PID_L, SYSCFG_I3C_SLV_PID_L_PID_L));
//}

///**
//  * @brief  Get I3C Slave PID H
//  * @param  Pid : Pid Value 
//  * @retval None
//  */
//void HAL_SYSCFG_SetI3CSlavePIDH(uint32_t Pid)
//{
//  MODIFY_REG(SYSCFG->I3C_SLV_PID_H, SYSCFG_I3C_SLV_PID_H_PID_H, Pid);
//}

///**
//  * @brief  Get I3C Slave PID L
//  * @param  None
//  * @retval Returned value 
//  */
//uint32_t HAL_SYSCFG_GetI3CSlavePIDH(void)
//{
//  return (uint32_t)(READ_BIT(SYSCFG->I3C_SLV_PID_H, SYSCFG_I3C_SLV_PID_H_PID_H));
//}

///**
//  * @brief  Enable GPIO Noise Filter
//  * @note   Depending on devices and packages, some IOs may not be available.
//  *         Refer to device datasheet for IOs availability.
//  * @param  GPIOx where x can be (A..H) to select the GPIO peripheral for PY32F5 family
//  * @param  GPIO_Pin specifies the pin to be Noise Filter
//  *         This parameter can be any combination of GPIO_Pin_x where x can be (0..15).
//  * @retval None
//  */
//void HAL_SYSCFG_EnableGPIONoiseFilter(GPIO_TypeDef *GPIOx,uint16_t GPIO_Pin)
//{
//  /* Check the parameters */
//  assert_param(IS_GPIO_ALL_INSTANCE(GPIOx));
//  assert_param(IS_GPIO_PIN(GPIO_Pin));
//  if(GPIOx==GPIOA)
//  {    
//    SET_BIT(SYSCFG->PA_ENS,GPIO_Pin);
//  }
//  else if(GPIOx==GPIOB)
//  {
//    SET_BIT(SYSCFG->PB_ENS,GPIO_Pin);
//  }
//  else if(GPIOx==GPIOC)
//  {
//    SET_BIT(SYSCFG->PC_ENS,GPIO_Pin);
//  }
//  else if(GPIOx==GPIOD)
//  {
//    SET_BIT(SYSCFG->PD_ENS,GPIO_Pin);
//  }
//  else if(GPIOx==GPIOE)
//  {
//    SET_BIT(SYSCFG->PE_ENS,GPIO_Pin);
//  }
//  else if(GPIOx==GPIOF)
//  {
//    SET_BIT(SYSCFG->PF_ENS,GPIO_Pin);
//  }
//  else if(GPIOx==GPIOG)
//  {
//    SET_BIT(SYSCFG->PG_ENS,GPIO_Pin);
//  }
//  else if(GPIOx==GPIOH)
//  {
//    SET_BIT(SYSCFG->PH_ENS,GPIO_Pin);
//  }
//  else
//  {
//    
//  }
//}

///**
//  * @brief  Disable GPIO Noise Filter
//  * @note   Depending on devices and packages, some IOs may not be available.
//  *         Refer to device datasheet for IOs availability.
//  * @param  GPIOx where x can be (A..H) to select the GPIO peripheral for PY32F5 family
//  * @param  GPIO_Pin specifies the pin to be Noise Filter
//  *         This parameter can be any combination of GPIO_Pin_x where x can be (0..15).
//  * @retval None
//  */
//void HAL_SYSCFG_DisableGPIONoiseFilter(GPIO_TypeDef *GPIOx,uint16_t GPIO_Pin)
//{
//  /* Check the parameters */
//  assert_param(IS_GPIO_ALL_INSTANCE(GPIOx));
//  assert_param(IS_GPIO_PIN(GPIO_Pin));
//  if(GPIOx==GPIOA)
//  {    
//    CLEAR_BIT(SYSCFG->PA_ENS,GPIO_Pin);
//  }
//  else if(GPIOx==GPIOB)
//  {
//    CLEAR_BIT(SYSCFG->PB_ENS,GPIO_Pin);
//  }
//  else if(GPIOx==GPIOC)
//  {
//    CLEAR_BIT(SYSCFG->PC_ENS,GPIO_Pin);
//  }
//  else if(GPIOx==GPIOD)
//  {
//    CLEAR_BIT(SYSCFG->PD_ENS,GPIO_Pin);
//  }
//  else if(GPIOx==GPIOE)
//  {
//    CLEAR_BIT(SYSCFG->PE_ENS,GPIO_Pin);
//  }
//  else if(GPIOx==GPIOF)
//  {
//    CLEAR_BIT(SYSCFG->PF_ENS,GPIO_Pin);
//  }
//  else if(GPIOx==GPIOG)
//  {
//    CLEAR_BIT(SYSCFG->PG_ENS,GPIO_Pin);
//  }
//  else if(GPIOx==GPIOH)
//  {
//    CLEAR_BIT(SYSCFG->PH_ENS,GPIO_Pin);
//  }
//  else
//  {
//    
//  }
//}

///**
//  * @brief  Enable PH2 NRST Nosie Filter
//  * @param  None
//  * @retval None
//  */
//void HAL_SYSCFG_EnablePH2NrstNoiseFilter()
//{    
//  SET_BIT(SYSCFG->PH_ENS,SYSCFG_PH_ENS_PH2_ENRST);
//}

///**
//  * @brief  Disable PH2 NRST Nosie Filter
//  * @param  None
//  * @retval None
//  */
//void HAL_SYSCFG_DisablePH2NrstNoiseFilter()
//{
//  CLEAR_BIT(SYSCFG->PH_ENS,SYSCFG_PH_ENS_PH2_ENRST);
//}

///**
//  * @brief  Enable GPIO Analog Mode
//  * @note   Depending on devices and packages, some IOs may not be available.
//  *         Refer to device datasheet for IOs availability.
//  * @param  GPIOx where x can be (A..H) to select the GPIO peripheral for PY32F5 family
//  * @param  GPIO_Pin specifies the pin to be Analog Mode
//  *         This parameter can be any combination of GPIO_Pin_x where x can be (0..15).
//  * @retval None
//  */
//void HAL_SYSCFG_EnableGPIOAnalogMode(GPIO_TypeDef *GPIOx,uint16_t GPIO_Pin)
//{
//  /* Check the parameters */
//  assert_param(IS_GPIO_ALL_INSTANCE(GPIOx));
//  assert_param(IS_GPIO_PIN(GPIO_Pin));
//  if(GPIOx==GPIOA)
//  {    
//    SET_BIT(SYSCFG->PA_ANA2EN,GPIO_Pin);
//  }
//  else if(GPIOx==GPIOB)
//  {
//    SET_BIT(SYSCFG->PB_ANA2EN,GPIO_Pin);
//  }
//  else if(GPIOx==GPIOC)
//  {
//    SET_BIT(SYSCFG->PC_ANA2EN,GPIO_Pin);
//  }
//  else if(GPIOx==GPIOD)
//  {
//    SET_BIT(SYSCFG->PD_ANA2EN,GPIO_Pin);
//  }
//  else if(GPIOx==GPIOE)
//  {
//    SET_BIT(SYSCFG->PE_ANA2EN,GPIO_Pin);
//  }
//  else if(GPIOx==GPIOF)
//  {
//    SET_BIT(SYSCFG->PF_ANA2EN,GPIO_Pin);
//  }
//  else if(GPIOx==GPIOG)
//  {
//    SET_BIT(SYSCFG->PG_ANA2EN,GPIO_Pin);
//  }
//  else if(GPIOx==GPIOH)
//  {
//    SET_BIT(SYSCFG->PH_ANA2EN,GPIO_Pin);
//  }
//  else
//  {
//    
//  }
//}

///**
//  * @brief  Disable GPIO Analog Mode
//  * @note   Depending on devices and packages, some IOs may not be available.
//  *         Refer to device datasheet for IOs availability.
//  * @param  GPIOx where x can be (A..H) to select the GPIO peripheral for PY32F5 family
//  * @param  GPIO_Pin specifies the pin to be Analog Mode
//  *         This parameter can be any combination of GPIO_Pin_x where x can be (0..15).
//  * @retval None
//  */
//void HAL_SYSCFG_DisableGPIOAnalogMode(GPIO_TypeDef *GPIOx,uint16_t GPIO_Pin)
//{
//  /* Check the parameters */
//  assert_param(IS_GPIO_ALL_INSTANCE(GPIOx));
//  assert_param(IS_GPIO_PIN(GPIO_Pin));
//  if(GPIOx==GPIOA)
//  {    
//    CLEAR_BIT(SYSCFG->PA_ANA2EN,GPIO_Pin);
//  }
//  else if(GPIOx==GPIOB)
//  {
//    CLEAR_BIT(SYSCFG->PB_ANA2EN,GPIO_Pin);
//  }
//  else if(GPIOx==GPIOC)
//  {
//    CLEAR_BIT(SYSCFG->PC_ANA2EN,GPIO_Pin);
//  }
//  else if(GPIOx==GPIOD)
//  {
//    CLEAR_BIT(SYSCFG->PD_ANA2EN,GPIO_Pin);
//  }
//  else if(GPIOx==GPIOE)
//  {
//    CLEAR_BIT(SYSCFG->PE_ANA2EN,GPIO_Pin);
//  }
//  else if(GPIOx==GPIOF)
//  {
//    CLEAR_BIT(SYSCFG->PF_ANA2EN,GPIO_Pin);
//  }
//  else if(GPIOx==GPIOG)
//  {
//    CLEAR_BIT(SYSCFG->PG_ANA2EN,GPIO_Pin);
//  }
//  else if(GPIOx==GPIOH)
//  {
//    CLEAR_BIT(SYSCFG->PH_ANA2EN,GPIO_Pin);
//  }
//  else
//  {
//    
//  }
//}

///**
//  * @brief  Get Cpu Error1
//  * @param  ErrorType
//  * @param  ErrorAddress
//  * @retval None
//  */
//void HAL_SYSCFG_GetCpuError1(uint32_t *ErrorType, uint32_t *ErrorAddress)
//{
//  if(READ_BIT(SYSCFG->CPU_ERR_SR1,SYSCFG_CPU_ERR_SR1_DMEV0)!=0)
//  {
//    *ErrorType = READ_BIT(SYSCFG->CPU_ERR_SR1,SYSCFG_CPU_ERR_SR1_DMEL0);
//    *ErrorAddress = READ_BIT(SYSCFG->CPU_ERR_SR1,SYSCFG_CPU_ERR_SR1_DMEI0)>>SYSCFG_CPU_ERR_SR1_DMEI0_Pos;
//  } 
//  else
//  {
//    *ErrorType = 0x0;
//  }
//}

///**
//  * @brief  Get Cpu Error2
//  * @param  ErrorType
//  * @param  ErrorAddress
//  * @retval None
//  */
//void HAL_SYSCFG_GetCpuError2(uint32_t *ErrorType, uint32_t *ErrorAddress)
//{
//  if(READ_BIT(SYSCFG->CPU_ERR_SR1,SYSCFG_CPU_ERR_SR1_DMEV0)!=0)
//  {
//    *ErrorType = READ_BIT(SYSCFG->CPU_ERR_SR1,SYSCFG_CPU_ERR_SR1_DMEL0);
//    *ErrorAddress = READ_BIT(SYSCFG->CPU_ERR_SR1,SYSCFG_CPU_ERR_SR1_DMEI0)>>SYSCFG_CPU_ERR_SR1_DMEI0_Pos;
//  } 
//  else
//  {
//    *ErrorType = 0x0;
//  }
//}

///**
//  * @brief  Get Cpu Error3
//  * @param  None
//  * @retval 0 no error other error
//  */
//uint32_t HAL_SYSCFG_GetCpuError3()
//{
//  return READ_BIT(SYSCFG->CPU_ERR_SR3,SYSCFG_CPU_ERR_SR3_DMEV2);
//}

/**
  * @}
  */

/**
  * @}
  */

#endif /* HAL_MODULE_ENABLED */
/**
  * @}
  */

/**
  * @}
  */

/************************ (C) COPYRIGHT Puya *****END OF FILE******************/
