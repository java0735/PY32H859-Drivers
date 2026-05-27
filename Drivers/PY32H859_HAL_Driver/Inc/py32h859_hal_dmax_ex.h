/**
  ******************************************************************************
  * @file    py32h859_hal_dmax_ex.h
  * @author  MCU Application Team
  * @brief   Header file of DMAX HAL extension module.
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
#ifndef __PY32H859_HAL_DMAX_EX_H
#define __PY32H859_HAL_DMAX_EX_H

#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "py32h859_hal_def.h"

/** @addtogroup PY32H859_HAL_Driver
  * @{
  */

/** @defgroup DMAXEx DMAXEx
  * @{
  */

/* Exported types ------------------------------------------------------------*/ 
/* Exported constants --------------------------------------------------------*/
/** @defgroup DMAX_interrupt_commen_enable_definitions DMAX commen interrupt enable definitions
  * @{
  */
#define DMAX_IT_COM_DE              DMAX_COMIER_DEIE
#define DMAX_IT_COM_WR2ROE          DMAX_COMIER_WR2ROEIE
#define DMAX_IT_COM_RD2WOE          DMAX_COMIER_RD2WOEIE
#define DMAX_IT_COM_UDE             DMAX_COMIER_UDEIE
/**
  * @}
  */

/** @defgroup DMAX_flag_commen_definitions DMAX commen flag definitions
  * @{
  */
#define DMAX_FLAG_COM_DE            DMAX_COMISR_DEIF
#define DMAX_FLAG_COM_WR2ROE        DMAX_COMISR_WR2ROEIF
#define DMAX_FLAG_COM_RD2WOE        DMAX_COMISR_RD2WOEIF
#define DMAX_FLAG_COM_UDE           DMAX_COMISR_UDEIF
/**
  * @}
  */

/** @defgroup DMAX_interrupt_channel_enable_definitions DMAX Channel interrupt enable definitions
  * @{
  */
#define DMAX_IT_CH_BTC          DMAX_CIER_BTCIE
#define DMAX_IT_CH_TC           DMAX_CIER_TCIE
#define DMAX_IT_CH_STRANSCLT    DMAX_CIER_STRANSCLTIE
#define DMAX_IT_CH_DTRANSCLT    DMAX_CIER_DTRANSCLTIE
#define DMAX_IT_CH_SDECE        DMAX_CIER_SDECEIE
#define DMAX_IT_CH_DDECE        DMAX_CIER_DDECEIE
#define DMAX_IT_CH_SSLVE        DMAX_CIER_SSLVEIE
#define DMAX_IT_CH_DSLVE        DMAX_CIER_DSLVEIE
#define DMAX_IT_CH_LLIRDDECE    DMAX_CIER_LLIRDDECEIE
#define DMAX_IT_CH_LLIWRDECE    DMAX_CIER_LLIWRDECEIE
#define DMAX_IT_CH_LLIRDSLVE    DMAX_CIER_LLIRDSLVEIE
#define DMAX_IT_CH_LLIWRSLVE    DMAX_CIER_LLIWRSLVEIE
#define DMAX_IT_CH_LLIINVAE     DMAX_CIER_LLIINVAEIE
#define DMAX_IT_CH_MULBLKTYPE   DMAX_CIER_MULBLKTYPEIE
#define DMAX_IT_CH_DECE         DMAX_CIER_DECEIE
#define DMAX_IT_CH_WR2ROE       DMAX_CIER_WR2ROEIE
#define DMAX_IT_CH_RD2RWOE      DMAX_CIER_RD2RWOEIE
#define DMAX_IT_CH_WRONCHENE    DMAX_CIER_WRONCHENEIE
#define DMAX_IT_CH_CLKCLR       DMAX_CIER_CLKCLRIE
#define DMAX_IT_CH_SSUSP        DMAX_CIER_SSUSPIE
#define DMAX_IT_CH_SUSP         DMAX_CIER_SUSPIE
#define DMAX_IT_CH_DIS          DMAX_CIER_DISIE
#define DMAX_IT_CH_ABORT        DMAX_CIER_ABORTIE
/**
  * @}
  */


/** @defgroup DMAX_flag_channel _definitions DMAX channel flag definitions
  * @{
  */
