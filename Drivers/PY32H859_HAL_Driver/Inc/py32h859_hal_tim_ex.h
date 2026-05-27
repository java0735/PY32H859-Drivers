/**
  ******************************************************************************
  * @file    py32h859_hal_tim_ex.h
  * @author  MCU Application Team
  * @brief   Header file of TIM HAL Extended module.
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
#ifndef __PY32H859_HAL_TIM_EX_H
#define __PY32H859_HAL_TIM_EX_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "py32h859_hal_def.h"

/** @addtogroup PY32H859_HAL_Driver
  * @{
  */

/** @addtogroup TIMEx
  * @{
  */

/* Exported types ------------------------------------------------------------*/
/** @defgroup TIMEx_Exported_Types TIM Extended Exported Types
  * @{
  */

/**
  * @brief  TIM Hall sensor Configuration Structure definition
  */

typedef struct
{
  uint32_t IC1Polarity;         /*!< Specifies the active edge of the input signal.
                                     This parameter can be a value of @ref TIM_Input_Capture_Polarity */

  uint32_t IC1Prescaler;        /*!< Specifies the Input Capture Prescaler.
                                     This parameter can be a value of @ref TIM_Input_Capture_Prescaler */

  uint32_t IC1Filter;           /*!< Specifies the input capture filter.
                                     This parameter can be a number between Min_Data = 0x0 and Max_Data = 0xF */

  uint32_t Commutation_Delay;   /*!< Specifies the pulse value to be loaded into the Capture Compare Register. */
} TIM_HallSensor_InitTypeDef;

/**
  * @}
  */
/* End of exported types -----------------------------------------------------*/

/* Exported constants --------------------------------------------------------*/
/** @defgroup TIMEx_Exported_Constants TIM Extended Exported Constants
  * @{
  */

/** @defgroup TIMEx_Remap TIM Extended Remapping
  * @{
  */
#define TIM_TIM1_ETR_GPIO        0x00000000U                                                                     /*!< ETR input is connected to GPIO */
#define TIM_TIM1_ETR_HSI16       (                                                            TIM_AF1_ETRSEL_0)  /*!< ETR input is connected to HSI16 */
#define TIM_TIM1_ETR_ADC1_AWD1   (                    TIM_AF1_ETRSEL_2                      | TIM_AF1_ETRSEL_0)  /*!< ETR input is connected to ADC1 analog watchdogg1 */
#define TIM_TIM1_ETR_ADC1_AWD2   (                    TIM_AF1_ETRSEL_2  | TIM_AF1_ETRSEL_1                    )  /*!< ETR input is connected to ADC1 analog watchdogg2 */
#define TIM_TIM1_ETR_ADC1_AWD3   (                    TIM_AF1_ETRSEL_2  | TIM_AF1_ETRSEL_1  | TIM_AF1_ETRSEL_0)  /*!< ETR input is connected to ADC1 analog watchdogg3 */

