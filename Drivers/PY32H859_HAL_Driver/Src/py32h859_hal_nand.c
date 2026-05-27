/**
  ******************************************************************************
  * @file    py32h859_hal_nand.c
  * @author  MCU Application Team
  * @brief   NAND HAL module driver.
  *          This file provides a generic firmware to drive NAND memories mounted
  *          as external device.
  *
  @verbatim
  ==============================================================================
                         ##### How to use this driver #####
  ==============================================================================
    [..]
      This driver is a generic layered driver which contains a set of APIs used to
      control NAND flash memories. It uses the SMC layer functions to interface
      with NAND devices. This driver is used as follows:

      (+) NAND flash memory configuration sequence using the function HAL_NAND_Init()
          with control and timing parameters for both common and attribute spaces.

      (+) Read NAND flash memory maker and device IDs using the function
          HAL_NAND_Read_ID(). The read information is stored in the NAND_IDTypeDef
          structure declared by the function caller.

      (+) Access NAND flash memory by read/write operations using the functions
          HAL_NAND_Read_Page()/HAL_NAND_Read_SpareArea(),
          HAL_NAND_Write_Page()/HAL_NAND_Write_SpareArea()
          to read/write page(s)/spare area(s). These functions use specific device
          information (Block, page size..) predefined by the user in the NAND_DeviceConfigTypeDef
          structure. The read/write address information is contained by the Nand_Address_Typedef
          structure passed as parameter.

      (+) Perform NAND flash Reset chip operation using the function HAL_NAND_Reset().

      (+) Perform NAND flash erase block operation using the function HAL_NAND_Erase_Block().
          The erase block address information is contained in the Nand_Address_Typedef
          structure passed as parameter.

      (+) Read the NAND flash status operation using the function HAL_NAND_Read_Status().

      (+) You can also control the NAND device by calling the control APIs HAL_NAND_ECC_ModeConfig()
          to respectively configure the ECC code correction mode or the function HAL_NAND_GetECC()
          to get the ECC correction code or the function HAL_NAND_GetECCErrorLocation() to get 
          the ECC error location.

      (+) You can monitor the NAND device HAL state by calling the function
          HAL_NAND_GetState()

    [..]
      (@) This driver is a set of generic APIs which handle standard NAND flash operations.
          If a NAND flash device contains different operations and/or implementations,
          it should be implemented separately.

    *** Callback registration ***
    =============================================
    [..]
      The compilation define  USE_HAL_NAND_REGISTER_CALLBACKS when set to 1
      allows the user to configure dynamically the driver callbacks.

      Use Functions @ref HAL_NAND_RegisterCallback() to register a user callback,
      it allows to register following callbacks:
        (+) MspInitCallback    : NAND MspInit.
        (+) MspDeInitCallback  : NAND MspDeInit.
      This function takes as parameters the HAL peripheral handle, the Callback ID
      and a pointer to the user callback function.

      Use function @ref HAL_NAND_UnRegisterCallback() to reset a callback to the default
      weak (surcharged) function. It allows to reset following callbacks:
        (+) MspInitCallback    : NAND MspInit.
        (+) MspDeInitCallback  : NAND MspDeInit.
      This function) takes as parameters the HAL peripheral handle and the Callback ID.

      By default, after the @ref HAL_NAND_Init and if the state is HAL_NAND_STATE_RESET
      all callbacks are reset to the corresponding legacy weak (surcharged) functions.
      Exception done for MspInit and MspDeInit callbacks that are respectively
      reset to the legacy weak (surcharged) functions in the @ref HAL_NAND_Init
      and @ref  HAL_NAND_DeInit only when these callbacks are null (not registered beforehand).
      If not, MspInit or MspDeInit are not null, the @ref HAL_NAND_Init and @ref HAL_NAND_DeInit
      keep and use the user MspInit/MspDeInit callbacks (registered beforehand)

      Callbacks can be registered/unregistered in READY state only.
      Exception done for MspInit/MspDeInit callbacks that can be registered/unregistered
      in READY or RESET state, thus registered (user) MspInit/DeInit callbacks can be used
      during the Init/DeInit.
      In that case first register the MspInit/MspDeInit user callbacks
      using @ref HAL_NAND_RegisterCallback before calling @ref HAL_NAND_DeInit
      or @ref HAL_NAND_Init function.

      When The compilation define USE_HAL_NAND_REGISTER_CALLBACKS is set to 0 or
      not defined, the callback registering feature is not available
      and weak (surcharged) callbacks are used.

  @endverbatim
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

#ifdef HAL_NAND_MODULE_ENABLED

/** @defgroup NAND NAND
  * @brief NAND HAL module driver
  * @{
  */

/* Private typedef -----------------------------------------------------------*/
/* Private Constants ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
/* Exported functions ---------------------------------------------------------*/

/** @defgroup NAND_Exported_Functions NAND Exported Functions
  * @{
  */

/** @defgroup NAND_Exported_Functions_Group1 Initialization and de-initialization functions
  * @brief    Initialization and Configuration functions
  *
  @verbatim
  ==============================================================================
            ##### NAND Initialization and de-initialization functions #####
  ==============================================================================
  [..]
    This section provides functions allowing to initialize/de-initialize
    the NAND memory

@endverbatim
  * @{
  */

/**
  * @brief  Perform NAND memory Initialization sequence
  * @param  hnand pointer to a NAND_HandleTypeDef structure that contains
  *               the configuration information for NAND module.
  * @param  Timing pointer to timing structure
  * @retval HAL status
  */
HAL_StatusTypeDef  HAL_NAND_Init(NAND_HandleTypeDef *hnand, SMC_NAND_TimingTypeDef *Timing)
{
  /* Check the NAND handle state */
  if (hnand == NULL)
  {
    return HAL_ERROR;
  }

  if (hnand->State == HAL_NAND_STATE_RESET)
  {
    /* Allocate lock resource and initialize it */
    hnand->Lock = HAL_UNLOCKED;

#if (USE_HAL_NAND_REGISTER_CALLBACKS == 1)
    if(hnand->MspInitCallback == NULL)
    {
      hnand->MspInitCallback = HAL_NAND_MspInit;
    }
    hnand->ItCallback = HAL_NAND_ITCallback;

    /* Init the low level hardware */
    hnand->MspInitCallback(hnand);
#else
    /* Initialize the low level hardware (MSP) */
    HAL_NAND_MspInit(hnand);
#endif
  }

  /* Initialize NAND control Interface */
  (void)SMC_NAND_Init(hnand->Instance, &(hnand->Init));

  /* Initialize NAND timing Interface */
  (void)SMC_NAND_Timing_Init(hnand->Instance, Timing, hnand->Init.ChipSelect);
  
  /* Initialize NAND ECC configuration */
  (void)SMC_NAND_ECC_Init(hnand->Instance, &(hnand->ECC));

  /* Update the NAND controller state */
  hnand->State = HAL_NAND_STATE_READY;

  return HAL_OK;
}

/**
  * @brief  Perform NAND memory De-Initialization sequence
  * @param  hnand pointer to a NAND_HandleTypeDef structure that contains
  *                the configuration information for NAND module.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_NAND_DeInit(NAND_HandleTypeDef *hnand)
{
#if (USE_HAL_NAND_REGISTER_CALLBACKS == 1)
  if(hnand->MspDeInitCallback == NULL)
  {
    hnand->MspDeInitCallback = HAL_NAND_MspDeInit;
  }

  /* DeInit the low level hardware */
  hnand->MspDeInitCallback(hnand);
#else
  /* Initialize the low level hardware (MSP) */
  HAL_NAND_MspDeInit(hnand);
#endif

  /* Configure the NAND registers with their reset values */
  (void)SMC_NAND_DeInit(hnand->Instance, hnand->Init.ChipSelect);

  (void)SMC_NAND_ECC_DeInit(hnand->Instance);

  /* Reset the NAND controller state */
  hnand->State = HAL_NAND_STATE_RESET;

  /* Release Lock */
  __HAL_UNLOCK(hnand);

  return HAL_OK;
}

/**
  * @brief  NAND MSP Init
  * @param  hnand pointer to a NAND_HandleTypeDef structure that contains
  *                the configuration information for NAND module.
  * @retval None
  */
__weak void HAL_NAND_MspInit(NAND_HandleTypeDef *hnand)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hnand);

  /* NOTE : This function Should not be modified, when the callback is needed,
            the HAL_NAND_MspInit could be implemented in the user file
   */
}

/**
  * @brief  NAND MSP DeInit
  * @param  hnand pointer to a NAND_HandleTypeDef structure that contains
  *                the configuration information for NAND module.
  * @retval None
  */
__weak void HAL_NAND_MspDeInit(NAND_HandleTypeDef *hnand)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hnand);

  /* NOTE : This function Should not be modified, when the callback is needed,
            the HAL_NAND_MspDeInit could be implemented in the user file
   */
}