#define DMAX_FLAG_CH_BTC          DMAX_CISR_BTCIF
#define DMAX_FLAG_CH_TC           DMAX_CISR_TCIF
#define DMAX_FLAG_CH_STRANSCLT    DMAX_CISR_STRANSCLTIF
#define DMAX_FLAG_CH_DTRANSCLT    DMAX_CISR_DTRANSCLTIF
#define DMAX_FLAG_CH_SDECE        DMAX_CISR_SDECEIF
#define DMAX_FLAG_CH_DDECE        DMAX_CISR_DDECEIF
#define DMAX_FLAG_CH_SSLVE        DMAX_CISR_SSLVEIF
#define DMAX_FLAG_CH_DSLVE        DMAX_CISR_DSLVEIF
#define DMAX_FLAG_CH_LLIRDDECE    DMAX_CISR_LLIRDDECEIF
#define DMAX_FLAG_CH_LLIWRDECE    DMAX_CISR_LLIWRDECEIF
#define DMAX_FLAG_CH_LLIRDSLVE    DMAX_CISR_LLIRDSLVEIF
#define DMAX_FLAG_CH_LLIWRSLVE    DMAX_CISR_LLIWRSLVEIF
#define DMAX_FLAG_CH_LLIINVAE     DMAX_CISR_LLIINVAEIF
#define DMAX_FLAG_CH_MULBLKTYPE   DMAX_CISR_MULBLKTYPEIF
#define DMAX_FLAG_CH_DECE         DMAX_CISR_DECEIF
#define DMAX_FLAG_CH_WR2ROE       DMAX_CISR_WR2ROEIF
#define DMAX_FLAG_CH_RD2RWOE      DMAX_CISR_RD2RWOEIF
#define DMAX_FLAG_CH_WRONCHENE    DMAX_CISR_WRONCHENEIF
#define DMAX_FLAG_CH_CLKCLR       DMAX_CISR_CLKCLRIF
#define DMAX_FLAG_CH_SSUSP        DMAX_CISR_SSUSPIF
#define DMAX_FLAG_CH_SUSP         DMAX_CISR_SUSPIF
#define DMAX_FLAG_CH_DIS          DMAX_CISR_DISIF
#define DMAX_FLAG_CH_ABORT        DMAX_CISR_ABORTIF
/**
  * @}
  */

/* Exported macro ------------------------------------------------------------*/
/** @defgroup DMAXEx_Exported_Macros DMAX Extended Exported Macros
  * @{
  */

/**
  * @brief  Return the current DMAX Channel base address.
  * @param  __HANDLE__: DMAX handle
  * @retval The current DMAX Channel base address.
  */
#define __HAL_DMAX_GET_CHANNEL_BASE_ADDR(__HANDLE__) (DMAX)

/**
  * @brief  Return the current DMAX Channel index.
  * @param  __HANDLE__: DMAX handle
  * @retval The current DMAX Channel index.
  */
#define __HAL_DMAX_GET_CHANNEL_INDEX(__HANDLE__) \
 (((uint32_t)(__HANDLE__)->Instance - (uint32_t)DMAX_Channel1) / ((uint32_t)DMAX_Channel2 - (uint32_t)DMAX_Channel1))

/** @brief  Enable DMAX Channel interrupt.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_ENABLE_IT(__HANDLE__)          (SET_BIT((__HAL_DMAX_GET_CHANNEL_BASE_ADDR(__HANDLE__))->GCR, DMAX_GCR_IE))

/** @brief  Disable DMAX Channel interrupt.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_DISABLE_IT(__HANDLE__)         (CLEAR_BIT((__HAL_DMAX_GET_CHANNEL_BASE_ADDR(__HANDLE__))->GCR, DMAX_GCR_IE))

/**
  * @brief  Enable the specified DMAX.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_ENABLE(__HANDLE__)       (SET_BIT((__HAL_DMAX_GET_CHANNEL_BASE_ADDR(__HANDLE__))->GCR, DMAX_GCR_EN))

/**
  * @brief  Disable the specified DMAX.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_DISABLE(__HANDLE__)      (CLEAR_BIT((__HAL_DMAX_GET_CHANNEL_BASE_ADDR(__HANDLE__))->GCR, DMAX_GCR_EN))


/**
  * @brief  Enable the specified DMAX Channel.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_ENABLE_CH(__HANDLE__)    SET_BIT((__HAL_DMAX_GET_CHANNEL_BASE_ADDR(__HANDLE__))->CERL, \
                                                    ((DMAX_CERL_ENWE1 | DMAX_CERL_EN1) << (__HAL_DMAX_GET_CHANNEL_INDEX(__HANDLE__))))

/**
  * @brief  Disable the specified DMAX Channel.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_DISABLE_CH(__HANDLE__)   MODIFY_REG((__HAL_DMAX_GET_CHANNEL_BASE_ADDR(__HANDLE__))->CERL, \
                                                       ((DMAX_CERL_ENWE1 | DMAX_CERL_EN1) << (__HAL_DMAX_GET_CHANNEL_INDEX(__HANDLE__))), \
                                                       (DMAX_CERL_ENWE1 << (__HAL_DMAX_GET_CHANNEL_INDEX(__HANDLE__))))

/**
  * @brief  Enable the specified DMAX Channel suspend.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_ENABLE_CH_SUSP(__HANDLE__)    SET_BIT((__HAL_DMAX_GET_CHANNEL_BASE_ADDR(__HANDLE__))->CERL, \
                                                         ((DMAX_CERL_SUSPWE1 | DMAX_CERL_SUSP1) << (__HAL_DMAX_GET_CHANNEL_INDEX(__HANDLE__))))

/**
  * @brief  Disable the specified DMAX Channel suspend.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_DISABLE_CH_SUSP(__HANDLE__)   MODIFY_REG((__HAL_DMAX_GET_CHANNEL_BASE_ADDR(__HANDLE__))->CERL, \
                                                            ((DMAX_CERL_SUSPWE1 | DMAX_CERL_SUSP1) << (__HAL_DMAX_GET_CHANNEL_INDEX(__HANDLE__))), \
                                                            (DMAX_CERL_SUSPWE1 << (__HAL_DMAX_GET_CHANNEL_INDEX(__HANDLE__))))

/**
  * @brief  Enable the specified DMAX Channel abort.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_ENABLE_CH_ABORT(__HANDLE__)    SET_BIT((__HAL_DMAX_GET_CHANNEL_BASE_ADDR(__HANDLE__))->CERH, \
                                                          ((DMAX_CERH_ABORTWE1 | DMAX_CERH_ABORT1) << (__HAL_DMAX_GET_CHANNEL_INDEX(__HANDLE__))))

/**
  * @brief  Disable the specified DMAX Channel abort.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_DISABLE_CH_ABORT(__HANDLE__)   MODIFY_REG((__HAL_DMAX_GET_CHANNEL_BASE_ADDR(__HANDLE__))->CERH, \
                                                             ((DMAX_CERH_ABORTWE1 | DMAX_CERH_ABORT1) << (__HAL_DMAX_GET_CHANNEL_INDEX(__HANDLE__))), \
                                                             (DMAX_CERH_ABORTWE1 << (__HAL_DMAX_GET_CHANNEL_INDEX(__HANDLE__))))

/**
  * @brief Get the specified DMAX Channel interrupt status.
  * @param  __HANDLE__: DMAX handle
  * @retval The state of FLAG (SET or RESET).
  */
