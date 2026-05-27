/**
  ******************************************************************************
  * @file   py32h859_hal_rcc.c
  * @author  MCU Application Team
  * @brief   RCC HAL module driver.
  *          This file provides firmware functions to manage the following
  *          functionalities of the Reset and Clock Control (RCC) peripheral:
  *           + Initialization and de-initialization functions
  *           + Peripheral Control functions
  *
  @verbatim
  ==============================================================================
                      ##### RCC specific features #####
  ==============================================================================
    [..]
      After reset the device is running from Internal High Speed oscillator
      (HSI 16MHz) with Flash 0 wait state, Flash prefetch buffer is enabled,
      and all peripherals are off except internal SRAM, Flash and JTAG.
      (+) There is no prescaler on High speed (AHB) and Low speed (APB) buses;
          all peripherals mapped on these buses are running at HSI speed.
      (+) The clock for all peripherals is switched off, except the SRAM and FLASH.
      (+) All GPIOs are in input floating state, except the JTAG pins which
          are assigned to be used for debug purpose.
    [..] Once the device started from reset, the user application has to:
      (+) Configure the clock source to be used to drive the System clock
          (if the application needs higher frequency/performance)
      (+) Configure the System clock frequency and Flash settings
      (+) Configure the AHB and APB buses prescalers
      (+) Enable the clock for the peripheral(s) to be used
      (+) Configure the clock source(s) for peripherals whose clocks are not
          derived from the System clock ( RTC, ADC, PVD, USB, FDCAN )

                      ##### RCC Limitations #####
  ==============================================================================
    [..]
      A delay between an RCC peripheral clock enable and the effective peripheral
      enabling should be taken into account in order to manage the peripheral read/write
      from/to registers.
      (+) This delay depends on the peripheral mapping.
        (++) AHB & APB peripherals, 1 dummy read is necessary

    [..]
      Workarounds:
      (#) For AHB & APB peripherals, a dummy read to the peripheral register has been
          inserted in each __HAL_RCC_PPP_CLK_ENABLE() macro.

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

/** @defgroup RCC RCC
* @brief RCC HAL module driver
  * @{
  */
#ifdef HAL_RCC_MODULE_ENABLED

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/** @defgroup RCC_Private_Constants RCC Private Constants
 * @{
 */
/**
  * @}
  */
/* Private macro -------------------------------------------------------------*/
/** @defgroup RCC_Private_Macros RCC Private Macros
  * @{
  */

/**
  * @}
  */

/* Private variables ---------------------------------------------------------*/
/** @defgroup RCC_Private_Variables RCC Private Variables
  * @{
  */
/**
  * @}
  */

/* Private function prototypes -----------------------------------------------*/
/** @defgroup RCC_Private_Functions RCC Private Functions
  * @{
  */
static uint32_t          RCC_GetSysClockFreqFromPLLSource(void);
/**
  * @}
  */

/* Exported functions --------------------------------------------------------*/

/** @defgroup RCC_Exported_Functions RCC Exported Functions
  * @{
  */

/** @defgroup RCC_Exported_Functions_Group1 Initialization and de-initialization functions
  *  @brief    Initialization and Configuration functions
  *
  @verbatim
  ===============================================================================
           ##### Initialization and de-initialization functions #####
  ===============================================================================
    [..]
      This section provides functions allowing to configure the internal/external oscillators
      (HSE, HSI, LSE, LSI, HSI48, PLL, CSS and MCO) and the System buses clocks (SYSCLK, BUSCLK, AHB, APB).

    [..] Internal/external clock and PLL configuration
      (#) HSI (high-speed internal), 16 MHz factory-trimmed RC used directly or through
          the PLL as System clock source.
      (#) LSI (low-speed internal), ~30 KHz low consumption RC used as IWDG and/or RTC
          clock source.

      (#) HSE (high-speed external), 4 to 32 MHz (PY32H859xx) crystal oscillator used directly or
          through the PLL as System clock source. Can be used also as RTC clock source.

      (#) LSE (low-speed external), 32 KHz oscillator used as RTC clock source.

      (#) PLL (clocked by HSI or HSE), featuring different output clocks:
        (++) The first output is used to generate the high speed system clock 
        (++) The second output is used to generate the clock for some peripherals

      (#) CSS (Clock security system), once enable using the function HAL_RCC_EnableCSS()
          and if a HSE clock failure occurs(HSE used directly or through PLL as System
          clock source), the System clocks automatically switched to HSI and an interrupt
          is generated if enabled. The interrupt is linked to the Cortex-M52 NMI
          (Non-Maskable Interrupt) exception vector.

      (#) MCO1 (microcontroller clock output), used to output SYSCLK, HSI10M, HSI, HSE, PLL
          LSI, LSE, HCLK, PCLK, or BUSCLK on PA8 or PF5 pin

      (#) MCO2 (microcontroller clock output), used to output SYSCLK, HSI10M, HSI, HSE, PLL
          LSI, LSE, HCLK, PCLK, or BUSCLK on PC9 pin

    [..] System, AHB and APB buses clocks configuration
      (#) Several clock sources can be used to drive the System clock (SYSCLK): HSI, HSE and PLL.
          The AHB clock (HCLK) is derived from System clock through configurable
          prescaler and used to clock the CPU, memory and peripherals mapped
          on AHB bus (DMA,...) and APB (PCLK) clocks are derived
          from AHB clock through configurable prescalers and used to clock
          the peripherals mapped on these buses. You can use
          "@ref HAL_RCC_GetSysClockFreq()" function to retrieve the frequencies of these clocks.

      -@- All the peripheral clocks are derived from the System clock (SYSCLK) except:
          (+@) RTC: RTC clock can be derived either from the LSI, LSE or HSE clock
              divided by 32.
          (+@) IWDG clock can be derived either from the LSI, LSE.
          ...
          
  @endverbatim
  * @{
  */

/**
  * @brief  Resets the RCC clock configuration to the default reset state.
  * @note   The default reset state of the clock configuration is given below:
  *            - HSI ON and used as system clock source
  *            - HSE, PLL are OFF
  *            - BUSCLK, AHB, APB prescaler set to 1.
  *            - CSS and MCO OFF
  *            - All interrupts disabled
  *            - All flags are cleared
  * @note   This function does not modify the configuration of the
  *            - Peripheral clocks
  *            - LSI, LSE and RTC clocks
  * @retval HAL_StatusTypeDef
  */
HAL_StatusTypeDef HAL_RCC_DeInit(void)
{
  uint32_t tickstart;

  /* Get Start Tick */
  tickstart = HAL_GetTick();

  /* Set HSION bit */
  SET_BIT(RCC->CR, RCC_CR_HSION);

  /* Wait till HSI is ready */
  while (READ_BIT(RCC->CR, RCC_CR_HSIRDY) == RESET)
  {
    if ((HAL_GetTick() - tickstart) > HSI_TIMEOUT_VALUE)
    {
      return HAL_TIMEOUT;
    }
  }

  /* Set the HSI clock to 16MHz by default */
  __HAL_RCC_HSI_CALIBRATIONVALUE_ADJUST(RCC_HSICALIBRATION_DEFAULT);
  
  /* Get Start Tick */
  tickstart = HAL_GetTick();

  /* Reset CFGR register */
  CLEAR_REG(RCC->CFGR);

  /* Wait till HSI is ready */
  while (READ_BIT(RCC->CFGR, RCC_CFGR_SWS) != RCC_CFGR_SWS_HSISYS)
  {
    if ((HAL_GetTick() - tickstart) > CLOCKSWITCH_TIMEOUT_VALUE)
    {
      return HAL_TIMEOUT;
    }
  }

  /* Update the SystemCoreClock global variable */
  SystemCoreClock = HSI_VALUE;

  /* Adapt Systick interrupt period */
  if (HAL_InitTick(uwTickPrio) != HAL_OK)
  {
    return HAL_ERROR;
  }

  /* Clear CR register in 2 steps: first to clear HSEON in case bypass was enabled */
  RCC->CR = RCC_CR_HSION;

  /* Then again to HSEBYP in case bypass was enabled */
  RCC->CR = RCC_CR_HSION;
  
  /* Get Start Tick */
  tickstart = HAL_GetTick();

  /* Wait till PLL is disabled */
  while (READ_BIT(RCC->CR, RCC_CR_PLLRDY) != RESET)
  {
    if ((HAL_GetTick() - tickstart) > PLL_TIMEOUT_VALUE)
    {
      return HAL_TIMEOUT;
    }
  }

  /* once PLL is OFF, reset PLLCFGR register to default value */
  CLEAR_REG(RCC->PLLCFGR);

  /* Reset PLLCR1 register */
  CLEAR_REG(RCC->PLLCR1);
  
  /* DSM Bypass */
  RCC->PLLCR2 = RCC_PLLCR2_DSMBYP;
  
  /* Reset PLLCR3 register */
  CLEAR_REG(RCC->PLLCR3);
  
  /* Disable all interrupts */
  CLEAR_REG(RCC->CIER);

  /* Clear all interrupt flags */
  WRITE_REG(RCC->CICR, 0xFFFFFFFFU);

  /* Reset ECSCR register */
  CLEAR_REG(RCC->ECSCR);
  
  /* Reset APBDIVR register */
  RCC->APBDIVR = 0x01010101;
  
  /* Clear all reset flags */
  SET_BIT(RCC->CSR, RCC_CSR_RMVF);

  return HAL_OK;
}

/**
  * @brief  Initializes the RCC Oscillators according to the specified parameters in the
  *         RCC_OscInitTypeDef.
  * @param  RCC_OscInitStruct pointer to an RCC_OscInitTypeDef structure that
  *         contains the configuration information for the RCC Oscillators.
  * @note   The PLL is not disabled when used as system clock.
  * @note   Transitions LSE Bypass to LSE On and LSE On to LSE Bypass are not
  *         supported by this function. User should request a transition to LSE Off
  *         first and then LSE On or LSE Bypass.
  * @note   Transition HSE Bypass to HSE On and HSE On to HSE Bypass are not
  *         supported by this function. User should request a transition to HSE Off
  *         first and then HSE On or HSE Bypass.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_RCC_OscConfig(RCC_OscInitTypeDef  *RCC_OscInitStruct)
{
  uint32_t tickstart;
  uint32_t pll_config;
  FlagStatus pwrclkchanged = RESET;

  /* Check Null pointer */
  if (RCC_OscInitStruct == NULL)
  {
    return HAL_ERROR;
  }

  /* Check the parameters */
  assert_param(IS_RCC_OSCILLATORTYPE(RCC_OscInitStruct->OscillatorType));