/**
  * @brief  This function handles NAND device interrupt request.
  * @param  hnand pointer to a NAND_HandleTypeDef structure that contains
  *                the configuration information for NAND module.
  * @retval HAL status
*/
void HAL_NAND_IRQHandler(NAND_HandleTypeDef *hnand)
{
  /* Check NAND interrupt flag */
  if (__SMC_NAND_GET_FLAG(SMC_FLAG_NAND_INTERRUPT_ENABLE) == SET)
  {
    if (__SMC_NAND_GET_FLAG(SMC_FLAG_NAND_INTERRUPT) == SET)
    {
      uint32_t index, deviceAddressToRead, deviceAddressToWrite, deviceAddress, columnAddress;
      
      if (hnand->State == HAL_NAND_STATE_BUSY_READ)
      {
        /* Select the NAND device address */
        if (hnand->Init.ChipSelect == SMC_NAND_CHIP_SELECT1)
        {
          deviceAddress = NAND_DEVICE1;
        }
        else /* SMC_NAND_CHIP_SELECT2 */
        {
          deviceAddress = NAND_DEVICE2;
        }
        
        /* Get Data into Buffer */
        deviceAddressToRead = deviceAddress | DATA_AREA | CS_CLEAR;
        for (index = 0U; index < ((hnand->Config.PageSize / 4U) - 1U); index++)
        {
          *(uint32_t *)(hnand->pReadBuffPtr) = *(uint32_t *)(deviceAddressToRead);
          (hnand->pReadBuffPtr)++;
        }
        if (READ_BIT(SMC->ECCCFGR, SMC_ECCCFGR_MODE) == SMC_NAND_ECC_MODE_BYPASS)
        {
          *(uint32_t *)(hnand->pReadBuffPtr) = *(uint32_t *)(deviceAddressToRead);
          (hnand->pReadBuffPtr)++;
        }
        else
        {
          deviceAddressToRead |= ECC_LAST;
          *(uint32_t *)(hnand->pReadBuffPtr) = *(uint32_t *)(deviceAddressToRead);
          (hnand->pReadBuffPtr)++;
        }
        hnand->NumPageToRead -= 1U;
        hnand->NandAddress += 1U;
        if (hnand->NumPageToRead == 0U)
        {
          hnand->State = HAL_NAND_STATE_READY;
        }
        else if (hnand->NandAddress < ((hnand->Config.BlockSize) * (hnand->Config.BlockNbr)))
        {
          if (hnand->ECC.ECCMode != SMC_NAND_ECC_MODE_BYPASS)
          {
            __SMC_NAND_ENABLE_IT(SMC_IT_NAND_ECC);
            __SMC_NAND_ENABLE_IT(SMC_IT_NAND_ECC_ABORT);
            __SMC_NAND_ENABLE_IT(SMC_IT_NAND_ECC_PASS);
          }
          
          /* Send read page command sequence */
          /* Cards with page size <= 512 bytes */
          if ((hnand->Config.PageSize) <= 512U)
          {
            if (((hnand->Config.BlockSize) * (hnand->Config.BlockNbr)) <= 65536U)
            {
              *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_3 | (NAND_CMD_AREA_A << 3U) | (NAND_CMD_AREA_TRUE1 << 11U) | END_CMD_VALID)) = (hnand->NandAddress << 8U);
              __DSB();
            }
            else /* ((hnand->Config.BlockSize)*(hnand->Config.BlockNbr)) > 65536 */
            {
              *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_4 | (NAND_CMD_AREA_A << 3U) | (NAND_CMD_AREA_TRUE1 << 11U) | END_CMD_VALID)) = (hnand->NandAddress << 8U);
              __DSB();
            }
          }
          else /* (hnand->Config.PageSize) > 512 */
          {
            if (((hnand->Config.BlockSize) * (hnand->Config.BlockNbr)) <= 65536U)
            {
              *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_4 | (NAND_CMD_AREA_A << 3U) | (NAND_CMD_AREA_TRUE1 << 11U) | END_CMD_VALID)) = (hnand->NandAddress << 16U);
              __DSB();
            }
            else /* ((hnand->Config.BlockSize)*(hnand->Config.BlockNbr)) > 65536 */
            {
              *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_5 | (NAND_CMD_AREA_A << 3U))) = (hnand->NandAddress << 16U);
              __DSB();
              *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_5 | (NAND_CMD_AREA_A << 3U))) = (hnand->NandAddress >> 16U);
              __DSB();
              *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_0 | (NAND_CMD_AREA_TRUE1 << 3U))) = 0x00U;
              __DSB();
            }
          }
        }
      }
      else if (hnand->State == HAL_NAND_STATE_BUSY_WRITE)
      {
        /* Select the NAND device address */
        if (hnand->Init.ChipSelect == SMC_NAND_CHIP_SELECT1)
        {
          deviceAddress = NAND_DEVICE1;
        }
        else /* SMC_NAND_CHIP_SELECT2 */
        {
          deviceAddress = NAND_DEVICE2;
        }
        
        hnand->NumPageToWrite -= 1U;
        hnand->NandAddress += 1U;
        if (hnand->NumPageToWrite == 0U)
        {
          hnand->State = HAL_NAND_STATE_READY;
        }
        else if (hnand->NandAddress < ((hnand->Config.BlockSize) * (hnand->Config.BlockNbr)))
        {
          if (hnand->ECC.ECCMode != SMC_NAND_ECC_MODE_BYPASS)
          {
            __SMC_NAND_ENABLE_IT(SMC_IT_NAND_ECC);
            __SMC_NAND_ENABLE_IT(SMC_IT_NAND_ECC_ABORT);
            __SMC_NAND_ENABLE_IT(SMC_IT_NAND_ECC_PASS);
          }
          
          /* Cards with page size <= 512 bytes */
          if ((hnand->Config.PageSize) <= 512U)
          {
            if (((hnand->Config.BlockSize) * (hnand->Config.BlockNbr)) <= 65536U)
            {
              *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_3 | (NAND_CMD_WRITE0 << 3U))) = (hnand->NandAddress << 8U);
              __DSB();
            }
            else /* ((hnand->Config.BlockSize)*(hnand->Config.BlockNbr)) > 65536 */
            {
              *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_4 | (NAND_CMD_WRITE0 << 3U))) = (hnand->NandAddress << 8U);
              __DSB();
            }
          }
          else /* (hnand->Config.PageSize) > 512 */
          {
            if (((hnand->Config.BlockSize) * (hnand->Config.BlockNbr)) <= 65536U)
            {
              *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_4 | (NAND_CMD_WRITE0 << 3U))) = (hnand->NandAddress << 16U);
              __DSB();
            }
            else /* ((hnand->Config.BlockSize)*(hnand->Config.BlockNbr)) > 65536 */
            {
              *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_5 | (NAND_CMD_WRITE0 << 3U))) = (hnand->NandAddress << 16U);
              __DSB();
              *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_5 | (NAND_CMD_WRITE0 << 3U))) = (hnand->NandAddress >> 16U);
              __DSB();
            }
          }

          /* Write data to memory */
          deviceAddressToWrite = deviceAddress | DATA_AREA | CS_CLEAR;
          
          for (index = 0U; index < ((hnand->Config.PageSize / 4U) - 1U); index++)
          {
            *(__IO uint32_t *)((uint32_t)deviceAddressToWrite) = *(hnand->pWriteBuffPtr);
            (hnand->pWriteBuffPtr)++;
            __DSB();
          }
          
          if (READ_BIT(SMC->ECCCFGR, SMC_ECCCFGR_MODE) == SMC_NAND_ECC_MODE_BYPASS)
          {
            *(__IO uint32_t *)((uint32_t)deviceAddressToWrite) = *(hnand->pWriteBuffPtr);
            (hnand->pWriteBuffPtr)++;
            __DSB();
            *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_0 | (NAND_CMD_WRITE_TRUE1 << 3U))) = 0x00U;
            __DSB();
          }
          else if (READ_BIT(SMC->ECCCFGR, SMC_ECCCFGR_MODE) == SMC_NAND_ECC_MODE_BUS)
          {
            deviceAddressToWrite |= ECC_LAST;
            *(__IO uint32_t *)((uint32_t)deviceAddressToWrite) = *(hnand->pWriteBuffPtr);
            (hnand->pWriteBuffPtr)++;
            __DSB();
            *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_0 | (NAND_CMD_WRITE_TRUE1 << 3U))) = 0x00U;
            __DSB();
          }
          else
          {
            deviceAddressToWrite |= ECC_LAST | (NAND_CMD_WRITE_TRUE1 << 11U) | END_CMD_VALID;
            *(__IO uint32_t *)((uint32_t)deviceAddressToWrite) = *(hnand->pWriteBuffPtr);
            (hnand->pWriteBuffPtr)++;
            __DSB();
          }
        }
      }
      else if (hnand->State == HAL_NAND_STATE_BUSY_SPARE_READ)
      {
        /* Select the NAND device address */
        if (hnand->Init.ChipSelect == SMC_NAND_CHIP_SELECT1)
        {
          deviceAddress = NAND_DEVICE1;
        }
        else /* SMC_NAND_CHIP_SELECT2 */
        {
          deviceAddress = NAND_DEVICE2;
        }
        
        /* Get Data into Buffer */
        deviceAddressToRead = (deviceAddress | DATA_AREA);
        
        for (index = 0U; index < (hnand->Config.SpareAreaSize / 4U); index++)
        {
          *(uint32_t *)(hnand->pReadBuffPtr) = *(uint32_t *)deviceAddressToRead;
          (hnand->pReadBuffPtr)++;
        }
        /* Column in page address */
        columnAddress = COLUMN_ADDRESS(hnand);
        hnand->NumPageToRead -= 1U;
        hnand->NandAddress += 1U;
        if (hnand->NumPageToRead == 0U)
        {
          hnand->State = HAL_NAND_STATE_READY;
        }
        else if (hnand->NandAddress < ((hnand->Config.BlockSize) * (hnand->Config.BlockNbr)))
        {
          /* Cards with page size <= 512 bytes */
          if ((hnand->Config.PageSize) <= 512U)
          {
            if (((hnand->Config.BlockSize) * (hnand->Config.BlockNbr)) <= 65536U)
            {
              *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_3 | (NAND_CMD_AREA_C << 3U) | (NAND_CMD_AREA_TRUE1 << 11U) | NAND_CMD_AREA_TRUE1)) = (hnand->NandAddress << 8U);
              __DSB();
            }
            else /* ((hnand->Config.BlockSize)*(hnand->Config.BlockNbr)) > 65536 */
            {
              *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_4 | (NAND_CMD_AREA_C << 3U) | (NAND_CMD_AREA_TRUE1 << 11U) | NAND_CMD_AREA_TRUE1)) = (hnand->NandAddress << 8U);
              __DSB();
            }
          }
          else /* (hnand->Config.PageSize) > 512 */
          {
            /* Send read spare area command sequence */
            if (((hnand->Config.BlockSize) * (hnand->Config.BlockNbr)) <= 65536U)
            {
              *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_4 | (NAND_CMD_AREA_A << 3U) | (NAND_CMD_AREA_TRUE1 << 11U) | NAND_CMD_AREA_TRUE1)) = ((hnand->NandAddress << 16U) | columnAddress);
              __DSB();
            }
            else /* ((hnand->Config.BlockSize)*(hnand->Config.BlockNbr)) > 65536 */
            {
              *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_5 | (NAND_CMD_AREA_A << 3U))) = ((hnand->NandAddress << 16U) | columnAddress);
              __DSB();
              *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_5 | (NAND_CMD_AREA_A << 3U))) = ((hnand->NandAddress >> 16U));
              __DSB();
              *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_0 | (NAND_CMD_AREA_TRUE1 << 3U))) = 0x00U;
              __DSB();
            }
          }
        }
      }
      else if (hnand->State == HAL_NAND_STATE_BUSY_SPARE_WRITE)
      {
        /* Select the NAND device address */
        if (hnand->Init.ChipSelect == SMC_NAND_CHIP_SELECT1)
        {
          deviceAddress = NAND_DEVICE1;
        }
        else /* SMC_NAND_CHIP_SELECT2 */
        {
          deviceAddress = NAND_DEVICE2;
        }
        /* Column in page address */
        columnAddress = COLUMN_ADDRESS(hnand);
        hnand->NumPageToWrite -= 1U;
        hnand->NandAddress += 1U;
        if (hnand->NumPageToWrite == 0U)
        {
          hnand->State = HAL_NAND_STATE_READY;
        }
        else if (hnand->NandAddress < ((hnand->Config.BlockSize) * (hnand->Config.BlockNbr)))
        {
          /* Cards with page size <= 512 bytes */
          if ((hnand->Config.PageSize) <= 512U)
          {
            /* Send write Spare area command sequence */
            *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_0 | (NAND_CMD_AREA_C << 3U))) = 0x00U;
            __DSB();

            if (((hnand->Config.BlockSize) * (hnand->Config.BlockNbr)) <= 65536U)
            {
              *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_3 | (NAND_CMD_WRITE0 << 3U))) = (hnand->NandAddress << 8U);
              __DSB();
            }
            else /* ((hnand->Config.BlockSize)*(hnand->Config.BlockNbr)) > 65536 */
            {
              *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_4 | (NAND_CMD_WRITE0 << 3U))) = (hnand->NandAddress << 8U);
              __DSB();
            }
          }
          else /* (hnand->Config.PageSize) > 512 */
          {
            /* Send write Spare area command sequence */
            *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_0 | (NAND_CMD_AREA_A << 3U))) = 0x00U;
            __DSB();
            
            if (((hnand->Config.BlockSize) * (hnand->Config.BlockNbr)) <= 65536U)
            {
              *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_4 | (NAND_CMD_WRITE0 << 3U))) = ((hnand->NandAddress << 16U) | columnAddress);
              __DSB();
            }
            else /* ((hnand->Config.BlockSize)*(hnand->Config.BlockNbr)) > 65536 */
            {
              *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_5 | (NAND_CMD_WRITE0 << 3U))) = ((hnand->NandAddress << 16U) | columnAddress);
              __DSB();
              *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_5 | (NAND_CMD_WRITE0 << 3U))) = (hnand->NandAddress >> 16U);
              __DSB();
            }
          }

          /* Write data to memory */
          deviceAddressToWrite = deviceAddress | DATA_AREA;
          
          for (index = 0U; index < (hnand->Config.SpareAreaSize / 4U); index++)
          {
            *(__IO uint32_t *)deviceAddressToWrite = *(hnand->pWriteBuffPtr);
            (hnand->pWriteBuffPtr)++;
            __DSB();
          }
          
          *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_0 | (NAND_CMD_WRITE_TRUE1 << 3U))) = 0x00U;
          __DSB();
        }
      }
      else if ((hnand->State == HAL_NAND_STATE_BUSY_RESET) || \
               (hnand->State == HAL_NAND_STATE_BUSY_ERASE) || \
               (hnand->State == HAL_NAND_STATE_BUSY_ID))
      {
        hnand->State = HAL_NAND_STATE_READY;
      }
      
      /* NAND interrupt callback*/
  #if (USE_HAL_NAND_REGISTER_CALLBACKS == 1)
      hnand->ItCallback(hnand);
  #else
      HAL_NAND_ITCallback(hnand);
  #endif

      /* Clear NAND interrupt pending bit */
      __SMC_NAND_CLEAR_FLAG(SMC_FLAG_NAND_INTERRUPT);

      if (hnand->State == HAL_NAND_STATE_READY)
      {
        __SMC_NAND_DISABLE_IT(SMC_IT_NAND);
      }
    }
  }

  /* Check NAND ECC interrupt flag */
  if (__SMC_NAND_GET_FLAG(SMC_FLAG_NAND_ECC_INTERRUPT_ENABLE) == SET)
  {
    if (__SMC_NAND_GET_FLAG(SMC_FLAG_NAND_ECC_INTERRUPT) == SET)
    {
      if (__SMC_NAND_GET_FLAG(SMC_FLAG_NAND_ECC_BLOCK1_RAW_INTERRUPTT) == SET)
      {
        /* NAND ECC interrupt callback */
        #if (USE_HAL_NAND_REGISTER_CALLBACKS == 1)
            hnand->ECCItCallback(hnand);
        #else
            HAL_NAND_ECC_ITCallback(hnand);
        #endif
      }
      if (__SMC_NAND_GET_FLAG(SMC_FLAG_NAND_ECC_BLOCK2_RAW_INTERRUPTT) == SET)
      {
        /* NAND ECC interrupt callback */
        #if (USE_HAL_NAND_REGISTER_CALLBACKS == 1)
            hnand->ECCItCallback(hnand);
        #else
            HAL_NAND_ECC_ITCallback(hnand);
        #endif
      }
      if (__SMC_NAND_GET_FLAG(SMC_FLAG_NAND_ECC_BLOCK3_RAW_INTERRUPTT) == SET)
      {
        /* NAND ECC interrupt callback */
        #if (USE_HAL_NAND_REGISTER_CALLBACKS == 1)
            hnand->ECCItCallback(hnand);
        #else
            HAL_NAND_ECC_ITCallback(hnand);
        #endif
      }
      if (__SMC_NAND_GET_FLAG(SMC_FLAG_NAND_ECC_BLOCK4_RAW_INTERRUPTT) == SET)
      {
        /* NAND ECC interrupt callback */
        #if (USE_HAL_NAND_REGISTER_CALLBACKS == 1)
            hnand->ECCItCallback(hnand);
        #else
            HAL_NAND_ECC_ITCallback(hnand);
        #endif
      }
      if (__SMC_NAND_GET_FLAG(SMC_FLAG_NAND_ECC_BLOCK5_RAW_INTERRUPTT) == SET)
      {
        /* NAND ECC interrupt callback */
        #if (USE_HAL_NAND_REGISTER_CALLBACKS == 1)
            hnand->ECCItCallback(hnand);
        #else
            HAL_NAND_ECC_ITCallback(hnand);
        #endif
      }
      if (__SMC_NAND_GET_FLAG(SMC_FLAG_NAND_ECC_ABORT_INTERRUPTT) == SET)
      {
        /* NAND ECC interrupt callback */
        #if (USE_HAL_NAND_REGISTER_CALLBACKS == 1)
            hnand->ECCItCallback(hnand);
        #else
            HAL_NAND_ECC_ITCallback(hnand);
        #endif
        
        __SMC_NAND_CLEAR_FLAG(SMC_FLAG_NAND_ECC_ABORT_INTERRUPTT);
      }
      
      /* Clear NAND ECC interrupt flag */
      __SMC_NAND_CLEAR_FLAG(SMC_FLAG_NAND_ECC_BLOCK1_RAW_INTERRUPTT);
      
      if (__SMC_NAND_GET_FLAG(SMC_FLAG_NAND_ECC_BUSY) != SET)
      {
        __SMC_NAND_DISABLE_IT(SMC_IT_NAND_ECC);
        __SMC_NAND_DISABLE_IT(SMC_IT_NAND_ECC_ABORT);
        __SMC_NAND_DISABLE_IT(SMC_IT_NAND_ECC_PASS);
      }
    }
  }
}

