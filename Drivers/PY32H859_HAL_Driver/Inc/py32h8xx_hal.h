/**
  ******************************************************************************
  * @file    py32h8xx_hal.h
  * @author  MCU Application Team
  * @brief   This file contains all the functions prototypes for the HAL
  *          module driver.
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
#ifndef __PY32H859_HAL_H
#define __PY32H859_HAL_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "py32h859_hal_conf.h"

/** @addtogroup PY32H859_HAL_Driver
  * @{
  */

/** @addtogroup HAL
  * @{
  */

/* Exported constants --------------------------------------------------------*/

/** @defgroup HAL_Exported_Constants HAL Exported Constants
  * @{
  */

/** @defgroup HAL_TICK_FREQ Tick Frequency
  * @{
  */
#define HAL_TICK_FREQ_10HZ          100U
#define HAL_TICK_FREQ_100HZ         10U
#define HAL_TICK_FREQ_1KHZ          1U
#define HAL_TICK_FREQ_DEFAULT       HAL_TICK_FREQ_1KHZ
  
/**
  * @}
  */
/**
  * @}
  */

/* Exported types ------------------------------------------------------------*/

/* Exported variables --------------------------------------------------------*/
/** @addtogroup HAL_Exported_Variables
  * @{
  */
extern uint32_t uwTickPrio;
extern uint32_t uwTickFreq;
/**
  * @}
  */

/* SYSCFG Exported Constants -------------------------------------------------*/
/** @defgroup SYSCFG_Exported_Constants SYSCFG Exported Constants
  * @{
  */

/** @defgroup SYSCFG_BootMode Boot Mode
  * @{
  */
#define SYSCFG_BOOT_MAINFLASH                 0x00000000U
#define SYSCFG_BOOT_SYSTEMFLASH               SYSCFG_CFGR1_BOOT_MODE_0
#define SYSCFG_BOOT_SRAM_ITCM                 (SYSCFG_CFGR1_BOOT_MODE_1 | SYSCFG_CFGR1_BOOT_MODE_0)
/**
  * @}
  */

/** @defgroup SYSCFG_QSPI_DUALFLASH QSPI Dual Flash
  * @{
  */
#define SYSCFG_QSPI_DUALFLASH_DISABLE         0x00000000U
#define SYSCFG_QSPI_DUALFLASH_ENABLE          SYSCFG_CFGR1_QUAD_QSPI_MODE
/**
  * @}
  */


/** @defgroup SYSCFG_FSMC_Mux FSMC Mux
  * @{
  */
#define SYSCFG_FSMC_MUX_SRAM                  0x00000000U
#define SYSCFG_FSMC_MUX_SDRAM                 SYSCFG_CFGR1_FSMC_MUX_0
#define SYSCFG_FSMC_MUX_NAND                  SYSCFG_CFGR1_FSMC_MUX_1
/**
  * @}
  */

/** @defgroup SYSCFG_ETH_PHY_Interface ETH PHY Interface
  * @{
  */
#define SYSCFG_ETH_PHY_MII                    0x00000000U
#define SYSCFG_ETH_PHY_RMII                   SYSCFG_CFGR1_ETH_PHYSEL
/**
  * @}
  */

/** @defgroup SYSCFG_I2C_ANF I2C Analog Filter
  * @{
  */
#define SYSCFG_I2C_FILTER_I2C1                SYSCFG_I2C_IOCFG_I2C1_FILT_EN
#define SYSCFG_I2C_FILTER_I2C2                SYSCFG_I2C_IOCFG_I2C2_FILT_EN
#define SYSCFG_I2C_FILTER_I2C3                SYSCFG_I2C_IOCFG_I2C3_FILT_EN
#define SYSCFG_I2C_FILTER_I2C4                SYSCFG_I2C_IOCFG_I2C4_FILT_EN
/**
  * @}
  */

/** @defgroup SYSCFG_I3CS_MODE I3C SLAVE MODE
  * @{
  */
#define SYSCFG_I3CSLAVE_MODE_I3C_I2C          0x00000000
#define SYSCFG_I3CSLAVE_MODE_I2C              SYSCFG_MIPI_I3C_CFG1_I3CS_MODE_I2C
/**
  * @}
  */

/** @defgroup SYSCFG_I3CS_ACTMODE I3C Slave Active Mode
  * @{
  */
#define SYSCFG_I3CSLAVE_ACTIVEMODE_INACTIVE             0x00000000
#define SYSCFG_I3CSLAVE_ACTIVEMODE_FULLACIIVE           SYSCFG_MIPI_I3C_CFG1_I3CS_ACT_MODE_0
#define SYSCFG_I3CSLAVE_ACTIVEMODE_TEMPORARYACIIVE      SYSCFG_MIPI_I3C_CFG1_I3CS_ACT_MODE_1
/**
  * @}
  */

/** @defgroup SYSCFG_I3C_PENDING_INTERRUPT I3C Pending Interrupt
  * @{
  */
#define SYSCFG_I3C_PENDING_INTERRUPT_0                 SYSCFG_MIPI_I3C_CFG1_I3C_PENDING_INT_0
#define SYSCFG_I3C_PENDING_INTERRUPT_1                 SYSCFG_MIPI_I3C_CFG1_I3C_PENDING_INT_1
#define SYSCFG_I3C_PENDING_INTERRUPT_2                 SYSCFG_MIPI_I3C_CFG1_I3C_PENDING_INT_2
#define SYSCFG_I3C_PENDING_INTERRUPT_3                 SYSCFG_MIPI_I3C_CFG1_I3C_PENDING_INT_3
/**
  * @}
  */

/** @defgroup SYSCFG_I3C_FILTER I3C Filter
  * @{
  */
#define SYSCFG_I3C_FILTER_SLAVESCL            SYSCFG_MIPI_I3C_CFG2_I3CS_SCL_FLTCFG
#define SYSCFG_I3C_FILTER_SLAVESDA            SYSCFG_MIPI_I3C_CFG2_I3CS_SDA_FLTCFG
#define SYSCFG_I3C_FILTER_MASTERSCL           SYSCFG_MIPI_I3C_CFG2_I3CM_SCL_FLTCFG
#define SYSCFG_I3C_FILTER_MASTERSDA           SYSCFG_MIPI_I3C_CFG2_I3CM_SDA_FLTCFG
/**
  * @}
  */

/** @defgroup SYSCFG_I3C_FILTER_SOURCE I3C Filter Source
  * @{
  */
