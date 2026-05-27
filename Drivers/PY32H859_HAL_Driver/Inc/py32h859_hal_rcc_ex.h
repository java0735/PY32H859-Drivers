/**
  ******************************************************************************
  * @file    py32h859_hal_rcc_ex.h
  * @author  MCU Application Team
  * @brief   Header file of RCC HAL Extended module.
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
#ifndef __PY32H859_HAL_RCC_EX_H
#define __PY32H859_HAL_RCC_EX_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "py32h859_hal_def.h"

/** @addtogroup PY32H859_HAL_Driver
  * @{
  */

/** @addtogroup RCCEx
  * @{
  */

/* Private Constants ---------------------------------------------------------*/
/* Private Macros ------------------------------------------------------------*/
/** @addtogroup RCCEx_Private_Macros
 * @{
 */
#if defined(RCC_CCIPR_FDCANSEL)
#if defined(RCC_HSE_SUPPORT)
#define IS_RCC_FDCANCLKSOURCE(__FDCANCLK__)  (((__FDCANCLK__) == RCC_FDCANCLKSOURCE_PLL) || ((__FDCANCLK__) == RCC_FDCANCLKSOURCE_PCLK2)   || \
                                              ((__FDCANCLK__) == RCC_FDCANCLKSOURCE_HSE))
#else
#define IS_RCC_FDCANCLKSOURCE(__FDCANCLK__)  (((__FDCANCLK__) == RCC_FDCANCLKSOURCE_PLL) || ((__FDCANCLK__) == RCC_FDCANCLKSOURCE_PCLK2))
#endif
#endif
#define IS_RCC_PVDDETECTCLKSOURCE(__PVDDETECTCLK__)  (((__PVDDETECTCLK__) == RCC_PVDDETECTCLKSOURCE_PCLK1) || ((__PVDDETECTCLK__) == RCC_PVDDETECTCLKSOURCE_LSC))

#if defined(RCC_LSE_SUPPORT) 
#define IS_RCC_LPUART1CLKSOURCE(__LPUART1CLK__) (((__LPUART1CLK__) == RCC_LPUART1CLKSOURCE_PCLK1) || \
                                                 ((__LPUART1CLK__) == RCC_LPUART1CLKSOURCE_LSI)  || ((__LPUART1CLK__) == RCC_LPUART1CLKSOURCE_LSE))
#else
#define IS_RCC_LPUART1CLKSOURCE(__LPUART1CLK__) (((__LPUART1CLK__) == RCC_LPUART1CLKSOURCE_PCLK1) || \
                                                 ((__LPUART1CLK__) == RCC_LPUART1CLKSOURCE_LSI))
#endif

#if defined(RCC_LSE_SUPPORT) 
#define IS_RCC_LPTIM1CLKSOURCE(__LPTIM1CLK__)  (((__LPTIM1CLK__) == RCC_LPTIM1CLKSOURCE_PCLK1) || ((__LPTIM1CLK__) == RCC_LPTIM1CLKSOURCE_LSI) || \
                                                ((__LPTIM1CLK__) == RCC_LPTIM1CLKSOURCE_LSE))
#else
#define IS_RCC_LPTIM1CLKSOURCE(__LPTIM1CLK__)  (((__LPTIM1CLK__) == RCC_LPTIM1CLKSOURCE_PCLK1) || ((__LPTIM1CLK__) == RCC_LPTIM1CLKSOURCE_LSI))
#endif
#if defined(RCC_LSE_SUPPORT) 
#define IS_RCC_LPTIM2CLKSOURCE(__LPTIM2CLK__)  (((__LPTIM2CLK__) == RCC_LPTIM2CLKSOURCE_PCLK1) || ((__LPTIM2CLK__) == RCC_LPTIM2CLKSOURCE_LSI) || \
                                                ((__LPTIM2CLK__) == RCC_LPTIM2CLKSOURCE_LSE))
#else
#define IS_RCC_LPTIM2CLKSOURCE(__LPTIM2CLK__)  (((__LPTIM2CLK__) == RCC_LPTIM2CLKSOURCE_PCLK1) || ((__LPTIM2CLK__) == RCC_LPTIM2CLKSOURCE_LSI))
#endif
#define IS_RCC_DSICLKSOURCE(__DSICLK__) (((__DSICLK__) == RCC_DSICLKSOURCE_DPHYCLK)  || ((__DSICLK__) == RCC_DSICLKSOURCE_PLL))
#define IS_RCC_DPHYCLKSOURCE(__DPHYCLK__) (((__DPHYCLK__) == RCC_DPHYCLKSOURCE_PLL)  || ((__DPHYCLK__) == RCC_DPHYCLKSOURCE_HSE))
#define IS_RCC_USBFSCLKSOURCE(__USBFSCLK__) (((__USBFSCLK__) == RCC_USBFSCLKSOURCE_PLL)  || ((__USBFSCLK__) == RCC_USBFSCLKSOURCE_HSI48))
#define IS_RCC_ADC1CLKSOURCE(__ADCCLK__) (((__ADCCLK__) == RCC_ADC1CLKSOURCE_PCLK3)  || ((__ADCCLK__) == RCC_ADC1CLKSOURCE_PLL)   || \
                                          ((__ADCCLK__) == RCC_ADC1CLKSOURCE_HSI))
#define IS_RCC_ADC2CLKSOURCE(__ADCCLK__) (((__ADCCLK__) == RCC_ADC2CLKSOURCE_PCLK3)  || ((__ADCCLK__) == RCC_ADC2CLKSOURCE_PLL)   || \
                                          ((__ADCCLK__) == RCC_ADC2CLKSOURCE_HSI))
