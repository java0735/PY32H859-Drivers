/**
  ******************************************************************************
  * @file    py32h859_hal_gpio_ex.h
  * @author  MCU Application Team
  * @brief   Header file of GPIO HAL Extended module.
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __PY32H859_HAL_GPIO_EX_H
#define __PY32H859_HAL_GPIO_EX_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "py32h859_hal_def.h"

/** @addtogroup PY32H859_HAL_Driver
  * @{
  */

/** @defgroup GPIOEx GPIOEx
  * @brief GPIO Extended HAL module driver
  * @{
  */

/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
/** @defgroup GPIOEx_Exported_Constants GPIOEx Exported Constants
  * @{
  */

/** @defgroup GPIOEx_Alternate_function_selection GPIOEx Alternate function selection
  * @{
  */

/*------------------------- PY32H859 ------------------------*/
/**
  * @brief   AF 0 selection
  */
#define GPIO_AF0_MCO1          ((uint8_t)0x00)  /*!< MCO1 Alternate Function mapping */
#define GPIO_AF0_MCO2          ((uint8_t)0x00)  /*!< MCO2 Alternate Function mapping */
#define GPIO_AF0_SWJ           ((uint8_t)0x00)  /*!< SWJ (SWD/JTAG) Alternate Function mapping */
#define GPIO_AF0_TRACE         ((uint8_t)0x00)  /*!< TRACE Alternate Function mapping */
#define GPIO_AF0_RTC           ((uint8_t)0x00)  /*!< RTC Alternate Function mapping */

/**
* @brief   AF 1 selection
*/
#define GPIO_AF1_TIM1          ((uint8_t)0x01)  /*!< TIM1 Alternate Function mapping */
#define GPIO_AF1_TIM2          ((uint8_t)0x01)  /*!< TIM2 Alternate Function mapping */
#define GPIO_AF1_TIM5          ((uint8_t)0x01)  /*!< TIM5 Alternate Function mapping */
#define GPIO_AF1_TIM10         ((uint8_t)0x01)  /*!< TIM10 Alternate Function mapping */
#define GPIO_AF1_TIM11         ((uint8_t)0x01)  /*!< TIM11 Alternate Function mapping */
#define GPIO_AF1_TIM14         ((uint8_t)0x01)  /*!< TIM14 Alternate Function mapping */
#define GPIO_AF1_LPTIM1        ((uint8_t)0x01)  /*!< LPTIM1 Alternate Function mapping */
#define GPIO_AF1_LPTIM2        ((uint8_t)0x01)  /*!< LPTIM2 Alternate Function mapping */
#define GPIO_AF1_RTC           ((uint8_t)0x01)  /*!< RTC Alternate Function mapping */
#define GPIO_AF1_UART4         ((uint8_t)0x01)  /*!< UART4 Alternate Function mapping */
#define GPIO_AF1_DAO           ((uint8_t)0x01)  /*!< DAO Alternate Function mapping */
#define GPIO_AF1_DC            ((uint8_t)0x01)  /*!< DC Alternate Function mapping */
#define GPIO_AF1_FSMC          ((uint8_t)0x01)  /*!< FSMC Alternate Function mapping */
#define GPIO_AF1_OSPI          ((uint8_t)0x01)  /*!< OSPI Alternate Function mapping */
#define GPIO_AF1_DCMI          ((uint8_t)0x01)  /*!< DCMI Alternate Function mapping */
#define GPIO_AF1_I3CM          ((uint8_t)0x01)  /*!< I3CM Alternate Function mapping */
#define GPIO_AF1_I3CS          ((uint8_t)0x01)  /*!< I3CS Alternate Function mapping */
#define GPIO_AF1_DAI           ((uint8_t)0x01)  /*!< DAI Alternate Function mapping */
#define GPIO_AF1_I2C2          ((uint8_t)0x01)  /*!< I2C2 Alternate Function mapping */
#define GPIO_AF1_I2C3          ((uint8_t)0x01)  /*!< I2C3 Alternate Function mapping */