#define SYSCFG_I3C_FILTER_SLAVESCL_AUTO              0x00000000
#define SYSCFG_I3C_FILTER_SLAVESCL_SYSCFG            SYSCFG_MIPI_I3C_CFG2_I3CS_SCL_FLTSEL
#define SYSCFG_I3C_FILTER_SLAVESDA_AUTO              0x00000000
#define SYSCFG_I3C_FILTER_SLAVESDA_SYSCFG            SYSCFG_MIPI_I3C_CFG2_I3CS_SDA_FLTSEL
#define SYSCFG_I3C_FILTER_MASTERSCL_AUTO             0x00000000
#define SYSCFG_I3C_FILTER_MASTERSCL_SYSCFG           SYSCFG_MIPI_I3C_CFG2_I3CM_SCL_FLTSEL
#define SYSCFG_I3C_FILTER_MASTERSDA_AUTO             0x00000000
#define SYSCFG_I3C_FILTER_MASTERSDA_SYSCFG           SYSCFG_MIPI_I3C_CFG2_I3CM_SDA_FLTSEL
/**
  * @}
  */

/** @defgroup SYSCFG_DSI_TX_LAN Dsi Tx Lan
  * @{
  */
#define SYSCFG_DSI_TX_LAN0                    SYSCFG_DSI_CFG_DSI_FORCE_TX_STOPMODE_0
#define SYSCFG_DSI_TX_LAN1                    SYSCFG_DSI_CFG_DSI_FORCE_TX_STOPMODE_1
#define SYSCFG_DSI_TX_LAN2                    SYSCFG_DSI_CFG_DSI_FORCE_TX_STOPMODE_2
#define SYSCFG_DSI_TX_LAN3                    SYSCFG_DSI_CFG_DSI_FORCE_TX_STOPMODE_3
/**
  * @}
  */

/** @defgroup SYSCFG_DAO_InterfaceConnection DAO InterfaceConnection
  * @{
  */
#define SYSCFG_DAO_INTERFACE_CONNTECTION_MASTER                 0x00000000                     /*!< DAO Select Master */
#define SYSCFG_DAO_INTERFACE_CONNTECTION_IO                     SYSCFG_DAI_DAO_CFG_DAO_SEL     /*!< DAO Select IO */
/**
  * @}
  */

/** @defgroup SYSCFG_DAI_InterfaceConnection DAI InterfaceConnection
  * @{
  */
#define SYSCFG_DAI_INTERFACE_CONNTECTION_MASTER                 0x00000000                     /*!< DAI Select Master */
#define SYSCFG_DAI_INTERFACE_CONNTECTION_IO                     SYSCFG_DAI_DAO_CFG_DAI_SEL     /*!< DAI Select IO */
/**
  * @}
  */

/** @defgroup SYSCFG_Vrefbuf_config Vrebuf Config
  * @{
  */
#define SYSCFG_VREFBUF_1P024V                 0x00000000
#define SYSCFG_VREFBUF_1P5V                   SYSCFG_VREFBUF_CFG_VREFBUF_OUT_SEL_0
#define SYSCFG_VREFBUF_2P048V                 SYSCFG_VREFBUF_CFG_VREFBUF_OUT_SEL_1
#define SYSCFG_VREFBUF_2P5V                   (SYSCFG_VREFBUF_CFG_VREFBUF_OUT_SEL_0 | SYSCFG_VREFBUF_CFG_VREFBUF_OUT_SEL_1)
#define SYSCFG_VREFBUF_2P9V                   SYSCFG_VREFBUF_CFG_VREFBUF_OUT_SEL_2
/**
  * @}
  */

/** @defgroup SYSCFG_USBHS_SUSPEND_SEL USBHS Suspend Sel
  * @{
  */
#define SYSCFG_USBHS_SUSPEND_SEL_HARDWARE     0x00000000
#define SYSCFG_USBHS_SUSPEND_SEL_SOFTWARE     SYSCFG_USBHS_CFG_USBHS_UTMI_SUSPENDM_SEL
/**
  * @}
  */


/** @defgroup SYSCFG_USBHS_SUSPEND_SOFT USBHS Suspend Soft
  * @{
  */
#define SYSCFG_USBHS_SUSPEND_SOFT_LOW         0x00000000
#define SYSCFG_USBHS_SUSPEND_SOFT_HIGH        SYSCFG_USBHS_CFG_USBHS_UTMI_SUSPENDM_SOFT
/**
  * @}
  */

/** @defgroup SYSCFG_SRAM5_PSW SRAM5 Psw
  * @{
  */
#define  SYSCFG_SRAM5_PSW_POWERUP             0x00000000
#define  SYSCFG_SRAM5_PSW_POWERDOWN           SYSCFG_SRAM_PWR_CTRL_SRAM5_PGEN
/**
  * @}
  */

/** @defgroup SYSCFG_SRAM5_MODE SRAM5 Mode
  * @{
  */
#define  SYSCFG_SRAM5_MODE_RETENTION          0x00000000
#define  SYSCFG_SRAM5_MODE_NORMAL             SYSCFG_SRAM_PWR_CTRL_SRAM5_RETN
/**
  * @}
  */

/** @defgroup SYSCFG_CORESRAM_ASSISTWRITE_MARGIN CoreSram AssistWrite Margin
  * @{
  */
#define SYSCFG_CORESRAM_ASSISTWRITE_MARGIN_MIN               0x0000000
#define SYSCFG_CORESRAM_ASSISTWRITE_MARGIN_INC               SYSCFG_SRAM_ASSIST_CTRL_CORE_WABLM_0
#define SYSCFG_CORESRAM_ASSISTWRITE_MARGIN_MIN_DELAY_INC     SYSCFG_SRAM_ASSIST_CTRL_CORE_WABLM_1 
#define SYSCFG_CORESRAM_ASSISTWRITE_MARGIN_INC_DELAY_INC     (SYSCFG_SRAM_ASSIST_CTRL_CORE_WABLM_0 | SYSCFG_SRAM_ASSIST_CTRL_CORE_WABLM_1)
/**
  * @}
  */

/** @defgroup SYSCFG_CORESRAM_ASSISTREAD_MARGIN CoreSram AssistRead Margin
  * @{
  */