#if defined(RCC_HSE_SUPPORT)
  /*------------------------------- HSE Configuration ------------------------*/
  if (((RCC_OscInitStruct->OscillatorType) & RCC_OSCILLATORTYPE_HSE) == RCC_OSCILLATORTYPE_HSE)
  {
    /* Check the parameters */
    assert_param(IS_RCC_HSE(RCC_OscInitStruct->HSEState));
    assert_param(IS_RCC_HSE_FREQ(RCC_OscInitStruct->HSEFreq));

    /* When the HSE is used as system clock or clock source for PLL in these cases it is not allowed to be disabled */
    if ((__HAL_RCC_GET_SYSCLK_SOURCE() == RCC_SYSCLKSOURCE_STATUS_HSE) \
        || ((__HAL_RCC_GET_SYSCLK_SOURCE() == RCC_SYSCLKSOURCE_STATUS_PLLCLK) \
            && ((__HAL_RCC_GET_PLL_OSCSOURCE() == RCC_PLLSOURCE_HSE))))
    {
      if ((__HAL_RCC_GET_FLAG(RCC_FLAG_HSERDY) != RESET) && (RCC_OscInitStruct->HSEState == RCC_HSE_OFF))
      {
        return HAL_ERROR;
      }
    }
    else
    {
      if (RCC_OscInitStruct->HSEState == RCC_HSE_ON)
      {
        __HAL_RCC_HSE_CONFIG(RCC_HSE_OFF);
        
        /* Get Start Tick*/
        tickstart = HAL_GetTick();

        /* Wait till HSE is off */
        while (READ_BIT(RCC->CR, RCC_CR_HSERDY) == SET)
        {
          if ((HAL_GetTick() - tickstart) > HSE_TIMEOUT_VALUE)
          {
            return HAL_TIMEOUT;
          }
        }
        
        /*Set HSE Driver*/
        __HAL_RCC_HSE_FREQ_CONFIG(RCC_OscInitStruct->HSEFreq);
      }
      
      /* Set the new HSE configuration ---------------------------------------*/
      __HAL_RCC_HSE_CONFIG(RCC_OscInitStruct->HSEState);

      /* Check the HSE State */
      if (RCC_OscInitStruct->HSEState != RCC_HSE_OFF)
      {
#ifndef RCC_NO_DETECT_HSE_READY
        /* Get Start Tick */
        tickstart = HAL_GetTick();

        /* Wait till HSE is ready */
        while (__HAL_RCC_GET_FLAG(RCC_FLAG_HSERDY) == RESET)
        {
          if ((HAL_GetTick() - tickstart) > HSE_TIMEOUT_VALUE)
          {
            return HAL_TIMEOUT;
          }
        }
#endif
      }
      else
      {
        /* Get Start Tick */
        tickstart = HAL_GetTick();

        /* Wait till HSE is disabled */
        while (__HAL_RCC_GET_FLAG(RCC_FLAG_HSERDY) != RESET)
        {
          if ((HAL_GetTick() - tickstart) > HSE_TIMEOUT_VALUE)
          {
            return HAL_TIMEOUT;
          }
        }
      }
    }
  }
#endif
  /*----------------------------- HSI Configuration --------------------------*/
  if (((RCC_OscInitStruct->OscillatorType) & RCC_OSCILLATORTYPE_HSI) == RCC_OSCILLATORTYPE_HSI)
  {
    /* Check the parameters */
    assert_param(IS_RCC_HSI(RCC_OscInitStruct->HSIState));
    assert_param(IS_RCC_HSI_CALIBRATION_VALUE(RCC_OscInitStruct->HSICalibrationValue));
    assert_param(IS_RCC_HSIDIV(RCC_OscInitStruct->HSIDiv));

    /* Check if HSI is used as system clock or as PLL source when PLL is selected as system clock */
    if ((__HAL_RCC_GET_SYSCLK_SOURCE() == RCC_SYSCLKSOURCE_STATUS_HSISYS) \
        || ((__HAL_RCC_GET_SYSCLK_SOURCE() == RCC_SYSCLKSOURCE_STATUS_PLLCLK) \
            && ((__HAL_RCC_GET_PLL_OSCSOURCE() == RCC_PLLSOURCE_HSI))))
    {
      /* When HSI is used as system clock it will not disabled */
      if ((__HAL_RCC_GET_FLAG(RCC_FLAG_HSIRDY) != RESET) && (RCC_OscInitStruct->HSIState != RCC_HSI_ON))
      {
        return HAL_ERROR;
      }
      /* Otherwise, just the calibration is allowed */
      else
      {
        /* Adjusts the Internal High Speed oscillator (HSI) calibration value.*/
        __HAL_RCC_HSI_CALIBRATIONVALUE_ADJUST(RCC_OscInitStruct->HSICalibrationValue);

        /* Get Start Tick*/
        tickstart = HAL_GetTick();

        /* Wait till HSI is ready */
        while (READ_BIT(RCC->CR, RCC_CR_HSIRDY) == 0U)
        {
          if ((HAL_GetTick() - tickstart) > HSI_TIMEOUT_VALUE)
          {
            return HAL_TIMEOUT;
          }
        }

        if (__HAL_RCC_GET_SYSCLK_SOURCE() == RCC_CFGR_SWS_HSISYS)
        {
          /* Adjust the HSI division factor */
          __HAL_RCC_HSI_CONFIG(RCC_OscInitStruct->HSIDiv);

          /* Update the SystemCoreClock global variable with HSISYS value  */
          SystemCoreClock = (HAL_RCC_GetSysClockFreq() / (((RCC->CFGR & RCC_CFGR_BUSPRE) >> RCC_CFGR_BUSPRE_Pos) + 1U));
        }

        /* Adapt Systick interrupt period */
        if (HAL_InitTick(uwTickPrio) != HAL_OK)
        {
          return HAL_ERROR;
        }
      }
    }
    else
    {
      /* Check the HSI State */
      if (RCC_OscInitStruct->HSIState != RCC_HSI_OFF)
      {
        /* Adjust the HSI division factor */
        __HAL_RCC_HSI_CONFIG(RCC_OscInitStruct->HSIDiv);
        
        /* Enable the Internal High Speed oscillator (HSI). */
        __HAL_RCC_HSI_ENABLE();

        /* Get Start Tick */
        tickstart = HAL_GetTick();

        /* Wait till HSI is ready */
        while (__HAL_RCC_GET_FLAG(RCC_FLAG_HSIRDY) == RESET)
        {
          if ((HAL_GetTick() - tickstart) > HSI_TIMEOUT_VALUE)
          {
            return HAL_TIMEOUT;
          }
        }
        
        /* Adjusts the Internal High Speed oscillator (HSI) calibration value.*/
        __HAL_RCC_HSI_CALIBRATIONVALUE_ADJUST(RCC_OscInitStruct->HSICalibrationValue);
      }
      else
      {
        /* Disable the Internal High Speed oscillator (HSI). */
        __HAL_RCC_HSI_DISABLE();

        /* Get Start Tick */
        tickstart = HAL_GetTick();

        /* Wait till HSI is disabled */
        while (__HAL_RCC_GET_FLAG(RCC_FLAG_HSIRDY) != RESET)
        {
          if ((HAL_GetTick() - tickstart) > HSI_TIMEOUT_VALUE)
          {
            return HAL_TIMEOUT;
          }
        }
      }
    }
  }
  
  /*------------------------------ LSI Configuration -------------------------*/
  if (((RCC_OscInitStruct->OscillatorType) & RCC_OSCILLATORTYPE_LSI) == RCC_OSCILLATORTYPE_LSI)
  {
    /* Check the parameters */
    assert_param(IS_RCC_LSI(RCC_OscInitStruct->LSIState));

    /* Update LSI configuration in Backup Domain control register    */
    /* Requires to enable write access to Backup Domain of necessary */
    if (__HAL_RCC_PWR_IS_CLK_DISABLED())
    {
      __HAL_RCC_PWR_CLK_ENABLE();
      pwrclkchanged = SET;
    }

    if (HAL_IS_BIT_CLR(PWR->CR1, PWR_CR1_DBP))
     {
      /* Enable write access to Backup domain */
      SET_BIT(PWR->CR1, PWR_CR1_DBP);

      /* Wait for Backup domain Write protection disable */
      tickstart = HAL_GetTick();

      while (HAL_IS_BIT_CLR(PWR->CR1, PWR_CR1_DBP))
      {
        if ((HAL_GetTick() - tickstart) > RCC_DBP_TIMEOUT_VALUE)
        {
          return HAL_TIMEOUT;
        }
      }
    }
    
    /* Check the LSI State */
    if (RCC_OscInitStruct->LSIState != RCC_LSI_OFF)
    {
      /* Enable the Internal Low Speed oscillator (LSI). */
      __HAL_RCC_LSI_ENABLE();

      /* Get Start Tick */
      tickstart = HAL_GetTick();

      /* Wait till LSI is ready */
      while (__HAL_RCC_GET_FLAG(RCC_FLAG_LSIRDY) == RESET)
      {
        if ((HAL_GetTick() - tickstart) > LSI_TIMEOUT_VALUE)
        {
          return HAL_TIMEOUT;
        }
      }
    }
    else
    {
      /* Disable the Internal Low Speed oscillator (LSI). */
      __HAL_RCC_LSI_DISABLE();

      /* Get Start Tick */
      tickstart = HAL_GetTick();

      /* Wait till LSI is disabled */
      while (__HAL_RCC_GET_FLAG(RCC_FLAG_LSIRDY) != RESET)
      {
        if ((HAL_GetTick() - tickstart) > LSI_TIMEOUT_VALUE)
        {
          return HAL_TIMEOUT;
        }
      }
    }
    
    /* Require to disable power clock if necessary */
    if (pwrclkchanged == SET)
    {
      __HAL_RCC_PWR_CLK_DISABLE();
      pwrclkchanged = RESET;
    }
  }
