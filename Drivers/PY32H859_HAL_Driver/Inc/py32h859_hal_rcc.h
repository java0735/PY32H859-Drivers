/**
  ******************************************************************************
  * @file   py32h859_hal_rcc.h
  * @author  MCU Application Team
  * @brief   Header file of RCC HAL module.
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
#ifndef __PY32H859_HAL_RCC_H
#define __PY32H859_HAL_RCC_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "py32h859_hal_def.h"


/** @addtogroup PY32H859_HAL_Driver
  * @{
  */

/** @addtogroup RCC
  * @{
  */

/* Exported types ------------------------------------------------------------*/

/** @defgroup RCC_Exported_Types RCC Exported Types
  * @{
  */
  
/**
  * @brief  RCC PLL configuration structure definition
  */
typedef struct
{
  uint32_t PLLState;      /*!< PLLState: The new state of the PLL.
                              This parameter can be a value of @ref RCC_PLL_Config */

  uint32_t PLLSource;     /*!< PLLSource: PLL entry clock source.
                              This parameter must be a value of @ref RCC_PLL_Clock_Source */

  uint32_t PLLMUL;        /*!< PLLMUL: Multiplication factor for PLL VCO input clock
                               This parameter must be a number between Min_Data = 2 and Max_Data = 255   */

  uint32_t PLLPrediv;     /*!< The PLL Prediv factor value.
                               This parameter can be a value of @ref RCC_PLL_Prediv_Factor */

  uint32_t PLLPostdiv;    /*!< The PLL Postdiv factor value.
                               This parameter can be a value of @ref RCC_PLL_Postdiv_Factor */
  
  uint32_t PLLDSMState;   /*!< PLLDSMState: The new state of the PLL DSM.
                              This parameter can be a value of @ref RCC_PLL_DSM_Config */
  
  uint32_t PLLSSCState;   /*!< PLLSSCState: The new state of the PLL SSC.
                              This parameter can be a value of @ref RCC_PLL_SSC_Config */
  
  uint32_t PLLSSCModulationDepth;  /*!< PLLSSCModulationDepth: Modulation Depth for PLL spread spectrum
                                       This parameter must be a number between Min_Data = 0 and Max_Data = 0xFFFFFF   */
  
  uint32_t PLLSSCPeriod;  /*!< PLLSSCPeriod: Period for PLL spread spectrum
                              This parameter must be a number between Min_Data = 0 and Max_Data = 0x2FFF   */
  
  uint32_t PLLSSCDivFraction;  /*!< PLLSSCDivFraction: Divider ratio Fractional part for PLL
                                   This parameter must be a number between Min_Data = 0 and Max_Data = 0xFFFFFF   */
  
  uint32_t PLLSSCDSMOrder;  /*!< PLLSSCDSMOrder: Extend option for PLL spread spectrum
                              This parameter can be a value of @ref RCC_PLL_SSC_DSM_Order */

  uint32_t PLLSSCIntegralChargePumpDiv;  /*!< PLLSSCIntegralChargePumpDiv: Extend option for PLL spread spectrum
                              This parameter can be a value of @ref RCC_PLL_SSC_Integral_Charge_Pump */

  uint32_t PLLSSCProportionalChargePumpDiv;  /*!< PLLSSCProportionalChargePumpDiv: Extend option for PLL spread spectrum
                              This parameter can be a value of @ref RCC_PLL_SSC_Proportional_Charge_Pump */

  uint32_t PLLSSCFastLock;   /*!< PLLSSCFastLock: The new state of the PLL SSC fast lock.
                              This parameter can be a value of @ref RCC_PLL_SSC_Fast_Lock */
} RCC_PLLInitTypeDef;

/**
  * @brief  RCC Internal/External Oscillator (HSE, HSI, LSE , HSI48 and LSI) configuration structure definition
  */
typedef struct
{
  uint32_t OscillatorType;        /*!< The oscillators to be configured.
                                        This parameter can be a value of @ref RCC_Oscillator_Type */
#if defined(RCC_HSE_SUPPORT) 
  uint32_t HSEState;              /*!< The new state of the HSE.
                                       This parameter can be a value of @ref RCC_HSE_Config */

  uint32_t HSEFreq;               /*!< The frequency range of the HSE.
                                       This parameter can be a value of @ref RCC_HSE_Freq*/
#endif
#if defined(RCC_LSE_SUPPORT)
  uint32_t LSEState;              /*!<  The new state of the LSE.
                                        This parameter can be a value of @ref RCC_LSE_Config */

  uint32_t LSEDriver;             /*!< The driver factor of the LSE.
                                       This parameter can be a value of @ref RCC_LSE_Driver*/
#endif
  uint32_t HSIState;              /*!< The new state of the HSI.
                                       This parameter can be a value of @ref RCC_HSI_Config */
  
  uint32_t HSICalibrationValue;   /*!< The calibration value of the HSI (default is RCC_HSICALIBRATION_DEFAULT).
                                       This parameter must be a number between Min_Data = 0x00 and Max_Data = 0x7FF */

  uint32_t HSIDiv;                /*!< The division factor of HSI.
                                       This parameter can be a value of @ref RCC_HSI_Div */
                                       
  uint32_t HSI48State;            /*!< The new state of the HSI48.
                                       This parameter can be a value of @ref RCC_HSI48_Config */

  uint32_t HSI48CalibrationValue; /*!< The calibration value of the HSI48 (default is RCC_HSI48CALIBRATION_DEFAULT).
                                       This parameter must be a number between Min_Data = 0x00 and Max_Data = 0x1FFF */
  
  uint32_t HSI48TemperatureCoefficient; /*!< The temperature coefficient of the HSI48.
                                       This parameter can be a value of @ref RCC_HSI48_TC */
  
  uint32_t LSIState;              /*!<  The new state of the LSI.
                                        This parameter can be a value of @ref RCC_LSI_Config */

  RCC_PLLInitTypeDef PLL;         /*!< PLL structure parameters */

} RCC_OscInitTypeDef;

/**
  * @brief  RCC System, AHB and APB busses clock configuration structure definition
  */
typedef struct
{
  uint32_t ClockType;             /*!< The clock to be configured.
                                       This parameter can be a value of @ref RCC_System_Clock_Type */

  uint32_t SYSCLKSource;          /*!< The clock source (SYSCLK) used as system clock.
                                       This parameter can be a value of @ref RCC_System_Clock_Source */

  uint32_t BUSCLKDivider;         /*!< The BUS clock (BUSCLK) divider. This clock is derived from the system clock (SYSCLK).
                                       This parameter must be a number between Min_Data = 1 and Max_Data = 256   */

  uint32_t FLASHCLKDivider;       /*!< The Flash clock divider. This clock is derived from the BUS clock (BUSCLK).
                                       This parameter must be a number between Min_Data = 1 and Max_Data = 128   */
  
  uint32_t AHBCLKDivider;         /*!< The AHB clock (HCLK) divider. This clock is derived from the BUS clock (BUSCLK).
                                       This parameter must be a number between Min_Data = 1 and Max_Data = 16   */
  
  uint32_t APB1CLKDivider;        /*!< The APB clock (PCLK1) divider. This clock is derived from the AHB clock (HCLK).
                                       This parameter must be a number between Min_Data = 1 and Max_Data = 256
                                       odd division factors are not allowed(except for 1)                          */
  
  uint32_t APB2CLKDivider;        /*!< The APB clock (PCLK2) divider. This clock is derived from the AHB clock (HCLK).
                                       This parameter must be a number between Min_Data = 1 and Max_Data = 256
                                       odd division factors are not allowed(except for 1)                          */
  
  uint32_t APB3CLKDivider;        /*!< The APB clock (PCLK3) divider. This clock is derived from the AHB clock (HCLK).
                                       This parameter must be a number between Min_Data = 1 and Max_Data = 256
                                       odd division factors are not allowed(except for 1)                          */
  
  uint32_t APB4CLKDivider;        /*!< The APB clock (PCLK4) divider. This clock is derived from the AHB clock (HCLK).
                                       This parameter must be a number between Min_Data = 1 and Max_Data = 256
                                       odd division factors are not allowed(except for 1)                          */
} RCC_ClkInitTypeDef;

/**
  * @}
  */

/* Exported constants --------------------------------------------------------*/
/** @defgroup RCC_Exported_Constants RCC Exported Constants
  * @{
  */

/** @defgroup RCC_PLL_Clock_Source PLL Clock Source
  * @{
  */
#define RCC_PLLSOURCE_HSI           0x00000000U                        /*!< HSI clock selected as PLL entry clock source */
#define RCC_PLLSOURCE_HSE           RCC_PLLCFGR_PLLSRC                 /*!< HSE clock selected as PLL entry clock source */
/**
  * @}
  */

/** @defgroup RCC_Oscillator_Type Oscillator Type
  * @{
  */
#define RCC_OSCILLATORTYPE_NONE            0x00000000U
#if defined(RCC_HSE_SUPPORT) 
#define RCC_OSCILLATORTYPE_HSE             0x00000001U
#endif
#define RCC_OSCILLATORTYPE_HSI             0x00000002U
#if defined(RCC_LSE_SUPPORT)
#define RCC_OSCILLATORTYPE_LSE             0x00000004U
#endif
#define RCC_OSCILLATORTYPE_LSI             0x00000008U
#define RCC_OSCILLATORTYPE_HSI48           0x00000010U
/**
  * @}
  */

/** @defgroup RCC_HSE_Config HSE Config
  * @{
  */
#define RCC_HSE_OFF                      0x00000000U                                /*!< HSE clock deactivation */
#define RCC_HSE_ON                       RCC_CR_HSEON                               /*!< HSE clock activation */
#define RCC_HSE_BYPASS                   ((uint32_t)(RCC_CR_HSEBYP | RCC_CR_HSEON)) /*!< External clock source for HSE clock */
/**
  * @}
  */

/** @defgroup RCC_HSE_Freq HSE Config
  * @{
  */
#define RCC_HSE_4_8MHz                 0x00000000U                                 /*!< HSE low drive capability */
#define RCC_HSE_8_16MHz                RCC_ECSCR_HSEDRV_0                          /*!< HSE medium drive capability */
#define RCC_HSE_16_24MHz               RCC_ECSCR_HSEDRV_1                          /*!< HSE hign drive capability */
#define RCC_HSE_24_32MHz               RCC_ECSCR_HSEDRV                            /*!< HSE very high drive capability */
/**
  * @}
  */

/** @defgroup RCC_HSE_STARTUP HSE settling time Config
  * @{
  */
#define RCC_HSE_STARTUP_NONE         ((uint32_t)(RCC_ECSCR_HSERDYSEL_1 | RCC_ECSCR_HSERDYSEL_0))
#define RCC_HSE_STARTUP_LOW          RCC_ECSCR_HSERDYSEL_0
#define RCC_HSE_STARTUP_MEDIUM       0x00000000U
#define RCC_HSE_STARTUP_HIGH         RCC_ECSCR_HSERDYSEL_1
/**
  * @}
  */
#if defined(RCC_LSE_SUPPORT)
/** @defgroup RCC_LSE_Config LSE Config
  * @{
  */
#define RCC_LSE_OFF                      (RCC_BDCR_LSEEN_3 | RCC_BDCR_LSEEN_1)       /*!< LSE clock deactivation */
#define RCC_LSE_ON                       (RCC_BDCR_LSEEN_2 | RCC_BDCR_LSEEN_0)       /*!< LSE clock activation */
#define RCC_LSE_BYPASS                   ((uint32_t)(RCC_BDCR_LSEBYP | RCC_LSE_ON))  /*!< External clock source for LSE clock */
/**
  * @}
  */
/** @defgroup RCC_LSE_Driver LSE Config
  * @{
  */
#define RCC_LSEDRIVE_LOW                 0x00000000U                                          /*!< LSE low drive capability */
#define RCC_LSEDRIVE_MEDIUM              RCC_BDCR_LSEDRV_0                                    /*!< LSE medium drive capability */
#define RCC_LSEDRIVE_HIGH                RCC_BDCR_LSEDRV_1                                    /*!< LSE high drive capability */
#define RCC_LSEDRIVE_VERY_HIGH           ((uint32_t)(RCC_BDCR_LSEDRV_1 | RCC_BDCR_LSEDRV_0))  /*!< LSE vrey high drive capability */
/**
  * @}
  */

/** @defgroup RCC_LSE_STARTUP LSE settling time Config
  * @{
  */
#define RCC_LSE_STARTUP_NONE         ((uint32_t)(RCC_BDCR_LSERDYSEL_1 | RCC_BDCR_LSERDYSEL_0))
#define RCC_LSE_STARTUP_LOW          RCC_BDCR_LSERDYSEL_0
#define RCC_LSE_STARTUP_MEDIUM       0x00000000U
#define RCC_LSE_STARTUP_HIGH         RCC_BDCR_LSERDYSEL_1
/**
  * @}
  */
#endif
/** @defgroup RCC_HSI_Config HSI Config
  * @{
  */
#define RCC_HSI_OFF                      0x00000000U            /*!< HSI clock deactivation */
#define RCC_HSI_ON                       RCC_CR_HSION           /*!< HSI clock activation */
#define RCC_HSICALIBRATION_DEFAULT       0x10U                  /*!< Default HSI calibration trimming value */
/**
  * @}
  */
  
/** @defgroup RCC_HSI_Div HSI Div
  * @{
  */
#define RCC_HSI_DIV1                   0x00000000U                                        /*!< HSI clock is not divided */
#define RCC_HSI_DIV2                   RCC_CR_HSIDIV_0                                    /*!< HSI clock is divided by 2 */
#define RCC_HSI_DIV4                   RCC_CR_HSIDIV_1                                    /*!< HSI clock is divided by 4 */
#define RCC_HSI_DIV8                   (RCC_CR_HSIDIV_1|RCC_CR_HSIDIV_0)                  /*!< HSI clock is divided by 8 */
#define RCC_HSI_DIV16                  RCC_CR_HSIDIV_2                                    /*!< HSI clock is divided by 16 */
#define RCC_HSI_DIV32                  (RCC_CR_HSIDIV_2|RCC_CR_HSIDIV_0)                  /*!< HSI clock is divided by 32 */
#define RCC_HSI_DIV64                  (RCC_CR_HSIDIV_2|RCC_CR_HSIDIV_1)                  /*!< HSI clock is divided by 64 */
#define RCC_HSI_DIV128                 (RCC_CR_HSIDIV_2|RCC_CR_HSIDIV_1|RCC_CR_HSIDIV_0)  /*!< HSI clock is divided by 128 */
/**
  * @}
  */

/** @defgroup RCC_LSI_Config LSI Config
  * @{
  */
#define RCC_LSI_OFF                      0x00000000U              /*!< LSI clock deactivation */
#define RCC_LSI_ON                       RCC_BDCR_LSION           /*!< LSI clock activation */
/**
  * @}
  */

/** @defgroup RCC_HSI48_Config HSI48 Config
  * @{
  */
#define RCC_HSI48_OFF                      0x00000000U              /*!< HSI48 clock deactivation */
#define RCC_HSI48_ON                       RCC_CRRCR_HSI48ON        /*!< HSI48 clock activation */
#define RCC_HSI48CALIBRATION_DEFAULT       0x40U                    /*!< Default HSI calibration trimming value */
/**
  * @}
  */
  
/** @defgroup RCC_HSI48_TC HSI48 TC
  * @{
  */
#define RCC_HSI48_TC_NONE                      0x00000000U
#define RCC_HSI48_TC1                          RCC_CRRCR_HSI48TCSEL_0
#define RCC_HSI48_TC2                          RCC_CRRCR_HSI48TCSEL_1
#define RCC_HSI48_TC3                          (RCC_CRRCR_HSI48TCSEL_1 | RCC_CRRCR_HSI48TCSEL_0)
#define RCC_HSI48_TC4                          RCC_CRRCR_HSI48TCSEL_2
#define RCC_HSI48_TC5                          (RCC_CRRCR_HSI48TCSEL_2 | RCC_CRRCR_HSI48TCSEL_0)
#define RCC_HSI48_TC6                          (RCC_CRRCR_HSI48TCSEL_2 | RCC_CRRCR_HSI48TCSEL_1)
#define RCC_HSI48_TC7                          (RCC_CRRCR_HSI48TCSEL_2 | RCC_CRRCR_HSI48TCSEL_1 | RCC_CRRCR_HSI48TCSEL_0)
/**
  * @}
  */

/** @defgroup RCC_PLL_Config PLL Config
  * @{
  */
#define RCC_PLL_NONE                      0x00000000U  /*!< PLL is not configured */
#define RCC_PLL_OFF                       0x00000001U  /*!< PLL deactivation */
#define RCC_PLL_ON                        0x00000002U  /*!< PLL activation */
/**
  * @}
  */

/** @defgroup RCC_PLL_SSC_Config PLL SSC Config
  * @{
  */
#define RCC_PLL_SSC_OFF                   0x00000000U       /*!< PLL SSC is not configured */
#define RCC_PLL_SSC_ON                    RCC_PLLCR1_SSCEN  /*!< PLL SSC deactivation */
/**
  * @}
  */
  
/** @defgroup RCC_PLL_DSM_Config PLL DSM Config
  * @{
  */
#define RCC_PLL_DSM_ON                    0x00000000U        /*!< PLL DSM deactivation */
#define RCC_PLL_DSM_BYPASS                RCC_PLLCR2_DSMBYP  /*!< PLL DSM Bypass */
/**
  * @}
  */

/** @defgroup RCC_System_Clock_Type System Clock Type
  * @{
  */
#define RCC_CLOCKTYPE_SYSCLK             0x00000001U /*!< SYSCLK to configure */
#define RCC_CLOCKTYPE_BUSCLK             0x00000002U /*!< BUSCLK to configure */
#define RCC_CLOCKTYPE_HCLK               0x00000004U /*!< HCLK to configure */
#define RCC_CLOCKTYPE_PCLK1              0x00000008U /*!< PCLK1 to configure */
#define RCC_CLOCKTYPE_PCLK2              0x00000010U /*!< PCLK2 to configure */
#define RCC_CLOCKTYPE_PCLK3              0x00000020U /*!< PCLK3 to configure */
#define RCC_CLOCKTYPE_PCLK4              0x00000040U /*!< PCLK4 to configure */
#define RCC_CLOCKTYPE_FLASHCLK           0x00000080U /*!< FLASH to configure */
/**
  * @}
  */

/** @defgroup RCC_System_Clock_Source System Clock Source
  * @{
  */
#define RCC_SYSCLKSOURCE_HSISYS   RCC_CFGR_SW_HSISYS         /*!< HSISYS used as system clock */
#if defined(RCC_HSE_SUPPORT) 
#define RCC_SYSCLKSOURCE_HSE      RCC_CFGR_SW_HSE            /*!< HSE used as system clock */
#endif
#define RCC_SYSCLKSOURCE_PLLCLK   RCC_CFGR_SW_PLL            /*!< PLL used as system clock */
/**
  * @}
  */

/** @defgroup RCC_System_Clock_Source_Status System Clock Source Status
  * @{
  */
#define RCC_SYSCLKSOURCE_STATUS_HSISYS   RCC_CFGR_SWS_HSISYS         /*!< HSISYS used as system clock */
#if defined(RCC_HSE_SUPPORT) 
#define RCC_SYSCLKSOURCE_STATUS_HSE      RCC_CFGR_SWS_HSE            /*!< HSE used as system clock */
#endif
#define RCC_SYSCLKSOURCE_STATUS_PLLCLK   RCC_CFGR_SWS_PLL            /*!< PLL used as system clock */
/**
  * @}
  */

/** @defgroup RCC_PLL_Prediv_Factor PLL Prediv Factor
  * @{
  */
#define RCC_PLL_PREDIV_DIV1             0x00000000U
#define RCC_PLL_PREDIV_DIV2             RCC_PLLCFGR_PLLPREDIV_0
#define RCC_PLL_PREDIV_DIV4             RCC_PLLCFGR_PLLPREDIV_1
#define RCC_PLL_PREDIV_DIV8             (RCC_PLLCFGR_PLLPREDIV_1 | RCC_PLLCFGR_PLLPREDIV_0)
/**
  * @}
  */

/** @defgroup RCC_PLL_Postdiv_Factor PLL Postdiv Factor
  * @{
  */
#define RCC_PLL_POSTDIV_DIV1            0x00000000U
#define RCC_PLL_POSTDIV_DIV2            RCC_PLLCFGR_PLLPOSTDIV_0
#define RCC_PLL_POSTDIV_DIV4            RCC_PLLCFGR_PLLPOSTDIV_1
#define RCC_PLL_POSTDIV_DIV8            (RCC_PLLCFGR_PLLPOSTDIV_1 | RCC_PLLCFGR_PLLPOSTDIV_0)
/**
  * @}
  */

/** @defgroup RCC_PLL_SSC_DSM_Order PLL SSC DSM Order
  * @{
  */
#define RCC_PLL_SSC_DSM_ORDER_2ND            0x00000000U
#define RCC_PLL_SSC_DSM_ORDER_3RD            RCC_PLLCR1_PLLOP_0
/**
  * @}
  */

/** @defgroup RCC_PLL_SSC_Fast_Lock PLL SSC Fast Lock
  * @{
  */
#define RCC_PLL_SSC_FAST_LOCK_DISABLE        0x00000000U
#define RCC_PLL_SSC_FAST_LOCK_ENABLE         RCC_PLLCR1_PLLOP_1
/**
  * @}
  */

/** @defgroup RCC_PLL_SSC_Integral_Charge_Pump PLL SSC Integral Charge Pump
  * @{
  */
#define RCC_PLL_INTEGRAL_CHARGE_PUMP_LI_DIV1  0x00000000U
#define RCC_PLL_INTEGRAL_CHARGE_PUMP_LI_DIV2  RCC_PLLCR1_PLLOP_2
#define RCC_PLL_INTEGRAL_CHARGE_PUMP_LI_DIV3  RCC_PLLCR1_PLLOP_3
#define RCC_PLL_INTEGRAL_CHARGE_PUMP_LI_DIV4  (RCC_PLLCR1_PLLOP_3 | RCC_PLLCR1_PLLOP_2)
/**
  * @}
  */

/** @defgroup RCC_PLL_SSC_Proportional_Charge_Pump RCC PLL SSC Proportional Charge Pump
  * @{
  */
#define RCC_PLL_PROPORTIONAL_CHARGE_PUMP_LP_DIV4  0x00000000U
#define RCC_PLL_PROPORTIONAL_CHARGE_PUMP_LP_DIV2  RCC_PLLCR1_PLLOP_4
/**
  * @}
  */

/** @defgroup RCC_RTC_Clock_Source RTC Clock Source
  * @{
  */
#define RCC_RTCCLKSOURCE_NONE            0x00000000U              /*!< No clock */
#if defined(RCC_LSE_SUPPORT)
#define RCC_RTCCLKSOURCE_LSE             RCC_BDCR_RTCSEL_0        /*!< LSE oscillator clock used as RTC clock */
#endif
#define RCC_RTCCLKSOURCE_LSI             RCC_BDCR_RTCSEL_1        /*!< LSI oscillator clock used as RTC clock */
#if defined(RCC_HSE_SUPPORT) 
#define RCC_RTCCLKSOURCE_HSE_DIV32       (RCC_BDCR_RTCSEL_1 | RCC_BDCR_RTCSEL_0)      /*!< HSE oscillator clock divided by 32 used as RTC clock */
#endif
/**
  * @}
  */

/** @defgroup RCC_IWDG_Clock_Source IWDG Clock Source
  * @{
  */
#define RCC_IWDGCLKSOURCE_LSI            0x00000000U              /*!< LSI oscillator clock used as IWDG clock */
#if defined(RCC_LSE_SUPPORT) 
#define RCC_IWDGCLKSOURCE_LSE            RCC_BDCR_IWDGSEL         /*!< LSE oscillator clock used as IWDG clock */
#endif
/**
  * @}
  */

/** @defgroup RCC_MCO_Index MCO Index
  * @{
  */
#define RCC_MCO1_PA8                    (0x00000001U)
#define RCC_MCO1_PF5                    (0x00000002U)
#define RCC_MCO2_PC9                    (0x00000003U)
/**
  * @}
  */
  
/** @defgroup RCCEx_MCOx_Clock_Source MCOx Clock Source
  * @{
  */