#define TIM_TIM2_ETR_GPIO        0x00000000U                                                                     /*!< ETR input is connected to GPIO */
#define TIM_TIM2_ETR_HSI16       (                                                            TIM_AF1_ETRSEL_0)  /*!< ETR input is connected to HSI16 */
#define TIM_TIM2_ETR_LSE         (                                        TIM_AF1_ETRSEL_1                    )  /*!< ETR input is connected to LSE */
#define TIM_TIM2_ETR_SPI2_WS     (                                        TIM_AF1_ETRSEL_1  | TIM_AF1_ETRSEL_0)  /*!< ETR input is connected to SPI2_WS */
#define TIM_TIM2_ETR_SPI3_WS     (                    TIM_AF1_ETRSEL_2                                        )  /*!< ETR input is connected to SPI3_WS */
#define TIM_TIM2_ETR_TIM3_ETR    (                    TIM_AF1_ETRSEL_2                      | TIM_AF1_ETRSEL_0)  /*!< ETR input is connected to TIM3_ETR */
#define TIM_TIM2_ETR_TIM4_ETR    (                    TIM_AF1_ETRSEL_2  | TIM_AF1_ETRSEL_1                    )  /*!< ETR input is connected to TIM4_ETR */
#define TIM_TIM2_ETR_TIM5_ETR    (                    TIM_AF1_ETRSEL_2  | TIM_AF1_ETRSEL_1  | TIM_AF1_ETRSEL_0)  /*!< ETR input is connected to TIM5_ETR */
#define TIM_TIM2_ETR_DC_TE       (TIM_AF1_ETRSEL_3                                                            )  /*!< ETR input is connected to DC_TE */
#define TIM_TIM2_ETR_DPI_VSYNC   (TIM_AF1_ETRSEL_3                                          | TIM_AF1_ETRSEL_0)  /*!< ETR input is connected to DPI_VSYNC */
#define TIM_TIM2_ETR_DPI_HSYNC   (TIM_AF1_ETRSEL_3                      | TIM_AF1_ETRSEL_1                    )  /*!< ETR input is connected to DPI_HSYNC */
#define TIM_TIM2_ETR_DCMI_HSYNC  (TIM_AF1_ETRSEL_3                      | TIM_AF1_ETRSEL_1  | TIM_AF1_ETRSEL_0)  /*!< ETR input is connected to DCMI_HSYNC */
#define TIM_TIM2_ETR_DCMI_VSYNC  (TIM_AF1_ETRSEL_3  | TIM_AF1_ETRSEL_2                                        )  /*!< ETR input is connected to DCMI_VSYNC */

#define TIM_TIM3_ETR_GPIO        0x00000000U                                                                     /*!< ETR input is connected to GPIO */
#define TIM_TIM3_ETR_HSI16       (                                                            TIM_AF1_ETRSEL_0)  /*!< ETR input is connected to HSI16 */
#define TIM_TIM3_ETR_TIM2_ETR    (                    TIM_AF1_ETRSEL_2                      | TIM_AF1_ETRSEL_0)  /*!< ETR input is connected to TIM2_ETR */
#define TIM_TIM3_ETR_TIM4_ETR    (                    TIM_AF1_ETRSEL_2  | TIM_AF1_ETRSEL_1                    )  /*!< ETR input is connected to TIM4_ETR */
#define TIM_TIM3_ETR_DC_TE       (                    TIM_AF1_ETRSEL_2  | TIM_AF1_ETRSEL_1  | TIM_AF1_ETRSEL_0)  /*!< ETR input is connected to DC_TE */
#define TIM_TIM3_ETR_ADC2_AWD1   (TIM_AF1_ETRSEL_3                                                            )  /*!< ETR input is connected to ADC2_AWD1 */
#define TIM_TIM3_ETR_ADC2_AWD2   (TIM_AF1_ETRSEL_3                                          | TIM_AF1_ETRSEL_0)  /*!< ETR input is connected to ADC2_AWD2 */
#define TIM_TIM3_ETR_ADC2_AWD3   (TIM_AF1_ETRSEL_3                      | TIM_AF1_ETRSEL_1                    )  /*!< ETR input is connected to ADC2_AWD3 */

