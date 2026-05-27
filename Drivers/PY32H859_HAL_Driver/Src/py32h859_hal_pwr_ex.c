/**
  ******************************************************************************
  * @file    py32h859_hal_pwr_ex.c
  * @author  MCU Application Team
  * @brief   Extended PWR HAL module driver.
  *          This file provides firmware functions to manage the following 
  *          functionalities of PWR extension peripheral:           
  *           + Peripheral Extended features functions
  *         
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

/** @defgroup PWREx PWREx
  * @brief PWR HAL module driver
  * @{
  */

#ifdef HAL_PWR_MODULE_ENABLED

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/

/** @defgroup PWR_Extended_Private_Defines PWR Extended Private Defines
  * @{
  */

/** @defgroup PWREx_TimeOut_Value PWR Extended Flag Setting Time Out Value
  * @{
  */
#define PWR_FLAG_SETTING_DELAY_US                      50UL   /*!< Time out value for MR_RDY and VOSF flags setting */
/**
  * @}
  */

/**
  * @}
  */



/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
/* Exported functions --------------------------------------------------------*/

/** @defgroup PWREx_Exported_Functions PWR Extended Exported Functions
  * @{
  */

/** @defgroup PWREx_Exported_Functions_Group1 Extended Peripheral Control functions
  *  @brief   Extended Peripheral Control functions
  *
@verbatim
 ===============================================================================
              ##### Extended Peripheral Initialization and de-initialization functions #####
 ===============================================================================
    [..]

@endverbatim
  * @{
  */
/**
  * @brief Config wakeup from stop mode, enable flash delay time.
  * @param  DelayTime: Specifies the delay time before FLASH control
  *          This parameter can be one of the following values:
  *            - @arg PWR_WAKEUP_FLASH_DELAY_6US:  Wake up from the STOP mode, Delay 6us enable flash
  *            - @arg PWR_WAKEUP_FLASH_DELAY_10US: Wake up from the STOP mode, Delay 10us enable flash
  *            - @arg PWR_WAKEUP_FLASH_DELAY_15US: Wake up from the STOP mode, Delay 15us enable flash
  *            - @arg PWR_WAKEUP_FLASH_DELAY_0US:  Wake up from the STOP mode, Enable flash immediately
  * @retval None
  */
void HAL_PWREx_SetWakeupFlashDelay(uint32_t DelayTime)
{
  MODIFY_REG(PWR->CR1, PWR_CR1_FLS_SLPTIME, DelayTime);
}

/**
  * @brief Get wakeup from stop mode, enable flash delay time.
  * @retval Config Flash wakeup delay time.
  *            - @arg PWR_WAKEUP_FLASH_DELAY_6US:  Wake up from the STOP mode, Delay 6us enable flash
  *            - @arg PWR_WAKEUP_FLASH_DELAY_10US: Wake up from the STOP mode, Delay 10us enable flash
  *            - @arg PWR_WAKEUP_FLASH_DELAY_15US: Wake up from the STOP mode, Delay 15us enable flash
  *            - @arg PWR_WAKEUP_FLASH_DELAY_0US:  Wake up from the STOP mode, Enable flash immediately
  */
uint32_t HAL_PWREx_GetWakeupFlashDelay(void)
{
  return (PWR->CR1 & PWR_CR1_FLS_SLPTIME);
}

/**
  * @brief Set PD DelayTime
  * @param  Value: S
  *          This parameter can be one of the following values:
  *            - @arg PWR_PD_INTERVAL_1HSI16: Delay 1HSI16
  *            - @arg PWR_PD_INTERVAL_2HSI16: Delay 2HSI16
  *            - @arg PWR_PD_INTERVAL_3HSI16: Delay 3HSI16
  *            - @arg PWR_PD_INTERVAL_4HSI16: Delay 4HSI16
  *            - @arg PWR_PD_INTERVAL_5HSI16: Delay 5HSI16
  *            - @arg PWR_PD_INTERVAL_6HSI16: Delay 6HSI16
  *            - @arg PWR_PD_INTERVAL_7HSI16: Delay 7HSI16
  *            - @arg PWR_PD_INTERVAL_8HSI16: Delay 8HSI16
  * @retval None
  */
void HAL_PWREx_SetPdInterval(uint32_t Value)
{
  MODIFY_REG(PWR->CR1, PWR_CR1_PD_INTERVAL, Value);
}

