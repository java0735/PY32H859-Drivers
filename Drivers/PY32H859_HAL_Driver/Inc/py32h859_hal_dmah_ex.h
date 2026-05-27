/**
  ******************************************************************************
  * @file    py32h859_hal_dma_ex.h
  * @author  MCU Application Team
  * @brief   Header file of DMAH HAL extension module.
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
#ifndef __PY32H859_HAL_DMAH_EX_H
#define __PY32H859_HAL_DMAH_EX_H

#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "py32h859_hal_def.h"

/** @addtogroup PY32H859_HAL_Driver
  * @{
  */

/** @defgroup DMAHEx DMAHEx
  * @{
  */

/* Exported types ------------------------------------------------------------*/ 
/* Exported constants --------------------------------------------------------*/
/** @defgroup DMAH_interrupt_enable_definitions DMAH interrupt enable definitions
  * @{
  */
#define DMAH_IT_HALFBLOCK                  HBTCIMR
#define DMAH_IT_TFR                        TCIMR
#define DMAH_IT_BLOCK                      BTCIMR
#define DMAH_IT_SRCTRAN                    STIMR
#define DMAH_IT_DSTTRAN                    DTIMR
#define DMAH_IT_ERR                        ERRIMR
/**
  * @}
  */

/** @defgroup DMAH_flag_definitions DMAH flag definitions
  * @{
  */
#define DMAH_FLAG_HALFBLOCK                HBTCISR
#define DMAH_FLAG_TFR                      TCISR
#define DMAH_FLAG_BLOCK                    BTCISR
#define DMAH_FLAG_SRCTRAN                  STISR
#define DMAH_FLAG_DSTTRAN                  DTISR
#define DMAH_FLAG_ERR                      ERRISR
/**
  * @}
  */

/** @defgroup DMAH_RAW_flag_definitions DMAH RAW flag definitions
  * @{
  */
#define DMAH_RAW_FLAG_HALFBLOCK                RHBTCISR
#define DMAH_RAW_FLAG_TFR                      RTCISR
#define DMAH_RAW_FLAG_BLOCK                    RBTCISR
#define DMAH_RAW_FLAG_SRCTRAN                  RSTISR
#define DMAH_RAW_FLAG_DSTTRAN                  RDTISR
#define DMAH_RAW_FLAG_ERR                      RERRISR
/**
  * @}
  */

/** @defgroup DMAH_clear_flag_definitions  Clear DMAH flag definition 
  * @{
  */
#define DMAH_CLEAR_FLAG_HALFBLOCK          HBTCICR
#define DMAH_CLEAR_FLAG_TFR                TCICR
#define DMAH_CLEAR_FLAG_BLOCK              BTCICR
#define DMAH_CLEAR_FLAG_SRCTRAN            STICR
#define DMAH_CLEAR_FLAG_DSTTRAN            DTICR
#define DMAH_CLEAR_FLAG_ERR                ERRICR
/**
  * @}
  */

/** @defgroup DMAH_all_channel_flag_definitions   All DMAH channels’ flag definition
  * @{
  */
#define DMAH_ALL_CH_FLAG_HALFBLOCK         DMAH_ISR_HBTCIF
#define DMAH_ALL_CH_FLAG_TFR               DMAH_ISR_TCIF
#define DMAH_ALL_CH_FLAG_BLOCK             DMAH_ISR_BTCIF
#define DMAH_ALL_CH_FLAG_SRCTRAN           DMAH_ISR_STIF
#define DMAH_ALL_CH_FLAG_DSTTRAN           DMAH_ISR_DTIF
#define DMAH_ALL_CH_FLAG_ERR               DMAH_ISR_ERRIF
/**
  * @}
  */

/* Exported macro ------------------------------------------------------------*/
/** @defgroup DMAHEx_Exported_Macros DMAH Extended Exported Macros
  * @{
  */

/**
  * @brief  Return the current DMAH Channel base address.
  * @param  __HANDLE__: DMAH handle
  * @retval The current DMAH Channel base address.
  */