#define SYSCFG_CORESRAM_ASSISTREAD_MARGIN_NO                 0x0000000
#define SYSCFG_CORESRAM_ASSISTREAD_MARGIN_MIN                SYSCFG_SRAM_ASSIST_CTRL_CORE_RAWLM_0
#define SYSCFG_CORESRAM_ASSISTREAD_MARGIN_MEDIUM             SYSCFG_SRAM_ASSIST_CTRL_CORE_RAWLM_1 
#define SYSCFG_CORESRAM_ASSISTREAD_MARGIN_MAX                (SYSCFG_SRAM_ASSIST_CTRL_CORE_RAWLM_0 | SYSCFG_SRAM_ASSIST_CTRL_CORE_RAWLM_1)
/**
  * @}
  */

/** @defgroup SYSCFG_PERISRAM_ASSISTWRITE_MARGIN PeriSram AssistWrite Margin
  * @{
  */
#define SYSCFG_PERISRAM_ASSISTWRITE_MARGIN_MIN               0x0000000
#define SYSCFG_PERISRAM_ASSISTWRITE_MARGIN_INC               SYSCFG_SRAM_ASSIST_CTRL_PERI_WABLM_0
#define SYSCFG_PERISRAM_ASSISTWRITE_MARGIN_MIN_DELAY_INC     SYSCFG_SRAM_ASSIST_CTRL_PERI_WABLM_1 
#define SYSCFG_PERISRAM_ASSISTWRITE_MARGIN_INC_DELAY_INC     (SYSCFG_SRAM_ASSIST_CTRL_PERI_WABLM_0 | SYSCFG_SRAM_ASSIST_CTRL_PERI_WABLM_1)
/**
  * @}
  */

/** @defgroup SYSCFG_PERISRAM_ASSISTREAD_MARGIN PeriSram AssistRead Margin
  * @{
  */
#define SYSCFG_PERISRAM_ASSISTREAD_MARGIN_NO                 0x0000000
#define SYSCFG_PERISRAM_ASSISTREAD_MARGIN_MIN                SYSCFG_SRAM_ASSIST_CTRL_PERI_RAWLM_0
#define SYSCFG_PERISRAM_ASSISTREAD_MARGIN_MEDIUM             SYSCFG_SRAM_ASSIST_CTRL_PERI_RAWLM_1 
#define SYSCFG_PERISRAM_ASSISTREAD_MARGIN_MAX                (SYSCFG_SRAM_ASSIST_CTRL_PERI_RAWLM_0 | SYSCFG_SRAM_ASSIST_CTRL_PERI_RAWLM_1)
/**
  * @}
  */

/** @defgroup SYSCFG_VDDKSRAM_ASSISTWRITE_MARGIN VddkSram AssistWrite Margin
  * @{
  */
#define SYSCFG_VDDKSRAM_ASSISTWRITE_MARGIN_MIN               0x0000000
#define SYSCFG_VDDKSRAM_ASSISTWRITE_MARGIN_INC               SYSCFG_SRAM_ASSIST_CTRL_VDDK_WABLM_0
#define SYSCFG_VDDKSRAM_ASSISTWRITE_MARGIN_MIN_DELAY_INC     SYSCFG_SRAM_ASSIST_CTRL_VDDK_WABLM_1 
#define SYSCFG_VDDKSRAM_ASSISTWRITE_MARGIN_INC_DELAY_INC     (SYSCFG_SRAM_ASSIST_CTRL_VDDK_WABLM_0 | SYSCFG_SRAM_ASSIST_CTRL_VDDK_WABLM_1)
/**
  * @}
  */

/** @defgroup SYSCFG_VDDKSRAM_ASSISTREAD_MARGIN VddkSram AssistRead Margin
  * @{
  */
#define SYSCFG_VDDKSRAM_ASSISTREAD_MARGIN_NO                 0x0000000
#define SYSCFG_VDDKSRAM_ASSISTREAD_MARGIN_MIN                SYSCFG_SRAM_ASSIST_CTRL_VDDK_RAWLM_0
#define SYSCFG_VDDKSRAM_ASSISTREAD_MARGIN_MEDIUM             SYSCFG_SRAM_ASSIST_CTRL_VDDK_RAWLM_1 
#define SYSCFG_VDDKSRAM_ASSISTREAD_MARGIN_MAX                (SYSCFG_SRAM_ASSIST_CTRL_VDDK_RAWLM_0 | SYSCFG_SRAM_ASSIST_CTRL_VDDK_RAWLM_1)
/**
  * @}
  */

/** @defgroup SYSCFG_MEDIASRAM_ASSISTWRITE_MARGIN MediaSram AssistWrite Margin
  * @{
  */
#define SYSCFG_MEDIASRAM_ASSISTWRITE_MARGIN_MIN               0x0000000
#define SYSCFG_MEDIASRAM_ASSISTWRITE_MARGIN_INC               SYSCFG_SRAM_ASSIST_CTRL_MEDIA_WABLM_0
#define SYSCFG_MEDIASRAM_ASSISTWRITE_MARGIN_MIN_DELAY_INC     SYSCFG_SRAM_ASSIST_CTRL_MEDIA_WABLM_1 
#define SYSCFG_MEDIASRAM_ASSISTWRITE_MARGIN_INC_DELAY_INC     (SYSCFG_SRAM_ASSIST_CTRL_MEDIA_WABLM_0 | SYSCFG_SRAM_ASSIST_CTRL_MEDIA_WABLM_1)
/**
  * @}
  */

/** @defgroup SYSCFG_MEDIASRAM_ASSISTREAD_MARGIN MediaSram AssistRead Margin
  * @{
  */
#define SYSCFG_MEDIASRAM_ASSISTREAD_MARGIN_NO                 0x0000000
#define SYSCFG_MEDIASRAM_ASSISTREAD_MARGIN_MIN                SYSCFG_SRAM_ASSIST_CTRL_MEDIA_RAWLM_0
#define SYSCFG_EMDIASRAM_ASSISTREAD_MARGIN_MEDIUM             SYSCFG_SRAM_ASSIST_CTRL_MEDIA_RAWLM_1 
#define SYSCFG_MEDIASRAM_ASSISTREAD_MARGIN_MAX                (SYSCFG_SRAM_ASSIST_CTRL_MEDIA_RAWLM_0 | SYSCFG_SRAM_ASSIST_CTRL_MEDIA_RAWLM_1)
/**
  * @}
  */

/** @defgroup SYSCFG_DC_FLAG DC Flag
  * @{
  */
#define SYSCFG_FLAG_DCFIFO_UNDERRUN           SYSCFG_DC_CSR_DC_FIFO_UNDERRUN
#define SYSCFG_FLAG_DCFIFO_LOW                SYSCFG_DC_CSR_DC_FIFO_LOW
/**
  * @}
  */