/**
  * @brief Get PD DelayTime
  * @retval Config Delay
  *            - @arg PWR_PD_INTERVAL_1HSI16: Delay 1HSI16
  *            - @arg PWR_PD_INTERVAL_2HSI16: Delay 2HSI16
  *            - @arg PWR_PD_INTERVAL_3HSI16: Delay 3HSI16
  *            - @arg PWR_PD_INTERVAL_4HSI16: Delay 4HSI16
  *            - @arg PWR_PD_INTERVAL_5HSI16: Delay 5HSI16
  *            - @arg PWR_PD_INTERVAL_6HSI16: Delay 6HSI16
  *            - @arg PWR_PD_INTERVAL_7HSI16: Delay 7HSI16
  *            - @arg PWR_PD_INTERVAL_8HSI16: Delay 8HSI16
  */
uint32_t HAL_PWREx_GetPdInterval(void)
{
  return (PWR->CR1 & PWR_CR1_PD_INTERVAL);
}

/**
  * @brief Config wakeup from STANDBY mode MR Ready delay time.
  * @param  DelayTime: Specifies the delay time afte MR Ready.
  *          This parameter can be one of the following values:
  *            - @arg PWR_WAKEUP_MRREADY_DELAY_0US:   Wake up from the STANDY mode, MR Ready Delay 0us
  *            - @arg PWR_WAKEUP_MRREADY_DELAY_5US:   Wake up from the STANDY mode, MR Ready Delay 5us
  *            - @arg PWR_WAKEUP_MRREADY_DELAY_10US:  Wake up from the STANDY mode, MR Ready Delay 10us
  *            - @arg PWR_WAKEUP_MRREADY_DELAY_20US:  Wake up from the STANDY mode, MR Ready Delay 20us
  * @retval None
  */
void HAL_PWREx_SetWakeupMrReadyDelay(uint32_t DelayTime)
{
  MODIFY_REG(PWR->CR1, PWR_CR1_STDBY_MRRDY_WAIT, DelayTime);
}

/**
  * @brief Get wakeup from STANDBY mode MR Ready delay time.
  * @retval Get STANDBY wakeup MR Ready delay time.
  *            - @arg PWR_WAKEUP_MRREADY_DELAY_0US:   Wake up from the STANDY mode, MR Ready Delay 0us
  *            - @arg PWR_WAKEUP_MRREADY_DELAY_5US:   Wake up from the STANDY mode, MR Ready Delay 5us
  *            - @arg PWR_WAKEUP_MRREADY_DELAY_10US:  Wake up from the STANDY mode, MR Ready Delay 10us
  *            - @arg PWR_WAKEUP_MRREADY_DELAY_20US:  Wake up from the STANDY mode, MR Ready Delay 20us
  */
uint32_t HAL_PWREx_GetWakeupMrReadyDelay(void)
{
  return (PWR->CR1 & PWR_CR1_STDBY_MRRDY_WAIT);
}

/**
  * @brief When wakeup from stop mode,HSI and Main Regulator start at the same time.
  * @retval None
  */
void HAL_PWREx_DisableHSIWakeupWait(void)
{
  SET_BIT(PWR->CR1, PWR_CR1_HSION_CTRL);
}

/**
  * @brief When wakeup from stop mode,HSI enable After Main Regulator stable.
  * @retval None
  */
void HAL_PWREx_EnableHSIWakeupWait(void)
{
  CLEAR_BIT(PWR->CR1, PWR_CR1_HSION_CTRL);
}

/**
  * @brief Enable LDO 1.8V
  * @retval None
  */
void HAL_PWREx_EnableLDO1p8V(void)
{
  SET_BIT(PWR->CR1, PWR_CR1_LDOV1P8_EN);
}

/**
  * @brief Disable LDO 1.8V
  * @retval None
  */
void HAL_PWREx_DisableLDO1p8V(void)
{
  CLEAR_BIT(PWR->CR1, PWR_CR1_LDOV1P8_EN);
}

/**
  * @brief Enable NRST Filter
  * @retval None
  */
void HAL_PWREx_EnableNRSTFilter(void)
{
  CLEAR_BIT(PWR->CR1, PWR_CR1_NRST_FLTDIS);
}

/**
  * @brief Disable NRST Filter
  * @retval None
  */
void HAL_PWREx_DisableNRSTFilter(void)
{
  SET_BIT(PWR->CR1, PWR_CR1_NRST_FLTDIS);
}