#define __HAL_DMAH_GET_CHANNEL_BASE_ADDR(__HANDLE__) (DMAH)

/**
  * @brief  Return the current DMAH Channel index.
  * @param  __HANDLE__: DMAH handle
  * @retval The current DMAH Channel index.
  */
#define __HAL_DMAH_GET_CHANNEL_INDEX(__HANDLE__) \
 (((uint32_t)(__HANDLE__)->Instance - (uint32_t)DMAH_Channel1) / ((uint32_t)DMAH_Channel2 - (uint32_t)DMAH_Channel1))

/**
  * @brief  Enable the specified DMAH.
  * @param  __HANDLE__: DMAH handle
  * @retval None
  */
#define __HAL_DMAH_ENABLE(__HANDLE__)       (SET_BIT(DMAH->ER, DMAH_ER_EN))

/**
  * @brief  Disable the specified DMAH.
  * @param  __HANDLE__: DMAH handle
  * @retval None
  */
#define __HAL_DMAH_DISABLE(__HANDLE__)      (CLEAR_BIT(DMAH->ER, DMAH_ER_EN))

/**
  * @brief  Enable the specified DMAH Channel.
  * @param  __HANDLE__: DMAH handle
  * @retval None
  */
#define __HAL_DMAH_ENABLE_CHANNEL(__HANDLE__)    SET_BIT((__HAL_DMAH_GET_CHANNEL_BASE_ADDR(__HANDLE__))->CER, \
                                                        ((DMAH_CER_CENWE_0 | DMAH_CER_CEN_0) << (__HAL_DMAH_GET_CHANNEL_INDEX(__HANDLE__))))

/**
  * @brief  Disable the specified DMAH Channel.
  * @param  __HANDLE__: DMAH handle
  * @retval None
  */
#define __HAL_DMAH_DISABLE_CHANNEL(__HANDLE__)   MODIFY_REG((__HAL_DMAH_GET_CHANNEL_BASE_ADDR(__HANDLE__))->CER, \
                                                           ((DMAH_CER_CEN_0 | DMAH_CER_CENWE_0) << (__HAL_DMAH_GET_CHANNEL_INDEX(__HANDLE__))), \
                                                           (DMAH_CER_CENWE_0 << (__HAL_DMAH_GET_CHANNEL_INDEX(__HANDLE__))));

/** @brief  Enable DMAH Channel interrupt.
  * @param  __HANDLE__: DMAH handle
  * @retval None
  */
#define __HAL_DMAH_ENABLE_IT(__HANDLE__)          SET_BIT((__HANDLE__)->Instance->CCRL, DMAH_CCRL_IE)

/** @brief  Disable DMAH Channel interrupt.
  * @param  __HANDLE__: DMAH handle
  * @retval None
  */
#define __HAL_DMAH_DISABLE_IT(__HANDLE__)         CLEAR_BIT((__HANDLE__)->Instance->CCRL, DMAH_CCRL_IE)

/**
  * @brief  Enables the specified DMAH Channel interrupts mask.
  * @param  __HANDLE__: DMAH handle
  * @param __INTERRUPT__: specifies the DMAH interrupt sources to be enabled.
  *          This parameter can be one of the following values:
  *            @arg DMAH_IT_HALFBLOCK  Half-block transfer completion interrupt
  *            @arg DMAH_IT_TFR        Transfer Complete Interrupt
  *            @arg DMAH_IT_BLOCK      Block transfer completion interrupt
  *            @arg DMAH_IT_SRCTRAN    Source transaction completion interrupt
  *            @arg DMAH_IT_DSTTRAN    Destination transaction completion interrupt
  *            @arg DMAH_IT_ERR        Transfer Error Interrupt
  * @retval None
  */