#define RCC_MCOSOURCE_NOCLOCK         0x00000000U                                /*!< MCO output disabled, no clock on MCO */
#define RCC_MCOSOURCE_SYSCLK          RCC_CFGR2_MCO2SEL_0                        /*!< SYSCLK selection as MCO source */
#define RCC_MCOSOURCE_HSI10M          RCC_CFGR2_MCO2SEL_1
#define RCC_MCOSOURCE_HSI             (RCC_CFGR2_MCO2SEL_1| RCC_CFGR2_MCO2SEL_0) /*!< HSI selection as MCO source */
#if defined(RCC_HSE_SUPPORT) 
#define RCC_MCOSOURCE_HSE             RCC_CFGR2_MCO2SEL_2                        /*!< HSE selection as MCO source */
#endif
#define RCC_MCOSOURCE_PLLCLK          (RCC_CFGR2_MCO2SEL_2|RCC_CFGR2_MCO2SEL_0)  /*!< PLLCLK selection as MCO source */
#define RCC_MCOSOURCE_LSI             (RCC_CFGR2_MCO2SEL_2|RCC_CFGR2_MCO2SEL_1)  /*!< LSI selection as MCO source */
#if defined(RCC_LSE_SUPPORT)
#define RCC_MCOSOURCE_LSE             (RCC_CFGR2_MCO2SEL_2|RCC_CFGR2_MCO2SEL_1|RCC_CFGR2_MCO2SEL_0) /*!< LSE selection as MCO source */
#endif
#define RCC_MCOSOURCE_BUSCLK          (RCC_CFGR2_MCO2SEL_3)
#define RCC_MCOSOURCE_HCLK1           (RCC_CFGR2_MCO2SEL_3|RCC_CFGR2_MCO2SEL_0)
#define RCC_MCOSOURCE_HCLK2           (RCC_CFGR2_MCO2SEL_3|RCC_CFGR2_MCO2SEL_1)
#define RCC_MCOSOURCE_PCLK1           (RCC_CFGR2_MCO2SEL_3|RCC_CFGR2_MCO2SEL_1|RCC_CFGR2_MCO2SEL_0)
#define RCC_MCOSOURCE_PCLK2           (RCC_CFGR2_MCO2SEL_3|RCC_CFGR2_MCO2SEL_2)
#define RCC_MCOSOURCE_PCLK3           (RCC_CFGR2_MCO2SEL_3|RCC_CFGR2_MCO2SEL_2|RCC_CFGR2_MCO2SEL_0)
#define RCC_MCOSOURCE_PCLK4           (RCC_CFGR2_MCO2SEL_3|RCC_CFGR2_MCO2SEL_2|RCC_CFGR2_MCO2SEL_1)
#define RCC_MCOSOURCE_HSI48M          (RCC_CFGR2_MCO2SEL_3|RCC_CFGR2_MCO2SEL_2|RCC_CFGR2_MCO2SEL_1|RCC_CFGR2_MCO2SEL_0)
/**
  * @}
  */
  
/** @defgroup RCC_MCOx_Clock_Prescaler MCOx Clock Prescaler
  * @{
  */
#define RCC_MCODIV_1                   (0x00000000U)                                                                       /*!< MCO not divided */
#define RCC_MCODIV_2                   (RCC_CFGR2_MCO2PRE_0)                                                               /*!< MCO divided by 2 */
#define RCC_MCODIV_4                   (RCC_CFGR2_MCO2PRE_1)                                                               /*!< MCO divided by 4 */
#define RCC_MCODIV_8                   (RCC_CFGR2_MCO2PRE_1 | RCC_CFGR2_MCO2PRE_0)                                         /*!< MCO divided by 8 */
#define RCC_MCODIV_16                  (RCC_CFGR2_MCO2PRE_2)                                                               /*!< MCO divided by 16 */
#define RCC_MCODIV_32                  (RCC_CFGR2_MCO2PRE_2 | RCC_CFGR2_MCO2PRE_0)                                         /*!< MCO divided by 32 */
#define RCC_MCODIV_64                  (RCC_CFGR2_MCO2PRE_2 | RCC_CFGR2_MCO2PRE_1)                                         /*!< MCO divided by 64 */
#define RCC_MCODIV_128                 (RCC_CFGR2_MCO2PRE_2 | RCC_CFGR2_MCO2PRE_1 | RCC_CFGR2_MCO2PRE_0)                   /*!< MCO divided by 128 */
#define RCC_MCODIV_256                 (RCC_CFGR2_MCO2PRE_3)                                                               /*!< MCO divided by 256 */
#define RCC_MCODIV_512                 (RCC_CFGR2_MCO2PRE_3 | RCC_CFGR2_MCO2PRE_0)                                         /*!< MCO divided by 512 */
#define RCC_MCODIV_1024                (RCC_CFGR2_MCO2PRE_3 | RCC_CFGR2_MCO2PRE_1)                                         /*!< MCO divided by 1024 */
/**
  * @}
  */

/** @defgroup RCC_Interrupt Interrupts
  * @{
  */
#define RCC_IT_LSIRDY                    RCC_CIFR_LSIRDYF   /*!< LSI Ready Interrupt flag */
#if defined(RCC_LSE_SUPPORT)
#define RCC_IT_LSERDY                    RCC_CIFR_LSERDYF   /*!< LSE Ready Interrupt flag */
#define RCC_IT_LSECSS                    RCC_CIFR_LSECSSF   /*!< LSE Clock Security System Interrupt flag */
#endif
#define RCC_IT_HSIRDY                    RCC_CIFR_HSIRDYF   /*!< HSI Ready Interrupt flag */
#if defined(RCC_HSE_SUPPORT) 
#define RCC_IT_HSERDY                    RCC_CIFR_HSERDYF   /*!< HSE Ready Interrupt flag */
#define RCC_IT_CSS                       RCC_CIFR_CSSF      /*!< Clock Security System Interrupt flag */
#endif
#define RCC_IT_PLLRDY                    RCC_CIFR_PLLRDYF   /*!< PLL Ready Interrupt flag */
#define RCC_IT_HSI48RDY                  RCC_CIFR_HSI48RDYF /*!< HSI48 Ready Interrupt flag */
/**
  * @}
  */

/** @defgroup RCC_Flag Flags
  *        Elements values convention: XXXYYYYYb
  *           - YYYYY  : Flag position in the register
  *           - XXX  : Register index
  *                 - 001: CR register
  *                 - 010: BDCR register
  *                 - 011: CSR register
  *                 - 100: CRRCR register
  * @{
  */
/* Flags in the CR register */
#define RCC_FLAG_HSIRDY                  ((CR_REG_INDEX << 5U) | RCC_CR_HSIRDY_Pos) /*!< Internal High Speed clock ready flag */
#if defined(RCC_HSE_SUPPORT) 
#define RCC_FLAG_HSERDY                  ((CR_REG_INDEX << 5U) | RCC_CR_HSERDY_Pos) /*!< External High Speed clock ready flag */
#endif
#define RCC_FLAG_PLLRDY                  ((CR_REG_INDEX << 5U) | RCC_CR_PLLRDY_Pos) /*!< PLL clock ready flag */

/* Flags in the BDCR register */
#if defined(RCC_LSE_SUPPORT)
#define RCC_FLAG_LSERDY                  ((BDCR_REG_INDEX << 5U) | RCC_BDCR_LSERDY_Pos)  /*!< External Low Speed oscillator Ready */
#define RCC_FLAG_LSECSSD                 ((BDCR_REG_INDEX << 5U) | RCC_BDCR_LSECSSD_Pos) /*!< LSE Clock Security System Interrupt flag */
#endif
#define RCC_FLAG_LSIRDY                  ((BDCR_REG_INDEX << 5U) | RCC_BDCR_LSIRDY_Pos)  /*!< Internal Low Speed oscillator Ready */

/* Flags in the CSR register */
#define RCC_FLAG_DSIRST                  ((CSR_REG_INDEX << 5U) | RCC_CSR_DSIRSTF_Pos)    /*!< DSI reset flag */
#define RCC_FLAG_MEDIARST                ((CSR_REG_INDEX << 5U) | RCC_CSR_MEDIARSTF_Pos)  /*!< MEDIA reset flag */
#define RCC_FLAG_USBHSRST                ((CSR_REG_INDEX << 5U) | RCC_CSR_USBHSRSTF_Pos)  /*!< USBHS reset flag */
#define RCC_FLAG_PERIRST                 ((CSR_REG_INDEX << 5U) | RCC_CSR_PERIRSTF_Pos)   /*!< PERI reset flag */
#define RCC_FLAG_BORRST                  ((CSR_REG_INDEX << 5U) | RCC_CSR_BORRSTF_Pos)    /*!< BOR reset flag */
#define RCC_FLAG_OBLRRST                 ((CSR_REG_INDEX << 5U) | RCC_CSR_OBLRSTF_Pos)    /*!< Option byte loader reset flag */
#define RCC_FLAG_PINRST                  ((CSR_REG_INDEX << 5U) | RCC_CSR_PINRSTF_Pos)    /*!< PIN reset flag reset flag*/
#define RCC_FLAG_PORRST                  ((CSR_REG_INDEX << 5U) | RCC_CSR_PORRSTF_Pos)    /*!< POR reset flag */
#define RCC_FLAG_SFTRST                  ((CSR_REG_INDEX << 5U) | RCC_CSR_SFTRSTF_Pos)    /*!< Software Reset flag */
#define RCC_FLAG_IWDGRST                 ((CSR_REG_INDEX << 5U) | RCC_CSR_IWDGRSTF_Pos)   /*!< Independent Watchdog reset flag */
#define RCC_FLAG_WWDGRST                 ((CSR_REG_INDEX << 5U) | RCC_CSR_WWDGRSTF_Pos)   /*!< Window watchdog reset flag */
#define RCC_FLAG_LPWRRST                 ((CSR_REG_INDEX << 5U) | RCC_CSR_LPWRRSTF_Pos)   /*!< Low-Power reset flag */

/* Flags in the CRRCR register */
#define RCC_FLAG_HSI48RDY                ((CRRCR_REG_INDEX << 5U) | RCC_CRRCR_HSI48RDY_Pos) /*!< HSI48 clock ready flag */
/**
  * @}
  */

/**
  * @}
  */

/* Exported macro ------------------------------------------------------------*/

/** @defgroup RCC_Exported_Macros RCC Exported Macros
  * @{
  */

/** @defgroup RCC_Peripheral_Clock_Enable_Disable Peripheral Clock Enable Disable
  * @brief  Enable or disable the AHB1 peripheral clock.
  * @note   After reset, the peripheral clock (used for registers read/write access)
  *         is disabled and the application software has to enable this clock before
  *         using it.
  * @{
  */
#define __HAL_RCC_DMAX_CLK_ENABLE()  do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->AHBENR, RCC_AHBENR_DMAXEN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->AHBENR, RCC_AHBENR_DMAXEN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)
                                      
#define __HAL_RCC_DMAH_CLK_ENABLE()  do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->AHBENR, RCC_AHBENR_DMAHEN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->AHBENR, RCC_AHBENR_DMAHEN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)
                                      
#define __HAL_RCC_SMC_CLK_ENABLE()  do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->AHBENR, RCC_AHBENR_SMCEN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->AHBENR, RCC_AHBENR_SMCEN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)
                                      
#define __HAL_RCC_OSPI_CLK_ENABLE()  do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->AHBENR, RCC_AHBENR_OSPIEN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->AHBENR, RCC_AHBENR_OSPIEN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)
                                      
#define __HAL_RCC_SDMMC_CLK_ENABLE()  do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->AHBENR, RCC_AHBENR_SDMMCEN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->AHBENR, RCC_AHBENR_SDMMCEN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)
                                      
#define __HAL_RCC_OPIPSRAM1_CLK_ENABLE()  do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->AHBENR, RCC_AHBENR_OPIPSRAM1EN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->AHBENR, RCC_AHBENR_OPIPSRAM1EN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)
                                      
#define __HAL_RCC_OPIPSRAM2_CLK_ENABLE()  do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->AHBENR, RCC_AHBENR_OPIPSRAM2EN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->AHBENR, RCC_AHBENR_OPIPSRAM2EN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)
                                      
#define __HAL_RCC_SE_CLK_ENABLE()  do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->AHBENR, RCC_AHBENR_SEEN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->AHBENR, RCC_AHBENR_SEEN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)
                                      
#define __HAL_RCC_FLASH_CLK_ENABLE()  do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->AHBENR, RCC_AHBENR_FLASHEN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->AHBENR, RCC_AHBENR_FLASHEN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)
                                      
#define __HAL_RCC_SRAM_CLK_ENABLE()  do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->AHBENR, RCC_AHBENR_SRAMEN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->AHBENR, RCC_AHBENR_SRAMEN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)
                                      
#define __HAL_RCC_DMC_CLK_ENABLE()  do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->AHBENR, RCC_AHBENR_DMCEN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->AHBENR, RCC_AHBENR_DMCEN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)
                                      
#define __HAL_RCC_ETH_CLK_ENABLE()  do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->AHBENR, RCC_AHBENR_ETHEN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->AHBENR, RCC_AHBENR_ETHEN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)
                                      
#define __HAL_RCC_CRC_CLK_ENABLE()  do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->AHBENR, RCC_AHBENR_CRCEN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->AHBENR, RCC_AHBENR_CRCEN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)
                                      
#define __HAL_RCC_USBFS_CLK_ENABLE()  do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->AHBENR, RCC_AHBENR_USBFSEN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->AHBENR, RCC_AHBENR_USBFSEN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)
                                      
#define __HAL_RCC_USBHS_CLK_ENABLE()  do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->AHBENR, RCC_AHBENR_USBHSEN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->AHBENR, RCC_AHBENR_USBHSEN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)
                                      
#define __HAL_RCC_JPEG_CLK_ENABLE()  do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->AHBENR, RCC_AHBENR_JPEGEN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->AHBENR, RCC_AHBENR_JPEGEN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)
                                      
#define __HAL_RCC_CAMSNS_CLK_ENABLE()  do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->AHBENR, RCC_AHBENR_CAMSNSEN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->AHBENR, RCC_AHBENR_CAMSNSEN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)
                                      
#define __HAL_RCC_DCMI_CLK_ENABLE()  do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->AHBENR, RCC_AHBENR_DCMIEN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->AHBENR, RCC_AHBENR_DCMIEN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)
                                      
#define __HAL_RCC_GPU2D_CLK_ENABLE()  do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->AHBENR, RCC_AHBENR_GPU2DEN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->AHBENR, RCC_AHBENR_GPU2DEN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)
                                      
#define __HAL_RCC_DC_CLK_ENABLE()  do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->AHBENR, RCC_AHBENR_DCEN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->AHBENR, RCC_AHBENR_DCEN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)
                                      
#define __HAL_RCC_DSI_CLK_ENABLE()  do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->AHBENR, RCC_AHBENR_DSIEN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->AHBENR, RCC_AHBENR_DSIEN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)
                                      
#define __HAL_RCC_BKPRAM_CLK_ENABLE()  do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->AHBENR, RCC_AHBENR_BKPRAMEN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->AHBENR, RCC_AHBENR_BKPRAMEN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)
                                      
#define __HAL_RCC_ETHRX_CLK_ENABLE()  do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->AHBENR, RCC_AHBENR_ETHRXEN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->AHBENR, RCC_AHBENR_ETHRXEN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)
                                      
#define __HAL_RCC_ETHTX_CLK_ENABLE()  do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->AHBENR, RCC_AHBENR_ETHTXEN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->AHBENR, RCC_AHBENR_ETHTXEN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)
                                      
#define __HAL_RCC_OTFDEC_CLK_ENABLE()  do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->AHBENR, RCC_AHBENR_OTFDECEN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->AHBENR, RCC_AHBENR_OTFDECEN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)
                                      
#define __HAL_RCC_DMAX_CLK_DISABLE()      (RCC->AHBENR &= ~(RCC_AHBENR_DMAXEN))
#define __HAL_RCC_DMAH_CLK_DISABLE()      (RCC->AHBENR &= ~(RCC_AHBENR_DMAHEN))
#define __HAL_RCC_SMC_CLK_DISABLE()       (RCC->AHBENR &= ~(RCC_AHBENR_SMCEN))
#define __HAL_RCC_OSPI_CLK_DISABLE()      (RCC->AHBENR &= ~(RCC_AHBENR_OSPIEN))
#define __HAL_RCC_SDMMC_CLK_DISABLE()     (RCC->AHBENR &= ~(RCC_AHBENR_SDMMCEN))
#define __HAL_RCC_OPIPSRAM1_CLK_DISABLE() (RCC->AHBENR &= ~(RCC_AHBENR_OPIPSRAM1EN))
#define __HAL_RCC_OPIPSRAM2_CLK_DISABLE() (RCC->AHBENR &= ~(RCC_AHBENR_OPIPSRAM2EN))
#define __HAL_RCC_SE_CLK_DISABLE()        (RCC->AHBENR &= ~(RCC_AHBENR_SEEN))
#define __HAL_RCC_FLASH_CLK_DISABLE()     (RCC->AHBENR &= ~(RCC_AHBENR_FLASHEN))
#define __HAL_RCC_SRAM_CLK_DISABLE()      (RCC->AHBENR &= ~(RCC_AHBENR_SRAMEN))
#define __HAL_RCC_DMC_CLK_DISABLE()       (RCC->AHBENR &= ~(RCC_AHBENR_DMCEN))
#define __HAL_RCC_ETH_CLK_DISABLE()       (RCC->AHBENR &= ~(RCC_AHBENR_ETHEN))
#define __HAL_RCC_CRC_CLK_DISABLE()       (RCC->AHBENR &= ~(RCC_AHBENR_CRCEN))
#define __HAL_RCC_USBFS_CLK_DISABLE()     (RCC->AHBENR &= ~(RCC_AHBENR_USBFSEN))
#define __HAL_RCC_USBHS_CLK_DISABLE()     (RCC->AHBENR &= ~(RCC_AHBENR_USBHSEN))
#define __HAL_RCC_JPEG_CLK_DISABLE()      (RCC->AHBENR &= ~(RCC_AHBENR_JPEGEN))
#define __HAL_RCC_CAMSNS_CLK_DISABLE()    (RCC->AHBENR &= ~(RCC_AHBENR_CAMSNSEN))
#define __HAL_RCC_DCMI_CLK_DISABLE()      (RCC->AHBENR &= ~(RCC_AHBENR_DCMIEN))
#define __HAL_RCC_GPU2D_CLK_DISABLE()     (RCC->AHBENR &= ~(RCC_AHBENR_GPU2DEN))
#define __HAL_RCC_DC_CLK_DISABLE()        (RCC->AHBENR &= ~(RCC_AHBENR_DCEN))
#define __HAL_RCC_DSI_CLK_DISABLE()       (RCC->AHBENR &= ~(RCC_AHBENR_DSIEN))
#define __HAL_RCC_BKPRAM_CLK_DISABLE()    (RCC->AHBENR &= ~(RCC_AHBENR_BKPRAMEN))
#define __HAL_RCC_ETHRX_CLK_DISABLE()     (RCC->AHBENR &= ~(RCC_AHBENR_ETHRXEN))
#define __HAL_RCC_ETHTX_CLK_DISABLE()     (RCC->AHBENR &= ~(RCC_AHBENR_ETHTXEN))
#define __HAL_RCC_OTFDEC_CLK_DISABLE()    (RCC->AHBENR &= ~(RCC_AHBENR_OTFDECEN))
/**
  * @}
  */

/** @defgroup RCC_AHB_Peripheral_Clock_Enable_Disable_Status AHB Peripheral Clock Enable Disable Status
  * @brief  Get the enable or disable status of the AHB peripheral clock.
  * @note   After reset, the peripheral clock (used for registers read/write access)
  *         is disabled and the application software has to enable this clock before
  *         using it.
  * @{
  */
#define __HAL_RCC_DMAX_IS_CLK_ENABLED()       ((RCC->AHBENR & (RCC_AHBENR_DMAXEN)) != RESET)
#define __HAL_RCC_DMAH_IS_CLK_ENABLED()       ((RCC->AHBENR & (RCC_AHBENR_DMAHEN)) != RESET)
#define __HAL_RCC_SMC_IS_CLK_ENABLED()        ((RCC->AHBENR & (RCC_AHBENR_SMCEN)) != RESET)
#define __HAL_RCC_OSPI_IS_CLK_ENABLED()       ((RCC->AHBENR & (RCC_AHBENR_OSPIEN)) != RESET)
#define __HAL_RCC_SDMMC_IS_CLK_ENABLED()      ((RCC->AHBENR & (RCC_AHBENR_SDMMCEN)) != RESET)
#define __HAL_RCC_OPIPSRAM1_IS_CLK_ENABLED()  ((RCC->AHBENR & (RCC_AHBENR_OPIPSRAM1EN)) != RESET)
#define __HAL_RCC_OPIPSRAM2_IS_CLK_ENABLED()  ((RCC->AHBENR & (RCC_AHBENR_OPIPSRAM2EN)) != RESET)
#define __HAL_RCC_SE_IS_CLK_ENABLED()         ((RCC->AHBENR & (RCC_AHBENR_SEEN)) != RESET)
#define __HAL_RCC_FLASH_IS_CLK_ENABLED()      ((RCC->AHBENR & (RCC_AHBENR_FLASHEN)) != RESET)
#define __HAL_RCC_SRAM_IS_CLK_ENABLED()       ((RCC->AHBENR & (RCC_AHBENR_SRAMEN)) != RESET)
#define __HAL_RCC_DMC_IS_CLK_ENABLED()        ((RCC->AHBENR & (RCC_AHBENR_DMCEN)) != RESET)
#define __HAL_RCC_ETH_IS_CLK_ENABLED()        ((RCC->AHBENR & (RCC_AHBENR_ETHEN)) != RESET)
#define __HAL_RCC_CRC_IS_CLK_ENABLED()        ((RCC->AHBENR & (RCC_AHBENR_CRCEN)) != RESET)
#define __HAL_RCC_USBFS_IS_CLK_ENABLED()      ((RCC->AHBENR & (RCC_AHBENR_USBFSEN)) != RESET)
#define __HAL_RCC_USBHS_IS_CLK_ENABLED()      ((RCC->AHBENR & (RCC_AHBENR_USBHSEN)) != RESET)
#define __HAL_RCC_JPEG_IS_CLK_ENABLED()       ((RCC->AHBENR & (RCC_AHBENR_JPEGEN)) != RESET)
#define __HAL_RCC_CAMSNS_IS_CLK_ENABLED()     ((RCC->AHBENR & (RCC_AHBENR_CAMSNSEN)) != RESET)
#define __HAL_RCC_DCMI_IS_CLK_ENABLED()       ((RCC->AHBENR & (RCC_AHBENR_DCMIEN)) != RESET)
#define __HAL_RCC_GPU2D_IS_CLK_ENABLED()      ((RCC->AHBENR & (RCC_AHBENR_GPU2DEN)) != RESET)
#define __HAL_RCC_DC_IS_CLK_ENABLED()         ((RCC->AHBENR & (RCC_AHBENR_DCEN)) != RESET)
#define __HAL_RCC_DSI_IS_CLK_ENABLED()        ((RCC->AHBENR & (RCC_AHBENR_DSIEN)) != RESET)
#define __HAL_RCC_BKPRAM_IS_CLK_ENABLED()     ((RCC->AHBENR & (RCC_AHBENR_BKPRAMEN)) != RESET)
#define __HAL_RCC_ETHRX_IS_CLK_ENABLED()      ((RCC->AHBENR & (RCC_AHBENR_ETHRXEN)) != RESET)
#define __HAL_RCC_ETHTX_IS_CLK_ENABLED()      ((RCC->AHBENR & (RCC_AHBENR_ETHTXEN)) != RESET)
#define __HAL_RCC_OTFDEC_IS_CLK_ENABLED()     ((RCC->AHBENR & (RCC_AHBENR_OTFDECEN)) != RESET)