/**
  * @brief  NAND interrupt feature callback
  * @param  hnand pointer to a NAND_HandleTypeDef structure that contains
  *                the configuration information for NAND module.
  * @retval None
  */
__weak void HAL_NAND_ITCallback(NAND_HandleTypeDef *hnand)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hnand);

  /* NOTE : This function Should not be modified, when the callback is needed,
            the HAL_NAND_ITCallback could be implemented in the user file
   */
}

__weak void HAL_NAND_ECC_ITCallback(NAND_HandleTypeDef *hnand)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hnand);

  /* NOTE : This function Should not be modified, when the callback is needed,
            the HAL_NAND_ECC_ITCallback could be implemented in the user file
   */
}
/**
  * @}
  */

/** @defgroup NAND_Exported_Functions_Group2 Input and Output functions
  * @brief    Input Output and memory control functions
  *
  @verbatim
  ==============================================================================
                    ##### NAND Input and Output functions #####
  ==============================================================================
  [..]
    This section provides functions allowing to use and control the NAND
    memory

@endverbatim
  * @{
  */

/**
  * @brief  Read the NAND memory electronic signature
  * @param  hnand pointer to a NAND_HandleTypeDef structure that contains
  *               the configuration information for NAND module.
  * @param  pNAND_ID NAND ID structure
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_NAND_Read_ID(NAND_HandleTypeDef *hnand, NAND_IDTypeDef *pNAND_ID)
{
  __IO uint32_t data = 0;
  __IO uint32_t data1 = 0;
  uint32_t deviceAddress;

  /* Check the NAND controller state */
  if (hnand->State == HAL_NAND_STATE_READY)
  {
    /* Process Locked */
    __HAL_LOCK(hnand);

    /* Update the NAND controller state */
    hnand->State = HAL_NAND_STATE_BUSY_ID;

    /* Identify the device address */
    /* Select the NAND device address */
    if (hnand->Init.ChipSelect == SMC_NAND_CHIP_SELECT1)
    {
      deviceAddress = NAND_DEVICE1;
    }
    else /* SMC_NAND_CHIP_SELECT2 */
    {
      deviceAddress = NAND_DEVICE2;
    }
    
    /* Send Read ID command sequence */
    *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_1 | (NAND_CMD_READID << 3U))) = 0x00U;
    __DSB();

    /* Read the electronic signature from NAND flash */
    if (hnand->Init.MemoryDataWidth == SMC_NAND_MEM_BUS_WIDTH_8)
    {
      data = *(__IO uint32_t *)(deviceAddress | DATA_AREA);

      /* Return the data read */
      pNAND_ID->Maker_Id   = ADDR_1ST_CYCLE(data);
      pNAND_ID->Device_Id  = ADDR_2ND_CYCLE(data);
      pNAND_ID->Third_Id   = ADDR_3RD_CYCLE(data);
      pNAND_ID->Fourth_Id  = ADDR_4TH_CYCLE(data);
    }
    else
    {
      data = *(__IO uint32_t *)(deviceAddress | DATA_AREA);
      data1 = *(__IO uint32_t *)(deviceAddress | DATA_AREA);

      /* Return the data read */
      pNAND_ID->Maker_Id   = ADDR_1ST_CYCLE(data);
      pNAND_ID->Device_Id  = ADDR_3RD_CYCLE(data);
      pNAND_ID->Third_Id   = ADDR_1ST_CYCLE(data1);
      pNAND_ID->Fourth_Id  = ADDR_3RD_CYCLE(data1);
    }

    /* Update the NAND controller state */
    hnand->State = HAL_NAND_STATE_READY;

    /* Process unlocked */
    __HAL_UNLOCK(hnand);
  }
  else if(hnand->State == HAL_NAND_STATE_ERROR)
  {
    return HAL_ERROR;
  }
  else
  {
    return HAL_BUSY;
  }

  return HAL_OK;
}

/**
  * @brief  NAND memory reset
  * @param  hnand pointer to a NAND_HandleTypeDef structure that contains
  *                the configuration information for NAND module.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_NAND_Reset(NAND_HandleTypeDef *hnand)
{
  uint32_t deviceAddress;
  uint32_t tickstart;

  /* Check the NAND controller state */
  if (hnand->State == HAL_NAND_STATE_READY)
  {
    /* Process Locked */
    __HAL_LOCK(hnand);

    /* Update the NAND controller state */
    hnand->State = HAL_NAND_STATE_BUSY_RESET;

    /* Identify the device address */
    /* Select the NAND device address */
    if (hnand->Init.ChipSelect == SMC_NAND_CHIP_SELECT1)
    {
      deviceAddress = NAND_DEVICE1;
    }
    else /* SMC_NAND_CHIP_SELECT2 */
    {
      deviceAddress = NAND_DEVICE2;
    }
    
    __SMC_NAND_CLEAR_FLAG(SMC_FLAG_NAND_INTERRUPT);

    /* Send NAND reset command */
    *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_0 | (NAND_CMD_RESET << 3U))) = 0x00U;
    
    /* Get tick */
    tickstart = HAL_GetTick();

    /* Read status until NAND is ready */
    while (HAL_NAND_Read_Status(hnand) != NAND_READY)
    {
      if ((HAL_GetTick() - tickstart) > NAND_WRITE_TIMEOUT)
      {
        /* Update the NAND controller state */
        hnand->State = HAL_NAND_STATE_ERROR;

        /* Process unlocked */
        __HAL_UNLOCK(hnand);

        return HAL_TIMEOUT;
      }
    }

    __SMC_NAND_CLEAR_FLAG(SMC_FLAG_NAND_INTERRUPT);

    /* Update the NAND controller state */
    hnand->State = HAL_NAND_STATE_READY;

    /* Process unlocked */
    __HAL_UNLOCK(hnand);
  }
  else if(hnand->State == HAL_NAND_STATE_ERROR)
  {
    return HAL_ERROR;
  }
  else
  {
    return HAL_BUSY;
  }

  return HAL_OK;

}

/**
  * @brief  NAND memory reset
  * @param  hnand pointer to a NAND_HandleTypeDef structure that contains
  *                the configuration information for NAND module.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_NAND_Reset_IT(NAND_HandleTypeDef *hnand)
{
  uint32_t deviceAddress;

  /* Check the NAND controller state */
  if (hnand->State == HAL_NAND_STATE_READY)
  {
    /* Process Locked */
    __HAL_LOCK(hnand);

    /* Update the NAND controller state */
    hnand->State = HAL_NAND_STATE_BUSY_RESET;

    /* Identify the device address */
    /* Select the NAND device address */
    if (hnand->Init.ChipSelect == SMC_NAND_CHIP_SELECT1)
    {
      deviceAddress = NAND_DEVICE1;
    }
    else /* SMC_NAND_CHIP_SELECT2 */
    {
      deviceAddress = NAND_DEVICE2;
    }
    
    __SMC_NAND_CLEAR_FLAG(SMC_FLAG_NAND_INTERRUPT);
    __SMC_NAND_ENABLE_IT(SMC_IT_NAND);

    /* Send NAND reset command */
    *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_0 | (NAND_CMD_RESET << 3U))) = 0x00U;

    /* Process unlocked */
    __HAL_UNLOCK(hnand);
  }
  else if(hnand->State == HAL_NAND_STATE_ERROR)
  {
    return HAL_ERROR;
  }
  else
  {
    return HAL_BUSY;
  }

  return HAL_OK;

}

/**
  * @brief  Configure the device: Enter the physical parameters of the device
  * @param  hnand pointer to a NAND_HandleTypeDef structure that contains
  *                the configuration information for NAND module.
  * @param  pDeviceConfig  pointer to NAND_DeviceConfigTypeDef structure
  * @retval HAL status
  */
HAL_StatusTypeDef  HAL_NAND_ConfigDevice(NAND_HandleTypeDef *hnand, NAND_DeviceConfigTypeDef *pDeviceConfig)
{
  hnand->Config.PageSize           = pDeviceConfig->PageSize;
  hnand->Config.SpareAreaSize      = pDeviceConfig->SpareAreaSize;
  hnand->Config.BlockSize          = pDeviceConfig->BlockSize;
  hnand->Config.BlockNbr           = pDeviceConfig->BlockNbr;
  hnand->Config.PlaneSize          = pDeviceConfig->PlaneSize;
  hnand->Config.PlaneNbr           = pDeviceConfig->PlaneNbr;
  hnand->Config.ExtraCommandEnable = pDeviceConfig->ExtraCommandEnable;

  return HAL_OK;
}