#define IS_RCC_DAI_DAOCLKSOURCE(__DAI_DAOCLK__) (((__DAI_DAOCLK__) == RCC_DAI_DAOCLKSOURCE_HSE)  || ((__DAI_DAOCLK__) == RCC_DAI_DAOCLKSOURCE_PLL))

#if defined(RCC_CCIPR_FDCANSEL)
#define IS_RCC_PERIPHCLOCK(PERIPHCLOCK)  (((PERIPHCLOCK) == RCC_PERIPHCLK_RTC) || ((PERIPHCLOCK) == RCC_PERIPHCLK_IWDG)        || \
                                          ((PERIPHCLOCK) == RCC_PERIPHCLK_FDCAN) || ((PERIPHCLOCK) == RCC_PERIPHCLK_PVD)      || \
                                          ((PERIPHCLOCK) == RCC_PERIPHCLK_LPUART1) || ((PERIPHCLOCK) == RCC_PERIPHCLK_LPTIM1) || \
                                          ((PERIPHCLOCK) == RCC_PERIPHCLK_LPTIM2) || ((PERIPHCLOCK) == RCC_PERIPHCLK_DSI) || \
                                          ((PERIPHCLOCK) == RCC_PERIPHCLK_DPHY) || ((PERIPHCLOCK) == RCC_PERIPHCLK_USBFS) || \
                                          ((PERIPHCLOCK) == RCC_PERIPHCLK_ADC1) || ((PERIPHCLOCK) == RCC_PERIPHCLK_ADC2) || \
                                          ((PERIPHCLOCK) == RCC_PERIPHCLK_DAI_DAO))
#else
#define IS_RCC_PERIPHCLOCK(PERIPHCLOCK)  (((PERIPHCLOCK) == RCC_PERIPHCLK_RTC)     || ((PERIPHCLOCK) == RCC_PERIPHCLK_IWDG)    || \
                                          ((PERIPHCLOCK) == RCC_PERIPHCLK_PVD)                                                 || \
                                          ((PERIPHCLOCK) == RCC_PERIPHCLK_LPUART1) || ((PERIPHCLOCK) == RCC_PERIPHCLK_LPTIM1)  || \
                                          ((PERIPHCLOCK) == RCC_PERIPHCLK_LPTIM2)  || ((PERIPHCLOCK) == RCC_PERIPHCLK_DSI)     || \
                                          ((PERIPHCLOCK) == RCC_PERIPHCLK_DPHY)    || ((PERIPHCLOCK) == RCC_PERIPHCLK_USBFS)   || \
                                          ((PERIPHCLOCK) == RCC_PERIPHCLK_ADC1)    || ((PERIPHCLOCK) == RCC_PERIPHCLK_ADC2)    || \
                                          ((PERIPHCLOCK) == RCC_PERIPHCLK_DAI_DAO))
#endif

#if defined(RCC_LSE_SUPPORT) 
#define IS_RCC_LSCSOURCE(__LSCCLK__)  (((__LSCCLK__) == RCC_LSCSOURCE_LSI) || ((__LSCCLK__) == RCC_LSCSOURCE_LSE))
#else
#define IS_RCC_LSCSOURCE(__LSCCLK__)  (((__LSCCLK__) == RCC_LSCSOURCE_LSI))
#endif

/**
  * @}
  */

/* Exported types ------------------------------------------------------------*/

/** @defgroup RCCEx_Exported_Types RCCEx Exported Types
  * @{
  */

/**
  * @brief  RCC extended clocks structure definition
  */
typedef struct
{
  uint32_t PeriphClockSelection;            /*!< The Extended Clock to be configured.
                                            This parameter can be a value of @ref RCCEx_Periph_Clock_Selection */

  uint32_t RtcClockSelection;              /*!< specifies the RTC clock source.
                                             This parameter can be a value of @ref RCC_RTC_Clock_Source */

  uint32_t IwdgClockSelection;              /*!< specifies the IWDG clock source.
                                             This parameter can be a value of @ref RCC_IWDG_Clock_Source */
#if defined(RCC_CCIPR_FDCANSEL)
  uint32_t FdcanClockSelection;              /*!< FDCAN clock source
                                            This parameter can be a value of @ref RCCEx_FDCAN_Clock_Source */
  
  uint32_t FdcanPLLDiv      ;              /*!< FDCAN PLL clock division factor
                                            This parameter must be a number between 1 and 16. */
#endif
  uint32_t PvdDetectClockSelection;        /*!< PVD detect clock source
                                            This parameter can be a value of @ref RCCEx_PVD_Detect_Clock_Source */
  
  uint32_t Lpuart1ClockSelection;          /*!< LPUART1 clock source
                                            This parameter can be a value of @ref RCCEx_LPUART1_Clock_Source */
  
  uint32_t Lptim1ClockSelection;            /*!< LPTIM1 clock source
                                            This parameter can be a value of @ref RCCEx_LPTIM1_Clock_Source */
  
  uint32_t Lptim2ClockSelection;            /*!< LPTIM2 clock source
                                            This parameter can be a value of @ref RCCEx_LPTIM2_Clock_Source */
  
  uint32_t DsiClockSelection;            /*!< DSI clock source
                                            This parameter can be a value of @ref RCCEx_DSI_Clock_Source */
  
  uint32_t DphyClockSelection;            /*!< DPHY clock source
                                            This parameter can be a value of @ref RCCEx_DPHY_Clock_Source */
  
  uint32_t DphyPLLDiv      ;              /*!< DPHY PLL clock division factor
                                            This parameter must be a number between 1 and 16. */
  
  uint32_t UsbfsClockSelection;          /*!< USBFS clock source
                                            This parameter can be a value of @ref RCCEx_USBFS_Clock_Source */
  
  uint32_t UsbfsPLLDiv      ;              /*!< USBFS PLL clock division factor
                                            This parameter must be a number between 1 and 16. */
  
  uint32_t Adc1ClockSelection;              /*!< ADC1 clock source
                                            This parameter can be a value of @ref RCCEx_ADC1_Clock_Source */
  
  uint32_t Adc2ClockSelection;              /*!< ADC2 clock source
                                            This parameter can be a value of @ref RCCEx_ADC2_Clock_Source */
  
  uint32_t AdcPLLDiv      ;              /*!< ADC PLL clock division factor
                                            This parameter must be a number between 1 and 16. */
  
  uint32_t DaiDaoClockSelection;            /*!< DAI and DAO clock source
                                            This parameter can be a value of @ref RCCEx_DAI_DAO_Clock_Source */
  
  uint32_t DaiDaoPLLDiv      ;              /*!< DAI and DAO PLL clock division factor
                                            This parameter must be a number between 1 and 32. */
} RCC_PeriphCLKInitTypeDef;

