/**
  ******************************************************************************
  * @file    main.c
  * @author  MCU Application Team
  * @brief   Main program body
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
#include "main.h"

/* Private define ------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private user code ---------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
//static void APP_SystemClockConfig(void);

/**
  * @brief  Main program.
  * @retval int
  */
int main(void)
{
  /* Reset of all peripherals, Initializes the Systick. */
  HAL_Init();
  RCCCORE->AHBENCR1 = 0XFFFFFFFF;
  /* Configure system clock */
//  APP_SystemClockConfig(); 

  /* Initialize LED */
//  BSP_LED_Init(LED_GREEN);

//  /* Initialize button */
//  BSP_PB_Init(BUTTON_KEY,BUTTON_MODE_GPIO);

  /* Initialize debug UART (used for printf) */
//  BSP_UART_Config();

//  /* Wait for button press */
//  while(BSP_PB_GetState(BUTTON_KEY) == 0);

//  /* Print debugging information */
//  printf("print test");
  
  /* Infinite loop */
  while (1)
  {
    /* LED blinking */
//    BSP_LED_Toggle(LED_GREEN);
    HAL_Delay(500);
  }
}

/**
  * @brief  System Clock Configuration
  * @param  None
  * @retval None
  */
//static void APP_SystemClockConfig(void)
//{
//  RCC_OscInitTypeDef  OscInitstruct = {0};
//  RCC_ClkInitTypeDef  ClkInitstruct = {0};
//  
//  OscInitstruct.OscillatorType            = RCC_OSCILLATORTYPE_HSE | RCC_OSCILLATORTYPE_HSI | RCC_OSCILLATORTYPE_LSE | \
//                                            RCC_OSCILLATORTYPE_LSI | RCC_OSCILLATORTYPE_HSI48;
//  OscInitstruct.HSIState                  = RCC_HSI_ON;                            /* Enable HSI */
//  OscInitstruct.HSIDiv                    = RCC_HSI_DIV1;
//  OscInitstruct.HSICalibrationValue       = RCC_HSICALIBRATION_DEFAULT;
//  OscInitstruct.HSEState                  = RCC_HSE_OFF;                           /* Close HSE */
//  /* OscInitstruct.HSEFreq                = RCC_HSE_16_24MHz; */                   /* Choose HSE frequency of 16-24MHz */
//  OscInitstruct.HSI48State                = RCC_HSI48_OFF;                         /* Close HSI48M */
//  /* OscInitstruct.HSI48CalibrationValue  = RCC_HSI48CALIBRATION_DEFAULT; */
//  OscInitstruct.LSEState                  = RCC_LSE_OFF;                           /* Close LSE */
//  /* OscInitstruct.LSEDriver              = RCC_LSEDRIVE_HIGH; */                  /* Drive capability level: high */
//  OscInitstruct.LSIState                  = RCC_LSI_OFF;                           /* Close LSI */
//  OscInitstruct.PLL.PLLState              = RCC_PLL_OFF;                           /* Close PLL */
//  /* OscInitstruct.PLL.PLLSource          = RCC_PLLSOURCE_HSI;    */               /* PLL clock source selection HSI */
//  /* OscInitstruct.PLL.PLLPrediv          = RCC_PLL_PREDIV_DIV1;  */               /* PLL clock Prediv factor */
//  /* OscInitstruct.PLL.PLLMUL             = 12;                   */               /* PLL clock source 12-fold frequency */
//  /* OscInitstruct.PLL.PLLPostdiv         = RCC_PLL_POSTDIV_DIV1; */               /* PLL clock Postdiv factor */
//  OscInitstruct.PLL.PLLDSMState           = RCC_PLL_DSM_BYPASS;
//  OscInitstruct.PLL.PLLSSCState           = RCC_PLL_SSC_OFF;
//  /* OscInitstruct.PLL.PLLSSCModulationDepth           = 0;                                         */
//  /* OscInitstruct.PLL.PLLSSCPeriod                    = 1;                                         */
//  /* OscInitstruct.PLL.PLLSSCDivFraction               = 0;                                         */
//  /* OscInitstruct.PLL.PLLSSCDSMOrder                  = RCC_PLL_SSC_DSM_ORDER_2ND;                 */
//  /* OscInitstruct.PLL.PLLSSCIntegralChargePumpDiv     = RCC_PLL_INTEGRAL_CHARGE_PUMP_LI_DIV1;      */
//  /* OscInitstruct.PLL.PLLSSCProportionalChargePumpDiv = RCC_PLL_PROPORTIONAL_CHARGE_PUMP_LP_DIV4;  */
//  /* OscInitstruct.PLL.PLLSSCFastLock                  = RCC_PLL_SSC_FAST_LOCK_DISABLE;             */
//  
//  /* Configure oscillator */
//  if(HAL_RCC_OscConfig(&OscInitstruct) != HAL_OK)
//  {
//    APP_ErrorHandler();
//  }
//  
//  ClkInitstruct.ClockType       = RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_BUSCLK | RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_PCLK1 | \
//                                  RCC_CLOCKTYPE_PCLK2 | RCC_CLOCKTYPE_PCLK3 | RCC_CLOCKTYPE_PCLK4 | RCC_CLOCKTYPE_FLASHCLK;
//  ClkInitstruct.SYSCLKSource    = RCC_SYSCLKSOURCE_HSISYS;    /* System clock selection HSISYS */
//  ClkInitstruct.BUSCLKDivider   = 1;                          /* BUS clock 1 division */
//  ClkInitstruct.FLASHCLKDivider = 1;                          /* FLASH clock 1 division */
//  ClkInitstruct.AHBCLKDivider   = 2;                          /* AHB clock 2 division */
//  /* PCLK1, PCLK2, PCLK3, and PCLK4 are only compatible with even frequency division ratios and a frequency division ratio of 1. */
//  ClkInitstruct.APB1CLKDivider  = 1;                          /* APB1 clock 1 division */
//  ClkInitstruct.APB2CLKDivider  = 1;                          /* APB2 clock 1 division */
//  ClkInitstruct.APB3CLKDivider  = 1;                          /* APB3 clock 1 division */
//  ClkInitstruct.APB4CLKDivider  = 1;                          /* APB4 clock 1 division */
//  /* Configure Clock */
//  if(HAL_RCC_ClockConfig(&ClkInitstruct, FLASH_LATENCY_0) != HAL_OK)
//  {
//    APP_ErrorHandler();
//  }
//}

/**
  * @brief  This function is executed in case of error occurrence.
  * @param  None
  * @retval None
  */
void APP_ErrorHandler(void)
{
  /* Infinite loop */
  while (1)
  {
  }
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* User can add his own implementation to report the file name and line number,
     for example: printf("Wrong parameters value: file %s on line %d\r\n", file, line)  */
  /* Infinite loop */
  UNUSED(file);
  UNUSED(line);
  while (1)
  {
  }
}
#endif /* USE_FULL_ASSERT */

/************************ (C) COPYRIGHT Puya *****END OF FILE******************/
