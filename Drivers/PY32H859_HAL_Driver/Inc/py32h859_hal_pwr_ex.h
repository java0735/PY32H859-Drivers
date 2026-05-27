/**
  ******************************************************************************
  * @file    py32h859_hal_pwr_ex.h
  * @author  MCU Application Team
  * @brief   Header file of PWR HAL Extension module.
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
#ifndef __PY32H859_HAL_PWR_EX_H
#define __PY32H859_HAL_PWR_EX_H

#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "py32h859_hal_def.h"

/** @addtogroup PY32H859_HAL_Driver
  * @{
  */

/** @addtogroup PWREx
  * @{
  */


/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/

/** @defgroup PWREx_Exported_Constants  PWR Extended Exported Constants
  * @{
  */

/** @defgroup PWREx_WUP_Polarity Shift to apply to retrieve polarity information from PWR_WAKEUP_PINy_xxx constants
  * @{
  */
#define PWR_WUP_POLARITY_SHIFT                  0xAU   /*!< Internal constant used to retrieve wakeup pin polariry */
/**
  * @}
  */


/** @defgroup PWREx_WakeUp_Pins  PWR wake-up pins
  * @{
  */
#define PWR_WAKEUP_PIN1                 PWR_CR3_EWUP1  /*!< Wakeup pin 1(PA0)  (with high level polarity) */
#define PWR_WAKEUP_PIN2                 PWR_CR3_EWUP2  /*!< Wakeup pin 2(PA1)  (with high level polarity) */
#define PWR_WAKEUP_PIN3                 PWR_CR3_EWUP3  /*!< Wakeup pin 3(PA2)  (with high level polarity) */
#define PWR_WAKEUP_PIN4                 PWR_CR3_EWUP4  /*!< Wakeup pin 4(PE0)  (with high level polarity) */
#define PWR_WAKEUP_PIN5                 PWR_CR3_EWUP5  /*!< Wakeup pin 5(PC13)  (with high level polarity) */
#define PWR_WAKEUP_PIN6                 PWR_CR3_EWUP6  /*!< Wakeup pin 6(PC1)  (with high level polarity) */
#define PWR_WAKEUP_PIN7                 PWR_CR3_EWUP7  /*!< Wakeup pin 7(PC5)  (with high level polarity) */
#define PWR_WAKEUP_PIN8                 PWR_CR3_EWUP8  /*!< Wakeup pin 8(PD2)  (with high level polarity) */
#define PWR_WAKEUP_PIN9                 PWR_CR3_EWUP9  /*!< Wakeup pin 9(PD3)  (with high level polarity) */
#define PWR_WAKEUP_PIN10                PWR_CR3_EWUP10 /*!< Wakeup pin 10(PB5) (with high level polarity) */

#define PWR_WAKEUP_PIN1_HIGH            PWR_CR3_EWUP1  /*!< Wakeup pin 1(PA0)  (with high level polarity) */
#define PWR_WAKEUP_PIN2_HIGH            PWR_CR3_EWUP2  /*!< Wakeup pin 2(PA1)  (with high level polarity) */
#define PWR_WAKEUP_PIN3_HIGH            PWR_CR3_EWUP3  /*!< Wakeup pin 3(PA2)  (with high level polarity) */
#define PWR_WAKEUP_PIN4_HIGH            PWR_CR3_EWUP4  /*!< Wakeup pin 4(PE0)  (with high level polarity) */
#define PWR_WAKEUP_PIN5_HIGH            PWR_CR3_EWUP5  /*!< Wakeup pin 5(PC13)  (with high level polarity) */
#define PWR_WAKEUP_PIN6_HIGH            PWR_CR3_EWUP6  /*!< Wakeup pin 6(PC1)  (with high level polarity) */
#define PWR_WAKEUP_PIN7_HIGH            PWR_CR3_EWUP7  /*!< Wakeup pin 7(PC5)  (with high level polarity) */
#define PWR_WAKEUP_PIN8_HIGH            PWR_CR3_EWUP8  /*!< Wakeup pin 8(PD2)  (with high level polarity) */
#define PWR_WAKEUP_PIN9_HIGH            PWR_CR3_EWUP9  /*!< Wakeup pin 9(PD3)  (with high level polarity) */
#define PWR_WAKEUP_PIN10_HIGH           PWR_CR3_EWUP10 /*!< Wakeup pin 10(PB5) (with high level polarity) */