#define TIM_TIM4_ETR_GPIO        0x00000000U                                                                     /*!< ETR input is connected to GPIO */
#define TIM_TIM4_ETR_HSI16       (                                                            TIM_AF1_ETRSEL_0)  /*!< ETR input is connected to HSI16 */
#define TIM_TIM4_ETR_TIM3_ETR    (                    TIM_AF1_ETRSEL_2                      | TIM_AF1_ETRSEL_0)  /*!< ETR input is connected to TIM3_ETR */
#define TIM_TIM4_ETR_TIM5_ETR    (                    TIM_AF1_ETRSEL_2  | TIM_AF1_ETRSEL_1                    )  /*!< ETR input is connected to TIM5_ETR */
#define TIM_TIM4_ETR_DC_TE       (                    TIM_AF1_ETRSEL_2  | TIM_AF1_ETRSEL_1  | TIM_AF1_ETRSEL_0)  /*!< ETR input is connected to DC_TE */
#define TIM_TIM4_ETR_DPI_VSYNC   (TIM_AF1_ETRSEL_3                                                            )  /*!< ETR input is connected to DPI_VSYNC */
#define TIM_TIM4_ETR_DPI_HSYNC   (TIM_AF1_ETRSEL_3                                          | TIM_AF1_ETRSEL_0)  /*!< ETR input is connected to DPI_HSYNC */
#define TIM_TIM4_ETR_DCMI_HSYNC  (TIM_AF1_ETRSEL_3                      | TIM_AF1_ETRSEL_1                    )  /*!< ETR input is connected to DCMI_HSYNC */
#define TIM_TIM4_ETR_DCMI_VSYNC  (TIM_AF1_ETRSEL_3                      | TIM_AF1_ETRSEL_1  | TIM_AF1_ETRSEL_0)  /*!< ETR input is connected to DCMI_VSYNC */

#define TIM_TIM5_ETR_GPIO        0x00000000U                                                                     /*!< ETR input is connected to GPIO */
#define TIM_TIM5_ETR_HSI16       (                                                            TIM_AF1_ETRSEL_0)  /*!< ETR input is connected to HSI16 */
#define TIM_TIM5_ETR_SPI2_WS     (                                        TIM_AF1_ETRSEL_1  | TIM_AF1_ETRSEL_0)  /*!< ETR input is connected to SPI2_WS */
#define TIM_TIM5_ETR_SPI3_WS     (                    TIM_AF1_ETRSEL_2                                        )  /*!< ETR input is connected to SPI3_WS */
#define TIM_TIM5_ETR_TIM2_ETR    (                    TIM_AF1_ETRSEL_2                      | TIM_AF1_ETRSEL_0)  /*!< ETR input is connected to TIM2_ETR */
#define TIM_TIM5_ETR_TIM3_ETR    (                    TIM_AF1_ETRSEL_2  | TIM_AF1_ETRSEL_1                    )  /*!< ETR input is connected to TIM3_ETR */
#define TIM_TIM5_ETR_DC_TE       (                    TIM_AF1_ETRSEL_2  | TIM_AF1_ETRSEL_1  | TIM_AF1_ETRSEL_0)  /*!< ETR input is connected to DC_TE */
#define TIM_TIM5_ETR_DPI_VSYNC   (TIM_AF1_ETRSEL_3                                                            )  /*!< ETR input is connected to DPI_VSYNC */
#define TIM_TIM5_ETR_DPI_HSYNC   (TIM_AF1_ETRSEL_3                                          | TIM_AF1_ETRSEL_0)  /*!< ETR input is connected to DPI_HSYNC */
#define TIM_TIM5_ETR_DCMI_HSYNC  (TIM_AF1_ETRSEL_3                      | TIM_AF1_ETRSEL_1                    )  /*!< ETR input is connected to DCMI_HSYNC */
#define TIM_TIM5_ETR_DCMI_VSYNC  (TIM_AF1_ETRSEL_3                      | TIM_AF1_ETRSEL_1  | TIM_AF1_ETRSEL_0)  /*!< ETR input is connected to DCMI_VSYNC */

#define TIM_TIM8_ETR_GPIO        0x00000000U                                                                     /*!< ETR input is connected to GPIO */
#define TIM_TIM8_ETR_HSI16       (                                                            TIM_AF1_ETRSEL_0)  /*!< ETR input is connected to HSI16 */
#define TIM_TIM8_ETR_ADC2_AWD1   (                    TIM_AF1_ETRSEL_2                      | TIM_AF1_ETRSEL_0)  /*!< ETR input is connected to ADC2 analog watchdogg1 */
#define TIM_TIM8_ETR_ADC2_AWD2   (                    TIM_AF1_ETRSEL_2  | TIM_AF1_ETRSEL_1                    )  /*!< ETR input is connected to ADC2 analog watchdogg2 */
#define TIM_TIM8_ETR_ADC2_AWD3   (                    TIM_AF1_ETRSEL_2  | TIM_AF1_ETRSEL_1  | TIM_AF1_ETRSEL_0)  /*!< ETR input is connected to ADC2 analog watchdogg3 */

