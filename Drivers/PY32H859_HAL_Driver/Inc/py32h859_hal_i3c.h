/**
  **********************************************************************************************************************
  * @file    py32h859_hal_i3c.h
  * @author  MCU Application Team
  * @brief   Header file of I3C HAL module.
  **********************************************************************************************************************
  * @attention
  *
  * Copyright (c) 2023 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  **********************************************************************************************************************
  */

/* Define to prevent recursive inclusion -----------------------------------------------------------------------------*/
#ifndef PY32H859xx_HAL_I3C_H
#define PY32H859xx_HAL_I3C_H

#ifdef __cplusplus
extern "C" {
#endif


/* Includes ----------------------------------------------------------------------------------------------------------*/
#include "py32h859_hal_def.h"

/** @addtogroupPY32H8xx_HAL_Driver
  * @{
  */

/** @addtogroup I3C
  * @{
  */

/* Exported types ----------------------------------------------------------------------------------------------------*/
/** @defgroup I3C_ES_CONTROLLER_BUS_CONFIG_STRUCTURE_DEFINITION I3C Controller Bus Configuration Structure definition
  * @brief    I3C Controller Bus Configuration Structure definition
  * @{
  */
typedef struct
{
  uint32_t SDAHoldTime;         /*!< Specifies the I3C SDA hold time.
                                     This parameter must be a value of @ref I3C_SDA_HOLD_TIME                         */

  uint8_t SCLPPLowDuration;     /*!< Specifies the I3C SCL low duration in number of kernel clock cycles
                                     in I3C push-pull phases.
                                     This parameter must be a number between Min_Data=0 and Max_Data=0xFF.            */

  uint8_t SCLPPHighDuration;    /*!< Specifies the I3C SCL high duration in number of kernel clock cycles,
                                     used for I3C messages for I3C open-drain and push pull phases.
                                     This parameter must be a number between Min_Data=0 and Max_Data=0xFF.            */

  uint8_t SCLODLowDuration;     /*!< Specifies the I3C SCL low duration in number of kernel clock cycles in
                                     open-drain phases, used for legacy I2C commands and for I3C open-drain phases.
                                     This parameter must be a number between Min_Data=0 and Max_Data=0xFF.            */

  uint8_t SCLODHighDuration;    /*!< Specifies the I3C SCL high duration in number of kernel clock cycles, used
                                     for legacy I2C commands.
                                     This parameter must be a number between Min_Data=0 and Max_Data=0xFF.            */

  uint8_t SCLI2CFSLowDuration;  /*!< Specifies the I2C fast mode SCL low duration in number of kernel clock cycles in
                                     open-drain phases, used for legacy I2C commands and for I2C open-drain phases.
                                     This parameter must be a number between Min_Data=0 and Max_Data=0xFF.            */

  uint8_t SCLI2CFSHighDuration; /*!< Specifies the I2C fast mode SCL high duration in number of kernel clock cycles,
                                     used for legacy I2C commands.
                                     This parameter must be a number between Min_Data=0 and Max_Data=0xFF.            */

  uint8_t SCLI2CFPSLowDuration; /*!< Specifies the I2C fast plus mode SCL low duration in number of kernel clock 
                                     cycles in open-drain phases, used for legacy I2C commands and for I2C open-drain
                                     phases.
                                     This parameter must be a number between Min_Data=0 and Max_Data=0xFF.            */

  uint8_t SCLI2CFPSHighDuration;/*!< Specifies the I2C fast plus mode SCL high duration in number of kernel clock 
                                     cycles, used for legacy I2C commands.
                                     This parameter must be a number between Min_Data=0 and Max_Data=0xFF.            */

  uint8_t SCLI3CExternDuration1;/*!< Specifies the I3C extended low periods  duration in number of kernel clock 
                                     cycles, used for legacy I2C commands.
                                     This parameter must be a number between Min_Data=0 and Max_Data=0xFF.            */

  uint8_t SCLI3CExternDuration2;/*!< Specifies the I3C extended low periods  duration in number of kernel clock 
                                     cycles, used for legacy I2C commands.
                                     This parameter must be a number between Min_Data=0 and Max_Data=0xFF.            */

  uint8_t SCLI3CExternDuration3;/*!< Specifies the I3C extended low periods  duration in number of kernel clock 
                                     cycles, used for legacy I2C commands.
                                     This parameter must be a number between Min_Data=0 and Max_Data=0xFF.            */

  uint8_t SCLI3CExternDuration4;/*!< Specifies the I3C extended low periods  duration in number of kernel clock 
                                     cycles, used for legacy I2C commands.
                                     This parameter must be a number between Min_Data=0 and Max_Data=0xFF.            */

  uint8_t SCLI3CExternTermn;    /*!< Specifies the I3C extended low periods  duration in number of kernel clock 
                                     cycles, used for legacy I2C commands.
                                     This parameter must be a number between Min_Data=0 and Max_Data=0xFF.            */

  uint8_t BusFreeDuration;      /*!< Specifies the I3C controller duration in number of kernel clock cycles, after
                                     a stop and before a start.
                                     This parameter must be a number between Min_Data=0 and Max_Data=0xFF.            */

} LL_I3C_CtrlBusConfTypeDef;
/**
  * @}
  */

/** @defgroup I3C_LL_ES_TARGET_BUS_CONFIG_STRUCTURE_DEFINITION I3C Target Bus Configuration Structure definition
  * @brief    I3C LL Target Bus Configuration Structure definition
  * @{
  */
typedef struct
{
  uint32_t IdleCntMultDuration;   /*!< Specifies Idle Count Multiplier. used in Slave mode.
                                       This parameter must be a number between Min_Data=0 and Max_Data=0x3.             */

  uint32_t BusIdleDuration;       /*!< Specifies Idle Coefficient. used in Slave mode.
                                       This parameter can be set to ENABLE or DISABLE                                   */

  uint32_t BusAvailableDuration;  /*!< Specifies the I3C target duration in number of kernel clock cycles, when
                                       the SDA and the SCL are high for at least taval.
                                       This parameter must be a number between Min_Data=0 and Max_Data=0xFF.            */
  uint32_t MaxReadSpeedDuration;  /*!< Specifies the I3C target duration in number of kernel clock cycles, when
                                       the SDA and the SCL are high for at least taval.
                                       This parameter must be a number between Min_Data=0 and Max_Data=0xFF.            */
  uint32_t ClockDataTurnDuration; /*!< Specifies the I3C target duration in number of kernel clock cycles, when
                                       the SDA and the SCL are high for at least taval.
                                       This parameter must be a number between Min_Data=0 and Max_Data=0xFF.            */
} LL_I3C_TgtBusConfTypeDef;

/** @defgroup I3C_ES_TARGETSTRUCTURE_DEFINITION I3C Target Structure definition
  * @brief    I3C Target Structure definition
  * @{
  */
typedef struct
{
  uint8_t AdaptMode;                   /*!< Specifies Adaptive I2C or I3C. used in Slave mode.
                                            This parameter can be set to ENABLE or DISABLE                              */

  uint8_t StaticAddr;                  /*!< Specifies Taregt static address.
                                       This parameter must be a number between Min_Data=0 and Max_Data=0x7F.            */

  uint8_t StaticAddrValid;             /*!< Specifies Taregt static address valid.
                                            This parameter can be set to ENABLE or DISABLE                              */

} I3C_TgtInitTypeDef;
/**
  * @}
  */

/** @defgroup I3C_Exported_Types I3C Exported Types
  * @{
  */
/** @defgroup I3C_Init_Structure_definition I3C Init Structure definition
  * @brief    I3C Init Structure definition
  * @{
  */
typedef struct
{
  LL_I3C_CtrlBusConfTypeDef CtrlBusCharacteristic; /*!< Specifies the I3C controller bus characteristic configuration
                                                        when Controller mode                                          */

  LL_I3C_TgtBusConfTypeDef  TgtBusCharacteristic;  /*!< Specifies the I3C target bus characteristic configuration
                                                        when Target mode                                              */

  I3C_TgtInitTypeDef        TgtInit;               /*!< Specifies the I3C configuration                               */

} I3C_InitTypeDef;
/**
  * @}
  */

/** @defgroup I3C_FIFO_Config_Structure_definition I3C FIFO Configuration Structure definition
  * @brief    I3C FIFO configuration structure definition
  * @{
  */
typedef struct
{
  uint32_t IBIStatusThreshold; /*!< Specifies the I3C IBI status FIFO threshold level.
                                    This parameter must be a value of @ref I3C_IBIS_FIFO_THRESHOLD           */

  uint32_t IBIDataThreshold;   /*!< Specifies the I3C IBI data FIFO threshold level.
                                    This parameter must be a value of @ref I3C_IBID_FIFO_THRESHOLD           */

  uint32_t RespThreshold;      /*!< Specifies the I3C Response threshold level.
                                    This parameter must be a value of @ref I3C_RSP_FIFO_THRESHOLD            */

  uint32_t CmdEmptyThreshold;  /*!< Specifies the I3C Command empty FIFO threshold level.
                                    This parameter must be a value of @ref I3C_CEPT_FIFO_THRESHOLD           */

  uint32_t RxStartThreshold;   /*!< Specifies the I3C Rx Start FIFO threshold level.
                                    This parameter must be a value of @ref I3C_RXS_FIFO_THRESHOLD            */

  uint32_t TxStartThreshold;   /*!< Specifies the I3C Tx Start FIFO threshold level.
                                    This parameter must be a value of @ref I3C_TXS_FIFO_THRESHOLD            */

  uint32_t RxBuffThreshold;    /*!< Specifies the I3C Rx Buff FIFO threshold level.
                                    This parameter must be a value of @ref I3C_RXB_FIFO_THRESHOLD            */

  uint32_t TxBuffThreshold;    /*!< Specifies the I3C Tx Buff FIFO threshold level.
                                    This parameter must be a value of @ref I3C_TXB_FIFO_THRESHOLD            */

} I3C_FifoConfTypeDef;
/**
  * @}
  */

/** @defgroup I3C_Controller_Config_Structure_definition I3C Controller Configuration Structure definition
  * @brief    I3C controller configuration structure definition
  * @{
  */
typedef struct
{
  uint8_t DynamicAddr;            /*!< Specifies the dynamic address of the controller when goes in target mode.
                                       This parameter must be a number between Min_Data=0x00 and Max_Data=0x7F        */

  FunctionalState HotJoinAllowed; /*!< Specifies the Enable/Disable state of the controller Hot Join acknowledgement
                                       when receiving a hot join request from target.
                                       This parameter can be set to ENABLE or DISABLE                                 */

  FunctionalState I2CSlaveState;  /*!< Specifies whether an I2C device is present.
                                       This parameter can be set to ENABLE or DISABLE                                 */

  uint8_t IBAInclude;             /*!< Specifies use to include broadcast addresses in private transmissions.
                                       This parameter can be set to ENABLE or DISABLE                                 */

} I3C_CtrlConfTypeDef;
/**
  * @}
  */

/** @defgroup I3C_Target_Config_Structure_definition I3C Target Configuration Structure definition
  * @brief    I3C target configuration structure definition
  * @{
  */
typedef struct
{
  uint8_t Identifier;                  /*!< Specifies the target characteristic ID (MIPI named reference DCR).
                                            This parameter must be a number between Min_Data=0x00 and Max_Data=0xFF   */

  uint8_t MIPIIdentifier;              /*!< Specifies the bits [12-15] of the 48-provisioned ID
                                            (MIPI named reference PID), other 48-provisioned ID are hardcoded.
                                            This parameter must be a number between Min_Data=0x00 and Max_Data=0x0F   */

  FunctionalState HotJoinRequest;      /*!< Specifies the Enable/Disable state of the target hot join
                                            authorization request.
                                            This parameter can be set to ENABLE or DISABLE                            */

  FunctionalState IBIRequest;          /*!< Specifies the Enable/Disable state of the target in Band Interrupt
                                            authorization request.
                                            This parameter can be set to ENABLE or DISABLE BCR[1]                     */

  FunctionalState SirRequest;          /*!< Specifies the Enable/Disable state of the target in Band Interrupt
                                            authorization request.
                                            This parameter can be set to ENABLE or DISABLE BCR[1]                     */

  uint16_t MaxReadDataSize;            /*!< Specifies the numbers of data bytes that the target can read at maximum.
                                            This parameter must be a number between Min_Data=0x00 and Max_Data=0xFFFF */

  uint16_t MaxWriteDataSize;           /*!< Specifies the numbers of data bytes that the target can write at maximum.
                                            This parameter must be a number between Min_Data=0x00 and Max_Data=0xFFFF */

  uint8_t MaxReadTurnAround;           /*!< Specifies the target maximum read turnaround byte.
                                            This parameter must be a number between Min_Data=0x00 and Max_Data=0xFFFFFF */

  uint32_t DataTurnAroundDuration;     /*!< Specifies the I3C target clock-to-data turnaround time.
                                            This parameter must be a number between Min_Data=0x00 and Max_Data=0x04 */

  uint32_t MaxReadDataSpeed;           /*!< Specifies the I3C target returned GETMXDS CCC format.
                                            This parameter must be a number between Min_Data=0x00 and Max_Data=0x04 */

  uint32_t MaxWriteDataSpeed;          /*!< Specifies the I3C target returned GETMXDS CCC format.
                                            This parameter must be a number between Min_Data=0x00 and Max_Data=0x04 */

  FunctionalState MaxSpeedLimitation;  /*!< Specifies the Enable/Disable state of the target max data speed limitation. */

} I3C_TgtConfTypeDef;
/**
  * @}
  */

/** @defgroup I3C_Device_Config_Structure_definition I3C Device Configuration Structure definition
  * @brief    I3C device configuration structure definition
  * @{
  */
typedef struct
{
  uint8_t         DeviceIndex;       /*!< Specifies the index value of the device in the DEVRx register.
                                          This parameter must be a number between Min_Data=1 and Max_Data=4           */

  uint8_t         DeviceType;        /*!< Specifies the device is I3C or I2C in the DEVRx register.
                                          This parameter must be a value of @ref I3C_Device_Type                      */

  uint8_t         NackCnt;           /*!< Specifies the device NACK Repeat times in the DEVRx register.
                                          This parameter must be a value of @ref I3C_Device_Type                      */

  uint8_t         TargetDynamicAddr; /*!< Specifies the dynamic address of the target x (1 to 4) connected on the bus.
                                          This parameter must be a number between Min_Data=0x00 and Max_Data=0x7F     */

  uint8_t         MRReject;          /*!< Specifies the MR reject.
                                          This parameter can be set to ENABLE or DISABLE                              */

  uint8_t         SIRReject;         /*!< Specifies the SIR reject.
                                          This parameter can be set to ENABLE or DISABLE                              */

  uint8_t         IBIWithData;       /*!< Specifies the IBI payload.
                                          This parameter can be set to ENABLE or DISABLE                              */

  uint8_t         IBIPECEN;          /*!< Specifies the IBI data check.
                                          This parameter can be set to ENABLE or DISABLE                              */

  uint8_t         TargetStaticAddr;  /*!< Specifies the Static address of the target address connected on the bus.
                                          This parameter must be a number between Min_Data=0x00 and Max_Data=0x7F     */
} I3C_DeviceConfTypeDef;
/**
  * @}
  */

/** @defgroup I3C_Xfer_Command_structure_definition I3C Xfer Command Structure Definition
  * @brief    I3C Xfer command structure definition
  * @{
  */
typedef struct
{
  uint8_t         Pec;          /*!< Specifies the Enable PEC error checking
                                     This parameter can be set to ENABLE or DISABLE                              */

  uint8_t         Toc;          /*!< Specifies the Stop bit.
                                     This parameter can be set to ENABLE or DISABLE                              */

  uint8_t         RnW;          /*!< Specifies the Write or Read.
                                     This parameter can be set to ENABLE or DISABLE                              */

  uint8_t         Sdap;         /*!< Specifies the Short data parameters exist.
                                     This parameter can be set to ENABLE or DISABLE                              */

  uint8_t         Roc;          /*!< Specifies the Completion Response.
                                     This parameter can be set to ENABLE or DISABLE                              */

  uint8_t         Dap;          /*!< Specifies the Byte Defined.
                                     This parameter can be set to ENABLE or DISABLE                              */

  uint8_t         Speed;        /*!< Specifies the Speed mode.
                                     This parameter must be a number between Min_Data=0x00 and Max_Data=0x07     */

  uint8_t         DevIndx;      /*!< Specifies the Device index.
                                     This parameter must be a number between Min_Data=0x00 and Max_Data=0x04     */

  uint8_t         CP;           /*!< Specifies the Command exist.
                                     This parameter can be set to ENABLE or DISABLE                              */

  uint8_t         Cmd;          /*!< Specifies the Transmit command.
                                     This parameter must be a number between Min_Data=0x00 and Max_Data=0xFF     */

  uint8_t         Tid;          /*!< Specifies the Event ID.
                                     This parameter must be a number between Min_Data=0x00 and Max_Data=0x0F     */

  uint8_t         CmdAttr;      /*!< Specifies the Command Properties.
                                     This parameter must be a number between Min_Data=0x00 and Max_Data=0x03     */

  uint16_t        DataLength;   /*!< Specifies the Data length.
                                     This parameter must be a number between Min_Data=0x00 and Max_Data=0xFFFF,
                                     only use in target mode */

} I3C_XferCmdTypeDef;
/**
  * @}
  */

/** @defgroup I3C_Xfer_Argument_structure_definition I3C Xfer Argument Structure Definition
  * @brief    I3C Xfer argument structure definition
  * @{
  */
typedef struct
{
  uint16_t        DataLength;   /*!< Specifies the Data length.
                                     This parameter must be a number between Min_Data=0x00 and Max_Data=0x7F     */

  uint8_t         Dbyte;        /*!< Specifies Define byte.
                                     This parameter must be a number between Min_Data=0x00 and Max_Data=0xFF     */

  uint8_t         CmdAttr;      /*!< Specifies the Command Properties.
                                     This parameter must be a number between Min_Data=0x00 and Max_Data=0x03     */

} I3C_XferArgTypeDef;
/**
  * @}
  */

/** @defgroup I3C_Short_Data_Argument_structure_definition I3C Short Data Argument Structure Definition
  * @brief    I3C short data argument structure definition
  * @{
  */
typedef struct
{
  uint8_t         ByteStrb;     /*!< Specifies the Byte Strobe.
                                     This parameter must be a number between Min_Data=0x00 and Max_Data=0xFF     */

  uint8_t         DataByte0;    /*!< Specifies the Data byte 0.
                                     This parameter must be a number between Min_Data=0x00 and Max_Data=0xFF     */

  uint8_t         DataByte1;    /*!< Specifies the Data byte 1.
                                     This parameter must be a number between Min_Data=0x00 and Max_Data=0xFF     */

  uint8_t         DataByte2;    /*!< Specifies the Data byte 2.
                                     This parameter must be a number between Min_Data=0x00 and Max_Data=0xFF     */

  uint8_t         CmdAttr;      /*!< Specifies the Command Properties.
                                     This parameter must be a number between Min_Data=0x00 and Max_Data=0x03     */

} I3C_ShortDataArguTypeDef;
/**
  * @}
  */

/** @defgroup I3C_Address_Assignment_Command_Data_structure_definition I3C Address Assignment Command Data Structure Definition
  * @brief    I3C address assignment command data structure definition
  * @{
  */
typedef struct
{
  uint8_t         Tid;          /*!< Specifies the Event ID.
                                     This parameter must be a number between Min_Data=0x00 and Max_Data=0x0F     */

  uint8_t         Cmd;          /*!< Specifies the Transmit command.
                                     This parameter must be a number between Min_Data=0x00 and Max_Data=0xFF     */

  uint8_t         DevIndx;      /*!< Specifies the Device index.
                                     This parameter must be a number between Min_Data=0x00 and Max_Data=0x04     */

  uint16_t        DevCnt;       /*!< Specifies the dynamic address of the target x (1 to 4) connected on the bus.
                                     This parameter must be a number between Min_Data=0x00 and Max_Data=0x7F     */

  uint8_t         Roc;          /*!< Specifies the Completion Response.
                                     This parameter can be set to ENABLE or DISABLE                              */

  uint8_t         CmdAttr;      /*!< Specifies the Command Properties.
                                     This parameter must be a number between Min_Data=0x00 and Max_Data=0x03     */

  uint8_t         Toc;          /*!< Specifies the Stop bit.
                                     This parameter can be set to ENABLE or DISABLE                              */

} I3C_AddrAssiCmdTypeDef;
/**
  * @}
  */

/** @defgroup I3C_mode_structure_definition I3C mode structure definition
  * @brief    I3C Mode structure definition
  * @{
  */
typedef enum
{
  HAL_I3C_CMD_TRANSCMD  = 0x00U,  /*!< I3C Transfer command        */
  HAL_I3C_CMD_TRANSARGU = 0x01U,  /*!< I3C Transfer Argument       */
  HAL_I3C_CMD_SDATAARGU = 0x02U,  /*!< I3C Short Data Argument     */
  HAL_I3C_CMD_ADDRCMD   = 0x03U,  /*!< I3C Address Assign Command  */
} HAL_I3C_CMDTypeDef;
/**
  * @}
  */

/** @defgroup I3C_Xfer_Command_structure_definition I3C Xfer Command Structure Definition
  * @brief    I3C Xfer command structure definition
  * @{
  */
typedef struct
{
  I3C_XferCmdTypeDef       Command;
  I3C_XferArgTypeDef       Argument;
  I3C_ShortDataArguTypeDef SDArgument;
  I3C_AddrAssiCmdTypeDef   AddrAssCommand;
}I3C_CmdTypeDef;
/**
  * @}
  */

/** @defgroup I3C_Rseponse_Data_structure_definition I3C Response Data Structure Definition
  * @brief    I3C response data structure definition
  * @{
  */
typedef struct
{
  uint16_t        DataLength;   /*!< Specifies the Data length.
                                     This parameter must be a number between Min_Data=0x00 and Max_Data=0xFFFF   */

  uint8_t         Ccct;         /*!< Specifies the CCCT.
                                     This parameter must be a number between Min_Data=0x00 and Max_Data=0xFF     */

  uint8_t         XferDirect;   /*!< Specifies the xfer direct.
                                     This parameter can be set to ENABLE or DISABLE                              */

  uint8_t         Tid;          /*!< Specifies the Event ID.
                                     This parameter must be a number between Min_Data=0x00 and Max_Data=0x0F     */

  uint8_t         ErrSts;       /*!< Specifies the Error status.
                                     This parameter must be a number between Min_Data=0x00 and Max_Data=0x7F     */
} I3C_RespTypeDef;
/**
  * @}
  */

/** @defgroup I3C_IBI_Status_Data_structure_definition I3C IBI Status Data Structure Definition
  * @brief    I3C ibi statuse data structure definition
  * @{
  */
typedef struct
{
  uint16_t        DataLength;   /*!< Specifies the Data length.
                                     This parameter must be a number between Min_Data=0x00 and Max_Data=0xFFFF   */

  uint8_t         IbiID;        /*!< Specifies the IBI ID.
                                     This parameter must be a number between Min_Data=0x00 and Max_Data=0xFFFF   */

  uint8_t         LastStatus;   /*!< Specifies the IBI last status.
                                     This parameter can be set to ENABLE or DISABLE                              */

  uint8_t         IbiSts;       /*!< Specifies the IBI status.
                                     This parameter can be set to ENABLE or DISABLE                              */

  uint8_t         IbiErr;       /*!< Specifies the IBI error.
                                     This parameter can be set to ENABLE or DISABLE                              */

} I3C_IBIStsTypeDef;
/**
  * @}
  */

/** @defgroup I3C_mode_structure_definition I3C mode structure definition
  * @brief    I3C Mode structure definition
  * @{
  */
typedef enum
{
  HAL_I3C_MODE_NONE       = 0x00U,  /*!< No I3C communication on going             */
  HAL_I3C_MODE_CONTROLLER = 0x01U,  /*!< I3C communication is in controller Mode   */
  HAL_I3C_MODE_TARGET     = 0x02U,  /*!< I3C communication is in target Mode       */

} HAL_I3C_ModeTypeDef;
/**
  * @}
  */

/** @defgroup HAL_state_structure_definition HAL state structure definition
  * @brief    HAL State structure definition
  * @{
  */
typedef enum
{
  HAL_I3C_STATE_RESET       = 0x00U,   /*!< Peripheral is not yet Initialized                   */
  HAL_I3C_STATE_READY       = 0x10U,   /*!< Peripheral Initialized and ready for use            */
  HAL_I3C_STATE_BUSY        = 0x20U,   /*!< An internal process is ongoing                      */
  HAL_I3C_STATE_BUSY_TX     = 0x21U,   /*!< Data Transmission process is ongoing                */
  HAL_I3C_STATE_BUSY_RX     = 0x22U,   /*!< Data Reception process is ongoing                   */
  HAL_I3C_STATE_BUSY_TX_RX  = 0x23U,   /*!< Data Multiple Transfer process is ongoing           */
  HAL_I3C_STATE_BUSY_DAA    = 0x24U,   /*!< Dynamic address assignment process is ongoing       */
  HAL_I3C_STATE_BUSY_IBI    = 0x25U,   /*!< IBI is ongoing                                      */
  HAL_I3C_STATE_BUSY_HJ     = 0x26U,   /*!< Hot Join is ongoing                                 */
  HAL_I3C_STATE_LISTEN      = 0x30U,   /*!< Listen process is ongoing                           */
  HAL_I3C_STATE_ABORT       = 0x60U,   /*!< Abort user request ongoing                          */
  HAL_I3C_STATE_ERROR       = 0xE0U,   /*!< Error                                               */

} HAL_I3C_StateTypeDef;
/**
  * @}
  */

/** @defgroup I3C_CCCInfoTypeDef_Structure_definition I3C CCCInfoTypeDef Structure definition
  * @brief    I3C CCCInfoTypeDef Structure definition
  * @{
  */
typedef struct
{
  uint32_t DynamicAddrValid;    /*!< I3C target Dynamic Address Valid (updated during ENTDAA/RSTDAA/SETNEWDA CCC)
                                     This parameter can be Valid=1U or Not Valid=0U                                   */
  uint32_t DynamicAddr;         /*!< I3C target Dynamic Address (updated during ENTDAA/RSTDAA/SETNEWDA CCC)           */
  uint32_t MaxWriteLength;      /*!< I3C target Maximum Write Length (updated during SETMWL CCC)                      */
  uint32_t MaxReadLength;       /*!< I3C target Maximum Read Length (updated during SETMRL CCC)                       */
  uint32_t ResetAction;         /*!< I3C target Reset Action level (updated during RSTACT CCC)                        */
  uint32_t ActivityState;       /*!< I3C target Activity State (updated during ENTASx CCC)                            */
  uint32_t HotJoinAllowed;      /*!< I3C target Hot Join (updated during ENEC/DISEC CCC)
                                     This parameter can be Allowed=1U or Not Allowed=0U                               */
  uint32_t InBandAllowed;       /*!< I3C target In Band Interrupt (updated during ENEC/DISEC CCC)
                                     This parameter can be Allowed=1U or Not Allowed=0U                               */
  uint32_t IBICRTgtAddr;        /*!< I3C controller receive Target Address during IBI or Controller Role Request event*/

} I3C_CCCInfoTypeDef;
/**
  * @}
  */

/** @defgroup I3C_DataTypeDef_Structure_definition I3C DataTypeDef Structure definition
  * @brief    I3C DataTypeDef Structure definition
  * @{
  */
typedef struct
{
  uint8_t   *pBuffer;  /*!< Pointer to the buffer containing all data values to transfer */
  uint32_t  Size;      /*!< The size of pBuffer in bytes                                 */

} I3C_DataTypeDef;

/**
  * @}
  */

/** @defgroup I3C_BCRTypeDef_Structure_definition I3C BCRTypeDef Structure definition
  * @brief    I3C BCRTypeDef Structure definition
  * @{
  */
typedef struct
{
  FunctionalState         MaxDataSpeedLimitation;  /*!< Max data speed limitation */
  FunctionalState         IBIRequestCapable;       /*!< IBI request capable */
  FunctionalState         IBIPayload;              /*!< IBI payload data */
  FunctionalState         OfflineCapable;          /*!< Offline capable */
  FunctionalState         VirtualTargetSupport;    /*!< Virtual target support */
  FunctionalState         AdvancedCapabilities;    /*!< Advanced capabilities */
  FunctionalState         DeviceRole;              /*!< Device role */
} I3C_BCRTypeDef;
/**
  * @}
  */

/** @defgroup I3C_PIDTypeDef_Structure_definition I3C PIDTypeDef Structure definition
  * @brief    I3C_PIDTypeDef Structure definition
  * @{
  */
typedef struct
{
  uint16_t  MIPIMID;         /*!< MIPI Manufacturer ID */
  uint8_t   IDTSEL;          /*!< Provisioned ID Type Selector */
  uint16_t  PartID;          /*!< Part ID device vendor to define */
  uint8_t   MIPIID;          /*!< Instance ID */

} I3C_PIDTypeDef;
/**
  * @}
  */

/** @defgroup I3C_ENTDAAPayloadTypeDef_Structure_definition I3C ENTDAAPayloadTypeDef Structure definition
  * @brief    I3C ENTDAAPayloadTypeDef Structure definition
  * @{
  */
typedef struct
{
  I3C_BCRTypeDef   BCR;             /*!< Bus Characteristics Register */
  uint32_t         DCR;             /*!< Device Characteristics Register */
  I3C_PIDTypeDef   PID;             /*!< Provisioned ID */

} I3C_ENTDAAPayloadTypeDef;
/**
  * @}
  */

/** @defgroup I3C_PrivateTypeDef_Structure_definition I3C PrivateTypeDef Structure definition
  * @brief    I3C PrivateTypeDef Structure definition
  * @{
  */
typedef struct
{
  uint8_t            TargetAddr;  /*!< Dynamic or Static target Address                                 */
  I3C_DataTypeDef    TxBuf;       /*!< Buffer structure containing the data to transmit (little endian) */
  I3C_DataTypeDef    RxBuf;       /*!< Buffer structure containing the data to receive (little endian)  */
  uint32_t           Direction;   /*!< Read and/or write message                                        */

} I3C_PrivateTypeDef;
/**
  * @}
  */

/** @defgroup I3C_XferTypeDef_Structure_definition I3C XferTypeDef Structure definition
  * @brief    I3C XferTypeDef Structure definition
  * @{
  */
typedef struct
{
  I3C_DataTypeDef    TxBuf;        /*!< Buffer structure containing the data to transmit         */
  I3C_DataTypeDef    RxBuf;        /*!< Buffer structure containing the data to receive          */

} I3C_XferTypeDef;
/**
  * @}
  */

/** @defgroup I3C_handle_Structure_definition I3C handle Structure definition
  * @brief    I3C handle Structure definition
  * @{
  */
typedef struct __I3C_HandleTypeDef
{
  I3C_TypeDef                *Instance;                           /*!< I3C registers base address                */

  I3C_InitTypeDef            Init;                                /*!< I3C communication parameters              */

  uint32_t                   CmdValue;

  uint32_t                   RspValue;

  uint32_t                   RspStatus;

  uint32_t                   IbiValue;

  uint8_t                    *pIbiBuffPtr;                         /*!< Pointer to UART Tx transfer Buffer */

  uint8_t                    *pRespBuffPtr;                         /*!< Pointer to UART Tx transfer Buffer */

  uint8_t                    *pCmdBuffPtr;                         /*!< Pointer to UART Tx transfer Buffer */

  I3C_XferTypeDef            *pXferData;                           /*!< I3C transfer buffers pointer              */

  uint8_t                    *pTxBuffPtr;                         /*!< Pointer to UART Tx transfer Buffer */

  uint32_t                   TxXferSize;                          /*!< UART Tx Transfer size              */

  __IO uint32_t              TxXferCount;                         /*!< UART Tx Transfer Counter           */

  uint8_t                    *pRxBuffPtr;                         /*!< Pointer to UART Rx transfer Buffer */

  uint32_t                   RxXferSize;                          /*!< UART Rx Transfer size              */

  __IO uint32_t              RxXferCount;                         /*!< UART Rx Transfer Counter           */

#if defined(HAL_DMA_MODULE_ENABLED)

  DMA_HandleTypeDef          *hdmatx;                             /*!< I3C Tx DMA handle parameters              */

  DMA_HandleTypeDef          *hdmarx;                             /*!< I3C Rx DMA handle parameters              */

#endif /* HAL_DMA_MODULE_ENABLED */

  HAL_LockTypeDef            Lock;                                /*!< I3C locking object                        */

  __IO HAL_I3C_StateTypeDef  State;                               /*!< I3C communication state                   */

  __IO HAL_I3C_StateTypeDef  PreviousState;                       /*!< I3C communication previous state          */

  __IO uint32_t              ErrorCode;                           /*!< I3C Error code                            */

  HAL_StatusTypeDef(*XferISR)(struct __I3C_HandleTypeDef *hi3c,
                              uint32_t itMasks);                  /*!< I3C transfer IRQ handler function pointer */

  void(*ptrTxFunc)(struct __I3C_HandleTypeDef *hi3c);             /*!< I3C transmit function pointer             */

  void(*ptrRxFunc)(struct __I3C_HandleTypeDef *hi3c);             /*!< I3C receive function pointer              */

#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1U)

  void (* CtrlTxCpltCallback)(struct __I3C_HandleTypeDef *hi3c);
  /*!< I3C Controller private data and CCC Tx Transfer complete callback                           */

  void (* CtrlRxCpltCallback)(struct __I3C_HandleTypeDef *hi3c);
  /*!< I3C Controller private data and CCC Rx Transfer completed callback                          */

  void (* CtrlDAACpltCallback)(struct __I3C_HandleTypeDef *hi3c);
  /*!< I3C Controller Dynamic Address Assignment completed callback                                */

  void (* CtrlIBIReqCpltCallback)(struct __I3C_HandleTypeDef *hi3c);
  /*!< I3C Controller IBI completed callback                                                       */

  void (* TgtIBIReqCpltCallback)(struct __I3C_HandleTypeDef *hi3c);
  /*!< I3C Controller IBI completed callback                                                       */

  void (* TgtReqDynamicAddrCallback)(struct __I3C_HandleTypeDef *hi3c, uint64_t targetPayload);
  /*!< I3C Controller request dynamic address callback during Dynamic Address Assignment processus */

  void (* TgtTxCpltCallback)(struct __I3C_HandleTypeDef *hi3c);
  /*!< I3C Target private data Tx Transfer completed callback                                      */

  void (* TgtRxCpltCallback)(struct __I3C_HandleTypeDef *hi3c);
  /*!< I3C Target private data Rx Transfer completed callback                                      */

  void (* TgtHotJoinCallback)(struct __I3C_HandleTypeDef *hi3c, uint8_t dynamicAddress);
  /*!< I3C Target Hot-Join callback                                                                */

  void (* ErrorCallback)(struct __I3C_HandleTypeDef *hi3c);
  /*!< I3C Error callback                                                                          */

  void (* AbortCpltCallback)(struct __I3C_HandleTypeDef *hi3c);
  /*!< I3C Abort complete callback                                                                 */

  void (* MspInitCallback)(struct __I3C_HandleTypeDef *hi3c);
  /*!< I3C Msp Init callback                                                                       */

  void (* MspDeInitCallback)(struct __I3C_HandleTypeDef *hi3c);
  /*!< I3C Msp DeInit callback                                                                     */

#endif /* USE_HAL_I3C_REGISTER_CALLBACKS == 1U */

} I3C_HandleTypeDef;
/**
  * @}
  */

#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1U)
/** @defgroup HAL_I3C_Callback_ID_definition I3C callback ID definition
  * @brief    HAL I3C callback ID definition
  * @{
  */
typedef enum
{
  /*!< I3C Controller Tx Transfer completed callback ID                  */
  HAL_I3C_CTRL_TX_COMPLETE_CB_ID               = 0x00U,
  /*!< I3C Controller Rx Transfer completed callback ID                  */
  HAL_I3C_CTRL_RX_COMPLETE_CB_ID               = 0x01U,
  /*!< I3C Controller Dynamic Address Assignment completed callback ID   */
  HAL_I3C_CTRL_DAA_COMPLETE_CB_ID              = 0x02U,
  /*!< I3C Controller request dynamic address completed callback ID      */
  HAL_I3C_TGT_REQ_DYNAMIC_ADDR_CB_ID           = 0x03U,
  /*!< I3C Target Tx Transfer completed callback ID                      */
  HAL_I3C_TGT_TX_COMPLETE_CB_ID                = 0x04U,
  /*!< I3C Target Rx Transfer completed callback ID                      */
  HAL_I3C_TGT_RX_COMPLETE_CB_ID                = 0x05U,
  /*!< I3C Target Hot-join notification callback ID                      */
  HAL_I3C_TGT_HOTJOIN_CB_ID                    = 0x06U,
  /*!< I3C Error callback ID                                             */
  HAL_I3C_ERROR_CB_ID                          = 0x07U,
  /*!< I3C Abort callback ID                                             */
  HAL_I3C_ABORT_CB_ID                          = 0x08U,
  /*!< I3C Msp Init callback ID                                          */
  HAL_I3C_MSPINIT_CB_ID                        = 0x09U,
  /*!< I3C Msp DeInit callback ID                                        */
  HAL_I3C_MSPDEINIT_CB_ID                      = 0x0AU,
  /*!< I3C Controller IBI completed callback ID                          */
  HAL_I3C_CTRL_IBI_COMPLETE_CB_ID              = 0x0BU
  /*!< I3C Target IBI completed callback ID                              */
  HAL_I3C_TGT_IBI_COMPLETE_CB_ID               = 0x0CU

} HAL_I3C_CallbackIDTypeDef;
/**
  * @}
  */

/** @defgroup HAL_I3C_Callback_Pointer_definition I3C callback Pointer definition
  * @brief    HAL I3C callback pointer definition
  * @{
  */
typedef  void (*pI3C_CallbackTypeDef)(I3C_HandleTypeDef *hi3c);
typedef  void (*pI3C_TgtHotJoinCallbackTypeDef)(I3C_HandleTypeDef *hi3c, uint8_t dynamicAddress);
typedef  void (*pI3C_TgtReqDynamicAddrCallbackTypeDef)(I3C_HandleTypeDef *hi3c, uint64_t targetPayload);
/**
  * @}
  */
#endif /* USE_HAL_I3C_REGISTER_CALLBACKS == 1U */

/**
  * @}
  */

/* Exported constants ------------------------------------------------------------------------------------------------*/
/** @defgroup I3C_Exported_Constants I3C Exported Constants
  * @{
  */

/** @defgroup HAL_I3C_Notification_ID_definition I3C Notification ID definition
  * @brief    HAL I3C Notification ID definition
  * @{
  */

#define EVENT_ID_GETACCCR   (0x00000001U)
/*!< I3C target complete controller-role hand-off (direct GETACCR CCC) event         */
#define EVENT_ID_IBIEND     (0x00000002U)
/*!< I3C target IBI end process event                                                */
#define EVENT_ID_DAU        (0x00000004U)
/*!< I3C target receive a dynamic address update (ENTDAA/RSTDAA/SETNEWDA CCC) event  */
#define EVENT_ID_GETx       (0x00000008U)
/*!< I3C target receive any direct GETxxx CCC event                                  */
#define EVENT_ID_GETSTATUS  (0x00000010U)
/*!< I3C target receive get status command (direct GETSTATUS CCC) event              */
#define EVENT_ID_SETMWL     (0x00000020U)
/*!< I3C target receive maximum write length update (direct SETMWL CCC) event        */
#define EVENT_ID_SETMRL     (0x00000040U)
/*!< I3C target receive maximum read length update(direct SETMRL CCC) event          */
#define EVENT_ID_RSTACT     (0x00000080U)
/*!< I3C target detect reset pattern (broadcast or direct RSTACT CCC) event          */
#define EVENT_ID_ENTASx     (0x00000100U)
/*!< I3C target receive activity state update (direct or broadcast ENTASx) event     */
#define EVENT_ID_ENEC_DISEC (0x00000200U)
/*!< I3C target receive a direct or broadcast ENEC/DISEC CCC event                   */
#define EVENT_ID_RESPONSE   (0x00000400U)
/*!< I3C target receive a direct or broadcast ENEC/DISEC CCC event                   */
#define EVENT_ID_WKP        (0x00001000U)
/*!< I3C target wakeup event                                                         */
#define EVENT_ID_IBI        (0x00002000U)
/*!< I3C controller receive IBI event                                                */
#define EVENT_ID_CR         (0x00004000U)
/*!< I3C controller controller-role request event                                    */
#define EVENT_ID_HJ         (0x00008000U)
/*!< I3C controller hot-join event                                                   */
/**
  * @}
  */

/** @defgroup I3C_OPTION_DEFINITION OPTION DEFINITION
  * @note     HAL I3C option value coding follow below described bitmap:
  *           b31
  *                0  : message end type restart
  *                1  : message end type stop
  *           b30-b29-b28-b27
  *                0010  : I3C private message
  *                0011  : direct CCC message
  *                0110  : broadcast CCC message
  *                0100  : I2C private message
  *           b4
  *                0  : message without arbitration header
  *                1  : message with arbitration header
  *           b0
  *                0  : message without defining byte
  *                1  : message with defining byte
  *
  *           other bits (not used)
  * @{
  */
#define I3C_DIRECT_WITH_DEFBYTE_RESTART       (0x18000001U) /*!< Restart between each Direct Command then Stop
                                                                 request for last command.
                                                                 Each Command have an associated defining byte        */
#define I3C_DIRECT_WITH_DEFBYTE_STOP          (0x98000001U) /*!< Stop between each Direct Command.
                                                                 Each Command have an associated defining byte        */
#define I3C_DIRECT_WITHOUT_DEFBYTE_RESTART    (0x18000000U) /*!< Restart between each Direct Command then Stop
                                                                 request for last command.
                                                                 Each Command have not an associated defining byte    */
#define I3C_DIRECT_WITHOUT_DEFBYTE_STOP       (0x98000000U) /*!< Stop between each Direct Command.
                                                                 Each Command have not an associated defining byte    */
#define I3C_BROADCAST_WITH_DEFBYTE_RESTART    (0x30000001U) /*!< Restart between each Broadcast Command then Stop
                                                                 request for last command.
                                                                 Each Command have an associated defining byte        */
#define I3C_BROADCAST_WITH_DEFBYTE_STOP       (0xB0000001U) /*!< Stop between each Broadcast Command.
                                                                 Each Command have an associated defining byte        */
#define I3C_BROADCAST_WITHOUT_DEFBYTE_RESTART (0x30000000U) /*!< Restart between each Broadcast Command then Stop
                                                                 request for last command.
                                                                 Each Command have not an associated defining byte    */
#define I3C_BROADCAST_WITHOUT_DEFBYTE_STOP    (0xB0000000U) /*!< Stop between each Broadcast Command.
                                                                 Each Command have not an associated defining byte    */
#define I3C_PRIVATE_WITH_ARB_RESTART          (0x10000000U) /*!< Restart between each I3C Private message then Stop
                                                                 request for last message.
                                                                 Each Message start with an arbitration header after
                                                                 start bit condition                                  */
#define I3C_PRIVATE_WITH_ARB_STOP             (0x90000000U) /*!< Stop between each I3C Private message.
                                                                 Each Message start with an arbitration header after
                                                                 start bit condition                                  */
#define I3C_PRIVATE_WITHOUT_ARB_RESTART       (0x10000004U) /*!< Restart between each I3C message then Stop request
                                                                 for last message.
                                                                 Each Message start with Target address after start
                                                                 bit condition                                        */
#define I3C_PRIVATE_WITHOUT_ARB_STOP          (0x90000004U) /*!< Stop between each I3C Private message.
                                                                 Each Message start with Target address after
                                                                 start bit condition                                  */
#define I2C_PRIVATE_WITH_ARB_RESTART          (0x20000000U) /*!< Restart between each I2C Private message then Stop
                                                                 request for last message.
                                                                 Each Message start with an arbitration header after
                                                                 start bit condition                                  */
#define I2C_PRIVATE_WITH_ARB_STOP             (0xA0000000U) /*!< Stop between each I2C Private message.
                                                                 Each Message start with an arbitration header after
                                                                 start bit condition                                  */
#define I2C_PRIVATE_WITHOUT_ARB_RESTART       (0x20000004U) /*!< Restart between each I2C message then Stop request
                                                                 for last message.
                                                                 Each Message start with Target address after start
                                                                 bit condition                                        */
#define I2C_PRIVATE_WITHOUT_ARB_STOP          (0xA0000004U) /*!< Stop between each I2C Private message.
                                                                 Each Message start with Target address after start
                                                                 bit condition                                        */
/**
  * @}
  */

/** @defgroup I3C_DYNAMIC_ADDRESS_OPTION_DEFINITION I3C DYNAMIC ADDRESS OPTION DEFINITION
  * @{
  */
#define I3C_RSTDAA_THEN_ENTDAA  (0x00000001U) /*!< Initiate a RSTDAA before a ENTDAA procedure */
#define I3C_ONLY_ENTDAA         (0x00000002U) /*!< Initiate a ENTDAA without RSTDAA            */
/**
  * @}
  */

/** @defgroup I3C_DYNAMIC_ADDRESS_VALID I3C DYNAMIC ADDRESS VALID
  * @{
  */
#define I3C_DAVALID_DISABLE  (0x00000000U) /*!< I3C dynamic address valid disable */
#define I3C_DAVALID_ENABLE   (I3C_CR0_DAV) /*!< I3C dynamic address valid enable, use in master mode. */
/**
  * @}
  */

/** @defgroup I3C_HOT_JOIN_CONTROL I3C HOT JOIN CONTROL
  * @{
  */
#define I3C_HOTJOINCTRL_DISABLE  (0x00000000U)    /*!< I3C hot join control disable */
#define I3C_HOTJOINCTRL_ENABLE   (I3C_CR1_HJCTRL) /*!< I3C hot join control enable, use in master mode. */
/**
  * @}
  */

/** @defgroup I2C_SLAVE_PRESENT I2C SLAVE PRESENT
  * @{
  */
#define I3C_I2C_PRESENT_DISABLE  (0x00000000U)      /*!< I2C present disable */
#define I3C_I2C_PRESENT_ENABLE   (I3C_CR1_I2CSPRES) /*!< I2C present enable, use in master mode. */
/**
  * @}
  */

/** @defgroup I3C_IBA_INCLUDE I3C IBA INCLUDE
  * @{
  */
#define I3C_IBAINC_DISABLE  (0x00000000U)    /*!< I3C IBA include disable */
#define I3C_IBAINC_ENABLE   (I3C_CR1_IBAINC) /*!< I3C IBA include enable, use in master mode. */
/**
  * @}
  */

/** @defgroup I3CS_ADAPT_MODE I3CS ADAPT MODE
  * @{
  */
#define I3C_ADAPT_DISABLE  (0x00000000U)   /*!< I3C slave adpat mode disable */
#define I3C_ADAPT_ENABLE   (I3C_CR1_ADAPT) /*!< I3C slave adpat mode enable, use in slave mode. */
/**
  * @}
  */

/** @defgroup I3C_ERROR_CODE_DEFINITION ERROR CODE DEFINITION
  * @{
  */
#define HAL_I3C_ERROR_NONE          (0x00000000U)                       /*!< No error                                 */
#define HAL_I3C_ERROR_FE            (I3C_CCCSR_FE)                      /*!< Frame error                              */
#define HAL_I3C_ERROR_ORE           (I3C_CCCSR_ORE)                     /*!< Over flow error                          */
#define HAL_I3C_ERROR_URE           (I3C_CCCSR_URE)                     /*!< Under flow error                         */
#define HAL_I3C_ERROR_PE            (I3C_CCCSR_PE)                      /*!< Protocol error                           */
#define HAL_I3C_ERROR_SBUSY         (I3C_CCCSR_SBUSY)                   /*!< Slave busy error                         */
#define HAL_I3C_ERROR_TES           (I3C_ISR_TES)                       /*!< Transfer error                           */
#define HAL_I3C_ERROR_DMA           (0x00010000U)                       /*!< DMA transfer error                       */
#define HAL_I3C_ERROR_TIMEOUT       (0x00020000U)                       /*!< Timeout error                            */
#define HAL_I3C_ERROR_DMA_PARAM     (0x00040000U)                       /*!< DMA Parameter Error                      */
#define HAL_I3C_ERROR_INVALID_PARAM (0x00080000U)                       /*!< Invalid Parameters error                 */
#define HAL_I3C_ERROR_SIZE          (0x00100000U)                       /*!< I3C size management error                */
#define HAL_I3C_ERROR_NOT_ALLOWED   (0x00200000U)                       /*!< I3C operation is not allowed             */
#define HAL_I3C_ERROR_DYNAMIC_ADDR  (0x00400000U)                       /*!< I3C dynamic address error                */
#define HAL_I3C_ERROR_RESPONSE      (0x00800000U)                       /*!< I3C Response error                       */

#define HAL_I3C_RESPONSE_ERROR_CRC   (0x10000000U)                      /*!< I3C Response crc error                   */
#define HAL_I3C_RESPONSE_ERROR_PE    (0x20000000U)                      /*!< I3C Response parity error                */
#define HAL_I3C_RESPONSE_ERROR_FE    (0x30000000U)                      /*!< I3C Response frame error                 */
#define HAL_I3C_RESPONSE_ERROR_BNACK (0x40000000U)                      /*!< I3C Response broadcast NACK error        */
#define HAL_I3C_RESPONSE_ERROR_ANACK (0x50000000U)                      /*!< I3C Response ENTDAA address error        */
#define HAL_I3C_RESPONSE_ERROR_OURE  (0x60000000U)                      /*!< I3C Response over_run/down_run error     */
#define HAL_I3C_RESPONSE_ERROR_WNACK (0x90000000U)                      /*!< I3C Response I2C slave write NACK error  */
#define HAL_I3C_RESPONSE_ERROR_CSTOP (0xA0000000U)                      /*!< I3C Response Control Stop error          */
#define HAL_I3C_RESPONSE_ERROR_PEC   (0xC0000000U)                      /*!< I3C Response PECerror                    */

/**
  * @}
  */

/** @defgroup I3C_DIRECTION DIRECTION
  * @{
  */
#define HAL_I3C_DIRECTION_WRITE     0x00000000U       /*!< Write transfer          */
#define HAL_I3C_DIRECTION_READ      I3C_CMDR_RNW      /*!< Read transfer           */
/**
  * @}
  */

/** @defgroup I3C_COMMON_INTERRUPT I3C COMMON INTERRUPT
  * @{
  */
#define HAL_I3C_IT_TXFNFIE      (I3C_SER_TXTSEN  | (I3C_IER_TXTSIGIE)  << 16) /*!< I3C Tx FIFO not full interrupt enable        */
#define HAL_I3C_IT_RXFNEIE      (I3C_SER_RXTSEN  | (I3C_IER_RXTSIGIE)  << 16) /*!< I3C Rx FIFO not empty interrupt enable       */
#define HAL_I3C_IT_IBIIE        (I3C_SER_IBITSEN | (I3C_IER_IBITSIGIE) << 16) /*!< I3CM IBI interrupt enable                    */
#define HAL_I3C_IT_CMDIE        (I3C_SER_CQRSEN  | (I3C_IER_CQRSIGIE)  << 16) /*!< I3C command queue ready interrupt enable     */
#define HAL_I3C_IT_RSPIE        (I3C_SER_RQRSEN  | (I3C_IER_RQRSIGIE)  << 16) /*!< I3C response queue ready interrupt enable    */
#define HAL_I3C_IT_TRANABORTIE  (I3C_SER_TASEN   | (I3C_IER_TASIGIE)   << 16) /*!< I3CM Transfer abort interrupt enable         */
#define HAL_I3C_IT_CCCUPDIE     (I3C_SER_CUSEN   | (I3C_IER_CUSIGIE)   << 16) /*!< I3CS CCC update interrupt enable             */
#define HAL_I3C_IT_DAAIE        (I3C_SER_DAASEN  | (I3C_IER_DAASIGIE)  << 16) /*!< I3CS Dynamic address assgin interrupt enable */
#define HAL_I3C_IT_TEIE         (I3C_SER_TESEN   | (I3C_IER_TESIGIE)   << 16) /*!< I3C Error interrupt enable                   */
#define HAL_I3C_IT_RRRIE        (I3C_SER_RRRSEN  | (I3C_IER_RRRSIGIE)  << 16) /*!< I3CS Read Response Rx interrupt enable       */
#define HAL_I3C_IT_BRDIE        (I3C_SER_BRDSEN  | (I3C_IER_BRDSIGIE)  << 16) /*!< I3CM Bus reset done interrupt enable         */

#define HAL_I3C_ALL_COMMON_ITS  (uint32_t)(HAL_I3C_IT_TXFNFIE | HAL_I3C_IT_RXFNEIE | HAL_I3C_IT_ERRIE)
/**
  * @}
  */

/** @defgroup I3C_FLAGS I3C FLAGS
  * @{
  */
#define HAL_I3C_FLAG_TXFNFF     I3C_ISR_TXTS         /*!< I3C Tx FIFO empty status flag        */
#define HAL_I3C_FLAG_RXFNEF     I3C_ISR_RXTS         /*!< I3C Rx FIFO not full status flag     */
#define HAL_I3C_FLAG_IBIF       I3C_ISR_IBITS        /*!< I3CM IBI FIFO threshold status flag  */
#define HAL_I3C_FLAG_CMDF       I3C_ISR_CQRS         /*!< I3C Command queue ready ststus flag  */
#define HAL_I3C_FLAG_RSPF       I3C_ISR_RQRS         /*!< I3C Response queue ready status flag */
#define HAL_I3C_FLAG_TRANABORTF I3C_ISR_TAS          /*!< I3CM Transfer abort status flag      */
#define HAL_I3C_FLAG_CCCUPDF    I3C_ISR_CUS          /*!< I3CS CCC updated status flag         */
#define HAL_I3C_FLAG_DAASF      I3C_ISR_DAAS         /*!< I3CS Dynamic address assgin flag     */
#define HAL_I3C_FLAG_TESF       I3C_ISR_TES          /*!< I3C Transfer error status flag       */
#define HAL_I3C_FLAG_RRRSF      I3C_ISR_RRRS         /*!< I3CS Read response Rx status flag    */
#define HAL_I3C_FLAG_BRDSF      I3C_ISR_BRDS         /*!< I3CM Bus reset done status flag      */
  
/**
  * @}
  */

/** @defgroup I3C_BCR_IN_PAYLOAD I3C BCR IN PAYLOAD
  * @{
  */
#define HAL_I3C_BCR_IN_PAYLOAD_SHIFT             48                  /*!< BCR field in target payload */
/**
  * @}
  */

/** @defgroup I3C_PATTERN_CONFIGURATION I3C PATTERN CONFIGURATION
  * @{
  */
#define HAL_I3C_TARGET_RESET_PATTERN             0x00000001U        /*!< Target reset pattern */
#define HAL_I3C_HDR_EXIT_PATTERN                 0x00000002U        /*!< HDR exit pattern */
/**
  * @}
  */

/** @defgroup I3C_FIFO_RESET I3C FIFO RESET
  * @{
  */
#define HAL_I3C_TXFIFO_RST             I3C_RSTR_TXFRST        /*!< I3C TX FIFO reset        */
#define HAL_I3C_RXFIFO_RST             I3C_RSTR_RXFRST        /*!< I3C RX Target reset      */
#define HAL_I3C_RSPQUEUE_RST           I3C_RSTR_RQRST         /*!< I3C Respnose queue reset */
#define HAL_I3C_CMDQUEUE_RST           I3C_RSTR_CQRST         /*!< I3C Command queue reset  */
#define HAL_I3C_IBIQUEUE_RST           I3C_RSTR_IBIQRST       /*!< I3CM IBI queue reset     */
#define HAL_I3C_SOFT_RST               I3C_RSTR_SOFTRST       /*!< I3C Soft reset           */
#define HAL_I3C_BUS_RST                I3C_RSTR_BRST          /*!< I3CM Bus reset           */
/**
  * @}
  */

/** @defgroup I3C_SOFT_BUS_RESET I3C SOFT AND BUS RESET
  * @{
  */
#define HAL_I3C_SOFT_RST               I3C_RSTR_SOFTRST       /*!< I3C Soft reset           */
#define HAL_I3C_BUS_RST                I3C_RSTR_BRST          /*!< I3CM Bus reset           */
/**
  * @}
  */

/**
  * @}
  */

/* Exported macros ---------------------------------------------------------------------------------------------------*/
/** @defgroup I3C_Exported_Macros I3C Exported Macros
  * @{
  */

/** @brief Reset I3C handle state.
  * @param  __HANDLE__ specifies the I3C Handle.
  * @retval None
  */
  
#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1)
#define __HAL_I3C_RESET_HANDLE_STATE(__HANDLE__)                do{                                             \
                                                                    (__HANDLE__)->State = HAL_I3C_STATE_RESET;  \
                                                                    (__HANDLE__)->MspInitCallback = NULL;       \
                                                                    (__HANDLE__)->MspDeInitCallback = NULL;     \
                                                                  } while(0)