#define __HAL_DMAX_GET_CH_STATUS(__HANDLE__) (READ_BIT(((__HAL_DMAX_GET_CHANNEL_BASE_ADDR(__HANDLE__))->ISR), \
                                                       ((DMAX_ISR_IF1 << (__HAL_DMAX_GET_CHANNEL_INDEX(__HANDLE__))))) == ((DMAX_ISR_IF1 << (__HAL_DMAX_GET_CHANNEL_INDEX(__HANDLE__)))))

/**
  * @brief Get the specified DMAX Commen interrupt status.
  * @param  __HANDLE__: DMAX handle
  * @retval The state of FLAG (SET or RESET).
  */
#define __HAL_DMAX_GET_COM_STATUS(__HANDLE__) (READ_BIT(((__HAL_DMAX_GET_CHANNEL_BASE_ADDR(__HANDLE__))->ISR), DMAX_ISR_COMIF) == DMAX_ISR_COMIF)


/**
  * @brief  Enables the specified DMAX commen interrupts status.
  * @param  __HANDLE__: DMAX handle
  * @param __INTERRUPT__: specified DMAX commen interrupts status to be enabled.
  *          This parameter can be one of the following values:
  *            @arg DMAX_IT_COM_DE      DEC_ERR interrupt
  *            @arg DMAX_IT_COM_WR2ROE  WR2RO_ERR interrupt
  *            @arg DMAX_IT_COM_RD2WOE  RD2WO_ERRinterrupt
  *            @arg DMAX_IT_COM_UDE     UNDEFINED_DEC_ERR interrupt
  * @retval None
  */
#define __HAL_DMAX_ENABLE_IT_STATUS_COM(__HANDLE__, __INTERRUPT__)   SET_BIT(((__HAL_DMAX_GET_CHANNEL_BASE_ADDR(__HANDLE__))->COMISER), __INTERRUPT__)

/**
  * @brief  Disables the specified DMAX commen interrupts status.
  * @param  __HANDLE__: DMAX handle
  * @param __INTERRUPT__: specified DMAX commen interrupts status to be disabled.
  *          This parameter can be one of the following values:
  *            @arg DMAX_IT_COM_DE      DEC_ERR interrupt
  *            @arg DMAX_IT_COM_WR2ROE  WR2RO_ERR interrupt
  *            @arg DMAX_IT_COM_RD2WOE  RD2WO_ERRinterrupt
  *            @arg DMAX_IT_COM_UDE     UNDEFINED_DEC_ERR interrupt
  * @retval None
  */
#define __HAL_DMAX_DISABLE_IT_STATUS_COM(__HANDLE__, __INTERRUPT__)   CLEAR_BIT(((__HAL_DMAX_GET_CHANNEL_BASE_ADDR(__HANDLE__))->COMISER), __INTERRUPT__)

/**
  * @brief  Enables the specified DMAX commen interrupts.
  * @param  __HANDLE__: DMAX handle
  * @param __INTERRUPT__: specified DMAX commen interrupts to be enabled.
  *          This parameter can be one of the following values:
  *            @arg DMAX_IT_COM_DE      DEC_ERR interrupt
  *            @arg DMAX_IT_COM_WR2ROE  WR2RO_ERR interrupt
  *            @arg DMAX_IT_COM_RD2WOE  RD2WO_ERRinterrupt
  *            @arg DMAX_IT_COM_UDE     UNDEFINED_DEC_ERR interrupt
  * @retval None
  */
#define __HAL_DMAX_ENABLE_IT_COM(__HANDLE__, __INTERRUPT__)   SET_BIT(((__HAL_DMAX_GET_CHANNEL_BASE_ADDR(__HANDLE__))->COMIER), __INTERRUPT__)