/**
  * @}
  */

/* Exported constants --------------------------------------------------------*/
/** @defgroup RCCEx_Exported_Constants RCCEx Exported Constants
  * @{
  */

/** @defgroup RCCEx_Periph_Clock_Selection Periph Clock Selection
  * @{
  */
#if defined(RCC_BDCR_RTCSEL)
#define RCC_PERIPHCLK_RTC              0x00000001U
#endif /* RCC_BDCR_RTCSEL */

#if defined(RCC_BDCR_IWDGSEL)
#define RCC_PERIPHCLK_IWDG             0x00000002U
#endif /* RCC_BDCR_IWDGSEL */

#if defined(RCC_CCIPR_FDCANSEL)
#define RCC_PERIPHCLK_FDCAN            0x00000004U
#endif /* RCC_CCIPR_FDCANSEL */

#if defined(RCC_CCIPR_PVDSEL)
#define RCC_PERIPHCLK_PVD              0x00000008U
#endif /* RCC_CCIPR_PVDSEL */

#if defined(RCC_CCIPR_LPUART1SEL)
#define RCC_PERIPHCLK_LPUART1          0x00000010U
#endif /* RCC_CCIPR_LPUART1SEL */

#if defined(RCC_CCIPR_LPTIM1SEL)
#define RCC_PERIPHCLK_LPTIM1           0x00000020U
#endif /* RCC_CCIPR_LPTIM1SEL */

#if defined(RCC_CCIPR_LPTIM2SEL)
#define RCC_PERIPHCLK_LPTIM2           0x00000040U
#endif /* RCC_CCIPR_LPTIM2SEL */

#if defined(RCC_CCIPR_DSIBLSEL)
#define RCC_PERIPHCLK_DSI              0x00000100U
#endif /* RCC_CCIPR_DSIBLSEL */

#if defined(RCC_CCIPR_DPHYSEL)
#define RCC_PERIPHCLK_DPHY             0x00000200U
#endif /* RCC_CCIPR_DPHYSEL */

#if defined(RCC_CCIPR_USBFSSEL)
#define RCC_PERIPHCLK_USBFS            0x00000400U
#endif /* RCC_CCIPR_USBFSSEL */

#if defined(RCC_CCIPR_ADC1SEL)
#define RCC_PERIPHCLK_ADC1             0x00000800U
#endif /* RCC_CCIPR_ADC1SEL */

#if defined(RCC_CCIPR_ADC2SEL)
#define RCC_PERIPHCLK_ADC2             0x00001000U
#endif /* RCC_CCIPR_ADC2SEL */

#if defined(RCC_CFGR2_MCLK24SEL)
#define RCC_PERIPHCLK_DAI_DAO          0x00002000U
#endif /* RCC_CFGR2_MCLK24SEL */
/**
  * @}
  */

/** @defgroup RCCEx_LSC_Clock_Source LSC Clock Source
  * @{
  */
#define RCC_LSCSOURCE_LSI              0x00000000U
#if defined(RCC_LSE_SUPPORT)
#define RCC_LSCSOURCE_LSE              RCC_BDCR_LSCSEL
#endif
/**
  * @}
  */

#if defined(RCC_CCIPR_FDCANSEL)
/** @defgroup RCCEx_FDCAN_Clock_Source FDCAN Clock Source
  * @{
  */
#define RCC_FDCANCLKSOURCE_PLL           0x00000000U
#define RCC_FDCANCLKSOURCE_PCLK2         RCC_CCIPR_FDCANSEL_0
#if defined(RCC_HSE_SUPPORT)
#define RCC_FDCANCLKSOURCE_HSE           RCC_CCIPR_FDCANSEL_1
#endif
/**
  * @}
  */
#endif

/** @defgroup RCCEx_PVD_Detect_Clock_Source PVD Detect Clock Source
  * @{
  */
#define RCC_PVDDETECTCLKSOURCE_PCLK1    0x00000000U
#define RCC_PVDDETECTCLKSOURCE_LSC     RCC_CCIPR_PVDSEL
/**
  * @}
  */

/** @defgroup RCCEx_LPUART1_Clock_Source LPUART1 Clock Source
  * @{
  */
#define RCC_LPUART1CLKSOURCE_PCLK1     0x00000000U
#define RCC_LPUART1CLKSOURCE_LSI       RCC_CCIPR_LPUART1SEL_1
#if defined(RCC_LSE_SUPPORT)
#define RCC_LPUART1CLKSOURCE_LSE       (RCC_CCIPR_LPUART1SEL_0 | RCC_CCIPR_LPUART1SEL_1)
#endif
/**
  * @}
  */