#define PWR_WAKEUP_PIN1_LOW             (uint32_t)((PWR_CR4_WP1_0<<PWR_WUP_POLARITY_SHIFT) | PWR_CR3_EWUP1)   /*!< Wakeup pin 1(PA0) (with low level polarity) */
#define PWR_WAKEUP_PIN2_LOW             (uint32_t)((PWR_CR4_WP2_0<<PWR_WUP_POLARITY_SHIFT) | PWR_CR3_EWUP2)   /*!< Wakeup pin 2(PA1) (with low level polarity) */
#define PWR_WAKEUP_PIN3_LOW             (uint32_t)((PWR_CR4_WP3_0<<PWR_WUP_POLARITY_SHIFT) | PWR_CR3_EWUP3)   /*!< Wakeup pin 3(PA2) (with low level polarity) */
#define PWR_WAKEUP_PIN4_LOW             (uint32_t)((PWR_CR4_WP4_0<<PWR_WUP_POLARITY_SHIFT) | PWR_CR3_EWUP4)   /*!< Wakeup pin 4(PE0) (with low level polarity) */
#define PWR_WAKEUP_PIN5_LOW             (uint32_t)((PWR_CR4_WP5_0<<PWR_WUP_POLARITY_SHIFT) | PWR_CR3_EWUP5)   /*!< Wakeup pin 5(PC13) (with low level polarity) */
#define PWR_WAKEUP_PIN6_LOW             (uint32_t)((PWR_CR4_WP6_0<<PWR_WUP_POLARITY_SHIFT) | PWR_CR3_EWUP6)   /*!< Wakeup pin 6(PC1) (with low level polarity) */
#define PWR_WAKEUP_PIN7_LOW             (uint32_t)((PWR_CR4_WP7_0<<PWR_WUP_POLARITY_SHIFT) | PWR_CR3_EWUP7)   /*!< Wakeup pin 7(PC5) (with low level polarity) */
#define PWR_WAKEUP_PIN8_LOW             (uint32_t)((PWR_CR4_WP8_0<<PWR_WUP_POLARITY_SHIFT) | PWR_CR3_EWUP8)   /*!< Wakeup pin 8(PD2) (with low level polarity) */
#define PWR_WAKEUP_PIN9_LOW             (uint32_t)((PWR_CR4_WP9_0<<PWR_WUP_POLARITY_SHIFT) | PWR_CR3_EWUP9)   /*!< Wakeup pin 9(PD3) (with low level polarity) */
#define PWR_WAKEUP_PIN10_LOW            (uint32_t)((PWR_CR4_WP10_0<<PWR_WUP_POLARITY_SHIFT) | PWR_CR3_EWUP10) /*!< Wakeup pin 10(PB5) (with low level polarity) */