/**
  * @brief  Disables the specified DMAX commen interrupts.
  * @param  __HANDLE__: DMAX handle
  * @param __INTERRUPT__: specified DMAX commen interrupts to be disabled.
  *          This parameter can be one of the following values:
  *            @arg DMAX_IT_COM_DE      DEC_ERR interrupt
  *            @arg DMAX_IT_COM_WR2ROE  WR2RO_ERR interrupt
  *            @arg DMAX_IT_COM_RD2WOE  RD2WO_ERRinterrupt
  *            @arg DMAX_IT_COM_UDE     UNDEFINED_DEC_ERR interrupt
  * @retval None
  */
#define __HAL_DMAX_DISABLE_IT_COM(__HANDLE__, __INTERRUPT__)   CLEAR_BIT(((__HAL_DMAX_GET_CHANNEL_BASE_ADDR(__HANDLE__))->COMIER), __INTERRUPT__)

/**
  * @brief  Check whether the specified DMAX commen interrupts is enabled or not.
  * @param  __HANDLE__: DMAX handle
  * @param  __INTERRUPT__: specifies the DMAX interrupt source to check.
  *          This parameter can be one of the following values:
  *            @arg DMAX_IT_COM_DE      DEC_ERR interrupt
  *            @arg DMAX_IT_COM_WR2ROE  WR2RO_ERR interrupt
  *            @arg DMAX_IT_COM_RD2WOE  RD2WO_ERRinterrupt
  *            @arg DMAX_IT_COM_UDE     UNDEFINED_DEC_ERR interrupt
  * @retval The state of DMAX_IT (SET or RESET).
  */
#define __HAL_DMAX_GET_IT_COM(__HANDLE__, __INTERRUPT__)  (READ_BIT(((__HAL_DMAX_GET_CHANNEL_BASE_ADDR(__HANDLE__))->COMIER), __INTERRUPT__) == __INTERRUPT__)

/**
  * @brief  Get the specified DMAX commen interrupts flags.
  * @param  __HANDLE__: DMAX handle
  * @param  __FLAG__: Get the specified flag.
  *          This parameter can be one of the following values:
  *            @arg DMAX_FLAG_COM_DE       DEC_ERR interrupt flag
  *            @arg DMAX_FLAG_COM_WR2ROE   WR2RO_ERR interrupt flag
  *            @arg DMAX_FLAG_COM_RD2WOE   RD2WO_ERRinterrupt flag
  *            @arg DMAX_FLAG_COM_UDE      UNDEFINED_DEC_ERR interrupt flag
  * @retval The state of FLAG (SET or RESET).
  */
#define __HAL_DMAX_GET_FLAG_COM(__HANDLE__, __FLAG__)   (READ_BIT(((__HAL_DMAX_GET_CHANNEL_BASE_ADDR(__HANDLE__))->COMISR), __FLAG__) == __FLAG__)

/**
  * @brief  Clears the specified DMAX commen interrupts flags.
  * @param  __HANDLE__: DMAX handle
  * @param  __CLEAR_FLAG__: specifies the flag to clear.
  *          This parameter can be one of the following values:
  *            @arg DMAX_FLAG_COM_DE       DEC_ERR interrupt flag
  *            @arg DMAX_FLAG_COM_WR2ROE   WR2RO_ERR interrupt flag
  *            @arg DMAX_FLAG_COM_RD2WOE   RD2WO_ERRinterrupt flag
  *            @arg DMAX_FLAG_COM_UDE      UNDEFINED_DEC_ERR interrupt flag
  * @retval None
  */
#define __HAL_DMAX_CLEAR_FLAG_COM(__HANDLE__, __CLEAR_FLAG__)  ((__HAL_DMAX_GET_CHANNEL_BASE_ADDR(__HANDLE__))->COMICR = __CLEAR_FLAG__)