/** @defgroup RCCEx_LPTIM1_Clock_Source LPTIM1 Clock Source
  * @{
  */
#define RCC_LPTIM1CLKSOURCE_PCLK1      0x00000000U
#define RCC_LPTIM1CLKSOURCE_LSI        RCC_CCIPR_LPTIM1SEL_0
#if defined(RCC_LSE_SUPPORT)
#define RCC_LPTIM1CLKSOURCE_LSE        RCC_CCIPR_LPTIM1SEL_1
#endif
/**
  * @}
  */
  
/** @defgroup RCCEx_LPTIM2_Clock_Source LPTIM2 Clock Source
  * @{
  */
#define RCC_LPTIM2CLKSOURCE_PCLK1      0x00000000U
#define RCC_LPTIM2CLKSOURCE_LSI        RCC_CCIPR_LPTIM2SEL_0
#if defined(RCC_LSE_SUPPORT)
#define RCC_LPTIM2CLKSOURCE_LSE        RCC_CCIPR_LPTIM2SEL_1
#endif
/**
  * @}
  */

/** @defgroup RCCEx_DSI_Clock_Source DSI Clock Source
  * @{
  */
#define RCC_DSICLKSOURCE_DPHYCLK     0x00000000U
#define RCC_DSICLKSOURCE_PLL         RCC_CCIPR_DSIBLSEL
/**
  * @}
  */

/** @defgroup RCCEx_DPHY_Clock_Source DPHY Clock Source
  * @{
  */
#define RCC_DPHYCLKSOURCE_PLL         0x00000000U
#define RCC_DPHYCLKSOURCE_HSE         RCC_CCIPR_DPHYSEL
/**
  * @}
  */

/** @defgroup RCCEx_USBFS_Clock_Source USBFS Clock Source
  * @{
  */
#define RCC_USBFSCLKSOURCE_PLL       0x00000000U
#define RCC_USBFSCLKSOURCE_HSI48     RCC_CCIPR_USBFSSEL
/**
  * @}
  */
  
/** @defgroup RCCEx_ADC1_Clock_Source ADC1 Clock Source
  * @{
  */
#define RCC_ADC1CLKSOURCE_PCLK3         0x00000000U
#define RCC_ADC1CLKSOURCE_PLL           RCC_CCIPR_ADC1SEL_0
#define RCC_ADC1CLKSOURCE_HSI           RCC_CCIPR_ADC1SEL_1
/**
  * @}
  */

/** @defgroup RCCEx_ADC2_Clock_Source ADC2 Clock Source
  * @{
  */
#define RCC_ADC2CLKSOURCE_PCLK3         0x00000000U
#define RCC_ADC2CLKSOURCE_PLL           RCC_CCIPR_ADC2SEL_0
#define RCC_ADC2CLKSOURCE_HSI           RCC_CCIPR_ADC2SEL_1
/**
  * @}
  */
  
/** @defgroup RCCEx_DAI_DAO_Clock_Source DAI and DAO Clock Source
  * @{
  */
#define RCC_DAI_DAOCLKSOURCE_HSE           0x00000000U
#define RCC_DAI_DAOCLKSOURCE_PLL           RCC_CFGR2_MCLK24SEL
/**
  * @}
  */
  
/** @defgroup RCCEx_TIM_PCLK_Frequency_Control TIM PCLK Frequency Control
  * @{
  */
#define RCC_TIMPCLK_MUL2       0x00000000U              /*!< TIMER PCLK is twice the system PCLK, but the frequency will not exceed HCLK */
#define RCC_TIMPCLK_MUL1       RCC_CCIPR_TIMCLKCTRL     /*!< TIMER PCLK is the system PCLK */
/**
  * @}
  */
  
/** @defgroup RRCCEx_LPBUS_Clock_Source LPBUS Clock Source
  * @{
  */
#define RCC_LPBUSCLKSOURCE_HSI       0x00000000U
#define RCC_LPBUSCLKSOURCE_PCLK1     RCC_CCIPR2_LPBUSSEL
/**
  * @}
  */
/**
  * @}
  */

/* Exported macro ------------------------------------------------------------*/
/** @defgroup RCCEx_Exported_Macros RCCEx Exported Macros
 * @{
 */

/**
  * @}
  */

/** @defgroup RCCEx_HSE_Configuration HSE Configuration
  * @{
  */

/**
  * @}
  */

/** @defgroup RCCEx_Peripheral_Configuration Peripheral Configuration
  * @brief  Macros to configure clock source of different peripherals.
  * @{
  */
#if defined(RCC_CCIPR_FDCANSEL)
/** @brief  Macro to configure the FDCAN clock.
  * @param  __FDCANCLKSOURCE__ specifies the FDCAN clock source.
  *          This parameter FDCAN be one of the following values:
  *            @arg @ref RCC_FDCANCLKSOURCE_PLL    PLL clock selected as FDCAN clock
  *            @arg @ref RCC_FDCANCLKSOURCE_PCLK2  PCLK2 clock selected as FDCAN clock
  *            @arg @ref RCC_FDCANCLKSOURCE_HSE    HSE selected as FDCAN clock
*/
#define __HAL_RCC_FDCAN_CONFIG(__FDCANCLKSOURCE__) \
                  MODIFY_REG(RCC->CCIPR, RCC_CCIPR_FDCANSEL, (uint32_t)(__FDCANCLKSOURCE__))