#define PWR_WAKEUP_PIN1_HIGH_LOW        (uint32_t)((PWR_CR4_WP1_1<<PWR_WUP_POLARITY_SHIFT) | PWR_CR3_EWUP1)   /*!< Wakeup pin 1(PA0) (with low/high level polarity) */
#define PWR_WAKEUP_PIN2_HIGH_LOW        (uint32_t)((PWR_CR4_WP2_1<<PWR_WUP_POLARITY_SHIFT) | PWR_CR3_EWUP2)   /*!< Wakeup pin 2(PA1) (with low/high level polarity) */
#define PWR_WAKEUP_PIN3_HIGH_LOW        (uint32_t)((PWR_CR4_WP3_1<<PWR_WUP_POLARITY_SHIFT) | PWR_CR3_EWUP3)   /*!< Wakeup pin 3(PA2) (with low/high level polarity) */
#define PWR_WAKEUP_PIN4_HIGH_LOW        (uint32_t)((PWR_CR4_WP4_1<<PWR_WUP_POLARITY_SHIFT) | PWR_CR3_EWUP4)   /*!< Wakeup pin 4(PE0) (with low/high level polarity) */
#define PWR_WAKEUP_PIN5_HIGH_LOW        (uint32_t)((PWR_CR4_WP5_1<<PWR_WUP_POLARITY_SHIFT) | PWR_CR3_EWUP5)   /*!< Wakeup pin 5(PC13) (with low/high level polarity) */
#define PWR_WAKEUP_PIN6_HIGH_LOW        (uint32_t)((PWR_CR4_WP6_1<<PWR_WUP_POLARITY_SHIFT) | PWR_CR3_EWUP6)   /*!< Wakeup pin 6(PC1) (with low/high level polarity) */
#define PWR_WAKEUP_PIN7_HIGH_LOW        (uint32_t)((PWR_CR4_WP7_1<<PWR_WUP_POLARITY_SHIFT) | PWR_CR3_EWUP7)   /*!< Wakeup pin 7(PC5) (with low/high level polarity) */
#define PWR_WAKEUP_PIN8_HIGH_LOW        (uint32_t)((PWR_CR4_WP8_1<<PWR_WUP_POLARITY_SHIFT) | PWR_CR3_EWUP8)   /*!< Wakeup pin 8(PD2) (with low/high level polarity) */
#define PWR_WAKEUP_PIN9_HIGH_LOW        (uint32_t)((PWR_CR4_WP9_1<<PWR_WUP_POLARITY_SHIFT) | PWR_CR3_EWUP9)   /*!< Wakeup pin 9(PD3) (with low/high level polarity) */
#define PWR_WAKEUP_PIN10_HIGH_LOW       (uint32_t)((PWR_CR4_WP10_1<<PWR_WUP_POLARITY_SHIFT) | PWR_CR3_EWUP10) /*!< Wakeup pin 10(PB5) (with low/high level polarity) */
/**
  * @}
  */


/** @defgroup PWREx_PD_INTERVAL PD Interval
  * @{
  */
#define PWR_PD_INTERVAL_1HSI16     0x00000000                                                               /*!< 1 HSI16 */
#define PWR_PD_INTERVAL_2HSI16     PWR_CR1_PD_INTERVAL_0                                                    /*!< 2 HSI16 */
#define PWR_PD_INTERVAL_3HSI16     PWR_CR1_PD_INTERVAL_1                                                    /*!< 3 HSI16 */
#define PWR_PD_INTERVAL_4HSI16     (                        PWR_CR1_PD_INTERVAL_1 | PWR_CR1_PD_INTERVAL_0)  /*!< 4 HSI16 */
#define PWR_PD_INTERVAL_5HSI16     (PWR_CR1_PD_INTERVAL_2                                                )  /*!< 5 HSI16 */
#define PWR_PD_INTERVAL_6HSI16     (PWR_CR1_PD_INTERVAL_2                         | PWR_CR1_PD_INTERVAL_0)  /*!< 6 HSI16 */
#define PWR_PD_INTERVAL_7HSI16     (PWR_CR1_PD_INTERVAL_2 | PWR_CR1_PD_INTERVAL_1                        )  /*!< 7 HSI16 */
#define PWR_PD_INTERVAL_8HSI16     (PWR_CR1_PD_INTERVAL_2 | PWR_CR1_PD_INTERVAL_1 | PWR_CR1_PD_INTERVAL_0)  /*!< 8 HSI16 */
/**
  * @}
  */

/** @defgroup PWREx_MR_Voltage_Mode PWREx MR Voltage Mode
  * @{
  */
#define PWR_MR_VOLTAGE_LOW          0x00000000                                /*!< MR voltage mode selects low mode */
#define PWR_MR_VOLTAGE_MEDIUM_LOW   PWR_CR1_MR_VSEL_0                         /*!< MR voltage mode selects medium low mode */
#define PWR_MR_VOLTAGE_MEDIUM       PWR_CR1_MR_VSEL_1                         /*!< MR voltage mode selects medium mode */
#define PWR_MR_VOLTAGE_HIGH         (PWR_CR1_MR_VSEL_0 | PWR_CR1_MR_VSEL_1)   /*!< MR voltage mode selects high mode */
/**
  * @}
  */
  