/**
  * @brief  Read Page(s) from NAND memory block
  * @param  hnand pointer to a NAND_HandleTypeDef structure that contains
  *                the configuration information for NAND module.
  * @param  pAddress  pointer to NAND address structure
  * @param  pBuffer  pointer to destination read buffer
  * @param  NumPageToRead  number of pages to read from block
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_NAND_Read_Page(NAND_HandleTypeDef *hnand, NAND_AddressTypeDef *pAddress, uint32_t *pBuffer, uint32_t NumPageToRead)
{
  uint32_t index;
  uint32_t tickstart;
  uint32_t deviceAddress, nandAddress, nbpages = NumPageToRead, deviceAddressToRead;

  /* Check the NAND controller state */
  if (hnand->State == HAL_NAND_STATE_READY)
  {
    /* Process Locked */
    __HAL_LOCK(hnand);

    /* Update the NAND controller state */
    hnand->State = HAL_NAND_STATE_BUSY_READ;

    /* Identify the device address */
    /* Select the NAND device address */
    if (hnand->Init.ChipSelect == SMC_NAND_CHIP_SELECT1)
    {
      deviceAddress = NAND_DEVICE1;
    }
    else /* SMC_NAND_CHIP_SELECT2 */
    {
      deviceAddress = NAND_DEVICE2;
    }

    /* NAND raw address calculation */
    nandAddress = ARRAY_ADDRESS(pAddress, hnand);
    
    __SMC_NAND_CLEAR_FLAG(SMC_FLAG_NAND_INTERRUPT);

    /* Page(s) read loop */
    hnand->pReadBuffPtr = pBuffer;
    while ((nbpages != 0U) && (nandAddress < ((hnand->Config.BlockSize) * (hnand->Config.BlockNbr))))
    {
      /* Send read page command sequence */
      /* Cards with page size <= 512 bytes */
      if ((hnand->Config.PageSize) <= 512U)
      {
        if (((hnand->Config.BlockSize) * (hnand->Config.BlockNbr)) <= 65536U)
        {
          *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_3 | (NAND_CMD_AREA_A << 3U) | (NAND_CMD_AREA_TRUE1 << 11U) | END_CMD_VALID)) = (nandAddress << 8U);
          __DSB();
        }
        else /* ((hnand->Config.BlockSize)*(hnand->Config.BlockNbr)) > 65536 */
        {
          *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_4 | (NAND_CMD_AREA_A << 3U) | (NAND_CMD_AREA_TRUE1 << 11U) | END_CMD_VALID)) = (nandAddress << 8U);
          __DSB();
        }
      }
      else /* (hnand->Config.PageSize) > 512 */
      {
        if (((hnand->Config.BlockSize) * (hnand->Config.BlockNbr)) <= 65536U)
        {
          *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_4 | (NAND_CMD_AREA_A << 3U) | (NAND_CMD_AREA_TRUE1 << 11U) | END_CMD_VALID)) = (nandAddress << 16U);
          __DSB();
        }
        else /* ((hnand->Config.BlockSize)*(hnand->Config.BlockNbr)) > 65536 */
        {
          *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_5 | (NAND_CMD_AREA_A << 3U))) = (nandAddress << 16U);
          __DSB();
          *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_5 | (NAND_CMD_AREA_A << 3U))) = (nandAddress >> 16U);
          __DSB();
          *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_0 | (NAND_CMD_AREA_TRUE1 << 3U))) = 0x00U;
          __DSB();
        }
      }

      if (hnand->Config.ExtraCommandEnable == ENABLE)
      {
        /* Get tick */
        tickstart = HAL_GetTick();

        /* Read status until NAND is ready */
        while (HAL_NAND_Read_Status(hnand) != NAND_READY)
        {
          if ((HAL_GetTick() - tickstart) > NAND_WRITE_TIMEOUT)
          {
            /* Update the NAND controller state */
            hnand->State = HAL_NAND_STATE_ERROR;

            /* Process unlocked */
            __HAL_UNLOCK(hnand);

            return HAL_TIMEOUT;
          }
        }

        /* Go back to read mode */
        *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_0 | (0x00U << 3U))) = (0U << 16U);
        __DSB();
      }
      
      __SMC_NAND_CLEAR_FLAG(SMC_FLAG_NAND_INTERRUPT);

      /* Get Data into Buffer */
      deviceAddressToRead = deviceAddress | DATA_AREA | CS_CLEAR;
      for (index = 0U; index < ((hnand->Config.PageSize / 4U) - 1U); index++)
      {
        *(uint32_t *)(hnand->pReadBuffPtr) = *(uint32_t *)(deviceAddressToRead);
        (hnand->pReadBuffPtr)++;
      }
      if (READ_BIT(SMC->ECCCFGR, SMC_ECCCFGR_MODE) == SMC_NAND_ECC_MODE_BYPASS)
      {
        *(uint32_t *)(hnand->pReadBuffPtr) = *(uint32_t *)(deviceAddressToRead);
        (hnand->pReadBuffPtr)++;
      }
      else
      {
        deviceAddressToRead |= ECC_LAST;
        *(uint32_t *)(hnand->pReadBuffPtr) = *(uint32_t *)(deviceAddressToRead);
        (hnand->pReadBuffPtr)++;
      }
      
      /* Decrement pages to read */
      nbpages--;

      /* Increment the NAND address */
      nandAddress = (uint32_t)(nandAddress + 1U);
    }

    /* Update the NAND controller state */
    hnand->State = HAL_NAND_STATE_READY;

    /* Process unlocked */
    __HAL_UNLOCK(hnand);
  }
  else if(hnand->State == HAL_NAND_STATE_ERROR)
  {
    return HAL_ERROR;
  }
  else
  {
    return HAL_BUSY;
  }

  return HAL_OK;
}

/**
  * @brief  Read Page from NAND memory block
  * @param  hnand pointer to a NAND_HandleTypeDef structure that contains
  *                the configuration information for NAND module.
  * @param  pAddress  pointer to NAND address structure
  * @param  pBuffer  pointer to destination read buffer
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_NAND_Read_Page_IT(NAND_HandleTypeDef *hnand, NAND_AddressTypeDef *pAddress, uint32_t *pBuffer, uint32_t NumPageToRead)
{
  uint32_t deviceAddress;

  /* Check the NAND controller state */
  if (hnand->State == HAL_NAND_STATE_READY)
  {
    /* Process Locked */
    __HAL_LOCK(hnand);

    /* Update the NAND controller state */
    hnand->State = HAL_NAND_STATE_BUSY_READ;

    hnand->NumPageToRead = NumPageToRead;

    /* Identify the device address */
    /* Select the NAND device address */
    if (hnand->Init.ChipSelect == SMC_NAND_CHIP_SELECT1)
    {
      deviceAddress = NAND_DEVICE1;
    }
    else /* SMC_NAND_CHIP_SELECT2 */
    {
      deviceAddress = NAND_DEVICE2;
    }
    /* NAND raw address calculation */
    hnand->NandAddress = ARRAY_ADDRESS(pAddress, hnand);
    
    __SMC_NAND_CLEAR_FLAG(SMC_FLAG_NAND_INTERRUPT);
    __SMC_NAND_ENABLE_IT(SMC_IT_NAND);
    if (hnand->ECC.ECCMode != SMC_NAND_ECC_MODE_BYPASS)
    {
      __SMC_NAND_ENABLE_IT(SMC_IT_NAND_ECC);
      __SMC_NAND_ENABLE_IT(SMC_IT_NAND_ECC_ABORT);
      __SMC_NAND_ENABLE_IT(SMC_IT_NAND_ECC_PASS);
    }
    
    /* Page(s) read loop */
    hnand->pReadBuffPtr = pBuffer;
    if ((hnand->NandAddress < ((hnand->Config.BlockSize) * (hnand->Config.BlockNbr))))
    {
      /* Send read page command sequence */
      /* Cards with page size <= 512 bytes */
      if ((hnand->Config.PageSize) <= 512U)
      {
        if (((hnand->Config.BlockSize) * (hnand->Config.BlockNbr)) <= 65536U)
        {
          *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_3 | (NAND_CMD_AREA_A << 3U) | (NAND_CMD_AREA_TRUE1 << 11U) | END_CMD_VALID)) = (hnand->NandAddress << 8U);
          __DSB();
        }
        else /* ((hnand->Config.BlockSize)*(hnand->Config.BlockNbr)) > 65536 */
        {
          *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_4 | (NAND_CMD_AREA_A << 3U) | (NAND_CMD_AREA_TRUE1 << 11U) | END_CMD_VALID)) = (hnand->NandAddress << 8U);
          __DSB();
        }
      }
      else /* (hnand->Config.PageSize) > 512 */
      {
        if (((hnand->Config.BlockSize) * (hnand->Config.BlockNbr)) <= 65536U)
        {
          *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_4 | (NAND_CMD_AREA_A << 3U) | (NAND_CMD_AREA_TRUE1 << 11U) | END_CMD_VALID)) = (hnand->NandAddress << 16U);
          __DSB();
        }
        else /* ((hnand->Config.BlockSize)*(hnand->Config.BlockNbr)) > 65536 */
        {
          *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_5 | (NAND_CMD_AREA_A << 3U))) = (hnand->NandAddress << 16U);
          __DSB();
          *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_5 | (NAND_CMD_AREA_A << 3U))) = (hnand->NandAddress >> 16U);
          __DSB();
          *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_0 | (NAND_CMD_AREA_TRUE1 << 3U))) = 0x00U;
          __DSB();
        }
      }
    }
    /* Process unlocked */
    __HAL_UNLOCK(hnand);
  }
  else if(hnand->State == HAL_NAND_STATE_ERROR)
  {
    return HAL_ERROR;
  }
  else
  {
    return HAL_BUSY;
  }

  return HAL_OK;
}

/**
  * @brief  Write Page(s) to NAND memory block
  * @param  hnand pointer to a NAND_HandleTypeDef structure that contains
  *                the configuration information for NAND module.
  * @param  pAddress  pointer to NAND address structure
  * @param  pBuffer  pointer to source buffer to write
  * @param  NumPageToWrite   number of pages to write to block
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_NAND_Write_Page(NAND_HandleTypeDef *hnand, NAND_AddressTypeDef *pAddress, uint32_t *pBuffer, uint32_t NumPageToWrite)
{
  uint32_t index;
  uint32_t tickstart;
  uint32_t deviceAddress, nandAddress, nbpages = NumPageToWrite, deviceAddressToWrite;

  /* Check the NAND controller state */
  if (hnand->State == HAL_NAND_STATE_READY)
  {
    /* Process Locked */
    __HAL_LOCK(hnand);

    /* Update the NAND controller state */
    hnand->State = HAL_NAND_STATE_BUSY_WRITE;

    /* Identify the device address */
    /* Select the NAND device address */
    if (hnand->Init.ChipSelect == SMC_NAND_CHIP_SELECT1)
    {
      deviceAddress = NAND_DEVICE1;
    }
    else /* SMC_NAND_CHIP_SELECT2 */
    {
      deviceAddress = NAND_DEVICE2;
    }

    /* NAND raw address calculation */
    nandAddress = ARRAY_ADDRESS(pAddress, hnand);

    __SMC_NAND_CLEAR_FLAG(SMC_FLAG_NAND_INTERRUPT);
    
    /* Page(s) write loop */
    hnand->pWriteBuffPtr = pBuffer;
    while ((nbpages != 0U) && (nandAddress < ((hnand->Config.BlockSize) * (hnand->Config.BlockNbr))))
    {
      /* Cards with page size <= 512 bytes */
      if ((hnand->Config.PageSize) <= 512U)
      {
        if (((hnand->Config.BlockSize) * (hnand->Config.BlockNbr)) <= 65536U)
        {
          *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_3 | (NAND_CMD_WRITE0 << 3U))) = (nandAddress << 8U);
          __DSB();
        }
        else /* ((hnand->Config.BlockSize)*(hnand->Config.BlockNbr)) > 65536 */
        {
          *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_4 | (NAND_CMD_WRITE0 << 3U))) = (nandAddress << 8U);
          __DSB();
        }
      }
      else /* (hnand->Config.PageSize) > 512 */
      {
        if (((hnand->Config.BlockSize) * (hnand->Config.BlockNbr)) <= 65536U)
        {
          *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_4 | (NAND_CMD_WRITE0 << 3U))) = (nandAddress << 16U);
          __DSB();
        }
        else /* ((hnand->Config.BlockSize)*(hnand->Config.BlockNbr)) > 65536 */
        {
          *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_5 | (NAND_CMD_WRITE0 << 3U))) = (nandAddress << 16U);
          __DSB();
          *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_5 | (NAND_CMD_WRITE0 << 3U))) = (nandAddress >> 16U);
          __DSB();
        }
      }

      /* Write data to memory */
      deviceAddressToWrite = deviceAddress | DATA_AREA | CS_CLEAR;
      
      for (index = 0U; index < ((hnand->Config.PageSize / 4U) - 1U); index++)
      {
        *(__IO uint32_t *)((uint32_t)deviceAddressToWrite) = *(hnand->pWriteBuffPtr);
        (hnand->pWriteBuffPtr)++;
        __DSB();
      }
      
      if (READ_BIT(SMC->ECCCFGR, SMC_ECCCFGR_MODE) == SMC_NAND_ECC_MODE_BYPASS)
      {
        *(__IO uint32_t *)((uint32_t)deviceAddressToWrite) = *(hnand->pWriteBuffPtr);
        (hnand->pWriteBuffPtr)++;
        __DSB();
        *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_0 | (NAND_CMD_WRITE_TRUE1 << 3U))) = 0x00U;
        __DSB();
      }
      else if (READ_BIT(SMC->ECCCFGR, SMC_ECCCFGR_MODE) == SMC_NAND_ECC_MODE_BUS)
      {
        deviceAddressToWrite |= ECC_LAST;
        *(__IO uint32_t *)((uint32_t)deviceAddressToWrite) = *(hnand->pWriteBuffPtr);
        (hnand->pWriteBuffPtr)++;
        __DSB();
        *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_0 | (NAND_CMD_WRITE_TRUE1 << 3U))) = 0x00U;
        __DSB();
      }
      else
      {
        deviceAddressToWrite |= ECC_LAST | (NAND_CMD_WRITE_TRUE1 << 11U) | END_CMD_VALID;
        *(__IO uint32_t *)((uint32_t)deviceAddressToWrite) = *(hnand->pWriteBuffPtr);
        (hnand->pWriteBuffPtr)++;
        __DSB();
      }

      /* Get tick */
      tickstart = HAL_GetTick();

      /* Read status until NAND is ready */
      while (HAL_NAND_Read_Status(hnand) != NAND_READY)
      {
        if ((HAL_GetTick() - tickstart) > NAND_WRITE_TIMEOUT)
        {
          /* Update the NAND controller state */
          hnand->State = HAL_NAND_STATE_ERROR;

          /* Process unlocked */
          __HAL_UNLOCK(hnand);

          return HAL_TIMEOUT;
        }
      }

      __SMC_NAND_CLEAR_FLAG(SMC_FLAG_NAND_INTERRUPT);

      /* Decrement pages to write */
      nbpages--;

      /* Increment the NAND address */
      nandAddress = (uint32_t)(nandAddress + 1U);
    }

    /* Update the NAND controller state */
    hnand->State = HAL_NAND_STATE_READY;

    /* Process unlocked */
    __HAL_UNLOCK(hnand);
  }
  else if(hnand->State == HAL_NAND_STATE_ERROR)
  {
    return HAL_ERROR;
  }
  else
  {
    return HAL_BUSY;
  }

  return HAL_OK;
}