#define __HAL_DMAH_ENABLE_IT_MASK(__HANDLE__, __INTERRUPT__)   SET_BIT(((__HAL_DMAH_GET_CHANNEL_BASE_ADDR(__HANDLE__))->__INTERRUPT__), \
                                                                      ((DMAH_HBTCIMR_IMWE_0 | DMAH_HBTCIMR_IM_0) << (__HAL_DMAH_GET_CHANNEL_INDEX(__HANDLE__))))

/**
  * @brief  Disables the specified DMAH Channel interrupts mask.
  * @param  __HANDLE__: DMAH handle
  * @param __INTERRUPT__: specifies the DMAH interrupt sources to be disabled.
  *          This parameter can be one of the following values:
  *            @arg DMAH_IT_HALFBLOCK  Half-block transfer completion interrupt
  *            @arg DMAH_IT_TFR        Transfer Complete Interrupt
  *            @arg DMAH_IT_BLOCK      Block transfer completion interrupt
  *            @arg DMAH_IT_SRCTRAN    Source transaction completion interrupt
  *            @arg DMAH_IT_DSTTRAN    Destination transaction completion interrupt
  *            @arg DMAH_IT_ERR        Transfer Error Interrupt
  * @retval None
  */
#define __HAL_DMAH_DISABLE_IT_MASK(__HANDLE__, __INTERRUPT__)   MODIFY_REG(((__HAL_DMAH_GET_CHANNEL_BASE_ADDR(__HANDLE__))->__INTERRUPT__), \
                                                                          ((DMAH_HBTCIMR_IM_0 | DMAH_HBTCIMR_IMWE_0) << (__HAL_DMAH_GET_CHANNEL_INDEX(__HANDLE__))), \
                                                                          (DMAH_HBTCIMR_IMWE_0 << (__HAL_DMAH_GET_CHANNEL_INDEX(__HANDLE__))))

/**
  * @brief  Check whether the specified DMAH Channel interrupt mask is enabled or not.
  * @param  __HANDLE__: DMAH handle
  * @param  __INTERRUPT__: specifies the DMAH interrupt source to check.
  *          This parameter can be one of the following values:
  *            @arg DMAH_IT_HALFBLOCK  Half-block transfer completion interrupt
  *            @arg DMAH_IT_TFR        Transfer Complete Interrupt
  *            @arg DMAH_IT_BLOCK      Block transfer completion interrupt
  *            @arg DMAH_IT_SRCTRAN    Source transaction completion interrupt
  *            @arg DMAH_IT_DSTTRAN    Destination transaction completion interrupt
  *            @arg DMAH_IT_ERR        Transfer Error Interrupt
  * @retval The state of DMAH_IT (SET or RESET).
  */
#define __HAL_DMAH_GET_IT_SOURCE_MASK(__HANDLE__, __INTERRUPT__)  (READ_BIT(((__HAL_DMAH_GET_CHANNEL_BASE_ADDR(__HANDLE__))->__INTERRUPT__), \
                                                                      (DMAH_HBTCIMR_IM_0 << (__HAL_DMAH_GET_CHANNEL_INDEX(__HANDLE__)))) == (DMAH_HBTCIMR_IM_0 << (__HAL_DMAH_GET_CHANNEL_INDEX(__HANDLE__))))

/**
  * @brief  Get the specified DMAH Channel pending flags.
  * @param  __HANDLE__: DMAH handle
  * @param  __FLAG__: Get the specified flag.
  *          This parameter can be one of the following values:
  *            @arg DMAH_FLAG_HALFBLOCK  Half-block transfer completion interrupt flag
  *            @arg DMAH_FLAG_TFR        Transfer Complete Interrupt flag
  *            @arg DMAH_FLAG_BLOCK      Block transfer completion interrupt flag
  *            @arg DMAH_FLAG_SRCTRAN    Source transaction completion interrupt flag
  *            @arg DMAH_FLAG_DSTTRAN    Destination transaction completion interrupt flag
  *            @arg DMAH_FLAG_ERR        Transfer Error Interrupt flag
  * @retval The state of FLAG (SET or RESET).
  */