/**
  * @}
  */

/** @defgroup TIMEx_Break_Input TIM Extended Break input
  * @{
  */
#define TIM_BREAKINPUT_BRK     0x00000001U                                      /*!< Timer break input  */
#define TIM_BREAKINPUT_BRK2    0x00000002U                                      /*!< Timer break2 input */
/**
  * @}
  */


/** @defgroup TIMEx_Break_Input_Source_Enable TIM Extended Break input source enabling
  * @{
  */
#define TIM_BREAKINPUTSOURCE_DISABLE     0x00000000U                            /*!< Break input source is disabled */
#define TIM_BREAKINPUTSOURCE_ENABLE      0x00000001U                            /*!< Break input source is enabled */
/**
  * @}
  */

/** @defgroup TIMEx_Break_Input_Source_Polarity TIM Extended Break input polarity
  * @{
  */
#define TIM_BREAKINPUTSOURCE_POLARITY_LOW     0x00000001U                       /*!< Break input source is active low */
#define TIM_BREAKINPUTSOURCE_POLARITY_HIGH    0x00000000U                       /*!< Break input source is active_high */
/**
  * @}
  */

/** @defgroup TIMEx_Timer_Input_Selection TIM Extended Timer input selection
  * @{
  */
#define TIM_TIM1_TI1_GPIO          0x00000000U                                                    /*!< TIM1 input 1 is connected to GPIO */

#define TIM_TIM1_TI2_GPIO          0x00000000U                                                    /*!< TIM1 input 2 is connected to GPIO */

#define TIM_TIM1_TI3_GPIO          0x00000000U                                                    /*!< TIM1 input 3 is connected to GPIO */

#define TIM_TIM1_TI4_GPIO          0x00000000U                                                    /*!< TIM1 input 4 is connected to GPIO */

#define TIM_TIM2_TI1_GPIO          0x00000000U                                                    /*!< TIM2 input 1 is connected to GPIO */

#define TIM_TIM2_TI2_GPIO          0x00000000U                                                    /*!< TIM2 input 2 is connected to GPIO */

#define TIM_TIM2_TI3_GPIO          0x00000000U                                                    /*!< TIM2 input 3 is connected to GPIO */

#define TIM_TIM2_TI4_GPIO          0x00000000U                                                    /*!< TIM2 input 4 is connected to GPIO */

#define TIM_TIM3_TI1_GPIO          0x00000000U                                                    /*!< TIM3 input 1 is connected to GPIO */

#define TIM_TIM3_TI2_GPIO          0x00000000U                                                    /*!< TIM3 input 2 is connected to GPIO */

#define TIM_TIM3_TI3_GPIO          0x00000000U                                                    /*!< TIM3 input 3 is connected to GPIO */

#define TIM_TIM3_TI4_GPIO          0x00000000U                                                    /*!< TIM3 input 4 is connected to GPIO */

#define TIM_TIM4_TI1_GPIO          0x00000000U                                                    /*!< TIM4 input 1 is connected to GPIO */

#define TIM_TIM4_TI2_GPIO          0x00000000U                                                    /*!< TIM4 input 2 is connected to GPIO */

#define TIM_TIM4_TI3_GPIO          0x00000000U                                                    /*!< TIM4 input 3 is connected to GPIO */

#define TIM_TIM4_TI4_GPIO          0x00000000U                                                    /*!< TIM4 input 4 is connected to GPIO */

#define TIM_TIM5_TI1_GPIO          0x00000000U                                                    /*!< TIM5 input 1 is connected to GPIO */
#define TIM_TIM5_TI1_LSI           (                                          TIM_TISEL_TI1SEL_0) /*!< TIM5 input 1 is connected to LSI */
#define TIM_TIM5_TI1_LSE           (                     TIM_TISEL_TI1SEL_1                     ) /*!< TIM5 input 1 is connected to LSE */
#define TIM_TIM5_TI1_RTC_WUT_TRG   (                     TIM_TISEL_TI1SEL_1  |TIM_TISEL_TI1SEL_0) /*!< TIM5 input 1 is connected to RTC_WUT_TRG */