/**
* @brief   AF 2 selection
*/
#define GPIO_AF2_TIM1          ((uint8_t)0x02)  /*!< TIM1 Alternate Function mapping */
#define GPIO_AF2_TIM2          ((uint8_t)0x02)  /*!< TIM2 Alternate Function mapping */
#define GPIO_AF2_TIM3          ((uint8_t)0x02)  /*!< TIM3 Alternate Function mapping */
#define GPIO_AF2_TIM4          ((uint8_t)0x02)  /*!< TIM4 Alternate Function mapping */
#define GPIO_AF2_TIM5          ((uint8_t)0x02)  /*!< TIM5 Alternate Function mapping */
#define GPIO_AF2_TIM8          ((uint8_t)0x02)  /*!< TIM8 Alternate Function mapping */
#define GPIO_AF2_TIM9          ((uint8_t)0x02)  /*!< TIM9 Alternate Function mapping */
#define GPIO_AF2_LPTIM2        ((uint8_t)0x02)  /*!< LPTIM2 Alternate Function mapping */
#define GPIO_AF2_I3CS          ((uint8_t)0x02)  /*!< I3CS Alternate Function mapping */
#define GPIO_AF2_I2C1          ((uint8_t)0x02)  /*!< I2C1 Alternate Function mapping */
#define GPIO_AF2_I2C2          ((uint8_t)0x02)  /*!< I2C2 Alternate Function mapping */
#define GPIO_AF2_I2C3          ((uint8_t)0x02)  /*!< I2C3 Alternate Function mapping */
#define GPIO_AF2_USART4        ((uint8_t)0x02)  /*!< USART4 Alternate Function mapping */
#define GPIO_AF2_I2S2          ((uint8_t)0x02)  /*!< I2S2 Alternate Function mapping */
#define GPIO_AF2_DAO           ((uint8_t)0x02)  /*!< DAO Alternate Function mapping */
#define GPIO_AF2_DAI           ((uint8_t)0x02)  /*!< DAI Alternate Function mapping */
#define GPIO_AF2_UART3         ((uint8_t)0x02)  /*!< UART3 Alternate Function mapping */
#define GPIO_AF2_UART4         ((uint8_t)0x02)  /*!< UART4 Alternate Function mapping */

/**
* @brief   AF 3 selection
*/
#define GPIO_AF3_TIM4          ((uint8_t)0x03)  /*!< TIM4 Alternate Function mapping */
#define GPIO_AF3_TIM5          ((uint8_t)0x03)  /*!< TIM5 Alternate Function mapping */
#define GPIO_AF3_TIM8          ((uint8_t)0x03)  /*!< TIM8 Alternate Function mapping */
#define GPIO_AF3_TIM9          ((uint8_t)0x03)  /*!< TIM9 Alternate Function mapping */
#define GPIO_AF3_TIM10         ((uint8_t)0x03)  /*!< TIM10 Alternate Function mapping */
#define GPIO_AF3_TIM11         ((uint8_t)0x03)  /*!< TIM11 Alternate Function mapping */
#define GPIO_AF3_TIM12         ((uint8_t)0x03)  /*!< TIM12 Alternate Function mapping */
#define GPIO_AF3_TIM14         ((uint8_t)0x03)  /*!< TIM14 Alternate Function mapping */
#define GPIO_AF3_LPTIM1        ((uint8_t)0x03)  /*!< LPTIM1 Alternate Function mapping */
#define GPIO_AF3_LPTIM2        ((uint8_t)0x03)  /*!< LPTIM2 Alternate Function mapping */
#define GPIO_AF3_DCMI          ((uint8_t)0x03)  /*!< DCMI Alternate Function mapping */
#define GPIO_AF3_I2C2          ((uint8_t)0x03)  /*!< I2C2 Alternate Function mapping */
#define GPIO_AF3_I2C3          ((uint8_t)0x03)  /*!< I2C3 Alternate Function mapping */
#define GPIO_AF3_I2C4          ((uint8_t)0x03)  /*!< I2C4 Alternate Function mapping */
#define GPIO_AF3_FSMC          ((uint8_t)0x03)  /*!< FSMC Alternate Function mapping */
#define GPIO_AF3_DAI           ((uint8_t)0x03)  /*!< DAI Alternate Function mapping */
#define GPIO_AF3_DAO           ((uint8_t)0x03)  /*!< DAO Alternate Function mapping */
#define GPIO_AF3_SDMMC1        ((uint8_t)0x03)  /*!< SDMMC1 Alternate Function mapping */
#define GPIO_AF3_FDCAN2        ((uint8_t)0x03)  /*!< FDCAN2 Alternate Function mapping */
#define GPIO_AF3_OSPI          ((uint8_t)0x03)  /*!< OSPI Alternate Function mapping */
#define GPIO_AF3_CTC           ((uint8_t)0x03)  /*!< CTC Alternate Function mapping */
#define GPIO_AF3_LPUART1       ((uint8_t)0x03)  /*!< LPUART1 Alternate Function mapping */
#define GPIO_AF3_UART2         ((uint8_t)0x03)  /*!< UART2 Alternate Function mapping */
#define GPIO_AF3_SPI1          ((uint8_t)0x03)  /*!< SPI1 Alternate Function mapping */
#define GPIO_AF3_I2S1          ((uint8_t)0x03)  /*!< I2S1 Alternate Function mapping */
#define GPIO_AF3_SPI2          ((uint8_t)0x03)  /*!< SPI2 Alternate Function mapping */
#define GPIO_AF3_I2S2          ((uint8_t)0x03)  /*!< I2S2 Alternate Function mapping */
#define GPIO_AF3_SPI3          ((uint8_t)0x03)  /*!< SPI3 Alternate Function mapping */
#define GPIO_AF3_I2S3          ((uint8_t)0x03)  /*!< I2S3 Alternate Function mapping */
#define GPIO_AF3_USART2        ((uint8_t)0x03)  /*!< USART2 Alternate Function mapping */
#define GPIO_AF3_I3CM          ((uint8_t)0x03)  /*!< I3CM Alternate Function mapping */