#define __HAL_RCC_DMAX_IS_CLK_DISABLED()      ((RCC->AHBENR & (RCC_AHBENR_DMAXEN)) == RESET)
#define __HAL_RCC_DMAH_IS_CLK_DISABLED()      ((RCC->AHBENR & (RCC_AHBENR_DMAHEN)) == RESET)
#define __HAL_RCC_SMC_IS_CLK_DISABLED()       ((RCC->AHBENR & (RCC_AHBENR_SMCEN)) == RESET)
#define __HAL_RCC_OSPI_IS_CLK_DISABLED()      ((RCC->AHBENR & (RCC_AHBENR_OSPIEN)) == RESET)
#define __HAL_RCC_SDMMC_IS_CLK_DISABLED()     ((RCC->AHBENR & (RCC_AHBENR_SDMMCEN)) == RESET)
#define __HAL_RCC_OPIPSRAM1_IS_CLK_DISABLED() ((RCC->AHBENR & (RCC_AHBENR_OPIPSRAM1EN)) == RESET)
#define __HAL_RCC_OPIPSRAM2_IS_CLK_DISABLED() ((RCC->AHBENR & (RCC_AHBENR_OPIPSRAM2EN)) == RESET)
#define __HAL_RCC_SE_IS_CLK_DISABLED()        ((RCC->AHBENR & (RCC_AHBENR_SEEN)) == RESET)
#define __HAL_RCC_FLASH_IS_CLK_DISABLED()     ((RCC->AHBENR & (RCC_AHBENR_FLASHEN)) == RESET)
#define __HAL_RCC_SRAM_IS_CLK_DISABLED()      ((RCC->AHBENR & (RCC_AHBENR_SRAMEN)) == RESET)
#define __HAL_RCC_DMC_IS_CLK_DISABLED()       ((RCC->AHBENR & (RCC_AHBENR_DMCEN)) == RESET)
#define __HAL_RCC_ETH_IS_CLK_DISABLED()       ((RCC->AHBENR & (RCC_AHBENR_ETHEN)) == RESET)
#define __HAL_RCC_CRC_IS_CLK_DISABLED()       ((RCC->AHBENR & (RCC_AHBENR_CRCEN)) == RESET)
#define __HAL_RCC_USBFS_IS_CLK_DISABLED()     ((RCC->AHBENR & (RCC_AHBENR_USBFSEN)) == RESET)
#define __HAL_RCC_USBHS_IS_CLK_DISABLED()     ((RCC->AHBENR & (RCC_AHBENR_USBHSEN)) == RESET)
#define __HAL_RCC_JPEG_IS_CLK_DISABLED()      ((RCC->AHBENR & (RCC_AHBENR_JPEGEN)) == RESET)
#define __HAL_RCC_CAMSNS_IS_CLK_DISABLED()    ((RCC->AHBENR & (RCC_AHBENR_CAMSNSEN)) == RESET)
#define __HAL_RCC_DCMI_IS_CLK_DISABLED()      ((RCC->AHBENR & (RCC_AHBENR_DCMIEN)) == RESET)
#define __HAL_RCC_GPU2D_IS_CLK_DISABLED()     ((RCC->AHBENR & (RCC_AHBENR_GPU2DEN)) == RESET)
#define __HAL_RCC_DC_IS_CLK_DISABLED()        ((RCC->AHBENR & (RCC_AHBENR_DCEN)) == RESET)
#define __HAL_RCC_DSI_IS_CLK_DISABLED()       ((RCC->AHBENR & (RCC_AHBENR_DSIEN)) == RESET)
#define __HAL_RCC_BKPRAM_IS_CLK_DISABLED()    ((RCC->AHBENR & (RCC_AHBENR_BKPRAMEN)) == RESET)
#define __HAL_RCC_ETHRX_IS_CLK_DISABLED()     ((RCC->AHBENR & (RCC_AHBENR_ETHRXEN)) == RESET)
#define __HAL_RCC_ETHTX_IS_CLK_DISABLED()     ((RCC->AHBENR & (RCC_AHBENR_ETHTXEN)) == RESET)
#define __HAL_RCC_OTFDEC_IS_CLK_DISABLED()    ((RCC->AHBENR & (RCC_AHBENR_OTFDECEN)) == RESET)

/**
  * @}
  */

/** @defgroup RCC_AHB2_Clock_Enable_Disable AHB2 Clock Enable Disable
  * @brief  Enable or disable the IO Ports clock.
  * @note   After reset, the IO ports clock (used for registers read/write access)
  *         is disabled and the application software has to enable this clock before
  *         using it.
  * @{
  */
#define __HAL_RCC_GPIOA_CLK_ENABLE()           do { \
                                                 __IO uint32_t tmpreg; \
                                                 SET_BIT(RCC->IOPENR, RCC_IOPENR_GPIOAEN); \
                                                 /* Delay after an RCC peripheral clock enabling */ \
                                                 tmpreg = READ_BIT(RCC->IOPENR, RCC_IOPENR_GPIOAEN); \
                                                 UNUSED(tmpreg); \
                                               } while(0U)
  
#define __HAL_RCC_GPIOB_CLK_ENABLE()           do { \
                                                 __IO uint32_t tmpreg; \
                                                 SET_BIT(RCC->IOPENR, RCC_IOPENR_GPIOBEN); \
                                                 /* Delay after an RCC peripheral clock enabling */ \
                                                 tmpreg = READ_BIT(RCC->IOPENR, RCC_IOPENR_GPIOBEN); \
                                                 UNUSED(tmpreg); \
                                               } while(0U)
  
#define __HAL_RCC_GPIOC_CLK_ENABLE()           do { \
                                                 __IO uint32_t tmpreg; \
                                                 SET_BIT(RCC->IOPENR, RCC_IOPENR_GPIOCEN); \
                                                 /* Delay after an RCC peripheral clock enabling */ \
                                                 tmpreg = READ_BIT(RCC->IOPENR, RCC_IOPENR_GPIOCEN); \
                                                 UNUSED(tmpreg); \
                                               } while(0U)
  
#define __HAL_RCC_GPIOD_CLK_ENABLE()           do { \
                                                 __IO uint32_t tmpreg; \
                                                 SET_BIT(RCC->IOPENR, RCC_IOPENR_GPIODEN); \
                                                 /* Delay after an RCC peripheral clock enabling */ \
                                                 tmpreg = READ_BIT(RCC->IOPENR, RCC_IOPENR_GPIODEN); \
                                                 UNUSED(tmpreg); \
                                               } while(0U)
  
#define __HAL_RCC_GPIOE_CLK_ENABLE()           do { \
                                                 __IO uint32_t tmpreg; \
                                                 SET_BIT(RCC->IOPENR, RCC_IOPENR_GPIOEEN); \
                                                 /* Delay after an RCC peripheral clock enabling */ \
                                                 tmpreg = READ_BIT(RCC->IOPENR, RCC_IOPENR_GPIOEEN); \
                                                 UNUSED(tmpreg); \
                                               } while(0U)
  
#define __HAL_RCC_GPIOF_CLK_ENABLE()           do { \
                                                 __IO uint32_t tmpreg; \
                                                 SET_BIT(RCC->IOPENR, RCC_IOPENR_GPIOFEN); \
                                                 /* Delay after an RCC peripheral clock enabling */ \
                                                 tmpreg = READ_BIT(RCC->IOPENR, RCC_IOPENR_GPIOFEN); \
                                                 UNUSED(tmpreg); \
                                               } while(0U)
  
#define __HAL_RCC_GPIOG_CLK_ENABLE()           do { \
                                                 __IO uint32_t tmpreg; \
                                                 SET_BIT(RCC->IOPENR, RCC_IOPENR_GPIOGEN); \
                                                 /* Delay after an RCC peripheral clock enabling */ \
                                                 tmpreg = READ_BIT(RCC->IOPENR, RCC_IOPENR_GPIOGEN); \
                                                 UNUSED(tmpreg); \
                                               } while(0U)
  
#define __HAL_RCC_GPIOH_CLK_ENABLE()           do { \
                                                 __IO uint32_t tmpreg; \
                                                 SET_BIT(RCC->IOPENR, RCC_IOPENR_GPIOHEN); \
                                                 /* Delay after an RCC peripheral clock enabling */ \
                                                 tmpreg = READ_BIT(RCC->IOPENR, RCC_IOPENR_GPIOHEN); \
                                                 UNUSED(tmpreg); \
                                               } while(0U)

#define __HAL_RCC_GPIOA_CLK_DISABLE()          CLEAR_BIT(RCC->IOPENR, RCC_IOPENR_GPIOAEN)
#define __HAL_RCC_GPIOB_CLK_DISABLE()          CLEAR_BIT(RCC->IOPENR, RCC_IOPENR_GPIOBEN)
#define __HAL_RCC_GPIOC_CLK_DISABLE()          CLEAR_BIT(RCC->IOPENR, RCC_IOPENR_GPIOCEN)
#define __HAL_RCC_GPIOD_CLK_DISABLE()          CLEAR_BIT(RCC->IOPENR, RCC_IOPENR_GPIODEN)
#define __HAL_RCC_GPIOE_CLK_DISABLE()          CLEAR_BIT(RCC->IOPENR, RCC_IOPENR_GPIOEEN)
#define __HAL_RCC_GPIOF_CLK_DISABLE()          CLEAR_BIT(RCC->IOPENR, RCC_IOPENR_GPIOFEN)
#define __HAL_RCC_GPIOG_CLK_DISABLE()          CLEAR_BIT(RCC->IOPENR, RCC_IOPENR_GPIOGEN)
#define __HAL_RCC_GPIOH_CLK_DISABLE()          CLEAR_BIT(RCC->IOPENR, RCC_IOPENR_GPIOHEN)
/**
  * @}
  */

/** @defgroup RCC_IOPORT_Clock_Enabled_Disabled_Status IOPORT Clock Enabled or Disabled Status
  * @brief  Check whether the IO Port clock is enabled or not.
  * @note   After reset, the peripheral clock (used for registers read/write access)
  *         is disabled and the application software has to enable this clock before
  *         using it.
  * @{
  */
#define __HAL_RCC_GPIOA_IS_CLK_ENABLED()       (READ_BIT(RCC->IOPENR, RCC_IOPENR_GPIOAEN) != RESET)
#define __HAL_RCC_GPIOB_IS_CLK_ENABLED()       (READ_BIT(RCC->IOPENR, RCC_IOPENR_GPIOBEN) != RESET)
#define __HAL_RCC_GPIOC_IS_CLK_ENABLED()       (READ_BIT(RCC->IOPENR, RCC_IOPENR_GPIOCEN) != RESET)
#define __HAL_RCC_GPIOD_IS_CLK_ENABLED()       (READ_BIT(RCC->IOPENR, RCC_IOPENR_GPIODEN) != RESET)
#define __HAL_RCC_GPIOE_IS_CLK_ENABLED()       (READ_BIT(RCC->IOPENR, RCC_IOPENR_GPIOEEN) != RESET)
#define __HAL_RCC_GPIOF_IS_CLK_ENABLED()       (READ_BIT(RCC->IOPENR, RCC_IOPENR_GPIOFEN) != RESET)
#define __HAL_RCC_GPIOG_IS_CLK_ENABLED()       (READ_BIT(RCC->IOPENR, RCC_IOPENR_GPIOGEN) != RESET)
#define __HAL_RCC_GPIOH_IS_CLK_ENABLED()       (READ_BIT(RCC->IOPENR, RCC_IOPENR_GPIOHEN) != RESET)

#define __HAL_RCC_GPIOA_IS_CLK_DISABLED()      (READ_BIT(RCC->IOPENR, RCC_IOPENR_GPIOAEN) == RESET)
#define __HAL_RCC_GPIOB_IS_CLK_DISABLED()      (READ_BIT(RCC->IOPENR, RCC_IOPENR_GPIOBEN) == RESET)
#define __HAL_RCC_GPIOC_IS_CLK_DISABLED()      (READ_BIT(RCC->IOPENR, RCC_IOPENR_GPIOCEN) == RESET)
#define __HAL_RCC_GPIOD_IS_CLK_DISABLED()      (READ_BIT(RCC->IOPENR, RCC_IOPENR_GPIODEN) == RESET)
#define __HAL_RCC_GPIOE_IS_CLK_DISABLED()      (READ_BIT(RCC->IOPENR, RCC_IOPENR_GPIOEEN) == RESET)
#define __HAL_RCC_GPIOF_IS_CLK_DISABLED()      (READ_BIT(RCC->IOPENR, RCC_IOPENR_GPIOFEN) == RESET)
#define __HAL_RCC_GPIOG_IS_CLK_DISABLED()      (READ_BIT(RCC->IOPENR, RCC_IOPENR_GPIOGEN) == RESET)
#define __HAL_RCC_GPIOH_IS_CLK_DISABLED()      (READ_BIT(RCC->IOPENR, RCC_IOPENR_GPIOHEN) == RESET)
/**
  * @}
  */

/** @defgroup RCC_APB1_Clock_Enable_Disable APB1 Clock Enable Disable
  * @brief  Enable or disable the Low Speed APB (APB1) peripheral clock.
  * @note   After reset, the peripheral clock (used for registers read/write access)
  *         is disabled and the application software has to enable this clock before
  *         using it.
  * @{
  */
#define __HAL_RCC_DBG_CLK_ENABLE()   do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->APBENR1, RCC_APBENR1_DBGEN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->APBENR1, RCC_APBENR1_DBGEN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)

#define __HAL_RCC_SYSCFG_CLK_ENABLE()   do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->APBENR1, RCC_APBENR1_SYSCFGEN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->APBENR1, RCC_APBENR1_SYSCFGEN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)
#define __HAL_RCC_LPTIM1_CLK_ENABLE()   do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->APBENR1, RCC_APBENR1_LPTIM1EN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->APBENR1, RCC_APBENR1_LPTIM1EN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)

#define __HAL_RCC_LPTIM2_CLK_ENABLE()   do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->APBENR1, RCC_APBENR1_LPTIM2EN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->APBENR1, RCC_APBENR1_LPTIM2EN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)

#define __HAL_RCC_LPUART1_CLK_ENABLE()   do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->APBENR1, RCC_APBENR1_LPUART1EN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->APBENR1, RCC_APBENR1_LPUART1EN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)

#define __HAL_RCC_I2C1_CLK_ENABLE()   do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->APBENR1, RCC_APBENR1_I2C1EN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->APBENR1, RCC_APBENR1_I2C1EN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)

#define __HAL_RCC_I2C2_CLK_ENABLE()   do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->APBENR1, RCC_APBENR1_I2C2EN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->APBENR1, RCC_APBENR1_I2C2EN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)
#define __HAL_RCC_I2C3_CLK_ENABLE()   do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->APBENR1, RCC_APBENR1_I2C3EN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->APBENR1, RCC_APBENR1_I2C3EN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)

#define __HAL_RCC_I2C4_CLK_ENABLE()   do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->APBENR1, RCC_APBENR1_I2C4EN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->APBENR1, RCC_APBENR1_I2C4EN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)

#define __HAL_RCC_PWR_CLK_ENABLE()   do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->APBENR1, RCC_APBENR1_PWREN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->APBENR1, RCC_APBENR1_PWREN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)

#define __HAL_RCC_USART1_CLK_ENABLE()   do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->APBENR1, RCC_APBENR1_USART1EN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->APBENR1, RCC_APBENR1_USART1EN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)
#define __HAL_RCC_TIM12_CLK_ENABLE()   do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->APBENR1, RCC_APBENR1_TIM12EN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->APBENR1, RCC_APBENR1_TIM12EN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)

#define __HAL_RCC_TIM13_CLK_ENABLE()   do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->APBENR1, RCC_APBENR1_TIM13EN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->APBENR1, RCC_APBENR1_TIM13EN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)

#define __HAL_RCC_UART1_CLK_ENABLE()   do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->APBENR1, RCC_APBENR1_UART1EN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->APBENR1, RCC_APBENR1_UART1EN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)

#define __HAL_RCC_TIM2_CLK_ENABLE()   do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->APBENR1, RCC_APBENR1_TIM2EN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->APBENR1, RCC_APBENR1_TIM2EN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)
#define __HAL_RCC_WWDG_CLK_ENABLE()   do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->APBENR1, RCC_APBENR1_WWDGEN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->APBENR1, RCC_APBENR1_WWDGEN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)

#define __HAL_RCC_SPI1_CLK_ENABLE()   do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->APBENR1, RCC_APBENR1_SPI1EN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->APBENR1, RCC_APBENR1_SPI1EN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)

#define __HAL_RCC_I3CS_CLK_ENABLE()   do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->APBENR1, RCC_APBENR1_I3CSEN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->APBENR1, RCC_APBENR1_I3CSEN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)

#define __HAL_RCC_FDCAN1_CLK_ENABLE()   do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->APBENR1, RCC_APBENR1_FDCAN1EN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->APBENR1, RCC_APBENR1_FDCAN1EN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)
#define __HAL_RCC_TIM5_CLK_ENABLE()   do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->APBENR1, RCC_APBENR1_TIM5EN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->APBENR1, RCC_APBENR1_TIM5EN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)

#define __HAL_RCC_SPI2_CLK_ENABLE()   do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->APBENR1, RCC_APBENR1_SPI2EN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->APBENR1, RCC_APBENR1_SPI2EN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)

#define __HAL_RCC_FDCAN2_CLK_ENABLE()   do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->APBENR1, RCC_APBENR1_FDCAN2EN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->APBENR1, RCC_APBENR1_FDCAN2EN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)

#define __HAL_RCC_SPI3_CLK_ENABLE()   do { \
                                        __IO uint32_t tmpreg; \
                                        SET_BIT(RCC->APBENR1, RCC_APBENR1_SPI3EN);\
                                        /* Delay after an RCC peripheral clock enabling */\
                                        tmpreg = READ_BIT(RCC->APBENR1, RCC_APBENR1_SPI3EN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)

#define __HAL_RCC_DBG_CLK_DISABLE()       (RCC->APBENR1 &= ~(RCC_APBENR1_DBGEN))
#define __HAL_RCC_SYSCFG_CLK_DISABLE()    (RCC->APBENR1 &= ~(RCC_APBENR1_SYSCFGEN))
#define __HAL_RCC_LPTIM1_CLK_DISABLE()    (RCC->APBENR1 &= ~(RCC_APBENR1_LPTIM1EN))
#define __HAL_RCC_LPTIM2_CLK_DISABLE()    (RCC->APBENR1 &= ~(RCC_APBENR1_LPTIM2EN))
#define __HAL_RCC_LPUART1_CLK_DISABLE()   (RCC->APBENR1 &= ~(RCC_APBENR1_LPUART1EN))
#define __HAL_RCC_I2C1_CLK_DISABLE()      (RCC->APBENR1 &= ~(RCC_APBENR1_I2C1EN))
#define __HAL_RCC_I2C2_CLK_DISABLE()      (RCC->APBENR1 &= ~(RCC_APBENR1_I2C2EN))
#define __HAL_RCC_I2C3_CLK_DISABLE()      (RCC->APBENR1 &= ~(RCC_APBENR1_I2C3EN))
#define __HAL_RCC_I2C4_CLK_DISABLE()      (RCC->APBENR1 &= ~(RCC_APBENR1_I2C4EN))
#define __HAL_RCC_PWR_CLK_DISABLE()       (RCC->APBENR1 &= ~(RCC_APBENR1_PWREN))
#define __HAL_RCC_USART1_CLK_DISABLE()    (RCC->APBENR1 &= ~(RCC_APBENR1_USART1EN))
#define __HAL_RCC_TIM12_CLK_DISABLE()     (RCC->APBENR1 &= ~(RCC_APBENR1_TIM12EN))
#define __HAL_RCC_TIM13_CLK_DISABLE()     (RCC->APBENR1 &= ~(RCC_APBENR1_TIM13EN))
#define __HAL_RCC_UART1_CLK_DISABLE()     (RCC->APBENR1 &= ~(RCC_APBENR1_UART1EN))
#define __HAL_RCC_TIM2_CLK_DISABLE()      (RCC->APBENR1 &= ~(RCC_APBENR1_TIM2EN))
#define __HAL_RCC_WWDG_CLK_DISABLE()      (RCC->APBENR1 &= ~(RCC_APBENR1_WWDGEN))
#define __HAL_RCC_SPI1_CLK_DISABLE()      (RCC->APBENR1 &= ~(RCC_APBENR1_SPI1EN))
#define __HAL_RCC_I3CS_CLK_DISABLE()      (RCC->APBENR1 &= ~(RCC_APBENR1_I3CSEN))
#define __HAL_RCC_FDCAN1_CLK_DISABLE()    (RCC->APBENR1 &= ~(RCC_APBENR1_FDCAN1EN))
#define __HAL_RCC_TIM5_CLK_DISABLE()      (RCC->APBENR1 &= ~(RCC_APBENR1_TIM5EN))
#define __HAL_RCC_SPI2_CLK_DISABLE()      (RCC->APBENR1 &= ~(RCC_APBENR1_SPI2EN))
#define __HAL_RCC_FDCAN2_CLK_DISABLE()    (RCC->APBENR1 &= ~(RCC_APBENR1_FDCAN2EN))
#define __HAL_RCC_SPI3_CLK_DISABLE()      (RCC->APBENR1 &= ~(RCC_APBENR1_SPI3EN))

/**
  * @}
  */

/** @defgroup RCC_APB1_Peripheral_Clock_Enable_Disable_Status APB1 Peripheral Clock Enable Disable Status
  * @brief  Get the enable or disable status of the APB1 peripheral clock.
  * @note   After reset, the peripheral clock (used for registers read/write access)
  *         is disabled and the application software has to enable this clock before
  *         using it.
  * @{
  */
#define __HAL_RCC_DBG_IS_CLK_ENABLED()        ((RCC->APBENR1 & (RCC_APBENR1_DBGEN)) != RESET)
#define __HAL_RCC_SYSCFG_IS_CLK_ENABLED()     ((RCC->APBENR1 & (RCC_APBENR1_SYSCFGEN)) != RESET)
#define __HAL_RCC_LPTIM1_IS_CLK_ENABLED()     ((RCC->APBENR1 & (RCC_APBENR1_LPTIM1EN)) != RESET)
#define __HAL_RCC_LPTIM2_IS_CLK_ENABLED()     ((RCC->APBENR1 & (RCC_APBENR1_LPTIM2EN)) != RESET)
#define __HAL_RCC_LPUART1_IS_CLK_ENABLED()    ((RCC->APBENR1 & (RCC_APBENR1_LPUART1EN)) != RESET)
#define __HAL_RCC_I2C1_IS_CLK_ENABLED()       ((RCC->APBENR1 & (RCC_APBENR1_I2C1EN)) != RESET)
#define __HAL_RCC_I2C2_IS_CLK_ENABLED()       ((RCC->APBENR1 & (RCC_APBENR1_I2C2EN)) != RESET)
#define __HAL_RCC_I2C3_IS_CLK_ENABLED()       ((RCC->APBENR1 & (RCC_APBENR1_I2C3EN)) != RESET)
#define __HAL_RCC_I2C4_IS_CLK_ENABLED()       ((RCC->APBENR1 & (RCC_APBENR1_I2C4EN)) != RESET)
#define __HAL_RCC_PWR_IS_CLK_ENABLED()        ((RCC->APBENR1 & (RCC_APBENR1_PWREN)) != RESET)
#define __HAL_RCC_USART1_IS_CLK_ENABLED()     ((RCC->APBENR1 & (RCC_APBENR1_USART1EN)) != RESET)
#define __HAL_RCC_TIM12_IS_CLK_ENABLED()      ((RCC->APBENR1 & (RCC_APBENR1_TIM12EN)) != RESET)
#define __HAL_RCC_TIM13_IS_CLK_ENABLED()      ((RCC->APBENR1 & (RCC_APBENR1_TIM13EN)) != RESET)
#define __HAL_RCC_UART1_IS_CLK_ENABLED()      ((RCC->APBENR1 & (RCC_APBENR1_UART1EN)) != RESET)
#define __HAL_RCC_TIM2_IS_CLK_ENABLED()       ((RCC->APBENR1 & (RCC_APBENR1_TIM2EN)) != RESET)
#define __HAL_RCC_WWDG_IS_CLK_ENABLED()       ((RCC->APBENR1 & (RCC_APBENR1_WWDGEN)) != RESET)
#define __HAL_RCC_SPI1_IS_CLK_ENABLED()       ((RCC->APBENR1 & (RCC_APBENR1_SPI1EN)) != RESET)
#define __HAL_RCC_I3CS_IS_CLK_ENABLED()       ((RCC->APBENR1 & (RCC_APBENR1_I3CSEN)) != RESET)
#define __HAL_RCC_FDCAN1_IS_CLK_ENABLED()     ((RCC->APBENR1 & (RCC_APBENR1_FDCAN1EN)) != RESET)
#define __HAL_RCC_TIM5_IS_CLK_ENABLED()       ((RCC->APBENR1 & (RCC_APBENR1_TIM5EN)) != RESET)
#define __HAL_RCC_SPI2_IS_CLK_ENABLED()       ((RCC->APBENR1 & (RCC_APBENR1_SPI2EN)) != RESET)
#define __HAL_RCC_FDCAN2_IS_CLK_ENABLED()     ((RCC->APBENR1 & (RCC_APBENR1_FDCAN2EN)) != RESET)
#define __HAL_RCC_SPI3_IS_CLK_ENABLED()       ((RCC->APBENR1 & (RCC_APBENR1_SPI3EN)) != RESET)