/**
  * @brief  Reset DMAX.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_FORCE_RESET(__HANDLE__)  SET_BIT(((__HAL_DMAX_GET_CHANNEL_BASE_ADDR(__HANDLE__))->RSTR), DMAX_RSTR_RST)

/**
  * @brief  Release Reset DMAX.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_RELEASE_RESET(__HANDLE__)  CLEAR_BIT(((__HAL_DMAX_GET_CHANNEL_BASE_ADDR(__HANDLE__))->RSTR), DMAX_RSTR_RST)

/**
  * @brief  Enable Global low power.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_ENABLE_GLP(__HANDLE__)   SET_BIT(((__HAL_DMAX_GET_CHANNEL_BASE_ADDR(__HANDLE__))->LPCRL), DMAX_LPCRL_GLPEN)

/**
  * @brief  Disable Global low power.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_DISABLE_GLP(__HANDLE__)   CLEAR_BIT(((__HAL_DMAX_GET_CHANNEL_BASE_ADDR(__HANDLE__))->LPCRL), DMAX_LPCRL_GLPEN)

/**
  * @brief  Enable Chanel low power.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_ENABLE_CLP(__HANDLE__)   SET_BIT(((__HAL_DMAX_GET_CHANNEL_BASE_ADDR(__HANDLE__))->LPCRL), DMAX_LPCRL_CLPEN)

/**
  * @brief  Disable Chanel low power.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_DISABLE_CLP(__HANDLE__)   CLEAR_BIT(((__HAL_DMAX_GET_CHANNEL_BASE_ADDR(__HANDLE__))->LPCRL), DMAX_LPCRL_CLPEN)

/**
  * @brief  Enable Slave interface low power.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_ENABLE_SILP(__HANDLE__)   SET_BIT(((__HAL_DMAX_GET_CHANNEL_BASE_ADDR(__HANDLE__))->LPCRL), DMAX_LPCRL_SILPEN)

/**
  * @brief  Disable Slave interface low power.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_DISABLE_SILP(__HANDLE__)   CLEAR_BIT(((__HAL_DMAX_GET_CHANNEL_BASE_ADDR(__HANDLE__))->LPCRL), DMAX_LPCRL_SILPEN)

/**
  * @brief  Enable Master interface low power.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_ENABLE_MILP(__HANDLE__)   SET_BIT(((__HAL_DMAX_GET_CHANNEL_BASE_ADDR(__HANDLE__))->LPCRL), DMAX_LPCRL_MILPEN)

/**
  * @brief  Disable Master interface low power.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_DISABLE_MILP(__HANDLE__)   CLEAR_BIT(((__HAL_DMAX_GET_CHANNEL_BASE_ADDR(__HANDLE__))->LPCRL), DMAX_LPCRL_MILPEN)


/**
  * @brief  Set Global and Channel Low Power Delay Count Values.
  * @param  __HANDLE__: DMAX handle
  * @param  __value__: Delay Count Values
  * @retval None
  */
#define __HAL_DMAX_SET_LPDLY_GC(__HANDLE__, __value__)   MODIFY_REG(((__HAL_DMAX_GET_CHANNEL_BASE_ADDR(__HANDLE__))->LPCRH), \
                                                                     DMAX_LPCRH_GCLPDLY, (__value__) << DMAX_LPCRH_GCLPDLY_Pos)

/**
  * @brief  Set Slave interface Low Power Delay Count Values.
  * @param  __HANDLE__: DMAX handle
  * @param  __value__: Delay Count Values
  * @retval None
  */
#define __HAL_DMAX_SET_LPDLY_SI(__HANDLE__, __value__)   MODIFY_REG(((__HAL_DMAX_GET_CHANNEL_BASE_ADDR(__HANDLE__))->LPCRH), \
                                                                     DMAX_LPCRH_SILPDLY, (__value__) << DMAX_LPCRH_SILPDLY_Pos)

/**
  * @brief  Set Master interface Low Power Delay Count Values.
  * @param  __HANDLE__: DMAX handle
  * @param  __value__: Delay Count Values
  * @retval None
  */
#define __HAL_DMAX_SET_LPDLY_MI(__HANDLE__, __value__)   MODIFY_REG(((__HAL_DMAX_GET_CHANNEL_BASE_ADDR(__HANDLE__))->LPCRH), \
                                                                     DMAX_LPCRH_MILPDLY, (__value__) << DMAX_LPCRH_MILPDLY_Pos)

/**
  * @brief  Enables the specified DMAX channel interrupts status.
  * @param  __HANDLE__: DMAX handle
  * @param __INTERRUPT__: specified DMAX channel interrupts status to be enabled.
  *          This parameter can be one of the following values:
  *            @arg DMAX_IT_CH_BTC        Block transfer complete 
  *            @arg DMAX_IT_CH_TC         transfer complete 
  *            @arg DMAX_IT_CH_STRANSCLT  Source transaction complete 
  *            @arg DMAX_IT_CH_DTRANSCLT  destination transaction completed 
  *            @arg DMAX_IT_CH_SDECE      source decoding error 
  *            @arg DMAX_IT_CH_DDECE      destination decoding error 
  *            @arg DMAX_IT_CH_SSLVE      source slave error 
  *            @arg DMAX_IT_CH_DSLVE      destination slave error 
  *            @arg DMAX_IT_CH_LLIRDDECE  LLI Read Decoding Error 
  *            @arg DMAX_IT_CH_LLIWRDECE  LLI Write Decode Error 
  *            @arg DMAX_IT_CH_LLIRDSLVE  LLI read slave error 
  *            @arg DMAX_IT_CH_LLIWRSLVE  LLI Write Slave Error 
  *            @arg DMAX_IT_CH_LLIINVAE   LLI Invalid Error 
  *            @arg DMAX_IT_CH_MULBLKTYPE slave interface Multiple block type error 
  *            @arg DMAX_IT_CH_DECE       slave interface Decode error
  *            @arg DMAX_IT_CH_WR2ROE     slave interface writing read-only register Error
  *            @arg DMAX_IT_CH_RD2RWOE    slave interface reading write-only register Error
  *            @arg DMAX_IT_CH_WRONCHENE  slave interface Write channel enable error
  *            @arg DMAX_IT_CH_CLKCLR     channel lock clear 
  *            @arg DMAX_IT_CH_SSUSP      channel source suspend 
  *            @arg DMAX_IT_CH_SUSP       channel suspend
  *            @arg DMAX_IT_CH_DIS        channel disable
  *            @arg DMAX_IT_CH_ABORT      channel abort
  * @retval None
  */