/**
* @brief   AF 4 selection
*/
#define GPIO_AF4_TIM1          ((uint8_t)0x04)  /*!< TIM1 Alternate Function mapping */
#define GPIO_AF4_TIM2          ((uint8_t)0x04)  /*!< TIM2 Alternate Function mapping */
#define GPIO_AF4_TIM8          ((uint8_t)0x04)  /*!< TIM8 Alternate Function mapping */
#define GPIO_AF4_TIM10         ((uint8_t)0x04)  /*!< TIM10 Alternate Function mapping */
#define GPIO_AF4_LPTIM1        ((uint8_t)0x04)  /*!< LPTIM1 Alternate Function mapping */
#define GPIO_AF4_LPTIM2        ((uint8_t)0x04)  /*!< LPTIM2 Alternate Function mapping */
#define GPIO_AF4_SPI2          ((uint8_t)0x04)  /*!< SPI2 Alternate Function mapping */
#define GPIO_AF4_I2S2          ((uint8_t)0x04)  /*!< I2S2 Alternate Function mapping */
#define GPIO_AF4_SPI3          ((uint8_t)0x04)  /*!< SPI3 Alternate Function mapping */
#define GPIO_AF4_I2S3          ((uint8_t)0x04)  /*!< I2S3 Alternate Function mapping */
#define GPIO_AF4_SPI4          ((uint8_t)0x04)  /*!< SPI4 Alternate Function mapping */
#define GPIO_AF4_SPI5          ((uint8_t)0x04)  /*!< SPI5 Alternate Function mapping */
#define GPIO_AF4_I2C1          ((uint8_t)0x04)  /*!< I2C1 Alternate Function mapping */
#define GPIO_AF4_I2C2          ((uint8_t)0x04)  /*!< I2C2 Alternate Function mapping */
#define GPIO_AF4_I2C3          ((uint8_t)0x04)  /*!< I2C3 Alternate Function mapping */
#define GPIO_AF4_I2C4          ((uint8_t)0x04)  /*!< I2C4 Alternate Function mapping */
#define GPIO_AF4_DC            ((uint8_t)0x04)  /*!< DC Alternate Function mapping */
#define GPIO_AF4_LPUART1       ((uint8_t)0x04)  /*!< LPUART1 Alternate Function mapping */
#define GPIO_AF4_DAO           ((uint8_t)0x04)  /*!< DAO Alternate Function mapping */
#define GPIO_AF4_USART1        ((uint8_t)0x04)  /*!< USART1 Alternate Function mapping */
#define GPIO_AF4_USART2        ((uint8_t)0x04)  /*!< USART2 Alternate Function mapping */
#define GPIO_AF4_USART3        ((uint8_t)0x04)  /*!< USART3 Alternate Function mapping */
#define GPIO_AF4_FDCAN1        ((uint8_t)0x04)  /*!< FDCAN1 Alternate Function mapping */
#define GPIO_AF4_OSPI          ((uint8_t)0x04)  /*!< OSPI Alternate Function mapping */
#define GPIO_AF4_SDMMC2        ((uint8_t)0x04)  /*!< SDMMC2 Alternate Function mapping */
#define GPIO_AF4_DAI           ((uint8_t)0x04)  /*!< DAI Alternate Function mapping */
#define GPIO_AF4_I3CS          ((uint8_t)0x04)  /*!< I3CS Alternate Function mapping */
#define GPIO_AF4_DCMI          ((uint8_t)0x04)  /*!< DCMI Alternate Function mapping */