#define __HAL_RCC_DBG_IS_CLK_DISABLED()       ((RCC->APBENR1 & (RCC_APBENR1_DBGEN)) == RESET)
#define __HAL_RCC_SYSCFG_IS_CLK_DISABLED()    ((RCC->APBENR1 & (RCC_APBENR1_SYSCFGEN)) == RESET)
#define __HAL_RCC_LPTIM1_IS_CLK_DISABLED()    ((RCC->APBENR1 & (RCC_APBENR1_LPTIM1EN)) == RESET)
#define __HAL_RCC_LPTIM2_IS_CLK_DISABLED()    ((RCC->APBENR1 & (RCC_APBENR1_LPTIM2EN)) == RESET)
#define __HAL_RCC_LPUART1_IS_CLK_DISABLED()   ((RCC->APBENR1 & (RCC_APBENR1_LPUART1EN)) == RESET)
#define __HAL_RCC_I2C1_IS_CLK_DISABLED()      ((RCC->APBENR1 & (RCC_APBENR1_I2C1EN)) == RESET)
#define __HAL_RCC_I2C2_IS_CLK_DISABLED()      ((RCC->APBENR1 & (RCC_APBENR1_I2C2EN)) == RESET)
#define __HAL_RCC_I2C3_IS_CLK_DISABLED()      ((RCC->APBENR1 & (RCC_APBENR1_I2C3EN)) == RESET)
#define __HAL_RCC_I2C4_IS_CLK_DISABLED()      ((RCC->APBENR1 & (RCC_APBENR1_I2C4EN)) == RESET)
#define __HAL_RCC_PWR_IS_CLK_DISABLED()       ((RCC->APBENR1 & (RCC_APBENR1_PWREN)) == RESET)
#define __HAL_RCC_USART1_IS_CLK_DISABLED()    ((RCC->APBENR1 & (RCC_APBENR1_USART1EN)) == RESET)
#define __HAL_RCC_TIM12_IS_CLK_DISABLED()     ((RCC->APBENR1 & (RCC_APBENR1_TIM12EN)) == RESET)
#define __HAL_RCC_TIM13_IS_CLK_DISABLED()     ((RCC->APBENR1 & (RCC_APBENR1_TIM13EN)) == RESET)
#define __HAL_RCC_UART1_IS_CLK_DISABLED()     ((RCC->APBENR1 & (RCC_APBENR1_UART1EN)) == RESET)
#define __HAL_RCC_TIM2_IS_CLK_DISABLED()      ((RCC->APBENR1 & (RCC_APBENR1_TIM2EN)) == RESET)
#define __HAL_RCC_WWDG_IS_CLK_DISABLED()      ((RCC->APBENR1 & (RCC_APBENR1_WWDGEN)) == RESET)
#define __HAL_RCC_SPI1_IS_CLK_DISABLED()      ((RCC->APBENR1 & (RCC_APBENR1_SPI1EN)) == RESET)
#define __HAL_RCC_I3CS_IS_CLK_DISABLED()      ((RCC->APBENR1 & (RCC_APBENR1_I3CSEN)) == RESET)
#define __HAL_RCC_FDCAN1_IS_CLK_DISABLED()    ((RCC->APBENR1 & (RCC_APBENR1_FDCAN1EN)) == RESET)
#define __HAL_RCC_TIM5_IS_CLK_DISABLED()      ((RCC->APBENR1 & (RCC_APBENR1_TIM5EN)) == RESET)
#define __HAL_RCC_SPI2_IS_CLK_DISABLED()      ((RCC->APBENR1 & (RCC_APBENR1_SPI2EN)) == RESET)
#define __HAL_RCC_FDCAN2_IS_CLK_DISABLED()    ((RCC->APBENR1 & (RCC_APBENR1_FDCAN2EN)) == RESET)
#define __HAL_RCC_SPI3_IS_CLK_DISABLED()      ((RCC->APBENR1 & (RCC_APBENR1_SPI3EN)) == RESET)
/**
  * @}
  */

/** @defgroup RCC_APB2_Clock_Enable_Disable APB2 Clock Enable Disable
  * @brief  Enable or disable the High Speed APB (APB2) peripheral clock.
  * @note   After reset, the peripheral clock (used for registers read/write access)
  *         is disabled and the application software has to enable this clock before
  *         using it.
  * @{
  */
#define __HAL_RCC_TIM8_CLK_ENABLE()  do { \
                                         __IO uint32_t tmpreg; \
                                         SET_BIT(RCC->APBENR2, RCC_APBENR2_TIM8EN); \
                                         /* Delay after an RCC peripheral clock enabling */\
                                         tmpreg = READ_BIT(RCC->APBENR2, RCC_APBENR2_TIM8EN);\
                                         UNUSED(tmpreg); \
                                       } while(0U)

#define __HAL_RCC_TIM3_CLK_ENABLE()  do { \
                                         __IO uint32_t tmpreg; \
                                         SET_BIT(RCC->APBENR2, RCC_APBENR2_TIM3EN); \
                                         /* Delay after an RCC peripheral clock enabling */\
                                         tmpreg = READ_BIT(RCC->APBENR2, RCC_APBENR2_TIM3EN);\
                                         UNUSED(tmpreg); \
                                       } while(0U)

#define __HAL_RCC_TIM6_CLK_ENABLE()  do { \
                                         __IO uint32_t tmpreg; \
                                         SET_BIT(RCC->APBENR2, RCC_APBENR2_TIM6EN); \
                                         /* Delay after an RCC peripheral clock enabling */\
                                         tmpreg = READ_BIT(RCC->APBENR2, RCC_APBENR2_TIM6EN);\
                                         UNUSED(tmpreg); \
                                       } while(0U)

#define __HAL_RCC_SPI4_CLK_ENABLE()  do { \
                                         __IO uint32_t tmpreg; \
                                         SET_BIT(RCC->APBENR2, RCC_APBENR2_SPI4EN); \
                                         /* Delay after an RCC peripheral clock enabling */\
                                         tmpreg = READ_BIT(RCC->APBENR2, RCC_APBENR2_SPI4EN);\
                                         UNUSED(tmpreg); \
                                       } while(0U)

#define __HAL_RCC_TIM1_CLK_ENABLE()  do { \
                                         __IO uint32_t tmpreg; \
                                         SET_BIT(RCC->APBENR2, RCC_APBENR2_TIM1EN); \
                                         /* Delay after an RCC peripheral clock enabling */\
                                         tmpreg = READ_BIT(RCC->APBENR2, RCC_APBENR2_TIM1EN);\
                                         UNUSED(tmpreg); \
                                       } while(0U)

#define __HAL_RCC_TIM4_CLK_ENABLE()  do { \
                                         __IO uint32_t tmpreg; \
                                         SET_BIT(RCC->APBENR2, RCC_APBENR2_TIM4EN); \
                                         /* Delay after an RCC peripheral clock enabling */\
                                         tmpreg = READ_BIT(RCC->APBENR2, RCC_APBENR2_TIM4EN);\
                                         UNUSED(tmpreg); \
                                       } while(0U)

#define __HAL_RCC_USART2_CLK_ENABLE()  do { \
                                         __IO uint32_t tmpreg; \
                                         SET_BIT(RCC->APBENR2, RCC_APBENR2_USART2EN); \
                                         /* Delay after an RCC peripheral clock enabling */\
                                         tmpreg = READ_BIT(RCC->APBENR2, RCC_APBENR2_USART2EN);\
                                         UNUSED(tmpreg); \
                                       } while(0U)

#define __HAL_RCC_TIM9_CLK_ENABLE()  do { \
                                         __IO uint32_t tmpreg; \
                                         SET_BIT(RCC->APBENR2, RCC_APBENR2_TIM9EN); \
                                         /* Delay after an RCC peripheral clock enabling */\
                                         tmpreg = READ_BIT(RCC->APBENR2, RCC_APBENR2_TIM9EN);\
                                         UNUSED(tmpreg); \
                                       } while(0U)

#define __HAL_RCC_USART3_CLK_ENABLE()  do { \
                                         __IO uint32_t tmpreg; \
                                         SET_BIT(RCC->APBENR2, RCC_APBENR2_USART3EN); \
                                         /* Delay after an RCC peripheral clock enabling */\
                                         tmpreg = READ_BIT(RCC->APBENR2, RCC_APBENR2_USART3EN);\
                                         UNUSED(tmpreg); \
                                       } while(0U)

#define __HAL_RCC_TIM10_CLK_ENABLE()  do { \
                                         __IO uint32_t tmpreg; \
                                         SET_BIT(RCC->APBENR2, RCC_APBENR2_TIM10EN); \
                                         /* Delay after an RCC peripheral clock enabling */\
                                         tmpreg = READ_BIT(RCC->APBENR2, RCC_APBENR2_TIM10EN);\
                                         UNUSED(tmpreg); \
                                       } while(0U)

#define __HAL_RCC_DAC_CLK_ENABLE()  do { \
                                         __IO uint32_t tmpreg; \
                                         SET_BIT(RCC->APBENR2, RCC_APBENR2_DACEN); \
                                         /* Delay after an RCC peripheral clock enabling */\
                                         tmpreg = READ_BIT(RCC->APBENR2, RCC_APBENR2_DACEN);\
                                         UNUSED(tmpreg); \
                                       } while(0U)

#define __HAL_RCC_UART2_CLK_ENABLE()  do { \
                                         __IO uint32_t tmpreg; \
                                         SET_BIT(RCC->APBENR2, RCC_APBENR2_UART2EN); \
                                         /* Delay after an RCC peripheral clock enabling */\
                                         tmpreg = READ_BIT(RCC->APBENR2, RCC_APBENR2_UART2EN);\
                                         UNUSED(tmpreg); \
                                       } while(0U)

#define __HAL_RCC_ADC1_CLK_ENABLE()  do { \
                                         __IO uint32_t tmpreg; \
                                         SET_BIT(RCC->APBENR2, RCC_APBENR2_ADC1EN); \
                                         /* Delay after an RCC peripheral clock enabling */\
                                         tmpreg = READ_BIT(RCC->APBENR2, RCC_APBENR2_ADC1EN);\
                                         UNUSED(tmpreg); \
                                       } while(0U)

#define __HAL_RCC_ADC2_CLK_ENABLE()  do { \
                                         __IO uint32_t tmpreg; \
                                         SET_BIT(RCC->APBENR2, RCC_APBENR2_ADC2EN); \
                                         /* Delay after an RCC peripheral clock enabling */\
                                         tmpreg = READ_BIT(RCC->APBENR2, RCC_APBENR2_ADC2EN);\
                                         UNUSED(tmpreg); \
                                       } while(0U)

#define __HAL_RCC_UART3_CLK_ENABLE()  do { \
                                         __IO uint32_t tmpreg; \
                                         SET_BIT(RCC->APBENR2, RCC_APBENR2_UART3EN); \
                                         /* Delay after an RCC peripheral clock enabling */\
                                         tmpreg = READ_BIT(RCC->APBENR2, RCC_APBENR2_UART3EN);\
                                         UNUSED(tmpreg); \
                                       } while(0U)

#define __HAL_RCC_TIM14_CLK_ENABLE()  do { \
                                         __IO uint32_t tmpreg; \
                                         SET_BIT(RCC->APBENR2, RCC_APBENR2_TIM14EN); \
                                         /* Delay after an RCC peripheral clock enabling */\
                                         tmpreg = READ_BIT(RCC->APBENR2, RCC_APBENR2_TIM14EN);\
                                         UNUSED(tmpreg); \
                                       } while(0U)

#define __HAL_RCC_TIM11_CLK_ENABLE()  do { \
                                         __IO uint32_t tmpreg; \
                                         SET_BIT(RCC->APBENR2, RCC_APBENR2_TIM11EN); \
                                         /* Delay after an RCC peripheral clock enabling */\
                                         tmpreg = READ_BIT(RCC->APBENR2, RCC_APBENR2_TIM11EN);\
                                         UNUSED(tmpreg); \
                                       } while(0U)

#define __HAL_RCC_I3CM_CLK_ENABLE()  do { \
                                         __IO uint32_t tmpreg; \
                                         SET_BIT(RCC->APBENR2, RCC_APBENR2_I3CMEN); \
                                         /* Delay after an RCC peripheral clock enabling */\
                                         tmpreg = READ_BIT(RCC->APBENR2, RCC_APBENR2_I3CMEN);\
                                         UNUSED(tmpreg); \
                                       } while(0U)

#define __HAL_RCC_TIM7_CLK_ENABLE()  do { \
                                         __IO uint32_t tmpreg; \
                                         SET_BIT(RCC->APBENR2, RCC_APBENR2_TIM7EN); \
                                         /* Delay after an RCC peripheral clock enabling */\
                                         tmpreg = READ_BIT(RCC->APBENR2, RCC_APBENR2_TIM7EN);\
                                         UNUSED(tmpreg); \
                                       } while(0U)

#define __HAL_RCC_SPI5_CLK_ENABLE()  do { \
                                         __IO uint32_t tmpreg; \
                                         SET_BIT(RCC->APBENR2, RCC_APBENR2_SPI5EN); \
                                         /* Delay after an RCC peripheral clock enabling */\
                                         tmpreg = READ_BIT(RCC->APBENR2, RCC_APBENR2_SPI5EN);\
                                         UNUSED(tmpreg); \
                                       } while(0U)

#define __HAL_RCC_UART4_CLK_ENABLE()  do { \
                                         __IO uint32_t tmpreg; \
                                         SET_BIT(RCC->APBENR2, RCC_APBENR2_UART4EN); \
                                         /* Delay after an RCC peripheral clock enabling */\
                                         tmpreg = READ_BIT(RCC->APBENR2, RCC_APBENR2_UART4EN);\
                                         UNUSED(tmpreg); \
                                       } while(0U)

#define __HAL_RCC_DAO_CLK_ENABLE()  do { \
                                         __IO uint32_t tmpreg; \
                                         SET_BIT(RCC->APBENR2, RCC_APBENR2_DAOEN); \
                                         /* Delay after an RCC peripheral clock enabling */\
                                         tmpreg = READ_BIT(RCC->APBENR2, RCC_APBENR2_DAOEN);\
                                         UNUSED(tmpreg); \
                                       } while(0U)

#define __HAL_RCC_CTC_CLK_ENABLE()  do { \
                                         __IO uint32_t tmpreg; \
                                         SET_BIT(RCC->APBENR2, RCC_APBENR2_CTCEN); \
                                         /* Delay after an RCC peripheral clock enabling */\
                                         tmpreg = READ_BIT(RCC->APBENR2, RCC_APBENR2_CTCEN);\
                                         UNUSED(tmpreg); \
                                       } while(0U)

#define __HAL_RCC_USART4_CLK_ENABLE()  do { \
                                         __IO uint32_t tmpreg; \
                                         SET_BIT(RCC->APBENR2, RCC_APBENR2_USART4EN); \
                                         /* Delay after an RCC peripheral clock enabling */\
                                         tmpreg = READ_BIT(RCC->APBENR2, RCC_APBENR2_USART4EN);\
                                         UNUSED(tmpreg); \
                                       } while(0U)

#define __HAL_RCC_DAI_CLK_ENABLE()  do { \
                                         __IO uint32_t tmpreg; \
                                         SET_BIT(RCC->APBENR2, RCC_APBENR2_DAIEN); \
                                         /* Delay after an RCC peripheral clock enabling */\
                                         tmpreg = READ_BIT(RCC->APBENR2, RCC_APBENR2_DAIEN);\
                                         UNUSED(tmpreg); \
                                       } while(0U)

#define __HAL_RCC_TIM8_CLK_DISABLE()    (RCC->APBENR2 &= ~(RCC_APBENR2_TIM8EN))
#define __HAL_RCC_TIM3_CLK_DISABLE()    (RCC->APBENR2 &= ~(RCC_APBENR2_TIM3EN))
#define __HAL_RCC_TIM6_CLK_DISABLE()    (RCC->APBENR2 &= ~(RCC_APBENR2_TIM6EN))
#define __HAL_RCC_SPI4_CLK_DISABLE()    (RCC->APBENR2 &= ~(RCC_APBENR2_SPI4EN))
#define __HAL_RCC_TIM1_CLK_DISABLE()    (RCC->APBENR2 &= ~(RCC_APBENR2_TIM1EN))
#define __HAL_RCC_TIM4_CLK_DISABLE()    (RCC->APBENR2 &= ~(RCC_APBENR2_TIM4EN))
#define __HAL_RCC_USART2_CLK_DISABLE()  (RCC->APBENR2 &= ~(RCC_APBENR2_USART2EN))
#define __HAL_RCC_TIM9_CLK_DISABLE()    (RCC->APBENR2 &= ~(RCC_APBENR2_TIM9EN))
#define __HAL_RCC_USART3_CLK_DISABLE()  (RCC->APBENR2 &= ~(RCC_APBENR2_USART3EN))
#define __HAL_RCC_TIM10_CLK_DISABLE()   (RCC->APBENR2 &= ~(RCC_APBENR2_TIM10EN))
#define __HAL_RCC_DAC_CLK_DISABLE()     (RCC->APBENR2 &= ~(RCC_APBENR2_DACEN))
#define __HAL_RCC_UART2_CLK_DISABLE()   (RCC->APBENR2 &= ~(RCC_APBENR2_UART2EN))
#define __HAL_RCC_ADC1_CLK_DISABLE()    (RCC->APBENR2 &= ~(RCC_APBENR2_ADC1EN))
#define __HAL_RCC_ADC2_CLK_DISABLE()    (RCC->APBENR2 &= ~(RCC_APBENR2_ADC2EN))
#define __HAL_RCC_UART3_CLK_DISABLE()   (RCC->APBENR2 &= ~(RCC_APBENR2_UART3EN))
#define __HAL_RCC_TIM14_CLK_DISABLE()   (RCC->APBENR2 &= ~(RCC_APBENR2_TIM14EN))
#define __HAL_RCC_TIM11_CLK_DISABLE()   (RCC->APBENR2 &= ~(RCC_APBENR2_TIM11EN))
#define __HAL_RCC_I3CM_CLK_DISABLE()    (RCC->APBENR2 &= ~(RCC_APBENR2_I3CMEN))
#define __HAL_RCC_TIM7_CLK_DISABLE()    (RCC->APBENR2 &= ~(RCC_APBENR2_TIM7EN))
#define __HAL_RCC_SPI5_CLK_DISABLE()    (RCC->APBENR2 &= ~(RCC_APBENR2_SPI5EN))
#define __HAL_RCC_UART4_CLK_DISABLE()   (RCC->APBENR2 &= ~(RCC_APBENR2_UART4EN))
#define __HAL_RCC_DAO_CLK_DISABLE()     (RCC->APBENR2 &= ~(RCC_APBENR2_DAOEN))
#define __HAL_RCC_CTC_CLK_DISABLE()     (RCC->APBENR2 &= ~(RCC_APBENR2_CTCEN))
#define __HAL_RCC_USART4_CLK_DISABLE()  (RCC->APBENR2 &= ~(RCC_APBENR2_USART4EN))
#define __HAL_RCC_DAI_CLK_DISABLE()     (RCC->APBENR2 &= ~(RCC_APBENR2_DAIEN))
/**
  * @}
  */

/** @defgroup RCC_APB2_Peripheral_Clock_Enable_Disable_Status APB2 Peripheral Clock Enable Disable Status
  * @brief  Get the enable or disable status of the APB2 peripheral clock.
  * @note   After reset, the peripheral clock (used for registers read/write access)
  *         is disabled and the application software has to enable this clock before
  *         using it.
  * @{
  */
#define __HAL_RCC_TIM8_IS_CLK_ENABLED()     ((RCC->APBENR2 & (RCC_APBENR2_TIM8EN)) != RESET)
#define __HAL_RCC_TIM3_IS_CLK_ENABLED()     ((RCC->APBENR2 & (RCC_APBENR2_TIM3EN)) != RESET)
#define __HAL_RCC_TIM6_IS_CLK_ENABLED()     ((RCC->APBENR2 & (RCC_APBENR2_TIM6EN)) != RESET)
#define __HAL_RCC_SPI4_IS_CLK_ENABLED()     ((RCC->APBENR2 & (RCC_APBENR2_SPI4EN)) != RESET)
#define __HAL_RCC_TIM1_IS_CLK_ENABLED()     ((RCC->APBENR2 & (RCC_APBENR2_TIM1EN)) != RESET)
#define __HAL_RCC_TIM4_IS_CLK_ENABLED()     ((RCC->APBENR2 & (RCC_APBENR2_TIM4EN)) != RESET)
#define __HAL_RCC_USART2_IS_CLK_ENABLED()   ((RCC->APBENR2 & (RCC_APBENR2_USART2EN)) != RESET)
#define __HAL_RCC_TIM9_IS_CLK_ENABLED()     ((RCC->APBENR2 & (RCC_APBENR2_TIM9EN)) != RESET)
#define __HAL_RCC_USART3_IS_CLK_ENABLED()   ((RCC->APBENR2 & (RCC_APBENR2_USART3EN)) != RESET)
#define __HAL_RCC_TIM10_IS_CLK_ENABLED()    ((RCC->APBENR2 & (RCC_APBENR2_TIM10EN)) != RESET)
#define __HAL_RCC_DAC_IS_CLK_ENABLED()      ((RCC->APBENR2 & (RCC_APBENR2_DACEN)) != RESET)
#define __HAL_RCC_UART2_IS_CLK_ENABLED()    ((RCC->APBENR2 & (RCC_APBENR2_UART2EN)) != RESET)
#define __HAL_RCC_ADC1_IS_CLK_ENABLED()     ((RCC->APBENR2 & (RCC_APBENR2_ADC1EN)) != RESET)
#define __HAL_RCC_ADC2_IS_CLK_ENABLED()     ((RCC->APBENR2 & (RCC_APBENR2_ADC2EN)) != RESET)
#define __HAL_RCC_UART3_IS_CLK_ENABLED()    ((RCC->APBENR2 & (RCC_APBENR2_UART3EN)) != RESET)
#define __HAL_RCC_TIM14_IS_CLK_ENABLED()    ((RCC->APBENR2 & (RCC_APBENR2_TIM14EN)) != RESET)
#define __HAL_RCC_TIM11_IS_CLK_ENABLED()    ((RCC->APBENR2 & (RCC_APBENR2_TIM11EN)) != RESET)
#define __HAL_RCC_I3CM_IS_CLK_ENABLED()     ((RCC->APBENR2 & (RCC_APBENR2_I3CMEN)) != RESET)
#define __HAL_RCC_TIM7_IS_CLK_ENABLED()     ((RCC->APBENR2 & (RCC_APBENR2_TIM7EN)) != RESET)
#define __HAL_RCC_SPI5_IS_CLK_ENABLED()     ((RCC->APBENR2 & (RCC_APBENR2_SPI5EN)) != RESET)
#define __HAL_RCC_UART4_IS_CLK_ENABLED()    ((RCC->APBENR2 & (RCC_APBENR2_UART4EN)) != RESET)
#define __HAL_RCC_DAO_IS_CLK_ENABLED()      ((RCC->APBENR2 & (RCC_APBENR2_DAOEN)) != RESET)
#define __HAL_RCC_CTC_IS_CLK_ENABLED()      ((RCC->APBENR2 & (RCC_APBENR2_CTCEN)) != RESET)
#define __HAL_RCC_USART4_IS_CLK_ENABLED()   ((RCC->APBENR2 & (RCC_APBENR2_USART4EN)) != RESET)
#define __HAL_RCC_DAI_IS_CLK_ENABLED()      ((RCC->APBENR2 & (RCC_APBENR2_DAIEN)) != RESET)