/**
  * @brief Config Voltage of MR.
  * @param  Voltage: Specifies the Voltage of MR
  *          This parameter can be one of the following values:
  *            - @arg PWR_MR_VOLTAGE_LOW:         Low voltage
  *            - @arg PWR_MR_VOLTAGE_MEDIUM_LOW:  Medium low voltage
  *            - @arg PWR_MR_VOLTAGE_MEDIUM:      Medium voltage
  *            - @arg PWR_MR_VOLTAGE_HIGH:        High voltage
  * @retval None
  */
HAL_StatusTypeDef HAL_PWREx_SetMrVoltageMode(uint32_t Voltage)
{
  __IO uint32_t wait_loop_index = 0;
  uint32_t CurrentVoltage  = READ_BIT(PWR->CR1,PWR_CR1_MR_VSEL);
  if(Voltage == CurrentVoltage)
  {
    return HAL_OK;
  }
  if(Voltage > CurrentVoltage)
  {
    CLEAR_BIT(PWR->CR1,PWR_CR1_MR_VOS_EN);
    MODIFY_REG(PWR->CR1, PWR_CR1_MR_VSEL, Voltage);
    SET_BIT(PWR->CR1,PWR_CR1_MR_VOS_EN); 
  }
  else
  {
    SET_BIT(PWR->CR1,PWR_CR1_MR_VOS_EN); 
    MODIFY_REG(PWR->CR1, PWR_CR1_MR_VSEL, Voltage);
  }
  /* Wait until MR_VOS_RDY is set */
  wait_loop_index = (100 * (SystemCoreClock / 1000000U));

  while ((__HAL_PWR_GET_FLAG(PWR_FLAG_MR_VOS_RDY)==0) && (wait_loop_index != 0U))
  {
    wait_loop_index--;
  }

  if (__HAL_PWR_GET_FLAG(PWR_FLAG_MR_VOS_RDY)==0)
  {
    return HAL_TIMEOUT;
  }
  return HAL_OK;
}

/**
  * @brief Return Voltage of MR.
  * @retval  The configured voltage for the MR.
  *          The returned value can be one of the following:
  *            - @arg PWR_MR_VOLTAGE_LOW:         Low voltage
  *            - @arg PWR_MR_VOLTAGE_MEDIUM_LOW:  Medium low voltage
  *            - @arg PWR_MR_VOLTAGE_MEDIUM:      Medium voltage
  *            - @arg PWR_MR_VOLTAGE_HIGH:        High voltage
  */
uint32_t HAL_PWREx_GetMrVoltageMode(void)
{
  return(PWR->CR1 & PWR_CR1_MR_VSEL);
}

/**
  * @brief Config Voltage of LPR.
  * @param  Voltage: Specifies the Voltage of LPR
  *          This parameter can be one of the following values:
  *            - @arg PWR_LPR_VOLTAGE_HIGH:       High voltage
  *            - @arg PWR_LPR_VOLTAGE_MEDIUM:     Medium voltage
  *            - @arg PWR_LPR_VOLTAGE_MEDIUM_LOW:  Medium Low voltage
  *            - @arg PWR_LPR_VOLTAGE_LOW:        Low voltage
  * @retval None
  */
void HAL_PWREx_SetLprVoltageMode(uint32_t Voltage)
{
  MODIFY_REG(PWR->CR1, PWR_CR1_LPR_VSEL, Voltage);
}

/**
  * @brief Return Voltage of LPR.
  * @retval  The configured voltage for the LPR.
  *          The returned value can be one of the following:
  *            - @arg PWR_LPR_VOLTAGE_HIGH:       High voltage
  *            - @arg PWR_LPR_VOLTAGE_MEDIUM:     Medium voltage
  *            - @arg PWR_LPR_VOLTAGE_MEDIUM_LOW:  Medium Low voltage
  *            - @arg PWR_LPR_VOLTAGE_LOW:        Low voltage
  */
uint32_t HAL_PWREx_GetLprVoltageMode(void)
{
  return(PWR->CR1 & PWR_CR1_LPR_VSEL);
}

/**
  * @brief Config Voltage of DLPR.
  * @param  Voltage: Specifies the Voltage of DLPR
  *          This parameter can be one of the following values:
  *            - @arg PWR_DLPR_VOLTAGE_HIGH:       High voltage
  *            - @arg PWR_DLPR_VOLTAGE_MEDIUM:     Medium voltage
  *            - @arg PWR_DLPR_VOLTAGE_MEDIUM_LOW: Medium low voltage
  *            - @arg PWR_DLPR_VOLTAGE_LOW:        Low voltage
  * @retval None
  */