/** @defgroup SYSCFG_DC_FLAG DC Flag
  * @{
  */
#define SYSCFG_ERROR_IN_TCM                  SYSCFG_CPU_ERR_SR1_DMEL0_0
#define SYSCFG_ERROR_IN_DATA_CACHE           SYSCFG_CPU_ERR_SR1_DMEL0_1
#define SYSCFG_ERROR_IN_INST_CACHE           SYSCFG_CPU_ERR_SR1_DMEL0_2
#define SYSCFG_ERROR_NONE                    0x00000000

/**
  * @}
  */



/**
  * @}
  */

/* Exported macro ------------------------------------------------------------*/
/** @defgroup HAL_Exported_Macros HAL Exported Macros
  * @{
  */

/** @defgroup DBGMCU_Freeze_Unfreeze Freeze Unfreeze Peripherals in Debug mode
  * @brief   Freeze/Unfreeze Peripherals in Debug mode
  * Note: On devices PY32E4xx
  *       Debug registers DBGMCU_IDCODE and DBGMCU_CR are accessible only in
  *       debug mode (not accessible by the user software in normal mode).
  *       Refer to errata sheet of these devices for more details.
  * @{
  */

/**
  * @brief  LPTIM1 Peripherals Debug mode
  */
#if defined (DBG_APB_FZ1_DBG_LPTIM1_STOP)
#define __HAL_DBGMCU_FREEZE_LPTIM1()            SET_BIT(DBG->APB_FZ1, DBG_APB_FZ1_DBG_LPTIM1_STOP)
#define __HAL_DBGMCU_UNFREEZE_LPTIM1()          CLEAR_BIT(DBG->APB_FZ1, DBG_APB_FZ1_DBG_LPTIM1_STOP)
#endif

/**
  * @brief  LPTIM2 Peripherals Debug mode
  */
#if defined (DBG_APB_FZ1_DBG_LPTIM2_STOP)
#define __HAL_DBGMCU_FREEZE_LPTIM2()            SET_BIT(DBG->APB_FZ1, DBG_APB_FZ1_DBG_LPTIM2_STOP)
#define __HAL_DBGMCU_UNFREEZE_LPTIM2()          CLEAR_BIT(DBG->APB_FZ1, DBG_APB_FZ1_DBG_LPTIM2_STOP)
#endif


/**
  * @brief  I2C1 Peripherals Debug mode
  */
#if defined (DBG_APB_FZ1_DBG_I2C1_STOP)
#define __HAL_DBGMCU_FREEZE_I2C1()            SET_BIT(DBG->APB_FZ1, DBG_APB_FZ1_DBG_I2C1_STOP)
#define __HAL_DBGMCU_UNFREEZE_I2C1()          CLEAR_BIT(DBG->APB_FZ1, DBG_APB_FZ1_DBG_I2C1_STOP)
#endif

/**
  * @brief  I2C2 Peripherals Debug mode
  */
#if defined (DBG_APB_FZ1_DBG_I2C2_STOP)
#define __HAL_DBGMCU_FREEZE_I2C2()            SET_BIT(DBG->APB_FZ1, DBG_APB_FZ1_DBG_I2C2_STOP)
#define __HAL_DBGMCU_UNFREEZE_I2C2()          CLEAR_BIT(DBG->APB_FZ1, DBG_APB_FZ1_DBG_I2C2_STOP)
#endif

/**
  * @brief  I2C3 Peripherals Debug mode
  */
#if defined (DBG_APB_FZ1_DBG_I2C3_STOP)
#define __HAL_DBGMCU_FREEZE_I2C3()            SET_BIT(DBG->APB_FZ1, DBG_APB_FZ1_DBG_I2C3_STOP)
#define __HAL_DBGMCU_UNFREEZE_I2C3()          CLEAR_BIT(DBG->APB_FZ1, DBG_APB_FZ1_DBG_I2C3_STOP)
#endif

/**
  * @brief  I2C4 Peripherals Debug mode
  */
#if defined (DBG_APB_FZ1_DBG_I2C4_STOP)
#define __HAL_DBGMCU_FREEZE_I2C4()            SET_BIT(DBG->APB_FZ1, DBG_APB_FZ1_DBG_I2C4_STOP)
#define __HAL_DBGMCU_UNFREEZE_I2C4()          CLEAR_BIT(DBG->APB_FZ1, DBG_APB_FZ1_DBG_I2C4_STOP)
#endif

/**
  * @brief  RTC Peripherals Debug mode
  */
#if defined (DBG_APB_FZ1_DBG_RTC_STOP)
#define __HAL_DBGMCU_FREEZE_RTC()            SET_BIT(DBG->APB_FZ1, DBG_APB_FZ1_DBG_RTC_STOP)
#define __HAL_DBGMCU_UNFREEZE_RTC()          CLEAR_BIT(DBG->APB_FZ1, DBG_APB_FZ1_DBG_RTC_STOP)
#endif

/**
  * @brief  IWDG Peripherals Debug mode
  */
#if defined (DBG_APB_FZ1_DBG_IWDG_STOP)
#define __HAL_DBGMCU_FREEZE_IWDG()            SET_BIT(DBG->APB_FZ1, DBG_APB_FZ1_DBG_IWDG_STOP)
#define __HAL_DBGMCU_UNFREEZE_IWDG()          CLEAR_BIT(DBG->APB_FZ1, DBG_APB_FZ1_DBG_IWDG_STOP)
#endif

/**
  * @brief  TIM13 Peripherals Debug mode
  */
#if defined (DBG_APB_FZ2_DBG_TIM13_STOP)
#define __HAL_DBGMCU_FREEZE_TIM13()            SET_BIT(DBG->APB_FZ2, DBG_APB_FZ2_DBG_TIM13_STOP)
#define __HAL_DBGMCU_UNFREEZE_TIM13()          CLEAR_BIT(DBG->APB_FZ2, DBG_APB_FZ2_DBG_TIM13_STOP)
#endif

/**
  * @brief  TIM2 Peripherals Debug mode
  */
#if defined (DBG_APB_FZ2_DBG_TIM2_STOP)
#define __HAL_DBGMCU_FREEZE_TIM2()            SET_BIT(DBG->APB_FZ2, DBG_APB_FZ2_DBG_TIM2_STOP)
#define __HAL_DBGMCU_UNFREEZE_TIM2()          CLEAR_BIT(DBG->APB_FZ2, DBG_APB_FZ2_DBG_TIM2_STOP)
#endif

/**
  * @brief  TIM5 Peripherals Debug mode
  */