#else
#define __HAL_I3C_RESET_HANDLE_STATE(__HANDLE__)                ((__HANDLE__)->State = HAL_I3C_STATE_RESET)
#endif /* USE_HAL_I3C_REGISTER_CALLBACKS */

/** @brief  Flush the I3C Data and Queue registers.
  * @param  __HANDLE__ specifies the I3C Handle.
  * @param  __RESET__ specifies the interrupt source to enable.
  *         This parameter can be one value or a combination of the following group's values:
  *            @arg @ref I3C_FIFO_RESET
  *            @arg @ref I3C_SOFT_BUS_RESET
  * @retval None
  */
#define __HAL_I3C_FLUSH_DRREGISTER(__HANDLE__, __INTERRUPT__)   \
  do{           \
    SET_BIT((__HANDLE__)->Instance->SER, (__INTERRUPT__ & 0xFFFF)); \
    SET_BIT((__HANDLE__)->Instance->IER, ((__INTERRUPT__ >> 16) & 0xFFFF)); \
  }while(0U)
  
/** @brief  Resume the I3C.
  * @param  __HANDLE__ specifies the I3C Handle.
  * @retval None
  */
#define __HAL_I3C_RESUME(__HANDLE__)   ((__HANDLE__)->Instance->CR1 |= I3C_CR1_RE)