/**
* @brief   AF 5 selection
*/
#define GPIO_AF5_TIM8          ((uint8_t)0x05)  /*!< TIM8 Alternate Function mapping */
#define GPIO_AF5_TIM14         ((uint8_t)0x05)  /*!< TIM14 Alternate Function mapping */
#define GPIO_AF5_SPI1          ((uint8_t)0x05)  /*!< SPI1 Alternate Function mapping */
#define GPIO_AF5_I2S1          ((uint8_t)0x05)  /*!< I2S Alternate Function mapping */
#define GPIO_AF5_SPI2          ((uint8_t)0x05)  /*!< SPI2 Alternate Function mapping */
#define GPIO_AF5_I2S2          ((uint8_t)0x05)  /*!< I2S2 Alternate Function mapping */
#define GPIO_AF5_SPI3          ((uint8_t)0x05)  /*!< SPI3 Alternate Function mapping */
#define GPIO_AF5_I2S3          ((uint8_t)0x05)  /*!< I2S3 Alternate Function mapping */
#define GPIO_AF5_SPI4          ((uint8_t)0x05)  /*!< SPI4 Alternate Function mapping */
#define GPIO_AF5_DAI           ((uint8_t)0x05)  /*!< DAI Alternate Function mapping */
#define GPIO_AF5_LPTIM1        ((uint8_t)0x05)  /*!< LPTIM1 Alternate Function mapping */
#define GPIO_AF5_LPUART1       ((uint8_t)0x05)  /*!< LPUART1 Alternate Function mapping */
#define GPIO_AF5_OSPI          ((uint8_t)0x05)  /*!< OSPI Alternate Function mapping */
#define GPIO_AF5_I2C3          ((uint8_t)0x05)  /*!< I2C3 Alternate Function mapping */
#define GPIO_AF5_I2C4          ((uint8_t)0x05)  /*!< I2C4 Alternate Function mapping */
#define GPIO_AF5_FSMC          ((uint8_t)0x05)  /*!< FSMC Alternate Function mapping */
#define GPIO_AF5_DC            ((uint8_t)0x05)  /*!< DC Alternate Function mapping */
#define GPIO_AF5_UART1         ((uint8_t)0x05)  /*!< UART1 Alternate Function mapping */
#define GPIO_AF5_UART2         ((uint8_t)0x05)  /*!< UART2 Alternate Function mapping */
#define GPIO_AF5_UART3         ((uint8_t)0x05)  /*!< UART3 Alternate Function mapping */
#define GPIO_AF5_SDMMC1        ((uint8_t)0x05)  /*!< SDMMC1 Alternate Function mapping */

/**
* @brief   AF 6 selection
*/
#define GPIO_AF6_TIM1          ((uint8_t)0x06)  /*!< TIM1 Alternate Function mapping */
#define GPIO_AF6_TIM2          ((uint8_t)0x06)  /*!< TIM2 Alternate Function mapping */
#define GPIO_AF6_TIM4          ((uint8_t)0x06)  /*!< TIM4 Alternate Function mapping */
#define GPIO_AF6_TIM5          ((uint8_t)0x06)  /*!< TIM5 Alternate Function mapping */
#define GPIO_AF6_TIM8          ((uint8_t)0x06)  /*!< TIM8 Alternate Function mapping */
#define GPIO_AF6_TIM9          ((uint8_t)0x06)  /*!< TIM9 Alternate Function mapping */
#define GPIO_AF6_TIM12         ((uint8_t)0x06)  /*!< TIM12 Alternate Function mapping */
#define GPIO_AF6_UART4         ((uint8_t)0x06)  /*!< UART4 Alternate Function mapping */
#define GPIO_AF6_USART3        ((uint8_t)0x06)  /*!< USART3 Alternate Function mapping */
#define GPIO_AF6_SPI2          ((uint8_t)0x06)  /*!< SPI2 Alternate Function mapping */
#define GPIO_AF6_I2S2          ((uint8_t)0x06)  /*!< I2S2 Alternate Function mapping */
#define GPIO_AF6_SPI3          ((uint8_t)0x06)  /*!< SPI3 Alternate Function mapping */
#define GPIO_AF6_I2S3          ((uint8_t)0x06)  /*!< I2S3 Alternate Function mapping */
#define GPIO_AF6_OSPI          ((uint8_t)0x06)  /*!< OSPI Alternate Function mapping */
#define GPIO_AF6_DC            ((uint8_t)0x06)  /*!< DC Alternate Function mapping */
#define GPIO_AF6_DAO           ((uint8_t)0x06)  /*!< DAO Alternate Function mapping */
#define GPIO_AF6_I2C2          ((uint8_t)0x06)  /*!< I2C2 Alternate Function mapping */
#define GPIO_AF6_I2C3          ((uint8_t)0x06)  /*!< I2C3 Alternate Function mapping */
#define GPIO_AF6_LPTIM2        ((uint8_t)0x06)  /*!< LPTIM2 Alternate Function mapping */
#define GPIO_AF6_I3CM          ((uint8_t)0x06)  /*!< I3CM Alternate Function mapping */
#define GPIO_AF6_I3CS          ((uint8_t)0x06)  /*!< I3CS Alternate Function mapping */
#define GPIO_AF6_LPUART1       ((uint8_t)0x06)  /*!< LPUART1 Alternate Function mapping */
#define GPIO_AF6_DCMI          ((uint8_t)0x06)  /*!< DCMI Alternate Function mapping */
#define GPIO_AF6_DAI           ((uint8_t)0x06)  /*!< DAI Alternate Function mapping */
#define GPIO_AF6_FSMC          ((uint8_t)0x06)  /*!< FSMC Alternate Function mapping */

