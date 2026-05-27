/**
  ******************************************************************************
  * @file    py32h859_hal_opipsram.h
  * @author  MCU Application Team
  * @brief   Header file of OPIPSRAM HAL module.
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
#ifndef __PY32H859_HAL_OPIPSRAM_H
#define __PY32H859_HAL_OPIPSRAM_H

#ifdef __cplusplus
 extern "C" {
#endif

#include "py32h859_hal_def.h"

/** @addtogroup PY32H859_HAL_Driver
  * @{
  */

/** @addtogroup OPIPSRAM
  * @{
  */

/* Exported types ------------------------------------------------------------*/
/** @defgroup OPIPSRAM_Exported_Types OPIPSRAM Exported Types
  * @{
  */

/**
  * @brief  OPIPSRAM Configuration Structure definition
  */
typedef struct
{
  uint32_t        CalibrationEnable;   /*!< Specifies the Calibration Enable  */

  uint32_t        CalibrationAddress;  /*!< Specifies the Calibratio Address. */

  uint32_t        TxDelayValue;        /*!< Specifies the TX Delay DLL */

  uint32_t        RxDelayValue;        /*!< Specifies the RX Delay DLL */

  uint32_t        WriteMode;           /*!< Specifies the Write mode.
                                         This parameter can be a value of @ref OPIPSRAM_WriteMode */
  uint32_t        ReadMode;            /*!< Specifies the Read mode.
                                         This parameter can be a value of @ref OPIPSRAM_ReadMode */
  uint32_t        WrapSize;            /*!< Specifies the Wrap Size.
                                         This parameter can be a value of @ref OPIPSRAM_WrapSize */
  uint32_t        RBXEnable;           /*!< Specifies the RBX Enable.
                                         This parameter can be a value of */
  uint32_t        ClockDiv;            /*!< Specifies the Clock Div.
                                         This parameter can be a value of @ref OPIPSRAM_ClockDiv */
  uint32_t        PrefetchEnable;      /*!< Specifies the Prefetch Enable. */

  uint32_t        PrefetchCount;       /*!< Specifies the Prefetch Count.
                                         This parameter can be a value of 16-127 */
  uint32_t        ReadLatency;         /*!< Specifies the Read Latency.
                                         This parameter can be a value of @ref OPIPSRAM_ReadLatency */
  uint32_t        WriteLatency;        /*!< Specifies the Write Latency
                                         This parameter can be a value of @ref OPIPSRAM_WriteLatency */

  uint32_t        PasrMode;            /*!< Specifies the Pasr Mode.
                                         This parameter can be a value of @ref OPIPSRAM_PasrMode */
  uint32_t        ChipSize;            /*!< Specifies the Chip Size.
                                         This parameter can be a value of @ref OPIPSRAM_ChipSize */
} OPIPSRAM_InitTypeDef;


/**
  * @brief  OPIPSRAM TIMING structure definition
  */
typedef struct
{
  uint32_t SetupTime;            
  uint32_t HoldTime;            
  uint32_t LowTime;               
  uint32_t BurstHighTime;         

} OPIPSRAM_TimingTypeDef;


/**
  * @brief HAL OPIPSRAM State structures definition
  */
typedef enum
{
  HAL_OPIPSRAM_STATE_RESET             = 0x00U,    /*!< Peripheral not initialized                            */
  HAL_OPIPSRAM_STATE_READY             = 0x01U,    /*!< Peripheral initialized and ready for use              */
  HAL_OPIPSRAM_STATE_ERROR             = 0x04U     /*!< Peripheral in error                                   */
}HAL_OPIPSRAM_StateTypeDef;


/**
  * @brief  OPIPSRAM Handle Structure definition
  */
typedef struct __OPIPSRAM_HandleTypeDef
{
  OPIPSRAM_TypeDef                *Instance;     

  OPIPSRAM_InitTypeDef            Init; 

  uint32_t                        Device_Addr;

  __IO HAL_OPIPSRAM_StateTypeDef  State;            /* OPIPSRAM communication state           */
  __IO uint32_t                   ErrorCode;        /* OPIPSRAM Error code                    */
  uint32_t                        Timeout;          /* Timeout for the QSPI memory access */

#if (USE_HAL_QSPI_REGISTER_CALLBACKS == 1)
  void (* ErrorCallback)        (struct __QSPI_HandleTypeDef *hqspi);
  void (* AbortCpltCallback)    (struct __QSPI_HandleTypeDef *hqspi);
  void (* TimeOutCallback)      (struct __QSPI_HandleTypeDef *hqspi);

  void (* MspInitCallback)      (struct __QSPI_HandleTypeDef *hqspi);
  void (* MspDeInitCallback)    (struct __QSPI_HandleTypeDef *hqspi);
#endif
  
} OPIPSRAM_HandleTypeDef;