#define TIM_TIM5_TI2_GPIO          0x00000000U                                                    /*!< TIM5 input 2 is connected to GPIO */

#define TIM_TIM5_TI3_GPIO          0x00000000U                                                    /*!< TIM5 input 3 is connected to GPIO */

#define TIM_TIM5_TI4_GPIO          0x00000000U                                                    /*!< TIM5 input 4 is connected to GPIO */

#define TIM_TIM8_TI1_GPIO          0x00000000U                                                    /*!< TIM8 input 1 is connected to GPIO */

#define TIM_TIM8_TI2_GPIO          0x00000000U                                                    /*!< TIM8 input 2 is connected to GPIO */

#define TIM_TIM8_TI3_GPIO          0x00000000U                                                    /*!< TIM8 input 3 is connected to GPIO */

#define TIM_TIM8_TI4_GPIO          0x00000000U                                                    /*!< TIM8 input 4 is connected to GPIO */

#define TIM_TIM9_TI1_GPIO          0x00000000U                                                    /*!< TIM9 input 1 is connected to GPIO */

#define TIM_TIM9_TI2_GPIO          0x00000000U                                                    /*!< TIM9 input 2 is connected to GPIO */

#define TIM_TIM10_TI1_GPIO         0x00000000U                                                    /*!< TIM10 input 1 is connected to GPIO */

#define TIM_TIM11_TI1_GPIO         0x00000000U                                                    /*!< TIM11 input 1 is connected to GPIO */
#define TIM_TIM11_TI1_LSE          (                                          TIM_TISEL_TI1SEL_0) /*!< TIM11 input 1 is connected to LSE */

#define TIM_TIM12_TI1_GPIO         0x00000000U                                                    /*!< TIM12 input 1 is connected to GPIO */

#define TIM_TIM12_TI2_GPIO         0x00000000U                                                    /*!< TIM12 input 2 is connected to GPIO */

#define TIM_TIM13_TI1_GPIO         0x00000000U                                                    /*!< TIM13 input 1 is connected to GPIO */
#define TIM_TIM13_TI1_MCO          (                                          TIM_TISEL_TI1SEL_0) /*!< TIM13 input 1 is connected to MCO */
#define TIM_TIM13_TI1_HSE_32       (                     TIM_TISEL_TI1SEL_1                     ) /*!< TIM13 input 1 is connected to HSE_32 */
#define TIM_TIM13_TI1_LSE          (                     TIM_TISEL_TI1SEL_1 | TIM_TISEL_TI1SEL_0) /*!< TIM13 input 1 is connected to LSE */
#define TIM_TIM13_TI1_LSI          (TIM_TISEL_TI1SEL_2                                          ) /*!< TIM13 input 1 is connected to LSI */
#define TIM_TIM13_TI1_RTC_WUT_TRG  (TIM_TISEL_TI1SEL_2                      | TIM_TISEL_TI1SEL_0) /*!< TIM13 input 1 is connected to RTC_WUT_TRG */
#define TIM_TIM13_TI1_HSI_16_256   (TIM_TISEL_TI1SEL_2 | TIM_TISEL_TI1SEL_1                     ) /*!< TIM13 input 1 is connected to HSI_16_256 */
#define TIM_TIM13_TI1_LSE_CSS      (TIM_TISEL_TI1SEL_2 | TIM_TISEL_TI1SEL_1 | TIM_TISEL_TI1SEL_0) /*!< TIM13 input 1 is connected to LSE_CSS */

