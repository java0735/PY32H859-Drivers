/**
  ******************************************************************************
  * @file    py32h859_hal_lvds.c
  * @author  MCD Application Team
  * @brief   LVDS HAL module driver
  *          This file provides firmware functions to manage the following
  *          functionalities of the Digital Camera Interface (lvds) peripheral:
  *           + Initialization and de-initialization functions
  *           + IO operation functions
  *           + Peripheral Control functions
  *           + Peripheral State and Error functions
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
  @verbatim
  ==============================================================================
                        ##### How to use this driver #####
  ==============================================================================
  [..]
    The LVDS HAL driver can be used as follows:

    (#) Declare a LVDS_HandleTypeDef handle structure, for example: DSI_HandleTypeDef  hlvds;

    (#) Initialize the LVDS low level resources by implementing the HAL_DSI_MspInit() API:
        (##) Enable the DSI interface clock

  (#) Declare the LVDS_PLLInitTypeDef handle structure, for example LVDS_PLLInitTypeDef PLLInit;

  (#) Initialize the LVDS Host Peripheral and LVDS PHY, with the required PHY PLL parameters, input data
      mapping and the lvds configuration respectively by calling HAL_LVDS_Init() API which calls
      HAL_LVDS_MspInit().

    *** Configuration ***
    =========================
    [..]
    (#) To control LVDS state you can use the following function: HAL_LVDS_GetState().

  @endverbatim
  *
  */

/* Includes ------------------------------------------------------------------*/
#include "py32h8xx_hal.h"

/** @addtogroup PY32H859_HAL_Driver
  * @{
  */

#ifdef HAL_LVDS_MODULE_ENABLED

/** @addtogroup LVDS
  * @{
  */

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
/* Private functions ---------------------------------------------------------*/
/* Exported functions --------------------------------------------------------*/

/** @defgroup LVDS_Exported_Functions LVDS Exported Functions
  * @{
  */

/** @defgroup LVDS_Group1 Initialization and Configuration functions
  *  @brief   Initialization and Configuration functions
  *
@verbatim
 ===============================================================================
                ##### Initialization and Configuration functions #####
 ===============================================================================
    [..]  This section provides functions allowing to:
      (+) Initialize and configure the LVDS
      (+) De-initialize the LVDS

@endverbatim
  * @{
  */

/**
  * @brief  Initializes the LVDS according to the specified
  *         parameters in the LVDS_InitTypeDef and create the associated handle.
  * @param  hlvds  pointer to a LVDS_HandleTypeDef structure that contains
  *               the configuration information for the LVDS.
  * @param  PLLInit  pointer to a LVDS_PLLInitTypeDef structure that contains
  *                  the PLL Clock structure definition for the LVDS.
  * @retval HAL status
 */
