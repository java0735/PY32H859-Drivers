/**************************************************************************//**
 * @file    system_py32h859.c
 * @author  MCU Application Team
 * @brief   CMSIS Device System Source File for PY32H859xx Device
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
#include "py32h8xx.h"
#include "partition_py32h859xx.h"  /* Trustzone-M core secure attributes */
#include <math.h>
/** @addtogroup STM32U5xx_System_Private_TypesDefinitions
  * @{
  */

/**
  * @}
  */
/*----------------------------------------------------------------------------
  Exception / Interrupt Vector table
 *----------------------------------------------------------------------------*/
extern const VECTOR_TABLE_Type __VECTOR_TABLE[];


/*----------------------------------------------------------------------------
  System Core Clock Variable
 *----------------------------------------------------------------------------*/
uint32_t SystemCoreClock = HSI_VALUE;

/**
   * @brief  Update SystemCoreClock variable according to Clock Register Values.
  *         The SystemCoreClock variable contains the core clock (BUSCLK), it can
  *         be used by the user application to setup the SysTick timer or configure
  *         other parameters.
  *           
  * @note   Each time the core clock (BUSCLK) changes, this function must be called
  *         to update SystemCoreClock variable value. Otherwise, any configuration
  *         based on this variable will be incorrect.         
  *     
  * @note   - The system frequency computed by this function is not the real 
  *           frequency in the chip. It is calculated based on the predefined 
  *           constant and the selected clock source:
  *             
  *           - If SYSCLK source is HSISYS, SystemCoreClock will contain the HSI_VALUE(*)
  *                                              
  *           - If SYSCLK source is HSE, SystemCoreClock will contain the HSE_VALUE(**)
  *                          
  *           - If SYSCLK source is PLL, SystemCoreClock will contain the HSE_VALUE(**) 
  *             or HSI_VALUE(*) multiplied/divided by the PLL factors.
  *         
  *         (*) HSI_VALUE is a constant defined in py32h859_hal_conf.h file (default value
  *             16 MHz) but the real value may vary depending on the variations
  *             in voltage and temperature.   
  *    
  *         (**) HSE_VALUE is a constant defined in py32h859_hal_conf.h file (its value
  *              depends on the application requirements), user has to ensure that HSE_VALUE
  *              is same as the real frequency of the crystal used. Otherwise, this function
  *              may have wrong result.
  *                
  *         - The result of this function could be not correct when using fractional
  *           value for HSE crystal.
  *     
  * @param  None
  * @retval None
  */
void SystemCoreClockUpdate(void)
{
//  const uint8_t aDivFactorTable[4] = {1, 2, 4, 8};
//  
//  uint32_t pllclk = 0U, pllmul = 0U, pllprediv = 0U, pllpostdiv = 0U, hsidiv = 0U, buspre = 0U;
  
  /* Get SYSCLK source -------------------------------------------------------*/
//  switch (RCC->CFGR & RCC_CFGR_SWS)
//  {
//    case 0x00:  /* HSISYS used as system clock source */
//    {
//      hsidiv = (1U << ((READ_BIT(RCC->CR, RCC_CR_HSIDIV)) >> RCC_CR_HSIDIV_Pos));
//      SystemCoreClock = HSI_VALUE / hsidiv;
//      break;
//    }
//    
//    case 0x01:  /* HSE used as system clock */
//    {
//      SystemCoreClock = HSE_VALUE;
//      break;
//    }
//    
//    case 0x02:  /* PLL used as system clock */
//    {
//      pllprediv = aDivFactorTable[(uint32_t)(RCC->PLLCFGR & RCC_PLLCFGR_PLLPREDIV) >> RCC_PLLCFGR_PLLPREDIV_Pos];
//      pllpostdiv = aDivFactorTable[(uint32_t)(RCC->PLLCFGR & RCC_PLLCFGR_PLLPOSTDIV) >> RCC_PLLCFGR_PLLPOSTDIV_Pos];
//      pllmul = (READ_BIT(RCC->PLLCFGR, RCC_PLLCFGR_PLLDIVINT) >> RCC_PLLCFGR_PLLDIVINT_Pos);
//      if (((RCC->PLLCFGR & RCC_PLLCFGR_PLLSRC) == 0x00000000U))
//      {
//        /* HSI used as PLL clock source : PLLCLK = HSI / PLLPREDIV * PLLMUL / PLLLPOSTDIV */
//        pllclk = (uint32_t)(HSI_VALUE / pllprediv * pllmul / pllpostdiv);
//      }
//      else
//      {
//        /* HSE used as PLL clock source : PLLCLK = HSE / PLLPREDIV * PLLMUL / PLLLPOSTDIV */
//        pllclk = (uint32_t)(HSE_VALUE / pllprediv * pllmul / pllpostdiv);
//      }
//      SystemCoreClock = pllclk;
//      break;
//    }
//    
//    default:
//    {      
//      break;
//    } 
//  }

    /* Get BUSCLK prescaler */
//    buspre = ((RCC->CFGR & RCC_CFGR_BUSPRE) >> RCC_CFGR_BUSPRE_Pos) + 1U;
//    SystemCoreClock /= buspre;
}

/*----------------------------------------------------------------------------
  System initialization function
 *----------------------------------------------------------------------------*/
void SystemInit (void)
{

#if defined (__VTOR_PRESENT) && (__VTOR_PRESENT == 1U)
  SCB->VTOR = (uint32_t)(&__VECTOR_TABLE[0]);
#endif

  /* Set CPDLPSTATE.RLPSTATE to 0
     Set CPDLPSTATE.ELPSTATE to 0, to stop the processor from trying to switch the EPU into retention state.
     Set CPDLPSTATE.CLPSTATE to 0, so PDCORE will not enter low-power state. */
  PWRMODCTL->CPDLPSTATE &= ~(PWRMODCTL_CPDLPSTATE_RLPSTATE_Msk |
                             PWRMODCTL_CPDLPSTATE_ELPSTATE_Msk |
                             PWRMODCTL_CPDLPSTATE_CLPSTATE_Msk  );

#if (defined (__FPU_USED) && (__FPU_USED == 1U)) || \
    (defined (__ARM_FEATURE_MVE) && (__ARM_FEATURE_MVE > 0U))
  SCB->CPACR |= ((3U << 10U*2U) |           /* enable CP10 Full Access */
                 (3U << 11U*2U)  );         /* enable CP11 Full Access */

  /* Favor best FP/MVE performance by default, avoid EPU switch-ON delays */
  /* PDEPU ON, Clock OFF */
  PWRMODCTL->CPDLPSTATE |= 0x1 << PWRMODCTL_CPDLPSTATE_ELPSTATE_Pos;
#endif

#ifdef UNALIGNED_SUPPORT_DISABLE
  SCB->CCR |= SCB_CCR_UNALIGN_TRP_Msk;
#endif

  /* Enable Loop and branch info cache */
  SCB->CCR |= SCB_CCR_LOB_Msk;

  /* Enable Branch Prediction */
  SCB->CCR |= SCB_CCR_BP_Msk;

  __DSB();
  __ISB();

#if defined (__ARM_FEATURE_CMSE) && (__ARM_FEATURE_CMSE == 3U)
  TZ_SAU_Setup();
#endif

  SystemCoreClock = HSI_VALUE;
  
//  RCC->CFGR    = RCC->CFGR;
//  RCC->CFGR2   = RCC->CFGR2;
//  RCC->CFGR3   = RCC->CFGR3;
//  RCC->APBDIVR = RCC->APBDIVR;
}