#if defined(RCC_LSE_SUPPORT)
  /*------------------------------ LSE Configuration -------------------------*/
  if (((RCC_OscInitStruct->OscillatorType) & RCC_OSCILLATORTYPE_LSE) == RCC_OSCILLATORTYPE_LSE)
  {
    /* Check the parameters */
    assert_param(IS_RCC_LSE(RCC_OscInitStruct->LSEState));
    assert_param(IS_RCC_LSE_DRIVER(RCC_OscInitStruct->LSEDriver));

    /* Update LSE configuration in Backup Domain control register    */
    /* Requires to enable write access to Backup Domain of necessary */
    if (__HAL_RCC_PWR_IS_CLK_DISABLED())
    {
      __HAL_RCC_PWR_CLK_ENABLE();
      pwrclkchanged = SET;
    }

    if (HAL_IS_BIT_CLR(PWR->CR1, PWR_CR1_DBP))
     {
        /* Enable write access to Backup domain */
        SET_BIT(PWR->CR1, PWR_CR1_DBP);

        /* Wait for Backup domain Write protection disable */
        tickstart = HAL_GetTick();

        while (HAL_IS_BIT_CLR(PWR->CR1, PWR_CR1_DBP))
        {
          if ((HAL_GetTick() - tickstart) > RCC_DBP_TIMEOUT_VALUE)
          {
            return HAL_TIMEOUT;
          }
        }
      }
    
    if (RCC_OscInitStruct->LSEState == RCC_LSE_ON)
    {
      __HAL_RCC_LSE_CONFIG(RCC_LSE_OFF);
      
      /* Get Start Tick*/
      tickstart = HAL_GetTick();

      /* Wait till LSE is off */
      while (READ_BIT(RCC->BDCR, RCC_BDCR_LSERDY) == SET)
      {
        if ((HAL_GetTick() - tickstart) > RCC_LSE_TIMEOUT_VALUE)
        {
          return HAL_TIMEOUT;
        }
      }
      
      /*Set LSE Driver*/
      __HAL_RCC_LSE_DRIVER_CONFIG(RCC_OscInitStruct->LSEDriver);
    }

    /* Set the new LSE configuration -----------------------------------------*/
    __HAL_RCC_LSE_CONFIG(RCC_OscInitStruct->LSEState);
    /* Check the LSE State */
    if (RCC_OscInitStruct->LSEState != RCC_LSE_OFF)
    {
      /* Get Start Tick */
      tickstart = HAL_GetTick();

      /* Wait till LSE is ready */
      while (__HAL_RCC_GET_FLAG(RCC_FLAG_LSERDY) == RESET)
      {
        if ((HAL_GetTick() - tickstart) > RCC_LSE_TIMEOUT_VALUE)
        {
          return HAL_TIMEOUT;
        }
      }
    }
    else
    {
      /* Get Start Tick */
      tickstart = HAL_GetTick();

      /* Wait till LSE is disabled */
      while (__HAL_RCC_GET_FLAG(RCC_FLAG_LSERDY) != RESET)
      {
        if ((HAL_GetTick() - tickstart) > RCC_LSE_TIMEOUT_VALUE)
        {
          return HAL_TIMEOUT;
        }
      }
    }

    /* Require to disable power clock if necessary */
    if (pwrclkchanged == SET)
    {
      __HAL_RCC_PWR_CLK_DISABLE();
    }
  }
#endif
  /*------------------------------ HSI48 Configuration -----------------------*/
  if(((RCC_OscInitStruct->OscillatorType) & RCC_OSCILLATORTYPE_HSI48) == RCC_OSCILLATORTYPE_HSI48)
  {
    /* Check the parameters */
    assert_param(IS_RCC_HSI48(RCC_OscInitStruct->HSI48State));
    assert_param(IS_RCC_HSI48_CALIBRATION_VALUE(RCC_OscInitStruct->HSI48CalibrationValue));
    /* Check the HSI48 State */
    if(RCC_OscInitStruct->HSI48State != RCC_HSI48_OFF)
    {
      /* Enable the Internal Low Speed oscillator (HSI48). */
      __HAL_RCC_HSI48_ENABLE();

      /* Get Start Tick*/
      tickstart = HAL_GetTick();

      /* Wait till HSI48 is ready */
      while(READ_BIT(RCC->CRRCR, RCC_CRRCR_HSI48RDY) == 0U)
      {
        if((HAL_GetTick() - tickstart) > HSI48_TIMEOUT_VALUE)
        {
          return HAL_TIMEOUT;
        }
      }
      
      /* Adjusts the Internal High Speed oscillator (HSI48) calibration value.*/
      __HAL_RCC_HSI48_CALIBRATIONVALUE_ADJUST(RCC_OscInitStruct->HSI48CalibrationValue);
      
      /* Adjusts the Internal High Speed oscillator (HSI48) temperature coefficient.*/
      __HAL_RCC_HSI48_TC_CONFIG(RCC_OscInitStruct->HSI48TemperatureCoefficient);
    }
    else
    {
      /* Disable the Internal Low Speed oscillator (HSI48). */
      __HAL_RCC_HSI48_DISABLE();

      /* Get Start Tick*/
      tickstart = HAL_GetTick();

      /* Wait till HSI48 is disabled */
      while(READ_BIT(RCC->CRRCR, RCC_CRRCR_HSI48RDY) != 0U)
      {
        if((HAL_GetTick() - tickstart) > HSI48_TIMEOUT_VALUE)
        {
          return HAL_TIMEOUT;
        }
      }
    }
  }
  
  /*-------------------------------- PLL Configuration -----------------------*/
  /* Check the parameters */
  assert_param(IS_RCC_PLL(RCC_OscInitStruct->PLL.PLLState));
  if ((RCC_OscInitStruct->PLL.PLLState) != RCC_PLL_NONE)
  {
    /* Check if the PLL is used as system clock or not */
    if (__HAL_RCC_GET_SYSCLK_SOURCE() != RCC_SYSCLKSOURCE_STATUS_PLLCLK)
    {
      if ((RCC_OscInitStruct->PLL.PLLState) == RCC_PLL_ON)
      {
        /* Check the parameters */
        assert_param(IS_RCC_PLLSOURCE(RCC_OscInitStruct->PLL.PLLSource));
        assert_param(IS_RCC_PLL_MUL(RCC_OscInitStruct->PLL.PLLMUL));
        assert_param(IS_RCC_PLL_PREDIV(RCC_OscInitStruct->PLL.PLLPrediv));
        assert_param(IS_RCC_PLL_POSTDIV(RCC_OscInitStruct->PLL.PLLPostdiv));
        assert_param(IS_RCC_PLL_SSC(RCC_OscInitStruct->PLL.PLLSSCState));
        assert_param(IS_RCC_PLL_DSM(RCC_OscInitStruct->PLL.PLLDSMState));
        
        /* Disable the main PLL. */
        __HAL_RCC_PLL_DISABLE();

        /* Get Start Tick */
        tickstart = HAL_GetTick();

        /* Wait till PLL is disabled */
        while (__HAL_RCC_GET_FLAG(RCC_FLAG_PLLRDY)  != RESET)
        {
          if ((HAL_GetTick() - tickstart) > PLL_TIMEOUT_VALUE)
          {
            return HAL_TIMEOUT;
          }
        }

        /* Configure the main PLL clock source, prediv factor, postdiv factor, and multiplication factors. */
        __HAL_RCC_PLL_CONFIG(RCC_OscInitStruct->PLL.PLLSource,
                             RCC_OscInitStruct->PLL.PLLMUL,
                             RCC_OscInitStruct->PLL.PLLPrediv,
                             RCC_OscInitStruct->PLL.PLLPostdiv);
        
        if (RCC_OscInitStruct->PLL.PLLSSCState == RCC_PLL_SSC_ON)
        {
          /* Check the parameters */
          assert_param(IS_RCC_PLL_SSC_MODULATION_DEPTH(RCC_OscInitStruct->PLL.PLLSSCModulationDepth));
          assert_param(IS_RCC_PLL_SSC_PERIOD(RCC_OscInitStruct->PLL.PLLSSCPeriod));
          assert_param(IS_RCC_PLL_SSC_DIVFRA(RCC_OscInitStruct->PLL.PLLSSCDivFraction));
          assert_param(IS_RCC_PLL_SSC_DSM_ORDER(RCC_OscInitStruct->PLL.PLLSSCDSMOrder));
          assert_param(IS_RCC_PLL_SSC_INTEGRAL_CHARGE_PUMP(RCC_OscInitStruct->PLL.PLLSSCIntegralChargePumpDiv));
          assert_param(IS_RCC_PLL_SSC_PROPORTIONAL_CHARGE_PUMP(RCC_OscInitStruct->PLL.PLLSSCProportionalChargePumpDiv));
          
          /* Turn on delta sigma modulation. */
          __HAL_RCC_PLL_DSM_CONFIG(RCC_PLL_DSM_ON);
          
          /* Configure PLL spread spectrum modulation depth. */
          __HAL_RCC_PLL_SSC_MODULATION_DEPTH(RCC_OscInitStruct->PLL.PLLSSCModulationDepth);
          
          /* PLL spread spectrum period. */
          __HAL_RCC_PLL_SSC_PERIOD(RCC_OscInitStruct->PLL.PLLSSCPeriod);
          
          /* divider ratio Fractional part. */
          __HAL_RCC_PLL_SSC_DIVFRA(RCC_OscInitStruct->PLL.PLLSSCDivFraction);
          
          /* PLL extend configuration for SSC operation. */
          __HAL_RCC_PLL_SSC_DSM_ORDER(RCC_OscInitStruct->PLL.PLLSSCDSMOrder);
          __HAL_RCC_PLL_SSC_INTEGRAL_CHARGE_PUMP(RCC_OscInitStruct->PLL.PLLSSCIntegralChargePumpDiv);
          __HAL_RCC_PLL_SSC_PROPORTIONAL_CHARGE_PUMP(RCC_OscInitStruct->PLL.PLLSSCProportionalChargePumpDiv);
          if (RCC_OscInitStruct->PLL.PLLSSCFastLock == RCC_PLL_SSC_FAST_LOCK_ENABLE)
          {
            __HAL_RCC_PLL_SSC_FAST_LOCK_ENABLE();
          }
          else
          {
             __HAL_RCC_PLL_SSC_FAST_LOCK_DISABLE();
          }
          
          /* Enable the main PLL SSC. */
          __HAL_RCC_PLL_SSC_ENABLE();
        }
        else
        {
          /* Disable the main PLL SSC. */
          __HAL_RCC_PLL_SSC_DISABLE();
          
          /* Configure delta sigma modulation. */
          __HAL_RCC_PLL_DSM_CONFIG(RCC_OscInitStruct->PLL.PLLDSMState);
        }
        
        /* Enable the main PLL. */
        __HAL_RCC_PLL_ENABLE();

        /* Get Start Tick */
        tickstart = HAL_GetTick();

        /* Wait till PLL is ready */
        while (__HAL_RCC_GET_FLAG(RCC_FLAG_PLLRDY)  == RESET)
        {
          if ((HAL_GetTick() - tickstart) > PLL_TIMEOUT_VALUE)
          {
            return HAL_TIMEOUT;
          }
        }
      }
      else
      {
        /* Disable the main PLL. */
        __HAL_RCC_PLL_DISABLE();

        /* Get Start Tick */
        tickstart = HAL_GetTick();

        /* Wait till PLL is disabled */
        while (__HAL_RCC_GET_FLAG(RCC_FLAG_PLLRDY)  != RESET)
        {
          if ((HAL_GetTick() - tickstart) > PLL_TIMEOUT_VALUE)
          {
            return HAL_TIMEOUT;
          }
        }
      }
    }
    else
    {
      /* Check if there is a request to disable the PLL used as System clock source */
      if ((RCC_OscInitStruct->PLL.PLLState) == RCC_PLL_OFF)
      {
        return HAL_ERROR;
      }
      else
      {
        /* Do not return HAL_ERROR if request repeats the current configuration */
        pll_config = RCC->PLLCFGR;
        if ((READ_BIT(pll_config, RCC_PLLCFGR_PLLSRC) != RCC_OscInitStruct->PLL.PLLSource) ||
            (READ_BIT(pll_config, RCC_PLLCFGR_PLLPREDIV) != RCC_OscInitStruct->PLL.PLLPrediv) ||
            ((READ_BIT(pll_config, RCC_PLLCFGR_PLLDIVINT) >> RCC_PLLCFGR_PLLDIVINT_Pos) != RCC_OscInitStruct->PLL.PLLMUL) ||
            (READ_BIT(pll_config, RCC_PLLCFGR_PLLPOSTDIV) != RCC_OscInitStruct->PLL.PLLPostdiv))
        {
          return HAL_ERROR;
        }
      }
    }
  }

  return HAL_OK;
}