/** @brief  Enable Target request hot-join .
  * @param  __HANDLE__ specifies the I3C Handle.
  * @retval None
  */
#define __HAL_I3C_HJ_ENABLE(__HANDLE__)   ((__HANDLE__)->Instance->ESR |= I3C_ESR_HJEN)

/** @brief  Disable Target request hot-join .
  * @param  __HANDLE__ specifies the I3C Handle.
  * @retval None
  */
#define __HAL_I3C_HJ_DISABLE(__HANDLE__)   ((__HANDLE__)->Instance->ESR &= (~(I3C_ESR_HJEN)))

/** @brief  Enable the specified I3C interrupt.
  * @param  __HANDLE__ specifies the I3C Handle.
  * @param  __INTERRUPT__ specifies the interrupt source to enable.
  *         This parameter can be one value or a combination of the following group's values:
  *            @arg @ref I3C_TARGET_INTERRUPT
  *            @arg @ref I3C_COMMON_INTERRUPT
  * @retval None
  */
#define __HAL_I3C_ENABLE_IT(__HANDLE__, __INTERRUPT1__, __INTERRUPT2__) \
  do{                                                                   \
    (__HANDLE__)->Instance->IER |= (__INTERRUPT1__)                     \
    (__HANDLE__)->Instance->SER |= (__INTERRUPT2__)                     \
  } while(0)