void HAL_PWREx_SetDlprVoltageMode(uint32_t Voltage)
{
  MODIFY_REG(PWR->CR1, PWR_CR1_DLPR_VSEL, Voltage);
}

/**
  * @brief Config Voltage of DLPR.
  * @param  Voltage: Specifies the Voltage of DLPR
  *          This parameter can be one of the following values:
  *            - @arg PWR_DLPR_VOLTAGE_HIGH:       High voltage
  *            - @arg PWR_DLPR_VOLTAGE_MEDIUM:     Medium voltage
  *            - @arg PWR_DLPR_VOLTAGE_MEDIUM_LOW: Medium low voltage
  *            - @arg PWR_DLPR_VOLTAGE_LOW:        Low voltage
  * @retval None
  */
uint32_t HAL_PWREx_GetDlprVoltageMode()
{
  return (PWR->CR1 & PWR_CR1_DLPR_VSEL);
}

/**
  * @brief Enable MR Vos
  * @retval None
  */
void HAL_PWREx_EnableMrVos(void)
{
  SET_BIT(PWR->CR1, PWR_CR1_MR_VOS_EN);
}

/**
  * @brief Disable MR Vos
  * @retval None
  */
void HAL_PWREx_DisableMrVos(void)
{
  CLEAR_BIT(PWR->CR1, PWR_CR1_MR_VOS_EN);
}

/**
  * @brief Config SRAM PD In Run.
  * @param  SramSelection: Specifies the Sram
  *          This parameter can be one of the following values:
  *            - @arg PWR_PD_SRAM1:  Sram1
  *            - @arg PWR_PD_SRAM2:  Sram2
  *            - @arg PWR_PD_SRAM3:  Sram3
  *            - @arg PWR_PD_SRAM4:  Sram4
  * @param  PdMode: Specifies the Voltage of MR
  *          This parameter can be one of the following values:
  *            - @arg PWR_PDSRAMCONTROLRUN_ACTIVE:     Active
  *            - @arg PWR_PDSRAMCONTROLRUN_RETENTION:  Retention
  *            - @arg PWR_PDSRAMCONTROLRUN_POWERDOWN:  Power Down
  * @retval None
  */
void HAL_PWREx_SetPDSramCtrlRun(uint32_t SramSelection, uint32_t PdMode)
{
  MODIFY_REG(PWR->PDCR, PWR_PDCR_PD_SRAM1_CTL_RUN << (SramSelection*2), PdMode<< (SramSelection*2));
}

/**
  * @brief Enable Peri Pd on RUN
  * @param  None
  * @retval None
  */
void HAL_PWREx_EnablePeriPdOnRun()
{
  SET_BIT(PWR->PDCR,PWR_PDCR_PD_PERI_ON_RUN);
}

/**
  * @brief Disable SRAM PD In Run.
  * @param  None
  * @retval None
  */
void HAL_PWREx_DisablePeriPdOnRun()
{
  CLEAR_BIT(PWR->PDCR,PWR_PDCR_PD_PERI_ON_RUN);
}

/**
  * @brief Enable SRAM PD In Run.
  * @param  None
  * @retval None
  */
void HAL_PWREx_EnableUsbPdOnRun()
{
  SET_BIT(PWR->PDCR,PWR_PDCR_PD_USB_ON_RUN);
}

/**
  * @brief Disable SRAM PD In Run.
  * @param  None
  * @retval None
  */
void HAL_PWREx_DisableUsbPdOnRun()
{
  CLEAR_BIT(PWR->PDCR,PWR_PDCR_PD_USB_ON_RUN);
}

/**
  * @brief Enable SRAM PD In Run.
  * @param  None
  * @retval None
  */
void HAL_PWREx_EnableMediaPdOnRun()
{
  SET_BIT(PWR->PDCR,PWR_PDCR_PD_MEDIA_ON_RUN);
}

/**
  * @brief Disable SRAM PD In Run.
  * @param  None
  * @retval None
  */
void HAL_PWREx_DisableMediaPdOnRun()
{
  CLEAR_BIT(PWR->PDCR,PWR_PDCR_PD_MEDIA_ON_RUN);
}

/**
  * @brief Enable SRAM PD In Run.
  * @param  None
  * @retval None
  */
void HAL_PWREx_EnableMipiPdOnRun()
{
  SET_BIT(PWR->PDCR,PWR_PDCR_PD_MIPI_ON_RUN);
}