#define __HAL_DMAX_ENABLE_IT_STATUS_CH(__HANDLE__, __INTERRUPT__)   SET_BIT(((__HANDLE__)->Instance->CISER), __INTERRUPT__)

/**
  * @brief  Disables the specified DMAX channel interrupts status.
  * @param  __HANDLE__: DMAX handle
  * @param __INTERRUPT__: specified DMAX channel interrupts status to be disabled.
  *          This parameter can be one of the following values:
  *            @arg DMAX_IT_CH_BTC        Block transfer complete 
  *            @arg DMAX_IT_CH_TC         transfer complete 
  *            @arg DMAX_IT_CH_STRANSCLT  Source transaction complete 
  *            @arg DMAX_IT_CH_DTRANSCLT  destination transaction completed 
  *            @arg DMAX_IT_CH_SDECE      source decoding error 
  *            @arg DMAX_IT_CH_DDECE      destination decoding error 
  *            @arg DMAX_IT_CH_SSLVE      source slave error 
  *            @arg DMAX_IT_CH_DSLVE      destination slave error 
  *            @arg DMAX_IT_CH_LLIRDDECE  LLI Read Decoding Error 
  *            @arg DMAX_IT_CH_LLIWRDECE  LLI Write Decode Error 
  *            @arg DMAX_IT_CH_LLIRDSLVE  LLI read slave error 
  *            @arg DMAX_IT_CH_LLIWRSLVE  LLI Write Slave Error 
  *            @arg DMAX_IT_CH_LLIINVAE   LLI Invalid Error 
  *            @arg DMAX_IT_CH_MULBLKTYPE slave interface Multiple block type error 
  *            @arg DMAX_IT_CH_DECE       slave interface Decode error
  *            @arg DMAX_IT_CH_WR2ROE     slave interface writing read-only register Error
  *            @arg DMAX_IT_CH_RD2RWOE    slave interface reading write-only register Error
  *            @arg DMAX_IT_CH_WRONCHENE  slave interface Write channel enable error
  *            @arg DMAX_IT_CH_CLKCLR     channel lock clear 
  *            @arg DMAX_IT_CH_SSUSP      channel source suspend 
  *            @arg DMAX_IT_CH_SUSP       channel suspend
  *            @arg DMAX_IT_CH_DIS        channel disable
  *            @arg DMAX_IT_CH_ABORT      channel abort
  * @retval None
  */
#define __HAL_DMAX_DISABLE_IT_STATUS_CH(__HANDLE__, __INTERRUPT__)   CLEAR_BIT(((__HANDLE__)->Instance->CISER), __INTERRUPT__)

/**
  * @brief  Enables the specified DMAX channel interrupts.
  * @param  __HANDLE__: DMAX handle
  * @param __INTERRUPT__: specified DMAX commen interrupts to be enabled.
  *          This parameter can be one of the following values:
  *            @arg DMAX_IT_CH_BTC        Block transfer complete 
  *            @arg DMAX_IT_CH_TC         transfer complete 
  *            @arg DMAX_IT_CH_STRANSCLT  Source transaction complete 
  *            @arg DMAX_IT_CH_DTRANSCLT  destination transaction completed 
  *            @arg DMAX_IT_CH_SDECE      source decoding error 
  *            @arg DMAX_IT_CH_DDECE      destination decoding error 
  *            @arg DMAX_IT_CH_SSLVE      source slave error 
  *            @arg DMAX_IT_CH_DSLVE      destination slave error 
  *            @arg DMAX_IT_CH_LLIRDDECE  LLI Read Decoding Error 
  *            @arg DMAX_IT_CH_LLIWRDECE  LLI Write Decode Error 
  *            @arg DMAX_IT_CH_LLIRDSLVE  LLI read slave error 
  *            @arg DMAX_IT_CH_LLIWRSLVE  LLI Write Slave Error 
  *            @arg DMAX_IT_CH_LLIINVAE   LLI Invalid Error 
  *            @arg DMAX_IT_CH_MULBLKTYPE slave interface Multiple block type error 
  *            @arg DMAX_IT_CH_DECE       slave interface Decode error
  *            @arg DMAX_IT_CH_WR2ROE     slave interface writing read-only register Error
  *            @arg DMAX_IT_CH_RD2RWOE    slave interface reading write-only register Error
  *            @arg DMAX_IT_CH_WRONCHENE  slave interface Write channel enable error
  *            @arg DMAX_IT_CH_CLKCLR     channel lock clear 
  *            @arg DMAX_IT_CH_SSUSP      channel source suspend 
  *            @arg DMAX_IT_CH_SUSP       channel suspend
  *            @arg DMAX_IT_CH_DIS        channel disable
  *            @arg DMAX_IT_CH_ABORT      channel abort
  * @retval None
  */
#define __HAL_DMAX_ENABLE_IT_CH(__HANDLE__, __INTERRUPT__)   SET_BIT(((__HANDLE__)->Instance->CIER), __INTERRUPT__)