/** @brief  Enable the specified I3C IBI control register.
  * @param  __HANDLE__ specifies the I3C Handle.
  * @param  __FLAG__ specifies the interrupt source to enable.
  * @retval None
  */
#define __HAL_I3C_ENABLE_IBI(__HANDLE__, __FLAG__)  (((__HANDLE__)->Instance->IBICR0) |= (__FLAG__))

/** @brief  Disable the specified I3C IBI control register.
  * @param  __HANDLE__ specifies the I3C Handle.
  * @param  __FLAG__ specifies the interrupt source to enable.
  * @retval None
  */
#define __HAL_I3C_DISABLE_IBI(__HANDLE__, __FLAG__)  (((__HANDLE__)->Instance->IBICR0) &= (~(__FLAG__)))

/** @brief  Disable the specified I3C interrupt.
  * @param  __HANDLE__ specifies the I3C Handle.
  * @param  __INTERRUPT__ specifies the interrupt source to disable.
  *         This parameter can be one value or a combination of the following group's values:
  *            @arg @ref I3C_TARGET_INTERRUPT
  *            @arg @ref I3C_COMMON_INTERRUPT
  * @retval None
  */
//#define __HAL_I3C_DISABLE_IT(__HANDLE__, __INTERRUPT__)  ((__HANDLE__)->Instance->IER &= (~(__INTERRUPT__)))
#define __HAL_I3C_DISABLE_IT(__HANDLE__, __INTERRUPT1__, __INTERRUPT2__) \
  do{                                                                    \
    (__HANDLE__)->Instance->IER &= (~(__INTERRUPT1__))                   \
    (__HANDLE__)->Instance->SER &= (~(__INTERRUPT2__))                   \
  } while(0)