#define TIM_TIM14_TI1_GPIO         0x00000000U                                                    /*!< TIM14 input 1 is connected to GPIO */
#define TIM_TIM14_TI1_MCO          (                                          TIM_TISEL_TI1SEL_0) /*!< TIM14 input 1 is connected to MCO */
#define TIM_TIM14_TI1_HSE_32       (                     TIM_TISEL_TI1SEL_1                     ) /*!< TIM14 input 1 is connected to HSE_32 */
#define TIM_TIM14_TI1_LSE          (                     TIM_TISEL_TI1SEL_1 | TIM_TISEL_TI1SEL_0) /*!< TIM14 input 1 is connected to LSE */
#define TIM_TIM14_TI1_LSI          (TIM_TISEL_TI1SEL_2                                          ) /*!< TIM14 input 1 is connected to LSI */
#define TIM_TIM14_TI1_RTC_WUT_TRG  (TIM_TISEL_TI1SEL_2                      | TIM_TISEL_TI1SEL_0) /*!< TIM14 input 1 is connected to RTC_WUT_TRG */
#define TIM_TIM14_TI1_HSI_16_256   (TIM_TISEL_TI1SEL_2 | TIM_TISEL_TI1SEL_1                     ) /*!< TIM14 input 1 is connected to HSI_16_256 */
#define TIM_TIM14_TI1_LSE_CSS      (TIM_TISEL_TI1SEL_2 | TIM_TISEL_TI1SEL_1 | TIM_TISEL_TI1SEL_0) /*!< TIM14 input 1 is connected to LSE_CSS */

/**
  * @}
  */


/**
  * @}
  */
/* End of exported constants -------------------------------------------------*/

/* Exported macro ------------------------------------------------------------*/
/** @defgroup TIMEx_Exported_Macros TIM Extended Exported Macros
  * @{
  */

/**
  * @}
  */
/* End of exported macro -----------------------------------------------------*/

/* Private macro -------------------------------------------------------------*/
/** @defgroup TIMEx_Private_Macros TIM Extended Private Macros
  * @{
  */
#define IS_TIM_REMAP(__REMAP__) ((((__REMAP__) & 0xFFFC3FFFU) == 0x00000000U))

#define IS_TIM_BREAKINPUT(__BREAKINPUT__)  (((__BREAKINPUT__) == TIM_BREAKINPUT_BRK)  || \
                                            ((__BREAKINPUT__) == TIM_BREAKINPUT_BRK2))

#define IS_TIM_TISEL(__TISEL__) ((((__TISEL__) & 0xF0F0F0F0U) == 0x00000000U))

#define IS_TIM_TISEL_TIX_INSTANCE(INSTANCE, CHANNEL) \
  (IS_TIM_CCX_INSTANCE(INSTANCE, CHANNEL) && ((CHANNEL) <= TIM_CHANNEL_4))

/**
  * @}
  */
/* End of private macro ------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/
/** @addtogroup TIMEx_Exported_Functions TIM Extended Exported Functions
  * @{
  */

/** @addtogroup TIMEx_Exported_Functions_Group1 Extended Timer Hall Sensor functions
  *  @brief    Timer Hall Sensor functions
  * @{
  */
/*  Timer Hall Sensor functions  **********************************************/
HAL_StatusTypeDef HAL_TIMEx_HallSensor_Init(TIM_HandleTypeDef *htim, TIM_HallSensor_InitTypeDef *sConfig);
HAL_StatusTypeDef HAL_TIMEx_HallSensor_DeInit(TIM_HandleTypeDef *htim);

void HAL_TIMEx_HallSensor_MspInit(TIM_HandleTypeDef *htim);
void HAL_TIMEx_HallSensor_MspDeInit(TIM_HandleTypeDef *htim);

/* Blocking mode: Polling */
HAL_StatusTypeDef HAL_TIMEx_HallSensor_Start(TIM_HandleTypeDef *htim);
HAL_StatusTypeDef HAL_TIMEx_HallSensor_Stop(TIM_HandleTypeDef *htim);
/* Non-Blocking mode: Interrupt */
HAL_StatusTypeDef HAL_TIMEx_HallSensor_Start_IT(TIM_HandleTypeDef *htim);
HAL_StatusTypeDef HAL_TIMEx_HallSensor_Stop_IT(TIM_HandleTypeDef *htim);
/* Non-Blocking mode: DMA */
HAL_StatusTypeDef HAL_TIMEx_HallSensor_Start_DMA(TIM_HandleTypeDef *htim, uint32_t *pData, uint16_t Length);
HAL_StatusTypeDef HAL_TIMEx_HallSensor_Stop_DMA(TIM_HandleTypeDef *htim);
/**
  * @}
  */