/** @defgroup PWREx_LPR_Voltage_Mode PWREx LPR Voltage Mode
  * @{
  */
#define PWR_LPR_VOLTAGE_LOW         0x00000000                                  /*!< LPR voltage mode selects low mode */
#define PWR_LPR_VOLTAGE_MEDIUM_LOW  PWR_CR1_LPR_VSEL_0                          /*!< LPR voltage mode selects medium low mode */
#define PWR_LPR_VOLTAGE_MEDIUM      PWR_CR1_LPR_VSEL_1                          /*!< LPR voltage mode selects medium mode */
#define PWR_LPR_VOLTAGE_HIGH        (PWR_CR1_LPR_VSEL_0 | PWR_CR1_LPR_VSEL_1)   /*!< LPR voltage mode selects high mode */
/**
  * @}
  */
  
/** @defgroup PWREx_DLPR_Voltage_Mode PWREx DLPR Voltage Mode
  * @{
  */
#define PWR_DLPR_VOLTAGE_HIGH         0x00000000                                   /*!< DLPR voltage mode selects high mode */
#define PWR_DLPR_VOLTAGE_MEDIUM       PWR_CR1_DLPR_VSEL_0                          /*!< DLPR voltage mode selects medium mode */
#define PWR_DLPR_VOLTAGE_MEDIUM_LOW   PWR_CR1_DLPR_VSEL_1                          /*!< DLPR voltage mode selects medium low mode */
#define PWR_DLPR_VOLTAGE_LOW          (PWR_CR1_DLPR_VSEL_1 | PWR_CR1_DLPR_VSEL_0)  /*!< DLPR voltage mode selects low mode */
/**
  * @}
  */

/** @defgroup PWREx_VRMODE_RUN VR Mode Run
  * @{
  */
#define PWR_VRMODE_RUN_MR             0x00000000U     
#define PWR_VRMODE_RUN_LPR            PWR_CR1_VR_MODE_RUN_0
/**
  * @}
  */

/** @defgroup PWREx_VRMODE_LOWPOWER VR Mode Lowpower
  * @{
  */
#define PWR_VRMODE_LOWPOWER_MR        0x00000000U               /* For Stop/Standby Mode */
#define PWR_VRMODE_LOWPOWER_LPR       PWR_CR1_VR_MODE_LP_0      /* For Stop/Standby Mode */
#define PWR_VRMODE_LOWPOWER_DLPR      PWR_CR1_VR_MODE_LP_1      /* For Stop Mode */
/**
  * @}
  */
/** @defgroup PWREx_PD_SRAM PD Sram
  * @{
  */
#define PWR_PD_SRAM1                0x00000000         /*!< MR voltage mode selects standard mode */
#define PWR_PD_SRAM2                0x00000001         /*!< MR voltage mode selects overclock mode */
#define PWR_PD_SRAM3                0x00000002         /*!< MR voltage mode selects low mode */
#define PWR_PD_SRAM4                0x00000003         /*!< MR voltage mode selects low mode */
/**
  * @}
  */

/** @defgroup PWREx_PD_SRAM_RUN PWREx PD SRAM RUN
  * @{
  */  
#define PWR_PDSRAM_RUN_ACTIVE            0x00000000U                     /* PD SRAM Active In Run  */
#define PWR_PDSRAM_RUN_RETENTION         PWR_PDCR_PD_SRAM1_CTL_RUN_0     /* PD SRAM Retention In Run */
#define PWR_PDSRAM_RUN_POWERDOWN         PWR_PDCR_PD_SRAM1_CTL_RUN_1     /* PD SRAM PowerDown In Run */
/**
  * @}
  */

/** @defgroup PWREx_PD_SRAM_LOWPOWER PWREx PD SRAM LowPower
  * @{
  */  