/**
  * @brief   AF 7 selection
  */
#define GPIO_AF7_TIM8          ((uint8_t)0x07)  /*!< TIM8 Alternate Function mapping */
#define GPIO_AF7_TIM12         ((uint8_t)0x07)  /*!< TIM12 Alternate Function mapping */
#define GPIO_AF7_TIM14         ((uint8_t)0x07)  /*!< TIM14 Alternate Function mapping */
#define GPIO_AF7_DAI           ((uint8_t)0x07)  /*!< DAI Alternate Function mapping */
#define GPIO_AF7_DC            ((uint8_t)0x07)  /*!< DC Alternate Function mapping */
#define GPIO_AF7_SPI1          ((uint8_t)0x07)  /*!< SPI1 Alternate Function mapping */
#define GPIO_AF7_I2S1          ((uint8_t)0x07)  /*!< I2S1 Alternate Function mapping */
#define GPIO_AF7_SPI2          ((uint8_t)0x07)  /*!< SPI2 Alternate Function mapping */
#define GPIO_AF7_I2S2          ((uint8_t)0x07)  /*!< I2S2 Alternate Function mapping */
#define GPIO_AF7_SPI3          ((uint8_t)0x07)  /*!< SPI3 Alternate Function mapping */
#define GPIO_AF7_I2S3          ((uint8_t)0x07)  /*!< I2S3 Alternate Function mapping */
#define GPIO_AF7_USART1        ((uint8_t)0x07)  /*!< USART1 Alternate Function mapping */
#define GPIO_AF7_USART2        ((uint8_t)0x07)  /*!< USART2 Alternate Function mapping */
#define GPIO_AF7_USART3        ((uint8_t)0x07)  /*!< USART3 Alternate Function mapping */
#define GPIO_AF7_LPTIM1        ((uint8_t)0x07)  /*!< LPTIM1 Alternate Function mapping */
#define GPIO_AF7_LPTIM2        ((uint8_t)0x07)  /*!< LPTIM2 Alternate Function mapping */
#define GPIO_AF7_DAO           ((uint8_t)0x07)  /*!< DAO Alternate Function mapping */
#define GPIO_AF7_SDMMC1        ((uint8_t)0x07)  /*!< SDMMC1 Alternate Function mapping */
#define GPIO_AF7_DCMI          ((uint8_t)0x07)  /*!< DCMI Alternate Function mapping */
#define GPIO_AF7_FSMC          ((uint8_t)0x07)  /*!< FSMC Alternate Function mapping */

/**
  * @brief   AF 8 selection
  */