/**
  * @brief  Initializes the CPU, AHB and APB buses clocks according to the specified
  *         parameters in the RCC_ClkInitStruct.
  * @param  RCC_ClkInitStruct pointer to an RCC_OscInitTypeDef structure that
  *         contains the configuration information for the RCC peripheral.
  * @param  FLatency: FLASH Latency, this parameter depend on device selected
  *
  * @note   The SystemCoreClock CMSIS variable is used to store System Clock Frequency
  *         and updated by @ref HAL_RCC_GetBUSCLKFreq() function called within this function
  *
  * @note   The HSI is used (enabled by hardware) as system clock source after
  *         start-up from Reset, wake-up from STOP and STANDBY mode, or in case
  *         of failure of the HSE used directly or indirectly as system clock
  *         (if the Clock Security System CSS is enabled).
  *
  * @note   A switch from one clock source to another occurs only if the target
  *         clock source is ready (clock stable after start-up delay or PLL locked).
  *         If a clock source which is not yet ready is selected, the switch will
  *         occur when the clock source will be ready.
  *         You can use @ref HAL_RCC_GetClockConfig() function to know which clock is
  *         currently used as system clock source.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_RCC_ClockConfig(RCC_ClkInitTypeDef  *RCC_ClkInitStruct, uint32_t FLatency)
{
  uint32_t tickstart;
  uint32_t pllfreq;
  uint32_t buspre = 0U;
  FlagStatus pwrclkchanged = RESET;

  /* Check Null pointer */
  if (RCC_ClkInitStruct == NULL)
  {
    return HAL_ERROR;
  }

  /* Check the parameters */
  assert_param(IS_RCC_CLOCKTYPE(RCC_ClkInitStruct->ClockType));
  assert_param(IS_FLASH_LATENCY(FLatency));

  /* To correctly read data from FLASH memory, the number of wait states (LATENCY)
  must be correctly programmed according to the frequency of the CPU clock
    (BUSCLK) and the supply voltage of the device. */

#if defined(FLASH_ACR_LATENCY)
  /* Increasing the CPU frequency */
  if(FLatency > __HAL_FLASH_GET_LATENCY())
  {
    /* Program the new number of wait states to the LATENCY bits in the FLASH_ACR register */
    __HAL_FLASH_SET_LATENCY(FLatency);

    /* Check that the new number of wait states is taken into account to access the Flash
    memory by reading the FLASH_ACR register */
    if(__HAL_FLASH_GET_LATENCY() != FLatency)
    {
      return HAL_ERROR;
    }
  }
#endif /* FLASH_ACR_LATENCY */

  /*--------------------- Flash clock Configuration ---------------------------*/
  if (((RCC_ClkInitStruct->ClockType) & RCC_CLOCKTYPE_FLASHCLK) == RCC_CLOCKTYPE_FLASHCLK)
  {
    if(RCC_ClkInitStruct->FLASHCLKDivider > __HAL_RCC_GET_FLASH_DIV())
    {
      __HAL_RCC_FLASHDIV_CONFIG(RCC_ClkInitStruct->FLASHCLKDivider);
    }
  }
  
  /* Increasing the bus frequency divider */
  /*-------------------------- PCLK4 Configuration ---------------------------*/
  if (((RCC_ClkInitStruct->ClockType) & RCC_CLOCKTYPE_PCLK4) == RCC_CLOCKTYPE_PCLK4)
  {
    if ((((RCC_ClkInitStruct->APB4CLKDivider) - 1U) << RCC_APBDIVR_P4PRE_Pos) > (RCC->APBDIVR & RCC_APBDIVR_P4PRE))
    {
      assert_param(IS_RCC_PCLK(RCC_ClkInitStruct->APB4CLKDivider));
      MODIFY_REG(RCC->APBDIVR, RCC_APBDIVR_P4PRE, (((RCC_ClkInitStruct->APB4CLKDivider) - 1U) << RCC_APBDIVR_P4PRE_Pos));
    }
  }
  /*-------------------------- PCLK3 Configuration ---------------------------*/
  if (((RCC_ClkInitStruct->ClockType) & RCC_CLOCKTYPE_PCLK3) == RCC_CLOCKTYPE_PCLK3)
  {
    if ((((RCC_ClkInitStruct->APB3CLKDivider) - 1U) << RCC_APBDIVR_P3PRE_Pos) > (RCC->APBDIVR & RCC_APBDIVR_P3PRE))
    {
      assert_param(IS_RCC_PCLK(RCC_ClkInitStruct->APB3CLKDivider));
      MODIFY_REG(RCC->APBDIVR, RCC_APBDIVR_P3PRE, (((RCC_ClkInitStruct->APB3CLKDivider) - 1U) << RCC_APBDIVR_P3PRE_Pos));
    }
  }
  /*-------------------------- PCLK2 Configuration ---------------------------*/
  if (((RCC_ClkInitStruct->ClockType) & RCC_CLOCKTYPE_PCLK2) == RCC_CLOCKTYPE_PCLK2)
  {
    if ((((RCC_ClkInitStruct->APB2CLKDivider) - 1U) << RCC_APBDIVR_P2PRE_Pos) > (RCC->APBDIVR & RCC_APBDIVR_P2PRE))
    {
      assert_param(IS_RCC_PCLK(RCC_ClkInitStruct->APB2CLKDivider));
      MODIFY_REG(RCC->APBDIVR, RCC_APBDIVR_P2PRE, (((RCC_ClkInitStruct->APB2CLKDivider) - 1U) << RCC_APBDIVR_P2PRE_Pos));
    }
  }

  /*-------------------------- PCLK1 Configuration ---------------------------*/
  if (((RCC_ClkInitStruct->ClockType) & RCC_CLOCKTYPE_PCLK1) == RCC_CLOCKTYPE_PCLK1)
  {
    if ((((RCC_ClkInitStruct->APB1CLKDivider) - 1U) << RCC_APBDIVR_P1PRE_Pos) > (RCC->APBDIVR & RCC_APBDIVR_P1PRE))
    {
      assert_param(IS_RCC_PCLK(RCC_ClkInitStruct->APB1CLKDivider));
      MODIFY_REG(RCC->APBDIVR, RCC_APBDIVR_P1PRE, (((RCC_ClkInitStruct->APB1CLKDivider) - 1U) << RCC_APBDIVR_P1PRE_Pos));
    }
  }
  
  /*-------------------------- HCLK Configuration --------------------------*/
  if (((RCC_ClkInitStruct->ClockType) & RCC_CLOCKTYPE_HCLK) == RCC_CLOCKTYPE_HCLK)
  {
    if ((((RCC_ClkInitStruct->AHBCLKDivider) - 1U) << RCC_CFGR_HPRE_Pos) > (RCC->CFGR & RCC_CFGR_HPRE))
    {
      assert_param(IS_RCC_HCLK(RCC_ClkInitStruct->AHBCLKDivider));
      MODIFY_REG(RCC->CFGR, RCC_CFGR_HPRE, (((RCC_ClkInitStruct->AHBCLKDivider) - 1U) << RCC_CFGR_HPRE_Pos));
    }
  }
  
  /*-------------------------- BUSCLK Configuration --------------------------*/
  if (((RCC_ClkInitStruct->ClockType) & RCC_CLOCKTYPE_BUSCLK) == RCC_CLOCKTYPE_BUSCLK)
  {
    if ((((RCC_ClkInitStruct->BUSCLKDivider) - 1U) << RCC_CFGR_BUSPRE_Pos) > (RCC->CFGR & RCC_CFGR_BUSPRE))
    {
      assert_param(IS_RCC_BUSCLK(RCC_ClkInitStruct->BUSCLKDivider));
      MODIFY_REG(RCC->CFGR, RCC_CFGR_BUSPRE, (((RCC_ClkInitStruct->BUSCLKDivider) - 1U) << RCC_CFGR_BUSPRE_Pos));
    }
  }
  
  /*------------------------- SYSCLK Configuration ---------------------------*/
  if (((RCC_ClkInitStruct->ClockType) & RCC_CLOCKTYPE_SYSCLK) == RCC_CLOCKTYPE_SYSCLK)
  {
    assert_param(IS_RCC_SYSCLKSOURCE(RCC_ClkInitStruct->SYSCLKSource));

    /* PLL is selected as System Clock Source */
    if (RCC_ClkInitStruct->SYSCLKSource == RCC_SYSCLKSOURCE_PLLCLK)
    {
      /* Check the PLL ready flag */
      if (__HAL_RCC_GET_FLAG(RCC_FLAG_PLLRDY) == RESET)
      {
        return HAL_ERROR;
      }
      /* Undershoot management when selection PLL as SYSCLK source and frequency above 80Mhz */
      /* Compute target PLL output frequency */
      pllfreq = RCC_GetSysClockFreqFromPLLSource();
    }
    else
    {
      /* HSISYS is selected as System Clock Source */
      if (RCC_ClkInitStruct->SYSCLKSource == RCC_SYSCLKSOURCE_HSISYS)
      {
        /* Check the HSI ready flag */
        if(__HAL_RCC_GET_FLAG(RCC_FLAG_HSIRDY) == RESET)
        {
          return HAL_ERROR;
        }
      }
#if defined(RCC_HSE_SUPPORT)
      /* HSE is selected as System Clock Source */
      else if (RCC_ClkInitStruct->SYSCLKSource == RCC_SYSCLKSOURCE_HSE)
      {
        /* Check the HSE ready flag */
        if(__HAL_RCC_GET_FLAG(RCC_FLAG_HSERDY) == RESET)
        {
          return HAL_ERROR;
        }
      }
#endif
      /* Overshoot management when going down from PLL as SYSCLK source and frequency above 80Mhz */
      pllfreq = HAL_RCC_GetSysClockFreq();
    }
    /* The Flash clock cannot exceed 210M Hz */
    if (((RCC_ClkInitStruct->ClockType) & RCC_CLOCKTYPE_FLASHCLK) == RCC_CLOCKTYPE_FLASHCLK)
    {
      if((pllfreq / RCC_ClkInitStruct->FLASHCLKDivider) > FREQ_210MHZ)
      {
        return HAL_ERROR;
      }
    }
    else
    {
      if((pllfreq / __HAL_RCC_GET_FLASH_DIV()) > FREQ_210MHZ)
      {
        return HAL_ERROR;
      }
    }
    
    /* Ensure that the PWR clock is enabled. */
    if (__HAL_RCC_PWR_IS_CLK_DISABLED())
    {
      __HAL_RCC_PWR_CLK_ENABLE();
      pwrclkchanged = SET;
    }
    
    /* Select the corresponding MR voltage mode based on the system clock frequency. */
    if(pllfreq < FREQ_210MHZ)
    {
      HAL_PWREx_SetMrVoltageMode(PWR_MR_VOLTAGE_LOW);
    }
    else if(pllfreq == FREQ_210MHZ)
    {
      HAL_PWREx_SetMrVoltageMode(PWR_MR_VOLTAGE_MEDIUM_LOW);
    }
    else if((pllfreq > FREQ_210MHZ) && (pllfreq < FREQ_420MHZ))
    {
      HAL_PWREx_SetMrVoltageMode(PWR_MR_VOLTAGE_MEDIUM);
    }
    else
    {
      HAL_PWREx_SetMrVoltageMode(PWR_MR_VOLTAGE_HIGH);
    }
    /* Require to disable power clock if necessary */
    if (pwrclkchanged == SET)
    {
      __HAL_RCC_PWR_CLK_DISABLE();
      pwrclkchanged = RESET;
    }
    
    /* Before reducing the HCLK frequency below 80MHz or increasing it above 80MHz, 
    it is necessary to use 2 as an intermediate step for the prescaler */
    if(pllfreq > 80000000U)
    {
      if (READ_BIT(RCC->CFGR, RCC_CFGR_BUSPRE) == 0U)
      {
        MODIFY_REG(RCC->CFGR, RCC_CFGR_BUSPRE, (RCC->CFGR & RCC_CFGR_BUSPRE) + (1U << RCC_CFGR_BUSPRE_Pos));
        buspre = 1U;
      }
    }
    
    __HAL_RCC_SYSCLK_CONFIG(RCC_ClkInitStruct->SYSCLKSource);

    /* Get Start Tick */
    tickstart = HAL_GetTick();

    while (__HAL_RCC_GET_SYSCLK_SOURCE() != (RCC_ClkInitStruct->SYSCLKSource << RCC_CFGR_SWS_Pos))
    {
      if ((HAL_GetTick() - tickstart) > CLOCKSWITCH_TIMEOUT_VALUE)
      {
        return HAL_TIMEOUT;
      }
    }
  }

  /*-------------------------- BUSCLK Configuration --------------------------*/
  if (((RCC_ClkInitStruct->ClockType) & RCC_CLOCKTYPE_BUSCLK) == RCC_CLOCKTYPE_BUSCLK)
  {
    if (((((RCC_ClkInitStruct->BUSCLKDivider) - 1U) << RCC_CFGR_BUSPRE_Pos) < (RCC->CFGR & RCC_CFGR_BUSPRE)) || buspre == 1U)
    {
      assert_param(IS_RCC_BUSCLK(RCC_ClkInitStruct->BUSCLKDivider));
      MODIFY_REG(RCC->CFGR, RCC_CFGR_BUSPRE, (((RCC_ClkInitStruct->BUSCLKDivider) - 1U) << RCC_CFGR_BUSPRE_Pos));
    }
  }