#define __HAL_RCC_TIM8_IS_CLK_DISABLED()    ((RCC->APBENR2 & (RCC_APBENR2_TIM8EN)) == RESET)
#define __HAL_RCC_TIM3_IS_CLK_DISABLED()    ((RCC->APBENR2 & (RCC_APBENR2_TIM3EN)) == RESET)
#define __HAL_RCC_TIM6_IS_CLK_DISABLED()    ((RCC->APBENR2 & (RCC_APBENR2_TIM6EN)) == RESET)
#define __HAL_RCC_SPI4_IS_CLK_DISABLED()    ((RCC->APBENR2 & (RCC_APBENR2_SPI4EN)) == RESET)
#define __HAL_RCC_TIM1_IS_CLK_DISABLED()    ((RCC->APBENR2 & (RCC_APBENR2_TIM1EN)) == RESET)
#define __HAL_RCC_TIM4_IS_CLK_DISABLED()    ((RCC->APBENR2 & (RCC_APBENR2_TIM4EN)) == RESET)
#define __HAL_RCC_USART2_IS_CLK_DISABLED()  ((RCC->APBENR2 & (RCC_APBENR2_USART2EN)) == RESET)
#define __HAL_RCC_TIM9_IS_CLK_DISABLED()    ((RCC->APBENR2 & (RCC_APBENR2_TIM9EN)) == RESET)
#define __HAL_RCC_USART3_IS_CLK_DISABLED()  ((RCC->APBENR2 & (RCC_APBENR2_USART3EN)) == RESET)
#define __HAL_RCC_TIM10_IS_CLK_DISABLED()   ((RCC->APBENR2 & (RCC_APBENR2_TIM10EN)) == RESET)
#define __HAL_RCC_DAC_IS_CLK_DISABLED()     ((RCC->APBENR2 & (RCC_APBENR2_DACEN)) == RESET)
#define __HAL_RCC_UART2_IS_CLK_DISABLED()   ((RCC->APBENR2 & (RCC_APBENR2_UART2EN)) == RESET)
#define __HAL_RCC_ADC1_IS_CLK_DISABLED()    ((RCC->APBENR2 & (RCC_APBENR2_ADC1EN)) == RESET)
#define __HAL_RCC_ADC2_IS_CLK_DISABLED()    ((RCC->APBENR2 & (RCC_APBENR2_ADC2EN)) == RESET)
#define __HAL_RCC_UART3_IS_CLK_DISABLED()   ((RCC->APBENR2 & (RCC_APBENR2_UART3EN)) == RESET)
#define __HAL_RCC_TIM14_IS_CLK_DISABLED()   ((RCC->APBENR2 & (RCC_APBENR2_TIM14EN)) == RESET)
#define __HAL_RCC_TIM11_IS_CLK_DISABLED()   ((RCC->APBENR2 & (RCC_APBENR2_TIM11EN)) == RESET)
#define __HAL_RCC_I3CM_IS_CLK_DISABLED()    ((RCC->APBENR2 & (RCC_APBENR2_I3CMEN)) == RESET)
#define __HAL_RCC_TIM7_IS_CLK_DISABLED()    ((RCC->APBENR2 & (RCC_APBENR2_TIM7EN)) == RESET)
#define __HAL_RCC_SPI5_IS_CLK_DISABLED()    ((RCC->APBENR2 & (RCC_APBENR2_SPI5EN)) == RESET)
#define __HAL_RCC_UART4_IS_CLK_DISABLED()   ((RCC->APBENR2 & (RCC_APBENR2_UART4EN)) == RESET)
#define __HAL_RCC_DAO_IS_CLK_DISABLED()     ((RCC->APBENR2 & (RCC_APBENR2_DAOEN)) == RESET)
#define __HAL_RCC_CTC_IS_CLK_DISABLED()     ((RCC->APBENR2 & (RCC_APBENR2_CTCEN)) == RESET)
#define __HAL_RCC_USART4_IS_CLK_DISABLED()  ((RCC->APBENR2 & (RCC_APBENR2_USART4EN)) == RESET)
#define __HAL_RCC_DAI_IS_CLK_DISABLED()     ((RCC->APBENR2 & (RCC_APBENR2_DAIEN)) == RESET)


/**
  * @}
  */

/** @defgroup RCC_APB1_Force_Release_Reset APB1 Force Release Reset
  * @brief  Force or release APB1 peripheral reset.
  * @{
  */
#define __HAL_RCC_APB1_FORCE_RESET()          (RCC->APBRSTR1 = 0xFFFFFFFFU)
#define __HAL_RCC_DBG_FORCE_RESET()           (RCC->APBRSTR1 |= (RCC_APBRSTR1_DBGRST))
#define __HAL_RCC_SYSCFG_FORCE_RESET()        (RCC->APBRSTR1 |= (RCC_APBRSTR1_SYSCFGRST))
#define __HAL_RCC_LPTIM1_FORCE_RESET()        (RCC->APBRSTR1 |= (RCC_APBRSTR1_LPTIM1RST))
#define __HAL_RCC_LPTIM2_FORCE_RESET()        (RCC->APBRSTR1 |= (RCC_APBRSTR1_LPTIM2RST))
#define __HAL_RCC_LPUART1_FORCE_RESET()       (RCC->APBRSTR1 |= (RCC_APBRSTR1_LPUART1RST))
#define __HAL_RCC_I2C1_FORCE_RESET()          (RCC->APBRSTR1 |= (RCC_APBRSTR1_I2C1RST))
#define __HAL_RCC_I2C2_FORCE_RESET()          (RCC->APBRSTR1 |= (RCC_APBRSTR1_I2C2RST))
#define __HAL_RCC_I2C3_FORCE_RESET()          (RCC->APBRSTR1 |= (RCC_APBRSTR1_I2C3RST))
#define __HAL_RCC_I2C4_FORCE_RESET()          (RCC->APBRSTR1 |= (RCC_APBRSTR1_I2C4RST))
#define __HAL_RCC_PWR_FORCE_RESET()           (RCC->APBRSTR1 |= (RCC_APBRSTR1_PWRRST))
#define __HAL_RCC_USART1_FORCE_RESET()        (RCC->APBRSTR1 |= (RCC_APBRSTR1_USART1RST))
#define __HAL_RCC_TIM12_FORCE_RESET()         (RCC->APBRSTR1 |= (RCC_APBRSTR1_TIM12RST))
#define __HAL_RCC_TIM13_FORCE_RESET()         (RCC->APBRSTR1 |= (RCC_APBRSTR1_TIM13RST))
#define __HAL_RCC_UART1_FORCE_RESET()         (RCC->APBRSTR1 |= (RCC_APBRSTR1_UART1RST))
#define __HAL_RCC_TIM2_FORCE_RESET()          (RCC->APBRSTR1 |= (RCC_APBRSTR1_TIM2RST))
#define __HAL_RCC_WWDG_FORCE_RESET()          (RCC->APBRSTR1 |= (RCC_APBRSTR1_WWDGRST))
#define __HAL_RCC_SPI1_FORCE_RESET()          (RCC->APBRSTR1 |= (RCC_APBRSTR1_SPI1RST))
#define __HAL_RCC_I3CS_FORCE_RESET()          (RCC->APBRSTR1 |= (RCC_APBRSTR1_I3CSRST))
#define __HAL_RCC_FDCAN1_FORCE_RESET()        (RCC->APBRSTR1 |= (RCC_APBRSTR1_FDCAN1RST))
#define __HAL_RCC_TIM5_FORCE_RESET()          (RCC->APBRSTR1 |= (RCC_APBRSTR1_TIM5RST))
#define __HAL_RCC_SPI2_FORCE_RESET()          (RCC->APBRSTR1 |= (RCC_APBRSTR1_SPI2RST))
#define __HAL_RCC_FDCAN2_FORCE_RESET()        (RCC->APBRSTR1 |= (RCC_APBRSTR1_FDCAN2RST))
#define __HAL_RCC_SPI3_FORCE_RESET()          (RCC->APBRSTR1 |= (RCC_APBRSTR1_SPI3RST))

#define __HAL_RCC_APB1_RELEASE_RESET()       (RCC->APBRSTR1 = 0x00)
#define __HAL_RCC_DBG_RELEASE_RESET()        (RCC->APBRSTR1 &= ~(RCC_APBRSTR1_DBGRST))
#define __HAL_RCC_SYSCFG_RELEASE_RESET()     (RCC->APBRSTR1 &= ~(RCC_APBRSTR1_SYSCFGRST))
#define __HAL_RCC_LPTIM1_RELEASE_RESET()     (RCC->APBRSTR1 &= ~(RCC_APBRSTR1_LPTIM1RST))
#define __HAL_RCC_LPTIM2_RELEASE_RESET()     (RCC->APBRSTR1 &= ~(RCC_APBRSTR1_LPTIM2RST))
#define __HAL_RCC_LPUART1_RELEASE_RESET()    (RCC->APBRSTR1 &= ~(RCC_APBRSTR1_LPUART1RST))
#define __HAL_RCC_I2C1_RELEASE_RESET()       (RCC->APBRSTR1 &= ~(RCC_APBRSTR1_I2C1RST))
#define __HAL_RCC_I2C2_RELEASE_RESET()       (RCC->APBRSTR1 &= ~(RCC_APBRSTR1_I2C2RST))
#define __HAL_RCC_I2C3_RELEASE_RESET()       (RCC->APBRSTR1 &= ~(RCC_APBRSTR1_I2C3RST))
#define __HAL_RCC_I2C4_RELEASE_RESET()       (RCC->APBRSTR1 &= ~(RCC_APBRSTR1_I2C4RST))
#define __HAL_RCC_PWR_RELEASE_RESET()        (RCC->APBRSTR1 &= ~(RCC_APBRSTR1_PWRRST))
#define __HAL_RCC_USART1_RELEASE_RESET()     (RCC->APBRSTR1 &= ~(RCC_APBRSTR1_USART1RST))
#define __HAL_RCC_TIM12_RELEASE_RESET()      (RCC->APBRSTR1 &= ~(RCC_APBRSTR1_TIM12RST))
#define __HAL_RCC_TIM13_RELEASE_RESET()      (RCC->APBRSTR1 &= ~(RCC_APBRSTR1_TIM13RST))
#define __HAL_RCC_UART1_RELEASE_RESET()      (RCC->APBRSTR1 &= ~(RCC_APBRSTR1_UART1RST))
#define __HAL_RCC_TIM2_RELEASE_RESET()       (RCC->APBRSTR1 &= ~(RCC_APBRSTR1_TIM2RST))
#define __HAL_RCC_WWDG_RELEASE_RESET()       (RCC->APBRSTR1 &= ~(RCC_APBRSTR1_WWDGRST))
#define __HAL_RCC_SPI1_RELEASE_RESET()       (RCC->APBRSTR1 &= ~(RCC_APBRSTR1_SPI1RST))
#define __HAL_RCC_I3CS_RELEASE_RESET()       (RCC->APBRSTR1 &= ~(RCC_APBRSTR1_I3CSRST))
#define __HAL_RCC_FDCAN1_RELEASE_RESET()     (RCC->APBRSTR1 &= ~(RCC_APBRSTR1_FDCAN1RST))
#define __HAL_RCC_TIM5_RELEASE_RESET()       (RCC->APBRSTR1 &= ~(RCC_APBRSTR1_TIM5RST))
#define __HAL_RCC_SPI2_RELEASE_RESET()       (RCC->APBRSTR1 &= ~(RCC_APBRSTR1_SPI2RST))
#define __HAL_RCC_FDCAN2_RELEASE_RESET()     (RCC->APBRSTR1 &= ~(RCC_APBRSTR1_FDCAN2RST))
#define __HAL_RCC_SPI3_RELEASE_RESET()       (RCC->APBRSTR1 &= ~(RCC_APBRSTR1_SPI3RST))
/**
  * @}
  */

/** @defgroup RCC_APB2_Force_Release_Reset APB2 Force Release Reset
  * @brief  Force or release APB2 peripheral reset.
  * @{
  */
#define __HAL_RCC_APB2_FORCE_RESET()         (RCC->APBRSTR2 = 0xFFFFFFFFU)
#define __HAL_RCC_TIM8_FORCE_RESET()         (RCC->APBRSTR2 |= (RCC_APBRSTR2_TIM8RST))
#define __HAL_RCC_TIM3_FORCE_RESET()         (RCC->APBRSTR2 |= (RCC_APBRSTR2_TIM3RST))
#define __HAL_RCC_TIM6_FORCE_RESET()         (RCC->APBRSTR2 |= (RCC_APBRSTR2_TIM6RST))
#define __HAL_RCC_SPI4_FORCE_RESET()         (RCC->APBRSTR2 |= (RCC_APBRSTR2_SPI4RST))
#define __HAL_RCC_TIM1_FORCE_RESET()         (RCC->APBRSTR2 |= (RCC_APBRSTR2_TIM1RST))
#define __HAL_RCC_TIM4_FORCE_RESET()         (RCC->APBRSTR2 |= (RCC_APBRSTR2_TIM4RST))
#define __HAL_RCC_USART2_FORCE_RESET()       (RCC->APBRSTR2 |= (RCC_APBRSTR2_USART2RST))
#define __HAL_RCC_TIM9_FORCE_RESET()         (RCC->APBRSTR2 |= (RCC_APBRSTR2_TIM9RST))
#define __HAL_RCC_USART3_FORCE_RESET()       (RCC->APBRSTR2 |= (RCC_APBRSTR2_USART3RST))
#define __HAL_RCC_TIM10_FORCE_RESET()        (RCC->APBRSTR2 |= (RCC_APBRSTR2_TIM10RST))
#define __HAL_RCC_DAC_FORCE_RESET()          (RCC->APBRSTR2 |= (RCC_APBRSTR2_DACRST))
#define __HAL_RCC_UART2_FORCE_RESET()        (RCC->APBRSTR2 |= (RCC_APBRSTR2_UART2RST))
#define __HAL_RCC_ADC1_FORCE_RESET()         (RCC->APBRSTR2 |= (RCC_APBRSTR2_ADC1RST))
#define __HAL_RCC_ADC2_FORCE_RESET()         (RCC->APBRSTR2 |= (RCC_APBRSTR2_ADC2RST))
#define __HAL_RCC_UART3_FORCE_RESET()        (RCC->APBRSTR2 |= (RCC_APBRSTR2_UART3RST))
#define __HAL_RCC_TIM14_FORCE_RESET()        (RCC->APBRSTR2 |= (RCC_APBRSTR2_TIM14RST))
#define __HAL_RCC_TIM11_FORCE_RESET()        (RCC->APBRSTR2 |= (RCC_APBRSTR2_TIM11RST))
#define __HAL_RCC_I3CM_FORCE_RESET()         (RCC->APBRSTR2 |= (RCC_APBRSTR2_I3CMRST))
#define __HAL_RCC_TIM7_FORCE_RESET()         (RCC->APBRSTR2 |= (RCC_APBRSTR2_TIM7RST))
#define __HAL_RCC_SPI5_FORCE_RESET()         (RCC->APBRSTR2 |= (RCC_APBRSTR2_SPI5RST))
#define __HAL_RCC_UART4_FORCE_RESET()        (RCC->APBRSTR2 |= (RCC_APBRSTR2_UART4RST))
#define __HAL_RCC_DAO_FORCE_RESET()          (RCC->APBRSTR2 |= (RCC_APBRSTR2_DAORST))
#define __HAL_RCC_USBHSPHY_FORCE_RESET()     (RCC->APBRSTR2 |= (RCC_APBRSTR2_USBHSPHYRST))
#define __HAL_RCC_CTC_FORCE_RESET()          (RCC->APBRSTR2 |= (RCC_APBRSTR2_CTCRST))
#define __HAL_RCC_USART4_FORCE_RESET()       (RCC->APBRSTR2 |= (RCC_APBRSTR2_USART4RST))
#define __HAL_RCC_DAI_FORCE_RESET()          (RCC->APBRSTR2 |= (RCC_APBRSTR2_DAIRST))

#define __HAL_RCC_APB2_RELEASE_RESET()       (RCC->APBRSTR2 = 0x00)
#define __HAL_RCC_TIM8_RELEASE_RESET()       (RCC->APBRSTR2 &= ~(RCC_APBRSTR2_TIM8RST))
#define __HAL_RCC_TIM3_RELEASE_RESET()       (RCC->APBRSTR2 &= ~(RCC_APBRSTR2_TIM3RST))
#define __HAL_RCC_TIM6_RELEASE_RESET()       (RCC->APBRSTR2 &= ~(RCC_APBRSTR2_TIM6RST))
#define __HAL_RCC_SPI4_RELEASE_RESET()       (RCC->APBRSTR2 &= ~(RCC_APBRSTR2_SPI4RST))
#define __HAL_RCC_TIM1_RELEASE_RESET()       (RCC->APBRSTR2 &= ~(RCC_APBRSTR2_TIM1RST))
#define __HAL_RCC_TIM4_RELEASE_RESET()       (RCC->APBRSTR2 &= ~(RCC_APBRSTR2_TIM4RST))
#define __HAL_RCC_USART2_RELEASE_RESET()     (RCC->APBRSTR2 &= ~(RCC_APBRSTR2_USART2RST))
#define __HAL_RCC_TIM9_RELEASE_RESET()       (RCC->APBRSTR2 &= ~(RCC_APBRSTR2_TIM9RST))
#define __HAL_RCC_USART3_RELEASE_RESET()     (RCC->APBRSTR2 &= ~(RCC_APBRSTR2_USART3RST))
#define __HAL_RCC_TIM10_RELEASE_RESET()      (RCC->APBRSTR2 &= ~(RCC_APBRSTR2_TIM10RST))
#define __HAL_RCC_DAC_RELEASE_RESET()        (RCC->APBRSTR2 &= ~(RCC_APBRSTR2_DACRST))
#define __HAL_RCC_UART2_RELEASE_RESET()      (RCC->APBRSTR2 &= ~(RCC_APBRSTR2_UART2RST))
#define __HAL_RCC_ADC1_RELEASE_RESET()       (RCC->APBRSTR2 &= ~(RCC_APBRSTR2_ADC1RST))
#define __HAL_RCC_ADC2_RELEASE_RESET()       (RCC->APBRSTR2 &= ~(RCC_APBRSTR2_ADC2RST))
#define __HAL_RCC_UART3_RELEASE_RESET()      (RCC->APBRSTR2 &= ~(RCC_APBRSTR2_UART3RST))
#define __HAL_RCC_TIM14_RELEASE_RESET()      (RCC->APBRSTR2 &= ~(RCC_APBRSTR2_TIM14RST))
#define __HAL_RCC_TIM11_RELEASE_RESET()      (RCC->APBRSTR2 &= ~(RCC_APBRSTR2_TIM11RST))
#define __HAL_RCC_I3CM_RELEASE_RESET()       (RCC->APBRSTR2 &= ~(RCC_APBRSTR2_I3CMRST))
#define __HAL_RCC_TIM7_RELEASE_RESET()       (RCC->APBRSTR2 &= ~(RCC_APBRSTR2_TIM7RST))
#define __HAL_RCC_SPI5_RELEASE_RESET()       (RCC->APBRSTR2 &= ~(RCC_APBRSTR2_SPI5RST))
#define __HAL_RCC_UART4_RELEASE_RESET()      (RCC->APBRSTR2 &= ~(RCC_APBRSTR2_UART4RST))
#define __HAL_RCC_DAO_RELEASE_RESET()        (RCC->APBRSTR2 &= ~(RCC_APBRSTR2_DAORST))
#define __HAL_RCC_USBHSPHY_RELEASE_RESET()   (RCC->APBRSTR2 &= ~(RCC_APBRSTR2_USBHSPHYRST))
#define __HAL_RCC_CTC_RELEASE_RESET()        (RCC->APBRSTR2 &= ~(RCC_APBRSTR2_CTCRST))
#define __HAL_RCC_USART4_RELEASE_RESET()     (RCC->APBRSTR2 &= ~(RCC_APBRSTR2_USART4RST))
#define __HAL_RCC_DAI_RELEASE_RESET()        (RCC->APBRSTR2 &= ~(RCC_APBRSTR2_DAIRST))
/**
  * @}
  */

#define __HAL_RCC_AHB_FORCE_RESET()            (RCC->AHBRSTR = 0xFFFFFFFFU)
#define __HAL_RCC_DMAX_FORCE_RESET()           (RCC->AHBRSTR |= (RCC_AHBRSTR_DMAXRST))
#define __HAL_RCC_DMAH_FORCE_RESET()           (RCC->AHBRSTR |= (RCC_AHBRSTR_DMAHRST))
#define __HAL_RCC_SMC_FORCE_RESET()            (RCC->AHBRSTR |= (RCC_AHBRSTR_SMCRST))
#define __HAL_RCC_OSPI_FORCE_RESET()           (RCC->AHBRSTR |= (RCC_AHBRSTR_OSPIRST))
#define __HAL_RCC_SDMMC_FORCE_RESET()          (RCC->AHBRSTR |= (RCC_AHBRSTR_SDMMCRST))
#define __HAL_RCC_OPIPSRAM1_FORCE_RESET()      (RCC->AHBRSTR |= (RCC_AHBRSTR_OPIPSRAM1RST))
#define __HAL_RCC_OPIPSRAM2_FORCE_RESET()      (RCC->AHBRSTR |= (RCC_AHBRSTR_OPIPSRAM2RST))
#define __HAL_RCC_SE_FORCE_RESET()             (RCC->AHBRSTR |= (RCC_AHBRSTR_SERST))
#define __HAL_RCC_DMC_FORCE_RESET()            (RCC->AHBRSTR |= (RCC_AHBRSTR_DMCRST))
#define __HAL_RCC_ETH_FORCE_RESET()            (RCC->AHBRSTR |= (RCC_AHBRSTR_ETHRST))
#define __HAL_RCC_CRC_FORCE_RESET()            (RCC->AHBRSTR |= (RCC_AHBRSTR_CRCRST))
#define __HAL_RCC_USBFS_FORCE_RESET()          (RCC->AHBRSTR |= (RCC_AHBRSTR_USBFSRST))
#define __HAL_RCC_USBHS_FORCE_RESET()          (RCC->AHBRSTR |= (RCC_AHBRSTR_USBHSRST))
#define __HAL_RCC_JPEG_FORCE_RESET()           (RCC->AHBRSTR |= (RCC_AHBRSTR_JPEGRST))
#define __HAL_RCC_DCMI_FORCE_RESET()           (RCC->AHBRSTR |= (RCC_AHBRSTR_DCMIRST))
#define __HAL_RCC_GPU2D_FORCE_RESET()          (RCC->AHBRSTR |= (RCC_AHBRSTR_GPU2DRST))
#define __HAL_RCC_DC_FORCE_RESET()             (RCC->AHBRSTR |= (RCC_AHBRSTR_DCRST))
#define __HAL_RCC_DSI_FORCE_RESET()            (RCC->AHBRSTR |= (RCC_AHBRSTR_DSIRST))
#define __HAL_RCC_OTFDEC_FORCE_RESET()         (RCC->AHBRSTR |= (RCC_AHBRSTR_OTFDECRST))
#define __HAL_RCC_CAMSNS_FORCE_RESET()         (RCC->AHBRSTR |= (RCC_AHBRSTR_CAMSNSRST))
#define __HAL_RCC_USBHSPHYUTMI_FORCE_RESET()   (RCC->AHBRSTR |= (RCC_AHBRSTR_USBHSPHYUTMIRST))
#define __HAL_RCC_USBHSPHYPOR_FORCE_RESET()    (RCC->AHBRSTR |= (RCC_AHBRSTR_USBHSPHYPORRST))

#define __HAL_RCC_AHB_RELEASE_RESET()          (RCC->AHBRSTR = 0x00)
#define __HAL_RCC_DMAX_RELEASE_RESET()         (RCC->AHBRSTR &= ~(RCC_AHBRSTR_DMAXRST))
#define __HAL_RCC_DMAH_RELEASE_RESET()         (RCC->AHBRSTR &= ~(RCC_AHBRSTR_DMAHRST))
#define __HAL_RCC_SMC_RELEASE_RESET()          (RCC->AHBRSTR &= ~(RCC_AHBRSTR_SMCRST))
#define __HAL_RCC_OSPI_RELEASE_RESET()         (RCC->AHBRSTR &= ~(RCC_AHBRSTR_OSPIRST))
#define __HAL_RCC_SDMMC_RELEASE_RESET()        (RCC->AHBRSTR &= ~(RCC_AHBRSTR_SDMMCRST))
#define __HAL_RCC_OPIPSRAM1_RELEASE_RESET()    (RCC->AHBRSTR &= ~(RCC_AHBRSTR_OPIPSRAM1RST))
#define __HAL_RCC_OPIPSRAM2_RELEASE_RESET()    (RCC->AHBRSTR &= ~(RCC_AHBRSTR_OPIPSRAM2RST))
#define __HAL_RCC_SE_RELEASE_RESET()           (RCC->AHBRSTR &= ~(RCC_AHBRSTR_SERST))
#define __HAL_RCC_DMC_RELEASE_RESET()          (RCC->AHBRSTR &= ~(RCC_AHBRSTR_DMCRST))
#define __HAL_RCC_ETH_RELEASE_RESET()          (RCC->AHBRSTR &= ~(RCC_AHBRSTR_ETHRST))
#define __HAL_RCC_CRC_RELEASE_RESET()          (RCC->AHBRSTR &= ~(RCC_AHBRSTR_CRCRST))
#define __HAL_RCC_USBFS_RELEASE_RESET()        (RCC->AHBRSTR &= ~(RCC_AHBRSTR_USBFSRST))
#define __HAL_RCC_USBHS_RELEASE_RESET()        (RCC->AHBRSTR &= ~(RCC_AHBRSTR_USBHSRST))
#define __HAL_RCC_JPEG_RELEASE_RESET()         (RCC->AHBRSTR &= ~(RCC_AHBRSTR_JPEGRST))
#define __HAL_RCC_DCMI_RELEASE_RESET()         (RCC->AHBRSTR &= ~(RCC_AHBRSTR_DCMIRST))
#define __HAL_RCC_GPU2D_RELEASE_RESET()        (RCC->AHBRSTR &= ~(RCC_AHBRSTR_GPU2DRST))
#define __HAL_RCC_DC_RELEASE_RESET()           (RCC->AHBRSTR &= ~(RCC_AHBRSTR_DCRST))
#define __HAL_RCC_DSI_RELEASE_RESET()          (RCC->AHBRSTR &= ~(RCC_AHBRSTR_DSIRST))
#define __HAL_RCC_OTFDEC_RELEASE_RESET()       (RCC->AHBRSTR &= ~(RCC_AHBRSTR_OTFDECRST))
#define __HAL_RCC_CAMSNS_RELEASE_RESET()       (RCC->AHBRSTR &= ~(RCC_AHBRSTR_CAMSNSRST))
#define __HAL_RCC_USBHSPHYUTMI_RELEASE_RESET() (RCC->AHBRSTR &= ~(RCC_AHBRSTR_USBHSPHYUTMIRST))
#define __HAL_RCC_USBHSPHYPOR_RELEASE_RESET()  (RCC->AHBRSTR &= ~(RCC_AHBRSTR_USBHSPHYPORRST))