/** @brief  Check whether the specified I3C flag is set or not.
  * @param  __HANDLE__ specifies the I3C Handle.
  * @param  __FLAG__ specifies the flag to check.
  *         This parameter can be one value of the group @arg @ref I3C_FLAGS values.
  * @retval The new state of __FLAG__ (SET or RESET).
  */
#define __HAL_I3C_GET_FLAG(__HANDLE__, __FLAG__) (((((__HANDLE__)->Instance->EVR) &\
                                                    (__FLAG__)) == (__FLAG__)) ? SET : RESET)

/** @brief  Check whether the specified I3CS enable flag is set or not.
  * @param  __HANDLE__ specifies the I3C Handle.
  * @retval The new state of __FLAG__ (SET or RESET).
  */
#define __HAL_I3C_GET_EN(__HANDLE__) (((((__HANDLE__)->Instance->CR1) & I3C_CR1_EN) == (I3C_CR1_EN)) ? SET : RESET)

/** @brief  Get Bus Characterics in payload (64bits) receive during ENTDAA procedure.
  * @param  __PAYLOAD__ specifies the Bus Characteristics capabilities retrieve during ENTDAA procedure.
  *         This parameter must be a number between Min_Data=0x00(uint64_t) and Max_Data=0xFFFFFFFFFFFFFFFFFF.
  * @retval The value of BCR Return value between Min_Data=0x00 and Max_Data=0xFF.
  */