/**
  * @brief Disable SRAM PD In Run.
  * @param  None
  * @retval None
  */
void HAL_PWREx_DisableMipiPdOnRun()
{
  CLEAR_BIT(PWR->PDCR,PWR_PDCR_PD_MIPI_ON_RUN);
}

/**
  * @brief Enable SRAM PD In Run.
  * @param  None
  * @retval None
  */
void HAL_PWREx_EnablePeriPdOnLowPower()
{
  SET_BIT(PWR->PDCR,PWR_PDCR_PD_PERI_ON_LP);
}

/**
  * @brief Disable SRAM PD In Run.
  * @param  None
  * @retval None
  */
void HAL_PWREx_DisablePeriPdOnLowPower()
{
  CLEAR_BIT(PWR->PDCR,PWR_PDCR_PD_PERI_ON_LP);
}

/**
  * @brief Enable SRAM PD In Run.
  * @param  None
  * @retval None
  */
void HAL_PWREx_EnableUsbPdOnLowPower()
{
  SET_BIT(PWR->PDCR,PWR_PDCR_PD_USB_ON_LP);
}

/**
  * @brief Disable SRAM PD In Run.
  * @param  None
  * @retval None
  */
void HAL_PWREx_DisableMediaPdOnLowPower()
{
  CLEAR_BIT(PWR->PDCR,PWR_PDCR_PD_MEDIA_ON_LP);
}
/**
  * @brief Enable SRAM PD In Run.
  * @param  None
  * @retval None
  */
void HAL_PWREx_EnableMediaPdOnLowPower()
{
  SET_BIT(PWR->PDCR,PWR_PDCR_PD_MEDIA_ON_LP);
}

/**
  * @brief Disable SRAM PD In Run.
  * @param  None
  * @retval None
  */
void HAL_PWREx_DisableUsbPdOnLowPower()
{
  CLEAR_BIT(PWR->PDCR,PWR_PDCR_PD_USB_ON_LP);
}

/**
  * @brief Enable SRAM PD In Run.
  * @param  None
  * @retval None
  */
void HAL_PWREx_EnableMipiPdOnLowPower()
{
  SET_BIT(PWR->PDCR,PWR_PDCR_PD_MIPI_ON_LP);
}

/**
  * @brief Disable SRAM PD In Run.
  * @param  None
  * @retval None
  */
void HAL_PWREx_DisableMipiPdOnLowPower()
{
  CLEAR_BIT(PWR->PDCR,PWR_PDCR_PD_MIPI_ON_LP);
}

/**
  * @brief Config SRAM PD In Lowpower.
  * @param  SramSelection: Specifies the Sram
  *          This parameter can be one of the following values:
  *            - @arg PWR_PD_SRAM1:  Sram1
  *            - @arg PWR_PD_SRAM2:  Sram2
  *            - @arg PWR_PD_SRAM3:  Sram3
  *            - @arg PWR_PD_SRAM4:  Sram4
  * @param  PdMode: Pd Mode
  *          This parameter can be one of the following values:
  *            - @arg PWR_PDSRAM_LOWPOWER_RETENTION:  Retention
  *            - @arg PWR_PDSRAM_LOWPOWER_POWERDOWN:  Power Down
  * @retval None
  */
void HAL_PWREx_SetPDSramCtrlLowPower(uint32_t SramSelection, uint32_t PdMode)
{
  MODIFY_REG(PWR->PDCR, PWR_PDCR_PD_SRAM1_CTL_LP << (SramSelection*2), PdMode<< (SramSelection*2));
}

/**
  * @brief Get SRAM PD State.
  * @param  SramSelection: Specifies the Sram
  *          This parameter can be one of the following values:
  *            - @arg PWR_PD_SRAM1:  Sram1
  *            - @arg PWR_PD_SRAM2:  Sram2
  *            - @arg PWR_PD_SRAM3:  Sram3
  *            - @arg PWR_PD_SRAM4:  Sram4
  * @retval  PdMode: Specifies the Voltage of MR
  *          This parameter can be one of the following values:
  *            - @arg PWR_PDSRAM_RUN_ACTIVE:     Active
  *            - @arg PWR_PDSRAM_RUN_RETENTION:  Retention
  *            - @arg PWR_PDSRAM_RUN_POWERDOWN:  Power Down
  */
uint32_t HAL_PWREx_GetPDSramState(uint32_t SramSelection)
{
 return READ_BIT(PWR->PDST, PWR_PDST_PD_SRAM1_ST << (SramSelection*2));
}

