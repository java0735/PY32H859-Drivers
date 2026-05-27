/**
  ******************************************************************************
  * @file    py32h859_hal_lvds.h
  * @author  MCU Application Team
  * @brief   Header file of LVDS HAL module.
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
#ifndef PY32H859_HAL_LVDS_H
#define PY32H859_HAL_LVDS_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "py32h859_hal_def.h"

/** @addtogroup PY32H859_HAL_Driver
  * @{
  */

/** @addtogroup LVDS LVDS
  * @brief LVDS HAL module driver
  * @{
  */

/* Exported types ------------------------------------------------------------*/
/** @defgroup LVDS_Exported_Types LVDS Exported Types
  * @{
  */
/**
  * @brief LVDS Init Structure definition
  */
typedef struct
{
  uint32_t DataMapping;               /*!< Data Mapping
                                                This parameter can be any value of @ref LVDS_Data_Mapping */

  uint32_t ColorCoding;               /*!< Color coding for DC interface
                                                This parameter can be any value of @ref LVDS_Color_Coding */
  
  uint32_t HSPolarity;                /*!< HSYNC pin polarity
                                                This parameter can be any value of @ref LVDS_HSYNC_Polarity         */

  uint32_t VSPolarity;                /*!< VSYNC pin polarity
                                                This parameter can be any value of @ref LVDS_VSYNC_Active_Polarity  */

  uint32_t DEPolarity;                /*!< Data Enable pin polarity
                                                This parameter can be any value of @ref LVDS_DATA_ENABLE_Polarity   */                                  

} LVDS_InitTypeDef;


/**
  * @brief LVDS PLL Clock structure definition
  */
typedef struct
{
  uint32_t PLLPREDIV;                 /*!< PLL Pre-division Factor
                                         This parameter must be a value between 1 and 31                    */

  uint32_t PLLFBDIV;                  /*!< PLL Feedback Division Factor
                                         This parameter must be a value between 1 and 255                   */

  uint32_t PLLMode;                   /*!< Select PLL Mode
                                         This parameter can be any value of @ref LVDS_PLL_Mode              */

  uint32_t PLLPOSTDIV;                /*!< PLL Post-division Factor
                                         This parameter must be a value between 1 and 31                    */

} LVDS_PLLInitTypeDef;

/**
  * @brief  HAL LVDS States Structure Definition
  */
typedef enum
{
  HAL_LVDS_STATE_RESET   = 0x00000000U,
  HAL_LVDS_STATE_READY   = 0x00000001U,
  HAL_LVDS_STATE_ERROR   = 0x00000002U,
  HAL_LVDS_STATE_BUSY    = 0x00000003U,
  HAL_LVDS_STATE_TIMEOUT = 0x00000004U

} HAL_LVDS_StateTypeDef;

/**
  * @brief  HAL LVDS handle structures definition
  */
typedef struct __LVDS_HandleTypeDef
{
  DPHY_TypeDef                *Instance;     /*!< Register base address       */
  LVDS_InitTypeDef            Init;         /*!< LVDS Init parameters        */
  HAL_LockTypeDef             Lock;         /*!< LVDS peripheral status      */
  __IO HAL_LVDS_StateTypeDef  State;        /*!< LVDS communication state    */
} LVDS_HandleTypeDef;
/**
  * @}
  */

/* Exported constants --------------------------------------------------------*/

/** @defgroup LVDS_Exported_Constants LVDS Exported Constants
  * @{
  */
/**
  * @defgroup LVDS_Data_Mapping LVDS Data Mapping
  * @{
  */
#define LVDS_DT_MAP_VESA          0x00000000U
#define LVDS_DT_MAP_JEIDA         DPHY_LVDSCR4_LVDSSW
/**
  * @}
  */

/**
  * @defgroup LVDS_Color_Coding LVDS Color Coding
  * @{
  */
#define LVDS_RGB666               0x00000000U
#define LVDS_RGB888               DPHY_LVDSCR4_DWS
/**
  * @}
  */

/**
  * @defgroup LVDS_HSYNC_Polarity LVDS HSYNC Signal Polarity
  * @{
  */
#define LVDS_HS_POLARITY_HIGH     0x00000000U
#define LVDS_HS_POLARITY_LOW      DPHY_LVDSCR4_HSYNCPOL
/**
  * @}
  */

/**
  * @defgroup LVDS_VSYNC_Active_Polarity LVDS VSYNC Active Signal Polarity
  * @{
  */
#define LVDS_VS_POLARITY_HIGH     0x00000000U
#define LVDS_VS_POLARITY_LOW      DPHY_LVDSCR4_VSYNCPOL
/**
  * @}
  */

/**
  * @defgroup LVDS_DATA_ENABLE_Polarity LVDS DE Signal Polarity
  * @{
  */
#define LVDS_DE_POLARITY_HIGH     0x00000000U
#define LVDS_DE_POLARITY_LOW      DPHY_LVDSCR4_DVPOL
/**
  * @}
  */

/** @defgroup LVDS_PLL_Mode LVDS PLL Mode
  * @{
  */