/** @defgroup RCC_AHB2_Force_Release_Reset AHB2 Force Release Reset
  * @brief  Force or release APB2 peripheral reset.
  * @{
  */
#define __HAL_RCC_IOP_FORCE_RESET()         (RCC->IOPRSTR = 0xFFFFFFFFU)
#define __HAL_RCC_GPIOA_FORCE_RESET()       (RCC->IOPRSTR |= (RCC_IOPRSTR_GPIOARST))
#define __HAL_RCC_GPIOB_FORCE_RESET()       (RCC->IOPRSTR |= (RCC_IOPRSTR_GPIOBRST))
#define __HAL_RCC_GPIOC_FORCE_RESET()       (RCC->IOPRSTR |= (RCC_IOPRSTR_GPIOCRST))
#define __HAL_RCC_GPIOD_FORCE_RESET()       (RCC->IOPRSTR |= (RCC_IOPRSTR_GPIODRST))
#define __HAL_RCC_GPIOE_FORCE_RESET()       (RCC->IOPRSTR |= (RCC_IOPRSTR_GPIOERST))
#define __HAL_RCC_GPIOF_FORCE_RESET()       (RCC->IOPRSTR |= (RCC_IOPRSTR_GPIOFRST))
#define __HAL_RCC_GPIOG_FORCE_RESET()       (RCC->IOPRSTR |= (RCC_IOPRSTR_GPIOGRST))
#define __HAL_RCC_GPIOH_FORCE_RESET()       (RCC->IOPRSTR |= (RCC_IOPRSTR_GPIOHRST))

#define __HAL_RCC_IOP_RELEASE_RESET()       (RCC->IOPRSTR = 0x00)
#define __HAL_RCC_GPIOA_RELEASE_RESET()     (RCC->IOPRSTR &= ~(RCC_IOPRSTR_GPIOARST))
#define __HAL_RCC_GPIOB_RELEASE_RESET()     (RCC->IOPRSTR &= ~(RCC_IOPRSTR_GPIOBRST))
#define __HAL_RCC_GPIOC_RELEASE_RESET()     (RCC->IOPRSTR &= ~(RCC_IOPRSTR_GPIOCRST))
#define __HAL_RCC_GPIOD_RELEASE_RESET()     (RCC->IOPRSTR &= ~(RCC_IOPRSTR_GPIODRST))
#define __HAL_RCC_GPIOE_RELEASE_RESET()     (RCC->IOPRSTR &= ~(RCC_IOPRSTR_GPIOERST))
#define __HAL_RCC_GPIOF_RELEASE_RESET()     (RCC->IOPRSTR &= ~(RCC_IOPRSTR_GPIOFRST))
#define __HAL_RCC_GPIOG_RELEASE_RESET()     (RCC->IOPRSTR &= ~(RCC_IOPRSTR_GPIOGRST))
#define __HAL_RCC_GPIOH_RELEASE_RESET()     (RCC->IOPRSTR &= ~(RCC_IOPRSTR_GPIOHRST))
/**
  * @}
  */

/** @defgroup RCC_HSI_Configuration HSI Configuration
  * @{
  */

/** @brief  Macros to enable or disable the Internal High Speed oscillator (HSI).
  * @note   The HSI is stopped by hardware when entering STOP and STANDBY modes.
  * @note   HSI can not be stopped if it is used as system clock source. In this case,
  *         you have to select another source of the system clock then stop the HSI.
  * @note   After enabling the HSI, the application software should wait on HSIRDY
  *         flag to be set indicating that HSI clock is stable and can be used as
  *         system clock source.
  * @note   When the HSI is stopped, HSIRDY flag goes low after 6 HSI oscillator
  *         clock cycles.
  */
#define __HAL_RCC_HSI_ENABLE()  SET_BIT(RCC->CR, RCC_CR_HSION)
#define __HAL_RCC_HSI_DISABLE() CLEAR_BIT(RCC->CR, RCC_CR_HSION)

/** @brief  Macro to adjust the Internal High Speed 16MHz oscillator (HSI) calibration value.
  * @note   The calibration is used to compensate for the variations in voltage
  *         and temperature that influence the frequency of the internal HSI RC.
  * @param  __HSICALIBRATIONVALUE__ specifies the calibration trimming value
  *         (default is RCC_HSICALIBRATION_DEFAULT).
  *         This parameter must be a number between 0 and 0x1F.
  * @retval None
  */
#define __HAL_RCC_HSI_CALIBRATIONVALUE_ADJUST(__HSICALIBRATIONVALUE__) \
                  MODIFY_REG(RCC->ICSCR, RCC_ICSCR_HSITRIM, (__HSICALIBRATIONVALUE__) << RCC_ICSCR_HSITRIM_Pos)

/** @brief  Macro to configure the HSISYS clock.
  * @param  __HSIDIV__ specifies the HSI division factor.
  *          This parameter can be one of the following values:
  *            @arg @ref RCC_HSI_DIV1   HSI clock source is divided by 1
  *            @arg @ref RCC_HSI_DIV2   HSI clock source is divided by 2
  *            @arg @ref RCC_HSI_DIV4   HSI clock source is divided by 4
  *            @arg @ref RCC_HSI_DIV8   HSI clock source is divided by 8
  *            @arg @ref RCC_HSI_DIV16  HSI clock source is divided by 16
  *            @arg @ref RCC_HSI_DIV32  HSI clock source is divided by 32
  *            @arg @ref RCC_HSI_DIV64  HSI clock source is divided by 64
  *            @arg @ref RCC_HSI_DIV128 HSI clock source is divided by 128
  */
#define __HAL_RCC_HSI_CONFIG(__HSIDIV__) \
                 MODIFY_REG(RCC->CR, RCC_CR_HSIDIV, (__HSIDIV__))

/**
  * @brief    Macros to enable or disable the force of the Internal High Speed oscillator (HSI)
  *           in STOP mode to be quickly available as kernel clock for I2Cs.
  * @note     Keeping the HSI ON in STOP mode allows to avoid slowing down the communication
  *           speed because of the HSI startup time.
  * @note     The enable of this function has not effect on the HSION bit.
  * @retval None
  */
#define __HAL_RCC_HSISTOP_ENABLE()     SET_BIT(RCC->CR, RCC_CR_HSIKERON)

#define __HAL_RCC_HSISTOP_DISABLE()    CLEAR_BIT(RCC->CR, RCC_CR_HSIKERON)
/**
  * @}
  */

/** @defgroup RCC_HSI48_Configuration HSI48 Configuration
  * @{
  */
/** @brief  Macros to enable or disable the HSI48.
  */
#define __HAL_RCC_HSI48_ENABLE()  SET_BIT(RCC->CRRCR, RCC_CRRCR_HSI48ON)
#define __HAL_RCC_HSI48_DISABLE() CLEAR_BIT(RCC->CRRCR, RCC_CRRCR_HSI48ON)
  
/** @brief  Macro to adjust the Internal High Speed 48MHz oscillator (HSI48) calibration value.
  * @note   The calibration is used to compensate for the variations in voltage
  *         and temperature that influence the frequency of the internal HSI48 RC.
  * @param  __HSI48CALIBRATIONVALUE__ specifies the calibration trimming value
  *         (default is RCC_HSI48CALIBRATION_DEFAULT).
  *         This parameter must be a number between 0 and 0x7F.
  * @retval None
  */
#define __HAL_RCC_HSI48_CALIBRATIONVALUE_ADJUST(__HSI48CALIBRATIONVALUE__) \
                  MODIFY_REG(RCC->CRRCR, RCC_CRRCR_HSI48TRIM, (__HSI48CALIBRATIONVALUE__) << RCC_CRRCR_HSI48TRIM_Pos)

/** @brief  Macro to configure the HSI48 Temperature coefficient.
  * @param  __TC__ specifies the HSI48 Temperature coefficient.
  *          This parameter can be one of the following values:
  *            @arg @ref RCC_HSI48_TC_NONE
  *            @arg @ref RCC_HSI48_TC1
  *            @arg @ref RCC_HSI48_TC2
  *            @arg @ref RCC_HSI48_TC3
  *            @arg @ref RCC_HSI48_TC4
  *            @arg @ref RCC_HSI48_TC5
  *            @arg @ref RCC_HSI48_TC6
  *            @arg @ref RCC_HSI48_TC7
  */
#define __HAL_RCC_HSI48_TC_CONFIG(__TC__) \
                 MODIFY_REG(RCC->CRRCR, RCC_CRRCR_HSI48TCSEL, (__TC__))
/**
  * @}
  */
  
/** @defgroup RCC_LSI_Configuration  LSI Configuration
  * @{
  */

/** @brief Macro to enable the Internal Low Speed oscillator (LSI).
  * @note   After enabling the LSI, the application software should wait on
  *         LSIRDY flag to be set indicating that LSI clock is stable and can
  *         be used to clock the IWDG and/or the RTC.
  */
#define __HAL_RCC_LSI_ENABLE()  SET_BIT(RCC->BDCR, RCC_BDCR_LSION)

/** @brief Macro to disable the Internal Low Speed oscillator (LSI).
  * @note   LSI can not be disabled if the IWDG is running.
  * @note   When the LSI is stopped, LSIRDY flag goes low after 6 LSI oscillator
  *         clock cycles.
  */
#define __HAL_RCC_LSI_DISABLE() CLEAR_BIT(RCC->BDCR, RCC_BDCR_LSION)

/**
  * @}
  */
#if defined(RCC_HSE_SUPPORT) 
/** @defgroup RCC_HSE_Configuration HSE Configuration
  * @{
  */

/**
  * @brief  Macro to configure the External High Speed oscillator (HSE).
  * @note   Transition HSE Bypass to HSE On and HSE On to HSE Bypass are not
  *         supported by this macro. User should request a transition to HSE Off
  *         first and then HSE On or HSE Bypass.
  * @note   After enabling the HSE (RCC_HSE_ON or RCC_HSE_Bypass), the application
  *         software should wait on HSERDY flag to be set indicating that HSE clock
  *         is stable and can be used to clock the PLL and/or system clock.
  * @note   HSE state can not be changed if it is used directly or through the
  *         PLL as system clock. In this case, you have to select another source
  *         of the system clock then change the HSE state (ex. disable it).
  * @note   The HSE is stopped by hardware when entering STOP and STANDBY modes.
  * @note   This function reset the CSSON bit, so if the clock security system(CSS)
  *         was previously enabled you have to enable it again after calling this
  *         function.
  * @param  __STATE__ specifies the new state of the HSE.
  *          This parameter can be one of the following values:
  *            @arg @ref RCC_HSE_OFF turn OFF the HSE oscillator, HSERDY flag goes low after
  *                              6 HSE oscillator clock cycles.
  *            @arg @ref RCC_HSE_ON turn ON the HSE oscillator
  *            @arg @ref RCC_HSE_BYPASS HSE oscillator bypassed with external clock
  */
#define __HAL_RCC_HSE_CONFIG(__STATE__)                                     \
                    do{                                                     \
                      if ((__STATE__) == RCC_HSE_ON)                        \
                      {                                                     \
                        SET_BIT(RCC->CR, RCC_CR_HSEON);                     \
                      }                                                     \
                      else if ((__STATE__) == RCC_HSE_BYPASS)               \
                      {                                                     \
                        SET_BIT(RCC->CR, RCC_CR_HSEBYP);                    \
                        SET_BIT(RCC->CR, RCC_CR_HSEON);                     \
                      }                                                     \
                      else                                                  \
                      {                                                     \
                        CLEAR_BIT(RCC->CR, RCC_CR_HSEON);                   \
                        CLEAR_BIT(RCC->CR, RCC_CR_HSEBYP);                  \
                      }                                                     \
                    }while(0U)

/**
  * @brief  Macro to configure the HSE frequency range.
  * @param  __FREQ__ specifies the HSE frequency range.
  *          This parameter can be one of the following values:
                 @arg @ref RCC_HSE_4_8MHz
  *              @arg @ref RCC_HSE_8_16MHz
  *              @arg @ref RCC_HSE_16_24MHz
  *              @arg @ref RCC_HSE_24_32MHz
  */
#define __HAL_RCC_HSE_FREQ_CONFIG(__FREQ__)    MODIFY_REG(RCC->ECSCR, RCC_ECSCR_HSEDRV, (__FREQ__))

/**
  * @brief    Macros to enable or disable the analog filtering of the External High Speed oscillator (HSE).
  * @retval None
  */
#define __HAL_RCC_HSE_FILTER_ENABLE()     CLEAR_BIT(RCC->ECSCR, RCC_ECSCR_HSEFILTEN)

#define __HAL_RCC_HSE_FILTER_DISABLE()    SET_BIT(RCC->ECSCR, RCC_ECSCR_HSEFILTEN)

/** @brief  Macro to configure the HSE settling time.
  * @param  __TIME__ specifies the HSE settling time.
  *          This parameter can be one of the following values:
  *            @arg @ref RCC_HSE_STARTUP_NONE     Direct output regardless of stabilization time.
  *            @arg @ref RCC_HSE_STARTUP_LOW      It is output after 2048 HSE clock cycles. 
                                                  If HSEBYP is set, it is output after 1024 clock cycles.
  *            @arg @ref RCC_HSE_STARTUP_MEDIUM   It is output after 4096 HSE clock cycles.
                                                  If HSEBYP is set, it is output after 2048 clock cycles.
  *            @arg @ref RCC_HSE_STARTUP_HIGH     It is output after 8192 HSE clock cycles.
                                                  If HSEBYP is set, it is output after 4096 clock cycles.
  */
#define __HAL_RCC_HSE_STARTUP_DELAY(__TIME__)   MODIFY_REG(RCC->ECSCR, RCC_ECSCR_HSERDYSEL ,(__TIME__))
/** 
  * @}
  */
#endif
#if defined(RCC_LSE_SUPPORT)
/** @defgroup RCC_LSE_Configuration LSE Configuration
  * @{
  */
/**
  * @brief  Macro to configure the External Low Speed oscillator (LSE).
  * @note Transitions LSE Bypass to LSE On and LSE On to LSE Bypass are not supported by this macro.
  * @note   As the LSE is in the Backup domain and write access is denied to
  *         this domain after reset, you have to enable write access using
  *         @ref HAL_PWR_EnableBkUpAccess() function before to configure the LSE
  *         (to be done once after reset).
  * @note   After enabling the LSE (RCC_LSE_ON or RCC_LSE_BYPASS), the application
  *         software should wait on LSERDY flag to be set indicating that LSE clock
  *         is stable and can be used to clock the RTC.
  * @param  __STATE__ specifies the new state of the LSE.
  *         This parameter can be one of the following values:
  *            @arg @ref RCC_LSE_OFF turn OFF the LSE oscillator, LSERDY flag goes low after
  *                              6 LSE oscillator clock cycles.
  *            @arg @ref RCC_LSE_ON turn ON the LSE oscillator.
  *            @arg @ref RCC_LSE_BYPASS LSE oscillator bypassed with external clock.
  */
#define __HAL_RCC_LSE_CONFIG(__STATE__)                                     \
                    do{                                                     \
                      if ((__STATE__) == RCC_LSE_ON)                        \
                      {                                                     \
                        MODIFY_REG(RCC->BDCR, RCC_BDCR_LSEEN, RCC_LSE_ON);  \
                      }                                                     \
                      else if ((__STATE__) == RCC_LSE_BYPASS)               \
                      {                                                     \
                        SET_BIT(RCC->BDCR, RCC_BDCR_LSEBYP);                \
                        MODIFY_REG(RCC->BDCR, RCC_BDCR_LSEEN, RCC_LSE_ON);  \
                      }                                                     \
                      else                                                  \
                      {                                                     \
                        MODIFY_REG(RCC->BDCR, RCC_BDCR_LSEEN, RCC_LSE_OFF); \
                        CLEAR_BIT(RCC->BDCR, RCC_BDCR_LSEBYP);              \
                      }                                                     \
                    }while(0U)

/**
  * @brief  Macro to configure the LSE drive capability.
  * @param  __DRIVER__ specifies the LSE drive capability.
  *          This parameter can be one of the following values:
  *              @arg @ref RCC_LSEDRIVE_LOW
  *              @arg @ref RCC_LSEDRIVE_MEDIUM
  *              @arg @ref RCC_LSEDRIVE_HIGH
  *              @arg @ref RCC_LSEDRIVE_VERY_HIGH
  */
#define __HAL_RCC_LSE_DRIVER_CONFIG(__DRIVER__)   MODIFY_REG(RCC->BDCR, RCC_BDCR_LSEDRV, (__DRIVER__))

/** @brief  Macro to configure the LSE settling time.
  * @param  __TIME__ specifies the LSE settling time.
  *          This parameter can be one of the following values:
  *            @arg @ref RCC_LSE_STARTUP_NONE     Direct output regardless of stabilization time.
  *            @arg @ref RCC_LSE_STARTUP_LOW      It is output after 2048 LSE clock cycles. 
                                                  If LSEBYP is set, it is output after 1024 clock cycles.
  *            @arg @ref RCC_LSE_STARTUP_MEDIUM   It is output after 4096 LSE clock cycles.
                                                  If LSEBYP is set, it is output after 2048 clock cycles.
  *            @arg @ref RCC_LSE_STARTUP_HIGH     It is output after 8192 LSE clock cycles.
                                                  If LSEBYP is set, it is output after 4096 clock cycles.
  */
#define __HAL_RCC_LSE_STARTUP_DELAY(__TIME__)   MODIFY_REG(RCC->BDCR, RCC_BDCR_LSERDYSEL ,(__TIME__))

/**
  * @}
  */
#endif
/** @defgroup RCC_PLL_Configuration PLL Configuration
  * @{
  */

/** @brief Macro to enable the main PLL.
  * @note   After enabling the main PLL, the application software should wait on
  *         PLLRDY flag to be set indicating that PLL clock is stable and can
  *         be used as system clock source.
  * @note   The main PLL is disabled by hardware when entering STOP and STANDBY modes.
  */
#define __HAL_RCC_PLL_ENABLE()          SET_BIT(RCC->CR, RCC_CR_PLLON)

/** @brief Macro to disable the main PLL.
  * @note   The main PLL can not be disabled if it is used as system clock source
  */
#define __HAL_RCC_PLL_DISABLE()         CLEAR_BIT(RCC->CR, RCC_CR_PLLON)

/** @brief Macro to configure the main PLL clock source and multiplication factors.
  * @note   This function must be used only when the main PLL is disabled.
  *
  * @param  __RCC_PLLSOURCE__ specifies the PLL entry clock source.
  *          This parameter can be one of the following values:
  *            @arg @ref RCC_PLLSOURCE_HSI HSI oscillator clock selected as PLL clock entry
  *            @arg @ref RCC_PLLSOURCE_HSE HSE oscillator clock selected as PLL clock entry
  * @param  __PLLMUL__ specifies the multiplication factor for PLL VCO output clock
  *          This parameter must be a number between 2 and 255.
  * @param  __PLLPrediv__ specifies the division factor for PLL
  *          This parameter must be a value of @ref RCC_PLL_Prediv_Factor
  * @param  __PLLPostdiv__ specifies the division factor for PLL
  *          This parameter must be a value of @ref RCC_PLL_Postdiv_Factor
  */
#define __HAL_RCC_PLL_CONFIG(__RCC_PLLSOURCE__, __PLLMUL__,__PLLPrediv__,__PLLPostdiv__) \
                  MODIFY_REG(RCC->PLLCFGR, \
                             (RCC_PLLCFGR_PLLSRC | RCC_PLLCFGR_PLLDIVINT | \
                              RCC_PLLCFGR_PLLPREDIV | RCC_PLLCFGR_PLLPOSTDIV), \
                             ((__RCC_PLLSOURCE__) | (__PLLPrediv__) | (__PLLPostdiv__) | \
                              ((__PLLMUL__) << RCC_PLLCFGR_PLLDIVINT_Pos)))

/** @brief  Get oscillator clock selected as PLL input clock
  * @retval The clock source used for PLL entry. The returned value can be one
  *         of the following:
  *             @arg @ref RCC_PLLSOURCE_HSI HSI oscillator clock selected as PLL input clock
  *             @arg @ref RCC_PLLSOURCE_HSE HSE oscillator clock selected as PLL input clock
  */
#define __HAL_RCC_GET_PLL_OSCSOURCE() ((uint32_t)(READ_BIT(RCC->PLLCFGR, RCC_PLLCFGR_PLLSRC)))

/** @brief Macro to enable the main PLL SSC.
  */
#define __HAL_RCC_PLL_SSC_ENABLE()          SET_BIT(RCC->PLLCR1, RCC_PLLCR1_SSCEN)

/** @brief Macro to disable the main PLL SSC.
  */
#define __HAL_RCC_PLL_SSC_DISABLE()         CLEAR_BIT(RCC->PLLCR1, RCC_PLLCR1_SSCEN)

/** @brief  Macro to adjust the PLL spread spectrum modulation depth.
  * @param  __DEPTH__ specifies the PLL spread spectrum modulation depth.
  *         This parameter must be a number between 0 and 0xFFFFFF.
  * @retval None
  */
#define __HAL_RCC_PLL_SSC_MODULATION_DEPTH(__DEPTH__)   MODIFY_REG(RCC->PLLCR1, RCC_PLLCR1_SSCSTEP, (__DEPTH__) << RCC_PLLCR1_SSCSTEP_Pos)

/** @brief  Macro to extend configuration for the PLL spread spectrum.
  * @param  __ORDER__ specifies the extend configuration for PLL spread spectrum.
  *         This parameter can be one of the following values:
  *         @arg @ref RCC_PLL_DSM_ORDER_2ND
  *         @arg @ref RCC_PLL_DSM_ORDER_3RD
  * @retval None
  */
#define __HAL_RCC_PLL_SSC_DSM_ORDER(__ORDER__)   MODIFY_REG(RCC->PLLCR1, RCC_PLLCR1_PLLOP_0, (__ORDER__))

/** @brief Macro to enable the main PLL SSC fast lock.
  */
#define __HAL_RCC_PLL_SSC_FAST_LOCK_ENABLE()    SET_BIT(RCC->PLLCR1, RCC_PLLCR1_PLLOP_1)

/** @brief Macro to disable the main PLL SSC fast lock.
  */
#define __HAL_RCC_PLL_SSC_FAST_LOCK_DISABLE()   CLEAR_BIT(RCC->PLLCR1, RCC_PLLCR1_PLLOP_1)

/** @brief  Macro to extend configuration for the PLL spread spectrum.
  * @param  __SETTING__ specifies the extend configuration for PLL spread spectrum.
  *         This parameter can be one of the following values:
  *         @arg @ref RCC_PLL_INTEGRAL_CHARGE_PUMP_LI_DIV1
  *         @arg @ref RCC_PLL_INTEGRAL_CHARGE_PUMP_LI_DIV2
  *         @arg @ref RCC_PLL_INTEGRAL_CHARGE_PUMP_LI_DIV3
  *         @arg @ref RCC_PLL_INTEGRAL_CHARGE_PUMP_LI_DIV4
  * @retval None
  */
  