#if defined (DBG_APB_FZ2_DBG_TIM5_STOP)
#define __HAL_DBGMCU_FREEZE_TIM5()            SET_BIT(DBG->APB_FZ2, DBG_APB_FZ2_DBG_TIM5_STOP)
#define __HAL_DBGMCU_UNFREEZE_TIM5()          CLEAR_BIT(DBG->APB_FZ2, DBG_APB_FZ2_DBG_TIM5_STOP)
#endif

/**
  * @brief  TIM12 Peripherals Debug mode
  */
#if defined (DBG_APB_FZ2_DBG_TIM12_STOP)
#define __HAL_DBGMCU_FREEZE_TIM12()            SET_BIT(DBG->APB_FZ2, DBG_APB_FZ2_DBG_TIM12_STOP)
#define __HAL_DBGMCU_UNFREEZE_TIM12()          CLEAR_BIT(DBG->APB_FZ2, DBG_APB_FZ2_DBG_TIM12_STOP)
#endif

/**
  * @brief  CAN1 Peripherals Debug mode
  */
#if defined (DBG_APB_FZ2_DBG_CAN1_STOP)
#define __HAL_DBGMCU_FREEZE_CAN1()            SET_BIT(DBG->APB_FZ2, DBG_APB_FZ2_DBG_CAN1_STOP)
#define __HAL_DBGMCU_UNFREEZE_CAN1()          CLEAR_BIT(DBG->APB_FZ2, DBG_APB_FZ2_DBG_CAN1_STOP)
#endif

/**
  * @brief  CAN2 Peripherals Debug mode
  */
#if defined (DBG_APB_FZ2_DBG_CAN2_STOP)
#define __HAL_DBGMCU_FREEZE_CAN2()            SET_BIT(DBG->APB_FZ2, DBG_APB_FZ2_DBG_CAN2_STOP)
#define __HAL_DBGMCU_UNFREEZE_CAN2()          CLEAR_BIT(DBG->APB_FZ2, DBG_APB_FZ2_DBG_CAN2_STOP)
#endif

/**
  * @brief  TIM1 Peripherals Debug mode
  */
#if defined (DBG_APB_FZ3_DBG_TIM1_STOP)
#define __HAL_DBGMCU_FREEZE_TIM1()            SET_BIT(DBG->APB_FZ3, DBG_APB_FZ3_DBG_TIM1_STOP)
#define __HAL_DBGMCU_UNFREEZE_TIM1()          CLEAR_BIT(DBG->APB_FZ3, DBG_APB_FZ3_DBG_TIM1_STOP)
#endif

/**
  * @brief  TIM3 Peripherals Debug mode
  */
#if defined (DBG_APB_FZ3_DBG_TIM3_STOP)
#define __HAL_DBGMCU_FREEZE_TIM3()            SET_BIT(DBG->APB_FZ3, DBG_APB_FZ3_DBG_TIM3_STOP)
#define __HAL_DBGMCU_UNFREEZE_TIM3()          CLEAR_BIT(DBG->APB_FZ3, DBG_APB_FZ3_DBG_TIM3_STOP)
#endif

/**
  * @brief  TIM4 Peripherals Debug mode
  */
#if defined (DBG_APB_FZ3_DBG_TIM4_STOP)
#define __HAL_DBGMCU_FREEZE_TIM4()            SET_BIT(DBG->APB_FZ3, DBG_APB_FZ3_DBG_TIM4_STOP)
#define __HAL_DBGMCU_UNFREEZE_TIM4()          CLEAR_BIT(DBG->APB_FZ3, DBG_APB_FZ3_DBG_TIM4_STOP)
#endif

/**
  * @brief  TIM6 Peripherals Debug mode
  */
#if defined (DBG_APB_FZ3_DBG_TIM6_STOP)
#define __HAL_DBGMCU_FREEZE_TIM6()            SET_BIT(DBG->APB_FZ3, DBG_APB_FZ3_DBG_TIM6_STOP)
#define __HAL_DBGMCU_UNFREEZE_TIM6()          CLEAR_BIT(DBG->APB_FZ3, DBG_APB_FZ3_DBG_TIM6_STOP)
#endif

/**
  * @brief  TIM8 Peripherals Debug mode
  */
#if defined (DBG_APB_FZ3_DBG_TIM8_STOP)
#define __HAL_DBGMCU_FREEZE_TIM8()            SET_BIT(DBG->APB_FZ3, DBG_APB_FZ3_DBG_TIM8_STOP)
#define __HAL_DBGMCU_UNFREEZE_TIM8()          CLEAR_BIT(DBG->APB_FZ3, DBG_APB_FZ3_DBG_TIM8_STOP)
#endif

/**
  * @brief  TIM9 Peripherals Debug mode
  */
#if defined (DBG_APB_FZ3_DBG_TIM9_STOP)
#define __HAL_DBGMCU_FREEZE_TIM9()            SET_BIT(DBG->APB_FZ3, DBG_APB_FZ3_DBG_TIM9_STOP)
#define __HAL_DBGMCU_UNFREEZE_TIM9()          CLEAR_BIT(DBG->APB_FZ3, DBG_APB_FZ3_DBG_TIM9_STOP)
#endif

/**
  * @brief  TIM10 Peripherals Debug mode
  */
#if defined (DBG_APB_FZ3_DBG_TIM10_STOP)
#define __HAL_DBGMCU_FREEZE_TIM10()            SET_BIT(DBG->APB_FZ3, DBG_APB_FZ3_DBG_TIM10_STOP)
#define __HAL_DBGMCU_UNFREEZE_TIM10()          CLEAR_BIT(DBG->APB_FZ3, DBG_APB_FZ3_DBG_TIM10_STOP)
#endif

/**
  * @brief  TIM14 Peripherals Debug mode
  */
#if defined (DBG_APB_FZ3_DBG_TIM14_STOP)
#define __HAL_DBGMCU_FREEZE_TIM14()            SET_BIT(DBG->APB_FZ3, DBG_APB_FZ3_DBG_TIM14_STOP)
#define __HAL_DBGMCU_UNFREEZE_TIM14()          CLEAR_BIT(DBG->APB_FZ3, DBG_APB_FZ3_DBG_TIM14_STOP)
#endif

/**
  * @brief  WWDG Peripherals Debug mode
  */