#if defined(FLASH_ACR_LATENCY)
  /* Decreasing the number of wait states because of lower CPU frequency */
  if (FLatency < __HAL_FLASH_GET_LATENCY())
  {
    /* Program the new number of wait states to the LATENCY bits in the FLASH_ACR register */
    __HAL_FLASH_SET_LATENCY(FLatency);

    /* Check that the new number of wait states is taken into account to access the Flash
    memory by polling the FLASH_ACR register */
    tickstart = HAL_GetTick();

    while (__HAL_FLASH_GET_LATENCY() != FLatency)
    {
      if ((HAL_GetTick() - tickstart) > CLOCKSWITCH_TIMEOUT_VALUE)
      {
        return HAL_TIMEOUT;
      }
    }
  }
#endif /* FLASH_ACR_LATENCY */
  /*--------------------- Flash clock Configuration ---------------------------*/
  if (((RCC_ClkInitStruct->ClockType) & RCC_CLOCKTYPE_FLASHCLK) == RCC_CLOCKTYPE_FLASHCLK)
  {
    if (RCC_ClkInitStruct->FLASHCLKDivider < __HAL_RCC_GET_FLASH_DIV())
    {
      __HAL_RCC_FLASHDIV_CONFIG(RCC_ClkInitStruct->FLASHCLKDivider);
    }
  }

  /*-------------------------- HCLK Configuration --------------------------*/
  if (((RCC_ClkInitStruct->ClockType) & RCC_CLOCKTYPE_HCLK) == RCC_CLOCKTYPE_HCLK)
  {
    if ((((RCC_ClkInitStruct->AHBCLKDivider) - 1U) << RCC_CFGR_HPRE_Pos) < (RCC->CFGR & RCC_CFGR_HPRE))
    {
      assert_param(IS_RCC_HCLK(RCC_ClkInitStruct->AHBCLKDivider));
      MODIFY_REG(RCC->CFGR, RCC_CFGR_HPRE, (((RCC_ClkInitStruct->AHBCLKDivider) - 1U) << RCC_CFGR_HPRE_Pos));
    }
  }
  
  /*-------------------------- PCLK4 Configuration ---------------------------*/
  if (((RCC_ClkInitStruct->ClockType) & RCC_CLOCKTYPE_PCLK4) == RCC_CLOCKTYPE_PCLK4)
  {
    if ((((RCC_ClkInitStruct->APB4CLKDivider) - 1U) << RCC_APBDIVR_P4PRE_Pos) < (RCC->APBDIVR & RCC_APBDIVR_P4PRE))
    {
      assert_param(IS_RCC_PCLK(RCC_ClkInitStruct->APB4CLKDivider));
      MODIFY_REG(RCC->APBDIVR, RCC_APBDIVR_P4PRE, (((RCC_ClkInitStruct->APB4CLKDivider) - 1U) << RCC_APBDIVR_P4PRE_Pos));
    }
  }
  /*-------------------------- PCLK3 Configuration ---------------------------*/
  if (((RCC_ClkInitStruct->ClockType) & RCC_CLOCKTYPE_PCLK3) == RCC_CLOCKTYPE_PCLK3)
  {
    if ((((RCC_ClkInitStruct->APB3CLKDivider) - 1U) << RCC_APBDIVR_P3PRE_Pos) < (RCC->APBDIVR & RCC_APBDIVR_P3PRE))
    {
      assert_param(IS_RCC_PCLK(RCC_ClkInitStruct->APB3CLKDivider));
      MODIFY_REG(RCC->APBDIVR, RCC_APBDIVR_P3PRE, (((RCC_ClkInitStruct->APB3CLKDivider) - 1U) << RCC_APBDIVR_P3PRE_Pos));
    }
  }
  /*-------------------------- PCLK2 Configuration ---------------------------*/
  if (((RCC_ClkInitStruct->ClockType) & RCC_CLOCKTYPE_PCLK2) == RCC_CLOCKTYPE_PCLK2)
  {
    if ((((RCC_ClkInitStruct->APB2CLKDivider) - 1U) << RCC_APBDIVR_P2PRE_Pos) < (RCC->APBDIVR & RCC_APBDIVR_P2PRE))
    {
      assert_param(IS_RCC_PCLK(RCC_ClkInitStruct->APB2CLKDivider));
      MODIFY_REG(RCC->APBDIVR, RCC_APBDIVR_P2PRE, (((RCC_ClkInitStruct->APB2CLKDivider) - 1U) << RCC_APBDIVR_P2PRE_Pos));
    }
  }

  /*-------------------------- PCLK1 Configuration ---------------------------*/
  if (((RCC_ClkInitStruct->ClockType) & RCC_CLOCKTYPE_PCLK1) == RCC_CLOCKTYPE_PCLK1)
  {
    if ((((RCC_ClkInitStruct->APB1CLKDivider) - 1U) << RCC_APBDIVR_P1PRE_Pos) < (RCC->APBDIVR & RCC_APBDIVR_P1PRE))
    {
      assert_param(IS_RCC_PCLK(RCC_ClkInitStruct->APB1CLKDivider));
      MODIFY_REG(RCC->APBDIVR, RCC_APBDIVR_P1PRE, (((RCC_ClkInitStruct->APB1CLKDivider) - 1U) << RCC_APBDIVR_P1PRE_Pos));
    }
  }
  
  /* Update the SystemCoreClock global variable */
  SystemCoreClock = HAL_RCC_GetSysClockFreq() / (((RCC->CFGR & RCC_CFGR_BUSPRE) >> RCC_CFGR_BUSPRE_Pos) + 1U);

  /* Configure the source of time base considering new system clocks settings*/
  return HAL_InitTick(uwTickPrio);
}