/**
  * @brief Get PD Peri State.
  * @param  None
  * @retval State of bit (1 or 0).
  */
uint32_t HAL_PWREx_GetPDPeriState()
{
  return ((READ_BIT(PWR->PDST, PWR_PDST_PD_PERI_ST) ==PWR_PDST_PD_PERI_ST)? 1 : 0);
}

/**
  * @brief Get PD Usb State
  * @param  None
  * @retval State of bit (1 or 0).
  */
uint32_t HAL_PWREx_GetPDUsbState()
{
  return ((READ_BIT(PWR->PDST, PWR_PDST_PD_USB_ST) == PWR_PDST_PD_USB_ST)? 1 : 0);
}

/**
  * @brief Get PD Media State.
  * @param  None
  * @retval State of bit (1 or 0).
  */
uint32_t HAL_PWREx_GetPDMediaState()
{
  return ((READ_BIT(PWR->PDST, PWR_PDST_PD_MEDIA_ST) == PWR_PDST_PD_MEDIA_ST)? 1 : 0);
}

/**
  * @brief Get PD Mipi State.
  * @param  None
  * @retval State of bit (1 or 0).
  */
uint32_t HAL_PWREx_GetPDMipiState()
{
  return ((READ_BIT(PWR->PDST, PWR_PDST_PD_MIPI_ST) == PWR_PDST_PD_MIPI_ST)? 1 : 0);
}

/**
  * @brief Enter Low-power Run mode
  * @note  In Low-power Run mode, all I/O pins keep the same state as in Run mode.
  * @note  The system clock source must be set to MSISYS.
  * @retval None
  */
HAL_StatusTypeDef HAL_PWREx_EnableLowPowerRunMode()
{
  __IO uint32_t wait_loop_index = 0;
  /* LPRUN mode */
  SET_BIT(PWR->CR1, PWR_CR1_LPMS_ACTIVE);
  
  /* Configure the Voltage Regulator mode */
  MODIFY_REG(PWR->CR1, PWR_CR1_VR_MODE_RUN, PWR_VRMODE_RUN_LPR);

  while(__HAL_PWR_GET_FLAG(PWR_FLAG_RUN2LPRUN_RDY)==0);

  /* Wait until MR_RDY is set */
  wait_loop_index = (PWR_FLAG_SETTING_DELAY_US * (SystemCoreClock / 1000000U));

  while ((__HAL_PWR_GET_FLAG(PWR_FLAG_RUN2LPRUN_RDY)==0) && (wait_loop_index != 0U))
  {
    wait_loop_index--;
  }
  if (__HAL_PWR_GET_FLAG(PWR_FLAG_RUN2LPRUN_RDY)==0)
  {
    return HAL_TIMEOUT;
  }

  return HAL_OK;
}

/**
  * @brief Exit Low-power Run mode.
  * @note  Before HAL_PWREx_DisableLowPowerRunMode() completion, the function checks that
  *        MR_RDY has been properly set (otherwise, HAL_PWREx_DisableLowPowerRunMode
  *        returns HAL_TIMEOUT status). The system clock frequency can then be
  *        increased above 2 MHz.
  * @retval HAL Status
  */
HAL_StatusTypeDef HAL_PWREx_DisableLowPowerRunMode(void)
{
  __IO uint32_t wait_loop_index = 0;

  /* Clear LPR bit */
  CLEAR_BIT(PWR->CR1, PWR_CR1_LPMS_ACTIVE);

  /* Configure the Voltage Regulator mode */
  MODIFY_REG(PWR->CR1, PWR_CR1_VR_MODE_RUN, PWR_VRMODE_RUN_MR);

  /* Wait until MR_RDY is set */
  wait_loop_index = (PWR_FLAG_SETTING_DELAY_US * (SystemCoreClock / 1000000U));

  while ((HAL_IS_BIT_SET(PWR->SR, PWR_SR_LPRUN2RUN_RDY) == 0U) && (wait_loop_index != 0U))
  {
    wait_loop_index--;
  }
  if (HAL_IS_BIT_SET(PWR->SR, PWR_SR_LPRUN2RUN_RDY) == 0U)
  {
    return HAL_TIMEOUT;
  }

  return HAL_OK;
}

/**
  * @}
  */

/**
  * @}
  */

#endif /* HAL_PWR_MODULE_ENABLED */
/**
  * @}
  */

/**
  * @}
  */

/************************ (C) COPYRIGHT Puya *****END OF FILE******************/