/** @brief  Macro to get the FDCAN clock.
  * @retval The clock source can be one of the following values:
  *            @arg @ref RCC_FDCANCLKSOURCE_PLL    PLL clock selected as FDCAN clock
  *            @arg @ref RCC_FDCANCLKSOURCE_PCLK2  PCLK clock selected as FDCAN clock
  *            @arg @ref RCC_FDCANCLKSOURCE_HSE    HSE selected as FDCAN clock
  */
#define __HAL_RCC_GET_FDCAN_SOURCE() ((uint32_t)(READ_BIT(RCC->CCIPR, RCC_CCIPR_FDCANSEL)))

/** @brief  Macro to configure the FDCAN PLL clock division factor.
  * @param  __FDCAN_PLLDIV__ specifies the FDCAN PLL clock division factor.
  *         This parameter must be a number between 1 and 16.
  * @retval None
  */
#define __HAL_RCC_FDCAN_PLLDIV_CONFIG(__FDCAN_PLLDIV__) \
                  MODIFY_REG(RCC->CFGR2, RCC_CFGR2_PLLFDCANDIV, ((__FDCAN_PLLDIV__) - 1U) << RCC_CFGR2_PLLFDCANDIV_Pos)

/** @brief  Macro to get the FDCAN PLL clock division factor.
  * @retval The FDCAN PLL clock division factor can be a number between 1 and 16.
  */
#define __HAL_RCC_GET_FDCAN_PLLDIV() ((READ_BIT(RCC->CFGR2, RCC_CFGR2_PLLFDCANDIV) >> RCC_CFGR2_PLLFDCANDIV_Pos) + 1U)

#endif

/** @brief  Macro to configure the PVD detect clock.
  * @param  __PVDDETECTCLKSOURCE__ specifies the PVD detect clock source.
  *          This parameter can be one of the following values:
  *            @arg @ref RCC_PVDDETECTCLKSOURCE_PCLK1  PCLK clock selected as PVD detect clock
  *            @arg @ref RCC_PVDDETECTCLKSOURCE_LSC   LSC clock selected as PVD detect clock
*/
#define __HAL_RCC_PVD_CONFIG(__PVDDETECTCLKSOURCE__)  MODIFY_REG(RCC->CCIPR, RCC_CCIPR_PVDSEL, (uint32_t)(__PVDDETECTCLKSOURCE__))

/** @brief  Macro to get the PVD detect clock.
  * @retval The clock source can be one of the following values:
  *            @arg @ref RCC_PVDDETECTCLKSOURCE_PCLK1  PCLK clock selected as PVD detect clock
  *            @arg @ref RCC_PVDDETECTCLKSOURCE_LSC   LSC clock selected as PVD detect clock
  */
#define __HAL_RCC_GET_PVD_DETECT_SOURCE() (READ_BIT(RCC->CCIPR, RCC_CCIPR_PVDSEL))

/** @brief  Macro to configure the LPUART1 clock (LPUART1CLK).
  *
  * @param  __LPUART1_CLKSOURCE__ specifies the LPUART1 clock source.
  *          This parameter can be one of the following values:
  *            @arg @ref RCC_LPUART1CLKSOURCE_PCLK1    PCLK1 selected as LPUART1 clock
  *            @arg @ref RCC_LPUART1CLKSOURCE_LSI      LSI selected as LPUART1 clock
  *            @arg @ref RCC_LPUART1CLKSOURCE_LSE      LSE selected as LPUART1 clock
  * @retval None
  */
#define __HAL_RCC_LPUART1_CONFIG(__LPUART1_CLKSOURCE__) \
                  MODIFY_REG(RCC->CCIPR, RCC_CCIPR_LPUART1SEL, (__LPUART1_CLKSOURCE__))

/** @brief  Macro to get the LPUART1 clock source.
  * @retval The clock source can be one of the following values:
  *            @arg @ref RCC_LPUART1CLKSOURCE_PCLK1    PCLK1 selected as LPUART1 clock
  *            @arg @ref RCC_LPUART1CLKSOURCE_LSI      LSI selected as LPUART1 clock
  *            @arg @ref RCC_LPUART1CLKSOURCE_LSE      LSE selected as LPUART1 clock
  */
#define __HAL_RCC_GET_LPUART1_SOURCE() (READ_BIT(RCC->CCIPR, RCC_CCIPR_LPUART1SEL))

/** @brief  Macro to configure the LPTIM1 clock (LPTIM1CLK).
  *
  * @param  __LPTIM1_CLKSOURCE__ specifies the LPTIM1 clock source.
  *          This parameter can be one of the following values:
  *            @arg @ref RCC_LPTIM1CLKSOURCE_PCLK1  PCLK1 selected as LPTIM1 clock
  *            @arg @ref RCC_LPTIM1CLKSOURCE_LSI    HSI selected as LPTIM1 clock
  *            @arg @ref RCC_LPTIM1CLKSOURCE_LSE    LSE selected as LPTIM1 clock
  * @retval None
  */
#define __HAL_RCC_LPTIM1_CONFIG(__LPTIM1_CLKSOURCE__) \
                  MODIFY_REG(RCC->CCIPR, RCC_CCIPR_LPTIM1SEL, (__LPTIM1_CLKSOURCE__))

/** @brief  Macro to get the LPTIM1 clock source.
  * @retval The clock source can be one of the following values:
  *            @arg @ref RCC_LPTIM1CLKSOURCE_PCLK1  PCLK1 selected as LPTIM1 clock
  *            @arg @ref RCC_LPTIM1CLKSOURCE_LSI    HSI selected as LPTIM1 clock
  *            @arg @ref RCC_LPTIM1CLKSOURCE_LSE    LSE selected as LPTIM1 clock
  */