/**
  * @}
  */



/* Exported constants --------------------------------------------------------*/
/** @defgroup OPIPSRAM_Exported_Constants OPIPSRAM Exported Constants
  * @{
  */

/** @defgroup OPIPSRAM_ErrorCode OPIPSRAM Error Code
  * @{
  */
#define HAL_OPIPSRAM_ERROR_NONE             0x00000000U /*!< No error                 */
#define HAL_OPIPSRAM_ERROR_TIMEOUT          0x00000001U /*!< Timeout error            */
#define HAL_OPIPSRAM_ERROR_INVALID_PARAM    0x00000008U /*!< Invalid parameters error */
#if (USE_HAL_OPIPSRAM_REGISTER_CALLBACKS == 1)
#define HAL_OPIPSRAM_ERROR_INVALID_CALLBACK 0x00000010U /*!< Invalid callback error   */
#endif
/**
  * @}
  */

/** @defgroup OPIPSRAM_WriteMode OPIPSRAM Write Mode
  * @{
  */
#define OPIPSRAM_WRITE_MEM_CMD_SYNC          (0x80 << OPIPSRAM_MCR_WMCMD_Pos)    /* Sync */
#define OPIPSRAM_WRITE_MEM_CMD_LINEAR        (0xA0 << OPIPSRAM_MCR_WMCMD_Pos)    /* If Linear， MR8 Not Work */
/**
  * @}
  */

/** @defgroup OPIPSRAM_ReadMode OPIPSRAM Read Mode
  * @{
  */
#define OPIPSRAM_READ_MEM_CMD_SYNC           (0x00 << OPIPSRAM_MCR_RMCMD_Pos)    /* Sync */
#define OPIPSRAM_READ_MEM_CMD_LINEAR         (0x20 << OPIPSRAM_MCR_RMCMD_Pos)    /* If Linear， MR8 Not Work */
/**
  * @}
  */

/** @defgroup OPIPSRAM_CMD OPIPSRAM CMD
  * @{
  */
#define OPIPSRAM_WRITE_REG_CMD               (0xC0 << OPIPSRAM_MCR_WRCMD_Pos)
#define OPIPSRAM_READ_REG_CMD                (0x40 << OPIPSRAM_MCR_RRCMD_Pos)
/**
  * @}
  */

/** @defgroup OPIPSRAM_REGCMD_RESET OPIPSRAM Reg Command Reset
  * @{
  */
#define OPIPSRAM_READ_REG_CMD_RESET          (0xFF << OPIPSRAM_MCR_RRCMD_Pos)
#define OPIPSRAM_WRITE_REG_CMD_RESET         (0xFF << OPIPSRAM_MCR_WRCMD_Pos)
/**
  * @}
  */

/** @defgroup OPIPSRAM_ULP_Mode OPIPSRAM ULP Mode
  * @{
  */
#define OPIPSRAM_ULP_MODE_HALF_SLEEP          (0xF0)
#define OPIPSRAM_ULP_MODE_DEEP_POWERDOWN      (0xC0)
/**
  * @}
  */


/** @defgroup OPIPSRAM_ClockDiv OPIPSRAM Clock Div
  * @{
  */
#define OPIPSRAM_CLK_DIV_1                   (0x00000000)
#define OPIPSRAM_CLK_DIV_2                   (OPIPSRAM_CKCFGR_CKDIV_0)
#define OPIPSRAM_CLK_DIV_3                   (OPIPSRAM_CKCFGR_CKDIV_1)
#define OPIPSRAM_CLK_DIV_4                   (OPIPSRAM_CKCFGR_CKDIV_0 | OPIPSRAM_CKCFGR_CKDIV_1)
/**
  * @}
  */

/** @defgroup OPIPSRAM_WrapSize OPIPSRAM Wrap Size
  * @{
  */