#define GPIO_AF8_TIM8          ((uint8_t)0x08U)  /*!< TIM8  Alternate Function mapping */
#define GPIO_AF8_DAI           ((uint8_t)0x08U)  /*!< DAI  Alternate Function mapping */
#define GPIO_AF8_LPUART1       ((uint8_t)0x08U)  /*!< LPUART1  Alternate Function mapping */
#define GPIO_AF8_DC            ((uint8_t)0x08U)  /*!< DC  Alternate Function mapping */
#define GPIO_AF8_FSMC          ((uint8_t)0x08U)  /*!< FSMC  Alternate Function mapping */
#define GPIO_AF8_UART2         ((uint8_t)0x08U)  /*!< UART2  Alternate Function mapping */
#define GPIO_AF8_UART4         ((uint8_t)0x08U)  /*!< UART4  Alternate Function mapping */
#define GPIO_AF8_USART1        ((uint8_t)0x08U)  /*!< USART1  Alternate Function mapping */
#define GPIO_AF8_USART2        ((uint8_t)0x08U)  /*!< USART2  Alternate Function mapping */
#define GPIO_AF8_USART4        ((uint8_t)0x08U)  /*!< USART4  Alternate Function mapping */
#define GPIO_AF8_SPI1          ((uint8_t)0x08U)  /*!< SPI1  Alternate Function mapping */
#define GPIO_AF8_I2S1          ((uint8_t)0x08U)  /*!< I2S1  Alternate Function mapping */
#define GPIO_AF8_SPI2          ((uint8_t)0x08U)  /*!< SPI2  Alternate Function mapping */
#define GPIO_AF8_I2S2          ((uint8_t)0x08U)  /*!< I2S2  Alternate Function mapping */
#define GPIO_AF8_SDMMC1        ((uint8_t)0x08U)  /*!< SDMMC1  Alternate Function mapping */
#define GPIO_AF8_SDMMC2        ((uint8_t)0x08U)  /*!< SDMMC2  Alternate Function mapping */
#define GPIO_AF8_LPTIM2        ((uint8_t)0x08U)  /*!< LPTIM2  Alternate Function mapping */
#define GPIO_AF8_OSPI          ((uint8_t)0x08U)  /*!< OSPI  Alternate Function mapping */
#define GPIO_AF8_DCMI          ((uint8_t)0x08U)  /*!< DCMI  Alternate Function mapping */
#define GPIO_AF8_FDCAN1        ((uint8_t)0x08U)  /*!< FDCAN1  Alternate Function mapping */
#define GPIO_AF8_DAO           ((uint8_t)0x08U)  /*!< DAO  Alternate Function mapping */
#define GPIO_AF8_I2C2          ((uint8_t)0x08U)  /*!< I2C2  Alternate Function mapping */
#define GPIO_AF8_I2C3          ((uint8_t)0x08U)  /*!< I2C3  Alternate Function mapping */
#define GPIO_AF8_I2C4          ((uint8_t)0x08U)  /*!< I2C4  Alternate Function mapping */
#define GPIO_AF8_CTC           ((uint8_t)0x08U)  /*!< CTC  Alternate Function mapping */

/**
  * @brief   AF 9 selection
  */
#define GPIO_AF9_FDCAN1        ((uint8_t)0x09U)  /*!< FDCAN1  Alternate Function mapping */
#define GPIO_AF9_FDCAN2        ((uint8_t)0x09U)  /*!< FDCAN2 Alternate Function mapping */
#define GPIO_AF9_TIM1          ((uint8_t)0x09U)  /*!< TIM1 Alternate Function mapping */
#define GPIO_AF9_TIM8          ((uint8_t)0x09U)  /*!< TIM8 Alternate Function mapping */
#define GPIO_AF9_TIM12         ((uint8_t)0x09U)  /*!< TIM12 Alternate Function mapping */
#define GPIO_AF9_TIM13         ((uint8_t)0x09U)  /*!< TIM13 Alternate Function mapping */
#define GPIO_AF9_TIM14         ((uint8_t)0x09U)  /*!< TIM14 Alternate Function mapping */
#define GPIO_AF9_SDMMC1        ((uint8_t)0x09U)  /*!< SDMMC1 Alternate Function mapping */
#define GPIO_AF9_SDMMC2        ((uint8_t)0x09U)  /*!< SDMMC2 Alternate Function mapping */
#define GPIO_AF9_OSPI          ((uint8_t)0x09U)  /*!< OSPI Alternate Function mapping */
#define GPIO_AF9_FSMC          ((uint8_t)0x09U)  /*!< FSMC Alternate Function mapping */
#define GPIO_AF9_DAO           ((uint8_t)0x09U)  /*!< DAO Alternate Function mapping */
#define GPIO_AF9_DC            ((uint8_t)0x09U)  /*!< DC Alternate Function mapping */
#define GPIO_AF9_UART4         ((uint8_t)0x09U)  /*!< UART4 Alternate Function mapping */
#define GPIO_AF9_USART2        ((uint8_t)0x09U)  /*!< USART2 Alternate Function mapping */
#define GPIO_AF9_USART4        ((uint8_t)0x09U)  /*!< USART4 Alternate Function mapping */
#define GPIO_AF9_DCMI          ((uint8_t)0x09U)  /*!< DCMI Alternate Function mapping */

/**
  * @brief   AF 10 selection
  */