#define __HAL_RCC_GET_LPTIM1_SOURCE() (READ_BIT(RCC->CCIPR, RCC_CCIPR_LPTIM1SEL))

/** @brief  Macro to configure the LPTIM2 clock (LPTIM2CLK).
  *
  * @param  __LPTIM2_CLKSOURCE__ specifies the LPTIM2 clock source.
  *          This parameter can be one of the following values:
  *            @arg @ref RCC_LPTIM2CLKSOURCE_PCLK1  PCLK1 selected as LPTIM2 clock
  *            @arg @ref RCC_LPTIM2CLKSOURCE_LSI    HSI selected as LPTIM2 clock
  *            @arg @ref RCC_LPTIM2CLKSOURCE_LSE    LSE selected as LPTIM2 clock
  * @retval None
  */
#define __HAL_RCC_LPTIM2_CONFIG(__LPTIM2_CLKSOURCE__) \
                  MODIFY_REG(RCC->CCIPR, RCC_CCIPR_LPTIM2SEL, (__LPTIM2_CLKSOURCE__))

/** @brief  Macro to get the LPTIM2 clock source.
  * @retval The clock source can be one of the following values:
  *            @arg @ref RCC_LPTIM2CLKSOURCE_PCLK1  PCLK1 selected as LPTIM2 clock
  *            @arg @ref RCC_LPTIM2CLKSOURCE_LSI    HSI selected as LPTIM2 clock
  *            @arg @ref RCC_LPTIM2CLKSOURCE_LSE    LSE selected as LPTIM2 clock
  */
#define __HAL_RCC_GET_LPTIM2_SOURCE() (READ_BIT(RCC->CCIPR, RCC_CCIPR_LPTIM2SEL))

/** @brief  Macro to configure the DSI clock (DSICLK).
  *
  * @param  __DSI_CLKSOURCE__ specifies the DSI clock source.
  *          This parameter can be one of the following values:
  *            @arg @ref RCC_DSICLKSOURCE_DPHYCLK  PCLK selected as DSI clock
  *            @arg @ref RCC_DSICLKSOURCE_PLL      PLL selected as DSI clock
  * @retval None
  */
#define __HAL_RCC_DSI_CONFIG(__DSI_CLKSOURCE__) \
                  MODIFY_REG(RCC->CCIPR, RCC_CCIPR_DSIBLSEL, (__DSI_CLKSOURCE__))

/** @brief  Macro to get the DSI clock source.
  * @retval The clock source can be one of the following values:
  *            @arg @ref RCC_DSICLKSOURCE_DPHYCLK  PCLK selected as DSI clock
  *            @arg @ref RCC_DSICLKSOURCE_PLL      PLL selected as DSI clock
  */
#define __HAL_RCC_GET_DSI_SOURCE() (READ_BIT(RCC->CCIPR, RCC_CCIPR_DSIBLSEL))

/** @brief  Macro to configure the DPHY clock (DPHYCLK).
  *
  * @param  __DPHY_CLKSOURCE__ specifies the DPHY clock source.
  *          This parameter can be one of the following values:
  *            @arg @ref RCC_DPHYCLKSOURCE_PLL  PLL selected as DPHY clock
  *            @arg @ref RCC_DPHYCLKSOURCE_HSE  HSE selected as DPHY clock
  * @retval None
  */
#define __HAL_RCC_DPHY_CONFIG(__DPHY_CLKSOURCE__) \
                  MODIFY_REG(RCC->CCIPR, RCC_CCIPR_DPHYSEL, (__DPHY_CLKSOURCE__))

/** @brief  Macro to get the DPHY clock source.
  * @retval The clock source can be one of the following values:
  *            @arg @ref RCC_DPHYCLKSOURCE_PLL  PLL selected as DPHY clock
  *            @arg @ref RCC_DPHYCLKSOURCE_HSE  HSE selected as DPHY clock
  */
#define __HAL_RCC_GET_DPHY_SOURCE() (READ_BIT(RCC->CCIPR, RCC_CCIPR_DPHYSEL))

/** @brief  Macro to configure the DPHY PLL clock division factor.
  * @param  __DPHY_PLLDIV__ specifies the DPHY PLL clock division factor.
  *         This parameter must be a number between 1 and 16.
  * @retval None
  */
#define __HAL_RCC_DPHY_PLLDIV_CONFIG(__DPHY_PLLDIV__) \
                  MODIFY_REG(RCC->CFGR3, RCC_CFGR3_PLLDPHYDIV, ((__DPHY_PLLDIV__) - 1U) << RCC_CFGR3_PLLDPHYDIV_Pos)

/** @brief  Macro to get the DPHY PLL clock division factor.
  * @retval The DPHY PLL clock division factor can be a number between 1 and 16.
  */
#define __HAL_RCC_GET_DPHY_PLLDIV() ((READ_BIT(RCC->CFGR3, RCC_CFGR3_PLLDPHYDIV) >> RCC_CFGR3_PLLDPHYDIV_Pos) + 1U)

/** @brief  Macro to configure the USBFS clock (USBFSCLK).
  *
  * @param  __USBFS_CLKSOURCE__ specifies the USBFS clock source.
  *          This parameter can be one of the following values:
  *            @arg @ref RCC_USBFSCLKSOURCE_PLL    PCLK selected as USBFS clock
  *            @arg @ref RCC_USBFSCLKSOURCE_HSI48  HSI selected as USBFS clock
  * @retval None
  */