#define __HAL_I3C_GET_BCR(__PAYLOAD__) (((uint32_t)((uint64_t)(__PAYLOAD__) >> HAL_I3C_BCR_IN_PAYLOAD_SHIFT)) & \
                                        I3C_CCR_BCR)

/** @brief  Check IBI request capabilities.
  * @param  __BCR__ specifies the Bus Characteristics capabilities retrieve during ENTDAA procedure.
  *         This parameter must be a number between Min_Data=0x00 and Max_Data=0xFF.
  * @retval The state of IBI request capabilities (ENABLE or DISABLE).
  */
#define __HAL_I3C_GET_IBI_CAPABLE(__BCR__) (((((__BCR__) & I3C_CCR_IBIRCAP_Msk) >> I3C_CCR_IBIRCAP_Pos) == 1U) \
                                            ? ENABLE : DISABLE)

/** @brief  Check IBI additional data byte capabilities.
  * @param  __BCR__ specifies the Bus Characteristics capabilities retrieve during ENTDAA procedure.
  *         This parameter must be a number between Min_Data=0x00 and Max_Data=0xFF.
  * @retval The state of IBI additional data byte capabilities (ENABLE or DISABLE).
  */
#define __HAL_I3C_GET_IBI_PAYLOAD(__BCR__) (((((__BCR__) & I3C_CCR_IBIPLD_Msk) >> I3C_CCR_IBIPLD_Pos) == 1U) \
                                            ? ENABLE : DISABLE)