#define PWR_PDSRAM_LOWPOWER_RETENTION         0x00000000                     /* PD SRAM Retention In Lowpower */
#define PWR_PDSRAM_LOWPOWER_POWERDOWN         PWR_PDCR_PD_SRAM1_CTL_LP_1     /* PD SRAM PowerDown In Lowpower */
/**
  * @}
  */

/** @defgroup PWREx_Flag  PWR Status Flags
  *        The only exception is PWR_FLAG_WU, encompassing all
  *        wake-up flags and set to PWR_SR_WUF.
  * @{
  */
#define PWR_FLAG_WUF1                       PWR_SR_WUF1            /*!< Wakeup event on wakeup pin 1 */
#define PWR_FLAG_WUF2                       PWR_SR_WUF2            /*!< Wakeup event on wakeup pin 2 */
#define PWR_FLAG_WUF3                       PWR_SR_WUF3            /*!< Wakeup event on wakeup pin 3 */
#define PWR_FLAG_WUF4                       PWR_SR_WUF4            /*!< Wakeup event on wakeup pin 4 */
#define PWR_FLAG_WUF5                       PWR_SR_WUF5            /*!< Wakeup event on wakeup pin 5 */
#define PWR_FLAG_WUF6                       PWR_SR_WUF6            /*!< Wakeup event on wakeup pin 6 */
#define PWR_FLAG_WUF7                       PWR_SR_WUF7            /*!< Wakeup event on wakeup pin 7 */
#define PWR_FLAG_WUF8                       PWR_SR_WUF8            /*!< Wakeup event on wakeup pin 8 */
#define PWR_FLAG_WUF9                       PWR_SR_WUF9            /*!< Wakeup event on wakeup pin 9 */
#define PWR_FLAG_WUF10                      PWR_SR_WUF10           /*!< Wakeup event on wakeup pin 10 */
#define PWR_FLAG_WU                         PWR_SR_WUF             /*!< Encompass wakeup event on all wakeup pins */
#define PWR_FLAG_SB                         PWR_SR_SBF             /*!< Standby flag */
#define PWR_FLAG_LPRUN2RUN_RDY              PWR_SR_LPRUN2RUN_RDY   /*!< Lprun to run flag */
#define PWR_FLAG_IWDGRST_WU                 PWR_SR_IWDGRST_WUF     /*!< Idwg Reset wakeup flag */
#define PWR_FLAG_PINRST_WU                  PWR_SR_PINRST_WUF      /*!< Pin Reset wakeup flag */
#define PWR_FLAG_RUN2LPRUN_RDY              PWR_SR_RUN2LPRUN_RDY   /*!< RUN To LPRUN flag */
#define PWR_FLAG_PVDO                       PWR_SR_PVDO            /*!< Power Voltage Detector output flag */
#define PWR_FLAG_MR_RDY                     PWR_SR_MR_RDY          /*!< Main Regulator ready flag */
#define PWR_FLAG_MR_VOS_RDY                 PWR_SR_MR_VOS_RDY      /*!< MR Vos ready flag */
#define PWR_FLAG_LDO18_RDY                  PWR_SR_LDO18_RDY       /*!< LDO1.8V Ready flag */
/**
  * @}
  */

/**
  * @}
  */

/* Exported macros -----------------------------------------------------------*/
/** @defgroup PWREx_Exported_Macros PWR Extended Exported Macros
 * @{
 */

/**
  * @}
  */

/* Private constants ---------------------------------------------------------*/
/** @defgroup PWREx_Private_Constants PWREx Private Constants
  * @{
  */

/** @defgroup PWR_FLASH_WAKEUP_DELAY Flash wakeup delay time
  * @{
  */  
#define PWR_WAKEUP_FLASH_DELAY_6US      0x00000000U
#define PWR_WAKEUP_FLASH_DELAY_10US     PWR_CR1_FLS_SLPTIME_0
#define PWR_WAKEUP_FLASH_DELAY_15US     PWR_CR1_FLS_SLPTIME_1
#define PWR_WAKEUP_FLASH_DELAY_0US      (PWR_CR1_FLS_SLPTIME_0 | PWR_CR1_FLS_SLPTIME_1)
 /**
  * @}
  */