#define __HAL_DMAH_GET_FLAG(__HANDLE__, __FLAG__)   (READ_BIT(((__HAL_DMAH_GET_CHANNEL_BASE_ADDR(__HANDLE__))->__FLAG__), \
                                                       ((DMAH_HBTCISR_IF_0 << (__HAL_DMAH_GET_CHANNEL_INDEX(__HANDLE__))))) == ((DMAH_HBTCISR_IF_0 << (__HAL_DMAH_GET_CHANNEL_INDEX(__HANDLE__)))))

/**
  * @brief  Get the specified DMAH Channel RAW pending flags.
  * @param  __HANDLE__: DMAH handle
  * @param  __FLAG__: Get the specified RAW flag.
  *          This parameter can be one of the following values:
  *            @arg DMAH_RAW_FLAG_HALFBLOCK  RAW Half-block transfer completion interrupt flag
  *            @arg DMAH_RAW_FLAG_TFR        RAW Transfer Complete Interrupt flag
  *            @arg DMAH_RAW_FLAG_BLOCK      RAW Block transfer completion interrupt flag
  *            @arg DMAH_RAW_FLAG_SRCTRAN    RAW Source transaction completion interrupt flag
  *            @arg DMAH_RAW_FLAG_DSTTRAN    RAW Destination transaction completion interrupt flag
  *            @arg DMAH_RAW_FLAG_ERR        RAW Transfer Error Interrupt flag
  * @retval The state of FLAG (SET or RESET).
  */
#define __HAL_DMAH_GET_RAW_FLAG(__HANDLE__, __FLAG__)   (READ_BIT(((__HAL_DMAH_GET_CHANNEL_BASE_ADDR(__HANDLE__))->__FLAG__), \
                                                          ((DMAH_RHBTCISR_RAWIF_0 << (__HAL_DMAH_GET_CHANNEL_INDEX(__HANDLE__))))) == ((DMAH_RHBTCISR_RAWIF_0 << (__HAL_DMAH_GET_CHANNEL_INDEX(__HANDLE__)))))

/**
  * @brief  Clears the specified DMAH Channel pending flags.
  * @param  __HANDLE__: DMAH handle
  * @param  __CLEAR_FLAG__: specifies the flag to clear.
  *          This parameter can be one of the following values:
  *            @arg DMAH_CLEAR_FLAG_HALFBLOCK  Clear Half-block transfer completion interrupt flag
  *            @arg DMAH_CLEAR_FLAG_TFR        Clear Transfer Complete Interrupt flag
  *            @arg DMAH_CLEAR_FLAG_BLOCK      Clear Block transfer completion interrupt flag
  *            @arg DMAH_CLEAR_FLAG_SRCTRAN    Clear Source transaction completion interrupt flag
  *            @arg DMAH_CLEAR_FLAG_DSTTRAN    Clear Destination transaction completion interrupt flag
  *            @arg DMAH_CLEAR_FLAG_ERR        Clear Transfer Error Interrupt flag
  *         Where x can be 1_7 or 1_5 (depending on DMAH1 or DMAH2) to select the DMAH Channel flag.   
  * @retval None
  */
#define __HAL_DMAH_CLEAR_FLAG(__HANDLE__, __CLEAR_FLAG__)  ((__HAL_DMAH_GET_CHANNEL_BASE_ADDR(__HANDLE__))->__CLEAR_FLAG__ = (DMAH_HBTCICR_CIF_0 << (__HAL_DMAH_GET_CHANNEL_INDEX(__HANDLE__))))