/**
  * @brief  Write Page to NAND memory block
  * @param  hnand pointer to a NAND_HandleTypeDef structure that contains
  *                the configuration information for NAND module.
  * @param  pAddress  pointer to NAND address structure
  * @param  pBuffer  pointer to source buffer to write
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_NAND_Write_Page_IT(NAND_HandleTypeDef *hnand, NAND_AddressTypeDef *pAddress, uint32_t *pBuffer, uint32_t NumPageToWrite)
{
  uint32_t index;
  uint32_t deviceAddress, deviceAddressToWrite;

  /* Check the NAND controller state */
  if (hnand->State == HAL_NAND_STATE_READY)
  {
    /* Process Locked */
    __HAL_LOCK(hnand);

    /* Update the NAND controller state */
    hnand->State = HAL_NAND_STATE_BUSY_WRITE;

    hnand->NumPageToWrite = NumPageToWrite;

    /* Identify the device address */
    /* Select the NAND device address */
    if (hnand->Init.ChipSelect == SMC_NAND_CHIP_SELECT1)
    {
      deviceAddress = NAND_DEVICE1;
    }
    else /* SMC_NAND_CHIP_SELECT2 */
    {
      deviceAddress = NAND_DEVICE2;
    }

    /* NAND raw address calculation */
    hnand->NandAddress = ARRAY_ADDRESS(pAddress, hnand);
    
    __SMC_NAND_CLEAR_FLAG(SMC_FLAG_NAND_INTERRUPT);
    __SMC_NAND_ENABLE_IT(SMC_IT_NAND);
    if (hnand->ECC.ECCMode != SMC_NAND_ECC_MODE_BYPASS)
    {
      __SMC_NAND_ENABLE_IT(SMC_IT_NAND_ECC);
      __SMC_NAND_ENABLE_IT(SMC_IT_NAND_ECC_ABORT);
      __SMC_NAND_ENABLE_IT(SMC_IT_NAND_ECC_PASS);
    }
    
    /* Page(s) write loop */
    if ((hnand->NandAddress < ((hnand->Config.BlockSize) * (hnand->Config.BlockNbr))))
    {
      /* Cards with page size <= 512 bytes */
      if ((hnand->Config.PageSize) <= 512U)
      {
        if (((hnand->Config.BlockSize) * (hnand->Config.BlockNbr)) <= 65536U)
        {
          *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_3 | (NAND_CMD_WRITE0 << 3U))) = (hnand->NandAddress << 8U);
          __DSB();
        }
        else /* ((hnand->Config.BlockSize)*(hnand->Config.BlockNbr)) > 65536 */
        {
          *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_4 | (NAND_CMD_WRITE0 << 3U))) = (hnand->NandAddress << 8U);
          __DSB();
        }
      }
      else /* (hnand->Config.PageSize) > 512 */
      {
        if (((hnand->Config.BlockSize) * (hnand->Config.BlockNbr)) <= 65536U)
        {
          *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_4 | (NAND_CMD_WRITE0 << 3U))) = (hnand->NandAddress << 16U);
          __DSB();
        }
        else /* ((hnand->Config.BlockSize)*(hnand->Config.BlockNbr)) > 65536 */
        {
          *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_5 | (NAND_CMD_WRITE0 << 3U))) = (hnand->NandAddress << 16U);
          __DSB();
          *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_5 | (NAND_CMD_WRITE0 << 3U))) = (hnand->NandAddress >> 16U);
          __DSB();
        }
      }

      /* Write data to memory */
      deviceAddressToWrite = deviceAddress | DATA_AREA | CS_CLEAR;
      hnand->pWriteBuffPtr = pBuffer;
      for (index = 0U; index < ((hnand->Config.PageSize / 4U) - 1U); index++)
      {
        *(__IO uint32_t *)((uint32_t)deviceAddressToWrite) = *(hnand->pWriteBuffPtr);
        (hnand->pWriteBuffPtr)++;
        __DSB();
      }
      
      if (READ_BIT(SMC->ECCCFGR, SMC_ECCCFGR_MODE) == SMC_NAND_ECC_MODE_BYPASS)
      {
        *(__IO uint32_t *)((uint32_t)deviceAddressToWrite) = *(hnand->pWriteBuffPtr);
        (hnand->pWriteBuffPtr)++;
        __DSB();
        *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_0 | (NAND_CMD_WRITE_TRUE1 << 3U))) = 0x00U;
        __DSB();
      }
      else if (READ_BIT(SMC->ECCCFGR, SMC_ECCCFGR_MODE) == SMC_NAND_ECC_MODE_BUS)
      {
        deviceAddressToWrite |= ECC_LAST;
        *(__IO uint32_t *)((uint32_t)deviceAddressToWrite) = *(hnand->pWriteBuffPtr);
        (hnand->pWriteBuffPtr)++;
        __DSB();
        *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_0 | (NAND_CMD_WRITE_TRUE1 << 3U))) = 0x00U;
        __DSB();
      }
      else
      {
        deviceAddressToWrite |= ECC_LAST | (NAND_CMD_WRITE_TRUE1 << 11U) | END_CMD_VALID;
        *(__IO uint32_t *)((uint32_t)deviceAddressToWrite) = *(hnand->pWriteBuffPtr);
        (hnand->pWriteBuffPtr)++;
        __DSB();
      }
    }

    /* Process unlocked */
    __HAL_UNLOCK(hnand);
  }
  else if(hnand->State == HAL_NAND_STATE_ERROR)
  {
    return HAL_ERROR;
  }
  else
  {
    return HAL_BUSY;
  }

  return HAL_OK;
}

/**
  * @brief  Read Spare area(s) from NAND memory
  * @param  hnand pointer to a NAND_HandleTypeDef structure that contains
  *                the configuration information for NAND module.
  * @param  pAddress  pointer to NAND address structure
  * @param  pBuffer pointer to source buffer to write
  * @param  NumSpareAreaToRead Number of spare area to read
  * @retval HAL status
*/
HAL_StatusTypeDef HAL_NAND_Read_SpareArea(NAND_HandleTypeDef *hnand, NAND_AddressTypeDef *pAddress, uint32_t *pBuffer, uint32_t NumSpareAreaToRead)
{
  uint32_t index;
  uint32_t tickstart;
  uint32_t deviceAddress, nandAddress, columnAddress, nbspare = NumSpareAreaToRead, deviceAddressToRead;

  /* Check the NAND controller state */
  if (hnand->State == HAL_NAND_STATE_READY)
  {
    /* Process Locked */
    __HAL_LOCK(hnand);

    /* Update the NAND controller state */
    hnand->State = HAL_NAND_STATE_BUSY_SPARE_READ;

    /* Identify the device address */
    /* Select the NAND device address */
    if (hnand->Init.ChipSelect == SMC_NAND_CHIP_SELECT1)
    {
      deviceAddress = NAND_DEVICE1;
    }
    else /* SMC_NAND_CHIP_SELECT2 */
    {
      deviceAddress = NAND_DEVICE2;
    }

    /* NAND raw address calculation */
    nandAddress = ARRAY_ADDRESS(pAddress, hnand);

    /* Column in page address */
    columnAddress = COLUMN_ADDRESS(hnand);
    
    __SMC_NAND_CLEAR_FLAG(SMC_FLAG_NAND_INTERRUPT);

    /* Spare area(s) read loop */
    hnand->pReadBuffPtr = pBuffer;
    while ((nbspare != 0U) && (nandAddress < ((hnand->Config.BlockSize) * (hnand->Config.BlockNbr))))
    {
      /* Cards with page size <= 512 bytes */
      if ((hnand->Config.PageSize) <= 512U)
      {
        if (((hnand->Config.BlockSize) * (hnand->Config.BlockNbr)) <= 65536U)
        {
          *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_3 | (NAND_CMD_AREA_C << 3U) | (NAND_CMD_AREA_TRUE1 << 11U) | NAND_CMD_AREA_TRUE1)) = (nandAddress << 8U);
          __DSB();
        }
        else /* ((hnand->Config.BlockSize)*(hnand->Config.BlockNbr)) > 65536 */
        {
          *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_4 | (NAND_CMD_AREA_C << 3U) | (NAND_CMD_AREA_TRUE1 << 11U) | NAND_CMD_AREA_TRUE1)) = (nandAddress << 8U);
          __DSB();
        }
      }
      else /* (hnand->Config.PageSize) > 512 */
      {
        /* Send read spare area command sequence */
        if (((hnand->Config.BlockSize) * (hnand->Config.BlockNbr)) <= 65536U)
        {
          *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_4 | (NAND_CMD_AREA_A << 3U) | (NAND_CMD_AREA_TRUE1 << 11U) | NAND_CMD_AREA_TRUE1)) = ((nandAddress << 16U) | columnAddress);
          __DSB();
        }
        else /* ((hnand->Config.BlockSize)*(hnand->Config.BlockNbr)) > 65536 */
        {
          *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_5 | (NAND_CMD_AREA_A << 3U))) = ((nandAddress << 16U) | columnAddress);
          __DSB();
          *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_5 | (NAND_CMD_AREA_A << 3U))) = ((nandAddress >> 16U));
          __DSB();
          *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_0 | (NAND_CMD_AREA_TRUE1 << 3U))) = 0x00U;
          __DSB();
        }
      }

      if (hnand->Config.ExtraCommandEnable == ENABLE)
      {
        /* Get tick */
        tickstart = HAL_GetTick();

        /* Read status until NAND is ready */
        while (HAL_NAND_Read_Status(hnand) != NAND_READY)
        {
          if ((HAL_GetTick() - tickstart) > NAND_WRITE_TIMEOUT)
          {
            /* Update the NAND controller state */
            hnand->State = HAL_NAND_STATE_ERROR;

            /* Process unlocked */
            __HAL_UNLOCK(hnand);

            return HAL_TIMEOUT;
          }
        }
        /* Go back to read mode */
        *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_0 | (0x00U << 3U))) = 0x00U;
        __DSB();
      }
      
      __SMC_NAND_CLEAR_FLAG(SMC_FLAG_NAND_INTERRUPT);
      
      /* Get Data into Buffer */
      deviceAddressToRead = (deviceAddress | DATA_AREA);
      
      for (index = 0U; index < (hnand->Config.SpareAreaSize / 4U); index++)
      {
        *(uint32_t *)(hnand->pReadBuffPtr) = *(uint32_t *)deviceAddressToRead;
        (hnand->pReadBuffPtr)++;
      }

      /* Decrement spare areas to read */
      nbspare--;

      /* Increment the NAND address */
      nandAddress = (uint32_t)(nandAddress + 1U);
    }

    /* Update the NAND controller state */
    hnand->State = HAL_NAND_STATE_READY;

    /* Process unlocked */
    __HAL_UNLOCK(hnand);
  }
  else if(hnand->State == HAL_NAND_STATE_ERROR)
  {
    return HAL_ERROR;
  }
  else
  {
    return HAL_BUSY;
  }

  return HAL_OK;
}