#define OPIPSRAM_WRAP_16_BYTES               (0x00000000)
#define OPIPSRAM_WRAP_32_BYTES               (                                      OPIPSRAM_MR8_BL_0)
#define OPIPSRAM_WRAP_64_BYTES               (                  OPIPSRAM_MR8_BL_1                    )
#define OPIPSRAM_WRAP_1024_BYTES             (                  OPIPSRAM_MR8_BL_1 | OPIPSRAM_MR8_BL_0)
#define OPIPSRAM_HYBRIDWRAP_16_BYTES         (OPIPSRAM_MR8_BT                                        )        
#define OPIPSRAM_HYBRIDWRAP_32_BYTES         (OPIPSRAM_MR8_BT                     | OPIPSRAM_MR8_BL_0)
#define OPIPSRAM_HYBRIDWRAP_64_BYTES         (OPIPSRAM_MR8_BT | OPIPSRAM_MR8_BL_1                    )        
#define OPIPSRAM_HYBRIDWRAP_1024_BYTES       (OPIPSRAM_MR8_BT | OPIPSRAM_MR8_BL_1 | OPIPSRAM_MR8_BL_0)
/**
  * @}
  */

/** @defgroup OPIPSRAM_ReadLatency OPIPSRAM Read Latency
  * @{
  */
#define OPIPSRAM_READ_LATENCY_3_VARIABLE     (0x00000000)                                                           /* 66MHz  */
#define OPIPSRAM_READ_LATENCY_4_VARIABLE     (OPIPSRAM_MR0_RLATENCY_0)                                              /* 109MHz */
#define OPIPSRAM_READ_LATENCY_5_VARIABLE     (OPIPSRAM_MR0_RLATENCY_1)                                              /* 133MHz */
#define OPIPSRAM_READ_LATENCY_6_VARIABLE     (OPIPSRAM_MR0_RLATENCY_1 | OPIPSRAM_MR0_RLATENCY_0)                    /* 166MHz */
#define OPIPSRAM_READ_LATENCY_7_VARIABLE     (OPIPSRAM_MR0_RLATENCY_2)                                              /* 200MHz */
#define OPIPSRAM_READ_LATENCY_6_FIXED        (0x00000000 | OPIPSRAM_MR0_LT)                                         /* 66MHz  */
#define OPIPSRAM_READ_LATENCY_8_FIXED        (OPIPSRAM_MR0_RLATENCY_0 | OPIPSRAM_MR0_LT)                            /* 109MHz */
#define OPIPSRAM_READ_LATENCY_10_FIXED       (OPIPSRAM_MR0_RLATENCY_1 | OPIPSRAM_MR0_LT)                            /* 133MHz */
#define OPIPSRAM_READ_LATENCY_12_FIXED       (OPIPSRAM_MR0_RLATENCY_1 | OPIPSRAM_MR0_RLATENCY_0 | OPIPSRAM_MR0_LT)  /* 166MHz */
#define OPIPSRAM_READ_LATENCY_14_FIXED       (OPIPSRAM_MR0_RLATENCY_2 | OPIPSRAM_MR0_LT)                            /* 200MHz */
/**
  * @}
  */

/** @defgroup OPIPSRAM_WriteLatency OPIPSRAM Write Latency
  * @{
  */
#define OPIPSRAM_WRITE_LATENCY_3             (0x00000000)                                            /* 66MHz  */
#define OPIPSRAM_WRITE_LATENCY_4             (OPIPSRAM_MR4_WLATENCY_2)                               /* 104MHz */
#define OPIPSRAM_WRITE_LATENCY_5             (OPIPSRAM_MR4_WLATENCY_1)                               /* 133MHz */
#define OPIPSRAM_WRITE_LATENCY_6             (OPIPSRAM_MR4_WLATENCY_2 | OPIPSRAM_MR4_WLATENCY_1)     /* 166MHz */
#define OPIPSRAM_WRITE_LATENCY_7             (OPIPSRAM_MR4_WLATENCY_0)                               /* 200MHz */
/**
  * @}
  */

/** @defgroup OPIPSRAM_PasrMode OPIPSRAM Pasr Mode
  * @{
  */