/**
  * @brief  Disables the specified DMAX channel interrupts.
  * @param  __HANDLE__: DMAX handle
  * @param __INTERRUPT__: specified DMAX commen interrupts to be disabled.
  *          This parameter can be one of the following values:
  *            @arg DMAX_IT_CH_BTC        Block transfer complete 
  *            @arg DMAX_IT_CH_TC         transfer complete 
  *            @arg DMAX_IT_CH_STRANSCLT  Source transaction complete 
  *            @arg DMAX_IT_CH_DTRANSCLT  destination transaction completed 
  *            @arg DMAX_IT_CH_SDECE      source decoding error 
  *            @arg DMAX_IT_CH_DDECE      destination decoding error 
  *            @arg DMAX_IT_CH_SSLVE      source slave error 
  *            @arg DMAX_IT_CH_DSLVE      destination slave error 
  *            @arg DMAX_IT_CH_LLIRDDECE  LLI Read Decoding Error 
  *            @arg DMAX_IT_CH_LLIWRDECE  LLI Write Decode Error 
  *            @arg DMAX_IT_CH_LLIRDSLVE  LLI read slave error 
  *            @arg DMAX_IT_CH_LLIWRSLVE  LLI Write Slave Error 
  *            @arg DMAX_IT_CH_LLIINVAE   LLI Invalid Error 
  *            @arg DMAX_IT_CH_MULBLKTYPE slave interface Multiple block type error 
  *            @arg DMAX_IT_CH_DECE       slave interface Decode error
  *            @arg DMAX_IT_CH_WR2ROE     slave interface writing read-only register Error
  *            @arg DMAX_IT_CH_RD2RWOE    slave interface reading write-only register Error
  *            @arg DMAX_IT_CH_WRONCHENE  slave interface Write channel enable error
  *            @arg DMAX_IT_CH_CLKCLR     channel lock clear 
  *            @arg DMAX_IT_CH_SSUSP      channel source suspend 
  *            @arg DMAX_IT_CH_SUSP       channel suspend
  *            @arg DMAX_IT_CH_DIS        channel disable
  *            @arg DMAX_IT_CH_ABORT      channel abort
  * @retval None
  */
#define __HAL_DMAX_DISABLE_IT_CH(__HANDLE__, __INTERRUPT__)   CLEAR_BIT(((__HANDLE__)->Instance->CIER), __INTERRUPT__)

/**
  * @brief  Check whether the specified DMAX channel interrupts is enabled or not.
  * @param  __HANDLE__: DMAX handle
  * @param  __INTERRUPT__: specifies the DMAX interrupt source to check.
  *          This parameter can be one of the following values:
  *            @arg DMAX_IT_CH_BTC        Block transfer complete 
  *            @arg DMAX_IT_CH_TC         transfer complete 
  *            @arg DMAX_IT_CH_STRANSCLT  Source transaction complete 
  *            @arg DMAX_IT_CH_DTRANSCLT  destination transaction completed 
  *            @arg DMAX_IT_CH_SDECE      source decoding error 
  *            @arg DMAX_IT_CH_DDECE      destination decoding error 
  *            @arg DMAX_IT_CH_SSLVE      source slave error 
  *            @arg DMAX_IT_CH_DSLVE      destination slave error 
  *            @arg DMAX_IT_CH_LLIRDDECE  LLI Read Decoding Error 
  *            @arg DMAX_IT_CH_LLIWRDECE  LLI Write Decode Error 
  *            @arg DMAX_IT_CH_LLIRDSLVE  LLI read slave error 
  *            @arg DMAX_IT_CH_LLIWRSLVE  LLI Write Slave Error 
  *            @arg DMAX_IT_CH_LLIINVAE   LLI Invalid Error 
  *            @arg DMAX_IT_CH_MULBLKTYPE slave interface Multiple block type error 
  *            @arg DMAX_IT_CH_DECE       slave interface Decode error
  *            @arg DMAX_IT_CH_WR2ROE     slave interface writing read-only register Error
  *            @arg DMAX_IT_CH_RD2RWOE    slave interface reading write-only register Error
  *            @arg DMAX_IT_CH_WRONCHENE  slave interface Write channel enable error
  *            @arg DMAX_IT_CH_CLKCLR     channel lock clear 
  *            @arg DMAX_IT_CH_SSUSP      channel source suspend 
  *            @arg DMAX_IT_CH_SUSP       channel suspend
  *            @arg DMAX_IT_CH_DIS        channel disable
  *            @arg DMAX_IT_CH_ABORT      channel abort
  * @retval The state of DMAX_IT (SET or RESET).
  */
#define __HAL_DMAX_GET_IT_CH(__HANDLE__, __INTERRUPT__)  (READ_BIT(((__HANDLE__)->Instance->CIER), __INTERRUPT__) == __INTERRUPT__)