#if defined (DBG_APB_FZ3_DBG_WWDG_STOP)
#define __HAL_DBGMCU_FREEZE_WWDG()            SET_BIT(DBG->APB_FZ3, DBG_APB_FZ3_DBG_WWDG_STOP)
#define __HAL_DBGMCU_UNFREEZE_WWDG()          CLEAR_BIT(DBG->APB_FZ3, DBG_APB_FZ3_DBG_WWDG_STOP)
#endif

/**
  * @brief  TIM7 Peripherals Debug mode
  */
#if defined (DBG_APB_FZ4_DBG_TIM7_STOP)
#define __HAL_DBGMCU_FREEZE_TIM7()            SET_BIT(DBG->APB_FZ4, DBG_APB_FZ4_DBG_TIM7_STOP)
#define __HAL_DBGMCU_UNFREEZE_TIM7()          CLEAR_BIT(DBG->APB_FZ4, DBG_APB_FZ4_DBG_TIM7_STOP)
#endif

/**
  * @brief  TIM11 Peripherals Debug mode
  */
#if defined (DBG_APB_FZ4_DBG_TIM11_STOP)
#define __HAL_DBGMCU_FREEZE_TIM11()            SET_BIT(DBG->APB_FZ4, DBG_APB_FZ4_DBG_TIM11_STOP)
#define __HAL_DBGMCU_UNFREEZE_TIM11()          CLEAR_BIT(DBG->APB_FZ4, DBG_APB_FZ4_DBG_TIM11_STOP)
#endif

/**
  * @}
  */

/** @defgroup SYSCFG_Exported_Macros SYSCFG Exported Macros
  * @{
  */

/**
  * @brief Enable the remapping of ETH_PTP_PPS.
  * @note  This bit is available only in connectivity line devices and is reserved otherwise.
  * @retval None
  */
#define __HAL_SYSCFG_ETH_PPS_REMAP_ENABLE()                SET_BIT(SYSCFG->CFGR1, SYSCFG_CFGR1_ETH_PPS_REMAP)

/**
  * @brief Disable the remapping of ETH_PTP_PPS.
  * @note  This bit is available only in connectivity line devices and is reserved otherwise.
  * @retval None
  */
#define __HAL_SYSCFG_ETH_PPS_REMAP_DISABLE()               CLEAR_BIT(SYSCFG->CFGR1, SYSCFG_CFGR1_ETH_PPS_REMAP)

/**
  * @brief The USB SOF for configuring CTC comes from USBFS.
  * @retval None
  */
#define __HAL_SYSCFG_CTC_SOF_FROM_USBFS()                 CLEAR_BIT(SYSCFG->CFGR1, SYSCFG_CFGR1_CTC_SOF_SEL)

/**
  * @brief The USB SOF for configuring CTC comes from USBHS.
  * @retval None
  */
#define __HAL_SYSCFG_CTC_SOF_FROM_USBHS()                 SET_BIT(SYSCFG->CFGR1, SYSCFG_CFGR1_CTC_SOF_SEL)


/** @brief  SYSCFG Break Cortex Lockup lock.
  *         Enable and lock the connection of output to TIM1/8 Break input.
  * @note   The selected configuration is locked and can be unlocked only by system reset.
  */
#define __HAL_SYSCFG_BREAK_LOCKUP_LOCK()     SET_BIT(SYSCFG->CFGR2, SYSCFG_CFGR2_CLL)

/** @brief  SYSCFG Break ECC lock.
  *         Enable and lock the connection of Flash ECC error connection to TIM1/8 Break input.
  * @note   The selected configuration is locked and can be unlocked only by system reset.
  */
#define __HAL_SYSCFG_BREAK_SRAMECC_LOCK()        SET_BIT(SYSCFG->CFGR2, SYSCFG_CFGR2_SEL)

/** @brief  SYSCFG Break PVD lock.
  *         Enable and lock the PVD connection to Timer1/8 Break input, as well as the PVDE and PLS[2:0] in the PWR_CR2 register.
  * @note   The selected configuration is locked and can be unlocked only by system reset.
  */
#define __HAL_SYSCFG_BREAK_PVD_LOCK()        SET_BIT(SYSCFG->CFGR2, SYSCFG_CFGR2_PVDL)

/** @brief  SYSCFG Break ECC lock.
  *         Enable and lock the connection of Flash ECC error connection to TIM1/8 Break input.
  * @note   The selected configuration is locked and can be unlocked only by system reset.
  */
#define __HAL_SYSCFG_BREAK_FLASHECC_LOCK()        SET_BIT(SYSCFG->CFGR2, SYSCFG_CFGR2_FEL)

/** @brief  SYSCFG Break ECC lock.
  *         Enable and lock the connection of Flash ECC error connection to TIM1/8 Break input.
  * @note   The selected configuration is locked and can be unlocked only by system reset.
  */
#define __HAL_SYSCFG_BREAK_CACHEECC_LOCK()        SET_BIT(SYSCFG->CFGR2, SYSCFG_CFGR2_CHEL)

/** @brief  SYSCFG Break ECC lock.
  *         Enable and lock the connection of Flash ECC error connection to TIM1/8 Break input.
  * @note   The selected configuration is locked and can be unlocked only by system reset.
  */
#define __HAL_SYSCFG_BREAK_TCMECC_LOCK()        SET_BIT(SYSCFG->CFGR2, SYSCFG_CFGR2_TCMEL)


/** @brief  Check SYSCFG flag is set or not.
  * @param  __FLAG__ specifies the flag to check.
  *          This parameter can be one of the following values:
  *            @arg @ref SYSCFG_FLAG_DCFIFO_UNDERRUN     DC FIFO UnderRun.
  *            @arg @ref SYSCFG_FLAG_DCFIFO_LOW          DC FIFO Low
  * @retval The new state of __FLAG__ (TRUE or FALSE).
  */
#define __HAL_SYSCFG_GET_FLAG(__FLAG__) (READ_BIT(SYSCFG->DC_CSR, (__FLAG__))==(__FLAG__))

/**
  * @}
  */

/**
  * @}
  */
/* Private macros ------------------------------------------------------------*/
/** @defgroup HAL_Private_Macros HAL Private Macros
  * @{
  */
#define IS_TICKFREQ(FREQ) (((FREQ) == HAL_TICK_FREQ_10HZ)  || \
                           ((FREQ) == HAL_TICK_FREQ_100HZ) || \
                           ((FREQ) == HAL_TICK_FREQ_1KHZ))
                           
/**
  * @}
  */

/* SYSCFG Private macros -----------------------------------------------------*/
/** @defgroup SYSCFG_Private_Macros SYSCFG Private Macros
  * @{
  */