#define OPIPSRAM_PASR_FULL_ARRAY             (0x00000000)
#define OPIPSRAM_PASR_BOTTOM_1_2_ARRAY       (OPIPSRAM_MR4_PASR_0)
#define OPIPSRAM_PASR_BOTTOM_1_4_ARRAY       (OPIPSRAM_MR4_PASR_1)
#define OPIPSRAM_PASR_BOTTOM_1_8_ARRAY       (OPIPSRAM_MR4_PASR_1 | OPIPSRAM_MR4_PASR_0)
#define OPIPSRAM_PASR_NONE                   (OPIPSRAM_MR4_PASR_2)
#define OPIPSRAM_PASR_TOP_1_2_ARRAY          (OPIPSRAM_MR4_PASR_2 | OPIPSRAM_MR4_PASR_0)
#define OPIPSRAM_PASR_TOP_1_4_ARRAY          (OPIPSRAM_MR4_PASR_2 | OPIPSRAM_MR4_PASR_1)
#define OPIPSRAM_PASR_TOP_1_8_ARRAY          (OPIPSRAM_MR4_PASR_2 | OPIPSRAM_MR4_PASR_1 | OPIPSRAM_MR4_PASR_0)
/**
  * @}
  */

/** @defgroup OPIPSRAM_ChipSize OPIPSRAM Chip Size
  * @{
  */
#define OPIPSRAM_CHIP_SIZE_8M                (0x00000000)
#define OPIPSRAM_CHIP_SIZE_16M               (OPIPSRAM_CCFGR_CSIZE_0)
#define OPIPSRAM_CHIP_SIZE_32M               (OPIPSRAM_CCFGR_CSIZE_1)
#define OPIPSRAM_CHIP_SIZE_64M               (OPIPSRAM_CCFGR_CSIZE_1 | OPIPSRAM_CCFGR_CSIZE_0)
/**
  * @}
  */

/** @defgroup OPIPSRAM_Flags OPIPSRAM Flags
  * @{
  */
#define OPIPSRAM_FLAG_TO                     OPIPSRAM_TIMEOUT_TOF        /*!< TOF      */
/**
  * @}
  */

/** @defgroup OPIPSRAM_Interrupts OPIPSRAM Interrupts
  * @{
  */
#define OPIPSRAM_IT_TO                       OPIPSRAM_TIMEOUT_TOIE       /*!< Interrupt on the timeout flag           */
/**
  * @}
  */

/**
  * @}
  */

/* Exported macros -----------------------------------------------------------*/
/** @defgroup OPIPSRAM_Exported_Macros OPIPSRAM Exported Macros
  * @{
  */

/** @brief  Enable the specified OPIPSRAM interrupt.
  * @param  __HANDLE__ specifies the OPIPSRAM Handle.
  * @param  __INTERRUPT__ specifies the OPIPSRAM interrupt source to enable.
  *          This parameter can be one of the following values:
  *            @arg OPIPSRAM_IT_TO: OPIPSRAM Timeout interrupt
  * @retval None
  */
#define __HAL_OPIPSRAM_ENABLE_IT(__HANDLE__, __INTERRUPT__)     SET_BIT((__HANDLE__)->Instance->TIMEOUT, (__INTERRUPT__))


/** @brief  Disable the specified OPIPSRAM interrupt.
  * @param  __HANDLE__ specifies the OPIPSRAM Handle.
  * @param  __INTERRUPT__ specifies the OPIPSRAM' interrupt source to disable.
  *          This parameter can be one of the following values:
  *            @arg OPIPSRAM_IT_TO: OPIPSRAM' Timeout interrupt
  * @retval None
  */
#define __HAL_OPIPSRAM_DISABLE_IT(__HANDLE__, __INTERRUPT__)    CLEAR_BIT((__HANDLE__)->Instance->TIMEOUT, (__INTERRUPT__))

/** @brief  Check whether the specified OPIPSRAM' interrupt source is enabled or not.
  * @param  __HANDLE__ specifies the OPIPSRAM' Handle.
  * @param  __INTERRUPT__ specifies the OPIPSRAM' interrupt source to check.
  *          This parameter can be one of the following values:
  *            @arg OPIPSRAM_IT_TO: OPIPSRAM' Timeout interrupt
  * @retval The new state of __INTERRUPT__ (TRUE or FALSE).
  */
#define __HAL_OPIPSRAM_GET_IT_SOURCE(__HANDLE__, __INTERRUPT__) (READ_BIT((__HANDLE__)->Instance->TIMEOUT, (__INTERRUPT__))\
                                                             == (__INTERRUPT__))