#define GPIO_AF10_TIM2         ((uint8_t)0x0A)  /*!< TIM2  Alternate Function mapping */
#define GPIO_AF10_TIM3         ((uint8_t)0x0A)  /*!< TIM3  Alternate Function mapping */
#define GPIO_AF10_TIM8         ((uint8_t)0x0A)  /*!< TIM8  Alternate Function mapping */
#define GPIO_AF10_DAI          ((uint8_t)0x0A)  /*!< DAI  Alternate Function mapping */
#define GPIO_AF10_FSMC         ((uint8_t)0x0A)  /*!< FSMC  Alternate Function mapping */
#define GPIO_AF10_DC           ((uint8_t)0x0A)  /*!< DC  Alternate Function mapping */
#define GPIO_AF10_SPI2         ((uint8_t)0x0A)  /*!< SPI2  Alternate Function mapping */
#define GPIO_AF10_I2S2         ((uint8_t)0x0A)  /*!< I2S2  Alternate Function mapping */
#define GPIO_AF10_I2C2         ((uint8_t)0x0A)  /*!< I2C2  Alternate Function mapping */
#define GPIO_AF10_I2C4         ((uint8_t)0x0A)  /*!< I2C4  Alternate Function mapping */
#define GPIO_AF10_LPTIM2       ((uint8_t)0x0A)  /*!< LPTIM2  Alternate Function mapping */
#define GPIO_AF10_DCMI         ((uint8_t)0x0A)  /*!< DCMI  Alternate Function mapping */
#define GPIO_AF10_OSPI         ((uint8_t)0x0A)  /*!< OSPI  Alternate Function mapping */
#define GPIO_AF10_USBFS        ((uint8_t)0x0A)  /*!< USBFS  Alternate Function mapping */
#define GPIO_AF10_SDMMC2       ((uint8_t)0x0A)  /*!< SDMMC2  Alternate Function mapping */
#define GPIO_AF10_I3CM         ((uint8_t)0x0A)  /*!< I3CM  Alternate Function mapping */
#define GPIO_AF10_FDCAN1       ((uint8_t)0x0A)  /*!< FDCAN1  Alternate Function mapping */

/**
  * @brief   AF 11 selection
  */
#define GPIO_AF11_TIM4         ((uint8_t)0x0B)  /*!< TIM4 Alternate Function mapping */
#define GPIO_AF11_TIM8         ((uint8_t)0x0B)  /*!< TIM8 Alternate Function mapping */
#define GPIO_AF11_TIM14        ((uint8_t)0x0B)  /*!< TIM14 Alternate Function mapping */
#define GPIO_AF11_OSPI         ((uint8_t)0x0B)  /*!< OSPI Alternate Function mapping */
#define GPIO_AF11_SDMMC1       ((uint8_t)0x0B)  /*!< SDMMC1 Alternate Function mapping */
#define GPIO_AF11_SDMMC2       ((uint8_t)0x0B)  /*!< SDMMC2 Alternate Function mapping */
#define GPIO_AF11_ETH          ((uint8_t)0x0B)  /*!< ETH Alternate Function mapping */
#define GPIO_AF11_DAO          ((uint8_t)0x0B)  /*!< DAO Alternate Function mapping */
#define GPIO_AF11_DC           ((uint8_t)0x0B)  /*!< DC Alternate Function mapping */
#define GPIO_AF11_DCMI         ((uint8_t)0x0B)  /*!< DCMI Alternate Function mapping */
#define GPIO_AF11_SPI2         ((uint8_t)0x0B)  /*!< SPI2 Alternate Function mapping */
#define GPIO_AF11_DAI          ((uint8_t)0x0B)  /*!< DAI Alternate Function mapping */
#define GPIO_AF11_FSMC         ((uint8_t)0x0B)  /*!< FSMC Alternate Function mapping */
#define GPIO_AF11_LPTIM1       ((uint8_t)0x0B)  /*!< LPTIM1 Alternate Function mapping */

/**
  * @brief   AF 12 selection
  */
#define GPIO_AF12_TIM1         ((uint8_t)0x0C)  /*!< TIM1 Alternate Function mapping */
#define GPIO_AF12_TIM11        ((uint8_t)0x0C)  /*!< TIM11 Alternate Function mapping */
#define GPIO_AF12_FSMC         ((uint8_t)0x0C)  /*!< FSMC Alternate Function mapping */
#define GPIO_AF12_DC           ((uint8_t)0x0C)  /*!< DC Alternate Function mapping */
#define GPIO_AF12_OSPI         ((uint8_t)0x0C)  /*!< OSPI Alternate Function mapping */
#define GPIO_AF12_USBHS        ((uint8_t)0x0C)  /*!< USBHS Alternate Function mapping */
#define GPIO_AF12_LPUART1      ((uint8_t)0x0C)  /*!< LPUART1 Alternate Function mapping */
#define GPIO_AF12_DAO          ((uint8_t)0x0C)  /*!< DAO Alternate Function mapping */
#define GPIO_AF12_LPTIM2       ((uint8_t)0x0C)  /*!< LPTIM2 Alternate Function mapping */
#define GPIO_AF12_DCMI         ((uint8_t)0x0C)  /*!< DCMI Alternate Function mapping */
#define GPIO_AF12_SPI2         ((uint8_t)0x0C)  /*!< SPI2 Alternate Function mapping */
#define GPIO_AF12_I2S2         ((uint8_t)0x0C)  /*!< I2S2 Alternate Function mapping */
#define GPIO_AF12_FDCAN1       ((uint8_t)0x0C)  /*!< FDCAN1 Alternate Function mapping */
#define GPIO_AF12_SDMMC1       ((uint8_t)0x0C)  /*!< SDMMC1 Alternate Function mapping */
#define GPIO_AF12_USART1       ((uint8_t)0x0C)  /*!< USART1 Alternate Function mapping */