#define __HAL_RCC_USBFS_CONFIG(__USBFS_CLKSOURCE__) \
                  MODIFY_REG(RCC->CCIPR, RCC_CCIPR_USBFSSEL, (__USBFS_CLKSOURCE__))

/** @brief  Macro to get the USBFS clock source.
  * @retval The clock source can be one of the following values:
  *            @arg @ref RCC_USBFSCLKSOURCE_PLL    PCLK selected as USBFS clock__HAL_RCC_GET_DPHY_PLLDIV
  *            @arg @ref RCC_USBFSCLKSOURCE_HSI48  HSI selected as USBFS clock
  */
#define __HAL_RCC_GET_USBFS_SOURCE() (READ_BIT(RCC->CCIPR, RCC_CCIPR_USBFSSEL))

/** @brief  Macro to configure the USBFS PLL clock division factor.
  * @param  __USBFS_PLLDIV__ specifies the USBFS PLL clock division factor.
  *         This parameter must be a number between 1 and 16.
  * @retval None
  */
#define __HAL_RCC_USBFS_PLLDIV_CONFIG(__USBFS_PLLDIV__) \
                  MODIFY_REG(RCC->CFGR2, RCC_CFGR2_PLLUSBFSDIV, ((__USBFS_PLLDIV__) - 1U) << RCC_CFGR2_PLLUSBFSDIV_Pos)

/** @brief  Macro to get the USBFS PLL clock division factor.
  * @retval The USBFS PLL clock division factor can be a number between 1 and 16.
  */
#define __HAL_RCC_GET_USBFS_PLLDIV() ((READ_BIT(RCC->CFGR2, RCC_CFGR2_PLLUSBFSDIV) >> RCC_CFGR2_PLLUSBFSDIV_Pos) + 1U)

/** @brief  Macro to configure the ADC1 clock (ADC1CLK).
  *
  * @param  __ADC1_CLKSOURCE__ specifies the ADC1 clock source.
  *          This parameter can be one of the following values:
  *            @arg @ref RCC_ADC1CLKSOURCE_PCLK3  PCLK3 selected as ADC1 clock
  *            @arg @ref RCC_ADC1CLKSOURCE_PLL    PLL selected as ADC1 clock
  *            @arg @ref RCC_ADC1CLKSOURCE_HSI    HSI selected as ADC1 clock
  * @retval None
  */
#define __HAL_RCC_ADC1_CONFIG(__ADC1_CLKSOURCE__) \
                  MODIFY_REG(RCC->CCIPR, RCC_CCIPR_ADC1SEL, (__ADC1_CLKSOURCE__))

/** @brief  Macro to get the ADC1 clock source.
  * @retval The clock source can be one of the following values:
  *            @arg @ref RCC_ADC1CLKSOURCE_PCLK3  PCLK3 selected as ADC1 clock
  *            @arg @ref RCC_ADC1CLKSOURCE_PLL    PLL selected as ADC1 clock
  *            @arg @ref RCC_ADC1CLKSOURCE_HSI    HSI selected as ADC1 clock
  */
#define __HAL_RCC_GET_ADC1_SOURCE() (READ_BIT(RCC->CCIPR, RCC_CCIPR_ADC1SEL))

/** @brief  Macro to configure the ADC2 clock (ADC2CLK).
  *
  * @param  __ADC2_CLKSOURCE__ specifies the ADC2 clock source.
  *          This parameter can be one of the following values:
  *            @arg @ref RCC_ADC2CLKSOURCE_PCLK3  PCLK3 selected as ADC2 clock
  *            @arg @ref RCC_ADC2CLKSOURCE_PLL    PLL selected as ADC2 clock
  *            @arg @ref RCC_ADC2CLKSOURCE_HSI    HSI selected as ADC2 clock
  * @retval None
  */
#define __HAL_RCC_ADC2_CONFIG(__ADC2_CLKSOURCE__) \
                  MODIFY_REG(RCC->CCIPR, RCC_CCIPR_ADC2SEL, (__ADC2_CLKSOURCE__))

/** @brief  Macro to get the ADC2 clock source.
  * @retval The clock source can be one of the following values:
  *            @arg @ref RCC_ADC2CLKSOURCE_PCLK3  PCLK3 selected as ADC2 clock
  *            @arg @ref RCC_ADC2CLKSOURCE_PLL    PLL selected as ADC2 clock
  *            @arg @ref RCC_ADC2CLKSOURCE_HSI    HSI selected as ADC2 clock
  */
#define __HAL_RCC_GET_ADC2_SOURCE() (READ_BIT(RCC->CCIPR, RCC_CCIPR_ADC2SEL))

/** @brief  Macro to configure the ADC PLL clock division factor.
  * @param  __ADC_PLLDIV__ specifies the ADC PLL clock division factor.
  *         This parameter must be a number between 1 and 16.
  * @retval None
  */
#define __HAL_RCC_ADC_PLLDIV_CONFIG(__ADC_PLLDIV__) \
                  MODIFY_REG(RCC->CFGR2, RCC_CFGR2_PLLADCDIV, ((__ADC_PLLDIV__) - 1U) << RCC_CFGR2_PLLADCDIV_Pos)

/** @brief  Macro to get the ADC PLL clock division factor.
  * @retval The ADC PLL clock division factor can be a number between 1 and 16.
  */
#define __HAL_RCC_GET_ADC_PLLDIV() ((READ_BIT(RCC->CFGR2, RCC_CFGR2_PLLADCDIV) >> RCC_CFGR2_PLLADCDIV_Pos) + 1U)