/** @addtogroup TIMEx_Exported_Functions_Group2 Extended Timer Complementary Output Compare functions
  *  @brief   Timer Complementary Output Compare functions
  * @{
  */
/*  Timer Complementary Output Compare functions  *****************************/
/* Blocking mode: Polling */
HAL_StatusTypeDef HAL_TIMEx_OCN_Start(TIM_HandleTypeDef *htim, uint32_t Channel);
HAL_StatusTypeDef HAL_TIMEx_OCN_Stop(TIM_HandleTypeDef *htim, uint32_t Channel);

/* Non-Blocking mode: Interrupt */
HAL_StatusTypeDef HAL_TIMEx_OCN_Start_IT(TIM_HandleTypeDef *htim, uint32_t Channel);
HAL_StatusTypeDef HAL_TIMEx_OCN_Stop_IT(TIM_HandleTypeDef *htim, uint32_t Channel);

/* Non-Blocking mode: DMA */
HAL_StatusTypeDef HAL_TIMEx_OCN_Start_DMA(TIM_HandleTypeDef *htim, uint32_t Channel, uint32_t *pData, uint16_t Length);
HAL_StatusTypeDef HAL_TIMEx_OCN_Stop_DMA(TIM_HandleTypeDef *htim, uint32_t Channel);
/**
  * @}
  */

/** @addtogroup TIMEx_Exported_Functions_Group3 Extended Timer Complementary PWM functions
  *  @brief    Timer Complementary PWM functions
  * @{
  */
/*  Timer Complementary PWM functions  ****************************************/
/* Blocking mode: Polling */
HAL_StatusTypeDef HAL_TIMEx_PWMN_Start(TIM_HandleTypeDef *htim, uint32_t Channel);
HAL_StatusTypeDef HAL_TIMEx_PWMN_Stop(TIM_HandleTypeDef *htim, uint32_t Channel);

/* Non-Blocking mode: Interrupt */
HAL_StatusTypeDef HAL_TIMEx_PWMN_Start_IT(TIM_HandleTypeDef *htim, uint32_t Channel);
HAL_StatusTypeDef HAL_TIMEx_PWMN_Stop_IT(TIM_HandleTypeDef *htim, uint32_t Channel);
/* Blocking mode: DMA */
HAL_StatusTypeDef HAL_TIMEx_PWMN_Start_DMA(TIM_HandleTypeDef *htim, uint32_t Channel, uint32_t *pData, uint16_t Length);
HAL_StatusTypeDef HAL_TIMEx_PWMN_Stop_DMA(TIM_HandleTypeDef *htim, uint32_t Channel);
/**
  * @}
  */

/** @addtogroup TIMEx_Exported_Functions_Group4 Extended Timer Complementary One Pulse functions
  *  @brief    Timer Complementary One Pulse functions
  * @{
  */
/*  Timer Complementary One Pulse functions  **********************************/
/* Blocking mode: Polling */
HAL_StatusTypeDef HAL_TIMEx_OnePulseN_Start(TIM_HandleTypeDef *htim, uint32_t OutputChannel);
HAL_StatusTypeDef HAL_TIMEx_OnePulseN_Stop(TIM_HandleTypeDef *htim, uint32_t OutputChannel);

/* Non-Blocking mode: Interrupt */
HAL_StatusTypeDef HAL_TIMEx_OnePulseN_Start_IT(TIM_HandleTypeDef *htim, uint32_t OutputChannel);
HAL_StatusTypeDef HAL_TIMEx_OnePulseN_Stop_IT(TIM_HandleTypeDef *htim, uint32_t OutputChannel);
/**
  * @}
  */