/** @brief  Check Controller role request capabilities.
  * @param  __BCR__ specifies the Bus Characteristics capabilities retrieve during ENTDAA procedure.
  *         This parameter must be a number between Min_Data=0x00 and Max_Data=0xFF.
  * @retval The state of Controller role request capabilities (ENABLE or DISABLE).
  */
#define __HAL_I3C_GET_CR_CAPABLE(__BCR__) (((((__BCR__) & I3C_CCR_DROLE_Msk) >> I3C_CCR_DROLE_Pos) == 1U) \
                                           ? ENABLE : DISABLE)

/**
  * @}
  */

/* Exported functions ------------------------------------------------------------------------------------------------*/
/** @addtogroup I3C_Exported_Functions
  * @{
  */

/** @addtogroup I3C_Exported_Functions_Group1 Initialization and de-initialization functions.
  * @{
  */
HAL_StatusTypeDef HAL_I3C_Init(I3C_HandleTypeDef *hi3c);
HAL_StatusTypeDef HAL_I3C_DeInit(I3C_HandleTypeDef *hi3c);
void HAL_I3C_MspInit(I3C_HandleTypeDef *hi3c);
void HAL_I3C_MspDeInit(I3C_HandleTypeDef *hi3c);
/**
  * @}
  */

HAL_StatusTypeDef HAL_I3C_TransmitArgument(I3C_HandleTypeDef  *hi3c,
                                           I3C_XferArgTypeDef *pXferData);

HAL_StatusTypeDef HAL_I3C_ShortDataArgument(I3C_HandleTypeDef       *hi3c,
                                           I3C_ShortDataArguTypeDef *pXferData);

HAL_StatusTypeDef HAL_I3C_TransmitCommand(I3C_HandleTypeDef *hi3c,
                                           I3C_XferCmdTypeDef *pXferData);

/** @addtogroup I3C_Exported_Functions_Group2 Interrupt and callback functions.
  * @{
  */
#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1U)
HAL_StatusTypeDef HAL_I3C_RegisterCallback(I3C_HandleTypeDef *hi3c,
                                           HAL_I3C_CallbackIDTypeDef callbackID,
                                           pI3C_CallbackTypeDef pCallback);
HAL_StatusTypeDef HAL_I3C_RegisterNotifyCallback(I3C_HandleTypeDef *hi3c,
                                                 pI3C_NotifyCallbackTypeDef pNotifyCallback);
HAL_StatusTypeDef HAL_I3C_RegisterTgtReqDynamicAddrCallback(I3C_HandleTypeDef *hi3c,
                                                            pI3C_TgtReqDynamicAddrCallbackTypeDef pTgtReqAddrCallback);
HAL_StatusTypeDef HAL_I3C_RegisterTgtHotJoinCallback(I3C_HandleTypeDef *hi3c,
                                                     pI3C_TgtHotJoinCallbackTypeDef pTgtHotJoinCallback);
HAL_StatusTypeDef HAL_I3C_UnRegisterCallback(I3C_HandleTypeDef *hi3c, HAL_I3C_CallbackIDTypeDef callbackID);
#endif /* USE_HAL_I3C_REGISTER_CALLBACKS == 1U */

HAL_StatusTypeDef HAL_I3C_ActivateNotification(I3C_HandleTypeDef *hi3c, I3C_XferTypeDef *pXferData,
                                               uint32_t interruptMask);
HAL_StatusTypeDef HAL_I3C_DeactivateNotification(I3C_HandleTypeDef *hi3c, uint32_t interruptMask);
void HAL_I3C_CtrlTxCpltCallback(I3C_HandleTypeDef *hi3c);
void HAL_I3C_CtrlRxCpltCallback(I3C_HandleTypeDef *hi3c);
void HAL_I3C_CtrlDAACpltCallback(I3C_HandleTypeDef *hi3c);
void HAL_I3C_TgtReqDynamicAddrCallback(I3C_HandleTypeDef *hi3c, uint64_t targetPayload);
void HAL_I3C_TgtDynamicAddrCallback(void);
void HAL_I3C_TgtTxCpltCallback(I3C_HandleTypeDef *hi3c);
void HAL_I3C_TgtRxCpltCallback(I3C_HandleTypeDef *hi3c);
void HAL_I3C_TgtHotJoinCallback(I3C_HandleTypeDef *hi3c, uint8_t dynamicAddress);
void HAL_I3C_NotifyCallback(I3C_HandleTypeDef *hi3c, uint32_t eventId);
void HAL_I3C_AbortCpltCallback(I3C_HandleTypeDef *hi3c);
void HAL_I3C_ErrorCallback(I3C_HandleTypeDef *hi3c);
void HAL_I3C_TgtIBIReqCpltCallback(I3C_HandleTypeDef *hi3c);
void HAL_I3C_CtrlIBIReqCpltCallback(I3C_HandleTypeDef *hi3c);
void HAL_I3C_ER_IRQHandler(I3C_HandleTypeDef *hi3c);
void HAL_I3C_EV_IRQHandler(I3C_HandleTypeDef *hi3c);

void I3C_EV_IRQHandler(struct __I3C_HandleTypeDef *hi3c);
void I3C_Event_IRQHandler(struct __I3C_HandleTypeDef *hi3c);
void I3CM_Event_IRQHandler(struct __I3C_HandleTypeDef *hi3c);
void I3CS_Event_IRQHandler(struct __I3C_HandleTypeDef *hi3c);
void I3C_GetErrorSources(struct __I3C_HandleTypeDef *hi3c);
HAL_StatusTypeDef HAL_I3C_Start_Timing_for_Tgt(I3C_HandleTypeDef  *hi3c, uint32_t timeout);

/**
  * @}
  */

/** @addtogroup I3C_Exported_Functions_Group3 Configuration functions.
  * @{
  */
HAL_StatusTypeDef HAL_I3C_Ctrl_BusCharacteristicConfig(I3C_HandleTypeDef *hi3c,
                                                       const LL_I3C_CtrlBusConfTypeDef *pConfig);
HAL_StatusTypeDef HAL_I3C_Tgt_BusCharacteristicConfig(I3C_HandleTypeDef *hi3c,
                                                      const LL_I3C_TgtBusConfTypeDef *pConfig);
HAL_StatusTypeDef HAL_I3C_SetConfigFifo(I3C_HandleTypeDef *hi3c, const I3C_FifoConfTypeDef *pConfig);
HAL_StatusTypeDef HAL_I3C_Ctrl_Config(I3C_HandleTypeDef *hi3c, const I3C_CtrlConfTypeDef *pConfig);
HAL_StatusTypeDef HAL_I3C_Tgt_Config(I3C_HandleTypeDef *hi3c, const I3C_TgtConfTypeDef *pConfig);
HAL_StatusTypeDef HAL_I3C_Ctrl_ConfigBusDevices(I3C_HandleTypeDef           *hi3c,
                                                const I3C_DeviceConfTypeDef *pDesc,
                                                uint8_t                      nbDevice);
HAL_StatusTypeDef HAL_I3C_AddresAssginCommand(I3C_HandleTypeDef *hi3c, I3C_AddrAssiCmdTypeDef *pXferData);
HAL_StatusTypeDef HAL_I3C_Ctrl_SetConfigResetPattern(I3C_HandleTypeDef *hi3c, uint32_t resetPattern);
HAL_StatusTypeDef HAL_I3C_Ctrl_GetConfigResetPattern(I3C_HandleTypeDef *hi3c, uint32_t *pResetPattern);
/**
  * @}
  */