/**
  * @}
  */

/** @defgroup RCC_Exported_Functions_Group2 Peripheral Control functions
  *  @brief   RCC clocks control functions
  *
  @verbatim
  ===============================================================================
                  ##### Peripheral Control functions #####
  ===============================================================================
    [..]
    This subsection provides a set of functions allowing to control the RCC Clocks
    frequencies.

  @endverbatim
  * @{
  */

/**
  * @brief  Select the clock source to output on MCO pin.
  * @param  RCC_MCOx  specifies the output direction for the clock source.
  *            @arg @ref RCC_MCO1_PA8  Clock source to MCO1 output on PA08.
  *            @arg @ref RCC_MCO1_PF5  Clock source to MCO1 output on PF05.
  *            @arg @ref RCC_MCO2_PC9  Clock source to MCO2 output on PC09.
  * @param  RCC_MCOSource  specifies the clock source to output.
  *          This parameter can be one of the following values:
  *            @arg @ref RCC_MCOSOURCE_NOCLOCK MCO output disabled, no clock on MCO
  *            @arg @ref RCC_MCOSOURCE_SYSCLK  SYSCLK selected as MCO source
  *            @arg @ref RCC_MCOSOURCE_HSI10M  HSI10M clock selected as MCO source
  *            @arg @ref RCC_MCOSOURCE_HSI     HSI clock selected as MCO source
  *            @arg @ref RCC_MCOSOURCE_HSE     HSE clock selected as MCO sourcee
  *            @arg @ref RCC_MCOSOURCE_PLLCLK  main PLL clock selected as MCO source
  *            @arg @ref RCC_MCOSOURCE_LSI     LSI clock selected as MCO source
  *            @arg @ref RCC_MCOSOURCE_LSE     LSE clock selected as MCO source
  *            @arg @ref RCC_MCOSOURCE_BUSCLK  BUSCLK selected as MCO source
  *            @arg @ref RCC_MCOSOURCE_HCLK1   AHB1 clock selected as MCO source
  *            @arg @ref RCC_MCOSOURCE_HCLK2   AHB2 clock selected as MCO source
  *            @arg @ref RCC_MCOSOURCE_PCLK1   APB1 clock selected as MCO source
  *            @arg @ref RCC_MCOSOURCE_PCLK2   APB2 clock selected as MCO source
  *            @arg @ref RCC_MCOSOURCE_PCLK3   APB3 clock selected as MCO source
  *            @arg @ref RCC_MCOSOURCE_PCLK4   APB4 clock selected as MCO source
  *            @arg @ref RCC_MCOSOURCE_HSI48M  HSI48M clock selected as MCO source
  * @note   Depending on devices and packages, some clocks may not be available.
  *         Refer to device datasheet for clocks availability.
  * @param  RCC_MCODiv  specifies the MCO prescaler.
  *          This parameter can be one of the following values:
  *            @arg @ref RCC_MCODIV_1     no division applied to MCO clock
  *            @arg @ref RCC_MCODIV_2     division by 2 applied to MCO clock
  *            @arg @ref RCC_MCODIV_4     division by 4 applied to MCO clock
  *            @arg @ref RCC_MCODIV_8     division by 8 applied to MCO clock
  *            @arg @ref RCC_MCODIV_16    division by 16 applied to MCO clock
  *            @arg @ref RCC_MCODIV_32    division by 32 applied to MCO clock
  *            @arg @ref RCC_MCODIV_64    division by 64 applied to MCO clock
  *            @arg @ref RCC_MCODIV_128   division by 128 applied to MCO clock
  *            @arg @ref RCC_MCODIV_256   division by 256 applied to MCO clock
  *            @arg @ref RCC_MCODIV_512   division by 512 applied to MCO clock
  *            @arg @ref RCC_MCODIV_1024  division by 1024 applied to MCO clock
  * @retval None
  */
void HAL_RCC_MCOConfig(uint32_t RCC_MCOx, uint32_t RCC_MCOSource, uint32_t RCC_MCODiv)
{
  GPIO_InitTypeDef GPIO_InitStruct;
  
  /* Check the parameters */
  assert_param(IS_RCC_MCO(RCC_MCOx));
  assert_param(IS_RCC_MCOSOURCE(RCC_MCOSource));
  assert_param(IS_RCC_MCODIV(RCC_MCODiv));
  
  /* Common MCO configuration */
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  
  switch(RCC_MCOx)
  {
    case RCC_MCO2_PC9 :  /* PC09 */
      __HAL_RCC_GPIOC_CLK_ENABLE();
      GPIO_InitStruct.Pin = GPIO_PIN_9;
      GPIO_InitStruct.Alternate = GPIO_AF0_MCO2;
      HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
      break;
    case RCC_MCO1_PF5 :  /* PF05 */
      __HAL_RCC_GPIOF_CLK_ENABLE();
      GPIO_InitStruct.Pin = GPIO_PIN_5;
      GPIO_InitStruct.Alternate = GPIO_AF0_MCO1;
      HAL_GPIO_Init(GPIOF, &GPIO_InitStruct);
      break;
    case RCC_MCO1_PA8 :  /* PA08 */
    default :
      __HAL_RCC_GPIOA_CLK_ENABLE();
      GPIO_InitStruct.Pin = GPIO_PIN_8;
      GPIO_InitStruct.Alternate = GPIO_AF0_MCO1;
      HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
      break;
  }
  
  if(RCC_MCOx == RCC_MCO2_PC9)
  {
    /* Mask MCO2 and MCO2PRE[3:0] bits then Select MCO2 clock source and pre-scaler */
    MODIFY_REG(RCC->CFGR2, (RCC_CFGR2_MCO2SEL | RCC_CFGR2_MCO2PRE), (RCC_MCOSource | RCC_MCODiv));
  }
  else
  {
    /* Mask MCO1 and MCO1PRE[3:0] bits then Select MCO1 clock source and pre-scaler */
    MODIFY_REG(RCC->CFGR, (RCC_CFGR_MCO1SEL | RCC_CFGR_MCO1PRE), ((RCC_MCOSource | RCC_MCODiv) << RCC_CFGR_MCO1SEL_Pos));
  }
}
#if defined(RCC_HSE_SUPPORT)
/**
  * @brief  Enables the Clock Security System.
  * @note   If a failure is detected on the HSE oscillator clock, this oscillator
  *         is automatically disabled and an interrupt is generated to inform the
  *         software about the failure (Clock Security System Interrupt, CSSI),
  *         allowing the MCU to perform rescue operations. The CSSI is linked to
  *         the Cortex-M52 NMI (Non-Maskable Interrupt) exception vector.
  * @retval None
  */
void HAL_RCC_EnableCSS(void)
{
  SET_BIT(RCC->CR, RCC_CR_CSSON);
}

/**
  * @brief  Disables the Clock Security System.
  * @retval None
  */
void HAL_RCC_DisableCSS(void)
{
  CLEAR_BIT(RCC->CR, RCC_CR_CSSON);
}
#endif
#if defined(RCC_LSE_SUPPORT)
/**
  * @brief  Enable the LSE Clock Security System.
  * @note   If a failure is detected on the LSE oscillator clock, this oscillator
  *         is automatically disabled and an interrupt is generated to inform the
  *         software about the failure (Clock Security System Interrupt, CSSI),
  *         allowing the MCU to perform rescue operations. The CSSI is linked to
  *         the Cortex-M52 NMI (Non-Maskable Interrupt) exception vector.
  * @note   The LSE Clock Security System Detection bit (LSECSSD in BDCR) can only be
  *         cleared by a backup domain reset.
  * @retval None
  */
void HAL_RCC_EnableLSECSS(void)
{
  SET_BIT(RCC->BDCR, RCC_BDCR_LSECSSON) ;
}

/**
  * @brief  Disable the LSE Clock Security System.
  * @note   After LSE failure detection, the software must disable LSECSSON
  * @note   The Clock Security System can only be cleared by reset otherwise.
  * @retval None
  */
void HAL_RCC_DisableLSECSS(void)
{
  CLEAR_BIT(RCC->BDCR, RCC_BDCR_LSECSSON) ;
}
#endif

/**
  * @brief  Returns the SYSCLK frequency
  * @note   The system frequency computed by this function is not the real
  *         frequency in the chip. It is calculated based on the predefined
  *         constant and the selected clock source:
  * @note     If SYSCLK source is HSI, function returns values based on HSI_VALUE(*)
  *           divided by HSIDIV factor(**)
  * @note     If SYSCLK source is HSE, function returns a value based on HSE_VALUE
  * @note     If SYSCLK source is PLL, function returns a value based on HSE_VALUE
  *           or HSI_VALUE(*) multiplied by the PLL factor.
  * @note     (*) HSI_VALUE is a constant defined in py32h859_hal_conf.h file (default value
  *               16 MHz) but the real value may vary depending on the variations
  *               in voltage and temperature.
  * @note     (**) HSE_VALUE is a constant defined in py32h859_hal_conf.h file (default value
  *                24 MHz), user has to ensure that HSE_VALUE is same as the real
  *                frequency of the crystal used. Otherwise, this function may
  *                have wrong result.
  *
  * @note   The result of this function could be not correct when using fractional
  *         value for HSE crystal.
  *
  * @note   This function can be used by the user application to compute the
  *         baud-rate for the communication peripherals or configure other parameters.
  *
  * @note   Each time SYSCLK changes, this function must be called to update the
  *         right SYSCLK value. Otherwise, any configuration based on this function will be incorrect.
  *
  * @retval SYSCLK frequency
  */