/**
  * @brief  Get all DMAH channels’ pending flags.
  * @param  __HANDLE__: DMAH handle
  * @param  __FLAG__: Get the specified flag.
  *          This parameter can be one of the following values:
  *            @arg DMAH_ALL_CH_FLAG_HALFBLOCK  OR of all channels' half block Transfer complete interrupt flag
  *            @arg DMAH_ALL_CH_FLAG_TFR        OR of all channels' transfer Complete Interrupt flag
  *            @arg DMAH_ALL_CH_FLAG_BLOCK      OR of all channels' block transfer completion interrupt flag
  *            @arg DMAH_ALL_CH_FLAG_SRCTRAN    OR of all channels' source transaction completion interrupt flag
  *            @arg DMAH_ALL_CH_FLAG_DSTTRAN    OR of all channels' destination transaction completion interrupt flag
  *            @arg DMAH_ALL_CH_FLAG_ERR        OR of all channels' transfer Error Interrupt flag
  * @retval The state of FLAG (SET or RESET).
  */
#define __HAL_DMAH_GET_ALL_CHANNELS_FLAG(__HANDLE__, __FLAG__) (READ_BIT((__HAL_DMAH_GET_CHANNEL_BASE_ADDR(__HANDLE__))->ISR, __FLAG__) == (__FLAG__))



/**
  * @brief  Enable the specified DMAH Channel Source Software Busrt Transaction Request.
  * @param  __HANDLE__: DMAH handle
  * @retval None
  */
#define __HAL_DMAH_ENABLE_SRC_BUSRT_REQ(__HANDLE__)  do{                                                        \
                                                    SET_BIT((__HAL_DMAH_GET_CHANNEL_BASE_ADDR(__HANDLE__))->SSTRR, \
                                                        ((DMAH_SSTRR_RSRCWE_0 | DMAH_SSTRR_RSRC_0) << (__HAL_DMAH_GET_CHANNEL_INDEX(__HANDLE__)))); \
                                                    SET_BIT((__HAL_DMAH_GET_CHANNEL_BASE_ADDR(__HANDLE__))->SSSGLTRR, \
                                                        ((DMAH_SSSGLTRR_SRSRCWE_0 | DMAH_SSSGLTRR_SRSRC_0) << (__HAL_DMAH_GET_CHANNEL_INDEX(__HANDLE__)))); \
                                                  }while(0U) \

/**
  * @brief  Disable the specified DMAH Channel Source Software Busrt Transaction Request.
  * @param  __HANDLE__: DMAH handle
  * @retval None
  */
#define __HAL_DMAH_DISABLE_SRC_BUSRT_REQ(__HANDLE__)  do{                                                        \
                                                    MODIFY_REG(((__HAL_DMAH_GET_CHANNEL_BASE_ADDR(__HANDLE__))->SSSGLTRR), \
                                                               ((DMAH_SSSGLTRR_SRSRCWE_0 | DMAH_SSSGLTRR_SRSRC_0) << (__HAL_DMAH_GET_CHANNEL_INDEX(__HANDLE__))), \
                                                               (DMAH_SSSGLTRR_SRSRCWE_0 << (__HAL_DMAH_GET_CHANNEL_INDEX(__HANDLE__)))); \
                                                    MODIFY_REG(((__HAL_DMAH_GET_CHANNEL_BASE_ADDR(__HANDLE__))->SSTRR), \
                                                               ((DMAH_SSTRR_RSRCWE_0 | DMAH_SSTRR_RSRC_0) << (__HAL_DMAH_GET_CHANNEL_INDEX(__HANDLE__))), \
                                                               (DMAH_SSTRR_RSRCWE_0 << (__HAL_DMAH_GET_CHANNEL_INDEX(__HANDLE__)))); \
                                                  }while(0U) \

/**
  * @brief  Enable the specified DMAH Channel Destination Software Busrt Transaction Request.
  * @param  __HANDLE__: DMAH handle
  * @retval None
  */
#define __HAL_DMAH_ENABLE_DST_BUSRT_REQ(__HANDLE__)  do{                                                        \
                                                    SET_BIT((__HAL_DMAH_GET_CHANNEL_BASE_ADDR(__HANDLE__))->DSTRR, \
                                                        ((DMAH_DSTRR_RDSTWE_0 | DMAH_DSTRR_RDST_0) << (__HAL_DMAH_GET_CHANNEL_INDEX(__HANDLE__)))); \
                                                    SET_BIT((__HAL_DMAH_GET_CHANNEL_BASE_ADDR(__HANDLE__))->DSSGLTRR, \
                                                        ((DMAH_DSSGLTRR_SRDSTWE_0 | DMAH_DSSGLTRR_SRDST_0) << (__HAL_DMAH_GET_CHANNEL_INDEX(__HANDLE__)))); \
                                                  }while(0U) \