/** @addtogroup TIMEx_Exported_Functions_Group5 Extended Peripheral Control functions
  *  @brief    Peripheral Control functions
  * @{
  */
/* Extended Control functions  ************************************************/
HAL_StatusTypeDef HAL_TIMEx_ConfigCommutEvent(TIM_HandleTypeDef *htim, uint32_t  InputTrigger,
    uint32_t  CommutationSource);
HAL_StatusTypeDef HAL_TIMEx_ConfigCommutEvent_IT(TIM_HandleTypeDef *htim, uint32_t  InputTrigger,
    uint32_t  CommutationSource);
HAL_StatusTypeDef HAL_TIMEx_ConfigCommutEvent_DMA(TIM_HandleTypeDef *htim, uint32_t  InputTrigger,
    uint32_t  CommutationSource);
HAL_StatusTypeDef HAL_TIMEx_MasterConfigSynchronization(TIM_HandleTypeDef *htim,
    TIM_MasterConfigTypeDef *sMasterConfig);
HAL_StatusTypeDef HAL_TIMEx_ConfigBreakDeadTime(TIM_HandleTypeDef *htim,
    TIM_BreakDeadTimeConfigTypeDef *sBreakDeadTimeConfig);
HAL_StatusTypeDef HAL_TIMEx_RemapConfig(TIM_HandleTypeDef *htim, uint32_t Remap);
HAL_StatusTypeDef  HAL_TIMEx_TISelection(TIM_HandleTypeDef *htim, uint32_t TISelection, uint32_t Channel);
HAL_StatusTypeDef HAL_TIMEx_ConfigDeadTime(TIM_HandleTypeDef *htim, uint32_t Deadtime);
/**
  * @}
  */

/** @addtogroup TIMEx_Exported_Functions_Group6 Extended Callbacks functions
  * @brief    Extended Callbacks functions
  * @{
  */
/* Extended Callback **********************************************************/
void HAL_TIMEx_CommutCallback(TIM_HandleTypeDef *htim);
void HAL_TIMEx_CommutBlockCpltCallback(TIM_HandleTypeDef *htim);
void HAL_TIMEx_CommutHalfBlockCpltCallback(TIM_HandleTypeDef *htim);
void HAL_TIMEx_BreakCallback(TIM_HandleTypeDef *htim);
void HAL_TIMEx_Break2Callback(TIM_HandleTypeDef *htim);
/**
  * @}
  */

/** @addtogroup TIMEx_Exported_Functions_Group7 Extended Peripheral State functions
  * @brief    Extended Peripheral State functions
  * @{
  */
/* Extended Peripheral State functions  ***************************************/
HAL_TIM_StateTypeDef HAL_TIMEx_HallSensor_GetState(TIM_HandleTypeDef *htim);
/**
  * @}
  */

/**
  * @}
  */
/* End of exported functions -------------------------------------------------*/

/* Private functions----------------------------------------------------------*/
/** @addtogroup TIMEx_Private_Functions TIM Extended Private Functions
  * @{
  */
#if (defined(DMAH) || defined(DMAX))
void TIMEx_DMAXCommutationCplt(DMAX_HandleTypeDef *hdma);
void TIMEx_DMAXCommutationBlockCplt(DMAX_HandleTypeDef *hdma);

void TIMEx_DMAHCommutationCplt(DMAH_HandleTypeDef *hdma);
void TIMEx_DMAHCommutationBlockCplt(DMAH_HandleTypeDef *hdma);
void TIMEx_DMAHCommutationHalfBlockCplt(DMAH_HandleTypeDef *hdma);
#endif
/**
  * @}
  */
/* End of private functions --------------------------------------------------*/

/**
  * @}
  */

/**
  * @}
  */

#ifdef __cplusplus
}
#endif


#endif /* __PY32H859_HAL_TIM_EX_H */

/************************ (C) COPYRIGHT Puya *****END OF FILE****/