/**
  * @}
  */

/* DBGMCU Private macros -----------------------------------------------------*/
/** @defgroup DBGMCU_Private_Macros DBGMCU Private Macros
  * @{
  */

/**
  * @}
  */

/* Exported functions --------------------------------------------------------*/
/** @addtogroup HAL_Exported_Functions
  * @{
  */
/** @addtogroup HAL_Exported_Functions_Group1
  * @{
  */
/* Initialization and de-initialization functions  ******************************/
HAL_StatusTypeDef HAL_Init(void);
HAL_StatusTypeDef HAL_DeInit(void);
void HAL_MspInit(void);
void HAL_MspDeInit(void);
HAL_StatusTypeDef HAL_InitTick(uint32_t TickPriority);
/**
  * @}
  */

/** @addtogroup HAL_Exported_Functions_Group2
  * @{
  */
/* Peripheral Control functions  ************************************************/
void HAL_IncTick(void);
void HAL_Delay(uint32_t Delay);
uint32_t HAL_GetTick(void);
uint32_t HAL_GetTickPrio(void);
HAL_StatusTypeDef HAL_SetTickFreq(uint32_t Freq);
uint32_t HAL_GetTickFreq(void);
void HAL_SuspendTick(void);
void HAL_ResumeTick(void);
uint32_t HAL_GetHalVersion(void);
uint32_t HAL_GetREVID(void);
uint32_t HAL_GetDEVID(void);
uint32_t HAL_GetUID(uint8_t WordNumber);
/**
  * @}
  */
  
/** @addtogroup HAL_Exported_Functions_Group3
  * @{
  */
void HAL_DBGMCU_EnableDBGSleepMode(void);
void HAL_DBGMCU_DisableDBGSleepMode(void);
void HAL_DBGMCU_EnableDBGStopMode(void);
void HAL_DBGMCU_DisableDBGStopMode(void);
void HAL_DBGMCU_EnableDBGStandbyMode(void);
void HAL_DBGMCU_DisableDBGStandbyMode(void);
/**
  * @}
  */
  
/** @addtogroup HAL_Exported_Functions_Group4
  * @{
  */
uint32_t HAL_SYSCFG_GetRemapMemory(void);

void HAL_SYSCFG_SetETHPhysicalInterface(uint32_t Interface);
uint32_t HAL_SYSCFG_GetETHPhysicalInterface(void);

void HAL_SYSCFG_SetQSPIMode(uint32_t Mode);
uint32_t HAL_SYSCFG_GetQSPIMode(void);

void HAL_SYSCFG_SetFSMCMux(uint32_t Mux);
uint32_t HAL_SYSCFG_GetFSMCMux(void);

void HAL_SYSCFG_EnableI2CAnalogFilter(uint32_t I2CAnalogFilter);
void HAL_SYSCFG_DisableI2CAnalogFilter(uint32_t I2CAnalogFilter);

void HAL_SYSCFG_SetI3CSlaveMode(uint32_t Mode);
uint32_t HAL_SYSCFG_GetI3CSlaveMode(void);
void HAL_SYSCFG_EnableI3CSlaveStaticAddress(void);
void HAL_SYSCFG_DisableI3CSlaveStaticAddress(void);

void HAL_SYSCFG_SetI3CSlaveMaxWrSpeed(uint32_t Speed);
uint32_t HAL_SYSCFG_GetI3CSlaveMaxWrSpeed(void);

void HAL_SYSCFG_SetI3CSlaveMaxRdSpeed(uint32_t Speed);
uint32_t HAL_SYSCFG_GetI3CSlaveMaxRdSpeed(void);

void HAL_SYSCFG_EnableI3CFilter(uint32_t I3CFilter);
void HAL_SYSCFG_DisableI3CFilter(uint32_t I3CFilter);

void HAL_SYSCFG_SetI3CSlaveSclFilterSource(uint32_t I3CFilter);
void HAL_SYSCFG_SetI3CSlaveSdaFilterSource(uint32_t I3CFilter);

void HAL_SYSCFG_SetI3CMasterSclFilterSource(uint32_t I3CFilter);
void HAL_SYSCFG_SetI3CMasterSdaFilterSource(uint32_t I3CFilter);

void HAL_SYSCFG_SetI3CSlaveStaticAddress(uint32_t Address);
uint32_t HAL_SYSCFG_GetI3CSlaveStaticAddress(void);

void HAL_SYSCFG_SetI3CSlaveClockDataTurnTime(uint32_t Time);
uint32_t HAL_SYSCFG_GetI3CSlaveClockDataTurnTime(void);

void HAL_SYSCFG_SetI3CSlaveDeviceCharacteristic(uint32_t Value);
uint32_t HAL_SYSCFG_GetI3CSlaveDeviceCharacteristic(void);

void HAL_SYSCFG_EnableI3CSlavetTestMode(void);
void HAL_SYSCFG_DisableI3CSlaveTestMode(void);

void HAL_SYSCFG_SetI3CSlaveActiveMode(uint32_t Mode);
uint32_t HAL_SYSCFG_GetI3CSlaveActiveMode(void);

void HAL_SYSCFG_SetI3CPendingInt(uint32_t PendingInterrput);
uint32_t HAL_SYSCFG_GetI3CPendingInt();

void HAL_SYSCFG_SetSMCAddrMask(uint32_t AddrMask);
uint32_t HAL_SYSCFG_GetSMCAddrMask(void);

void HAL_SYSCFG_SetSMCAddrMatch(uint32_t AddrMatch);
uint32_t HAL_SYSCFG_GetSMCAddrMatch(void);

void HAL_SYSCFG_EnableDSIDpiUpdate(void);
void HAL_SYSCFG_DisableDSIDpiUpdate(void);
void HAL_SYSCFG_EnableDSIForceRxMode(void);
void HAL_SYSCFG_DisableDSIForceRxMode(void);
void HAL_SYSCFG_EnableDSIForceTxStopMode(uint32_t TxLan);
void HAL_SYSCFG_DisableDSIForceTxStopMode(uint32_t TxLan);
void HAL_SYSCFG_DisableDSITurn(void);
void HAL_SYSCFG_EnableDSITurn(void);
void HAL_SYSCFG_EnableDSILvds(void);
void HAL_SYSCFG_DisableDSILvds(void);

void HAL_SYSCFG_EnableDMCPowerDown(void);
void HAL_SYSCFG_DisableDMCPowerDown(void);
void HAL_SYSCFG_EnableDMCClearSrDp(void);
void HAL_SYSCFG_DisableDMCClearSrDp(void);