HAL_StatusTypeDef HAL_LVDS_Init(LVDS_HandleTypeDef *hlvds, LVDS_PLLInitTypeDef *PLLInit)
{
  /* Check the LVDS handle allocation */
  if (hlvds == NULL)
  {
    return HAL_ERROR;
  }

  /* Check function parameters */
  assert_param(IS_LVDS_PLL_PREDIV(PLLInit->PLLPREDIV));
  assert_param(IS_LVDS_PLL_FBDIV(PLLInit->PLLFBDIV));
  assert_param(IS_LVDS_PLL_POSTDIV(PLLInit->PLLPOSTDIV));
  assert_param(IS_LVDS_PLL_MODE(PLLInit->PLLMode));
  assert_param(IS_LVDS_DATA_MAPPING(hlvds->Init.DataMapping));                                             
  assert_param(IS_LVDS_COLOR_CODING(hlvds->Init.ColorCoding));                                              
  assert_param(IS_LVDS_VS_POLARITY(hlvds->Init.VSPolarity));                                          
  assert_param(IS_LVDS_HS_POLARITY(hlvds->Init.HSPolarity));
  assert_param(IS_LVDS_DE_POLARITY(hlvds->Init.DEPolarity));     

  /* Initialize the low level hardware */
  if (hlvds->State == HAL_LVDS_STATE_RESET)
  {
    HAL_LVDS_MspInit(hlvds);
  }

  /* Change LVDS peripheral state */
  hlvds->State = HAL_LVDS_STATE_BUSY;

  /*********************** Perform Powering up Sequence of D-PHY ********************/
  /* Access to the DPHY register requires enabling configuration in the DSI register */
  /* Enabel DSI clk */
  SET_BIT(RCC->AHBENR, RCC_AHBENR_DSIEN);

  /* D-PHY digital enable */
  DSI->PCTLR &= ~(DSI_PCTLR_PWEN | DSI_PCTLR_DEN);
  DSI->PCTLR |= (DSI_PCTLR_PWEN | DSI_PCTLR_DEN);

  /* D-PHY pll mode select lvds mode */
  // CLEAR_BIT(hlvds->Instance->PLLCFGR3, DPHY_PLLCFGR3_PLLMODESEL);

  /**************** Turn on the Reference Bias and enable the DPHY PLL ****************/
  /* Note：Reserved bits must retain default values. */
  /* PLL Mode Postdiv Enable : PLL Output Frequency = REF*FBDIV / (PREDIV*POSTDIV*2)
     PLL Mode Postdiv Disable : PLL Output Frequency = REF*FBDIV / PREDIV  */

  /* Set the PLL pre-division factors */
  MODIFY_REG(hlvds->Instance->PLLCFGR0, DPHY_PLLCFGR0_PREDIV, PLLInit->PLLPREDIV << DPHY_PLLCFGR0_PREDIV_Pos);

  /* Check if the MSB of FBDIV needs to be set. */
  if( PLLInit->PLLFBDIV > 0xFF)
  {
    SET_BIT(hlvds->Instance->PLLCFGR0, DPHY_PLLCFGR0_FBDIV);
  }
  else
  {
    CLEAR_BIT(hlvds->Instance->PLLCFGR0, DPHY_PLLCFGR0_FBDIV);
  }

  /* Set the PLL feedback division factors */
  MODIFY_REG(hlvds->Instance->PLLCFGR1, DPHY_PLLCFGR1_FBDIV, PLLInit->PLLFBDIV << DPHY_PLLCFGR1_FBDIV_Pos);

  /* Set the PLL post-division factors */
  if(PLLInit->PLLMode == LVDS_PLL_MODE_POSTDIV_ENABLE)
  {
    SET_BIT(hlvds->Instance->PLLCFGR2, DPHY_PLLCFGR2_POSTDIVEN);
    MODIFY_REG(hlvds->Instance->PLLCFGR3, DPHY_PLLCFGR3_POSTDIV, PLLInit->PLLPOSTDIV << DPHY_PLLCFGR3_POSTDIV_Pos);
  }
  else
  {
    CLEAR_BIT(hlvds->Instance->PLLCFGR2, DPHY_PLLCFGR2_POSTDIVEN);
  } 

  /* Reset analog module */
  SET_BIT(hlvds->Instance->ANACR1, DPHY_ANACR1_SYNCRST);
  
  /* Enable the DPHY PLL and LDO */
  CLEAR_BIT(hlvds->Instance->ANACR1, DPHY_ANACR1_PLLPD | DPHY_ANACR1_LDOPD); 

  /* Enable powerwork, bandgap power on, Enable all lanes */
  hlvds->Instance->ANACR0 = DPHY_ANACR0_APWREN | DPHY_ANACR0_CKEN | DPHY_ANACR0_DL0EN |\
                            DPHY_ANACR0_DL1EN | DPHY_ANACR0_DL2EN |DPHY_ANACR0_DL3EN;

  /* Relese analog module Reset */
  CLEAR_BIT(hlvds->Instance->ANACR1, DPHY_ANACR1_SYNCRST);

  /* Wait a period after analog has been reset  */
  HAL_Delay(1);

  /* Reset digital module */
  CLEAR_BIT(hlvds->Instance->DIGCR0, DPHY_DIGCR0_DIGRST);

  /* Wait a period after digital has been reset  */
  HAL_Delay(1);

  /* Relese Reset digital module */
  SET_BIT(hlvds->Instance->DIGCR0, DPHY_DIGCR0_DIGRST);

  /* Release lvds digital logic internal reset, MSB mode select */
  hlvds->Instance->LVDSCR0 |= (DPHY_LVDSCR0_DIGRST | DPHY_LVDSCR0_MSBSEL);

  /* Enable lvds digital logic */
  hlvds->Instance->LVDSCR1 |= DPHY_LVDSCR1_DIGEN;
 
  /* D-PHY enable lvds mode */
  MODIFY_REG(hlvds->Instance->LVDSCR2, DPHY_LVDSCR2_MODE, 0x2);

  /* All lanes select lvds mode */
  hlvds->Instance->LVDSCR3 = DPHY_LVDSCR3_CKEN | DPHY_LVDSCR3_DL3EN | DPHY_LVDSCR3_DL2EN |\
                             DPHY_LVDSCR3_DL1EN | DPHY_LVDSCR3_DL0EN;

  /* Set lvds Configuration */                           
  hlvds->Instance->LVDSCR4 = hlvds->Init.DataMapping | hlvds->Init.ColorCoding | hlvds->Init.HSPolarity |\
                             hlvds->Init.VSPolarity | hlvds->Init.DEPolarity;
  
  /* Initialize the LVDS state*/
  hlvds->State = HAL_LVDS_STATE_READY;

  return HAL_OK;
}