#define __HAL_RCC_PLL_SSC_INTEGRAL_CHARGE_PUMP(__SETTING__)   MODIFY_REG(RCC->PLLCR1, RCC_PLLCR1_PLLOP_3 | RCC_PLLCR1_PLLOP_2, (__SETTING__))
/** @brief  Macro to extend configuration for the PLL spread spectrum.
  * @param  __SETTING__ specifies the extend configuration for PLL spread spectrum.
  *         This parameter can be one of the following values:
  *         @arg @ref RCC_PLL_PROPORTIONAL_CHARGE_PUMP_LP_DIV4
  *         @arg @ref RCC_PLL_PROPORTIONAL_CHARGE_PUMP_LP_DIV2
  * @retval None
  */
#define __HAL_RCC_PLL_SSC_PROPORTIONAL_CHARGE_PUMP(__SETTING__)   MODIFY_REG(RCC->PLLCR1, RCC_PLLCR1_PLLOP_4, (__SETTING__))

/** @brief  Macro to adjust the PLL spread spectrum period.
  * @param  __PERIOD__ specifies the PLL spread spectrum period.
  *         This parameter must be a number between 0 and 0x3FFF.
  * @retval None
  */
#define __HAL_RCC_PLL_SSC_PERIOD(__PERIOD__)   MODIFY_REG(RCC->PLLCR2, RCC_PLLCR2_SSCPERIOD, (__PERIOD__) << RCC_PLLCR2_SSCPERIOD_Pos)

/** @brief  Macro to adjust the PLL spread spectrum period.
  * @param  __STATE__ specifies the new state of the DELTA SIGMA MODULATION.
  *         This parameter can be one of the following values:
  *            @arg @ref RCC_PLL_DSM_ON turn ON the delta sigma modulation.
  *            @arg @ref RCC_PLL_DSM_BYPASS bypass the delta sigma modulation.
  */
#define __HAL_RCC_PLL_DSM_CONFIG(__STATE__)   MODIFY_REG(RCC->PLLCR2, RCC_PLLCR2_DSMBYP, (__STATE__))

/** @brief  Macro to adjust the PLL divider ratio fraction.
  * @param  __DIVFRA__ specifies the PLL divider ratio fraction.
  *         This parameter must be a number between 0 and 0xFFFFFF.
  * @retval None
  */
  #define __HAL_RCC_PLL_SSC_DIVFRA(__DIVFRA__)   MODIFY_REG(RCC->PLLCR3, RCC_PLLCR3_DIVFRA, (__DIVFRA__) << RCC_PLLCR3_DIVFRA_Pos)
/**
  * @}
  */

/** @defgroup RCC_Get_Clock_source Get Clock source
  * @{
  */

/**
  * @brief  Macro to configure the system clock source.
  * @param  __SYSCLKSOURCE__ specifies the system clock source.
  *          This parameter can be one of the following values:
  *              @arg @ref RCC_SYSCLKSOURCE_HSISYS  HSISYS oscillator is used as system clock source.
  *              @arg @ref RCC_SYSCLKSOURCE_HSE     HSE oscillator is used as system clock source.
  *              @arg @ref RCC_SYSCLKSOURCE_PLLCLK  PLL output is used as system clock source.
  */
#define __HAL_RCC_SYSCLK_CONFIG(__SYSCLKSOURCE__) \
                  MODIFY_REG(RCC->CFGR, RCC_CFGR_SW, (__SYSCLKSOURCE__))

/** @brief  Macro to get the clock source used as system clock.
  * @retval The clock source used as system clock. The returned value can be one
  *         of the following:
  *             @arg @ref RCC_SYSCLKSOURCE_STATUS_HSISYS   HSISYS used as system clock
  *             @arg @ref RCC_SYSCLKSOURCE_STATUS_HSE      HSE used as system clock
  *             @arg @ref RCC_SYSCLKSOURCE_STATUS_PLLCLK   PLLCLK used as system clock
  */
#define __HAL_RCC_GET_SYSCLK_SOURCE() ((uint32_t)(READ_BIT(RCC->CFGR,RCC_CFGR_SWS)))

/**
  * @}
  */

/** @defgroup RCCEx_MCOx_Clock_Config RCC Extended MCOx Clock Config
  * @{
  */

/** @brief  Macro to configure the MCO1 clock.
  * @param  __MCOCLKSOURCE__ specifies the MCO clock source.
  *         This parameter can be one of the following values:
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
  * @param  __MCODIV__ specifies the MCO clock prescaler.
  *         This parameter can be one of the following values:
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
  */

#define __HAL_RCC_MCO1_CONFIG(__MCOCLKSOURCE__, __MCODIV__)                 \
                   MODIFY_REG(RCC->CFGR, RCC_CFGR_MCO1SEL | RCC_CFGR_MCO1PRE, (((__MCOCLKSOURCE__) | (__MCODIV__)) << RCC_CFGR_MCO1SEL_Pos))
  
/** @brief  Macro to configure the MCO2 clock.
  * @param  __MCOCLKSOURCE__ specifies the MCO clock source.
  *         This parameter can be one of the following values:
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
  * @param  __MCODIV__ specifies the MCO clock prescaler.
  *         This parameter can be one of the following values:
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
  */

#define __HAL_RCC_MCO2_CONFIG(__MCOCLKSOURCE__, __MCODIV__)                 \
                   MODIFY_REG(RCC->CFGR2, RCC_CFGR2_MCO2SEL | RCC_CFGR2_MCO2PRE, ((__MCOCLKSOURCE__) | (__MCODIV__)))
/**
  * @}
  */

/** @defgroup RCC_RTC_Clock_Configuration RCC RTC Clock Configuration
* @{
*/

/** @brief Macro to configure the RTC clock (RTCCLK).
  * @note   As the RTC clock configuration bits are in the Backup domain and write
  *         access is denied to this domain after reset, you have to enable write
  *         access using the Power Backup Access macro before to configure
  *         the RTC clock source (to be done once after reset).
  * @note   Once the RTC clock is configured it can't be changed unless the
  *         Backup domain is reset using @ref __HAL_RCC_BACKUPRESET_FORCE() macro, or by
  *         a Power On Reset (POR).
  *
  * @param  __RTC_CLKSOURCE__ specifies the RTC clock source.
  *          This parameter can be one of the following values:
  *             @arg @ref RCC_RTCCLKSOURCE_NONE    No clock selected as RTC clock
  *             @arg @ref RCC_RTCCLKSOURCE_LSE       LSE selected as RTC clock
  *             @arg @ref RCC_RTCCLKSOURCE_LSI       LSI selected as RTC clock
  *             @arg @ref RCC_RTCCLKSOURCE_HSE_DIV32 HSE divided by 32 selected as RTC clock
  * @note   If the LSE or LSI is used as RTC clock source, the RTC continues to
  *         work in STOP and STANDBY modes, and can be used as wakeup source.
  *         However, when the HSE clock is used as RTC clock source, the RTC
  *         cannot be used in STOP and STANDBY modes.
  */
#define __HAL_RCC_RTC_CONFIG(__RTC_CLKSOURCE__) MODIFY_REG(RCC->BDCR, RCC_BDCR_RTCSEL, (__RTC_CLKSOURCE__))

/** @brief Macro to get the RTC clock source.
  * @retval The clock source can be one of the following values:
  *            @arg @ref RCC_RTCCLKSOURCE_NONE    No clock selected as RTC clock
  *            @arg @ref RCC_RTCCLKSOURCE_LSE       LSE selected as RTC clock
  *            @arg @ref RCC_RTCCLKSOURCE_LSI       LSI selected as RTC clock
  *            @arg @ref RCC_RTCCLKSOURCE_HSE_DIV32 HSE divided by 32 selected as RTC clock
  */
#define __HAL_RCC_GET_RTC_SOURCE() (READ_BIT(RCC->BDCR, RCC_BDCR_RTCSEL))

/** @brief Macro to enable the RTC clock.
  * @note   These macros must be used only after the RTC clock source was selected.
  */
#define __HAL_RCC_RTC_ENABLE()          SET_BIT(RCC->BDCR, RCC_BDCR_RTCEN)

/** @brief Macro to disable the RTC clock.
  * @note  These macros must be used only after the RTC clock source was selected.
  */
#define __HAL_RCC_RTC_DISABLE()         CLEAR_BIT(RCC->BDCR, RCC_BDCR_RTCEN)

/**
  * @}
  */

/** @brief  Macro to force the Backup domain reset.
  * @note   This function resets the RTC peripheral (including the backup registers)
  *         and the RTC clock source selection in RCC_BDCR register.
  */
#define __HAL_RCC_BACKUPRESET_FORCE()   SET_BIT(RCC->BDCR, RCC_BDCR_BDRST)

/** @brief  Macros to release the Backup domain reset.
  */
#define __HAL_RCC_BACKUPRESET_RELEASE() CLEAR_BIT(RCC->BDCR, RCC_BDCR_BDRST)

/** @brief Macro to configure the IWDG clock (IWDGCLK).
  * @note   As the IWDG clock configuration bits are in the Backup domain and write
  *         access is denied to this domain after reset, you have to enable write
  *         access using the Power Backup Access macro before to configure
  *         the IWDG clock source (to be done once after reset).
  * @param  __IWDG_CLKSOURCE__ specifies the IWDG clock source.
  *          This parameter can be one of the following values:
  *             @arg @ref RCC_IWDGCLKSOURCE_LSI  LSI selected as IWDG clock
  *             @arg @ref RCC_IWDGCLKSOURCE_LSE  LSE selected as IWDG clock
  */
#define __HAL_RCC_IWDG_CONFIG(__IWDG_CLKSOURCE__) MODIFY_REG(RCC->BDCR, RCC_BDCR_IWDGSEL, (__IWDG_CLKSOURCE__))

/** @brief Macro to get the IWDG clock source.
  * @retval The clock source can be one of the following values:
  *             @arg @ref RCC_IWDGCLKSOURCE_LSI  LSI selected as IWDG clock
  *             @arg @ref RCC_IWDGCLKSOURCE_LSE  LSE selected as IWDG clock
  */
#define __HAL_RCC_GET_IWDG_SOURCE() (READ_BIT(RCC->BDCR, RCC_BDCR_IWDGSEL))


/** @defgroup RCC_OPIPSRAM_Clock_Config RCC OPIPSRAM Clock Config
  * @{
  */

/** @brief  Macro to configure the OPIPSRAM clock.
  * @param  __OPIPSRAMDIV__ specifies the OPIPSRAM clock prescaler.
  *         This parameter must be a number between 1 and 16.
  */
#define __HAL_RCC_OPIPSRAMDIV_CONFIG( __OPIPSRAMDIV__)                 \
                   MODIFY_REG(RCC->CFGR2, RCC_CFGR2_OPIPSRAMPRE, ((uint32_t)((__OPIPSRAMDIV__) - 1U) << RCC_CFGR2_OPIPSRAMPRE_Pos))
  
/** @brief  Macro to get the OPIPSRAM clock division factor.
  * @retval The OPIPSRAM clock division factor can be a number between 1 and 16.
  */
#define __HAL_RCC_GET_OPIPSRAM_DIV() ((READ_BIT(RCC->CFGR2, RCC_CFGR2_OPIPSRAMPRE) >> RCC_CFGR2_OPIPSRAMPRE_Pos) + 1U)
/**
  * @}
  */

/** @defgroup RCC_FLASH_Clock_Config RCC FLASH Clock Config
  * @{
  */

/** @brief  Macro to configure the FLASH clock.
  * @param  __FLASHDIV__ specifies the FLASH clock prescaler.
  *         This parameter must be a number between 1 and 128.
  */
#define __HAL_RCC_FLASHDIV_CONFIG( __FLASHDIV__)                 \
                   MODIFY_REG(RCC->CFGR3, RCC_CFGR3_FLASHPRE, ((uint32_t)((__FLASHDIV__) - 1U) << RCC_CFGR3_FLASHPRE_Pos))
  
/** @brief  Macro to get the FLASH clock division factor.
  * @retval The FLASH clock division factor can be a number between 1 and 128.
  */
#define __HAL_RCC_GET_FLASH_DIV() ((READ_BIT(RCC->CFGR3, RCC_CFGR3_FLASHPRE) >> RCC_CFGR3_FLASHPRE_Pos) + 1U)
/**
  * @}
  */

/** @defgroup RCC_I3C_Clock_Config RCC I3C Clock Config
  * @{
  */
/** @brief  Macro to configure the I3C clock.
  * @param  __I3CDIV__ specifies the I3C clock prescaler.
  *         This parameter must be a number between 1 and 8.
  */
#define __HAL_RCC_I3CDIV_CONFIG( __I3CDIV__)                 \
                   MODIFY_REG(RCC->CFGR3, RCC_CFGR3_I3CPRE, ((uint32_t)((__I3CDIV__) - 1U) << RCC_CFGR3_I3CPRE_Pos))
  
/** @brief  Macro to get the I3C clock division factor.
  * @retval The I3C clock division factor can be a number between 1 and 8.
  */
#define __HAL_RCC_GET_I3C_DIV() ((READ_BIT(RCC->CFGR3, RCC_CFGR3_I3CPRE) >> RCC_CFGR3_I3CPRE_Pos) + 1U)
/**
  * @}
  */

/** @defgroup RCC_SMC_Clock_Config RCC SMC Clock Config
  * @{
  */
/** @brief  Macro to configure the SMC clock.
  * @param  __SMCDIV__ specifies the SMC clock prescaler.
  *         This parameter must be a number between 1 and 16.
  */
#define __HAL_RCC_SMCDIV_CONFIG( __SMCDIV__)                 \
                   MODIFY_REG(RCC->CFGR3, RCC_CFGR3_SMCPRE, ((uint32_t)((__SMCDIV__) - 1U) << RCC_CFGR3_SMCPRE_Pos))
  
/** @brief  Macro to get the SMC clock division factor.
  * @retval The SMC clock division factor can be a number between 1 and 16.
  */
#define __HAL_RCC_GET_SMC_DIV() ((READ_BIT(RCC->CFGR3, RCC_CFGR3_SMCPRE) >> RCC_CFGR3_SMCPRE_Pos) + 1U)
/**
  * @}
  */

/** @defgroup RCC_DMC_Clock_Config RCC DMC Clock Config
  * @{
  */
/** @brief  Macro to configure the DMC clock.
  * @param  __DMCDIV__ specifies the DMC clock prescaler.
  *         This parameter must be a number between 1 and 16.
  */
#define __HAL_RCC_DMCDIV_CONFIG( __DMCDIV__)                 \
                   MODIFY_REG(RCC->CFGR3, RCC_CFGR3_DMCPRE, ((uint32_t)((__DMCDIV__) - 1U) << RCC_CFGR3_DMCPRE_Pos))
  
/** @brief  Macro to get the DMC clock division factor.
  * @retval The DMC clock division factor can be a number between 1 and 16.
  */
#define __HAL_RCC_GET_DMC_DIV() ((READ_BIT(RCC->CFGR3, RCC_CFGR3_DMCPRE) >> RCC_CFGR3_DMCPRE_Pos) + 1U)
/**
  * @}
  */

/** @defgroup RCC_OSPI_Clock_Config RCC OSPI Clock Config
  * @{
  */
/** @brief  Macro to configure the OSPI clock.
  * @param  __OSPIDIV__ specifies the OSPI clock prescaler.
  *         This parameter must be a number between 1 and 8.
  */
#define __HAL_RCC_OSPIDIV_CONFIG( __OSPIDIV__)                 \
                   MODIFY_REG(RCC->CFGR3, RCC_CFGR3_OSPIREFPRE, ((uint32_t)((__OSPIDIV__) - 1U) << RCC_CFGR3_OSPIREFPRE_Pos))
  
/** @brief  Macro to get the OSPI clock division factor.
  * @retval The OSPI clock division factor can be a number between 1 and 8.
  */
#define __HAL_RCC_GET_OSPI_DIV() ((READ_BIT(RCC->CFGR3, RCC_CFGR3_OSPIREFPRE) >> RCC_CFGR3_OSPIREFPRE_Pos) + 1U)
/**
  * @}
  */
/** @defgroup RCC_SDMMC_Clock_Config RCC SDMMC Clock Config
  * @{
  */
/** @brief  Macro to configure the SDMMC clock.
  * @param  __SDMMCDIV__ specifies the SDMMC clock prescaler.
  *         This parameter must be a number between 1 and 16.
  */
#define __HAL_RCC_SDMMCDIV_CONFIG( __SDMMCDIV__)                 \
                   MODIFY_REG(RCC->CFGR3, RCC_CFGR3_SDMMCPRE, ((uint32_t)((__SDMMCDIV__) - 1U) << RCC_CFGR3_SDMMCPRE_Pos))
  
/** @brief  Macro to get the SDMMC clock division factor.
  * @retval The SDMMC clock division factor can be a number between 1 and 16.
  */
#define __HAL_RCC_GET_SDMMC_DIV() ((READ_BIT(RCC->CFGR3, RCC_CFGR3_SDMMCPRE) >> RCC_CFGR3_SDMMCPRE_Pos) + 1U)
/**
  * @}
  */

/** @defgroup RCC_Flags_Interrupts_Management Flags Interrupts Management
  * @brief macros to manage the specified RCC Flags and interrupts.
  * @{
  */

/** @brief Enable RCC interrupt.
  * @param  __INTERRUPT__ specifies the RCC interrupt sources to be enabled.
  *          This parameter can be any combination of the following values:
  *            @arg @ref RCC_IT_LSIRDY LSI ready interrupt
  *            @arg @ref RCC_IT_LSERDY LSE ready interrupt
  *            @arg @ref RCC_IT_HSIRDY HSI ready interrupt
  *            @arg @ref RCC_IT_HSERDY HSE ready interrupt
  *            @arg @ref RCC_IT_PLLRDY main PLL ready interrupt
  *            @arg @ref RCC_IT_HSI48RDY HSI48 ready interrupt
  */
#define __HAL_RCC_ENABLE_IT(__INTERRUPT__) SET_BIT(RCC->CIER, (__INTERRUPT__))

/** @brief Disable RCC interrupt.
  * @param  __INTERRUPT__ specifies the RCC interrupt sources to be disabled.
  *          This parameter can be any combination of the following values:
  *            @arg @ref RCC_IT_LSIRDY LSI ready interrupt
  *            @arg @ref RCC_IT_LSERDY LSE ready interrupt
  *            @arg @ref RCC_IT_HSIRDY HSI ready interrupt
  *            @arg @ref RCC_IT_HSERDY HSE ready interrupt
  *            @arg @ref RCC_IT_PLLRDY main PLL ready interrupt
  *            @arg @ref RCC_IT_HSI48RDY HSI48 ready interrupt
  */
#define __HAL_RCC_DISABLE_IT(__INTERRUPT__) CLEAR_BIT(RCC->CIER, (__INTERRUPT__))

/** @brief Clear the RCC's interrupt pending bits.
  * @param  __INTERRUPT__ specifies the interrupt pending bit to clear.
  *          This parameter can be any combination of the following values:
  *            @arg @ref RCC_IT_LSIRDY LSI ready interrupt
  *            @arg @ref RCC_IT_LSERDY LSE ready interrupt
  *            @arg @ref RCC_IT_HSIRDY HSI ready interrupt
  *            @arg @ref RCC_IT_HSERDY HSE ready interrupt
  *            @arg @ref RCC_IT_PLLRDY main PLL ready interrupt
  *            @arg @ref RCC_IT_HSI48RDY HSI48 ready interrupt
  *            @arg @ref RCC_IT_CSS HSE Clock security system interrupt
  *            @arg @ref RCC_IT_LSECSS LSE Clock security system interrupt
  */
#define __HAL_RCC_CLEAR_IT(__INTERRUPT__) (RCC->CICR = (__INTERRUPT__))

/** @brief Check the RCC's interrupt has occurred or not.
  * @param  __INTERRUPT__ specifies the RCC interrupt source to check.
  *          This parameter can be one of the following values:
  *            @arg @ref RCC_IT_LSIRDY LSI ready interrupt
  *            @arg @ref RCC_IT_LSERDY LSE ready interrupt
  *            @arg @ref RCC_IT_HSIRDY HSI ready interrupt
  *            @arg @ref RCC_IT_HSERDY HSE ready interrupt
  *            @arg @ref RCC_IT_PLLRDY main PLL ready interrupt
  *            @arg @ref RCC_IT_HSI48RDY HSI48 ready interrupt
  *            @arg @ref RCC_IT_CSS HSE Clock security system interrupt
  *            @arg @ref RCC_IT_LSECSS LSE Clock security system interrupt
  * @retval The new state of __INTERRUPT__ (TRUE or FALSE).
  */
#define __HAL_RCC_GET_IT(__INTERRUPT__) ((RCC->CIFR & (__INTERRUPT__)) == (__INTERRUPT__))

/** @brief Set RMVF bit to clear the reset flags.
  */
#define __HAL_RCC_CLEAR_RESET_FLAGS() (RCC->CSR |= RCC_CSR_RMVF)

/** @brief  Check RCC flag is set or not.
  * @param  __FLAG__ specifies the flag to check.
  *          This parameter can be one of the following values:
  *            @arg @ref RCC_FLAG_HSIRDY     HSI oscillator clock ready.
  *            @arg @ref RCC_FLAG_HSERDY     HSE oscillator clock ready.
  *            @arg @ref RCC_FLAG_PLLRDY     Main PLL clock ready.
  *            @arg @ref RCC_FLAG_LSERDY     LSE oscillator clock ready.
  *            @arg @ref RCC_FLAG_LSECSSD    Clock security system failure on LSE oscillator detection.
  *            @arg @ref RCC_FLAG_LSIRDY     LSI oscillator clock ready.
               @arg @ref RCC_FLAG_DSIRST     DSI reset flag
               @arg @ref RCC_FLAG_MEDIARST   MEDIA reset flag
  *            @arg @ref RCC_FLAG_USBHSRST   USBHS reset.
  *            @arg @ref RCC_FLAG_PERIRST    PERI reset.
               @arg @ref RCC_FLAG_BORRST     BOR reset flag
               @arg @ref RCC_FLAG_OBLRRST    Option byte loader reset flag
  *            @arg @ref RCC_FLAG_PINRST     Pin reset.
  *            @arg @ref RCC_FLAG_PORRST     POR reset.
  *            @arg @ref RCC_FLAG_SFTRST     Software reset.
  *            @arg @ref RCC_FLAG_IWDGRST    Independent Watchdog reset.
  *            @arg @ref RCC_FLAG_WWDGRST    Window Watchdog reset.
  *            @arg @ref RCC_FLAG_LPWRRST    Low Power reset.
  *            @arg @ref RCC_FLAG_HSI48RDY   HSI48 clock ready.
  * @retval The new state of __FLAG__ (TRUE or FALSE).
  */
#define __HAL_RCC_GET_FLAG(__FLAG__) (((((((__FLAG__) >> 5U) == CR_REG_INDEX)? RCC->CR : \
                                        ((((__FLAG__) >> 5U) == BDCR_REG_INDEX)? RCC->BDCR : \
                                        ((((__FLAG__) >> 5U) == CSR_REG_INDEX)? RCC->CSR : RCC->CRRCR))) & \
                                       (1U << ((__FLAG__) & RCC_FLAG_MASK))) != RESET) ? 1U : 0U)

/**
  * @}
  */

/**
  * @}
  */

/* Include RCC HAL Extension module */
#include "py32h859_hal_rcc_ex.h"

/* Exported functions --------------------------------------------------------*/
/** @addtogroup RCC_Exported_Functions
  * @{
  */

/** @addtogroup RCC_Exported_Functions_Group1
  * @{
  */

/* Initialization and de-initialization functions  ******************************/
HAL_StatusTypeDef HAL_RCC_DeInit(void);
HAL_StatusTypeDef HAL_RCC_OscConfig(RCC_OscInitTypeDef  *RCC_OscInitStruct);
HAL_StatusTypeDef HAL_RCC_ClockConfig(RCC_ClkInitTypeDef  *RCC_ClkInitStruct, uint32_t FLatency);

/**
  * @}
  */

/** @addtogroup RCC_Exported_Functions_Group2
  * @{
  */