/**
  * @brief  Check whether the selected OPIPSRAM flag is set or not.
  * @param  __HANDLE__ specifies the OPIPSRAM' Handle.
  * @param  __FLAG__ specifies the OPIPSRAM' flag to check.
  *          This parameter can be one of the following values:
  *            @arg OPIPSRAM_FLAG_TO:   OPIPSRAM' Timeout flag
  * @retval None
  */
#define __HAL_OPIPSRAM_GET_FLAG(__HANDLE__, __FLAG__)           ((READ_BIT((__HANDLE__)->Instance->TIMEOUT, (__FLAG__)) \
                                                              != 0U) ? SET : RESET)

/** @brief  Clears the specified OPIPSRAM's flag status.
  * @param  __HANDLE__ specifies the OPIPSRAM' Handle.
  * @param  __FLAG__ specifies the OPIPSRAM' clear register flag that needs to be set
  *          This parameter can be one of the following values:
  *            @arg OPIPSRAM_FLAG_TO:   OPIPSRAM' Timeout flag
  * @retval None
  */
#define __HAL_OPIPSRAM_CLEAR_FLAG(__HANDLE__, __FLAG__)         SET_BIT((__HANDLE__)->Instance->TIMEOUT, ((__FLAG__)<<1))
/**
  * @}
  */

/* Exported functions --------------------------------------------------------*/
/** @addtogroup OPIPSRAM_Exported_Functions
  * @{
  */

/** @addtogroup OPIPSRAM_Exported_Functions_Group1 Initialization and de-initialization functions
  * @{
  */
/* Initialization/de-initialization functions  ********************************/
HAL_StatusTypeDef     HAL_OPIPSRAM_Init                 (OPIPSRAM_HandleTypeDef* hopipsram, OPIPSRAM_TimingTypeDef *Timing);
void                  HAL_OPIPSRAM_MspInit              (OPIPSRAM_HandleTypeDef *hopipsram);
HAL_StatusTypeDef     HAL_OPIPSRAM_DeInit               (OPIPSRAM_HandleTypeDef *hopipsram);
void                  HAL_OPIPSRAM_MspDeInit            (OPIPSRAM_HandleTypeDef *hopipsram);

/**
  * @}
  */

/* IO operation functions *****************************************************/
/** @addtogroup OPIPSRAM_Exported_Functions_Group2
  * @{
  */
uint8_t           HAL_OPIPSRAM_VendorID(OPIPSRAM_HandleTypeDef* hopipsram);
HAL_StatusTypeDef HAL_OPIPSRAM_EnterHalfSleep(OPIPSRAM_HandleTypeDef* hopipsram);
HAL_StatusTypeDef HAL_OPIPSRAM_ExitHalfSleep(OPIPSRAM_HandleTypeDef* hopipsram);

HAL_StatusTypeDef HAL_OPIPSRAM_EnterDeepPowerDown(OPIPSRAM_HandleTypeDef* hopipsram);
HAL_StatusTypeDef HAL_OPIPSRAM_ExitDeepPowerDown(OPIPSRAM_HandleTypeDef* hopipsram);

void              HAL_OSIPSRAM_IRQHandler(OPIPSRAM_HandleTypeDef *hopipsram);

void              HAL_OPIPSRAM_TimeOutCallback(OPIPSRAM_HandleTypeDef *hopipsram);

#if defined (USE_HAL_OPIPSRAM_REGISTER_CALLBACKS) && (USE_HAL_OPIPSRAM_REGISTER_CALLBACKS == 1U)
/* OPIPSRAM callback registering/unregistering */
HAL_StatusTypeDef     HAL_OPIPSRAM_RegisterCallback(OPIPSRAM_HandleTypeDef *hopipsram, HAL_OPIPSRAM_CallbackIDTypeDef CallbackID,
                                                pOPIPSRAM_CallbackTypeDef pCallback);
HAL_StatusTypeDef     HAL_OPIPSRAM_UnRegisterCallback(OPIPSRAM_HandleTypeDef *hopipsram, HAL_OPIPSRAM_CallbackIDTypeDef CallbackID);
#endif /* (USE_HAL_OPIPSRAM_REGISTER_CALLBACKS) && (USE_HAL_OPIPSRAM_REGISTER_CALLBACKS == 1U) */
/**
  * @}
  */