/** @addtogroup I3C_Exported_Functions_Group4 FIFO Management functions.
  * @{
  */
HAL_StatusTypeDef HAL_I3C_FlushAllFifo(I3C_HandleTypeDef *hi3c);
HAL_StatusTypeDef HAL_I3C_FlushTxFifo(I3C_HandleTypeDef *hi3c);
HAL_StatusTypeDef HAL_I3C_FlushRxFifo(I3C_HandleTypeDef *hi3c);
HAL_StatusTypeDef HAL_I3C_FlushControlFifo(I3C_HandleTypeDef *hi3c);
HAL_StatusTypeDef HAL_I3C_FlushStatusFifo(I3C_HandleTypeDef *hi3c);
HAL_StatusTypeDef HAL_I3C_ClearConfigFifo(I3C_HandleTypeDef *hi3c);
HAL_StatusTypeDef HAL_I3C_GetConfigFifo(I3C_HandleTypeDef *hi3c, I3C_FifoConfTypeDef *pConfig);
/**
  * @}
  */

/** @addtogroup I3C_Exported_Functions_Group5 Controller operational functions.
  * @{
  */
/* Controller private write APIs */
HAL_StatusTypeDef HAL_I3C_Ctrl_Transmit(I3C_HandleTypeDef *hi3c, I3C_XferTypeDef *pXferData, uint32_t timeout);
HAL_StatusTypeDef HAL_I3C_Ctrl_Transmit_IT(I3C_HandleTypeDef *hi3c, I3C_XferTypeDef *pXferData);
HAL_StatusTypeDef HAL_I3C_Ctrl_Transmit_DMA(I3C_HandleTypeDef *hi3c, I3C_XferTypeDef *pXferData);

/* Controller private read APIs */
HAL_StatusTypeDef HAL_I3C_Ctrl_Receive(I3C_HandleTypeDef   *hi3c, I3C_XferTypeDef *pXferData, uint32_t timeout);
HAL_StatusTypeDef HAL_I3C_Ctrl_Receive_IT(I3C_HandleTypeDef *hi3c, I3C_XferTypeDef *pXferData);
HAL_StatusTypeDef HAL_I3C_Ctrl_Receive_DMA(I3C_HandleTypeDef *hi3c, I3C_XferTypeDef *pXferData);

/* Controller assign dynamic address APIs */
HAL_StatusTypeDef HAL_I3C_Ctrl_DynAddrAssign_IT(I3C_HandleTypeDef *hi3c, uint32_t dynOption);
HAL_StatusTypeDef HAL_I3C_Ctrl_DynAddrAssign(I3C_HandleTypeDef *hi3c, uint32_t dynOption, uint32_t timeout);

HAL_StatusTypeDef HAL_I3C_Ctrl_Handler_HotJoin(I3C_HandleTypeDef *hi3c, uint32_t timeout);
HAL_StatusTypeDef HAL_I3C_Ctrl_Handler_HotJoin_IT(I3C_HandleTypeDef *hi3c);

HAL_StatusTypeDef HAL_I3C_Ctrl_IBIReq(I3C_HandleTypeDef *hi3c, I3C_IBIStsTypeDef *ibiinfo, uint32_t timeout);
HAL_StatusTypeDef HAL_I3C_Ctrl_IBIReq_IT(I3C_HandleTypeDef *hi3c);
/**
  * @}
  */

/** @addtogroup I3C_Exported_Functions_Group6 Target operational functions.
  * @{
  */
HAL_StatusTypeDef HAL_I3C_Tgt_Transmit(I3C_HandleTypeDef *hi3c, I3C_XferTypeDef *pXferData, uint32_t timeout);
HAL_StatusTypeDef HAL_I3C_Tgt_Transmit_IT(I3C_HandleTypeDef *hi3c, I3C_XferTypeDef *pXferData);
HAL_StatusTypeDef HAL_I3C_Tgt_Transmit_DMA(I3C_HandleTypeDef *hi3c, I3C_XferTypeDef *pXferData);
HAL_StatusTypeDef HAL_I3C_Tgt_Receive(I3C_HandleTypeDef *hi3c, I3C_XferTypeDef *pXferData, uint32_t timeout);
HAL_StatusTypeDef HAL_I3C_Tgt_Receive_IT(I3C_HandleTypeDef *hi3c, I3C_XferTypeDef *pXferData);
HAL_StatusTypeDef HAL_I3C_Tgt_Receive_DMA(I3C_HandleTypeDef *hi3c, I3C_XferTypeDef *pXferData);
HAL_StatusTypeDef HAL_I3C_Tgt_HotJoinReq(I3C_HandleTypeDef *hi3c, uint8_t *pAddress, uint32_t timeout);
HAL_StatusTypeDef HAL_I3C_Tgt_HotJoinReq_IT(I3C_HandleTypeDef *hi3c);
HAL_StatusTypeDef HAL_I3C_Tgt_IBIReq(I3C_HandleTypeDef *hi3c, uint32_t timeout);
HAL_StatusTypeDef HAL_I3C_Tgt_IBIReq_IT(I3C_HandleTypeDef *hi3c);
/**
  * @}
  */

/** @addtogroup I3C_Exported_Functions_Group7 Generic and Common functions.
  * @{
  */
HAL_StatusTypeDef    HAL_I3C_Abort_IT(I3C_HandleTypeDef *hi3c);
HAL_I3C_StateTypeDef HAL_I3C_GetState(const I3C_HandleTypeDef *hi3c);
HAL_I3C_ModeTypeDef  HAL_I3C_GetMode(const I3C_HandleTypeDef *hi3c);
HAL_StatusTypeDef    HAL_I3C_GetCCCInfo(I3C_HandleTypeDef *hi3c, uint32_t notifyId, I3C_CCCInfoTypeDef *pCCCInfo);
HAL_StatusTypeDef    HAL_I3C_Get_ENTDAA_Payload_Info(I3C_HandleTypeDef *hi3c, uint64_t ENTDAA_payload, I3C_ENTDAAPayloadTypeDef *pENTDAA_payload);
uint32_t HAL_I3C_GetError(const I3C_HandleTypeDef *hi3c);
/**
  * @}
  */

/**
  * @}
  */

/* Private constants -------------------------------------------------------------------------------------------------*/
/** @defgroup I3C_Private_Constants I3C Private Constants
  * @{
  */

/**
  * @}
  */

/* Private macros ----------------------------------------------------------------------------------------------------*/
/** @defgroup I3C_Private_Macro I3C Private Macros
  * @{
  */
#define IS_I3C_MODE(__MODE__) (((__MODE__) == HAL_I3C_MODE_NONE)       || \
                               ((__MODE__) == HAL_I3C_MODE_CONTROLLER) || \
                               ((__MODE__) == HAL_I3C_MODE_TARGET))

#define IS_I3C_INTERRUPTMASK(__MODE__, __ITMASK__) (((__MODE__) == HAL_I3C_MODE_CONTROLLER)             ? \
                                                    ((((__ITMASK__) & HAL_I3C_ALL_CTRL_ITS) != 0x0U)   || \
                                                     (((__ITMASK__) & HAL_I3C_ALL_COMMON_ITS) != 0x0U)) : \
                                                    ((((__ITMASK__) & HAL_I3C_ALL_TGT_ITS) != 0x0U)    || \
                                                     (((__ITMASK__) & HAL_I3C_ALL_COMMON_ITS) != 0x0U)))

#define IS_I3C_ENTDAA_OPTION(__OPTION__) (((__OPTION__) == I3C_RSTDAA_THEN_ENTDAA) || \
                                          ((__OPTION__) == I3C_ONLY_ENTDAA))

#define IS_I3C_DEVICE_VALUE(__VALUE__) (((__VALUE__) >= 1U) && ((__VALUE__) <= 4U))

#define IS_I3C_DYNAMICADDRESS_VALUE(__VALUE__) ((__VALUE__) <= 0x7FU)

#define IS_I3C_FUNCTIONALSTATE_VALUE(__VALUE__) (((__VALUE__) == DISABLE) || \
                                                 ((__VALUE__) == ENABLE))

#define IS_I3C_TSCOTIME_VALUE(__VALUE__) (((__VALUE__) == HAL_I3C_TURNAROUND_TIME_TSCO_LESS_12NS) || \
                                          ((__VALUE__) == HAL_I3C_TURNAROUND_TIME_TSCO_GREATER_12NS))

#define IS_I3C_MIPIIDENTIFIER_VALUE(__VALUE__) ((__VALUE__) <= 0x0FU)

#define IS_I3C_MAXREADTURNARROUND_VALUE(__VALUE__) ((__VALUE__) <= 0xFFU)

#define I3C_CHECK_IT_SOURCE(__IER__, __IT__)  ((((__IER__) & (__IT__)) == (__IT__)) ? SET : RESET)

#define I3C_CHECK_FLAG(__ISR__, __FLAG__) ((((__ISR__) & (__FLAG__)) == (__FLAG__)) ? SET : RESET)

#define IS_I3C_DMASOURCEBYTE_VALUE(__VALUE__) ((__VALUE__) == DMA_SRC_DATAWIDTH_BYTE)

#define IS_I3C_DMASOURCEWORD_VALUE(__VALUE__) ((__VALUE__) == DMA_SRC_DATAWIDTH_WORD)

#define IS_I3C_DMADESTINATIONBYTE_VALUE(__VALUE__) ((__VALUE__) == DMA_DEST_DATAWIDTH_BYTE)

#define IS_I3C_DMADESTINATIONWORD_VALUE(__VALUE__) ((__VALUE__) == DMA_DEST_DATAWIDTH_WORD)

#define I3C_GET_DMA_REMAIN_DATA(__HANDLE__) (__HAL_DMA_GET_COUNTER(__HANDLE__) + HAL_DMAEx_GetFifoLevel(__HANDLE__))
#define IS_I3C_RESET_PATTERN(__RSTPTRN__) (((__RSTPTRN__) == HAL_I3C_RESET_PATTERN_ENABLE)   || \
                                           ((__RSTPTRN__) == HAL_I3C_RESET_PATTERN_DISABLE))
/**
  * @}
  */

/* Private functions -------------------------------------------------------------------------------------------------*/
/** @defgroup I3C_Private_Functions I3C Private Functions
  * @{
  */
/* Private functions are defined in stm32h5xx_hal_i3c.c file */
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

#endif /* PY32H859_HAL_I3C_H */