/* Peripheral Control functions  ************************************************/
void              HAL_RCC_MCOConfig(uint32_t RCC_MCOx, uint32_t RCC_MCOSource, uint32_t RCC_MCODiv);
#if defined(RCC_HSE_SUPPORT) 
void              HAL_RCC_EnableCSS(void);
void              HAL_RCC_DisableCSS(void);
#endif
#if defined(RCC_LSE_SUPPORT)
void              HAL_RCC_EnableLSECSS(void);
void              HAL_RCC_DisableLSECSS(void);
void              HAL_RCC_LSECSSCallback(void);
#endif
uint32_t          HAL_RCC_GetSysClockFreq(void);
uint32_t          HAL_RCC_GetBUSCLKFreq(void);
uint32_t          HAL_RCC_GetHCLKFreq(void);
uint32_t          HAL_RCC_GetPCLK1Freq(void);
uint32_t          HAL_RCC_GetPCLK2Freq(void);
uint32_t          HAL_RCC_GetPCLK3Freq(void);
uint32_t          HAL_RCC_GetPCLK4Freq(void);
void              HAL_RCC_GetOscConfig(RCC_OscInitTypeDef  *RCC_OscInitStruct);
void              HAL_RCC_GetClockConfig(RCC_ClkInitTypeDef  *RCC_ClkInitStruct, uint32_t *pFLatency);

/* CSS NMI IRQ handler */
void              HAL_RCC_NMI_IRQHandler(void);
#if defined(RCC_HSE_SUPPORT) 
/* User Callbacks in non blocking mode (IT mode) */
void              HAL_RCC_CSSCallback(void);
#endif
/**
  * @}
  */

/**
  * @}
  */

/** @addtogroup RCC_Private_Constants
  * @{
  */

/** @defgroup RCC_Timeout RCC Timeout
  * @{
  */

/* Disable Backup domain write protection state change timeout */
#define RCC_DBP_TIMEOUT_VALUE          100U    /* 100 ms */
#define RCC_BDRST_TIMEOUT_VALUE        2U      /* 2 ms */
/* LSE state change timeout */
#if defined(RCC_LSE_SUPPORT)
#define RCC_LSE_TIMEOUT_VALUE          LSE_STARTUP_TIMEOUT
#endif
#define CLOCKSWITCH_TIMEOUT_VALUE      5000    /* 5 s    */
#if defined(RCC_HSE_SUPPORT)
#define HSE_TIMEOUT_VALUE              HSE_STARTUP_TIMEOUT
#endif
#define HSI_TIMEOUT_VALUE              2U      /* 2 ms (minimum Tick + 1) */
#define HSI48_TIMEOUT_VALUE            2U      /* 2 ms (minimum Tick + 1) */
#define LSI_TIMEOUT_VALUE              2U      /* 2 ms (minimum Tick + 1) */
#define PLL_TIMEOUT_VALUE              2U      /* 2 ms (minimum Tick + 1) */
#define FREQ_210MHZ                    (210000000U)
#define FREQ_420MHZ                    (420000000U)
/**
  * @}
  */

/* Defines used for Flags */
#define CR_REG_INDEX                     ((uint8_t)1)
#define BDCR_REG_INDEX                   ((uint8_t)2)
#define CSR_REG_INDEX                    ((uint8_t)3)
#define CRRCR_REG_INDEX                  ((uint8_t)4)

#define RCC_FLAG_MASK                    ((uint8_t)0x1F)
/**
  * @}
  */

/** @addtogroup RCC_Private_Macros
  * @{
  */
#if defined(RCC_HSE_SUPPORT)
#define IS_RCC_PLLSOURCE(__SOURCE__)                  (((__SOURCE__) == RCC_PLLSOURCE_HSI) || \
                                                       ((__SOURCE__) == RCC_PLLSOURCE_HSE))
#else
#define IS_RCC_PLLSOURCE(__SOURCE__)                  ((__SOURCE__) == RCC_PLLSOURCE_HSI)
#endif
#if defined(RCC_LSE_SUPPORT) && defined(RCC_HSE_SUPPORT)
#define IS_RCC_OSCILLATORTYPE(__OSCILLATOR__)         (((__OSCILLATOR__) == RCC_OSCILLATORTYPE_NONE)                           || \
                                                       (((__OSCILLATOR__) & RCC_OSCILLATORTYPE_HSE) == RCC_OSCILLATORTYPE_HSE) || \
                                                       (((__OSCILLATOR__) & RCC_OSCILLATORTYPE_HSI) == RCC_OSCILLATORTYPE_HSI) || \
                                                       (((__OSCILLATOR__) & RCC_OSCILLATORTYPE_LSI) == RCC_OSCILLATORTYPE_LSI) || \
                                                       (((__OSCILLATOR__) & RCC_OSCILLATORTYPE_LSE) == RCC_OSCILLATORTYPE_LSE) || \
                                                       (((__OSCILLATOR__) & RCC_OSCILLATORTYPE_HSI48) == RCC_OSCILLATORTYPE_HSI48))
#elif defined(RCC_HSE_SUPPORT) 
#define IS_RCC_OSCILLATORTYPE(__OSCILLATOR__)         (((__OSCILLATOR__) == RCC_OSCILLATORTYPE_NONE)                           || \
                                                       (((__OSCILLATOR__) & RCC_OSCILLATORTYPE_HSE) == RCC_OSCILLATORTYPE_HSE) || \
                                                       (((__OSCILLATOR__) & RCC_OSCILLATORTYPE_HSI) == RCC_OSCILLATORTYPE_HSI) || \
                                                       (((__OSCILLATOR__) & RCC_OSCILLATORTYPE_LSI) == RCC_OSCILLATORTYPE_LSI) || \
                                                       (((__OSCILLATOR__) & RCC_OSCILLATORTYPE_HSI48) == RCC_OSCILLATORTYPE_HSI48))
#elif defined(RCC_LSE_SUPPORT) 
#define IS_RCC_OSCILLATORTYPE(__OSCILLATOR__)         (((__OSCILLATOR__) == RCC_OSCILLATORTYPE_NONE)                           || \
                                                       (((__OSCILLATOR__) & RCC_OSCILLATORTYPE_HSI) == RCC_OSCILLATORTYPE_HSI) || \
                                                       (((__OSCILLATOR__) & RCC_OSCILLATORTYPE_LSI) == RCC_OSCILLATORTYPE_LSI) || \
                                                       (((__OSCILLATOR__) & RCC_OSCILLATORTYPE_LSE) == RCC_OSCILLATORTYPE_LSE) || \
                                                       (((__OSCILLATOR__) & RCC_OSCILLATORTYPE_HSI48) == RCC_OSCILLATORTYPE_HSI48))
#else
#define IS_RCC_OSCILLATORTYPE(__OSCILLATOR__)         (((__OSCILLATOR__) == RCC_OSCILLATORTYPE_NONE)                           || \
                                                       (((__OSCILLATOR__) & RCC_OSCILLATORTYPE_HSI) == RCC_OSCILLATORTYPE_HSI) || \
                                                       (((__OSCILLATOR__) & RCC_OSCILLATORTYPE_LSI) == RCC_OSCILLATORTYPE_LSI) || \
                                                       (((__OSCILLATOR__) & RCC_OSCILLATORTYPE_HSI48) == RCC_OSCILLATORTYPE_HSI48))
#endif
#if defined(RCC_HSE_SUPPORT)
#define IS_RCC_HSE(__HSE__)                           (((__HSE__) == RCC_HSE_OFF) || ((__HSE__) == RCC_HSE_ON) || \
                                                       ((__HSE__) == RCC_HSE_BYPASS))

#define IS_RCC_HSE_FREQ(__DRIVER__)                   (((__DRIVER__) == RCC_HSE_4_8MHz)   || \
                                                       ((__DRIVER__) == RCC_HSE_8_16MHz)  || \
                                                       ((__DRIVER__) == RCC_HSE_16_24MHz) || \
                                                       ((__DRIVER__) == RCC_HSE_24_32MHz))
#endif

#if defined(RCC_LSE_SUPPORT)
#define IS_RCC_LSE(__LSE__)                           (((__LSE__) == RCC_LSE_OFF) || ((__LSE__) == RCC_LSE_ON) || \
                                                       ((__LSE__) == RCC_LSE_BYPASS))

#define IS_RCC_LSE_DRIVER(__DRIVER__)                 (((__DRIVER__) == RCC_LSEDRIVE_LOW)    || \
                                                       ((__DRIVER__) == RCC_LSEDRIVE_MEDIUM) || \
                                                       ((__DRIVER__) == RCC_LSEDRIVE_HIGH)   || \
                                                       ((__DRIVER__) == RCC_LSEDRIVE_VERY_HIGH ))
#endif
#define IS_RCC_HSI(__HSI__)                           (((__HSI__) == RCC_HSI_OFF) || ((__HSI__) == RCC_HSI_ON))

#define IS_RCC_HSI_CALIBRATION_VALUE(__VALUE__)       ((__VALUE__) <= 0x1FU)

#define IS_RCC_HSIDIV(__DIV__)            (((__DIV__) == RCC_HSI_DIV1)  || ((__DIV__) == RCC_HSI_DIV2) || \
                                           ((__DIV__) == RCC_HSI_DIV4)  || ((__DIV__) == RCC_HSI_DIV8) || \
                                           ((__DIV__) == RCC_HSI_DIV16) || ((__DIV__) == RCC_HSI_DIV32)|| \
                                           ((__DIV__) == RCC_HSI_DIV64) || ((__DIV__) == RCC_HSI_DIV128))

#define IS_RCC_HSI48(__HSI48__)                       (((__HSI48__) == RCC_HSI48_OFF) || ((__HSI48__) == RCC_HSI48_ON))

#define IS_RCC_HSI48_CALIBRATION_VALUE(__VALUE__)     ((__VALUE__) <= 0x7FU)

#define IS_RCC_LSI(__LSI__)                           (((__LSI__) == RCC_LSI_OFF) || ((__LSI__) == RCC_LSI_ON))

#define IS_RCC_PLL(__PLL__)                           (((__PLL__) == RCC_PLL_NONE) || ((__PLL__) == RCC_PLL_OFF) || \
                                                        ((__PLL__) == RCC_PLL_ON))
#if defined(RCC_HSE_SUPPORT) 
#define IS_RCC_PLL_SOURCE(__SOURCE__)                 (((__SOURCE__) == RCC_PLLSOURCE_HSI) || ((__SOURCE__) == RCC_PLLSOURCE_HSE))
#else
#define IS_RCC_PLL_SOURCE(__SOURCE__)                 (((__SOURCE__) == RCC_PLLSOURCE_HSI))
#endif

#define IS_RCC_PLL_MUL(__MUL__)                       ((2U <= (__MUL__)) && ((__MUL__) <= 256U))

#define IS_RCC_PLL_PREDIV(__PLLPREDIV__)              (((__PLLPREDIV__) == RCC_PLL_PREDIV_DIV1) || \
                                                       ((__PLLPREDIV__) == RCC_PLL_PREDIV_DIV2) || \
                                                       ((__PLLPREDIV__) == RCC_PLL_PREDIV_DIV4) || \
                                                       ((__PLLPREDIV__) == RCC_PLL_PREDIV_DIV8))

#define IS_RCC_PLL_POSTDIV(__PLLPOSTDIV__)            (((__PLLPOSTDIV__) == RCC_PLL_POSTDIV_DIV1) || \
                                                       ((__PLLPOSTDIV__) == RCC_PLL_POSTDIV_DIV2) || \
                                                       ((__PLLPOSTDIV__) == RCC_PLL_POSTDIV_DIV4) || \
                                                       ((__PLLPOSTDIV__) == RCC_PLL_POSTDIV_DIV8))

#define IS_RCC_PLL_DSM(__DSM__)                           (((__DSM__) == RCC_PLL_DSM_ON) || ((__DSM__) == RCC_PLL_DSM_BYPASS))

#define IS_RCC_PLL_SSC(__SSC__)                           (((__SSC__) == RCC_PLL_SSC_ON) || ((__SSC__) == RCC_PLL_SSC_OFF))

#define IS_RCC_PLL_SSC_MODULATION_DEPTH(__DEPTH__)        ((__DEPTH__) <= 0xFFFFFFU)

#define IS_RCC_PLL_SSC_PERIOD(__PERIOD__)                 ((1U <= (__PERIOD__)) && ((__PERIOD__) <= 0x2FFFU))

#define IS_RCC_PLL_SSC_DIVFRA(__DIVFRA__)                 ((__DIVFRA__) <= 0xFFFFFFU)

#define IS_RCC_PLL_SSC_DSM_ORDER(__ORDER__)               (((__ORDER__) == RCC_PLL_SSC_DSM_ORDER_2ND) || ((__ORDER__) == RCC_PLL_SSC_DSM_ORDER_3RD))

#define IS_RCC_PLL_SSC_INTEGRAL_CHARGE_PUMP(__DIV__)    (((__DIV__) == RCC_PLL_INTEGRAL_CHARGE_PUMP_LI_DIV1) || \
                                                         ((__DIV__) == RCC_PLL_INTEGRAL_CHARGE_PUMP_LI_DIV2) || \
                                                         ((__DIV__) == RCC_PLL_INTEGRAL_CHARGE_PUMP_LI_DIV3) || \
                                                         ((__DIV__) == RCC_PLL_INTEGRAL_CHARGE_PUMP_LI_DIV4))

#define IS_RCC_PLL_SSC_PROPORTIONAL_CHARGE_PUMP(__DIV__) (((__DIV__) == RCC_PLL_PROPORTIONAL_CHARGE_PUMP_LP_DIV4) || \
                                                          ((__DIV__) == RCC_PLL_PROPORTIONAL_CHARGE_PUMP_LP_DIV4))

#define IS_RCC_CLOCKTYPE(CLK)                         ((((CLK) & RCC_CLOCKTYPE_SYSCLK) == RCC_CLOCKTYPE_SYSCLK) || \
                                                       (((CLK) & RCC_CLOCKTYPE_BUSCLK) == RCC_CLOCKTYPE_BUSCLK) || \
                                                       (((CLK) & RCC_CLOCKTYPE_HCLK)   == RCC_CLOCKTYPE_HCLK)   || \
                                                       (((CLK) & RCC_CLOCKTYPE_PCLK1)  == RCC_CLOCKTYPE_PCLK1)  || \
                                                       (((CLK) & RCC_CLOCKTYPE_PCLK2)  == RCC_CLOCKTYPE_PCLK2)  || \
                                                       (((CLK) & RCC_CLOCKTYPE_PCLK3)  == RCC_CLOCKTYPE_PCLK3)  || \
                                                       (((CLK) & RCC_CLOCKTYPE_PCLK4)  == RCC_CLOCKTYPE_PCLK4))

#if defined(RCC_HSE_SUPPORT) 
#define IS_RCC_SYSCLKSOURCE(__SOURCE__)               (((__SOURCE__) == RCC_SYSCLKSOURCE_HSISYS) || \
                                                       ((__SOURCE__) == RCC_SYSCLKSOURCE_HSE)    || \
                                                       ((__SOURCE__) == RCC_SYSCLKSOURCE_PLLCLK))
#else
#define IS_RCC_SYSCLKSOURCE(__SOURCE__)               (((__SOURCE__) == RCC_SYSCLKSOURCE_HSISYS) || \
                                                       ((__SOURCE__) == RCC_SYSCLKSOURCE_PLLCLK))
#endif
#if defined(RCC_HSE_SUPPORT) 
#define IS_RCC_SYSCLKSOURCE_STATUS(__SOURCE__)        (((__SOURCE__)  == RCC_SYSCLKSOURCE_STATUS_HSISYS) || \
                                                        ((__SOURCE__) == RCC_SYSCLKSOURCE_STATUS_HSE)    || \
                                                        ((__SOURCE__) == RCC_SYSCLKSOURCE_STATUS_PLLCLK))
#else
#define IS_RCC_SYSCLKSOURCE_STATUS(__SOURCE__)        (((__SOURCE__)  == RCC_SYSCLKSOURCE_STATUS_HSISYS) || \
                                                        ((__SOURCE__) == RCC_SYSCLKSOURCE_STATUS_PLLCLK))
#endif

#define IS_RCC_BUSCLK(__BUSCLK__)                     ((1U <= (__BUSCLK__)) && ((__BUSCLK__) <= 256U))

#define IS_RCC_HCLK(__HCLK__)                         ((1U <= (__HCLK__)) && ((__HCLK__) <= 16U))

#define IS_RCC_PCLK(__PCLK__)                         ((1U <= (__PCLK__)) && ((__PCLK__) <= 256U))

#define IS_RCC_MCO(__MCO__)                           (((__MCO__) == RCC_MCO1_PA8) || ((__MCO__) == RCC_MCO1_PF5) || ((__MCO__) == RCC_MCO2_PC9))

#define IS_RCC_MCODIV(__DIV__)                        (((__DIV__) == RCC_MCODIV_1)   || ((__DIV__) == RCC_MCODIV_2) || \
                                                       ((__DIV__) == RCC_MCODIV_4)   || ((__DIV__) == RCC_MCODIV_8) || \
                                                       ((__DIV__) == RCC_MCODIV_16)  || ((__DIV__) == RCC_MCODIV_32) || \
                                                       ((__DIV__) == RCC_MCODIV_64)  || ((__DIV__) == RCC_MCODIV_128) || \
                                                       ((__DIV__) == RCC_MCODIV_256) || ((__DIV__) == RCC_MCODIV_512) || \
                                                       ((__DIV__) == RCC_MCODIV_1024))

#if defined(RCC_LSE_SUPPORT) && defined(RCC_HSE_SUPPORT)
#define IS_RCC_MCOSOURCE(__SOURCE__) (((__SOURCE__) == RCC_MCOSOURCE_NOCLOCK)   || ((__SOURCE__) == RCC_MCOSOURCE_SYSCLK) \
                                    || ((__SOURCE__) == RCC_MCOSOURCE_HSI10M) || ((__SOURCE__) == RCC_MCOSOURCE_HSI) \
                                    || ((__SOURCE__) == RCC_MCOSOURCE_HSE)    || ((__SOURCE__) == RCC_MCOSOURCE_PLLCLK) \
                                    || ((__SOURCE__) == RCC_MCOSOURCE_LSI)    || ((__SOURCE__) == RCC_MCOSOURCE_LSE) \
                                    || ((__SOURCE__) == RCC_MCOSOURCE_BUSCLK) || ((__SOURCE__) == RCC_MCOSOURCE_HCLK1) \
                                    || ((__SOURCE__) == RCC_MCOSOURCE_PCLK1)  || ((__SOURCE__) == RCC_MCOSOURCE_PCLK2) \
                                    || ((__SOURCE__) == RCC_MCOSOURCE_PCLK3)  || ((__SOURCE__) == RCC_MCOSOURCE_PCLK4) \
                                    || ((__SOURCE__) == RCC_MCOSOURCE_HCLK2)  || ((__SOURCE__) == RCC_MCOSOURCE_HSI48M))
#elif defined(RCC_HSE_SUPPORT) 
#define IS_RCC_MCOSOURCE(__SOURCE__) (((__SOURCE__) == RCC_MCOSOURCE_NOCLOCK)   || ((__SOURCE__) == RCC_MCOSOURCE_SYSCLK) \
                                    || ((__SOURCE__) == RCC_MCOSOURCE_HSI10M) || ((__SOURCE__) == RCC_MCOSOURCE_HSI) \
                                    || ((__SOURCE__) == RCC_MCOSOURCE_HSE)    || ((__SOURCE__) == RCC_MCOSOURCE_PLLCLK) \
                                    || ((__SOURCE__) == RCC_MCOSOURCE_LSI) \
                                    || ((__SOURCE__) == RCC_MCOSOURCE_BUSCLK) || ((__SOURCE__) == RCC_MCOSOURCE_HCLK1) \
                                    || ((__SOURCE__) == RCC_MCOSOURCE_PCLK1)  || ((__SOURCE__) == RCC_MCOSOURCE_PCLK2) \
                                    || ((__SOURCE__) == RCC_MCOSOURCE_PCLK3)  || ((__SOURCE__) == RCC_MCOSOURCE_PCLK4) \
                                    || ((__SOURCE__) == RCC_MCOSOURCE_HCLK2)  || ((__SOURCE__) == RCC_MCOSOURCE_HSI48M))
#elif defined(RCC_LSE_SUPPORT) 
#define IS_RCC_MCOSOURCE(__SOURCE__) (((__SOURCE__) == RCC_MCOSOURCE_NOCLOCK)   || ((__SOURCE__) == RCC_MCOSOURCE_SYSCLK) \
                                    || ((__SOURCE__) == RCC_MCOSOURCE_HSI10M) || ((__SOURCE__) == RCC_MCOSOURCE_HSI) \
                                    || ((__SOURCE__) == RCC_MCOSOURCE_PLLCLK) \
                                    || ((__SOURCE__) == RCC_MCOSOURCE_LSI)    || ((__SOURCE__) == RCC_MCOSOURCE_LSE) \
                                    || ((__SOURCE__) == RCC_MCOSOURCE_BUSCLK) || ((__SOURCE__) == RCC_MCOSOURCE_HCLK1) \
                                    || ((__SOURCE__) == RCC_MCOSOURCE_PCLK1)  || ((__SOURCE__) == RCC_MCOSOURCE_PCLK2) \
                                    || ((__SOURCE__) == RCC_MCOSOURCE_PCLK3)  || ((__SOURCE__) == RCC_MCOSOURCE_PCLK4) \
                                    || ((__SOURCE__) == RCC_MCOSOURCE_HCLK2)  || ((__SOURCE__) == RCC_MCOSOURCE_HSI48M))
#else
#define IS_RCC_MCOSOURCE(__SOURCE__) (((__SOURCE__) == RCC_MCOSOURCE_NOCLOCK)   || ((__SOURCE__) == RCC_MCOSOURCE_SYSCLK) \
                                    || ((__SOURCE__) == RCC_MCOSOURCE_HSI10M) || ((__SOURCE__) == RCC_MCOSOURCE_HSI) \
                                    || ((__SOURCE__) == RCC_MCOSOURCE_PLLCLK) \
                                    || ((__SOURCE__) == RCC_MCOSOURCE_LSI) \
                                    || ((__SOURCE__) == RCC_MCOSOURCE_BUSCLK) || ((__SOURCE__) == RCC_MCOSOURCE_HCLK1) \
                                    || ((__SOURCE__) == RCC_MCOSOURCE_PCLK1)  || ((__SOURCE__) == RCC_MCOSOURCE_PCLK2) \
                                    || ((__SOURCE__) == RCC_MCOSOURCE_PCLK3)  || ((__SOURCE__) == RCC_MCOSOURCE_PCLK4) \
                                    || ((__SOURCE__) == RCC_MCOSOURCE_HCLK2)  || ((__SOURCE__) == RCC_MCOSOURCE_HSI48M))
#endif
#if defined(RCC_LSE_SUPPORT) && defined(RCC_HSE_SUPPORT)
#define IS_RCC_RTCCLKSOURCE(__SOURCE__)               (((__SOURCE__) == RCC_RTCCLKSOURCE_NONE) || \
                                                       ((__SOURCE__) == RCC_RTCCLKSOURCE_LSE) || \
                                                       ((__SOURCE__) == RCC_RTCCLKSOURCE_LSI) || \
                                                       ((__SOURCE__) == RCC_RTCCLKSOURCE_HSE_DIV32))
#elif defined(RCC_HSE_SUPPORT) 
#define IS_RCC_RTCCLKSOURCE(__SOURCE__)               (((__SOURCE__) == RCC_RTCCLKSOURCE_NONE) || \
                                                       ((__SOURCE__) == RCC_RTCCLKSOURCE_LSI) || \
                                                       ((__SOURCE__) == RCC_RTCCLKSOURCE_HSE_DIV32))
#elif defined(RCC_LSE_SUPPORT) 
#define IS_RCC_RTCCLKSOURCE(__SOURCE__)               (((__SOURCE__) == RCC_RTCCLKSOURCE_NONE) || \
                                                       ((__SOURCE__) == RCC_RTCCLKSOURCE_LSE) || \
                                                       ((__SOURCE__) == RCC_RTCCLKSOURCE_LSI))
#else
#define IS_RCC_RTCCLKSOURCE(__SOURCE__)               (((__SOURCE__) == RCC_RTCCLKSOURCE_NONE) || \
                                                       ((__SOURCE__) == RCC_RTCCLKSOURCE_LSI))
#endif
#if defined(RCC_LSE_SUPPORT)
#define IS_RCC_IWDGCLKSOURCE(__SOURCE__)               (((__SOURCE__) == RCC_IWDGCLKSOURCE_LSI) || \
                                                        ((__SOURCE__) == RCC_IWDGCLKSOURCE_LSE))
#else
#define IS_RCC_IWDGCLKSOURCE(__SOURCE__)               ((__SOURCE__) == RCC_IWDGCLKSOURCE_LSI)
#endif

/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

#ifdef __cplusplus
}
#endif

#endif /* __PY32H859_HAL_RCC_H */

/************************ (C) COPYRIGHT Puya *****END OF FILE******************/