/**
  * @brief  Read Spare area from NAND memory
  * @param  hnand pointer to a NAND_HandleTypeDef structure that contains
  *                the configuration information for NAND module.
  * @param  pAddress  pointer to NAND address structure
  * @param  pBuffer pointer to source buffer to write
  * @retval HAL status
*/
HAL_StatusTypeDef HAL_NAND_Read_SpareArea_IT(NAND_HandleTypeDef *hnand, NAND_AddressTypeDef *pAddress, uint32_t *pBuffer, uint32_t NumSpareAreaToRead)
{
  uint32_t deviceAddress, columnAddress;

  /* Check the NAND controller state */
  if (hnand->State == HAL_NAND_STATE_READY)
  {
    /* Process Locked */
    __HAL_LOCK(hnand);

    /* Update the NAND controller state */
    hnand->State = HAL_NAND_STATE_BUSY_SPARE_READ;

    hnand->NumPageToRead = NumSpareAreaToRead;

    /* Identify the device address */
    /* Select the NAND device address */
    if (hnand->Init.ChipSelect == SMC_NAND_CHIP_SELECT1)
    {
      deviceAddress = NAND_DEVICE1;
    }
    else /* SMC_NAND_CHIP_SELECT2 */
    {
      deviceAddress = NAND_DEVICE2;
    }

    /* NAND raw address calculation */
    hnand->NandAddress = ARRAY_ADDRESS(pAddress, hnand);

    /* Column in page address */
    columnAddress = COLUMN_ADDRESS(hnand);
    
    __SMC_NAND_CLEAR_FLAG(SMC_FLAG_NAND_INTERRUPT);
    __SMC_NAND_ENABLE_IT(SMC_IT_NAND);

    /* Spare area(s) read loop */
    hnand->pReadBuffPtr = pBuffer;
    if ((hnand->NandAddress < ((hnand->Config.BlockSize) * (hnand->Config.BlockNbr))))
    {
      /* Cards with page size <= 512 bytes */
      if ((hnand->Config.PageSize) <= 512U)
      {
        if (((hnand->Config.BlockSize) * (hnand->Config.BlockNbr)) <= 65536U)
        {
          *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_3 | (NAND_CMD_AREA_C << 3U) | (NAND_CMD_AREA_TRUE1 << 11U) | NAND_CMD_AREA_TRUE1)) = (hnand->NandAddress << 8U);
          __DSB();
        }
        else /* ((hnand->Config.BlockSize)*(hnand->Config.BlockNbr)) > 65536 */
        {
          *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_4 | (NAND_CMD_AREA_C << 3U) | (NAND_CMD_AREA_TRUE1 << 11U) | NAND_CMD_AREA_TRUE1)) = (hnand->NandAddress << 8U);
          __DSB();
        }
      }
      else /* (hnand->Config.PageSize) > 512 */
      {
        /* Send read spare area command sequence */
        if (((hnand->Config.BlockSize) * (hnand->Config.BlockNbr)) <= 65536U)
        {
          *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_4 | (NAND_CMD_AREA_A << 3U) | (NAND_CMD_AREA_TRUE1 << 11U) | NAND_CMD_AREA_TRUE1)) = ((hnand->NandAddress << 16U) | columnAddress);
          __DSB();
        }
        else /* ((hnand->Config.BlockSize)*(hnand->Config.BlockNbr)) > 65536 */
        {
          *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_5 | (NAND_CMD_AREA_A << 3U))) = ((hnand->NandAddress << 16U) | columnAddress);
          __DSB();
          *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_5 | (NAND_CMD_AREA_A << 3U))) = ((hnand->NandAddress >> 16U));
          __DSB();
          *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_0 | (NAND_CMD_AREA_TRUE1 << 3U))) = 0x00U;
          __DSB();
        }
      }
    }

    /* Process unlocked */
    __HAL_UNLOCK(hnand);
  }
  else if(hnand->State == HAL_NAND_STATE_ERROR)
  {
    return HAL_ERROR;
  }
  else
  {
    return HAL_BUSY;
  }

  return HAL_OK;
}

/**
  * @brief  Write Spare area(s) to NAND memory
  * @param  hnand pointer to a NAND_HandleTypeDef structure that contains
  *                the configuration information for NAND module.
  * @param  pAddress  pointer to NAND address structure
  * @param  pBuffer  pointer to source buffer to write
  * @param  NumSpareAreaTowrite   number of spare areas to write to block
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_NAND_Write_SpareArea(NAND_HandleTypeDef *hnand, NAND_AddressTypeDef *pAddress, uint32_t *pBuffer, uint32_t NumSpareAreaTowrite)
{
  uint32_t index;
  uint32_t tickstart;
  uint32_t deviceAddress, nandAddress, columnAddress, nbspare = NumSpareAreaTowrite, deviceAddressToWrite;

  /* Check the NAND controller state */
  if (hnand->State == HAL_NAND_STATE_READY)
  {
    /* Process Locked */
    __HAL_LOCK(hnand);

    /* Update the NAND controller state */
    hnand->State = HAL_NAND_STATE_BUSY_SPARE_WRITE;

    /* Identify the device address */
    /* Select the NAND device address */
    if (hnand->Init.ChipSelect == SMC_NAND_CHIP_SELECT1)
    {
      deviceAddress = NAND_DEVICE1;
    }
    else /* SMC_NAND_CHIP_SELECT2 */
    {
      deviceAddress = NAND_DEVICE2;
    }

    /* Page address calculation */
    nandAddress = ARRAY_ADDRESS(pAddress, hnand);

    /* Column in page address */
    columnAddress = COLUMN_ADDRESS(hnand);

    __SMC_NAND_CLEAR_FLAG(SMC_FLAG_NAND_INTERRUPT);
    
    /* Spare area(s) write loop */
    hnand->pWriteBuffPtr = pBuffer;
    while ((nbspare != 0U) && (nandAddress < ((hnand->Config.BlockSize) * (hnand->Config.BlockNbr))))
    {
      /* Cards with page size <= 512 bytes */
      if ((hnand->Config.PageSize) <= 512U)
      {
        /* Send write Spare area command sequence */
        *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_0 | (NAND_CMD_AREA_C << 3U))) = 0x00U;
        __DSB();

        if (((hnand->Config.BlockSize) * (hnand->Config.BlockNbr)) <= 65536U)
        {
          *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_3 | (NAND_CMD_WRITE0 << 3U))) = (nandAddress << 8U);
          __DSB();
        }
        else /* ((hnand->Config.BlockSize)*(hnand->Config.BlockNbr)) > 65536 */
        {
          *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_4 | (NAND_CMD_WRITE0 << 3U))) = (nandAddress << 8U);
          __DSB();
        }
      }
      else /* (hnand->Config.PageSize) > 512 */
      {
        /* Send write Spare area command sequence */
        *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_0 | (NAND_CMD_AREA_A << 3U))) = 0x00U;
        __DSB();
        
        if (((hnand->Config.BlockSize) * (hnand->Config.BlockNbr)) <= 65536U)
        {
          *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_4 | (NAND_CMD_WRITE0 << 3U))) = ((nandAddress << 16U) | columnAddress);
          __DSB();
        }
        else /* ((hnand->Config.BlockSize)*(hnand->Config.BlockNbr)) > 65536 */
        {
          *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_5 | (NAND_CMD_WRITE0 << 3U))) = ((nandAddress << 16U) | columnAddress);
          __DSB();
          *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_5 | (NAND_CMD_WRITE0 << 3U))) = (nandAddress >> 16U);
          __DSB();
        }
      }

      /* Write data to memory */
      deviceAddressToWrite = deviceAddress | DATA_AREA;
      
      for (index = 0U; index < (hnand->Config.SpareAreaSize / 4U); index++)
      {
        *(__IO uint32_t *)deviceAddressToWrite = *(hnand->pWriteBuffPtr);
        (hnand->pWriteBuffPtr)++;
        __DSB();
      }
      
      *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_0 | (NAND_CMD_WRITE_TRUE1 << 3U))) = 0x00U;
      __DSB();

      /* Get tick */
      tickstart = HAL_GetTick();

      /* Read status until NAND is ready */
      while (HAL_NAND_Read_Status(hnand) != NAND_READY)
      {
        if ((HAL_GetTick() - tickstart) > NAND_WRITE_TIMEOUT)
        {
          /* Update the NAND controller state */
          hnand->State = HAL_NAND_STATE_ERROR;

          /* Process unlocked */
          __HAL_UNLOCK(hnand);

          return HAL_TIMEOUT;
        }
      }

      __SMC_NAND_CLEAR_FLAG(SMC_FLAG_NAND_INTERRUPT);

      /* Decrement spare areas to write */
      nbspare--;

      /* Increment the NAND address */
      nandAddress = (uint32_t)(nandAddress + 1U);
    }

    /* Update the NAND controller state */
    hnand->State = HAL_NAND_STATE_READY;

    /* Process unlocked */
    __HAL_UNLOCK(hnand);
  }
  else if(hnand->State == HAL_NAND_STATE_ERROR)
  {
    return HAL_ERROR;
  }
  else
  {
    return HAL_BUSY;
  }

  return HAL_OK;
}