uint32_t HAL_RCC_GetSysClockFreq(void)
{
  const uint8_t aDivFactorTable[4] = {1, 2, 4, 8};
  uint32_t pllclk = 0U, pllmul = 0U, pllprediv = 0U, pllpostdiv = 0U, hsidiv = 0U;
  uint32_t sysclockfreq = 0U;
  
  /* Get SYSCLK source -------------------------------------------------------*/
  switch (RCC->CFGR & RCC_CFGR_SWS)
  {
#if defined(RCC_HSE_SUPPORT)
    case RCC_SYSCLKSOURCE_STATUS_HSE:  /* HSE used as system clock */
    {
      sysclockfreq = HSE_VALUE;
      break;
    }
#endif
    case RCC_SYSCLKSOURCE_STATUS_PLLCLK:  /* PLL used as system clock */
    {
      pllprediv = aDivFactorTable[(uint32_t)(RCC->PLLCFGR & RCC_PLLCFGR_PLLPREDIV) >> RCC_PLLCFGR_PLLPREDIV_Pos];
      pllpostdiv = aDivFactorTable[(uint32_t)(RCC->PLLCFGR & RCC_PLLCFGR_PLLPOSTDIV) >> RCC_PLLCFGR_PLLPOSTDIV_Pos];
      pllmul = (READ_BIT(RCC->PLLCFGR, RCC_PLLCFGR_PLLDIVINT) >> RCC_PLLCFGR_PLLDIVINT_Pos);
      if (((RCC->PLLCFGR & RCC_PLLCFGR_PLLSRC) == RCC_PLLSOURCE_HSE))
      {
        /* HSE used as PLL clock source : PLLCLK = (HSE) / PLLPREDIV * PLLMUL / PLLLPOSTDIV */
        pllclk = (uint32_t)(HSE_VALUE / pllprediv * pllmul / pllpostdiv);
      }
      else
      {
        /* HSI used as PLL clock source : PLLCLK = HSI / PLLPREDIV * PLLMUL / PLLLPOSTDIV */
        pllclk = (uint32_t)(HSI_VALUE / pllprediv * pllmul / pllpostdiv);
      }
      sysclockfreq = pllclk;
      break;
    }
    case RCC_SYSCLKSOURCE_STATUS_HSISYS:  /* HSISYS used as system clock source */
    default: /* HSISYS used as system clock */
    {
      hsidiv = (1U << ((READ_BIT(RCC->CR, RCC_CR_HSIDIV)) >> RCC_CR_HSIDIV_Pos));
      sysclockfreq = HSI_VALUE / hsidiv;
      break;
    }
  }
  return sysclockfreq;
}

/**
  * @brief  Returns the BUSCLK frequency
  * @note   Each time BUSCLK changes, this function must be called to update the
  *         right BUSCLK value. Otherwise, any configuration based on this function will be incorrect.
  *
  * @note   The SystemCoreClock CMSIS variable is used to store System Clock Frequency
  *         and updated within this function
  * @retval BUSCLK frequency
  */
uint32_t HAL_RCC_GetBUSCLKFreq(void)
{
  return SystemCoreClock;
}

/**
  * @brief  Returns the HCLK frequency
  * @note   Each time HCLK changes, this function must be called to update the
  *         right HCLK value. Otherwise, any configuration based on this function will be incorrect.
  * @retval HCLK frequency
  */
uint32_t HAL_RCC_GetHCLKFreq(void)
{
  return (HAL_RCC_GetBUSCLKFreq() / (((RCC->CFGR & RCC_CFGR_HPRE) >> RCC_CFGR_HPRE_Pos) + 0x1U));
}

/**
  * @brief  Returns the PCLK1 frequency
  * @note   Each time PCLK1 changes, this function must be called to update the
  *         right PCLK1 value. Otherwise, any configuration based on this function will be incorrect.
  * @retval PCLK1 frequency
  */
uint32_t HAL_RCC_GetPCLK1Freq(void)
{
  /* Get HCLK source and Compute PCLK1 frequency ---------------------------*/
  return (HAL_RCC_GetHCLKFreq() / (((RCC->APBDIVR & RCC_APBDIVR_P1PRE) >> RCC_APBDIVR_P1PRE_Pos) + 0x1U));
}

/**
  * @brief  Returns the PCLK2 frequency
  * @note   Each time PCLK2 changes, this function must be called to update the
  *         right PCLK2 value. Otherwise, any configuration based on this function will be incorrect.
  * @retval PCLK2 frequency
  */
uint32_t HAL_RCC_GetPCLK2Freq(void)
{
  /* Get HCLK source and Compute PCLK2 frequency ---------------------------*/
  return (HAL_RCC_GetHCLKFreq() / (((RCC->APBDIVR & RCC_APBDIVR_P2PRE) >> RCC_APBDIVR_P2PRE_Pos) + 0x1U));
}

/**
  * @brief  Returns the PCLK3 frequency
  * @note   Each time PCLK3 changes, this function must be called to update the
  *         right PCLK3 value. Otherwise, any configuration based on this function will be incorrect.
  * @retval PCLK3 frequency
  */
uint32_t HAL_RCC_GetPCLK3Freq(void)
{
  /* Get HCLK source and Compute PCLK3 frequency ---------------------------*/
  return (HAL_RCC_GetHCLKFreq() / (((RCC->APBDIVR & RCC_APBDIVR_P3PRE) >> RCC_APBDIVR_P3PRE_Pos) + 0x1U));
}

/**
  * @brief  Returns the PCLK4 frequency
  * @note   Each time PCLK4 changes, this function must be called to update the
  *         right PCLK4 value. Otherwise, any configuration based on this function will be incorrect.
  * @retval PCLK4 frequency
  */
uint32_t HAL_RCC_GetPCLK4Freq(void)
{
  /* Get HCLK source and Compute PCLK4 frequency ---------------------------*/
  return (HAL_RCC_GetHCLKFreq() / (((RCC->APBDIVR & RCC_APBDIVR_P4PRE) >> RCC_APBDIVR_P4PRE_Pos) + 0x1U));
}
/**
  * @brief  Configures the RCC_OscInitStruct according to the internal
  * RCC configuration registers.
  * @param  RCC_OscInitStruct pointer to an RCC_OscInitTypeDef structure that
  * will be configured.
  * @retval None
  */
void HAL_RCC_GetOscConfig(RCC_OscInitTypeDef  *RCC_OscInitStruct)
{
  /* Check the parameters */
  assert_param(RCC_OscInitStruct != NULL);

  /* Set all possible values for the Oscillator type parameter ---------------*/
#if defined(RCC_LSE_SUPPORT) && defined(RCC_HSE_SUPPORT)
  RCC_OscInitStruct->OscillatorType = RCC_OSCILLATORTYPE_HSE | RCC_OSCILLATORTYPE_HSI \
                                    | RCC_OSCILLATORTYPE_LSE | RCC_OSCILLATORTYPE_LSI \
                                    | RCC_OSCILLATORTYPE_HSI48;
#elif defined(RCC_HSE_SUPPORT)
  RCC_OscInitStruct->OscillatorType = RCC_OSCILLATORTYPE_HSE | RCC_OSCILLATORTYPE_HSI \
                                    | RCC_OSCILLATORTYPE_LSI | RCC_OSCILLATORTYPE_HSI48;
#elif defined(RCC_LSE_SUPPORT)
  RCC_OscInitStruct->OscillatorType = RCC_OSCILLATORTYPE_HSI | RCC_OSCILLATORTYPE_LSE \
                                    | RCC_OSCILLATORTYPE_LSI | RCC_OSCILLATORTYPE_HSI48;
#else
  RCC_OscInitStruct->OscillatorType = RCC_OSCILLATORTYPE_HSI | RCC_OSCILLATORTYPE_LSI \
                                    | RCC_OSCILLATORTYPE_HSI48;
#endif
#if defined(RCC_HSE_SUPPORT)
  /* Get the HSE configuration -----------------------------------------------*/
  if ((RCC->CR & RCC_CR_HSEBYP) == RCC_CR_HSEBYP)
  {
    RCC_OscInitStruct->HSEState = RCC_HSE_BYPASS;
  }
  else if ((RCC->CR & RCC_CR_HSEON) == RCC_CR_HSEON)
  {
    RCC_OscInitStruct->HSEState = RCC_HSE_ON;
  }
  else
  {
    RCC_OscInitStruct->HSEState = RCC_HSE_OFF;
  }
  RCC_OscInitStruct->HSEFreq = (uint32_t)(RCC->ECSCR & RCC_ECSCR_HSEDRV);
#endif
  /* Get the HSI configuration -----------------------------------------------*/
  if ((RCC->CR & RCC_CR_HSION) == RCC_CR_HSION)
  {
    RCC_OscInitStruct->HSIState = RCC_HSI_ON;
  }
  else
  {
    RCC_OscInitStruct->HSIState = RCC_HSI_OFF;
  }
  RCC_OscInitStruct->HSIDiv = (uint32_t)(RCC->CR & RCC_CR_HSIDIV);
  RCC_OscInitStruct->HSICalibrationValue = READ_BIT(RCC->ICSCR, RCC_ICSCR_HSITRIM) >> RCC_ICSCR_HSITRIM_Pos;
  
  /* Get the HSI48 configuration -----------------------------------------------*/
  if ((RCC->CRRCR & RCC_CRRCR_HSI48ON) == RCC_CRRCR_HSI48ON)
  {
    RCC_OscInitStruct->HSI48State = RCC_HSI48_ON;
  }
  else
  {
    RCC_OscInitStruct->HSI48State = RCC_HSI48_OFF;
  }
  RCC_OscInitStruct->HSI48CalibrationValue = READ_BIT(RCC->CRRCR, RCC_CRRCR_HSI48TRIM) >> RCC_CRRCR_HSI48TRIM_Pos;
  RCC_OscInitStruct->HSI48TemperatureCoefficient = (uint32_t)(RCC->CRRCR & RCC_CRRCR_HSI48TCSEL);
#if defined(RCC_LSE_SUPPORT)
  /* Get the LSE configuration -----------------------------------------------*/
  if ((RCC->BDCR & RCC_BDCR_LSEBYP) == RCC_BDCR_LSEBYP)
  {
    RCC_OscInitStruct->LSEState = RCC_LSE_BYPASS;
  }
  else if ((RCC->BDCR & RCC_BDCR_LSEEN) == RCC_LSE_ON)
  {
    RCC_OscInitStruct->LSEState = RCC_LSE_ON;
  }
  else
  {
    RCC_OscInitStruct->LSEState = RCC_LSE_OFF;
  }
  RCC_OscInitStruct->LSEDriver = (uint32_t)(RCC->BDCR & RCC_BDCR_LSEDRV);
#endif
  /* Get the LSI configuration -----------------------------------------------*/
  if ((RCC->BDCR & RCC_BDCR_LSION) == RCC_BDCR_LSION)
  {
    RCC_OscInitStruct->LSIState = RCC_LSI_ON;
  }
  else
  {
    RCC_OscInitStruct->LSIState = RCC_LSI_OFF;
  }
  
  /* Get the PLL configuration -----------------------------------------------*/
  if ((RCC->CR & RCC_CR_PLLON) == RCC_CR_PLLON)
  {
    RCC_OscInitStruct->PLL.PLLState = RCC_PLL_ON;
  }
  else
  {
    RCC_OscInitStruct->PLL.PLLState = RCC_PLL_OFF;
  }
  RCC_OscInitStruct->PLL.PLLSource = (uint32_t)(RCC->PLLCFGR & RCC_PLLCFGR_PLLSRC);
  RCC_OscInitStruct->PLL.PLLMUL = (uint32_t)(((RCC->PLLCFGR & RCC_PLLCFGR_PLLDIVINT) >> RCC_PLLCFGR_PLLDIVINT_Pos));
  RCC_OscInitStruct->PLL.PLLPrediv = (uint32_t)(RCC->PLLCFGR & RCC_PLLCFGR_PLLPREDIV);
  RCC_OscInitStruct->PLL.PLLPostdiv = (uint32_t)(RCC->PLLCFGR & RCC_PLLCFGR_PLLPOSTDIV);
  if ((RCC->PLLCR2 & RCC_PLLCR2_DSMBYP) == RCC_PLLCR2_DSMBYP)
  {
    RCC_OscInitStruct->PLL.PLLDSMState = RCC_PLL_DSM_BYPASS;
  }
  else
  {
    RCC_OscInitStruct->PLL.PLLDSMState = RCC_PLL_DSM_ON;
  }
  if ((RCC->PLLCR1 & RCC_PLLCR1_SSCEN) == RCC_PLLCR1_SSCEN)
  {
    RCC_OscInitStruct->PLL.PLLSSCState = RCC_PLL_SSC_ON;
  }
  else
  {
    RCC_OscInitStruct->PLL.PLLSSCState = RCC_PLL_SSC_OFF;
  }
  RCC_OscInitStruct->PLL.PLLSSCModulationDepth           = (uint32_t)(RCC->PLLCR1 & RCC_PLLCR1_SSCSTEP) >> RCC_PLLCR1_SSCSTEP_Pos;
  RCC_OscInitStruct->PLL.PLLSSCPeriod                    = (uint32_t)(RCC->PLLCR2 & RCC_PLLCR2_SSCPERIOD) >> RCC_PLLCR2_SSCPERIOD_Pos;
  RCC_OscInitStruct->PLL.PLLSSCDivFraction               = (uint32_t)(RCC->PLLCR3 & RCC_PLLCR3_DIVFRA) >> RCC_PLLCR3_DIVFRA_Pos;
  RCC_OscInitStruct->PLL.PLLSSCDSMOrder                  = (uint32_t)(RCC->PLLCR1 & RCC_PLLCR1_PLLOP_0);
  RCC_OscInitStruct->PLL.PLLSSCIntegralChargePumpDiv     = (uint32_t)(RCC->PLLCR1 & (RCC_PLLCR1_PLLOP_3 | RCC_PLLCR1_PLLOP_2));
  RCC_OscInitStruct->PLL.PLLSSCProportionalChargePumpDiv = (uint32_t)(RCC->PLLCR1 & RCC_PLLCR1_PLLOP_4);
  RCC_OscInitStruct->PLL.PLLSSCFastLock                  = (uint32_t)(RCC->PLLCR1 & RCC_PLLCR1_PLLOP_1);
}