/**
  * @brief   AF 13 selection
  */
#define GPIO_AF13_TIM8         ((uint8_t)0x0D)  /*!< TIM8 Alternate Function mapping */
#define GPIO_AF13_FSMC         ((uint8_t)0x0D)  /*!< FSMC Alternate Function mapping */
#define GPIO_AF13_ETH          ((uint8_t)0x0D)  /*!< ETH Alternate Function mapping */
#define GPIO_AF13_DCMI         ((uint8_t)0x0D)  /*!< DCMI Alternate Function mapping */
#define GPIO_AF13_SDMMC1       ((uint8_t)0x0D)  /*!< SDMMC1 Alternate Function mapping */
#define GPIO_AF13_SDMMC2       ((uint8_t)0x0D)  /*!< SDMMC2 Alternate Function mapping */
#define GPIO_AF13_DAI          ((uint8_t)0x0D)  /*!< DAI Alternate Function mapping */
#define GPIO_AF13_OSPI         ((uint8_t)0x0D)  /*!< OSPI Alternate Function mapping */
#define GPIO_AF13_DC           ((uint8_t)0x0D)  /*!< DC Alternate Function mapping */
#define GPIO_AF13_USART4       ((uint8_t)0x0D)  /*!< USART4 Alternate Function mapping */

/**
  * @brief   AF 14 selection
  */
#define GPIO_AF14_DC           ((uint8_t)0x0E)  /*!< DC Alternate Function mapping */
#define GPIO_AF14_FSMC         ((uint8_t)0x0E)  /*!< FSMC Alternate Function mapping */
#define GPIO_AF14_UART3        ((uint8_t)0x0E)  /*!< UART3 Alternate Function mapping */
#define GPIO_AF14_LPTIM1       ((uint8_t)0x0E)  /*!< LPTIM1 Alternate Function mapping */
#define GPIO_AF14_SPI2         ((uint8_t)0x0E)  /*!< SPI2 Alternate Function mapping */
#define GPIO_AF14_I2S2         ((uint8_t)0x0E)  /*!< I2S2 Alternate Function mapping */
#define GPIO_AF14_DCMI         ((uint8_t)0x0E)  /*!< DCMI Alternate Function mapping */
#define GPIO_AF14_SDMMC1       ((uint8_t)0x0E)  /*!< SDMMC1 Alternate Function mapping */
#define GPIO_AF14_OSPI         ((uint8_t)0x0E)  /*!< OSPI Alternate Function mapping */
#define GPIO_AF14_I3CM         ((uint8_t)0x0E)  /*!< I3CM  Alternate Function mapping */

/**
  * @brief   AF 15 selection
  */
#define GPIO_AF15_EVENT        ((uint8_t)0x0fU) /*!< EVENT Alternate Function mapping */
#define IS_GPIO_AF(AF)         ((AF) <= (uint8_t)0x0f)
/**
  * @}
  */

/**
  * @}
  */

/* Exported macro ------------------------------------------------------------*/
/** @defgroup GPIOEx_Exported_Macros GPIOEx Exported Macros
  * @{
  */

/** @defgroup GPIOEx_Get_Port_Index GPIOEx Get Port Index
  * @{
  */
#define GPIO_GET_INDEX(__GPIOx__)    (((__GPIOx__) == (GPIOA))? 0UL :\
                                      ((__GPIOx__) == (GPIOB))? 1UL :\
                                      ((__GPIOx__) == (GPIOC))? 2UL :\
                                      ((__GPIOx__) == (GPIOD))? 3UL :\
                                      ((__GPIOx__) == (GPIOE))? 4UL :\
                                      ((__GPIOx__) == (GPIOF))? 5UL :\
                                      ((__GPIOx__) == (GPIOG))? 6UL : 7UL)

/**
  * @}
  */

/**
  * @}
  */

/* Exported functions --------------------------------------------------------*/
/**
  * @}
  */

/**
  * @}
  */

#ifdef __cplusplus
}
#endif

#endif /* __PY32H859_HAL_GPIO_EX_H */

/************************ (C) COPYRIGHT Puya *****END OF FILE******************/