/** @brief  Macro to configure the DAI and DAO clock.
  *
  * @param  __DAI_DAO_CLKSOURCE__ specifies the DAI and DAO clock source.
  *          This parameter can be one of the following values:
  *            @arg @ref RCC_DAI_DAOCLKSOURCE_PLL    PLL selected as DAI and DAO clock
  *            @arg @ref RCC_DAI_DAOCLKSOURCE_HSE    HSE selected as DAI and DAO clock
  * @retval None
  */
#define __HAL_RCC_DAI_DAO_CONFIG(__DAI_DAO_CLKSOURCE__) \
                  MODIFY_REG(RCC->CFGR2, RCC_CFGR2_MCLK24SEL, (__DAI_DAO_CLKSOURCE__))

/** @brief  Macro to get the DAI and DAO clock source.
  * @retval The clock source can be one of the following values:
  *            @arg @ref RCC_DAI_DAOCLKSOURCE_PLL    PLL selected as DAI and DAO clock
  *            @arg @ref RCC_DAI_DAOCLKSOURCE_HSE    HSE selected as DAI and DAO clock
  */
#define __HAL_RCC_GET_DAI_DAO_SOURCE() (READ_BIT(RCC->CFGR2, RCC_CFGR2_MCLK24SEL))

/** @brief  Macro to configure the DAI and DAO PLL clock division factor.
  * @param  __DPHY_PLLDIV__ specifies the DPHY PLL clock division factor.
  *         This parameter must be a number between 1 and 32.
  * @retval None
  */
#define __HAL_RCC_DAI_DAO_PLLDIV_CONFIG(__DAI_DAO_PLLDIV__) \
                  MODIFY_REG(RCC->CFGR2, RCC_CFGR2_PLLPDMDIV, ((__DAI_DAO_PLLDIV__) - 1U) << RCC_CFGR2_PLLPDMDIV_Pos)

/** @brief  Macro to get the DAI and DAO PLL clock division factor.
  * @retval The DAI and DAO PLL clock division factor can be a number between 1 and 32.
  */
#define __HAL_RCC_GET_DAI_DAO_PLLDIV() ((READ_BIT(RCC->CFGR2, RCC_CFGR2_PLLPDMDIV) >> RCC_CFGR2_PLLPDMDIV_Pos) + 1U)

/** @brief  Macro to configure the TIMER PCLK frequency control.
  * @param  __TIMPCLK_MUL__ TIMPCLK multiple frequency factor.
  *          This parameter can be one of the following values:
  *            @arg @ref RCC_TIMPCLK_MUL2 TIMER PCLK is twice the system PCLK, but the frequency will not exceed HCLK
  *            @arg @ref RCC_TIMPCLK_MUL1 TIMER PCLK is the system PCLK
  */
#define __HAL_RCC_TIMPCLK_CONFIG(__TIMPCLK_MUL__) \
                  MODIFY_REG(RCC->CCIPR, RCC_CCIPR_TIMCLKCTRL, (uint32_t)(__TIMPCLK_MUL__))

/** @brief  Macro to get the TIMPCLK multiple frequency factor.
  * @retval The multiple frequency factor can be one of the following values:
  *            @arg @ref RCC_TIMPCLK_MUL2 TIMER PCLK is twice the system PCLK, but the frequency will not exceed HCLK
  *            @arg @ref RCC_TIMPCLK_MUL1 TIMER PCLK is the system PCLK
  */
#define __HAL_RCC_GET_TIMPCLK_MUL() ((uint32_t)(READ_BIT(RCC->CCIPR, RCC_CCIPR_TIMCLKCTRL)))

/** @brief  Macro to configure the LPBUS clock (LPBUSCLK).
  *
  * @param  __LPBUS_CLKSOURCE__ specifies the LPBUS clock source.
  *          This parameter can be one of the following values:
  *            @arg @ref RCC_LPBUSCLKSOURCE_HSI    HSI selected as LPBUS clock
  *            @arg @ref RCC_LPBUSCLKSOURCE_PCLK1  PCLK1 selected as LPBUS clock
  * @retval None
  */
#define __HAL_RCC_LPBUS_CONFIG(__LPBUS_CLKSOURCE__) \
                  MODIFY_REG(RCC->CCIPR2, RCC_CCIPR2_LPBUSSEL, (__LPBUS_CLKSOURCE__))

/** @brief  Macro to get the LPBUS clock source.
  * @retval The clock source can be one of the following values:
  *            @arg @ref RCC_LPBUSCLKSOURCE_HSI    HSI selected as LPBUS clock
  *            @arg @ref RCC_LPBUSCLKSOURCE_PCLK1  PCLK1 selected as LPBUS clock
  */
#define __HAL_RCC_GET_LPBUS_SOURCE() (READ_BIT(RCC->CCIPR2, RCC_CCIPR2_LPBUSSEL))
/**
  * @}
  */

/* Exported functions --------------------------------------------------------*/
/** @addtogroup RCCEx_Exported_Functions
  * @{
  */

/** @addtogroup RCCEx_Exported_Functions_Group1
  * @{
  */

HAL_StatusTypeDef HAL_RCCEx_PeriphCLKConfig(RCC_PeriphCLKInitTypeDef  *PeriphClkInit);
void              HAL_RCCEx_GetPeriphCLKConfig(RCC_PeriphCLKInitTypeDef  *PeriphClkInit);
uint32_t          HAL_RCCEx_GetPeriphCLKFreq(uint32_t PeriphClk);
void              HAL_RCCEx_SetLSCSource(uint32_t LSCSource);
uint32_t          HAL_RCCEx_GetLSCSource(void);

/**
  * @}
  */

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

#endif /* __PY32H859_HAL_RCC_EX_H */


/************************ (C) COPYRIGHT Puya *****END OF FILE******************/