/** @defgroup PWR_MRREADY_WAKEUP_DELAY standby wakeup MR ready delay time
  * @{
  */  
#define PWR_WAKEUP_MRREADY_DELAY_0US    0x00000000U
#define PWR_WAKEUP_MRREADY_DELAY_5US    PWR_CR1_STDBY_MRRDY_WAIT_0
#define PWR_WAKEUP_MRREADY_DELAY_10US   PWR_CR1_STDBY_MRRDY_WAIT_1
#define PWR_WAKEUP_MRREADY_DELAY_20US   (PWR_CR1_STDBY_MRRDY_WAIT_0 | PWR_CR1_STDBY_MRRDY_WAIT_1)
 /**
  * @}
  */


/**
  * @}
  */

/* Private macros --------------------------------------------------------*/
/** @addtogroup  PWREx_Private_Macros   PWR Extended Private Macros
  * @{
  */

#define IS_PWR_WAKEUP_PIN(PIN) (((PIN) == PWR_WAKEUP_PIN1) || \
                                ((PIN) == PWR_WAKEUP_PIN2) || \
                                ((PIN) == PWR_WAKEUP_PIN3) || \
                                ((PIN) == PWR_WAKEUP_PIN4) || \
                                ((PIN) == PWR_WAKEUP_PIN5) || \
                                ((PIN) == PWR_WAKEUP_PIN6) || \
                                ((PIN) == PWR_WAKEUP_PIN7) || \
                                ((PIN) == PWR_WAKEUP_PIN8) || \
                                ((PIN) == PWR_WAKEUP_PIN9) || \
                                ((PIN) == PWR_WAKEUP_PIN10) || \
                                ((PIN) == PWR_WAKEUP_PIN1_HIGH) || \
                                ((PIN) == PWR_WAKEUP_PIN2_HIGH) || \
                                ((PIN) == PWR_WAKEUP_PIN3_HIGH) || \
                                ((PIN) == PWR_WAKEUP_PIN4_HIGH) || \
                                ((PIN) == PWR_WAKEUP_PIN5_HIGH) || \
                                ((PIN) == PWR_WAKEUP_PIN6_HIGH) || \
                                ((PIN) == PWR_WAKEUP_PIN7_HIGH) || \
                                ((PIN) == PWR_WAKEUP_PIN8_HIGH) || \
                                ((PIN) == PWR_WAKEUP_PIN9_HIGH) || \
                                ((PIN) == PWR_WAKEUP_PIN10_HIGH) || \
                                ((PIN) == PWR_WAKEUP_PIN1_LOW) || \
                                ((PIN) == PWR_WAKEUP_PIN2_LOW) || \
                                ((PIN) == PWR_WAKEUP_PIN3_LOW) || \
                                ((PIN) == PWR_WAKEUP_PIN4_LOW) || \
                                ((PIN) == PWR_WAKEUP_PIN5_LOW) || \
                                ((PIN) == PWR_WAKEUP_PIN6_LOW) || \
                                ((PIN) == PWR_WAKEUP_PIN7_LOW) || \
                                ((PIN) == PWR_WAKEUP_PIN8_LOW) || \
                                ((PIN) == PWR_WAKEUP_PIN9_LOW) || \
                                ((PIN) == PWR_WAKEUP_PIN10_LOW) || \
                                ((PIN) == PWR_WAKEUP_PIN1_HIGH_LOW) || \
                                ((PIN) == PWR_WAKEUP_PIN2_HIGH_LOW) || \
                                ((PIN) == PWR_WAKEUP_PIN3_HIGH_LOW) || \
                                ((PIN) == PWR_WAKEUP_PIN4_HIGH_LOW) || \
                                ((PIN) == PWR_WAKEUP_PIN5_HIGH_LOW) || \
                                ((PIN) == PWR_WAKEUP_PIN6_HIGH_LOW) || \
                                ((PIN) == PWR_WAKEUP_PIN7_HIGH_LOW) || \
                                ((PIN) == PWR_WAKEUP_PIN8_HIGH_LOW) || \
                                ((PIN) == PWR_WAKEUP_PIN9_HIGH_LOW) || \
                                ((PIN) == PWR_WAKEUP_PIN10_HIGH_LOW))