/**
  * @brief  Write Spare area to NAND memory
  * @param  hnand pointer to a NAND_HandleTypeDef structure that contains
  *                the configuration information for NAND module.
  * @param  pAddress  pointer to NAND address structure
  * @param  pBuffer  pointer to source buffer to write
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_NAND_Write_SpareArea_IT(NAND_HandleTypeDef *hnand, NAND_AddressTypeDef *pAddress, uint32_t *pBuffer, uint32_t NumSpareAreaTowrite)
{
  uint32_t index;
  uint32_t deviceAddress, columnAddress, deviceAddressToWrite;

  /* Check the NAND controller state */
  if (hnand->State == HAL_NAND_STATE_READY)
  {
    /* Process Locked */
    __HAL_LOCK(hnand);

    /* Update the NAND controller state */
    hnand->State = HAL_NAND_STATE_BUSY_SPARE_WRITE;

    hnand->NumPageToWrite = NumSpareAreaTowrite;

    /* Identify the device address */
    /* Select the NAND device address */
    if (hnand->Init.ChipSelect == SMC_NAND_CHIP_SELECT1)
    {
      deviceAddress = NAND_DEVICE1;
    }
    else /* SMC_NAND_CHIP_SELECT2 */
    {
      deviceAddress = NAND_DEVICE2;
    }

    /* Page address calculation */
    hnand->NandAddress = ARRAY_ADDRESS(pAddress, hnand);

    /* Column in page address */
    columnAddress = COLUMN_ADDRESS(hnand);
    
    __SMC_NAND_CLEAR_FLAG(SMC_FLAG_NAND_INTERRUPT);
    __SMC_NAND_ENABLE_IT(SMC_IT_NAND);

    /* Spare area(s) write loop */
    if ((hnand->NandAddress < ((hnand->Config.BlockSize) * (hnand->Config.BlockNbr))))
    {
      /* Cards with page size <= 512 bytes */
      if ((hnand->Config.PageSize) <= 512U)
      {
        /* Send write Spare area command sequence */
        *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_0 | (NAND_CMD_AREA_C << 3U))) = 0x00U;
        __DSB();

        if (((hnand->Config.BlockSize) * (hnand->Config.BlockNbr)) <= 65536U)
        {
          *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_3 | (NAND_CMD_WRITE0 << 3U))) = (hnand->NandAddress << 8U);
          __DSB();
        }
        else /* ((hnand->Config.BlockSize)*(hnand->Config.BlockNbr)) > 65536 */
        {
          *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_4 | (NAND_CMD_WRITE0 << 3U))) = (hnand->NandAddress << 8U);
          __DSB();
        }
      }
      else /* (hnand->Config.PageSize) > 512 */
      {
        /* Send write Spare area command sequence */
        *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_0 | (NAND_CMD_AREA_A << 3U))) = 0x00U;
        __DSB();
        
        if (((hnand->Config.BlockSize) * (hnand->Config.BlockNbr)) <= 65536U)
        {
          *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_4 | (NAND_CMD_WRITE0 << 3U))) = ((hnand->NandAddress << 16U) | columnAddress);
          __DSB();
        }
        else /* ((hnand->Config.BlockSize)*(hnand->Config.BlockNbr)) > 65536 */
        {
          *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_5 | (NAND_CMD_WRITE0 << 3U))) = ((hnand->NandAddress << 16U) | columnAddress);
          __DSB();
          *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_5 | (NAND_CMD_WRITE0 << 3U))) = (hnand->NandAddress >> 16U);
          __DSB();
        }
      }

      /* Write data to memory */
      deviceAddressToWrite = deviceAddress | DATA_AREA;
      hnand->pWriteBuffPtr = pBuffer;
      for (index = 0U; index < (hnand->Config.SpareAreaSize / 4U); index++)
      {
        *(__IO uint32_t *)deviceAddressToWrite = *(hnand->pWriteBuffPtr);
        (hnand->pWriteBuffPtr)++;
        __DSB();
      }
      
      *(__IO uint32_t *)((uint32_t)(deviceAddress | CMD_AREA | ADDR_CYCLES_0 | (NAND_CMD_WRITE_TRUE1 << 3U))) = 0x00U;
      __DSB();
    }

    /* Process unlocked */
    __HAL_UNLOCK(hnand);
  }
  else if(hnand->State == HAL_NAND_STATE_ERROR)
  {
    return HAL_ERROR;
  }
  else
  {
    return HAL_BUSY;
  }

  return HAL_OK;
}

/**
  * @brief  NAND memory Block erase
  * @param  hnand pointer to a NAND_HandleTypeDef structure that contains
  *                the configuration information for NAND module.
  * @param  pAddress  pointer to NAND address structure
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_NAND_Erase_Block(NAND_HandleTypeDef *hnand, NAND_AddressTypeDef *pAddress)
{
  uint32_t DeviceAddress;
  uint32_t tickstart;

  /* Check the NAND controller state */
  if (hnand->State == HAL_NAND_STATE_READY)
  {
    /* Process Locked */
    __HAL_LOCK(hnand);

    /* Update the NAND controller state */
    hnand->State = HAL_NAND_STATE_BUSY_ERASE;

    /* Identify the device address */
    /* Select the NAND device address */
    if (hnand->Init.ChipSelect == SMC_NAND_CHIP_SELECT1)
    {
      DeviceAddress = NAND_DEVICE1;
    }
    else /* SMC_NAND_CHIP_SELECT2 */
    {
      DeviceAddress = NAND_DEVICE2;
    }
    
    __SMC_NAND_CLEAR_FLAG(SMC_FLAG_NAND_INTERRUPT);

    /* Send Erase block command sequence */
    if (((hnand->Config.BlockSize) * (hnand->Config.BlockNbr)) <= 65536U)
    {
      *(__IO uint32_t *)((uint32_t)(DeviceAddress | CMD_AREA | ADDR_CYCLES_2 | (NAND_CMD_ERASE0 << 3U) | (NAND_CMD_ERASE1 << 11U) | END_CMD_VALID)) = ARRAY_ADDRESS(pAddress, hnand);
      __DSB();
    }
    else
    {
      *(__IO uint32_t *)((uint32_t)(DeviceAddress | CMD_AREA | ADDR_CYCLES_3 | (NAND_CMD_ERASE0 << 3U) | (NAND_CMD_ERASE1 << 11U) | END_CMD_VALID)) = ARRAY_ADDRESS(pAddress, hnand);
      __DSB();
    }
    
    /* Get tick */
    tickstart = HAL_GetTick();

    /* Read status until NAND is ready */
    while (HAL_NAND_Read_Status(hnand) != NAND_READY)
    {
      if ((HAL_GetTick() - tickstart) > NAND_WRITE_TIMEOUT)
      {
        /* Update the NAND controller state */
        hnand->State = HAL_NAND_STATE_ERROR;

        /* Process unlocked */
        __HAL_UNLOCK(hnand);

        return HAL_TIMEOUT;
      }
    }
    
    __SMC_NAND_CLEAR_FLAG(SMC_FLAG_NAND_INTERRUPT);

    /* Update the NAND controller state */
    hnand->State = HAL_NAND_STATE_READY;

    /* Process unlocked */
    __HAL_UNLOCK(hnand);
  }
  else if(hnand->State == HAL_NAND_STATE_ERROR)
  {
    return HAL_ERROR;
  }
  else
  {
    return HAL_BUSY;
  }

  return HAL_OK;
}

/**
  * @brief  NAND memory Block erase
  * @param  hnand pointer to a NAND_HandleTypeDef structure that contains
  *                the configuration information for NAND module.
  * @param  pAddress  pointer to NAND address structure
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_NAND_Erase_Block_IT(NAND_HandleTypeDef *hnand, NAND_AddressTypeDef *pAddress)
{
  uint32_t DeviceAddress;

  /* Check the NAND controller state */
  if (hnand->State == HAL_NAND_STATE_READY)
  {
    /* Process Locked */
    __HAL_LOCK(hnand);

    /* Update the NAND controller state */
    hnand->State = HAL_NAND_STATE_BUSY_ERASE;

    /* Identify the device address */
    /* Select the NAND device address */
    if (hnand->Init.ChipSelect == SMC_NAND_CHIP_SELECT1)
    {
      DeviceAddress = NAND_DEVICE1;
    }
    else /* SMC_NAND_CHIP_SELECT2 */
    {
      DeviceAddress = NAND_DEVICE2;
    }
    
    __SMC_NAND_CLEAR_FLAG(SMC_FLAG_NAND_INTERRUPT);
    __SMC_NAND_ENABLE_IT(SMC_IT_NAND);

    /* Send Erase block command sequence */
    if (((hnand->Config.BlockSize) * (hnand->Config.BlockNbr)) <= 65536U)
    {
      *(__IO uint32_t *)((uint32_t)(DeviceAddress | CMD_AREA | ADDR_CYCLES_2 | (NAND_CMD_ERASE0 << 3U) | (NAND_CMD_ERASE1 << 11U) | END_CMD_VALID)) = ARRAY_ADDRESS(pAddress, hnand);
      __DSB();
    }
    else
    {
      *(__IO uint32_t *)((uint32_t)(DeviceAddress | CMD_AREA | ADDR_CYCLES_3 | (NAND_CMD_ERASE0 << 3U) | (NAND_CMD_ERASE1 << 11U) | END_CMD_VALID)) = ARRAY_ADDRESS(pAddress, hnand);
      __DSB();
    }
    /* Process unlocked */
    __HAL_UNLOCK(hnand);
  }
  else if(hnand->State == HAL_NAND_STATE_ERROR)
  {
    return HAL_ERROR;
  }
  else
  {
    return HAL_BUSY;
  }

  return HAL_OK;
}

/**
  * @brief  Increment the NAND memory address
  * @param  hnand pointer to a NAND_HandleTypeDef structure that contains
  *                the configuration information for NAND module.
  * @param pAddress pointer to NAND address structure
  * @retval The new status of the increment address operation. It can be:
  *           - NAND_VALID_ADDRESS: When the new address is valid address
  *           - NAND_INVALID_ADDRESS: When the new address is invalid address
  */
uint32_t HAL_NAND_Address_Inc(NAND_HandleTypeDef *hnand, NAND_AddressTypeDef *pAddress)
{
  uint32_t status = NAND_VALID_ADDRESS;

  /* Increment page address */
  pAddress->Page++;

  /* Check NAND address is valid */
  if (pAddress->Page == hnand->Config.BlockSize)
  {
    pAddress->Page = 0;
    pAddress->Block++;

    if (pAddress->Block == hnand->Config.PlaneSize)
    {
      pAddress->Block = 0;
      pAddress->Plane++;

      if (pAddress->Plane == (hnand->Config.PlaneNbr))
      {
        status = NAND_INVALID_ADDRESS;
      }
    }
  }

  return (status);
}

#if (USE_HAL_NAND_REGISTER_CALLBACKS == 1)
/**
  * @brief  Register a User NAND Callback
  *         To be used instead of the weak (surcharged) predefined callback
  * @param hnand : NAND handle
  * @param CallbackId : ID of the callback to be registered
  *        This parameter can be one of the following values:
  *          @arg @ref HAL_NAND_MSP_INIT_CB_ID       NAND MspInit callback ID
  *          @arg @ref HAL_NAND_MSP_DEINIT_CB_ID     NAND MspDeInit callback ID
  *          @arg @ref HAL_NAND_IT_CB_ID             NAND IT callback ID
  *          @arg @ref HAL_NAND_ECC_IT_CB_ID         NAND ECC IT callback ID
  * @param pCallback : pointer to the Callback function
  * @retval status
  */
HAL_StatusTypeDef HAL_NAND_RegisterCallback (NAND_HandleTypeDef *hnand, HAL_NAND_CallbackIDTypeDef CallbackId, pNAND_CallbackTypeDef pCallback)
{
  HAL_StatusTypeDef status = HAL_OK;

  if(pCallback == NULL)
  {
    return HAL_ERROR;
  }

  /* Process locked */
  __HAL_LOCK(hnand);

  if(hnand->State == HAL_NAND_STATE_READY)
  {
    switch (CallbackId)
    {
    case HAL_NAND_MSP_INIT_CB_ID :
      hnand->MspInitCallback = pCallback;
      break;
    case HAL_NAND_MSP_DEINIT_CB_ID :
      hnand->MspDeInitCallback = pCallback;
      break;
    case HAL_NAND_IT_CB_ID :
      hnand->ItCallback = pCallback;
      break;
    case HAL_NAND_ECC_IT_CB_ID :
      hnand->ECCItCallback = pCallback;
      break;
    default :
      /* update return status */
      status =  HAL_ERROR;
      break;
    }
  }
  else if(hnand->State == HAL_NAND_STATE_RESET)
  {
    switch (CallbackId)
    {
    case HAL_NAND_MSP_INIT_CB_ID :
      hnand->MspInitCallback = pCallback;
      break;
    case HAL_NAND_MSP_DEINIT_CB_ID :
      hnand->MspDeInitCallback = pCallback;
      break;
    default :
      /* update return status */
      status =  HAL_ERROR;
      break;
    }
  }
  else
  {
    /* update return status */
    status =  HAL_ERROR;
  }

  /* Release Lock */
  __HAL_UNLOCK(hnand);
  return status;
}

/**
  * @brief  Unregister a User NAND Callback
  *         NAND Callback is redirected to the weak (surcharged) predefined callback
  * @param hnand : NAND handle
  * @param CallbackId : ID of the callback to be unregistered
  *        This parameter can be one of the following values:
  *          @arg @ref HAL_NAND_MSP_INIT_CB_ID       NAND MspInit callback ID
  *          @arg @ref HAL_NAND_MSP_DEINIT_CB_ID     NAND MspDeInit callback ID
  *          @arg @ref HAL_NAND_IT_CB_ID             NAND IT callback ID
  *          @arg @ref HAL_NAND_ECC_IT_CB_ID         NAND ECC IT callback ID
  * @retval status
  */