/**
  * @brief  Disable the specified DMAH Channel Destination Software Busrt Transaction Request.
  * @param  __HANDLE__: DMAH handle
  * @retval None
  */
#define __HAL_DMAH_DISABLE_DST_BUSRT_REQ(__HANDLE__)  do{                                                        \
                                                    MODIFY_REG(((__HAL_DMAH_GET_CHANNEL_BASE_ADDR(__HANDLE__))->DSSGLTRR), \
                                                               ((DMAH_DSSGLTRR_SRDSTWE_0 | DMAH_DSSGLTRR_SRDST_0) << (__HAL_DMAH_GET_CHANNEL_INDEX(__HANDLE__))), \
                                                               (DMAH_DSSGLTRR_SRDSTWE_0 << (__HAL_DMAH_GET_CHANNEL_INDEX(__HANDLE__)))); \
                                                    MODIFY_REG(((__HAL_DMAH_GET_CHANNEL_BASE_ADDR(__HANDLE__))->DSTRR), \
                                                               ((DMAH_DSTRR_RDSTWE_0 | DMAH_DSTRR_RDST_0) << (__HAL_DMAH_GET_CHANNEL_INDEX(__HANDLE__))), \
                                                               (DMAH_DSTRR_RDSTWE_0 << (__HAL_DMAH_GET_CHANNEL_INDEX(__HANDLE__)))); \
                                                  }while(0U) \

/**
  * @brief  Enable the specified DMAH Channel Source Software Single Transaction Request.
  * @param  __HANDLE__: DMAH handle
  * @retval None
  */
#define __HAL_DMAH_ENABLE_SRC_SINGLE_REQ(__HANDLE__) SET_BIT((__HAL_DMAH_GET_CHANNEL_BASE_ADDR(__HANDLE__))->SSSGLTRR, \
                                                            ((DMAH_SSSGLTRR_SRSRCWE_0 | DMAH_SSSGLTRR_SRSRC_0) << (__HAL_DMAH_GET_CHANNEL_INDEX(__HANDLE__))))

/**
  * @brief  Disable the specified DMAH Channel Source Software Single Transaction Request.
  * @param  __HANDLE__: DMAH handle
  * @retval None
  */
#define __HAL_DMAH_DISABLE_SRC_SINGLE_REQ(__HANDLE__)  MODIFY_REG(((__HAL_DMAH_GET_CHANNEL_BASE_ADDR(__HANDLE__))->SSSGLTRR), \
                                                                 ((DMAH_SSSGLTRR_SRSRCWE_0 | DMAH_SSSGLTRR_SRSRC_0) << (__HAL_DMAH_GET_CHANNEL_INDEX(__HANDLE__))), \
                                                                 (DMAH_SSSGLTRR_SRSRCWE_0 << (__HAL_DMAH_GET_CHANNEL_INDEX(__HANDLE__))))

/**
  * @brief  Enable the specified DMAH Channel Destination Software Single Transaction Request.
  * @param  __HANDLE__: DMAH handle
  * @retval None
  */
#define __HAL_DMAH_ENABLE_DST_SINGLE_REQ(__HANDLE__)  SET_BIT((__HAL_DMAH_GET_CHANNEL_BASE_ADDR(__HANDLE__))->DSSGLTRR, \
                                                        ((DMAH_DSSGLTRR_SRDSTWE_0 | DMAH_DSSGLTRR_SRDST_0) << (__HAL_DMAH_GET_CHANNEL_INDEX(__HANDLE__))))

/**
  * @brief  Disable the specified DMAH Channel Destination Software Single Transaction Request.
  * @param  __HANDLE__: DMAH handle
  * @retval None
  */