/**
  * @}
  */

/* Private macros ------------------------------------------------------------*/
/** @defgroup OPIPSRAM_Private_Macros OPIPSRAM Private Macros
  * @{
  */
#define IS_OPIPSRAM_CLOCK_DIV(PRESCALER) (((PRESCALER) == OPIPSRAM_CLK_DIV_1) || \
                                          ((PRESCALER) == OPIPSRAM_CLK_DIV_2) || \
                                          ((PRESCALER) == OPIPSRAM_CLK_DIV_3) || \
                                          ((PRESCALER) == OPIPSRAM_CLK_DIV_4))

#define IS_OPIPSRAM_WRITE_MODE(MODE)     (((MODE) == OPIPSRAM_WRITE_MEM_CMD_SYNC) || \
                                          ((MODE) == OPIPSRAM_WRITE_MEM_CMD_LINEAR))

#define IS_OPIPSRAM_READ_MODE(MODE)      (((MODE) == OPIPSRAM_READ_MEM_CMD_SYNC) || \
                                          ((MODE) == OPIPSRAM_READ_MEM_CMD_LINEAR))

#define IS_OPIPSRAM_WRAP_SIZE(SIZE)      (((SIZE) == OPIPSRAM_WRAP_16_BYTES) || \
                                          ((SIZE) == OPIPSRAM_WRAP_32_BYTES) || \
                                          ((SIZE) == OPIPSRAM_WRAP_64_BYTES) || \
                                          ((SIZE) == OPIPSRAM_WRAP_1024_BYTES) || \
                                          ((SIZE) == OPIPSRAM_HYBRIDWRAP_16_BYTES) || \
                                          ((SIZE) == OPIPSRAM_HYBRIDWRAP_32_BYTES) || \
                                          ((SIZE) == OPIPSRAM_HYBRIDWRAP_64_BYTES) || \
                                          ((SIZE) == OPIPSRAM_HYBRIDWRAP_1024_BYTES))

#define IS_OPIPSRAM_CHIP_SIZE(SIZE)      (((SIZE) == OPIPSRAM_CHIP_SIZE_8M) || \
                                          ((SIZE) == OPIPSRAM_CHIP_SIZE_16M) || \
                                          ((SIZE) == OPIPSRAM_CHIP_SIZE_32M) || \
                                          ((SIZE) == OPIPSRAM_CHIP_SIZE_64M))

#define IS_OPIPSRAM_READ_LATENCY(LATENCY) (((LATENCY) == OPIPSRAM_READ_LATENCY_3_VARIABLE) || \
                                           ((LATENCY) == OPIPSRAM_READ_LATENCY_4_VARIABLE) || \
                                           ((LATENCY) == OPIPSRAM_READ_LATENCY_5_VARIABLE) || \
                                           ((LATENCY) == OPIPSRAM_READ_LATENCY_6_VARIABLE) || \
                                           ((LATENCY) == OPIPSRAM_READ_LATENCY_7_VARIABLE) || \
                                           ((LATENCY) == OPIPSRAM_READ_LATENCY_6_FIXED) || \
                                           ((LATENCY) == OPIPSRAM_READ_LATENCY_8_FIXED) || \
                                           ((LATENCY) == OPIPSRAM_READ_LATENCY_10_FIXED) || \
                                           ((LATENCY) == OPIPSRAM_READ_LATENCY_12_FIXED) || \
                                           ((LATENCY) == OPIPSRAM_READ_LATENCY_14_FIXED))

#define IS_OPIPSRAM_WRITE_LATENCY(LATENCY) (((LATENCY) == OPIPSRAM_WRITE_LATENCY_3) || \
                                            ((LATENCY) == OPIPSRAM_WRITE_LATENCY_4) || \
                                            ((LATENCY) == OPIPSRAM_WRITE_LATENCY_5) || \
                                            ((LATENCY) == OPIPSRAM_WRITE_LATENCY_6) || \
                                            ((LATENCY) == OPIPSRAM_WRITE_LATENCY_7))

/**
  * @}
  */

/* Private functions ---------------------------------------------------------*/
/** @defgroup OPIPSRAM_Private_Functions OPIPSRAM Private Functions
  * @{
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

#endif /* PY32H859_HAL_OPIPSRAM_H */