void HAL_SYSCFG_EnableUSBHSSOFPadOut(void);
void HAL_SYSCFG_DisableUSBHSSOFPadOut(void);
void HAL_SYSCFG_SetUSBHSUtmiSuspendmSel(uint32_t Sel);
uint32_t HAL_SYSCFG_GetUSBHSUtmiSuspendmSel(void);
void HAL_SYSCFG_SetUSBHSUtmiSuspendmSoft(uint32_t Sel);
uint32_t HAL_SYSCFG_GetUSBHSUtmiSuspendmSoft(void);

void HAL_SYSCFG_SetDAOInterfaceConnection(uint32_t Connection);
uint32_t HAL_SYSCFG_GetDAOInterfaceConnection(void);
void HAL_SYSCFG_SetDAIInterfaceConnection(uint32_t Connection);
uint32_t HAL_SYSCFG_GetDAIInterfaceConnection(void);

void HAL_SYSCFG_EnableVrefbuf(void);
void HAL_SYSCFG_DisableVrefbuf(void);
void HAL_SYSCFG_SetVrefbuf(uint32_t Voltage);
uint32_t HAL_SYSCFG_GetVrefbuf(void);

void HAL_SYSCFG_EnableVrefint(void);
void HAL_SYSCFG_DisableVrefint(void);
void HAL_SYSCFG_EnableTS(void);
void HAL_SYSCFG_DisableTS(void);
void HAL_SYSCFG_EnablePFMCounter(void);
void HAL_SYSCFG_DisablePFMCounter(void);

void HAL_SYSCFG_EnableGPIONoiseFilter(GPIO_TypeDef *GPIOx,uint16_t GPIO_Pin);
void HAL_SYSCFG_DisableGPIONoiseFilter(GPIO_TypeDef *GPIOx,uint16_t GPIO_Pin);
void HAL_SYSCFG_EnableGPIOAnalogMode(GPIO_TypeDef *GPIOx,uint16_t GPIO_Pin);
void HAL_SYSCFG_DisableGPIOAnalogMode(GPIO_TypeDef *GPIOx,uint16_t GPIO_Pin);

void HAL_SYSCFG_SetSRAM5PswControl(uint32_t Control);
uint32_t HAL_SYSCFG_GetSRAM5PswControl(void);
void HAL_SYSCFG_SetSRAM5Mode(uint32_t Mode);
uint32_t HAL_SYSCFG_GetSRAM5Mode(void);

void HAL_SYSCFG_EnableCoreSRAMAssistWrite(void);
void HAL_SYSCFG_DisableCoreSRAMAssistWrite(void);
void HAL_SYSCFG_SetCoreSRAMAssistWrite(uint32_t Margin);
uint32_t HAL_SYSCFG_GetCoreSRAMAssistWrite(void);
void HAL_SYSCFG_EnableCoreSRAMAssistRead(void);
void HAL_SYSCFG_DisableCoreSRAMAssistRead(void);
void HAL_SYSCFG_SetCoreSRAMAssistRead(uint32_t Margin);
uint32_t HAL_SYSCFG_GetCoreSRAMAssistRead(void);
void HAL_SYSCFG_EnablePeriSRAMAssistWrite(void);
void HAL_SYSCFG_DisablePeriSRAMAssistWrite(void);
void HAL_SYSCFG_SetPeriSRAMAssistWrite(uint32_t Margin);
uint32_t HAL_SYSCFG_GetPeriSRAMAssistWrite(void);
void HAL_SYSCFG_EnablePeriSRAMAssistRead(void);
void HAL_SYSCFG_DisablePeriSRAMAssistRead(void);
void HAL_SYSCFG_SetPeriSRAMAssistRead(uint32_t Margin);
uint32_t HAL_SYSCFG_GetPeriSRAMAssistRead(void);
void HAL_SYSCFG_EnableVddkSRAMAssistWrite(void);
void HAL_SYSCFG_DisableVddkSRAMAssistWrite(void);
void HAL_SYSCFG_SetVddkSRAMAssistWrite(uint32_t Margin);
uint32_t HAL_SYSCFG_GetVddkSRAMAssistWrite(void);
void HAL_SYSCFG_EnableVddkSRAMAssistRead(void);
void HAL_SYSCFG_DisableVddkSRAMAssistRead(void);
void HAL_SYSCFG_SetVddkSRAMAssistRead(uint32_t Margin);
uint32_t HAL_SYSCFG_GetVddkSRAMAssistRead(void);
void HAL_SYSCFG_EnableMediaSRAMAssistWrite(void);
void HAL_SYSCFG_DisableMediaSRAMAssistWrite(void);
void HAL_SYSCFG_SetMediaSRAMAssistWrite(uint32_t Margin);
uint32_t HAL_SYSCFG_GetMediaSRAMAssistWrite(void);
void HAL_SYSCFG_EnableMediaSRAMAssistRead(void);
void HAL_SYSCFG_DisableMediaSRAMAssistRead(void);
void HAL_SYSCFG_SetMediaSRAMAssistRead(uint32_t Margin);
uint32_t HAL_SYSCFG_GetMediaSRAMAssistRead(void);


void HAL_SYSCFG_SetI3CSlavePIDL(uint32_t Pid);
uint32_t HAL_SYSCFG_GetI3CSlavePIDL(void);
void HAL_SYSCFG_SetI3CSlavePIDH(uint32_t Pid);
uint32_t HAL_SYSCFG_GetI3CSlavePIDH(void);

void HAL_SYSCFG_EnablePH2NrstNoiseFilter(void);
void HAL_SYSCFG_DisablePH2NrstNoiseFilter(void);
   
void HAL_SYSCFG_GetCpuError1(uint32_t *ErrorType, uint32_t *ErrorAddress);
void HAL_SYSCFG_GetCpuError2(uint32_t *ErrorType, uint32_t *ErrorAddress);
uint32_t HAL_SYSCFG_GetCpuError3(void);

/**
  * @}
  */

/**
  * @}
  */
/* Private types -------------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/
/** @defgroup HAL_Private_Constants HAL Private Constants
  * @{
  */
/**
  * @}
  */
/* Private macros ------------------------------------------------------------*/
/* Private functions ---------------------------------------------------------*/
/**
  * @}
  */

/**
  * @}
  */

#ifdef __cplusplus
}
#endif

#endif /* __PY32E4xx_HAL_H */

/************************ (C) COPYRIGHT Puya *****END OF FILE******************/