/**
  * @brief  Get the RCC_ClkInitStruct according to the internal
  *         RCC configuration registers.
  * @param  RCC_ClkInitStruct pointer to an RCC_ClkInitTypeDef structure that
  *         contains the current clock configuration.
  * @param  pFLatency Pointer on the Flash Latency.
  * @retval None
  */
void HAL_RCC_GetClockConfig(RCC_ClkInitTypeDef  *RCC_ClkInitStruct, uint32_t *pFLatency)
{
  /* Check the parameters */
  assert_param(RCC_ClkInitStruct != NULL);
  assert_param(pFLatency != NULL);

  /* Set all possible values for the Clock type parameter --------------------*/
  RCC_ClkInitStruct->ClockType = RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_BUSCLK | RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2 | RCC_CLOCKTYPE_PCLK3 | RCC_CLOCKTYPE_PCLK4;

  /* Get the SYSCLK configuration --------------------------------------------*/
  RCC_ClkInitStruct->SYSCLKSource = (uint32_t)(RCC->CFGR & RCC_CFGR_SW);

  /* Get the BUSCLK configuration ----------------------------------------------*/
  RCC_ClkInitStruct->BUSCLKDivider = (uint32_t)(((RCC->CFGR & RCC_CFGR_BUSPRE) >> RCC_CFGR_BUSPRE_Pos) + 1U);
  
  /* Get the HCLK configuration ----------------------------------------------*/
  RCC_ClkInitStruct->AHBCLKDivider = (uint32_t)(((RCC->CFGR & RCC_CFGR_HPRE) >> RCC_CFGR_HPRE_Pos) + 1U);

  /* Get the APB1 configuration ----------------------------------------------*/
  RCC_ClkInitStruct->APB1CLKDivider = (uint32_t)(((RCC->APBDIVR & RCC_APBDIVR_P1PRE) >> RCC_APBDIVR_P1PRE_Pos) + 1U);

  /* Get the APB2 configuration ----------------------------------------------*/
  RCC_ClkInitStruct->APB2CLKDivider = (uint32_t)(((RCC->APBDIVR & RCC_APBDIVR_P2PRE) >> RCC_APBDIVR_P2PRE_Pos) + 1U);
  
  /* Get the APB3 configuration ----------------------------------------------*/
  RCC_ClkInitStruct->APB3CLKDivider = (uint32_t)(((RCC->APBDIVR & RCC_APBDIVR_P3PRE) >> RCC_APBDIVR_P3PRE_Pos) + 1U);
  
  /* Get the APB4 configuration ----------------------------------------------*/
  RCC_ClkInitStruct->APB4CLKDivider = (uint32_t)(((RCC->APBDIVR & RCC_APBDIVR_P4PRE) >> RCC_APBDIVR_P4PRE_Pos) + 1U);
  
#if   defined(FLASH_ACR_LATENCY)
  /* Get the Flash Wait State (Latency) configuration ------------------------*/
  *pFLatency = (uint32_t)(FLASH->ACR & FLASH_ACR_LATENCY);
#else
  /* For VALUE lines devices, only LATENCY_0 can be set*/
  *pFLatency = (uint32_t)FLASH_LATENCY_0;
#endif
}

/**
  * @brief This function handles the RCC CSS interrupt request.
  * @note This API should be called under the NMI_Handler().
  * @retval None
  */
void HAL_RCC_NMI_IRQHandler(void)
{
#if defined(RCC_HSE_SUPPORT) 
  /* Check RCC CSSF flag  */
  if (__HAL_RCC_GET_IT(RCC_IT_CSS))
  {
    /* RCC Clock Security System interrupt user callback */
    HAL_RCC_CSSCallback();

    /* Clear RCC CSS pending bit */
    __HAL_RCC_CLEAR_IT(RCC_IT_CSS);
  }
#endif
#if defined(RCC_LSE_SUPPORT)
  /* Check RCC LSECSSF flag  */
  if (__HAL_RCC_GET_IT(RCC_IT_LSECSS))
  {
    /* RCC Clock Security System interrupt user callback */
    HAL_RCC_LSECSSCallback();

    /* Clear RCC LSECSS pending bit */
    __HAL_RCC_CLEAR_IT(RCC_IT_LSECSS);
  }
#endif
}

#if defined(RCC_HSE_SUPPORT) 
/**
  * @brief  RCC Clock Security System interrupt callback
  * @retval none
  */
__weak void HAL_RCC_CSSCallback(void)
{
  /* NOTE : This function Should not be modified, when the callback is needed,
    the HAL_RCC_CSSCallback could be implemented in the user file
    */
}
#endif

#if defined(RCC_LSE_SUPPORT)
/**
  * @brief  RCC LSE Clock Security System interrupt callback.
  * @retval none
  */
__weak void HAL_RCC_LSECSSCallback(void)
{
  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_RCC_LSECSSCallback should be implemented in the user file
   */
}
#endif
/* Private function prototypes -----------------------------------------------*/
/** @addtogroup RCC_Private_Functions
  * @{
  */

/**
  * @brief  Compute SYSCLK frequency based on PLL SYSCLK source.
  * @retval SYSCLK frequency
  */
static uint32_t RCC_GetSysClockFreqFromPLLSource(void)
{
  const uint8_t aDivFactorTable[4] = {1, 2, 4, 8};

  uint32_t pllsource = 0U, pllmul = 0U, pllprediv = 0U, pllpostdiv = 0U, sysclockfreq = 0U;
  
  /* SYSCLK = (HSE_VALUE, or HSI_VALUE) / PLLPREDIV * PLLMUL / PLLLPOSTDIV */
  pllsource = READ_BIT(RCC->PLLCFGR, RCC_PLLCFGR_PLLSRC);
  pllprediv = aDivFactorTable[(uint32_t)(RCC->PLLCFGR & RCC_PLLCFGR_PLLPREDIV) >> RCC_PLLCFGR_PLLPREDIV_Pos];
  pllpostdiv = aDivFactorTable[(uint32_t)(RCC->PLLCFGR & RCC_PLLCFGR_PLLPOSTDIV) >> RCC_PLLCFGR_PLLPOSTDIV_Pos];
  pllmul = (READ_BIT(RCC->PLLCFGR, RCC_PLLCFGR_PLLDIVINT) >> RCC_PLLCFGR_PLLDIVINT_Pos);

  switch (pllsource)
  {
  case RCC_PLLSOURCE_HSE:  /* HSE used as PLL clock source */
    sysclockfreq = HSE_VALUE / pllprediv * pllmul / pllpostdiv;
    break;
  
  case RCC_PLLSOURCE_HSI:  /* HSI used as PLL clock source */
  default:
    sysclockfreq = HSI_VALUE / pllprediv * pllmul / pllpostdiv;
    break;
  }

  return sysclockfreq;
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

#endif /* HAL_RCC_MODULE_ENABLED */
/**
  * @}
  */

/**
  * @}
  */

/************************ (C) COPYRIGHT Puya *****END OF FILE******************/