HAL_StatusTypeDef HAL_NAND_UnRegisterCallback (NAND_HandleTypeDef *hnand, HAL_NAND_CallbackIDTypeDef CallbackId)
{
  HAL_StatusTypeDef status = HAL_OK;

  /* Process locked */
  __HAL_LOCK(hnand);

  if(hnand->State == HAL_NAND_STATE_READY)
  {
    switch (CallbackId)
    {
    case HAL_NAND_MSP_INIT_CB_ID :
      hnand->MspInitCallback = HAL_NAND_MspInit;
      break;
    case HAL_NAND_MSP_DEINIT_CB_ID :
      hnand->MspDeInitCallback = HAL_NAND_MspDeInit;
      break;
    case HAL_NAND_IT_CB_ID :
      hnand->ItCallback = HAL_NAND_ITCallback;
      break;
    case HAL_NAND_ECC_IT_CB_ID :
      hnand->ECCItCallback = HAL_NAND_ECC_ITCallback;
      break;
    default :
      /* update return status */
      status =  HAL_ERROR;
      break;
    }
  }
  else if(hnand->State == HAL_NAND_STATE_RESET)
  {
    switch (CallbackId)
    {
    case HAL_NAND_MSP_INIT_CB_ID :
      hnand->MspInitCallback = HAL_NAND_MspInit;
      break;
    case HAL_NAND_MSP_DEINIT_CB_ID :
      hnand->MspDeInitCallback = HAL_NAND_MspDeInit;
      break;
    default :
      /* update return status */
      status =  HAL_ERROR;
      break;
    }
  }
  else
  {
    /* update return status */
    status =  HAL_ERROR;
  }

  /* Release Lock */
  __HAL_UNLOCK(hnand);
  return status;
}
#endif

/**
  * @}
  */

/** @defgroup NAND_Exported_Functions_Group3 Peripheral Control functions
 *  @brief   management functions
 *
@verbatim
  ==============================================================================
                         ##### NAND Control functions #####
  ==============================================================================
  [..]
    This subsection provides a set of functions allowing to control dynamically
    the NAND interface.

@endverbatim
  * @{
  */


/**
  * @brief  Configure dynamically NAND ECC feature.
  * @param  hnand pointer to a NAND_HandleTypeDef structure that contains
  *                the configuration information for NAND module.
  * @param  Mode specifies the NAND ECC Mode.
  *          This parameter can be one of the following values:
  *            @arg @ref SMC_NAND_ECC_MODE_BYPASS
  *            @arg @ref SMC_NAND_ECC_MODE_BUS   
  *            @arg @ref SMC_NAND_ECC_MODE_MEMORY
  * @retval HAL status
  */
HAL_StatusTypeDef  HAL_NAND_ECC_ModeConfig(NAND_HandleTypeDef *hnand, uint32_t Mode)
{
  /* Check the NAND controller state */
  if (hnand->State == HAL_NAND_STATE_READY)
  {
    /* Update the NAND state */
    hnand->State = HAL_NAND_STATE_BUSY_ECC;

    /* Enable ECC feature */
    (void)SMC_NAND_ECC_ModeConfig(hnand->Instance, Mode);

    /* Update the NAND state */
    hnand->State = HAL_NAND_STATE_READY;
  }
  else if(hnand->State == HAL_NAND_STATE_ERROR)
  {
    return HAL_ERROR;
  }
  else
  {
    return HAL_BUSY;
  }

  return HAL_OK;
}

/**
  * @brief  Get NAND ECC value.
  * @param  hnand pointer to a NAND_HandleTypeDef structure that contains
  *                the configuration information for NAND module.
  * @param  ECCBlock NAND ECC Block number (value can be 1, 2, 3, 4, 5)
  * @param  ECCValue pointer to ECC value
  * @param  Timeout maximum timeout to wait
  * @retval HAL status
  */
HAL_StatusTypeDef  HAL_NAND_GetECC(NAND_HandleTypeDef *hnand, uint32_t ECCBlock, uint32_t *ECCValue, uint32_t Timeout)
{
  HAL_StatusTypeDef status;
  uint32_t tickstart;

  /* Check the NAND controller state */
  if (hnand->State == HAL_NAND_STATE_READY)
  {
    /* Update the NAND state */
    hnand->State = HAL_NAND_STATE_BUSY_ECC;

    /* Get NAND ECC value */
    if (((SMC->ECCCFGR & SMC_ECCCFGR_MODE) == SMC_NAND_ECC_MODE_BUS) || \
      (((SMC->ECCCFGR & SMC_ECCCFGR_MODE) == SMC_NAND_ECC_MODE_MEMORY) && (__SMC_NAND_GET_FLAG(SMC_FLAG_NAND_ECC_READ_NOT_WRITE) == RESET)))
    {
      /* Get tick */
      tickstart = HAL_GetTick();
      
      while (__SMC_NAND_GET_FLAG(SMC_FLAG_NAND_ECC_VALUE1_VALID + (ECCBlock - 1U)) == RESET)
      {
        /* Check for the Timeout */
        if (Timeout != HAL_MAX_DELAY)
        {
          if (((HAL_GetTick() - tickstart) > Timeout) || (Timeout == 0U))
          {
            /* Update the NAND state */
            hnand->State = HAL_NAND_STATE_READY;
            
            return HAL_TIMEOUT;
          }
        }
      }
      *ECCValue = SMC_NAND_GetECCValue(hnand->Instance, ECCBlock);
      
      status = HAL_OK;
    }
    else
    {
      status = HAL_ERROR;
    }
    /* Update the NAND state */
    hnand->State = HAL_NAND_STATE_READY;
  }
  else if(hnand->State == HAL_NAND_STATE_ERROR)
  {
    return HAL_ERROR;
  }
  else
  {
    return HAL_BUSY;
  }

  return status;
}

/**
  * @brief  Get NAND ECC error location.
  * @param  hnand pointer to a NAND_HandleTypeDef structure that contains
  *                the configuration information for NAND module.
  * @param  ECCBlock NAND ECC Block number (value can be 1, 2, 3, 4, 5)
  * @param  ECCErrorLocation pointer to ECC error location
  * @retval HAL status
  */
HAL_StatusTypeDef  HAL_NAND_GetECCErrorLocation(NAND_HandleTypeDef *hnand, uint32_t ECCBlock, uint32_t *ECCErrorLocation)
{
  HAL_StatusTypeDef status;

  /* Check the NAND controller state */
  if (hnand->State == HAL_NAND_STATE_READY)
  {
    /* Update the NAND state */
    hnand->State = HAL_NAND_STATE_BUSY_ECC;

    /* Get NAND ECC value */
    if ((((SMC->ECCCFGR & SMC_ECCCFGR_MODE) == SMC_NAND_ECC_MODE_MEMORY) && (__SMC_NAND_GET_FLAG(SMC_FLAG_NAND_ECC_READ_NOT_WRITE) == SET)))
    {
      if (__SMC_NAND_GET_FLAG(SMC_FLAG_NAND_ECC_BLOCK1_CORRECTABLE + (ECCBlock - 1U)) == SET)
      {
        *ECCErrorLocation = SMC_NAND_GetECCErrorLocation(hnand->Instance, ECCBlock);
        status = HAL_OK;
      }
      else
      {
        status = HAL_ERROR;
      }

    }
    else
    {
      status = HAL_ERROR;
    }
    /* Update the NAND state */
    hnand->State = HAL_NAND_STATE_READY;
  }
  else if(hnand->State == HAL_NAND_STATE_ERROR)
  {
    return HAL_ERROR;
  }
  else
  {
    return HAL_BUSY;
  }

  return status;
}
/**
  * @}
  */

/**
  * @brief  Get NAND ECC address.
  * @param  hnand pointer to a NAND_HandleTypeDef structure that contains
  *                the configuration information for NAND module.
  * @param  pAddress  pointer to NAND address structure
  * @retval HAL status
  */
HAL_StatusTypeDef  HAL_NAND_GetECCAddress(NAND_HandleTypeDef *hnand, NAND_AddressTypeDef *pAddress)
{
  HAL_StatusTypeDef status;
  uint32_t ECCAddressLow;
  uint32_t ECCAddressHigh;

  /* Check the NAND controller state */
  if (hnand->State == HAL_NAND_STATE_READY)
  {
    /* Update the NAND state */
    hnand->State = HAL_NAND_STATE_BUSY_ECC;
    
    (void)SMC_NAND_GetECCAddress(hnand->Instance, &ECCAddressLow, &ECCAddressHigh);
    
    /* Cards with page size <= 512 bytes */
    if ((hnand->Config.PageSize) <= 512U)
    {
      pAddress->Plane = (uint32_t)((ECCAddressLow  >> 8U) | (ECCAddressHigh << 24U)) / (hnand->Config.BlockNbr * hnand->Config.BlockSize);
      pAddress->Block = (uint32_t)(((ECCAddressLow >> 8U) | (ECCAddressHigh << 24U)) % (hnand->Config.BlockNbr * hnand->Config.BlockSize)) / hnand->Config.BlockSize;
      pAddress->Page  = (uint32_t)(((ECCAddressLow >> 8U) | (ECCAddressHigh << 24U)) % hnand->Config.BlockSize);
    }
    else
    {
      pAddress->Plane = (uint32_t)((ECCAddressLow  >> 16U) | (ECCAddressHigh << 16U)) / (hnand->Config.BlockNbr * hnand->Config.BlockSize);
      pAddress->Block = (uint32_t)(((ECCAddressLow >> 16U) | (ECCAddressHigh << 16U)) % (hnand->Config.BlockNbr * hnand->Config.BlockSize)) / hnand->Config.BlockSize;
      pAddress->Page  = (uint32_t)(((ECCAddressLow >> 16U) | (ECCAddressHigh << 16U)) % hnand->Config.BlockSize);
    }
    status = HAL_OK;
    /* Update the NAND state */
    hnand->State = HAL_NAND_STATE_READY;
  }
  else if(hnand->State == HAL_NAND_STATE_ERROR)
  {
    return HAL_ERROR;
  }
  else
  {
    return HAL_BUSY;
  }

  return status;
}
/**
  * @}
  */

/** @defgroup NAND_Exported_Functions_Group4 Peripheral State functions
 *  @brief   Peripheral State functions
 *
@verbatim
  ==============================================================================
                         ##### NAND State functions #####
  ==============================================================================
  [..]
    This subsection permits to get in run-time the status of the NAND controller
    and the data flow.

@endverbatim
  * @{
  */

/**
  * @brief  return the NAND state
  * @param  hnand pointer to a NAND_HandleTypeDef structure that contains
  *                the configuration information for NAND module.
  * @retval HAL state
  */
HAL_NAND_StateTypeDef HAL_NAND_GetState(NAND_HandleTypeDef *hnand)
{
  return hnand->State;
}

/**
  * @brief  NAND memory read status
  * @param  hnand pointer to a NAND_HandleTypeDef structure that contains
  *                the configuration information for NAND module.
  * @retval NAND status
  */
uint32_t HAL_NAND_Read_Status(NAND_HandleTypeDef *hnand)
{
  uint32_t data;
  uint32_t DeviceAddress;
  UNUSED(hnand);

  /* Identify the device address */
  /* Select the NAND device address */
  if (hnand->Init.ChipSelect == SMC_NAND_CHIP_SELECT1)
  {
    DeviceAddress = NAND_DEVICE1;
  }
  else /* SMC_NAND_CHIP_SELECT2 */
  {
    DeviceAddress = NAND_DEVICE2;
  }

  /* Send Read status operation command */
  *(__IO uint32_t *)((uint32_t)(DeviceAddress | CMD_AREA | ADDR_CYCLES_0 | (NAND_CMD_STATUS << 3U))) = 0x00U;

  /* Read status register data */
  data = *(__IO uint8_t *)((uint32_t)(DeviceAddress | DATA_AREA | CS_CLEAR));

  /* Return the status */
  if ((data & NAND_ERROR) == NAND_ERROR)
  {
    return NAND_ERROR;
  }
  else if ((data & NAND_READY) == NAND_READY)
  {
    return NAND_READY;
  }
  else
  {
    return NAND_BUSY;
  }
}

/**
  * @}
  */

/**
  * @}
  */

#endif /* HAL_NAND_MODULE_ENABLED  */

/**
  * @}
  */


/************************ (C) COPYRIGHT Puya *****END OF FILE****/