/**
  * @}
  */


/** @addtogroup PWREx_Exported_Functions PWR Extended Exported Functions
  * @{
  */

/** @addtogroup PWREx_Exported_Functions_Group1 Extended Peripheral Control functions
  * @{
  */


/* Peripheral Control functions  **********************************************/
void HAL_PWREx_SetWakeupFlashDelay(uint32_t DelayTime);
uint32_t HAL_PWREx_GetWakeupFlashDelay(void);
void HAL_PWREx_SetWakeupMrReadyDelay(uint32_t DelayTime);
uint32_t HAL_PWREx_GetWakeupMrReadyDelay(void);
void HAL_PWREx_DisableHSIWakeupWait(void);
void HAL_PWREx_EnableHSIWakeupWait(void);

void HAL_PWREx_SetPdInterval(uint32_t Value);
uint32_t HAL_PWREx_GetPdInterval(void);

void HAL_PWREx_SetWakeupMrReadyDelay(uint32_t DelayTime);
uint32_t HAL_PWREx_GetWakeupMrReadyDelay(void);
void HAL_PWREx_EnableLDO1p8V(void);
void HAL_PWREx_DisableLDO1p8V(void);

void HAL_PWREx_EnableNRSTFilter(void);
void HAL_PWREx_DisableNRSTFilter(void);

HAL_StatusTypeDef HAL_PWREx_SetMrVoltageMode(uint32_t Voltage);
uint32_t HAL_PWREx_GetMrVoltageMode(void);
void HAL_PWREx_SetLprVoltageMode(uint32_t Voltage);
uint32_t HAL_PWREx_GetLprVoltageMode(void);
void HAL_PWREx_SetDlprVoltageMode(uint32_t Voltage);
uint32_t HAL_PWREx_GetDlprVoltageMode();

void HAL_PWREx_EnableMrVos(void);
void HAL_PWREx_DisableMrVos(void);

void HAL_PWREx_EnablePeriPdOnRun();
void HAL_PWREx_EnableUsbPdOnRun();
void HAL_PWREx_EnableMediaPdOnRun();
void HAL_PWREx_EnableMipiPdOnRun();

void HAL_PWREx_DisablePeriPdOnRun();
void HAL_PWREx_DisableUsbPdOnRun();
void HAL_PWREx_DisableMediaPdOnRun();
void HAL_PWREx_DisableMipiPdOnRun();

void HAL_PWREx_EnablePeriPdOnLowPower();
void HAL_PWREx_EnableUsbPdOnLowPower();
void HAL_PWREx_EnableMediaPdOnLowPower();
void HAL_PWREx_EnableMipiPdOnLowPower();

void HAL_PWREx_DisablePeriPdOnLowPower();
void HAL_PWREx_DisableUsbPdOnLowPower();
void HAL_PWREx_DisableMediaPdOnLowPower();
void HAL_PWREx_DisableMipiPdOnLowPower();

void HAL_PWREx_SetPDSramCtrlRun(uint32_t SramSelection, uint32_t PdMode);
void HAL_PWREx_SetPDSramCtrlLowPower(uint32_t SramSelection, uint32_t PdMode);

uint32_t HAL_PWREx_GetPDSramState(uint32_t SramSelection);
uint32_t HAL_PWREx_GetPDPeriState();
uint32_t HAL_PWREx_GetPDUsbState();
uint32_t HAL_PWREx_GetPDMediaState();
uint32_t HAL_PWREx_GetPDMipiState();

/* Low Power modes configuration functions ************************************/
HAL_StatusTypeDef HAL_PWREx_EnableLowPowerRunMode();
HAL_StatusTypeDef HAL_PWREx_DisableLowPowerRunMode(void);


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


#endif /* __PY32H859_HAL_PWR_EX_H */

/************************ (C) COPYRIGHT Puya *****END OF FILE******************/