#define __HAL_DMAH_DISABLE_DST_SINGLE_REQ(__HANDLE__)  MODIFY_REG(((__HAL_DMAH_GET_CHANNEL_BASE_ADDR(__HANDLE__))->DSSGLTRR), \
                                                                 ((DMAH_DSSGLTRR_SRDSTWE_0 | DMAH_DSSGLTRR_SRDST_0) << (__HAL_DMAH_GET_CHANNEL_INDEX(__HANDLE__))), \
                                                                 (DMAH_DSSGLTRR_SRDSTWE_0 << (__HAL_DMAH_GET_CHANNEL_INDEX(__HANDLE__))))

/**
  * @brief  Enable Source Last Transaction Request.
  * @param  __HANDLE__: DMAH handle
  * @retval None
  */
#define __HAL_DMAH_ENABLE_SRC_LAST_REQ(__HANDLE__)  SET_BIT((__HAL_DMAH_GET_CHANNEL_BASE_ADDR(__HANDLE__))->SLTRR, \
                                                        ((DMAH_SLTRR_LSRCWE_0 | DMAH_SLTRR_LSRC_0) << (__HAL_DMAH_GET_CHANNEL_INDEX(__HANDLE__))))

/**
  * @brief  Disable Source Last Transaction Request.
  * @param  __HANDLE__: DMAH handle
  * @retval None
  */
#define __HAL_DMAH_DISABLE_SRC_LAST_REQ(__HANDLE__)  MODIFY_REG(((__HAL_DMAH_GET_CHANNEL_BASE_ADDR(__HANDLE__))->SLTRR), \
                                                                 ((DMAH_SLTRR_LSRCWE_0 | DMAH_SLTRR_LSRC_0) << (__HAL_DMAH_GET_CHANNEL_INDEX(__HANDLE__))), \
                                                                 (DMAH_SLTRR_LSRCWE_0 << (__HAL_DMAH_GET_CHANNEL_INDEX(__HANDLE__))))

/**
  * @brief  Enable Destination Last Transaction Request.
  * @param  __HANDLE__: DMAH handle
  * @retval None
  */
#define __HAL_DMAH_ENABLE_DST_LAST_REQ(__HANDLE__)  SET_BIT((__HAL_DMAH_GET_CHANNEL_BASE_ADDR(__HANDLE__))->DLTRR, \
                                                        ((DMAH_DLTRR_LDSTWE_0 | DMAH_DLTRR_LDST_0) << (__HAL_DMAH_GET_CHANNEL_INDEX(__HANDLE__))))

/**
  * @brief  Disable Destination Last Transaction Request.
  * @param  __HANDLE__: DMAH handle
  * @retval None
  */
#define __HAL_DMAH_DISABLE_DST_LAST_REQ(__HANDLE__)  MODIFY_REG(((__HAL_DMAH_GET_CHANNEL_BASE_ADDR(__HANDLE__))->DLTRR), \
                                                                 ((DMAH_DLTRR_LDSTWE_0 | DMAH_DLTRR_LDST_0) << (__HAL_DMAH_GET_CHANNEL_INDEX(__HANDLE__))), \
                                                                 (DMAH_DLTRR_LDSTWE_0 << (__HAL_DMAH_GET_CHANNEL_INDEX(__HANDLE__))))

/**
  * @brief  Set timeout value of low power counter.
  * @param  __HANDLE__: DMAH handle
  * @param  __COUNT__   : count value
  * @retval None
  */
#define __HAL_DMAH_SET_LPT(__HANDLE__, __COUNT__)  MODIFY_REG(((__HAL_DMAH_GET_CHANNEL_BASE_ADDR(__HANDLE__))->LPTR), DMAH_LPTR_LPT, __COUNT__)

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

#endif /* __PY32H859_HAL_DMAH_EX_H */

/************************ (C) COPYRIGHT Puya *****END OF FILE******************/