/**
  * @brief  De-initializes the LVDS peripheral registers to their default reset
  *         values.
  * @param  hlvds  pointer to a LVDS_HandleTypeDef structure that contains
  *               the configuration information for the LVDS.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_LVDS_DeInit(LVDS_HandleTypeDef *hlvds)
{
 /* Check the LVDS handle allocation */
  if (hlvds == NULL)
  {
    return HAL_ERROR;
  }

  /* Change LVDS peripheral state */
  hlvds->State = HAL_LVDS_STATE_BUSY;

  /* Disable lvds digital logic */
  hlvds->Instance->LVDSCR1 &= ~DPHY_LVDSCR1_DIGEN;

  /* Disable powerwork, analog power bypass, disable all lanes */
  DPHY->ANACR0 = DPHY_ANACR0_BGPD | DPHY_ANACR0_APWRBYP;

  /* Disable the D-PHY PLL and LDO */
  CLEAR_BIT(DPHY->ANACR1, DPHY_ANACR1_SYNCRST); 
  SET_BIT(DPHY->ANACR1, DPHY_ANACR1_PLLPD | DPHY_ANACR1_LDOPD);  

  /* D-PHY digital and power disable */
  DSI->PCTLR &= ~(DSI_PCTLR_DEN | DSI_PCTLR_PWEN);

  /* DSI clk disable */
  RCC->AHBENR &= ~RCC_AHBENR_DSIEN;

  /* DeInit the low level hardware */
  HAL_LVDS_MspDeInit(hlvds);

  /* Initialize the LVDS state*/
  hlvds->State = HAL_LVDS_STATE_RESET;

  /* Release Lock */
  __HAL_UNLOCK(hlvds);

  return HAL_OK;
}

/**
  * @brief  Initializes the LVDS MSP.
  * @param  hlvds  pointer to a LVDS_HandleTypeDef structure that contains
  *               the configuration information for the LVDS.
  * @retval None
  */
__weak void HAL_LVDS_MspInit(LVDS_HandleTypeDef *hlvds)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hlvds);
  /* NOTE : This function Should not be modified, when the callback is needed,
            the HAL_LVDS_MspInit could be implemented in the user file
   */
}

/**
  * @brief  De-initializes the LVDS MSP.
  * @param  hlvds  pointer to a LVDS_HandleTypeDef structure that contains
  *               the configuration information for the LVDS.
  * @retval None
  */
__weak void HAL_LVDS_MspDeInit(LVDS_HandleTypeDef *hlvds)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hlvds);

  /* NOTE : This function Should not be modified, when the callback is needed,
            the HAL_LVDS_MspDeInit could be implemented in the user file
   */
}

/**
  * @}
  */

/** @defgroup LVDS_Group2 Peripheral State and Errors functions
  *  @brief    Peripheral State and Errors functions
  *
@verbatim
 ===============================================================================
                  ##### Peripheral State and Errors functions #####
 ===============================================================================
    [..]
    This subsection provides functions allowing to
      (+) Check the LVDS state.

@endverbatim
  * @{
  */

/**
  * @brief  Return the LVDS state
  * @param  hlvds  pointer to a LVDS_HandleTypeDef structure that contains
  *               the configuration information for the LVDS.
  * @retval HAL state
  */
HAL_LVDS_StateTypeDef HAL_LVDS_GetState(const LVDS_HandleTypeDef *hlvds)
{
  return hlvds->State;
}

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

#endif /* HAL_LVDS_MODULE_ENABLED */