/**
  * @brief  Get the specified DMAX channel interrupts flags.
  * @param  __HANDLE__: DMAX handle
  * @param  __FLAG__: Get the specified flag.
  *          This parameter can be one of the following values:
  *            @arg DMAX_FLAG_CH_BTC       Block transfer complete 
  *            @arg DMAX_FLAG_CH_TC        transfer complete 
  *            @arg DMAX_FLAG_CH_STRANSCLT Source transaction complete 
  *            @arg DMAX_FLAG_CH_DTRANSCLT destination transaction completed 
  *            @arg DMAX_FLAG_CH_SDECE     source decoding error 
  *            @arg DMAX_FLAG_CH_DDECE     destination decoding error 
  *            @arg DMAX_FLAG_CH_SSLVE     source slave error 
  *            @arg DMAX_FLAG_CH_DSLVE     destination slave error 
  *            @arg DMAX_FLAG_CH_LLIRDDECE LLI Read Decoding Error 
  *            @arg DMAX_FLAG_CH_LLIWRDECE LLI Write Decode Error 
  *            @arg DMAX_FLAG_CH_LLIRDSLVE LLI read slave error 
  *            @arg DMAX_FLAG_CH_LLIWRSLVE LLI Write Slave Error 
  *            @arg DMAX_FLAG_CH_LLIINVAE  LLI Invalid Error 
  *            @arg DMAX_FLAG_CH_MULBLKTYPEslave interface Multiple block type error 
  *            @arg DMAX_FLAG_CH_DECE      slave interface Decode error
  *            @arg DMAX_FLAG_CH_WR2ROE    slave interface writing read-only register Error
  *            @arg DMAX_FLAG_CH_RD2RWOE   slave interface reading write-only register Error
  *            @arg DMAX_FLAG_CH_WRONCHENE slave interface Write channel enable error
  *            @arg DMAX_FLAG_CH_CLKCLR    channel lock clear 
  *            @arg DMAX_FLAG_CH_SSUSP     channel source suspend 
  *            @arg DMAX_FLAG_CH_SUSP      channel suspend
  *            @arg DMAX_FLAG_CH_DIS       channel disable
  *            @arg DMAX_FLAG_CH_ABORT     channel abort
  * @retval The state of FLAG (SET or RESET).
  */
#define __HAL_DMAX_GET_FLAG_CH(__HANDLE__, __FLAG__)   (READ_BIT(((__HANDLE__)->Instance->CISR), __FLAG__) == __FLAG__)

/**
  * @brief  Clears the specified DMAX channel interrupts flags.
  * @param  __HANDLE__: DMAX handle
  * @param  __CLEAR_FLAG__: specifies the flag to clear.
  *          This parameter can be one of the following values:
  *              *            @arg DMAX_FLAG_CH_BTC       Block transfer complete 
  *            @arg DMAX_FLAG_CH_TC        transfer complete 
  *            @arg DMAX_FLAG_CH_STRANSCLT Source transaction complete 
  *            @arg DMAX_FLAG_CH_DTRANSCLT destination transaction completed 
  *            @arg DMAX_FLAG_CH_SDECE     source decoding error 
  *            @arg DMAX_FLAG_CH_DDECE     destination decoding error 
  *            @arg DMAX_FLAG_CH_SSLVE     source slave error 
  *            @arg DMAX_FLAG_CH_DSLVE     destination slave error 
  *            @arg DMAX_FLAG_CH_LLIRDDECE LLI Read Decoding Error 
  *            @arg DMAX_FLAG_CH_LLIWRDECE LLI Write Decode Error 
  *            @arg DMAX_FLAG_CH_LLIRDSLVE LLI read slave error 
  *            @arg DMAX_FLAG_CH_LLIWRSLVE LLI Write Slave Error 
  *            @arg DMAX_FLAG_CH_LLIINVAE  LLI Invalid Error 
  *            @arg DMAX_FLAG_CH_MULBLKTYPEslave interface Multiple block type error 
  *            @arg DMAX_FLAG_CH_DECE      slave interface Decode error
  *            @arg DMAX_FLAG_CH_WR2ROE    slave interface writing read-only register Error
  *            @arg DMAX_FLAG_CH_RD2RWOE   slave interface reading write-only register Error
  *            @arg DMAX_FLAG_CH_WRONCHENE slave interface Write channel enable error
  *            @arg DMAX_FLAG_CH_CLKCLR    channel lock clear 
  *            @arg DMAX_FLAG_CH_SSUSP     channel source suspend 
  *            @arg DMAX_FLAG_CH_SUSP      channel suspend
  *            @arg DMAX_FLAG_CH_DIS       channel disable
  *            @arg DMAX_FLAG_CH_ABORT     channel abort
  * @retval None
  */
#define __HAL_DMAX_CLEAR_FLAG_CH(__HANDLE__, __CLEAR_FLAG__)  ((__HANDLE__)->Instance->CICR = __CLEAR_FLAG__)

/**
  * @brief  Enables the specified DMAX channel Block interrupts.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_ENABLE_IT_CH_BLK(__HANDLE__)   SET_BIT(((__HANDLE__)->Instance->CCRH), DMAX_CCRH_BTCIE)

/**
  * @brief  Disables the specified DMAX channel Block interrupts.
  * @param  __HANDLE__: DMAX handle
  * @retval None
  */
#define __HAL_DMAX_DISABLE_IT_CH_BLK(__HANDLE__)   CLEAR_BIT(((__HANDLE__)->Instance->CCRH), DMAX_CCRH_BTCIE)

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

#endif /* __PY32H859_HAL_DMAX_EX_H */

/************************ (C) COPYRIGHT Puya *****END OF FILE******************/