#define LVDS_PLL_MODE_POSTDIV_DISABLE          0U
#define LVDS_PLL_MODE_POSTDIV_ENABLE           1U
/**
  * @}
  */

/**
  * @}
  */

/* Exported macro ------------------------------------------------------------*/

/** @defgroup LVDS_Exported_Macros LVDS Exported Macros
  * @{
  */

/**
  * @brief Enables the LVDS host.
  * @param __HANDLE__ LVDS host.
  * @retval None.
  */
#define __HAL_LVDS_ENABLE(__HANDLE__) do {                \
                                              __IO uint32_t tmpreg = 0x00U;                 \
                                              SET_BIT((__HANDLE__)->Instance->CR, DPHY_LVDSCR1_DIGEN);      \
                                              tmpreg = READ_BIT((__HANDLE__)->Instance->CR, DPHY_LVDSCR1_DIGEN);  \
                                              UNUSED(tmpreg);                         \
                                         } while(0U)

/**
  * @brief Disables the LVDS host.
  * @param __HANDLE__ LVDS host.
  * @retval None.
  */
#define __HAL_LVDS_DISABLE(__HANDLE__) do {               \
                                                __IO uint32_t tmpreg = 0x00U;                 \
                                                CLEAR_BIT((__HANDLE__)->Instance->CR, DPHY_LVDSCR1_DIGEN);      \
                                                tmpreg = READ_BIT((__HANDLE__)->Instance->CR, DPHY_LVDSCR1_DIGEN);  \
                                                UNUSED(tmpreg);                         \
                                          } while(0U)

/**
  * @}
  */

/**********************************************************************************************/
/*                                  LVDS HAL Control / Init definitions                     */
/**********************************************************************************************/

/* Exported Variable -------------------------------*/


/* Exported functions --------------------------------------------------------*/
/** @addtogroup LVDS_Exported_Functions LVDS Exported Functions
  * @{
  */
/** @addtogroup LVDS_Group1 Initialization and Configuration functions
  *  @brief   Initialization and Configuration functions
  * @{
  */
HAL_StatusTypeDef HAL_LVDS_Init(LVDS_HandleTypeDef *hlvds, LVDS_PLLInitTypeDef *PLLInit);
HAL_StatusTypeDef HAL_LVDS_DeInit(LVDS_HandleTypeDef *hlvds);
void HAL_LVDS_MspInit(LVDS_HandleTypeDef *hlvds);
void HAL_LVDS_MspDeInit(LVDS_HandleTypeDef *hlvds);
/**
  * @}
  */

/** @addtogroup LVDS_Group2 Peripheral State and Errors functions
  *  @brief    Peripheral State and Errors functions
  * @{
  */
HAL_LVDS_StateTypeDef HAL_LVDS_GetState(const LVDS_HandleTypeDef *hlvds);
uint32_t HAL_LVDS_GetError(const LVDS_HandleTypeDef *hlvds);
/**
  * @}
  */

/**
  * @}
  */


/* Private macros ------------------------------------------------------------*/
/** @defgroup LVDS_Private_Macros LVDS Private Macros
  * @{
  */
#define IS_LVDS_PLL_PREDIV(__PREDIV__)               ((__PREDIV__) <= 31U)
#define IS_LVDS_PLL_POSTDIV(__POSTDIV__)             ((__POSTDIV__) <= 31U)
#define IS_LVDS_PLL_FBDIV(__FBDIV__)                 ((__FBDIV__) <= 255U)
#define IS_LVDS_PLL_MODE(__MODE__)                   (((__MODE__) == LVDS_PLL_MODE_POSTDIV_DISABLE) || \
                                                      ((__MODE__) == LVDS_PLL_MODE_POSTDIV_ENABLE))    
#define IS_LVDS_DATA_MAPPING(__DATAMAPPING__)        (((__DATAMAPPING__) == LVDS_DT_MAP_VESA) || \
                                                      ((__DATAMAPPING__) == LVDS_DT_MAP_JEIDA))   
#define IS_LVDS_COLOR_CODING(__COLORCODING__)        (((__COLORCODING__) == LVDS_RGB666) || \
                                                      ((__COLORCODING__) == LVDS_RGB888))                                                                                                      
#define IS_LVDS_VS_POLARITY(__POLARITY__)            (((__POLARITY__) == LVDS_VS_POLARITY_HIGH) || \
                                                      ((__POLARITY__) == LVDS_VS_POLARITY_LOW))
#define IS_LVDS_HS_POLARITY(__POLARITY__)            (((__POLARITY__) == LVDS_HS_POLARITY_HIGH) || \
                                                      ((__POLARITY__) == LVDS_HS_POLARITY_LOW))
#define IS_LVDS_DE_POLARITY(__POLARITY__)            (((__POLARITY__) == LVDS_DE_POLARITY_HIGH) || \
                                                      ((__POLARITY__) == LVDS_DE_POLARITY_LOW))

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

#endif /* PY32H859_HAL_LVDS_H */

/************************ (C) COPYRIGHT Puya *****END OF FILE******************/
