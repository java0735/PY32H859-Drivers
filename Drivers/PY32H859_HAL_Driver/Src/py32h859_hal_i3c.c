/**
  **********************************************************************************************************************
  * @file    py32h859_hal_i3c.c
  * @author  MCD Application Team
  * @brief   I3C HAL module driver.
  *          This file provides firmware functions to manage the following
  *          functionalities of the Improvement Inter Integrated Circuit (I3C) peripheral:
  *           + Initialization and de-initialization functions
  *           + IO operation functions
  *           + Peripheral State and Errors functions
  *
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
  @verbatim
  ======================================================================================================================
                                           ##### How to use this driver #####
  ======================================================================================================================
    [..]
    The I3C HAL driver can be used as follows:

    (#) Declare a I3C_HandleTypeDef handle structure, for example:
        I3C_HandleTypeDef  hi3c;

    (#) Declare a I3C_XferTypeDef transfer descriptor structure, for example:
        I3C_XferTypeDef  ContextBuffers;

    (#)Initialize the I3C low level resources by implementing the HAL_I3C_MspInit() API:
        (##) Enable the I3Cx interface clock
        (##) I3C pins configuration
            (+++) Enable the clock for the I3C GPIOs
            (+++) Configure I3C pins as alternate function push-pull with no-pull
        (##) NVIC configuration if you need to use interrupt process
            (+++) Configure the I3Cx interrupt priority
            (+++) Enable the NVIC I3C IRQ Channel
        (##) DMA Configuration if you need to use DMA process
            (+++) Declare a DMA_HandleTypeDef handle structure for
                  the Command Common Code (CCC) management channel
            (+++) Declare a DMA_HandleTypeDef handle structure for
                  the transmit channel
            (+++) Declare a DMA_HandleTypeDef handle structure for
                  the receive channel
            (+++) Declare a DMA_HandleTypeDef handle structure for
                  the status channel
            (+++) Enable the DMAx interface clock
            (+++) Configure the DMA handle parameters
            (+++) Configure the DMA Tx channel
            (+++) Configure the DMA Rx channel
            (+++) Configure the DMA Status channel
            (+++) Associate the initialized DMA handle to the hi3c Tx, Rx or Status handle as necessary
            (+++) Configure the priority and enable the NVIC for the transfer complete interrupt on
                  the Tx, Rx or Status instance

    (#) Configure the HAL I3C Communication Mode as Controller or Target in the hi3c Init structure.

    (#) Configure the Controller Communication Bus characterics for Controller mode.
        This mean, configure the parameters SDAHoldTime, WaitTime, SCLPPLowDuration,
        SCLI3CHighDuration, SCLODLowDuration, SCLI2CHighDuration, BusFreeDuration,
        BusIdleDuration in the LL_I3C_CtrlBusConfTypeDef structure through h3c Init structure.

    (#) Configure the Target Communication Bus characterics for Target mode.
        This mean, configure the parameter BusAvailableDuration in the LL_I3C_TgtBusConfTypeDef structure
        through h3c Init structure.

        All these parameters for Controller or Target can be configured directly in user code or
        by using CubeMx generation.
        To help the computation of the different parameters, the recommendation is to use CubeMx.

        Those parameters can be modified after the hi3c initialization by using
        HAL_I3C_Ctrl_BusCharacteristicConfig() for controller and
        HAL_I3C_Tgt_BusCharacteristicConfig() for target.

    (#) Initialize the I3C registers by calling the HAL_I3C_Init(), configures also the low level Hardware
        (GPIO, CLOCK, NVIC...etc) by calling the customized HAL_I3C_MspInit(&hi3c) API.

    (#) Configure the different FIFO parameters in I3C_FifoConfTypeDef structure as RxFifoThreshold, TxFifoThreshold
        for Controller or Target mode.
        And enable/disable the Control or Status FIFO only for Controller Mode.
        Use HAL_I3C_SetConfigFifo() function to finalize the configuration, and HAL_I3C_GetConfigFifo() to retrieve
        FIFO configuration.
        Possibility to clear the FIFO configuration by using HAL_I3C_ClearConfigFifo() which reset the configuration
        FIFO to their default hardware value

    (#) Configure the different additional Controller configuration in I3C_CtrlConfTypeDef structure as DynamicAddr,
        StallTime, HotJoinAllowed, ACKStallState, CCCStallState, TxStallState, RxStallState, HighKeeperSDA.
        Use HAL_I3C_Ctrl_Config() function to finalize the Controller configuration.

    (#) Configure the different additional Target configuration in I3C_TgtConfTypeDef structure as Identifier,
        MIPIIdentifier, HotJoinRequest, IBIRequest, IBIPayload, IBIPayloadSize, MaxReadDataSize,
        MaxWriteDataSize, CtrlCapability, GroupAddrCapability, DataTurnAroundDuration, MaxReadTurnAround,
        MaxDataSpeed, MaxSpeedLimitation, HandOffActivityState, HandOffDelay, PendingReadMDB.
        Use HAL_I3C_Tgt_Config() function to finalize the Target configuration.

    (#) Before initiate any IO operation, the application must launch an assignment of the different
        Target dynamic address by using HAL_I3C_Ctrl_DynAddrAssign() in polling mode or
        HAL_I3C_Ctrl_DynAddrAssign_IT() in interrupt mode.
        This procedure is named Enter Dynamic Address Assignment (ENTDAA CCC command).
        For the initiation of ENTDAA procedure from the controller, each target connected and powered on the I3C bus
        must repond to this particular Command Common Code by sending its proper Payload (a amount of 48bits which
        contain the target characteristics)
        Each time a target responds to ENTDAA sequence, the application is informed through
        HAL_I3C_TgtReqDynamicAddrCallback() of the reception of the target paylaod.
        And then application must send a associated dynamic address through HAL_I3C_Ctrl_SetDynAddr().
        This procedure in loop automatically in hardware side until a target respond to repeated ENTDAA sequence.
        The application is informed of the end of the procedure at reception of HAL_I3C_CtrlDAACpltCallback().
        Then application can easily retrieve ENTDAA payload information through HAL_I3C_Get_ENTDAA_Payload_Info()
        function.
        At the end of procedure, the function HAL_I3C_Ctrl_ConfigBusDevices() must be called to store in hardware
        register part the target capabilities as Dynamic address, IBI support with or without additional data byte,
        Controller role request support, Controller stop transfer after IBI through I3C_DeviceConfTypeDef structure.

    (#) Other action to be done, before initiate any IO operation, the application must prepare the different frame
        descriptor with its associated buffer allocation in their side.
        Configure the different information related to CCC transfer through I3C_CCCTypeDef structure
        Configure the different information related to Private or I2C transfer through I3C_PrivateTypeDef structure
        Configure the different buffer pointers and associated size needed for the driver communication
        through I3C_XferTypeDef structure
        The I3C_XferTypeDef structure contains different parameters about Control, Status buffer,
        and Transmit and Receive buffer.
        One element of the frame descriptor correspond to one frame to manage through IO operation.

    (#) To check if I3C target device is ready for communication, use the function HAL_I3C_Ctrl_IsDeviceI3C_Ready()

    (#) To check if I2C target device is ready for communication, use the function HAL_I3C_Ctrl_IsDeviceI2C_Ready()

    (#) To send a message header {S + 0x7E + W + STOP}, use the function HAL_I3C_Ctrl_GenerateArbitration().

        Use HAL_I3C_Ctrl_SetConfigResetPattern() function to configure the insertion of the reset pattern at
        the end of a Frame, and HAL_I3C_Ctrl_GetConfigResetPattern() to retrieve reset pattern configuration.

    (#) For I3C IO operations, three operation modes are available within this driver :

    *** Polling mode IO operation ***
    =================================
    [..]
      (+) Transmit in controller mode an amount of private data in an I3C or an I2C communication in blocking mode
          using HAL_I3C_Ctrl_Transmit()
      (+) Receive in controller mode an amount of private data in an I3C or an I2C communication in blocking mode
          using HAL_I3C_Ctrl_Receive()
      (+) Transmit in target mode an amount of private data in an I3C communication in blocking mode
          using HAL_I3C_Tgt_Transmit()
      (+) Receive in target mode an amount of private data in an I3C communication in blocking mode
          using HAL_I3C_Tgt_Receive()
      (+) At the end of a transfer, the different FIFO can be flushed if necessary by using HAL_I3C_FlushAllFifo() for
          flush all the FIFO, or flush individually y using HAL_I3C_FlushTxFifo(), HAL_I3C_FlushRxFifo(),
          HAL_I3C_FlushControlFifo(), HAL_I3C_FlushStatusFifo().
      (+) Request a HotJoin in target mode in blocking mode using HAL_I3C_Tgt_HotJoinReq()
      (+) Request a In Band Interrupt in target mode in blocking mode using HAL_I3C_Tgt_IBIReq()
      (+) Request a Controller Role in target mode in blocking mode using HAL_I3C_Tgt_ControlRoleReq()


    *** DMA and Interrupt mode IO operation ***
    ===================================
    [..]
      (+) At transmission end of transfer, HAL_I3C_CtrlTxCpltCallback() is executed and users can
           add their own code by customization of function pointer HAL_I3C_CtrlTxCpltCallback()
      (+) At reception end of transfer, HAL_I3C_CtrlRxCpltCallback() is executed and users can
           add their own code by customization of function pointer HAL_I3C_CtrlRxCpltCallback()
      (+) Transmit in controller mode an amount of private data in an I3C or an I2C communication in non-blocking mode
          using HAL_I3C_Ctrl_Transmit_IT() or HAL_I3C_Ctrl_Transmit_DMA()
      (+) At transmission end of transfer, HAL_I3C_CtrlTxCpltCallback() is executed and users can
           add their own code by customization of function pointer HAL_I3C_CtrlTxCpltCallback()
      (+) Receive in controller mode an amount of private data in an I3C or an I2C communication in non-blocking mode
          using HAL_I3C_Ctrl_Receive_IT() or HAL_I3C_Ctrl_Receive_DMA()
      (+) At reception end of transfer, HAL_I3C_CtrlRxCpltCallback() is executed and users can
           add their own code by customization of function pointer HAL_I3C_CtrlRxCpltCallback()
      (+) Transmit in target mode an amount of private data in an I3C communication in non-blocking mode
          using HAL_I3C_Tgt_Transmit_IT() or HAL_I3C_Tgt_Transmit_DMA()
      (+) At transmission end of transfer, HAL_I3C_TgtTxCpltCallback() is executed and users can
           add their own code by customization of function pointer HAL_I3C_TgtTxCpltCallback()
      (+) Receive in target mode an amount of private data in an I3C communication in non-blocking mode
          using HAL_I3C_Tgt_Receive_IT() or HAL_I3C_Tgt_Receive_DMA()
      (+) At reception end of transfer, HAL_I3C_TgtRxCpltCallback() is executed and users can
           add their own code by customization of function pointer HAL_I3C_TgtRxCpltCallback()
      (+) At the end of a transfer, the different FIFO can be flushed if necessary by using HAL_I3C_FlushAllFifo() for
          flush all the FIFO, or flush individually y using HAL_I3C_FlushTxFifo(), HAL_I3C_FlushRxFifo(),
          HAL_I3C_FlushControlFifo(), HAL_I3C_FlushStatusFifo().
      (+) Request a HotJoin in target mode in non-blocking mode using HAL_I3C_Tgt_HotJoinReq_IT
      (+) At completion, HAL_I3C_TgtHotJoinCallback() is executed and users can
           add their own code by customization of function pointer HAL_I3C_TgtHotJoinCallback()
      (+) Request an In Band Interrupt in target mode in non-blocking mode using HAL_I3C_Tgt_IBIReq_IT()
      (+) In case of transfer Error, HAL_I3C_ErrorCallback() function is executed and users can
           add their own code by customization of function pointer HAL_I3C_ErrorCallback()
      (+) Abort an I3C process communication with Interrupt using HAL_I3C_Abort_IT()
      (+) End of abort process, HAL_I3C_AbortCpltCallback() is executed and users can
           add their own code by customization of function pointer HAL_I3C_AbortCpltCallback()


     *** I3C HAL driver macros list ***
     ==================================
     [..]
       Below the list of most used macros in I3C HAL driver.

      (+) __HAL_I3C_ENABLE: Enable the I3C peripheral
      (+) __HAL_I3C_DISABLE: Disable the I3C peripheral
      (+) __HAL_I3C_RESET_HANDLE_STATE: Reset the I3C handle state
      (+) __HAL_I3C_GET_FLAG: Check whether the specified I3C flag is set or not

     *** Callback registration ***
     =============================================
    [..]
     The compilation flag USE_HAL_I3C_REGISTER_CALLBACKS when set to 1
     allows the user to configure dynamically the driver callbacks.
     Use Functions HAL_I3C_RegisterCallback() or HAL_I3C_RegisterNotifyCallback()
     or HAL_I3C_RegisterTgtReqDynamicAddrCallback() or HAL_I3C_RegisterTgtHotJoinCallback()
     to register an interrupt callback.
    [..]
     Function HAL_I3C_RegisterCallback() allows to register following callbacks:
       (+) CtrlTxCpltCallback   : callback for Controller transmission CCC, I3C private or I2C end of transfer.
       (+) CtrlRxCpltCallback   : callback for Controller reception CCC, I3C private or I2C end of transfer.
       (+) CtrlDAACpltCallback  : callback for Controller Enter Dynamic Address Assignment end of transfer.
       (+) TgtTxCpltCallback    : callback for Target transmission I3C private end of transfer.
       (+) TgtRxCpltCallback    : callback for Target reception I3C private end of transfer.
       (+) ErrorCallback        : callback for error detection.
       (+) AbortCpltCallback    : callback for abort completion process.
       (+) MspInitCallback      : callback for Msp Init.
       (+) MspDeInitCallback    : callback for Msp DeInit.
     This function takes as parameters the HAL peripheral handle, the Callback ID
     and a pointer to the user callback function.
    [..]
     For specific callback NotifyCallback
     use dedicated register callbacks : HAL_I3C_RegisterNotifyCallback().
    [..]
     For specific callback TgtReqDynamicAddrCallback
     use dedicated register callbacks : HAL_I3C_RegisterTgtReqDynamicAddrCallback().
    [..]
     For specific callback TgtHotJoinCallback
     use dedicated register callbacks : HAL_I3C_RegisterTgtHotJoinCallback().
    [..]
     Use function HAL_I3C_UnRegisterCallback to reset a callback to the default
     weak function.
     HAL_I3C_UnRegisterCallback takes as parameters the HAL peripheral handle,
     and the Callback ID.
     This function allows to reset following callbacks:
       (+) CtrlTxCpltCallback   : callback for Controller transmission CCC, I3C private or I2C end of transfer.
       (+) CtrlRxCpltCallback   : callback for Controller reception CCC, I3C private or I2C end of transfer.
       (+) CtrlDAACpltCallback  : callback for Controller Enter Dynamic Address Assignment end of transfer.
       (+) TgtTxCpltCallback    : callback for Target transmission I3C private end of transfer.
       (+) TgtRxCpltCallback    : callback for Target reception I3C private end of transfer.
       (+) ErrorCallback        : callback for error detection.
       (+) AbortCpltCallback    : callback for abort completion process.
       (+) MspInitCallback      : callback for Msp Init.
       (+) MspDeInitCallback    : callback for Msp DeInit.
       (+) TgtReqDynamicAddrCallback  : callback for controller application
            when a target sent its payload to the controller during Dynamic Address Assignment process.
       (+) TgtHotJoinCallback   : callback for Target Hotjoin completion process.
    [..]
     By default, after the HAL_I3C_Init() and when the state is HAL_I3C_STATE_RESET
     all callbacks are set to the corresponding weak functions:
     examples HAL_I3C_CtrlTxCpltCallback(), HAL_I3C_CtrlRxCpltCallback().
     Exception done for MspInit and MspDeInit functions that are
     reset to the legacy weak functions in the HAL_I3C_Init()/ HAL_I3C_DeInit() only when
     these callbacks are null (not registered beforehand).
     If MspInit or MspDeInit are not null, the HAL_I3C_Init()/ HAL_I3C_DeInit()
     keep and use the user MspInit/MspDeInit callbacks (registered beforehand) whatever the state.
    [..]
     Callbacks can be registered/unregistered in HAL_I3C_STATE_READY state only.
     Exception done MspInit/MspDeInit functions that can be registered/unregistered
     in HAL_I3C_STATE_READY or HAL_I3C_STATE_RESET state,
     thus registered (user) MspInit/DeInit callbacks can be used during the Init/DeInit.
     Then, the user first registers the MspInit/MspDeInit user callbacks
     using HAL_I3C_RegisterCallback() before calling HAL_I3C_DeInit()
     or HAL_I3C_Init() function.
    [..]
     When the compilation flag USE_HAL_I3C_REGISTER_CALLBACKS is set to 0 or
     not defined, the callback registration feature is not available and all callbacks
     are set to the corresponding weak functions.

     [..]
       (@) You can refer to the I3C HAL driver header file for more useful macros

  @endverbatim
  **********************************************************************************************************************
  */

/* Includes ----------------------------------------------------------------------------------------------------------*/
#include "py32h8xx_hal.h"
#include "py32h859_hal_i3c.h"

/** @addtogroup PY32H859_HAL_Driver
  * @{
  */

/** @defgroup I3C I3C
  * @brief I3C HAL module driver
  * @{
  */

#ifdef HAL_I3C_MODULE_ENABLED

/* Private typedef ---------------------------------------------------------------------------------------------------*/
/* Private define ----------------------------------------------------------------------------------------------------*/
/** @defgroup I3C_Private_Define I3C Private Define
  * @{
  */

/* Private define to centralize the enable/disable of Interrupts */
#define I3C_XFER_LISTEN_IT            (0x00000001U)
#define I3C_XFER_TARGET_TX_IT         (0x00000002U)
#define I3C_XFER_TARGET_RX_IT         (0x00000004U)
#define I3C_XFER_DMA                  (0x00000008U)
#define I3C_XFER_TARGET_CTRLROLE      (0x00000010U)
#define I3C_XFER_TARGET_HOTJOIN       (0x00000020U)
#define I3C_XFER_TARGET_IBI           (0x00000040U)
#define I3C_XFER_CONTROLLER_TX_IT     (0x00000080U)
#define I3C_XFER_CONTROLLER_RX_IT     (0x00000100U)
#define I3C_XFER_CONTROLLER_RX_CCC_IT (0x00000400U)
#define I3C_XFER_CONTROLLER_DAA_IT    (0x00001000U)

/* Private defines for control buffer prior preparation */
#define I3C_OPERATION_TYPE_MASK       (0x78000000U)
#define I3C_RESTART_STOP_MASK         (0x80000000U)
#define I3C_ARBITRATION_HEADER_MASK   (0x00000004U)
#define I3C_DEFINE_BYTE_MASK          (0x00000001U)

/* Private define for CCC command */
#define I3C_BROADCAST_RSTDAA          (0x00000006U)
#define I3C_BROADCAST_ENTDAA          (0x00000007U)

/* Private define to split ENTDAA payload */
#define I3C_DCR_IN_PAYLOAD_SHIFT       56
#define I3C_PID_IN_PAYLOAD_MASK        0xFFFFFFFFFFFFU

/* Private define to split PID */
/* Bits[47:33]: MIPI Manufacturer ID */
#define I3C_MIPIMID_PID_SHIFT          33
#define I3C_MIPIMID_PID_MASK           0x7FFFU

/* Bit[32]: Provisioned ID Type Selector */
#define I3C_IDTSEL_PID_SHIFT           32
#define I3C_IDTSEL_PID_MASK            0x01U

/* Bits[31:16]: Part ID */
#define I3C_PART_ID_PID_SHIFT          16
#define I3C_PART_ID_PID_MASK           0xFFFFU

/* Bits[15:12]: MIPI Instance ID */
#define I3C_MIPIID_PID_SHIFT           12
#define I3C_MIPIID_PID_MASK            0xFU
/**
  * @}
  */

/* Private macro -----------------------------------------------------------------------------------------------------*/

/** @brief  Get Provisioned ID in payload (64bits) receive during ENTDAA procedure.
  * @param  __PAYLOAD__ specifies the Device Characteristics capabilities retrieve during ENTDAA procedure.
  *         This parameter must be a number between Min_Data=0x00(uint64_t) and Max_Data=0xFFFFFFFFFFFFFFFF.
  * @retval The value of PID Return value between Min_Data=0x00 and Max_Data=0xFFFFFFFFFFFF.
  */
#define I3C_GET_PID(__PAYLOAD__) ((uint64_t)(__PAYLOAD__) & I3C_PID_IN_PAYLOAD_MASK)

/** @brief  Get MIPI Manufacturer ID in PID (48bits).
  * @param  __PID__ specifies the Provisioned ID retrieve during ENTDAA procedure.
  *         This parameter must be a number between Min_Data=0x00(uint64_t) and Max_Data=0xFFFFFFFFFFFF.
  * @retval The value of MIPI ID Return value between Min_Data=0x00 and Max_Data=0x7FFF.
  */
#define I3C_GET_MIPIMID(__PID__) ((uint16_t)((uint64_t)(__PID__) >> I3C_MIPIMID_PID_SHIFT) & \
                                  I3C_MIPIMID_PID_MASK)

/** @brief  Get Type Selector in PID (48bits).
  * @param  __PID__ specifies the Provisioned ID retrieve during ENTDAA procedure.
  *         This parameter must be a number between Min_Data=0x00(uint64_t) and Max_Data=0xFFFFFFFFFFFF.
  * @retval The value of Type Selector Return 0 or 1.
  */
#define I3C_GET_IDTSEL(__PID__) ((uint8_t)((uint64_t)(__PID__) >> I3C_IDTSEL_PID_SHIFT) & \
                                 I3C_IDTSEL_PID_MASK)

/** @brief  Get Part ID in PID (48bits).
  * @param  __PID__ specifies the Provisioned ID retrieve during ENTDAA procedure.
  *         This parameter must be a number between Min_Data=0x00(uint64_t) and Max_Data=0xFFFFFFFFFFFF.
  * @retval The value of Part ID Return value between Min_Data=0x00 and Max_Data=0xFFFF.
  */
#define I3C_GET_PART_ID(__PID__) ((uint16_t)((uint64_t)(__PID__) >> I3C_PART_ID_PID_SHIFT) & \
                                  I3C_PART_ID_PID_MASK)

/** @brief  Get Instance ID in PID (48bits).
  * @param  __PID__ specifies the Provisioned ID retrieve during ENTDAA procedure.
  *         This parameter must be a number between Min_Data=0x00(uint64_t) and Max_Data=0xFFFFFFFFFFFF.
  * @retval The value of Instance ID Return value between Min_Data=0x00 and Max_Data=0xF.
  */
#define I3C_GET_MIPIID(__PID__) ((uint8_t)((uint64_t)(__PID__) >> I3C_MIPIID_PID_SHIFT) & \
                                 I3C_MIPIID_PID_MASK)

/** @brief  Get Device Characterics in payload (64bits) receive during ENTDAA procedure.
  * @param  __PAYLOAD__ specifies the Device Characteristics capabilities retrieve during ENTDAA procedure.
  *         This parameter must be a number between Min_Data=0x00(uint64_t) and Max_Data=0xFFFFFFFFFFFFFFFFFF.
  * @retval The value of BCR Return value between Min_Data=0x00 and Max_Data=0xFF.
  */
#define I3C_GET_DCR(__PAYLOAD__) (((uint32_t)((uint64_t)(__PAYLOAD__) >> I3C_DCR_IN_PAYLOAD_SHIFT)) & \
                                  I3C_CCR_DCR)

/** @brief  Get Advanced Capabilities.
  * @param  __BCR__ specifies the Bus Characteristics capabilities retrieve during ENTDAA procedure.
  *         This parameter must be a number between Min_Data=0x00 and Max_Data=0xFF.
  * @retval The value of advanced capabilities:
  *           ENABLE: supports optional advanced capabilities.
  *           DISABLE: not supports optional advanced capabilities.
  */
#define I3C_GET_ADVANCED_CAPABLE(__BCR__) (((((__BCR__) & I3C_CCR_HDRCAPABLE_Msk) >> \
                                             I3C_CCR_HDRCAPABLE_Pos) == 1U) ? ENABLE : DISABLE)

/** @brief  Get virtual target support.
  * @param  __BCR__ specifies the Bus Characteristics capabilities retrieve during ENTDAA procedure.
  *         This parameter must be a number between Min_Data=0x00 and Max_Data=0xFF.
  * @retval The value of offline capable:
  *           ENABLE: is a Virtual Target
  *           DISABLE: is not a Virtual Target
  */
#define I3C_GET_VIRTUAL_TGT(__BCR__) (((((__BCR__) & I3C_CCR_BID_Msk) >> \
                                        I3C_CCR_BID_Pos) == 1U) ? ENABLE : DISABLE)

/** @brief  Get offline capable.
  * @param  __BCR__ specifies the Bus Characteristics capabilities retrieve during ENTDAA procedure.
  *         This parameter must be a number between Min_Data=0x00 and Max_Data=0xFF.
  * @retval The value of offline capable
  *           ENABLE: Device will not always respond to I3C Bus commands
  *           DISABLE: Device will always respond to I3C Bus commands
  */
#define I3C_GET_OFFLINE_CAPABLE(__BCR__) (((((__BCR__) & I3C_CCR_OLCAP_Msk) >> \
                                            I3C_CCR_OLCAP_Pos) == 1U) ? ENABLE : DISABLE)

/** @brief  Get Max data speed limitation.
  * @param  __BCR__ specifies the Bus Characteristics capabilities retrieve during ENTDAA procedure.
  *         This parameter must be a number between Min_Data=0x00 and Max_Data=0xFF.
  * @retval The value of offline capable:
  *           ENABLE: Limitation
  *           DISABLE: No Limitation
  */
#define I3C_GET_MAX_DATA_SPEED_LIMIT(__BCR__) (((((__BCR__) & I3C_CCR_MDSL_Msk) >> \
                                                 I3C_CCR_MDSL_Pos) == 1U) ? ENABLE : DISABLE)

/** @brief  Change uint32_t variable form big endian to little endian.
  * @param  __DATA__ .uint32_t variable in big endian.
  *         This parameter must be a number between Min_Data=0x00(uint32_t) and Max_Data=0xFFFFFFFF.
  * @retval uint32_t variable in little endian.
  */
#define I3C_BIG_TO_LITTLE_ENDIAN(__DATA__) ((uint32_t)((((__DATA__) & 0xff000000U) >> 24) | \
                                                       (((__DATA__) & 0x00ff0000U) >> 8)  | \
                                                       (((__DATA__) & 0x0000ff00U) << 8)  | \
                                                       (((__DATA__) & 0x000000ffU) << 24)))

/* Private variables -------------------------------------------------------------------------------------------------*/
/** @addtogroup  I3C_Private_Variables
  * @{
  */
/* Structure containing address device and message type used for the private function I3C_Ctrl_IsDevice_Ready() */
typedef struct
{
  uint8_t   Address;            /* Dynamic or Static target Address */
  uint32_t  MessageType;        /* Message Type */

} I3C_DeviceTypeDef;
/**
  * @}
  */

/* Private function prototypes ---------------------------------------------------------------------------------------*/
/** @addtogroup I3C_Private_Functions
  * @{
  */
static HAL_StatusTypeDef I3C_Tgt_Tx_ISR(struct __I3C_HandleTypeDef *hi3c, uint32_t itMasks);
static HAL_StatusTypeDef I3C_Tgt_Rx_ISR(struct __I3C_HandleTypeDef *hi3c, uint32_t itMasks);
static HAL_StatusTypeDef I3C_Tgt_HotJoin_ISR(struct __I3C_HandleTypeDef *hi3c, uint32_t itMasks);
static HAL_StatusTypeDef I3C_Tgt_IBI_ISR(struct __I3C_HandleTypeDef *hi3c, uint32_t itMasks);
#if defined(HAL_DMA_MODULE_ENABLED)
static HAL_StatusTypeDef I3C_Tgt_Tx_DMA_ISR(struct __I3C_HandleTypeDef *hi3c, uint32_t itMasks);
static HAL_StatusTypeDef I3C_Tgt_Rx_DMA_ISR(struct __I3C_HandleTypeDef *hi3c, uint32_t itMasks);
#endif /* HAL_DMA_MODULE_ENABLED */
static HAL_StatusTypeDef I3C_Ctrl_DAA_ISR(struct __I3C_HandleTypeDef *hi3c, uint32_t itMasks);
static HAL_StatusTypeDef I3C_Ctrl_IBI_ISR(I3C_HandleTypeDef *hi3c, uint32_t itMasks);
static HAL_StatusTypeDef I3C_Ctrl_HotJoin_ISR(struct __I3C_HandleTypeDef *hi3c, uint32_t itMasks);
static HAL_StatusTypeDef I3C_Ctrl_Tx_ISR(struct __I3C_HandleTypeDef *hi3c, uint32_t itMasks);
static HAL_StatusTypeDef I3C_Ctrl_Rx_ISR(struct __I3C_HandleTypeDef *hi3c, uint32_t itMasks);
#if defined(HAL_DMA_MODULE_ENABLED)
static HAL_StatusTypeDef I3C_Ctrl_Tx_DMA_ISR(struct __I3C_HandleTypeDef *hi3c, uint32_t itMasks);
static HAL_StatusTypeDef I3C_Ctrl_Rx_DMA_ISR(struct __I3C_HandleTypeDef *hi3c, uint32_t itMasks);
#endif /* HAL_DMA_MODULE_ENABLED */
static HAL_StatusTypeDef I3C_Abort_ISR(struct __I3C_HandleTypeDef *hi3c, uint32_t itMasks);

static void I3C_TransmitWordTreatment(I3C_HandleTypeDef *hi3c);
static void I3C_ReceiveWordTreatment(I3C_HandleTypeDef *hi3c);
static void I3C_ErrorTreatment(I3C_HandleTypeDef *hi3c);
#if defined(HAL_DMA_MODULE_ENABLED)
static void I3C_DMAXAbort(DMAX_HandleTypeDef *hdma);
static void I3C_DMAXDataTransmitCplt(DMAX_HandleTypeDef *hdma);
static void I3C_DMAXDataReceiveCplt(DMAX_HandleTypeDef *hdma);
static void I3C_DMAXError(DMAX_HandleTypeDef *hdma);

static void I3C_DMAHAbort(DMAH_HandleTypeDef *hdma);
static void I3C_DMAHDataTransmitCplt(DMAH_HandleTypeDef *hdma);
static void I3C_DMAHDataReceiveCplt(DMAH_HandleTypeDef *hdma);
static void I3C_DMAHError(DMAH_HandleTypeDef *hdma);

#endif /* HAL_DMA_MODULE_ENABLED */
static void I3C_TreatErrorCallback(I3C_HandleTypeDef *hi3c);
/**
  * @}
  */

/* Exported functions ------------------------------------------------------------------------------------------------*/
/** @addtogroup I3C_Exported_Functions I3C Exported Functions
  * @{
  */

/** @defgroup I3C_Exported_Functions_Group1 Initialization and de-initialization functions.
  * @brief    I3C initialization and de-initialization functions
  *
@verbatim
 =======================================================================================================================
                              ##### Initialization and de-initialization functions #####
 =======================================================================================================================
    [..]  This subsection provides a set of functions allowing to initialize and deinitialize the I3Cx peripheral:

         (+) Users must implement HAL_I3C_MspInit() function in which they configure all related peripherals
             resources (APB and Kernel CLOCK, GPIO, DMA, IT and NVIC).

         (+) Call the function HAL_I3C_Init() to configure the bus characteristic depends on the device mode
             with the selected configuration below:

             (++) Controller mode, Serial source clock wave form configuration:
                  (+++) SCL push pull low duration
                  (+++) SCL I3C high duration
                  (+++) SCL open drain low duration
                  (+++) SCL I2C high duration

             (++) Controller mode, Bus timing configuration:
                  (+++) SDA hold time
                  (+++) Wait time
                  (+++) Bus free duration
                  (+++) Bus available duration

             (++) Target mode, Bus timing configuration:
                  (+++) Bus available duration

         (+) Call the function HAL_I3C_DeInit() to restore the default configuration of the selected I3Cx peripheral.

@endverbatim
  * @{
  */

/**
  * @brief  Initializes the I3C instance by activating the low-level hardware and configuring the bus
  *         characteristic according to the specified parameters in the I3C_InitTypeDef.
  * @param  hi3c       : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @retval HAL Status :       Value from HAL_StatusTypeDef enumeration.
  */
HAL_StatusTypeDef HAL_I3C_Init(I3C_HandleTypeDef *hi3c)
{
  HAL_StatusTypeDef status = HAL_OK;
  uint32_t waveform_value;
  uint32_t timing_value;

  /* Check the I3C handle allocation */
  if (hi3c == NULL)
  {
    status = HAL_ERROR;
  }
  else
  {
    /* Check the instance and the mode parameters */
    assert_param(IS_I3C_ALL_INSTANCE(hi3c->Instance));

    /* Check the I3C state */
    if (hi3c->State == HAL_I3C_STATE_RESET)
    {
#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1U)
      /* Init the I3C Callback settings */
      /* Legacy weak CtrlTxCpltCallback            */
      hi3c->CtrlTxCpltCallback            = HAL_I3C_CtrlTxCpltCallback;
      /* Legacy weak CtrlRxCpltCallback            */
      hi3c->CtrlRxCpltCallback            = HAL_I3C_CtrlRxCpltCallback;
      /* Legacy weak CtrlDAACpltCallback           */
      hi3c->CtrlDAACpltCallback           = HAL_I3C_CtrlDAACpltCallback;
      /* Legacy weak CtrlIBICpltCallback           */
      hi3c->CtrlIBICpltCallback           = HAL_I3C_CtrlIBICpltCallback;
      /* Legacy weak TgtReqDynamicAddrCallback     */
      hi3c->TgtReqDynamicAddrCallback     = HAL_I3C_TgtReqDynamicAddrCallback;
      /* Legacy weak TgtTxCpltCallback             */
      hi3c->TgtTxCpltCallback             = HAL_I3C_TgtTxCpltCallback;
      /* Legacy weak TgtRxCpltCallback             */
      hi3c->TgtRxCpltCallback             = HAL_I3C_TgtRxCpltCallback;
      /* Legacy weak TgtHotJoinCallback            */
      hi3c->TgtHotJoinCallback            = HAL_I3C_TgtHotJoinCallback;
      /* Legacy weak ErrorCallback                 */
      hi3c->ErrorCallback                 = HAL_I3C_ErrorCallback;
      /* Legacy weak AbortCpltCallback             */
      hi3c->AbortCpltCallback             = HAL_I3C_AbortCpltCallback;

      /* Check on the MSP init callback */
      if (hi3c->MspInitCallback == NULL)
      {
        /* Legacy weak MspInit  */
        hi3c->MspInitCallback = HAL_I3C_MspInit;
      }

      /* Init the low level hardware : GPIO, CLOCK, CORTEX...etc */
      hi3c->MspInitCallback(hi3c);
#else
      /* Init the low level hardware : GPIO, CLOCK, CORTEX...etc */
      HAL_I3C_MspInit(hi3c);

#endif /* USE_HAL_I3C_REGISTER_CALLBACKS */
    }

    /* Update the I3C state to busy */
    hi3c->State = HAL_I3C_STATE_BUSY;

    /* Disable the selected I3C peripheral */
    CLEAR_BIT(hi3c->Instance->CR1, I3C_CR1_EN);

    /* Check on the I3C mode: initialization depends on the mode */
    if (hi3c->Instance == I3CM)
    {
      /* Check the parameters */
      assert_param(IS_I3C_SDAHOLDTIME_VALUE(hi3c->Init.CtrlBusCharacteristic.SDAHoldTime));

      /*----------------- SCL signal waveform configuration : I3C timing register 0 (I3C_TIMINGR0) ------------------ */
      /* Set the controller SCL waveform */
      waveform_value = ((uint32_t)hi3c->Init.CtrlBusCharacteristic.SCLPPLowDuration    << I3C_TIMINGR0_I3CPPSCLL_Pos  |
                        ((uint32_t)hi3c->Init.CtrlBusCharacteristic.SCLPPHighDuration) << I3C_TIMINGR0_I3CPPSCLH_Pos  |
                        ((uint32_t)hi3c->Init.CtrlBusCharacteristic.SCLODLowDuration)  << I3C_TIMINGR0_I3CODSCLL_Pos  |
                        ((uint32_t)hi3c->Init.CtrlBusCharacteristic.SCLODHighDuration) << I3C_TIMINGR0_I3CODSCLH_Pos);

      WRITE_REG(hi3c->Instance->TIMINGR0, waveform_value);

      /*------------------ Timing configuration : I3C timing register 1 (I3C_TIMINGR1) ------------------------------ */
      /* Set SDA hold time, activity state, bus free duration and bus available duration */
      timing_value = ((uint32_t)hi3c->Init.CtrlBusCharacteristic.SCLI2CFSLowDuration   << I3C_TIMINGR1_I2CFSCLL_Pos   |
                      (uint32_t)hi3c->Init.CtrlBusCharacteristic.SCLI2CFSHighDuration  << I3C_TIMINGR1_I2CFSCLH_Pos);

      WRITE_REG(hi3c->Instance->TIMINGR1, timing_value);
      /*------------------ Timing configuration : I3C timing register 2 (I3C_TIMINGR2) ------------------------------ */
      /* Set SDA hold time, activity state, bus free duration and bus available duration */
      timing_value = ((uint32_t)hi3c->Init.CtrlBusCharacteristic.SCLI2CFPSLowDuration  << I3C_TIMINGR2_I2CFPSCLL_Pos  |
                      (uint32_t)hi3c->Init.CtrlBusCharacteristic.SCLI2CFPSHighDuration << I3C_TIMINGR2_I2CFPSCLH_Pos);

      WRITE_REG(hi3c->Instance->TIMINGR2, timing_value);

      /*------------------ Timing configuration : I3C Externed Low Count timing register (I3C_SELCTR) --------------- */
      /* Set SCL extern termination available duration */
      timing_value = ((uint32_t)hi3c->Init.CtrlBusCharacteristic.SCLI3CExternDuration1 << I3C_SELCTR_I3CELCNT1_Pos   |
                      (uint32_t)hi3c->Init.CtrlBusCharacteristic.SCLI3CExternDuration2 << I3C_SELCTR_I3CELCNT2_Pos   |
                      (uint32_t)hi3c->Init.CtrlBusCharacteristic.SCLI3CExternDuration3 << I3C_SELCTR_I3CELCNT3_Pos   |
                      (uint32_t)hi3c->Init.CtrlBusCharacteristic.SCLI3CExternDuration4 << I3C_SELCTR_I3CELCNT4_Pos);

      WRITE_REG(hi3c->Instance->SELCTR, timing_value);

      /*------------------ Timing configuration : I3C Externed Low Count timing register (I3C_SETLTR) --------------- */
      /* Set SCL extern termination available duration */
      timing_value = ((uint32_t)hi3c->Init.CtrlBusCharacteristic.SCLI3CExternTermn << I3C_SETLTR_I3CETLCNT_Pos);

      WRITE_REG(hi3c->Instance->SETLTR, timing_value);

      /*------------------ Timing configuration : I3C SDA timing register (I3C_SHSDTR) ------------------------------ */
      /* Set SDA hold time available duration */
      timing_value = ((uint32_t)hi3c->Init.CtrlBusCharacteristic.SDAHoldTime);

      WRITE_REG(hi3c->Instance->SHSDTR, timing_value);

      /*------------------ Timing configuration : I3C Bus free timing register (I3C_BFATR) -------------------------- */
      /* Set bus available duration */
      timing_value = ((uint32_t)hi3c->Init.CtrlBusCharacteristic.BusFreeDuration);

      WRITE_REG(hi3c->Instance->BFATR, timing_value);
    }
    else
    {
      /*------------------  Configuration : I3C control register 0 (I3C_CR0) ------------------------------------- */
      /* Set the number of kernel clocks cycles for the bus available condition time */
      SET_BIT(hi3c->Instance->CR0, hi3c->Init.TgtInit.StaticAddr      << I3C_CR0_SA_Pos | \
                                   hi3c->Init.TgtInit.StaticAddrValid << I3C_CR0_SAV_Pos);

      /*------------------ Timing configuration : I3C control register 1 (I3C_CR1) ------------------------------- */
      /* Set the number of kernel clocks cycles for the bus available condition time */
      SET_BIT(hi3c->Instance->CR1, hi3c->Init.TgtBusCharacteristic.IdleCntMultDuration | hi3c->Init.TgtInit.AdaptMode);

      /*------------------ Timing configuration : I3C control register 1 (I3C_BITR) ------------------------------ */
      /* Set the number of kernel clocks cycles for the bus available condition time */
      SET_BIT(hi3c->Instance->BITR, hi3c->Init.TgtBusCharacteristic.BusIdleDuration);

      /*------------------ Timing configuration : I3C control register 1 (I3C_BFATR) ------------------------------ */
      /* Set the number of kernel clocks cycles for the bus available condition time */
      SET_BIT(hi3c->Instance->BFATR, hi3c->Init.TgtBusCharacteristic.BusAvailableDuration);

      /*------------------ Timing configuration : I3C control register 1 (I3C_MDSR) ------------------------------ */
      /* Set the number of kernel clocks cycles for the bus available condition time */
      SET_BIT(hi3c->Instance->MDSR, hi3c->Init.TgtBusCharacteristic.MaxReadSpeedDuration  << I3C_MDSR_STMSMDS_Pos | \
                                    hi3c->Init.TgtBusCharacteristic.ClockDataTurnDuration << I3C_MDSR_SCTDTT_Pos);
    }

    /* Enable the selected I3C peripheral */
    SET_BIT(hi3c->Instance->CR1, I3C_CR1_EN);

    hi3c->ErrorCode = HAL_I3C_ERROR_NONE;

    /* Update I3C state */
    hi3c->State = HAL_I3C_STATE_READY;
    hi3c->PreviousState = HAL_I3C_STATE_READY;
  }

  return status;
}

/**
  * @brief  DeInitialize the I3C peripheral.
  * @param  hi3c       : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @retval HAL Status :       Value from HAL_StatusTypeDef enumeration.
  */
HAL_StatusTypeDef HAL_I3C_DeInit(I3C_HandleTypeDef *hi3c)
{
  HAL_StatusTypeDef status = HAL_OK;

  /* Check the I3C handle allocation */
  if (hi3c == NULL)
  {
    status = HAL_ERROR;
  }
  else
  {
    /* Check the parameters */
    assert_param(IS_I3C_ALL_INSTANCE(hi3c->Instance));

    /* Update the I3C state to busy */
    hi3c->State = HAL_I3C_STATE_BUSY;

    /* Disable the selected I3C peripheral */
    CLEAR_BIT(hi3c->Instance->CR1, I3C_CR1_EN);

#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1U)
    /* Check on the MSP init callback */
    if (hi3c->MspDeInitCallback == NULL)
    {
      /* Legacy weak MspDeInit  */
      hi3c->MspDeInitCallback = HAL_I3C_MspDeInit;
    }

    /* DeInit the low level hardware: GPIO, CLOCK, NVIC */
    hi3c->MspDeInitCallback(hi3c);
#else
    /* DeInit the low level hardware: GPIO, CLOCK, NVIC */
    HAL_I3C_MspDeInit(hi3c);

#endif /* USE_HAL_I3C_REGISTER_CALLBACKS */

    /* Update the I3C Error code, state and mode */
    hi3c->ErrorCode     = HAL_I3C_ERROR_NONE;
    hi3c->State         = HAL_I3C_STATE_RESET;
    hi3c->PreviousState = HAL_I3C_STATE_RESET;
  }

  return status;
}

/**
  * @brief Initialize the I3C MSP.
  * @param  hi3c : [IN] Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                     for the specified I3C.
  * @retval None
  */
__weak void HAL_I3C_MspInit(I3C_HandleTypeDef *hi3c)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hi3c);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_I3C_MspInit could be implemented in the user file */
}

/**
  * @brief DeInitialize the I3C MSP.
  * @param  hi3c : [IN] Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                     for the specified I3C.
  * @retval None
  */
__weak void HAL_I3C_MspDeInit(I3C_HandleTypeDef *hi3c)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hi3c);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_I3C_MspDeInit could be implemented in the user file */
}
/**
  * @}
  */

/** @defgroup I3C_Exported_Functions_Group2 Interrupt and callback functions.
  * @brief    I3C interrupt and callback functions.
  *
@verbatim
 =======================================================================================================================
                                    ##### Interrupt and callback functions #####
 =======================================================================================================================
    [..]  This subsection provides a set of functions allowing to manage callbacks and interrupts request:

         (+) Register/Unregister callback function:
             (++) Call the function HAL_I3C_RegisterCallback() to register an I3C user callback.
             (++) Call the function HAL_I3C_RegisterNotifyCallback() to register an I3C user notification callback.
             (++) Call the function HAL_I3C_RegisterDynamicAddrCallback() to register an I3C user address callback.
             (++) Call the function HAL_I3C_RegisterHotJoinCallback() to register an I3C user hot join callback.
             (++) Call the function HAL_I3C_UnRegisterCallback() to unregister an I3C user callback.

         (+) Controller callback functions:
             (++) Users must implement HAL_I3C_CtrlTxCpltCallback() function when the transmission of private data or
                  Tx CCC transfer is completed.
             (++) Users must implement HAL_I3C_CtrlRxCpltCallback() function when the reception of private data or
                  Rx CCC transfer is completed.
             (++) Users must implement HAL_I3C_CtrlMultipleXferCpltCallback() function when the multiple
                  transfer of CCC, I3C private or I2C transfer is completed.
             (++) Users must implement HAL_I3C_CtrlDAACpltCallback() function when Dynamic Address Assignment
                  procedure is completed.
             (++) Users must implement HAL_I3C_TgtReqDynamicAddrCallback() function in the controller application
                  when a target sent its payload to the controller during Dynamic Address Assignment procedure.

         (+) Target callback functions:
             (++) Users must implement HAL_I3C_TgtTxCpltCallback() function when the transmission of private
                  data is completed.
             (++) Users must implement HAL_I3C_TgtRxCpltCallback() function when the reception of private
                  data is completed.
             (++) Users must implement HAL_I3C_TgtHotJoinCallback() function when a target hot join process
                  is completed.

         (+) Common callback functions:
             (++) Users must implement HAL_I3C_AbortCpltCallback() function when an abort process is completed.
             (++) Users must implement HAL_I3C_ErrorCallback() function when an error is occurred.

         (+) Interrupt and event function:
             (++) Call the function HAL_I3C_ER_IRQHandler() in the ISR file to handle I3C error interrupts request.
             (++) Call the function HAL_I3C_EV_IRQHandler() in the ISR file to handle I3C event interrupts request.
@endverbatim
  * @{
  */

#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1U)
/**
  * @brief  Register a User I3C Callback to be used instead of the weak predefined callback.
  * @note   The HAL_I3C_RegisterCallback() may be called before HAL_I3C_Init() in HAL_I3C_STATE_RESET
  *         to register callbacks for HAL_I3C_MSPINIT_CB_ID and HAL_I3C_MSPDEINIT_CB_ID
  * @param  hi3c       : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @param  callbackID : [IN]  ID of the callback to be registered.
  *                            This parameter can be one of the following values:
  *                            @arg @ref HAL_I3C_CTRL_TX_COMPLETE_CB_ID
  *                            @arg @ref HAL_I3C_CTRL_RX_COMPLETE_CB_ID
  *                            @arg @ref HAL_I3C_CTRL_DAA_COMPLETE_CB_ID
  *                            @arg @ref HAL_I3C_TGT_TX_COMPLETE_CB_ID
  *                            @arg @ref HAL_I3C_TGT_RX_COMPLETE_CB_ID
  *                            @arg @ref HAL_I3C_ERROR_CB_ID
  *                            @arg @ref HAL_I3C_ABORT_CB_ID
  *                            @arg @ref HAL_I3C_MSPINIT_CB_ID
  *                            @arg @ref HAL_I3C_MSPDEINIT_CB_ID
  * @param  pCallback  : [IN]  Pointer to the Callback function.
  * @retval HAL Status :       Value from HAL_StatusTypeDef enumeration.
  */
HAL_StatusTypeDef HAL_I3C_RegisterCallback(I3C_HandleTypeDef *hi3c,
                                           HAL_I3C_CallbackIDTypeDef callbackID,
                                           pI3C_CallbackTypeDef pCallback)
{
  HAL_StatusTypeDef status = HAL_OK;

  /* Check the I3C handle allocation */
  if (hi3c == NULL)
  {
    status = HAL_ERROR;
  }
  else
  {
    /* Check the user callback allocation */
    if (pCallback == NULL)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_INVALID_PARAM;
      status = HAL_ERROR;
    }
    else if (HAL_I3C_STATE_READY == hi3c->State)
    {
      switch (callbackID)
      {
        case HAL_I3C_CTRL_TX_COMPLETE_CB_ID :
          hi3c->CtrlTxCpltCallback = pCallback;
          break;

        case HAL_I3C_CTRL_RX_COMPLETE_CB_ID :
          hi3c->CtrlRxCpltCallback = pCallback;
          break;

        case HAL_I3C_CTRL_DAA_COMPLETE_CB_ID :
          hi3c->CtrlDAACpltCallback = pCallback;
          break;

        case HAL_I3C_CTRL_IBI_COMPLETE_CB_ID :
          hi3c->CtrlIBICpltCallback = pCallback;
          break;

        case HAL_I3C_TGT_TX_COMPLETE_CB_ID :
          hi3c->TgtTxCpltCallback = pCallback;
          break;

        case HAL_I3C_TGT_RX_COMPLETE_CB_ID :
          hi3c->TgtRxCpltCallback = pCallback;
          break;

        case HAL_I3C_ERROR_CB_ID :
          hi3c->ErrorCallback = pCallback;
          break;

        case HAL_I3C_ABORT_CB_ID :
          hi3c->AbortCpltCallback = pCallback;
          break;

        case HAL_I3C_MSPINIT_CB_ID :
          hi3c->MspInitCallback = pCallback;
          break;

        case HAL_I3C_MSPDEINIT_CB_ID :
          hi3c->MspDeInitCallback = pCallback;
          break;

        default :
          hi3c->ErrorCode = HAL_I3C_ERROR_INVALID_CALLBACK;
          status =  HAL_ERROR;
          break;
      }
    }
    else if (HAL_I3C_STATE_RESET == hi3c->State)
    {
      switch (callbackID)
      {
        case HAL_I3C_MSPINIT_CB_ID :
          hi3c->MspInitCallback = pCallback;
          break;

        case HAL_I3C_MSPDEINIT_CB_ID :
          hi3c->MspDeInitCallback = pCallback;
          break;

        default :
          hi3c->ErrorCode = HAL_I3C_ERROR_INVALID_CALLBACK;
          status =  HAL_ERROR;
          break;
      }
    }
    else
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
      status =  HAL_ERROR;
    }
  }

  return status;
}

/**
  * @brief  Register a User I3C Notify Callback to be used instead of the weak predefined callback.
  * @param  hi3c            : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration
  *                                 information for the specified I3C.
  * @param  pNotifyCallback : [IN]  Pointer to the Callback function.
  * @retval HAL Status      :       Value from HAL_StatusTypeDef enumeration.
  */
HAL_StatusTypeDef HAL_I3C_RegisterNotifyCallback(I3C_HandleTypeDef *hi3c, pI3C_NotifyCallbackTypeDef pNotifyCallback)
{
  HAL_StatusTypeDef status = HAL_OK;

  /* Check the I3C handle allocation */
  if (hi3c == NULL)
  {
    status = HAL_ERROR;
  }
  else
  {
    /* Check the user callback allocation */
    if (pNotifyCallback == NULL)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_INVALID_PARAM;
      status = HAL_ERROR;
    }
    else if (HAL_I3C_STATE_READY == hi3c->State)
    {
      hi3c->NotifyCallback = pNotifyCallback;
    }
    else
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
      status = HAL_ERROR;
    }
  }

  return status;
}

/**
  * @brief  Register a User I3C dynamic address Callback to be used instead of the weak predefined callback.
  * @param  hi3c                : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration
  *                                     information for the specified I3C.
  * @param  pTgtReqAddrCallback : [IN]  Pointer to the Callback function.
  * @retval HAL Status          :       Value from HAL_StatusTypeDef enumeration.
  */
HAL_StatusTypeDef HAL_I3C_RegisterTgtReqDynamicAddrCallback(I3C_HandleTypeDef *hi3c,
                                                            pI3C_TgtReqDynamicAddrCallbackTypeDef pTgtReqAddrCallback)
{
  HAL_StatusTypeDef status = HAL_OK;

  /* Check the I3C handle allocation */
  if (hi3c == NULL)
  {
    status = HAL_ERROR;
  }
  else
  {
    /* Check the user callback allocation */
    if (pTgtReqAddrCallback == NULL)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_INVALID_PARAM;
      status = HAL_ERROR;
    }
    else if (HAL_I3C_STATE_READY == hi3c->State)
    {
      hi3c->TgtReqDynamicAddrCallback = pTgtReqAddrCallback;
    }
    else
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
      status = HAL_ERROR;
    }
  }

  return status;
}

/**
  * @brief  Register a User I3C hot join Callback to be used instead of the weak predefined callback.
  * @param  hi3c                : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration
  *                                     information for the specified I3C.
  * @param  pTgtHotJoinCallback : [IN]  Pointer to the Callback function.
  * @retval HAL Status          :       Value from HAL_StatusTypeDef enumeration.
  */
HAL_StatusTypeDef HAL_I3C_RegisterTgtHotJoinCallback(I3C_HandleTypeDef *hi3c,
                                                     pI3C_TgtHotJoinCallbackTypeDef pTgtHotJoinCallback)
{
  HAL_StatusTypeDef status = HAL_OK;

  /* Check the I3C handle allocation */
  if (hi3c == NULL)
  {
    status = HAL_ERROR;
  }
  else
  {
    /* Check the user callback allocation */
    if (pTgtHotJoinCallback == NULL)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_INVALID_PARAM;
      status = HAL_ERROR;
    }
    else if (HAL_I3C_STATE_READY == hi3c->State)
    {
      hi3c->TgtHotJoinCallback = pTgtHotJoinCallback;
    }
    else
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
      status = HAL_ERROR;
    }
  }

  return status;
}

/**
  * @brief  Unregister a user I3C Callback.
  *         The I3C callback is redirected to the weak predefined callback
  * @note   The HAL_I3C_UnRegisterCallback() may be called before HAL_I3C_Init() in HAL_I3C_STATE_RESET
  *         to un-register callbacks for HAL_I3C_MSPINIT_CB_ID and HAL_I3C_MSPDEINIT_CB_ID
  * @param  hi3c       : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @param  callbackID : [IN]  ID of the callback to be unregistered.
  *                            This parameter can be one of the following values:
  *                            @arg @ref HAL_I3C_CTRL_TX_COMPLETE_CB_ID
  *                            @arg @ref HAL_I3C_CTRL_RX_COMPLETE_CB_ID
  *                            @arg @ref HAL_I3C_CTRL_DAA_COMPLETE_CB_ID
  *                            @arg @ref HAL_I3C_TGT_REQ_DYNAMIC_ADDR_CB_ID
  *                            @arg @ref HAL_I3C_TGT_TX_COMPLETE_CB_ID
  *                            @arg @ref HAL_I3C_TGT_RX_COMPLETE_CB_ID
  *                            @arg @ref HAL_I3C_TGT_HOTJOIN_CB_ID
  *                            @arg @ref HAL_I3C_NOTIFY_CB_ID
  *                            @arg @ref HAL_I3C_ERROR_CB_ID
  *                            @arg @ref HAL_I3C_ABORT_CB_ID
  *                            @arg @ref HAL_I3C_MSPINIT_CB_ID
  *                            @arg @ref HAL_I3C_MSPDEINIT_CB_ID
  * @retval HAL Status :       Value from HAL_StatusTypeDef enumeration.
  */
HAL_StatusTypeDef HAL_I3C_UnRegisterCallback(I3C_HandleTypeDef *hi3c, HAL_I3C_CallbackIDTypeDef callbackID)
{
  HAL_StatusTypeDef status = HAL_OK;

  /* Check the I3C handle allocation */
  if (hi3c == NULL)
  {
    status = HAL_ERROR;
  }
  else
  {
    if (HAL_I3C_STATE_READY == hi3c->State)
    {
      switch (callbackID)
      {
        case HAL_I3C_CTRL_TX_COMPLETE_CB_ID :
          /* Legacy weak CtrlTxCpltCallback               */
          hi3c->CtrlTxCpltCallback = HAL_I3C_CtrlTxCpltCallback;
          break;

        case HAL_I3C_CTRL_RX_COMPLETE_CB_ID :
          /* Legacy weak CtrlRxCpltCallback               */
          hi3c->CtrlRxCpltCallback = HAL_I3C_CtrlRxCpltCallback;
          break;

        case HAL_I3C_CTRL_DAA_COMPLETE_CB_ID :
          /* Legacy weak CtrlDAACpltCallback              */
          hi3c->CtrlDAACpltCallback = HAL_I3C_CtrlDAACpltCallback;
          break;

        case HAL_I3C_CTRL_IBI_COMPLETE_CB_ID :
          /* Legacy weak CtrlDAACpltCallback              */
          hi3c->CtrlIBICpltCallback = HAL_I3C_CtrlIBICpltCallback;
          break;

        case HAL_I3C_TGT_REQ_DYNAMIC_ADDR_CB_ID :
          /*Legacy weak TgtReqDynamicAddrCallback          */
          hi3c->TgtReqDynamicAddrCallback = HAL_I3C_TgtReqDynamicAddrCallback;
          break;

        case HAL_I3C_TGT_TX_COMPLETE_CB_ID :
          /* Legacy weak TgtTxCpltCallback                 */
          hi3c->TgtTxCpltCallback = HAL_I3C_TgtTxCpltCallback;
          break;

        case HAL_I3C_TGT_RX_COMPLETE_CB_ID :
          /* Legacy weak TgtRxCpltCallback                 */
          hi3c->TgtRxCpltCallback = HAL_I3C_TgtRxCpltCallback;
          break;

        case HAL_I3C_TGT_HOTJOIN_CB_ID :
          /* Legacy weak TgtHotJoinCallback                */
          hi3c->TgtHotJoinCallback = HAL_I3C_TgtHotJoinCallback;
          break;

        case HAL_I3C_ERROR_CB_ID :
          /* Legacy weak ErrorCallback                     */
          hi3c->ErrorCallback = HAL_I3C_ErrorCallback;
          break;

        case HAL_I3C_ABORT_CB_ID :
          /* Legacy weak AbortCpltCallback                 */
          hi3c->AbortCpltCallback = HAL_I3C_AbortCpltCallback;
          break;

        case HAL_I3C_MSPINIT_CB_ID :
          /* Legacy weak MspInit                           */
          hi3c->MspInitCallback = HAL_I3C_MspInit;
          break;

        case HAL_I3C_MSPDEINIT_CB_ID :
          /* Legacy weak MspDeInit                         */
          hi3c->MspDeInitCallback = HAL_I3C_MspDeInit;
          break;

        default :
          hi3c->ErrorCode = HAL_I3C_ERROR_INVALID_CALLBACK;
          status =  HAL_ERROR;
          break;
      }
    }
    else if (HAL_I3C_STATE_RESET == hi3c->State)
    {
      switch (callbackID)
      {
        case HAL_I3C_MSPINIT_CB_ID :
          /* Legacy weak MspInit                           */
          hi3c->MspInitCallback = HAL_I3C_MspInit;
          break;

        case HAL_I3C_MSPDEINIT_CB_ID :
          /* Legacy weak MspDeInit                         */
          hi3c->MspDeInitCallback = HAL_I3C_MspDeInit;
          break;

        default :
          hi3c->ErrorCode = HAL_I3C_ERROR_INVALID_CALLBACK;
          status =  HAL_ERROR;
          break;
      }
    }
    else
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
      status =  HAL_ERROR;
    }
  }

  return status;
}
#endif /* USE_HAL_I3C_REGISTER_CALLBACKS == 1U */
/**
  * @brief  Controller Transmission Complete callback.
  * @param  hi3c : [IN] Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                     for the specified I3C.
  * @retval None
  */
__weak void HAL_I3C_CtrlTxCpltCallback(I3C_HandleTypeDef *hi3c)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hi3c);

  /* NOTE : This function Should not be modified, when the callback is needed,
            the HAL_I3C_CtrlTxCpltCallback could be implemented in the user file
   */
}

/**
  * @brief  Controller Reception Complete callback.
  * @param  hi3c : [IN] Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                     for the specified I3C.
  * @retval None
  */
__weak void HAL_I3C_CtrlRxCpltCallback(I3C_HandleTypeDef *hi3c)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hi3c);

  /* NOTE : This function Should not be modified, when the callback is needed,
            the HAL_I3C_CtrlRxCpltCallback could be implemented in the user file
   */
}

/**
  * @brief  Controller dynamic address assignment Complete callback.
  * @param  hi3c : [IN] Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                     for the specified I3C.
  * @retval None
  */
__weak void HAL_I3C_CtrlDAACpltCallback(I3C_HandleTypeDef *hi3c)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hi3c);

  /* NOTE : This function Should not be modified, when the callback is needed,
            the HAL_I3C_CtrlDAACpltCallback could be implemented in the user file
   */
}

/**
  * @brief  Controller IBI request Complete callback.
  * @param  hi3c : [IN] Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                     for the specified I3C.
  * @retval None
  */
__weak void HAL_I3C_CtrlIBIReqCpltCallback(I3C_HandleTypeDef *hi3c)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hi3c);

  /* NOTE : This function Should not be modified, when the callback is needed,
            the HAL_I3C_CtrlIBIReqCpltCallback could be implemented in the user file
   */
}

/**
  * @brief  Target IBI request Complete callback.
  * @param  hi3c : [IN] Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                     for the specified I3C.
  * @retval None
  */
__weak void HAL_I3C_TgtIBIReqCpltCallback(I3C_HandleTypeDef *hi3c)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hi3c);

  /* NOTE : This function Should not be modified, when the callback is needed,
            the HAL_I3C_TgtIBIReqCpltCallback could be implemented in the user file
   */
}

/**
  * @brief  Target Request Dynamic Address callback.
  * @param  hi3c          : [IN] Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                              for the specified I3C.
  * @param  targetPayload : [IN] Parameter indicates the target payload.
  * @retval None
  */
__weak void HAL_I3C_TgtReqDynamicAddrCallback(I3C_HandleTypeDef *hi3c, uint64_t targetPayload)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hi3c);
  UNUSED(targetPayload);

  /* NOTE : This function Should not be modified, when the callback is needed,
            the HAL_I3C_TgtReqDynamicAddrCallback could be implemented in the user file
   */
}

/**
  * @brief  Target Transmission Complete callback.
  * @param  hi3c : [IN] Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                     for the specified I3C.
  * @retval None
  */
__weak void HAL_I3C_TgtTxCpltCallback(I3C_HandleTypeDef *hi3c)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hi3c);

  /* NOTE : This function Should not be modified, when the callback is needed,
            the HAL_I3C_TgtTxCpltCallback could be implemented in the user file
   */
}

/**
  * @brief  Target Reception Complete callback.
  * @param  hi3c : [IN] Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                     for the specified I3C.
  * @retval None
  */
__weak void HAL_I3C_TgtRxCpltCallback(I3C_HandleTypeDef *hi3c)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hi3c);

  /* NOTE : This function Should not be modified, when the callback is needed,
            the HAL_I3C_TgtRxCpltCallback could be implemented in the user file
   */
}

/**
  * @brief  Target Hot join process Complete callback.
  * @param  hi3c           : [IN] Pointer to an I3C_HandleTypeDef structure that contains the configuration
  *                               information for the specified I3C.
  * @param  dynamicAddress : [IN] The returned dynamic address value after the hot join process.
  * @retval None
  */
__weak void HAL_I3C_TgtHotJoinCallback(I3C_HandleTypeDef *hi3c, uint8_t dynamicAddress)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hi3c);
  UNUSED(dynamicAddress);

  /* NOTE : This function Should not be modified, when the callback is needed,
            the HAL_I3C_TgtHotJoinCallback could be implemented in the user file
   */
}

/**
  * @brief  Abort complete callback.
  * @param  hi3c : [IN] Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                     for the specified I3C.
  * @retval None
  */
__weak void HAL_I3C_AbortCpltCallback(I3C_HandleTypeDef *hi3c)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hi3c);

  /* NOTE : This function Should not be modified, when the callback is needed,
            the HAL_I3C_AbortCpltCallback could be implemented in the user file
   */
}

/**
  * @brief  Error callback.
  * @param  hi3c : [IN] Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                     for the specified I3C.
  * @retval None
  */
__weak void HAL_I3C_ErrorCallback(I3C_HandleTypeDef *hi3c)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hi3c);

  /* NOTE : This function Should not be modified, when the callback is needed,
            the HAL_I3C_ErrorCallback could be implemented in the user file
   */
}

/**
  * @brief  This function handles I3C event interrupt request.
  * @param  hi3c : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                      for the specified I3C.
  * @retval None
  */
void HAL_I3C_EV_IRQHandler(I3C_HandleTypeDef *hi3c) /* Derogation MISRAC2012-Rule-8.13 */
{
  uint32_t it_flags   = READ_REG(hi3c->Instance->ISR);
  uint32_t it_sources = READ_REG(hi3c->Instance->IER);

  uint32_t it_masks   = (uint32_t)(it_flags & it_sources);

  /* I3C events treatment */
  if (hi3c->XferISR != NULL)
  {
    hi3c->XferISR(hi3c, it_masks);
  }
}
/**
  * @}
  */

/** @defgroup I3C_Exported_Functions_Group3 Configuration functions.
  * @brief    I3C configuration functions.
  *
@verbatim
 =======================================================================================================================
                                       ##### Configuration functions #####
 =======================================================================================================================
    [..]  This subsection provides a set of functions allowing to configure the I3C instances.

         (+) Call the function HAL_I3C_Ctrl_BusCharacteristicConfig() to modify the controller Bus Characteristics
             after initialize the bus through HAL_I3C_Init.

         (+) Call the function HAL_I3C_Tgt_BusCharacteristicConfig() to modify the target Bus Characteristics
             after initialize the bus through HAL_I3C_Init.

         (+) Call the function HAL_I3C_SetConfigFifo() to set FIFOs configuration (enabled FIFOs and
             threshold level) with the selected parameters in the configuration structure I3C_FifoConfTypeDef.

         (+) Call the function HAL_I3C_Ctrl_Config() to configure the I3C Controller instances with the selected
             parameters in the configuration structure I3C_CtrlConfTypeDef.
             This function is called only when mode is Controller.

         (+) Call the function HAL_I3C_Tgt_Config() to configure the I3C Target instances with the selected
             parameters in the configuration structure I3C_TgtConfTypeDef.
             This function is called only when mode is Target.

         (+) Call the function HAL_I3C_Ctrl_ConfigBusDevices() to configure Hardware device characteristics register
             with Devices capabilities present on the Bus.
             All different characteristics must be fill through structure I3C_DeviceConfTypeDef.
             This function is called only when mode is Controller.

         (+) Call the function HAL_I3C_Ctrl_SetConfigResetPattern() to configure the insertion of the reset pattern
             at the end of a Frame.
         (+) Call the function HAL_I3C_Ctrl_GetConfigResetPattern() to get the current reset pattern configuration

     [..]
       (@) Users must call all above functions after I3C initialization.

@endverbatim
  * @{
  */

/**
  * @brief  Configure the Controller Bus characterics.
  * @param  hi3c       : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @param  pConfig    : [IN]  Pointer to an LL_I3C_CtrlBusConfTypeDef structure contains controller bus configuration.
  * @retval HAL Status :       Value from HAL_StatusTypeDef enumeration.
  */
HAL_StatusTypeDef HAL_I3C_Ctrl_BusCharacteristicConfig(I3C_HandleTypeDef *hi3c,
                                                       const LL_I3C_CtrlBusConfTypeDef *pConfig)
{
  HAL_StatusTypeDef status = HAL_OK;
  uint32_t waveform_value;
  uint32_t timing_value;

  /* Check the I3C handle allocation */
  if (hi3c == NULL)
  {
    status = HAL_ERROR;
  }
  else
  {
    /* Check the instance and the mode parameters */
    assert_param(IS_I3C_ALL_INSTANCE(hi3c->Instance));

    /* Check on user parameters */
    if (pConfig == NULL)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_INVALID_PARAM;
      status = HAL_ERROR;
    }
    /* Check the I3C state and mode */
    else if ((hi3c->State != HAL_I3C_STATE_READY) || (hi3c->Instance != I3CM))
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
      status = HAL_ERROR;
    }
    else
    {
      /* Check the parameters */
      assert_param(IS_I3C_SDAHOLDTIME_VALUE(pConfig->SDAHoldTime));
      assert_param(IS_I3C_WAITTIME_VALUE(pConfig->WaitTime));

      /* Disable the selected I3C peripheral */
      CLEAR_BIT(hi3c->Instance->CR1, I3C_CR1_EN);

      /*----------------- SCL signal waveform configuration : I3C timing register 0 (I3C_TIMINGR0) ------------------ */
      /* Set the controller SCL waveform */
      waveform_value = ((uint32_t)hi3c->Init.CtrlBusCharacteristic.SCLPPLowDuration   << I3C_TIMINGR0_I3CPPSCLL_Pos  |
                       ((uint32_t)hi3c->Init.CtrlBusCharacteristic.SCLPPHighDuration) << I3C_TIMINGR0_I3CPPSCLH_Pos  |
                       ((uint32_t)hi3c->Init.CtrlBusCharacteristic.SCLODLowDuration)  << I3C_TIMINGR0_I3CODSCLL_Pos  |
                       ((uint32_t)hi3c->Init.CtrlBusCharacteristic.SCLODHighDuration) << I3C_TIMINGR0_I3CODSCLH_Pos);
      WRITE_REG(hi3c->Instance->TIMINGR0, waveform_value);

      /*------------------ Timing configuration : I3C timing register 1 (I3C_TIMINGR1) ------------------------------ */
      /* Set SDA hold time, activity state, bus free duration and bus available duration */
      timing_value = ((uint32_t)hi3c->Init.CtrlBusCharacteristic.SCLI2CFSLowDuration   << I3C_TIMINGR1_I2CFSCLL_Pos   |
                      (uint32_t)hi3c->Init.CtrlBusCharacteristic.SCLI2CFSHighDuration  << I3C_TIMINGR1_I2CFSCLH_Pos);

      WRITE_REG(hi3c->Instance->TIMINGR1, timing_value);
      /*------------------ Timing configuration : I3C timing register 2 (I3C_TIMINGR2) ------------------------------ */
      /* Set SDA hold time, activity state, bus free duration and bus available duration */
      timing_value = ((uint32_t)hi3c->Init.CtrlBusCharacteristic.SCLI2CFPSLowDuration  << I3C_TIMINGR2_I2CFPSCLL_Pos  |
                      (uint32_t)hi3c->Init.CtrlBusCharacteristic.SCLI2CFPSHighDuration << I3C_TIMINGR2_I2CFPSCLH_Pos);

      WRITE_REG(hi3c->Instance->TIMINGR2, timing_value);

      /*------------------ Timing configuration : I3C Externed Low Count timing register 2 (I3C_SELCTR) ------------- */
      /* Set SDA hold time, activity state, bus free duration and bus available duration */
      timing_value = ((uint32_t)hi3c->Init.CtrlBusCharacteristic.SCLI3CExternDuration1 << I3C_SELCTR_I3CELCNT1_Pos   |
                      (uint32_t)hi3c->Init.CtrlBusCharacteristic.SCLI3CExternDuration2 << I3C_SELCTR_I3CELCNT2_Pos   |
                      (uint32_t)hi3c->Init.CtrlBusCharacteristic.SCLI3CExternDuration3 << I3C_SELCTR_I3CELCNT3_Pos   |
                      (uint32_t)hi3c->Init.CtrlBusCharacteristic.SCLI3CExternDuration4 << I3C_SELCTR_I3CELCNT4_Pos);

      WRITE_REG(hi3c->Instance->SELCTR, timing_value);

      /*------------------ Timing configuration : I3C SDA timing register (I3C_SHSDTR) ------------------------------ */
      /* Set SDA hold time, activity state, bus free duration and bus available duration */
      timing_value = ((uint32_t)hi3c->Init.CtrlBusCharacteristic.SDAHoldTime);

      WRITE_REG(hi3c->Instance->SHSDTR, timing_value);

      /*------------------ Timing configuration : I3C Bus free timing register (I3C_BFATR) -------------------------- */
      /* Set SDA hold time, activity state, bus free duration and bus available duration */
      timing_value = ((uint32_t)hi3c->Init.CtrlBusCharacteristic.BusFreeDuration);

      WRITE_REG(hi3c->Instance->BFATR, timing_value);
      /* Enable the selected I3C peripheral */
      SET_BIT(hi3c->Instance->CR1, I3C_CR1_EN);
    }
  }

  return status;
}

/**
  * @brief  Configure the target Bus characterics.
  * @param  hi3c       : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @param  pConfig    : [IN]  Pointer to an LL_I3C_TgtBusConfTypeDef structure contains target bus configuration.
  * @retval HAL Status :       Value from HAL_StatusTypeDef enumeration.
  */
HAL_StatusTypeDef HAL_I3C_Tgt_BusCharacteristicConfig(I3C_HandleTypeDef *hi3c,
                                                      const LL_I3C_TgtBusConfTypeDef *pConfig)
{
  HAL_StatusTypeDef status = HAL_OK;

  /* Check the I3C handle allocation */
  if (hi3c == NULL)
  {
    status = HAL_ERROR;
  }
  else
  {
    /* Check on user parameters */
    if (pConfig == NULL)
    {
      hi3c->ErrorCode = 0x00080000U;
      status = HAL_ERROR;
    }
    else
    {
      /* Check the instance and the mode parameters */
      assert_param(IS_I3C_ALL_INSTANCE(hi3c->Instance));

      /* Check the I3C state and mode */
      if ((hi3c->State != HAL_I3C_STATE_READY) || (hi3c->Instance != I3CS))
      {
        hi3c->ErrorCode = 0x00080000U;
        status = HAL_ERROR;
      }
      else
      {
        /*------------------ Timing configuration : I3C control register 1 (I3C_CR1) ------------------_------------ */
        /* Set the number of kernel clocks cycles for the bus available condition time */
        SET_BIT(hi3c->Instance->CR1, hi3c->Init.TgtBusCharacteristic.IdleCntMultDuration);

        /*------------------ Timing configuration : I3C control register 1 (I3C_BITR) ------------------------------ */
        /* Set the number of kernel clocks cycles for the bus available condition time */
        SET_BIT(hi3c->Instance->BITR, hi3c->Init.TgtBusCharacteristic.BusIdleDuration);

        /*------------------ Timing configuration : I3C control register 1 (I3C_BFATR) ------------------------------ */
        /* Set the number of kernel clocks cycles for the bus available condition time */
        SET_BIT(hi3c->Instance->BFATR, hi3c->Init.TgtBusCharacteristic.BusAvailableDuration);

        /*------------------ Timing configuration : I3C control register 1 (I3C_MDSR) ------------------------------ */
        /* Set the number of kernel clocks cycles for the bus available condition time */
        SET_BIT(hi3c->Instance->MDSR, hi3c->Init.TgtBusCharacteristic.MaxReadSpeedDuration  << I3C_MDSR_STMSMDS_Pos | \
                                      hi3c->Init.TgtBusCharacteristic.ClockDataTurnDuration << I3C_MDSR_SCTDTT_Pos);

        SET_BIT(hi3c->Instance->CR1, I3C_CR1_EN);
      }
    }
  }

  return status;
}

/**
  * @brief  Set I3C FIFOs configuration.
  * @param  hi3c       : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @param  pConfig    : [IN]  Pointer to an I3C_FifoConfTypeDef structure contains FIFOs configuration.
  * @retval HAL Status :       Value from HAL_StatusTypeDef enumeration.
  */
HAL_StatusTypeDef HAL_I3C_SetConfigFifo(I3C_HandleTypeDef *hi3c, const I3C_FifoConfTypeDef *pConfig)
{
  HAL_StatusTypeDef status = HAL_OK;
  uint32_t btdr_value;
  uint32_t btdr_mask;

  /* Check the I3C handle */
  if (hi3c == NULL)
  {
    status = HAL_ERROR;
  }
  else
  {
    /* Check on user parameters */
    if (pConfig == NULL)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_INVALID_PARAM;
      status = HAL_ERROR;
    }
    /* Check the I3C state */
    else if (hi3c->State == HAL_I3C_STATE_RESET)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
      status = HAL_ERROR;
    }
    else
    {
      /* Check the instance and the mode parameters */
      assert_param(IS_I3C_ALL_INSTANCE(hi3c->Instance));

      /* Check configuration parameters */
      assert_param(IS_I3C_RESPTHRESHOLD_VALUE(pConfig->RespThreshold));
      assert_param(IS_I3C_CMDEMPTYTHRESHOLD_VALUE(pConfig->CmdEmptyThreshold));
      assert_param(IS_I3C_IBISTATUSTHRESHOLD_VALUE(pConfig->IBIStatusThreshold));
      assert_param(IS_I3C_IBIDATATHRESHOLD_VALUE(pConfig->IBIDataThreshold));

      assert_param(IS_I3C_RXSRATRTHRESHOLD_VALUE(pConfig->RxStartThreshold));
      assert_param(IS_I3C_TXSTARTHRESHOLD_VALUE(pConfig->TxStartThreshold));
      assert_param(IS_I3C_RXBUFFTHRESHOLD_VALUE(pConfig->RxBuffThreshold));
      assert_param(IS_I3C_TXBUFFTHRESHOLD_VALUE(pConfig->TxBuffThreshold));

      /* Set Response, IBI data, IBI status and Command empty threshold */
      btdr_value = (pConfig->CmdEmptyThreshold  << I3C_BTDR0_CETD_Pos  | \
                    pConfig->RespThreshold      << I3C_BTDR0_RTD_Pos   | \
                    pConfig->IBIDataThreshold   << I3C_BTDR0_IBITD_Pos | \
                    pConfig->IBIStatusThreshold << I3C_BTDR0_IBISD_Pos);
      btdr_mask  = (I3C_BTDR0_RTD | I3C_BTDR0_CETD | I3C_BTDR0_IBITD | I3C_BTDR0_IBISD);

      /* Set configuration in the BTDR0 register */
      MODIFY_REG(hi3c->Instance->BTDR0, btdr_mask, btdr_value);

      /* Set Rx start, Tx start, Rx buff and Tx empty buff threshold */
      btdr_value = (pConfig->RxStartThreshold << I3C_BTDR1_RXSTAT_Pos | \
                    pConfig->TxStartThreshold << I3C_BTDR1_TXSTAT_Pos | \
                    pConfig->RxBuffThreshold  << I3C_BTDR1_RXBUF_Pos | \
                    pConfig->TxBuffThreshold  << I3C_BTDR1_TXEBUF_Pos);
      btdr_mask  = (I3C_BTDR1_TXEBUF | I3C_BTDR1_RXBUF | I3C_BTDR1_TXSTAT | I3C_BTDR1_RXSTAT);

      /* Set configuration in the BTDR1 register */
      MODIFY_REG(hi3c->Instance->BTDR1, btdr_mask, btdr_value);
    }
  }

  return status;
}

/**
  * @brief  Set I3C controller configuration.
  * @note   This function is called only when the I3C instance is initialized as controller.
  * @param  hi3c       : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @param  pConfig    : [IN]  Pointer to an I3C_CtrlConfTypeDef structure that contains controller configuration.
  * @retval HAL Status :       Value from HAL_StatusTypeDef enumeration.
  */
HAL_StatusTypeDef HAL_I3C_Ctrl_Config(I3C_HandleTypeDef *hi3c, const I3C_CtrlConfTypeDef *pConfig)
{
  HAL_StatusTypeDef status = HAL_OK;
  uint32_t cr0_value;
  uint32_t cr1_value;

  /* Check the I3C handle */
  if (hi3c == NULL)
  {
    status = HAL_ERROR;
  }
  else
  {
    /* Check the instance and the mode parameters */
    assert_param(IS_I3C_ALL_INSTANCE(hi3c->Instance));

    /* Check on user parameters */
    if (pConfig == NULL)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_INVALID_PARAM;
      status = HAL_ERROR;
    }
    /* Check the I3C state and mode */
    else if ((hi3c->State == HAL_I3C_STATE_RESET) || (hi3c->Instance != I3CM))
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
      status = HAL_ERROR;
    }
    else
    {
      /* Check configuration parameters values */
      assert_param(IS_I3C_DYNAMICADDRESS_VALUE(pConfig->DynamicAddr));
      assert_param(IS_I3C_FUNCTIONALSTATE_VALUE(pConfig->HotJoinAllowed));
      assert_param(IS_I3C_FUNCTIONALSTATE_VALUE(pConfig->I2CSlaveState));
      assert_param(IS_I3C_FUNCTIONALSTATE_VALUE(pConfig->IBAInclude));

      /* Disable the selected I3C peripheral */
      CLEAR_BIT(hi3c->Instance->CR1, I3C_CR1_EN);

      /* Calculate value to be written in CFGR register */
      cr1_value = (((uint32_t)pConfig->HotJoinAllowed << I3C_CR1_HJCTRL_Pos)   |
                   ((uint32_t)pConfig->I2CSlaveState  << I3C_CR1_I2CSPRES_Pos) |
                   ((uint32_t)pConfig->IBAInclude     << I3C_CR1_IBAINC_Pos));

      /* Set hot join acknowledge and high keeper values */
      MODIFY_REG(hi3c->Instance->CR1, I3C_CR1_HJCTRL | I3C_CR1_I2CSPRES | I3C_CR1_IBAINC, cr1_value);

      /* Set dynamic address value */
      cr0_value = (uint32_t)pConfig->DynamicAddr << I3C_CR0_DA_Pos;
      MODIFY_REG(hi3c->Instance->CR0, I3C_CR0_DA, cr0_value);

      /* Validate the controller dynamic address */
      SET_BIT(hi3c->Instance->CR0, I3C_CR0_DAV);

      /* Set Master Mode */
      SET_BIT(hi3c->Instance->CR2, ~I3C_CR2_DOM);

      /* Enable the selected I3C peripheral */
      SET_BIT(hi3c->Instance->CR1, I3C_CR1_EN);
    }
  }

  return status;
}

/**
  * @brief  Set I3C target configuration.
  * @note   This function is called only when the I3C instance is initialized as target.
  * @param  hi3c       : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @param  pConfig    : [IN]  Pointer to an I3C_TgtConfTypeDef structure that contains target configuration.
  * @retval HAL Status :       Value from HAL_StatusTypeDef enumeration.
  */
HAL_StatusTypeDef HAL_I3C_Tgt_Config(I3C_HandleTypeDef *hi3c, const I3C_TgtConfTypeDef *pConfig)
{
  HAL_StatusTypeDef status = HAL_OK;
  uint32_t maxrlr_value = 0U;
  uint32_t bcr_value    = 0U;
  uint32_t mdsr_value   = 0U;
  uint32_t esr_value    = 0U;

  /* Check the I3C handle */
  if (hi3c == NULL)
  {
    status = HAL_ERROR;
  }
  else
  {
    /* Check the instance and the mode parameters */
    assert_param(IS_I3C_ALL_INSTANCE(hi3c->Instance));

    /* Check on user parameters */
    if (pConfig == NULL)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_INVALID_PARAM;
      status = HAL_ERROR;
    }
    /* Check the I3C state and mode */
    else if ((hi3c->State == HAL_I3C_STATE_RESET) || (hi3c->Instance != I3CS))
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
      status = HAL_ERROR;
    }
    else
    {
      /* Check configuration parameters values */
      assert_param(IS_I3C_FUNCTIONALSTATE_VALUE(pConfig->DataTurnAroundDuration));
      assert_param(IS_I3C_FUNCTIONALSTATE_VALUE(pConfig->MaxReadDataSpeed));
      assert_param(IS_I3C_FUNCTIONALSTATE_VALUE(pConfig->MaxWriteDataSpeed));
      assert_param(IS_I3C_FUNCTIONALSTATE_VALUE(pConfig->MIPIIdentifier));
      assert_param(IS_I3C_FUNCTIONALSTATE_VALUE(pConfig->MaxSpeedLimitation));
      assert_param(IS_I3C_FUNCTIONALSTATE_VALUE(pConfig->IBIRequest));
      assert_param(IS_I3C_FUNCTIONALSTATE_VALUE(pConfig->HotJoinRequest));

      assert_param(IS_I3C_FUNCTIONALSTATE_VALUE(pConfig->AdaptMode));

      /* Disable the selected I3C peripheral */
      CLEAR_BIT(hi3c->Instance->CR1, I3C_CR1_EN);

      /* Calculate value to be written in the MDSR register */
      mdsr_value = ((uint32_t)pConfig->MaxReadDataSpeed       << I3C_MDSR_MTSSMDS_Pos |
                    (uint32_t)pConfig->MaxWriteDataSpeed      << I3C_MDSR_STMSMDS_Pos |
                    (uint32_t)pConfig->DataTurnAroundDuration << I3C_MDSR_SCTDTT_Pos);

      /* Set value in MDSR register */
      WRITE_REG(hi3c->Instance->MDSR, mdsr_value);

      /* Calculate value to be written in MAXRLR register */
      maxrlr_value = ((uint32_t)(pConfig->MaxWriteDataSize << I3C_MLR_MWL_Pos) |
                      (uint32_t)(pConfig->MaxReadDataSize  << I3C_MLR_MRL_Pos));

      /* Set max write data size and max read data size in MLR register */
      WRITE_REG(hi3c->Instance->MLR, maxrlr_value);

      /* Set MIPI identifier value in PID1 register */
      MODIFY_REG(hi3c->Instance->PID1, I3C_PID1_SIID, (pConfig->MIPIIdentifier << I3C_PID1_SIID_Pos));

      /* Set identifier value in DCR register */
      MODIFY_REG(hi3c->Instance->CCR, I3C_CCR_DCR, pConfig->Identifier << I3C_CCR_DCR_Pos);

      /* Calculate value to be written in CCR_BCR[1:0] register */
      bcr_value = (((uint32_t)pConfig->MaxSpeedLimitation << I3C_CCR_MDSL_Pos) | \
                   ((uint32_t)pConfig->IBIRequest         << I3C_CCR_IBIRCAP_Pos));

      /* Set control capability, IBI payload support and max speed limitation in BCR register */
      MODIFY_REG(hi3c->Instance->CCR, I3C_CCR_MDSL, bcr_value);

      /* Calculate value to be written in ESR register */
      esr_value = ((uint32_t)pConfig->HotJoinRequest << I3C_ESR_HJEN_Pos | \
                   (uint32_t)pConfig->SirRequest     << I3C_ESR_SIREN_Pos);
      /* Set hot join request in ESR register */
      MODIFY_REG(hi3c->Instance->ESR, I3C_ESR_HJEN | I3C_ESR_SIREN, esr_value);

      /* Enable the selected I3C peripheral */
      SET_BIT(hi3c->Instance->CR1, I3C_CR1_EN);
    }
  }

  return status;
}

/**
  * @brief  Set I3C bus devices configuration.
  * @note   This function is called only when the I3C instance is initialized as controller.
  *         This function can be called by the controller application to help the automatic treatment when target have
  *         capability of IBI and/or Control-Role.
  * @param  hi3c       : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @param  pDesc      : [IN]  Pointer to an I3C_DeviceConfTypeDef descriptor that contains the bus devices
  *                            configurations.
  * @param  nbDevice   : [IN]  Value specifies the number of devices to be treated.
  *                            This parameter must be a number between Min_Data=1U and Max_Data=4U.
  * @retval HAL Status :       Value from HAL_StatusTypeDef enumeration.
  */
HAL_StatusTypeDef HAL_I3C_Ctrl_ConfigBusDevices(I3C_HandleTypeDef           *hi3c,
                                                const I3C_DeviceConfTypeDef *pDesc,
                                                uint8_t                      nbDevice)
{
  HAL_StatusTypeDef status = HAL_OK;
  uint32_t write_value;

  /* Check the I3C handle */
  if (hi3c == NULL)
  {
    status = HAL_ERROR;
  }
  else
  {
    /* Check on user parameters */
    if (pDesc == NULL)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_INVALID_PARAM;
      status = HAL_ERROR;
    }
    /* Check the I3C state and mode */
    else if ((hi3c->State == HAL_I3C_STATE_RESET) || (hi3c->Instance != I3CM))
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
      status = HAL_ERROR;
    }
    else
    {
      /* Check the instance and the mode parameters */
      assert_param(IS_I3C_ALL_INSTANCE(hi3c->Instance));
      assert_param(IS_I3C_MODE(hi3c->Mode));
      assert_param(IS_I3C_DEVICE_VALUE(nbDevice));

      /* Loop on the nbDevice to be treated */
      for (uint32_t index = 0U; index < nbDevice; index++)
      {
        /* Check configuration parameters values */
        assert_param(IS_I3C_DEVICE_VALUE(pDesc[index].DeviceIndex));
        assert_param(IS_I3C_DYNAMICADDRESS_VALUE(pDesc[index].TargetDynamicAddr));
        assert_param(IS_I3C_FUNCTIONALSTATE_VALUE(pDesc[index].IBIAck));
        assert_param(IS_I3C_FUNCTIONALSTATE_VALUE(pDesc[index].CtrlRoleReqAck));
        assert_param(IS_I3C_FUNCTIONALSTATE_VALUE(pDesc[index].CtrlStopTransfer));
        assert_param(IS_I3C_FUNCTIONALSTATE_VALUE(pDesc[index].IBIPayload));

        assert_param(IS_I3C_DYNAMICADDRESS_VALUE(pDesc[index].DeviceType));
        assert_param(IS_I3C_FUNCTIONALSTATE_VALUE(pDesc[index].NackCnt));
        assert_param(IS_I3C_FUNCTIONALSTATE_VALUE(pDesc[index].TargetDynamicAddr));
        assert_param(IS_I3C_FUNCTIONALSTATE_VALUE(pDesc[index].MRReject));
        assert_param(IS_I3C_FUNCTIONALSTATE_VALUE(pDesc[index].SIRReject));
        assert_param(IS_I3C_FUNCTIONALSTATE_VALUE(pDesc[index].IBIWithData));
        assert_param(IS_I3C_FUNCTIONALSTATE_VALUE(pDesc[index].IBIPECEN));
        assert_param(IS_I3C_FUNCTIONALSTATE_VALUE(pDesc[index].TargetStaticAddr));

        /* Set value to be written */
        write_value = (((uint32_t)pDesc[index].DeviceType        << I3C_DATL1R_DEV_Pos)    |
                       ((uint32_t)pDesc[index].NackCnt           << I3C_DATL1R_DNRCNT_Pos) |
                       ((uint32_t)pDesc[index].TargetDynamicAddr << I3C_DATL1R_DDA_Pos)    |
                       ((uint32_t)pDesc[index].MRReject          << I3C_DATL1R_MRREJ_Pos)  |
                       ((uint32_t)pDesc[index].SIRReject         << I3C_DATL1R_SIRREJ_Pos) |
                       ((uint32_t)pDesc[index].IBIWithData       << I3C_DATL1R_IBIWD_Pos)  |
                       ((uint32_t)pDesc[index].IBIPECEN          << I3C_DATL1R_IBIPEN_Pos) |
                       ((uint32_t)pDesc[index].TargetStaticAddr  << I3C_DATL1R_SA_Pos));

        /* Write configuration in the DEVRx register */
        WRITE_REG(hi3c->Instance->DATLR[(pDesc[index].DeviceIndex)], write_value);
      }
    }
  }

  return status;
}


/**
  * @}
  */

/** @defgroup I3C_Exported_Functions_Group4 FIFO Management functions.
  * @brief    I3C FIFO management functions.
  *
@verbatim
 =======================================================================================================================
                                      ##### FIFO Management functions #####
 =======================================================================================================================
    [..]  This subsection provides a set of functions allowing to manage I3C FIFOs.

         (+) Call the function HAL_I3C_FlushAllFifo() to flush the content of all used FIFOs (Control, Status,
             Tx and Rx FIFO).
         (+) Call the function HAL_I3C_FlushTxFifo() to flush only the content of Tx FIFO.
         (+) Call the function HAL_I3C_FlushRxFifo() to flush only the content of Rx FIFO.
         (+) Call the function HAL_I3C_FlushStatusFifo() to flush only the content of Status FIFO.
             This function is called only when mode is controller.
         (+) Call the function HAL_I3C_ClearConfigFifo() to clear the FIFOs configuration and set it to default values.
         (+) Call the function HAL_I3C_GetConfigFifo() to get the current FIFOs configuration (enabled FIFOs and
             threshold level).

         (+) Users must not call all above functions before I3C initialization.

         (+) Users should call Flush APIs after an end of process, before starting a transfer or in case of bus
             failure and error detection.

@endverbatim
  * @{
  */

/**
  * @brief  Flush I3C Tx FIFO content.
  * @param  hi3c       : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @retval HAL Status :       Value from HAL_StatusTypeDef enumeration.
  */
HAL_StatusTypeDef HAL_I3C_FlushTxFifo(I3C_HandleTypeDef *hi3c)
{
  HAL_StatusTypeDef status = HAL_OK;

  /* Check the I3C handle allocation */
  if (hi3c == NULL)
  {
    status = HAL_ERROR;
  }
  else
  {
    /* Check the instance and the mode parameters */
    assert_param(IS_I3C_ALL_INSTANCE(hi3c->Instance));

    /* Check the I3C state */
    if (hi3c->State == HAL_I3C_STATE_RESET)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
      status = HAL_ERROR;
    }
    else
    {
      /* Flush the content of Tx Fifo */
      SET_BIT(hi3c->Instance->RSTR, I3C_RSTR_TXFRST);
    }
  }

  return status;
}

/**
  * @brief  Flush I3C Rx FIFO content.
  * @param  hi3c       : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @retval HAL Status :       Value from HAL_StatusTypeDef enumeration.
  */
HAL_StatusTypeDef HAL_I3C_FlushFifo(I3C_HandleTypeDef *hi3c, uint32_t FlushValue)
{
  HAL_StatusTypeDef status = HAL_OK;
  uint32_t rstr_value = FlushValue;

  /* Check the I3C handle allocation */
  if (hi3c == NULL)
  {
    status = HAL_ERROR;
  }
  else
  {

    /* Check the instance and the mode parameters */
    assert_param(IS_I3C_ALL_INSTANCE(hi3c->Instance));

    /* Check the I3C state */
    if (hi3c->State == HAL_I3C_STATE_RESET)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
      status = HAL_ERROR;
    }
    else
    {
      /* Flush the content of Rx Fifo */
      SET_BIT(hi3c->Instance->RSTR, rstr_value);
    }
  }

  return status;
}

/**
  * @}
  */

/** @defgroup I3C_Exported_Functions_Group5 Controller operational functions.
  * @brief    I3C controller operational functions.
  *
@verbatim
 =======================================================================================================================
                                  ##### Controller operational functions #####
 =======================================================================================================================
    [..]  This subsection provides a set of functions allowing to manage controller I3C operation.

         (+) Call the function HAL_I3C_Ctrl_Transmit() to transmit private data in polling mode.
         (+) Call the function HAL_I3C_Ctrl_Transmit_IT() to transmit private data in interrupt mode.
         (+) Call the function HAL_I3C_Ctrl_Transmit_DMA() to transmit private data in DMA mode.
         (+) Call the function HAL_I3C_Ctrl_Receive() to receive private data in polling mode.
         (+) Call the function HAL_I3C_Ctrl_Receive_IT() to receive private data in interrupt mode.
         (+) Call the function HAL_I3C_Ctrl_Receive_DMA() to receive private data in DMA mode.
         (+) Call the function HAL_I3C_Ctrl_DynAddrAssign() to send a broadcast ENTDAA CCC
             command in polling mode.
         (+) Call the function HAL_I3C_Ctrl_DynAddrAssign_IT() to send a broadcast ENTDAA CCC
             command in interrupt mode.

         (+) Those functions are called only when mode is Controller.

@endverbatim
  * @{
  */

/**
  * @brief  I3C Transmit Argument Command.
  * @param  hi3c       : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @param  pXferData  : [IN]  Pointer to an I3C_XferArgTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @retval HAL Status :       Value from HAL_StatusTypeDef enumeration.
  */
HAL_StatusTypeDef HAL_I3C_TransmitArgument(I3C_HandleTypeDef  *hi3c,
                                           I3C_XferArgTypeDef *pXferData)
{
  uint32_t cmd_value = 0;
  uint32_t cmd_mask  = 0;

  HAL_StatusTypeDef status = HAL_OK;
  
  /* check on the handle */
  if (hi3c == NULL)
  {
    status = HAL_ERROR;
  }
  else
  {
    /* Check the instance and the mode parameters */
    assert_param(IS_I3C_ALL_INSTANCE(hi3c->Instance));
    assert_param(IS_I3C_MODE(hi3c->Mode));

    /* check on the Mode */
    if (hi3c->Instance != I3CM)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
      status = HAL_ERROR;
    }
    /* check on the State */
    else
    {
      if(pXferData->CmdAttr == HAL_I3C_CMD_TRANSARGU)
      {
        /* Set DataLength, Dbyte, CmdAttr value */
        cmd_value = ((pXferData->DataLength << I3C_CMDR_DL_Pos) | \
                     (pXferData->Dbyte      << I3C_CMDR_DB_Pos) | \
                     (pXferData->CmdAttr    << I3C_CMDR_CMDATTR_Pos));
        cmd_mask  = (I3C_CMDR_DL | I3C_CMDR_DB | I3C_CMDR_CMDATTR);

        hi3c->RspStatus = cmd_value;
        /* Send a command  */
        MODIFY_REG(hi3c->Instance->CMDR, cmd_mask, cmd_value);
      }
      else
      {
        status = HAL_ERROR;
      }
    }
  }
  return status;
}

/**
  * @brief  I3C Transmit Command.
  * @param  hi3c       : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @param  pXferData  : [IN]  Pointer to an I3C_XferCmdTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @retval HAL Status :       Value from HAL_StatusTypeDef enumeration.
  */
HAL_StatusTypeDef HAL_I3C_TransmitCommand(I3C_HandleTypeDef *hi3c,
                                           I3C_XferCmdTypeDef *pXferData)
{
  uint32_t cmd_value = 0;
  uint32_t cmd_mask  = 0;
  HAL_StatusTypeDef status = HAL_OK;
  
  /* check on the handle */
  if (hi3c == NULL)
  {
    status = HAL_ERROR;
  }
  else
  {
    /* Check the instance and the mode parameters */
    assert_param(IS_I3C_ALL_INSTANCE(hi3c->Instance));
    assert_param(IS_I3C_MODE(hi3c->Mode));

    /* check on the Mode */
    if (hi3c->Instance == I3CS)
    {
      if(pXferData->CmdAttr == HAL_I3C_CMD_TRANSCMD)
      {
        /* Set  DL, TID, CmdAttr value */
        cmd_value = ((pXferData->DataLength << I3C_CMDR_DL_Pos)    | \
                     (pXferData->Tid        << I3C_CMDR_TID_Pos)   | \
                     (pXferData->CmdAttr    << I3C_CMDR_CMDATTR_Pos));

        cmd_mask  = (I3C_CMDR_DL | I3C_CMDR_TID | I3C_CMDR_CMDATTR);

        /* Set target configuration in the CMDR register */
        MODIFY_REG(hi3c->Instance->CMDR, cmd_mask, cmd_value);
      }
    }
    /* check on the State */
    else if (hi3c->Instance == I3CM)
    {
      if(pXferData->CmdAttr == HAL_I3C_CMD_TRANSCMD)
      {
        /* Set Pec, Toc, RnW, Sdap, Roc, Dap, Speed, DecIndx, CP, CMD, TID, CmdAttr value */
        cmd_value = ((pXferData->Pec << I3C_CMDR_PEC_Pos) | (pXferData->Toc     << I3C_CMDR_TOC_Pos)     | \
                     (pXferData->RnW << I3C_CMDR_RNW_Pos) | (pXferData->Sdap    << I3C_CMDR_SDAP_Pos)    | \
                     (pXferData->Roc << I3C_CMDR_ROC_Pos) | (pXferData->Speed   << I3C_CMDR_SPEED_Pos)   | \
                     (pXferData->Dap << I3C_CMDR_DBP_Pos) | (pXferData->DevIndx << I3C_CMDR_DEVINDX_Pos) | \
                     (pXferData->CP  << I3C_CMDR_CP_Pos)  | (pXferData->Cmd     << I3C_CMDR_CP_Pos)      | \
                     (pXferData->Tid << I3C_CMDR_TID_Pos) | (pXferData->CmdAttr << I3C_CMDR_CMDATTR_Pos));

        cmd_mask  = (I3C_CMDR_PEC | I3C_CMDR_TOC   | I3C_CMDR_RNW     | I3C_CMDR_SDAP | I3C_CMDR_ROC | \
                     I3C_CMDR_DBP | I3C_CMDR_SPEED | I3C_CMDR_DEVINDX | I3C_CMDR_CP   | I3C_CMDR_CMD | \
                     I3C_CMDR_TID | I3C_CMDR_CMDATTR);

        /* Set control configuration in the CMDR register */
        MODIFY_REG(hi3c->Instance->CMDR, cmd_mask, (cmd_value | I3C_CMDR_ROC));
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
  }
  return status;
}

/**
  * @brief  I3C Short Data Argument Command.
  * @param  hi3c       : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @param  pXferData  : [IN]  Pointer to an I3C_ShortDataArguTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @retval HAL Status :       Value from HAL_StatusTypeDef enumeration.
  */
HAL_StatusTypeDef HAL_I3C_ShortDataArgument(I3C_HandleTypeDef       *hi3c,
                                           I3C_ShortDataArguTypeDef *pXferData)
{
  uint32_t cmd_value = 0;
  uint32_t cmd_mask  = 0;
  HAL_StatusTypeDef status = HAL_OK;
  
  /* check on the handle */
  if (hi3c == NULL)
  {
    status = HAL_ERROR;
  }
  else
  {
    /* Check the instance and the mode parameters */
    assert_param(IS_I3C_ALL_INSTANCE(hi3c->Instance));
    assert_param(IS_I3C_MODE(hi3c->Mode));

    /* check on the Mode */
    if (hi3c->Instance != I3CM)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
      status = HAL_ERROR;
    }
    /* check on the State */
    else
    {
      if(pXferData->CmdAttr == HAL_I3C_CMD_SDATAARGU)
      {
        /* Set ByteStrb, DataByte0, DataByte1, DataByte2, CmdAttr value */
        cmd_value = ((pXferData->ByteStrb  << I3C_CMDR_BYTESTRB_Pos)  | (pXferData->DataByte0 << I3C_CMDR_DATABYTE0_Pos) | \
                     (pXferData->DataByte1 << I3C_CMDR_DATABYTE1_Pos) | (pXferData->DataByte2 << I3C_CMDR_DATABYTE2_Pos) | \
                     (pXferData->CmdAttr   << I3C_CMDR_CMDATTR_Pos));
        cmd_mask  = (I3C_CMDR_BYTESTRB | I3C_CMDR_DATABYTE0 | I3C_CMDR_DATABYTE1 | I3C_CMDR_DATABYTE2 | I3C_CMDR_CMDATTR);

        /* Set configuration in the CMDR register */
        MODIFY_REG(hi3c->Instance->CMDR, cmd_mask, cmd_value);
      }
      else
      {
        status = HAL_ERROR;
      }
    }
  }
  return status;
}

/**
  * @brief  I3C Address Assgin Command.
  * @param  hi3c       : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @param  pXferData  : [IN]  Pointer to an I3C_AddrAssiCmdTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @retval HAL Status :       Value from HAL_StatusTypeDef enumeration.
  */
HAL_StatusTypeDef HAL_I3C_AddresAssginCommand(I3C_HandleTypeDef       *hi3c,
                                              I3C_AddrAssiCmdTypeDef  *pXferData)
{
  uint32_t cmd_value = 0;
  HAL_StatusTypeDef status = HAL_OK;
  
  /* check on the handle */
  if (hi3c == NULL)
  {
    status = HAL_ERROR;
  }
  else
  {
    /* Check the instance and the mode parameters */
    assert_param(IS_I3C_ALL_INSTANCE(hi3c->Instance));
    assert_param(IS_I3C_MODE(hi3c->Mode));

    /* check on the Mode */
    if (hi3c->Instance != I3CM)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
      status = HAL_ERROR;
    }
    /* check on the State */
    else
    {
      if(pXferData->CmdAttr == HAL_I3C_CMD_ADDRCMD)
      {
        /* Set Tid, Cmd, DevIndx, DevCnt, Roc, CmdAttr value */
        cmd_value = ((pXferData->Tid     << I3C_CMDR_TID_Pos)         | \
                     (pXferData->Cmd     << I3C_CMDR_CMD_Pos)         | \
                     (pXferData->DevIndx << I3C_CMDR_DEVINDX_Pos)     | \
                     (pXferData->DevCnt  << I3C_CMDR_DEVCOUNT_Pos)    | \
                     (pXferData->Roc     << I3C_CMDR_ROC_Pos)         | \
                     (pXferData->Toc     << I3C_CMDR_TOC_Pos)         | \
                     (pXferData->CmdAttr << I3C_CMDR_CMDATTR_Pos));

        /* Set configuration in the CMDR register */
        hi3c->CmdValue = (cmd_value | I3C_CMDR_ROC);
      }
      else
      {
        status = HAL_ERROR;
      }
    }
  }
  return status;
}

/**
  * @brief  I3C Control handler hot join.
  * @param  hi3c       : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @param  timeout    : [IN]  Timeout duration in millisecond.
  * @retval HAL Status :       Value from HAL_StatusTypeDef enumeration.
  */
HAL_StatusTypeDef HAL_I3C_Ctrl_Handler_HotJoin(I3C_HandleTypeDef *hi3c, uint32_t timeout)
{
  uint32_t tickstart = 0U;
  HAL_StatusTypeDef status = HAL_OK;

  /* Init tickstart for timeout management */
  tickstart = HAL_GetTick();

  while(READ_BIT(hi3c->Instance->BSR0, I3C_BSR0_IBISCNT) == 0U)
  {
    /* Check for the Timeout */
    if (timeout != HAL_MAX_DELAY)
    {
      if (((HAL_GetTick() - tickstart) > timeout) || (timeout == 0U))
      {
        hi3c->ErrorCode = HAL_I3C_ERROR_TIMEOUT;
        status          = HAL_TIMEOUT;
        hi3c->State     = HAL_I3C_STATE_BUSY_HJ;

        break;
      }
    }
  }
  if (status == HAL_OK)
  {
    hi3c->IbiValue = hi3c->Instance->IBIR;
    if (((hi3c->IbiValue >> 9U) & 0xFF) == 0x02)
    {
      status          = HAL_OK;
      hi3c->State     = HAL_I3C_STATE_READY;
    }
    else
    {
      status          = HAL_ERROR;
      hi3c->State     = HAL_I3C_STATE_BUSY_HJ;
    }
  }

  return status;
}

/**
  * @brief  I3C Control handler hot join interrupt.
  * @param  hi3c       : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @retval HAL Status :       Value from HAL_StatusTypeDef enumeration.
  */
HAL_StatusTypeDef HAL_I3C_Ctrl_Handler_HotJoin_IT(I3C_HandleTypeDef *hi3c)
{
  HAL_I3C_StateTypeDef handle_state;
  HAL_StatusTypeDef status = HAL_OK;

  /* check on the handle */
  if (hi3c == NULL)
  {
    status = HAL_ERROR;
  }
  else
  {
    /* Check the instance and the mode parameters */
    assert_param(IS_I3C_ALL_INSTANCE(hi3c->Instance));

    /* Get I3C handle state */
    handle_state = hi3c->State;

    /* Check on the Mode */
    if (hi3c->Instance != I3CM)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
      status = HAL_ERROR;
    }
    /* check on the State */
    else if (handle_state != HAL_I3C_STATE_READY)
    {
      status = HAL_BUSY;
    }

    if (status == HAL_OK)
    {
      /* Update handle parameters */
      hi3c->ErrorCode = HAL_I3C_ERROR_NONE;
      hi3c->State     = HAL_I3C_STATE_BUSY_HJ;
      hi3c->XferISR   = I3C_Ctrl_HotJoin_ISR;

      /* Enable IBI end and error interrupts */
      SET_BIT(hi3c->Instance->IER, I3C_IER_IBITSIGIE);
      SET_BIT(hi3c->Instance->SER, I3C_SER_IBITSEN);
    }
  }

  return status;
}
/**
  * @brief  Controller private write in polling mode.
  * @param  hi3c       : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @param  pXferData  : [IN]  Pointer to an I3C_XferTypeDef structure that contains required transmission buffers
  *                            (control buffer, data buffer and status buffer).
  * @param  timeout    : [IN]  Timeout duration in millisecond.
  * @retval HAL Status :       Value from HAL_StatusTypeDef enumeration.
  */
HAL_StatusTypeDef HAL_I3C_Ctrl_Transmit(I3C_HandleTypeDef   *hi3c,
                                        I3C_XferTypeDef     *pXferData,
                                        uint32_t             timeout)
{
  uint32_t tickstart;
  HAL_StatusTypeDef status = HAL_OK;
  HAL_I3C_StateTypeDef handle_state;

  /* check on the handle */
  if (hi3c == NULL)
  {
    status = HAL_ERROR;
  }
  else
  {
    /* Check the instance and the mode parameters */
    assert_param(IS_I3C_ALL_INSTANCE(hi3c->Instance));
    assert_param(IS_I3C_MODE(hi3c->Mode));

    /* Get I3C handle state */
    handle_state = hi3c->State;

    /* Check on user parameters */
    if ((pXferData == NULL) ||
        ((hi3c->TxXferCount != 0U) && (pXferData->TxBuf.pBuffer == NULL)))
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_INVALID_PARAM;
      status = HAL_ERROR;
    }
    /* check on the Mode */
    else if (hi3c->Instance != I3CM)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
      status = HAL_ERROR;
    }
    /* check on the State */
    else if (handle_state != HAL_I3C_STATE_READY)
    {
      status = HAL_BUSY;
    }
    else
    {
      /* Set handle transfer parameters */
      hi3c->ErrorCode     = HAL_I3C_ERROR_NONE;
      hi3c->State         = HAL_I3C_STATE_BUSY_TX;
      hi3c->pXferData     = pXferData;
      hi3c->TxXferSize    = pXferData->TxBuf.Size;
      hi3c->TxXferCount   = pXferData->TxBuf.Size;

      /* Set word treatment function pointer */
      hi3c->ptrTxFunc = &I3C_TransmitWordTreatment;

      /* Init tickstart for timeout management */
      tickstart = HAL_GetTick();

      while ((hi3c->TxXferCount > 0))
      {
        I3C_TransmitWordTreatment(hi3c);

        /* Check for the timeout */
        if (timeout != HAL_MAX_DELAY)
        {
          if (((HAL_GetTick() - tickstart) > timeout) || (timeout == 0U))
          {
            hi3c->ErrorCode = HAL_I3C_ERROR_TIMEOUT;
            status = HAL_TIMEOUT;

            break;
          }
        }
      }
      if ((hi3c->CmdValue & I3C_CMDR_ROC) == I3C_CMDR_ROC)
      {
        while (READ_BIT(hi3c->Instance->BSR0, I3C_BSR0_RBBLR) == RESET)
        {
          /* Check for the timeout */
          if (timeout != HAL_MAX_DELAY)
          {
            if (((HAL_GetTick() - tickstart) > timeout) || (timeout == 0U))
            {
              hi3c->ErrorCode = HAL_I3C_ERROR_TIMEOUT;
              status = HAL_TIMEOUT;

              break;
            }
          }
        }
        hi3c->RspValue = hi3c->Instance->RSPR;

        if ((hi3c->RspValue & I3C_RSPR_ERRSTS) != 0U)
        {
          hi3c->ErrorCode = HAL_I3C_ERROR_RESPONSE;
          status = HAL_ERROR;
        }
      }

      /* At the end of Tx process update state to Previous state */
      hi3c->State = HAL_I3C_STATE_READY;
    }
  }

  return status;
}

/**
  * @brief  Controller private write in interrupt mode.
  * @param  hi3c       : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @param  pXferData  : [IN]  Pointer to an I3C_XferTypeDef structure that contains required transmission buffers
  *                            (control buffer, data buffer and status buffer).
  * @retval HAL Status :       Value from HAL_StatusTypeDef enumeration.
  */
HAL_StatusTypeDef HAL_I3C_Ctrl_Transmit_IT(I3C_HandleTypeDef   *hi3c, I3C_XferTypeDef     *pXferData)
{
  HAL_I3C_StateTypeDef handle_state;
  HAL_StatusTypeDef status = HAL_OK;

  /* check on the handle */
  if (hi3c == NULL)
  {
    status = HAL_ERROR;
  }
  else
  {
    /* Check the instance and the mode parameters */
    assert_param(IS_I3C_ALL_INSTANCE(hi3c->Instance));
    assert_param(IS_I3C_MODE(hi3c->Mode));

    /* Get I3C handle state */
    handle_state = hi3c->State;

    /* Check on user parameters */
    if ((pXferData == NULL) ||
        ((hi3c->TxXferCount != 0U) && (pXferData->TxBuf.pBuffer == NULL)))
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_INVALID_PARAM;
      status = HAL_ERROR;
    }
    /* check on the Mode */
    else if (hi3c->Instance != I3CM)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
      status = HAL_ERROR;
    }
    /* check on the State */
    else if (handle_state != HAL_I3C_STATE_READY)
    {
      status = HAL_BUSY;
    }
    else
    {
      /* Set handle transfer parameters */
      hi3c->ErrorCode     = HAL_I3C_ERROR_NONE;
      hi3c->pXferData     = pXferData;
      hi3c->TxXferSize    = pXferData->TxBuf.Size;
      hi3c->TxXferCount   = pXferData->TxBuf.Size;
      hi3c->State         = HAL_I3C_STATE_BUSY_TX;
      hi3c->XferISR       = I3C_Ctrl_Tx_ISR;

      /* Set word treatment function pointer */
      hi3c->ptrTxFunc = &I3C_TransmitWordTreatment;

      /* Note : The I3C interrupts must be enabled after unlocking current process to avoid the risk
      of I3C interrupt handle execution before current process unlock */

      /* Enable Tx process interrupts */
      hi3c->Instance->SER |= (I3C_SER_TXTSEN   | I3C_SER_TESEN   | I3C_SER_RQRSEN);
      hi3c->Instance->IER |= (I3C_IER_TXTSIGIE | I3C_IER_TESIGIE | I3C_IER_RQRSIGIE);
    }
  }

  return status;
}

#if defined(HAL_DMA_MODULE_ENABLED)
/**
  * @brief  Controller private write in DMA mode.
  * @param  hi3c       : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @param  pXferData  : [IN]  Pointer to an I3C_XferTypeDef structure that contains required transmission buffers
  *                            (control buffer, data buffer and status buffer).
  * @retval HAL Status :       Value from HAL_StatusTypeDef enumeration.
  */
HAL_StatusTypeDef HAL_I3C_Ctrl_Transmit_DMA(I3C_HandleTypeDef   *hi3c,
                                            I3C_XferTypeDef     *pXferData)
{
  HAL_StatusTypeDef tx_dma_status = HAL_OK;
  HAL_I3C_StateTypeDef handle_state;
  HAL_StatusTypeDef status = HAL_OK;
  uint32_t size_align_word;

  /* check on the handle */
  if (hi3c == NULL)
  {
    status = HAL_ERROR;
  }
  else
  {
    /* Check the instance and the mode parameters */
    assert_param(IS_I3C_ALL_INSTANCE(hi3c->Instance));
    assert_param(IS_I3C_MODE(hi3c->Mode));

    /* Get I3C handle state */
    handle_state = hi3c->State;

    /* Check on user parameters */
    if ((pXferData == NULL) ||
        ((hi3c->TxXferCount != 0U) && (pXferData->TxBuf.pBuffer == NULL)))
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_INVALID_PARAM;
      status = HAL_ERROR;
    }
    /* Check on hdmatx and hdmacr handle */
    else if (hi3c->hdmatx == NULL)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_DMA_PARAM;
      status = HAL_ERROR;
    }
    /* check on the Mode */
    else if (hi3c->Instance != I3CM)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
      status = HAL_ERROR;
    }
    /* check on the State */
    else if ((handle_state != HAL_I3C_STATE_READY) && (handle_state != HAL_I3C_STATE_LISTEN))
    {
      status = HAL_BUSY;
    }
    else
    {
      /* Set handle transfer parameters */
      hi3c->ErrorCode     = HAL_I3C_ERROR_NONE;
      hi3c->XferISR       = I3C_Ctrl_Tx_DMA_ISR;
      hi3c->TxXferCount   = pXferData->TxBuf.Size;
      hi3c->pXferData     = pXferData;
      hi3c->State         = HAL_I3C_STATE_BUSY_TX;

      /*------------------------------------ I3C DMA channel for the Tx Data -----------------------------------------*/
      /* Check if Tx counter different from zero */
      if (hi3c->TxXferCount != 0U)
      {
        if(hi3c->hdmatx->hdmax != NULL)
        {
          /* Set the I3C DMA transfer complete callback */
          hi3c->hdmatx->hdmax->XferCpltCallback            = I3C_DMAXDataTransmitCplt;

          /* Set the DMA error callback */
          hi3c->hdmatx->hdmax->XferErrorCallback           = I3C_DMAXError;

        /* Set the unused DMA callbacks to NULL */
          hi3c->hdmatx->hdmax->XferAbortCallback           = NULL;
          hi3c->hdmatx->hdmax->XferBlockCpltCallback       = NULL;
          hi3c->hdmatx->hdmax->XferDstTranCpltCallback     = NULL;
        }
        else
        {
          /* Set the I3C DMA Destination transaction complete callback */

          /* Set the I3C DMA transfer complete callback */
          hi3c->hdmatx->hdmah->XferCpltCallback            = I3C_DMAHDataTransmitCplt;
          /* Set the DMA error callback */
          hi3c->hdmatx->hdmah->XferErrorCallback           = I3C_DMAHError;

        /* Set the unused DMA callbacks to NULL */
          hi3c->hdmatx->hdmah->XferAbortCallback           = NULL;
          hi3c->hdmatx->hdmah->XferBlockCpltCallback       = NULL;
          hi3c->hdmatx->hdmah->XferHalfBlockCpltCallback   = NULL;
          hi3c->hdmatx->hdmah->XferDstTranCpltCallback     = NULL;
        }
        /* assert that DMA source and destination width are configured in word */
        assert_param(IS_I3C_DMASOURCEWORD_VALUE(hi3c->hdmatx->Init.SrcDataWidth));
        assert_param(IS_I3C_DMADESTINATIONWORD_VALUE(hi3c->hdmatx->Init.DestDataWidth));

        /* Check to align data size in words */
        if ((hi3c->pXferData->TxBuf.Size % 4U) == 0U)
        {
          /* Keep the same size */
          size_align_word = (hi3c->pXferData->TxBuf.Size) / 4;
        }
        else
        {
          /* Modify size to be multiple of 4 */
          size_align_word = (hi3c->pXferData->TxBuf.Size) / 4 + 1;
        }

        /* Enable the Tx data DMA channel */
        tx_dma_status = HAL_DMA_Start_IT(hi3c->hdmatx, (uint32_t)hi3c->pXferData->TxBuf.pBuffer,
                                         (uint32_t)&hi3c->Instance->DR, size_align_word);
      }

      /* Check if DMA process is well started */
      if (tx_dma_status == HAL_OK)
      {
        /* Note : The I3C interrupts must be enabled after unlocking current process to avoid the risk
        of I3C interrupt handle execution before current process unlock */

        /* Enable Tx process interrupts */
        hi3c->Instance->SER |= (I3C_SER_TESEN   | I3C_SER_RQRSEN);
        hi3c->Instance->IER |= (I3C_IER_TESIGIE | I3C_IER_RQRSIGIE);

        /* Check if Tx counter different from zero */
        if (hi3c->TxXferCount != 0U)
        {
          /* Update the number of remaining data bytes */
          hi3c->TxXferCount = 0U;

          /* Enable Tx data DMA Request */
          hi3c->Instance->CR1 |= I3C_CR1_DMAEN;
        }
      }
      else
      {
        /* Set callback to NULL if DMA started */
        if (HAL_DMA_Abort(hi3c->hdmatx) == HAL_OK)
        {
          if (hi3c->hdmatx->hdmax != NULL)
          {
            hi3c->hdmatx->hdmax->XferCpltCallback = NULL;
            hi3c->hdmatx->hdmax->XferErrorCallback = NULL;
          }
          else
          {
            hi3c->hdmatx->hdmah->XferCpltCallback = NULL;
            hi3c->hdmatx->hdmah->XferErrorCallback = NULL;
          }
        }

        hi3c->ErrorCode = HAL_I3C_ERROR_DMA;
        status = HAL_ERROR;
      }
    }
  }

  return status;
}
#endif /* HAL_DMA_MODULE_ENABLED */

/**
  * @brief  Controller private read in polling mode.
  * @param  hi3c       : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @param  pXferData  : [IN]  Pointer to an I3C_XferTypeDef structure that contains required reception buffers
  *                            (control buffer, data buffer and status buffer).
  * @param  timeout    : [IN]  Timeout duration in millisecond.
  * @retval HAL Status :       Value from HAL_StatusTypeDef enumeration.
  */
HAL_StatusTypeDef HAL_I3C_Ctrl_Receive(I3C_HandleTypeDef   *hi3c,
                                       I3C_XferTypeDef     *pXferData,
                                       uint32_t             timeout)
{
  uint32_t tickstart;
  HAL_StatusTypeDef status = HAL_OK;
  HAL_I3C_StateTypeDef handle_state;

  /* check on the handle */
  if (hi3c == NULL)
  {
    status = HAL_ERROR;
  }
  else
  {
    /* Check the instance and the mode parameters */
    assert_param(IS_I3C_ALL_INSTANCE(hi3c->Instance));
    assert_param(IS_I3C_MODE(hi3c->Mode));

    /* Get I3C handle state */
    handle_state = hi3c->State;

    /* Check on user parameters */
    if ((pXferData == NULL) || (pXferData->RxBuf.pBuffer == NULL))
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_INVALID_PARAM;
      status = HAL_ERROR;
    }
    /* check on the Mode */
    else if (hi3c->Instance != I3CM)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
      status = HAL_ERROR;
    }
    /* check on the State */
    else if (handle_state != HAL_I3C_STATE_READY)
    {
      status = HAL_BUSY;
    }
    else
    {
      /* Set handle transfer parameters */
      hi3c->ErrorCode     = HAL_I3C_ERROR_NONE;
      hi3c->State         = HAL_I3C_STATE_BUSY_RX;
      hi3c->pXferData     = pXferData;
      hi3c->RxXferCount   = hi3c->pXferData->RxBuf.Size;

      /* Init tickstart for timeout management */
      tickstart = HAL_GetTick();

      /* Do while until receive complete or timeout */
      while (hi3c->RxXferCount > 0U)
      {
        I3C_ReceiveWordTreatment(hi3c);

        /* Check for the timeout */
        if (timeout != HAL_MAX_DELAY)
        {
          if (((HAL_GetTick() - tickstart) > timeout) || (timeout == 0U))
          {
            hi3c->ErrorCode = HAL_I3C_ERROR_TIMEOUT;
            status = HAL_TIMEOUT;

            break;
          }
        }
      }

      /* At the end of Rx process update state to Previous state */
      /* Set state to ready */
      hi3c->State = HAL_I3C_STATE_READY;
    }
  }

  return status;
}

/**
  * @brief  Controller private read in interrupt mode.
  * @param  hi3c       : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @param  pXferData  : [IN]  Pointer to an I3C_XferTypeDef structure that contains required reception buffers
  *                            (control buffer, data buffer and status buffer).
  * @retval HAL Status :       Value from HAL_StatusTypeDef enumeration.
  */
HAL_StatusTypeDef HAL_I3C_Ctrl_Receive_IT(I3C_HandleTypeDef   *hi3c,
                                          I3C_XferTypeDef     *pXferData)
{
  HAL_I3C_StateTypeDef handle_state;
  HAL_StatusTypeDef status = HAL_OK;

  /* check on the handle */
  if (hi3c == NULL)
  {
    status = HAL_ERROR;
  }
  else
  {
    /* Check the instance and the mode parameters */
    assert_param(IS_I3C_ALL_INSTANCE(hi3c->Instance));
    assert_param(IS_I3C_MODE(hi3c->Mode));

    /* Get I3C handle state */
    handle_state = hi3c->State;

    /* Check on user parameters */
    if ((pXferData == NULL) || (pXferData->RxBuf.pBuffer == NULL))
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_INVALID_PARAM;
      status = HAL_ERROR;
    }
    /* check on the Mode */
    else if (hi3c->Instance != I3CM)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
      status = HAL_ERROR;
    }
    /* check on the State */
    else if (handle_state != HAL_I3C_STATE_READY)
    {
      status = HAL_BUSY;
    }
    else
    {
      /* Set handle transfer parameters */
      hi3c->ErrorCode     = HAL_I3C_ERROR_NONE;
      hi3c->pXferData     = pXferData;
      hi3c->RxXferCount   = hi3c->pXferData->RxBuf.Size;
      hi3c->State         = HAL_I3C_STATE_BUSY_RX;
      hi3c->XferISR       = I3C_Ctrl_Rx_ISR;

      /* Set word treatment function pointer */
      hi3c->ptrRxFunc = &I3C_ReceiveWordTreatment;

      /* Note : The I3C interrupts must be enabled after unlocking current process to avoid the risk
      of I3C interrupt handle execution before current process unlock */

      /* Enable Rx process interrupts */
      hi3c->Instance->SER |= (I3C_SER_RXTSEN   | I3C_SER_TESEN   | I3C_SER_RQRSEN);
      hi3c->Instance->IER |= (I3C_IER_RXTSIGIE | I3C_IER_TESIGIE | I3C_IER_RQRSIGIE);

    }
  }

  return status;
}

#if defined(HAL_DMA_MODULE_ENABLED)
/**
  * @brief  Controller private read in DMA mode.
  * @param  hi3c       : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @param  pXferData  : [IN]  Pointer to an I3C_XferTypeDef structure that contains required reception buffers
  *                            (control buffer, data buffer and status buffer).
  * @retval HAL Status :       Value from HAL_StatusTypeDef enumeration.
  */
HAL_StatusTypeDef HAL_I3C_Ctrl_Receive_DMA(I3C_HandleTypeDef   *hi3c,
                                           I3C_XferTypeDef     *pXferData)
{
  HAL_StatusTypeDef rx_dma_status = HAL_OK;
  HAL_I3C_StateTypeDef handle_state;
  HAL_StatusTypeDef status = HAL_OK;
  uint32_t size_align_word;

  /* check on the handle */
  if (hi3c == NULL)
  {
    status = HAL_ERROR;
  }
  else
  {
    /* Check the instance and the mode parameters */
    assert_param(IS_I3C_ALL_INSTANCE(hi3c->Instance));
    assert_param(IS_I3C_MODE(hi3c->Mode));

    /* Get I3C handle state */
    handle_state = hi3c->State;

    /* Check on user parameters */
    if ((pXferData == NULL) || (pXferData->RxBuf.pBuffer == NULL))
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_INVALID_PARAM;
      status = HAL_ERROR;
    }
    /* Check on hdmarx and hdmacr handle */
    else if (hi3c->hdmarx == NULL)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_DMA_PARAM;
      status = HAL_ERROR;
    }
    /* check on the Mode */
    else if (hi3c->Instance != I3CM)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
      status = HAL_ERROR;
    }
    /* check on the State */
    else if (handle_state != HAL_I3C_STATE_READY)
    {
      status = HAL_BUSY;
    }
    else
    {
      /* Set handle transfer parameters */
      hi3c->ErrorCode     = HAL_I3C_ERROR_NONE;
      hi3c->pXferData     = pXferData;
      hi3c->RxXferCount   = hi3c->pXferData->RxBuf.Size;
      hi3c->State         = HAL_I3C_STATE_BUSY_RX;
      hi3c->XferISR       = I3C_Ctrl_Rx_DMA_ISR;

      /*------------------------------------ I3C DMA channel for the Rx Data -----------------------------------------*/
      /* Check if Rx counter different from zero */
      if (hi3c->RxXferCount != 0U)
      {
        if(hi3c->hdmarx->hdmax != NULL)
        {
          /* Set the I3C DMA transfer complete callback */
          hi3c->hdmarx->hdmax->XferCpltCallback            = I3C_DMAXDataReceiveCplt;

          /* Set the DMA error callback */
          hi3c->hdmarx->hdmax->XferErrorCallback           = I3C_DMAXError;

          /* Set the unused DMA callbacks to NULL */
          hi3c->hdmarx->hdmax->XferAbortCallback           = NULL;
          hi3c->hdmarx->hdmax->XferBlockCpltCallback       = NULL;
          hi3c->hdmarx->hdmax->XferDstTranCpltCallback     = NULL;
        }
        else
        {
          /* Set the I3C DMA transfer complete callback */
          hi3c->hdmarx->hdmah->XferCpltCallback            = I3C_DMAHDataReceiveCplt;
          /* Set the DMA error callback */
          hi3c->hdmarx->hdmah->XferErrorCallback           = I3C_DMAHError;

          /* Set the unused DMA callbacks to NULL */
          hi3c->hdmarx->hdmah->XferAbortCallback           = NULL;
          hi3c->hdmarx->hdmah->XferBlockCpltCallback       = NULL;
          hi3c->hdmarx->hdmah->XferHalfBlockCpltCallback   = NULL;
          hi3c->hdmarx->hdmah->XferDstTranCpltCallback     = NULL;
        }

        /* assert that DMA source and destination width are configured in word */
        assert_param(IS_I3C_DMASOURCEWORD_VALUE(hi3c->hdmarx->Init.SrcDataWidth));
        assert_param(IS_I3C_DMADESTINATIONWORD_VALUE(hi3c->hdmarx->Init.DestDataWidth));

        /* Check to align data size in words */
        if ((hi3c->pXferData->RxBuf.Size % 4U) == 0U)
        {
          /* Modify size to be multiple of 4 */
          size_align_word = (hi3c->pXferData->RxBuf.Size) / 4U;
        }
        else
        {
          /* Keep the same size */
          size_align_word = (hi3c->pXferData->RxBuf.Size) / 4U + 1;
        }

        /* Enable the Rx data DMA channel */
        rx_dma_status = HAL_DMA_Start_IT(hi3c->hdmarx, (uint32_t)&hi3c->Instance->DR,
                                         (uint32_t)hi3c->pXferData->RxBuf.pBuffer, size_align_word);
      }

      /* Check if DMA process is well started */
      if (rx_dma_status == HAL_OK)
      {
        /* Note : The I3C interrupts must be enabled after unlocking current process to avoid the risk
        of I3C interrupt handle execution before current process unlock */

        /* Enable Rx process interrupts */
        SET_BIT(hi3c->Instance->IER, I3C_IER_TESIGIE | I3C_IER_RQRSIGIE);
        SET_BIT(hi3c->Instance->SER, I3C_SER_TESEN   | I3C_SER_RQRSEN);

        /* Check if Rx counter different from zero */
        if (hi3c->RxXferCount != 0U)
        {
          /* Update the number of remaining data bytes */
          hi3c->RxXferCount = 0U;

          /* Enable Rx data DMA Request */
          SET_BIT(hi3c->Instance->CR1, I3C_CR1_DMAEN);
        }
      }
      else
      {
        /* Set callback to NULL if DMA started */
        if (HAL_DMA_Abort(hi3c->hdmarx) == HAL_OK)
        {
          if (hi3c->hdmarx->hdmax)
          {
            hi3c->hdmarx->hdmax->XferCpltCallback = NULL;
            hi3c->hdmarx->hdmax->XferErrorCallback = NULL;
          }
          else
          {
            hi3c->hdmarx->hdmah->XferCpltCallback = NULL;
            hi3c->hdmarx->hdmah->XferErrorCallback = NULL;
          }
        }

        hi3c->ErrorCode = HAL_I3C_ERROR_DMA;
        status = HAL_ERROR;
      }
    }
  }

  return status;
}
#endif /* HAL_DMA_MODULE_ENABLED */

/**
  * @brief  Controller IBI request interrupt.
  * @note   This functipn @ref HAL_I3C_Start_Timing_for_Tgt() must be called before puya i3c target address assign.
  * @param  hi3c           : [IN]     Pointer to an I3C_HandleTypeDef structure that contains the configuration
  *                                   information for the specified I3C.
  * @param  timeout        : [IN]     Timeout duration in millisecond.
  * @retval HAL Status     :          Value from HAL_StatusTypeDef enumeration.
  */
HAL_StatusTypeDef HAL_I3C_Ctrl_IBIReq_IT(I3C_HandleTypeDef  *hi3c)
{
  HAL_StatusTypeDef status = HAL_OK;
  HAL_I3C_StateTypeDef handle_state;

  /* check on the handle */
  if (hi3c == NULL)
  {
    status = HAL_ERROR;
  }
  else
  {
    /* Check the instance and the mode parameters */
    assert_param(IS_I3C_ALL_INSTANCE(hi3c->Instance));

    /* Get I3C handle state */
    handle_state = hi3c->State;

    /* check on the Mode */
    if (hi3c->Instance != I3CM)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
      status = HAL_ERROR;
    }
    /* check on the State */
    else if (handle_state != HAL_I3C_STATE_READY)
    {
      status = HAL_BUSY;
    }
    else
    {
      /* Set handle transfer parameters */
      hi3c->ErrorCode   = HAL_I3C_ERROR_NONE;
      hi3c->State       = HAL_I3C_STATE_BUSY_IBI;
      hi3c->XferISR     = I3C_Ctrl_IBI_ISR;

      /* Enable Tx process interrupts */
      SET_BIT(hi3c->Instance->SER, I3C_SER_IBITSEN);
      SET_BIT(hi3c->Instance->IER, I3C_IER_IBITSIGIE);
    }
  }

  return status;
}

/**
  * @brief  Controller IBI request interrupt.
  * @note   This functipn @ref HAL_I3C_Start_Timing_for_Tgt() must be called before puya i3c target address assign.
  * @param  hi3c           : [IN]     Pointer to an I3C_HandleTypeDef structure that contains the configuration
  *                                   information for the specified I3C.
  * @param  timeout        : [IN]     Timeout duration in millisecond.
  * @retval HAL Status     :          Value from HAL_StatusTypeDef enumeration.
  */
HAL_StatusTypeDef HAL_I3C_Ctrl_IBIReq(I3C_HandleTypeDef *hi3c, I3C_IBIStsTypeDef *ibiinfo, uint32_t timeout)
{
  uint32_t tickstart = 0;
  HAL_StatusTypeDef status = HAL_OK;
  HAL_I3C_StateTypeDef handle_state;

  /* check on the handle */
  if (hi3c == NULL)
  {
    status = HAL_ERROR;
  }
  else
  {
    /* Check the instance and the mode parameters */
    assert_param(IS_I3C_ALL_INSTANCE(hi3c->Instance));

    /* Get I3C handle state */
    handle_state = hi3c->State;

    /* check on the Mode */
    if (hi3c->Instance != I3CM)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
      status = HAL_ERROR;
    }
    /* check on the State */
    else if (handle_state != HAL_I3C_STATE_READY)
    {
      status = HAL_BUSY;
    }
    else
    {
      /* Set handle transfer parameters */
      hi3c->ErrorCode   = HAL_I3C_ERROR_NONE;
      hi3c->State       = HAL_I3C_STATE_BUSY_IBI;

      /* Init tickstart for timeout management */
      tickstart = HAL_GetTick();

      /* Wait Control received IBI command  */
      while ((READ_BIT(hi3c->Instance->BSR0, I3C_BSR0_IBISCNT) >> I3C_BSR0_IBISCNT_Pos) == 0U)
      {
        /* Check for the Timeout */
        if (timeout != HAL_MAX_DELAY)
        {
          if (((HAL_GetTick() - tickstart) > timeout) || (timeout == 0U))
          {
            hi3c->ErrorCode = HAL_I3C_ERROR_TIMEOUT;
            status          = HAL_TIMEOUT;
            hi3c->State     = HAL_I3C_STATE_BUSY_DAA;

            break;
          }
        }
      }
      if (status == HAL_OK)
      {
        hi3c->IbiValue = hi3c->Instance->IBIR;

        ibiinfo->DataLength = (hi3c->IbiValue  & I3C_IBIR_DATALENGTH);
        ibiinfo->IbiID      = ((hi3c->IbiValue & I3C_IBIR_IBID)    >> 8U );
        ibiinfo->LastStatus = ((hi3c->IbiValue & I3C_IBIR_LASTSTS) >> 24U);
        ibiinfo->IbiErr     = ((hi3c->IbiValue & I3C_IBIR_ERROR)   >> 30U);
        ibiinfo->IbiSts     = ((hi3c->IbiValue & I3C_IBIR_IBISTS)  >> 31U);
      }
    }
  }

  return status;
}

/**
  * @brief  Controller send a byte to enable puya I3C target.
  * @note   This functipn @ref HAL_I3C_Start_Timing_for_Tgt() must be called before puya i3c target address assign.
  * @param  hi3c           : [IN]     Pointer to an I3C_HandleTypeDef structure that contains the configuration
  *                                   information for the specified I3C.
  * @param  timeout        : [IN]     Timeout duration in millisecond.
  * @retval HAL Status     :          Value from HAL_StatusTypeDef enumeration.
  */
HAL_StatusTypeDef HAL_I3C_Start_Timing_for_Tgt(I3C_HandleTypeDef  *hi3c, uint32_t timeout)
{
  uint8_t resp_flag = 1U;
  uint32_t tickstart;
  HAL_StatusTypeDef status = HAL_OK;
  
  /* Send a dynamic address assign command */
  WRITE_REG(hi3c->Instance->CMDR, 0x42003BB);
  
  /* Init tickstart for timeout management */
  tickstart = HAL_GetTick();

  SET_BIT(hi3c->Instance->RSTR, I3C_RSTR_RQRST);

  do
  {
    /* Check for the Timeout */
    if (timeout != HAL_MAX_DELAY)
    {
      if (((HAL_GetTick() - tickstart) > timeout) || (timeout == 0U))
      {
        hi3c->ErrorCode = HAL_I3C_ERROR_TIMEOUT;
        status = HAL_TIMEOUT;

        break;
      }
    }
    if (READ_BIT(hi3c->Instance->BSR0, I3C_BSR0_RBBLR) != 0)
    {
      /* Reead ENTDAA command response value */
      hi3c->RspValue = hi3c->Instance->RSPR;
      resp_flag = 0U;
    }
  } while (resp_flag == 1U);

  if ((hi3c->Instance->ISR & I3C_ISR_TES) != 0U)
  {
    SET_BIT(hi3c->Instance->ISR, I3C_ISR_TES);
  }

  if (status == HAL_OK)
  {
    /* Resume I3C from stop status */
    __HAL_I3C_RESUME(hi3c);
  }
  return status;
}

/**
  * @brief  Controller assign dynamic address (send a broadcast ENTDAA CCC command) in polling mode.
  * @param  hi3c           : [IN]     Pointer to an I3C_HandleTypeDef structure that contains the configuration
  *                                   information for the specified I3C.
  * @param  target_payload : [IN/OUT] Pointer to the returned target payload value.
  * @param  dynOption      : [IN]     Parameter indicates the Dynamic address assignment option.
  *                                   It can be one value of @ref I3C_DYNAMIC_ADDRESS_OPTION_DEFINITION.
  * @param  timeout        : [IN]     Timeout duration in millisecond.
  * @retval HAL Status     :          Value from HAL_StatusTypeDef enumeration.
  */
HAL_StatusTypeDef HAL_I3C_Ctrl_DynAddrAssign(I3C_HandleTypeDef  *hi3c,
                                             uint32_t            dynOption,
                                             uint32_t            timeout)
{
  uint32_t tickstart;
  uint8_t  resp_flag = 1U;
  HAL_I3C_StateTypeDef handle_state;
  HAL_StatusTypeDef status = HAL_OK;

  /* check on parameters */
  assert_param(IS_I3C_ENTDAA_OPTION(dynOption));

  /* check on the handle */
  if (hi3c == NULL)
  {
    status = HAL_ERROR;
  }
  else
  {
    /* Check the instance and the mode parameters */
    assert_param(IS_I3C_ALL_INSTANCE(hi3c->Instance));
    assert_param(IS_I3C_MODE(hi3c->Mode));

    /* Get I3C handle state */
    handle_state = hi3c->State;

    /* check on the Mode */
    if (hi3c->Instance != I3CM)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
      status = HAL_ERROR;
    }
    else
    {
      SET_BIT(hi3c->Instance->RSTR, I3C_RSTR_RQRST);

      /* Launch a RSTDAA procedure before launch ENTDAA */
      if ((dynOption == I3C_ONLY_ENTDAA) && ((handle_state == HAL_I3C_STATE_READY)))
      {
        /* Init tickstart for timeout management */
        tickstart = HAL_GetTick();

        /* Send CCC Command */
        WRITE_REG(hi3c->Instance->CMDR, hi3c->CmdValue);

        /* Do while until response or timeout */
        do
        {
          /* Check for the Timeout */
          if (timeout != HAL_MAX_DELAY)
          {
            if (((HAL_GetTick() - tickstart) > timeout) || (timeout == 0U))
            {
              hi3c->ErrorCode = HAL_I3C_ERROR_TIMEOUT;
              status = HAL_TIMEOUT;
              hi3c->State     = HAL_I3C_STATE_BUSY_DAA;

              break;
            }
          }

          if (READ_BIT(hi3c->Instance->BSR0, I3C_BSR0_RBBLR) != 0)
          {
            /* Reead ENTDAA command response value */
            hi3c->RspValue = hi3c->Instance->RSPR;
            resp_flag = 0U;
          }
        } while (resp_flag == 1U);

        /* Check RSPR_ERRSTS error bits and TID */
        if (hi3c->RspValue & I3C_RSPR_ERRSTS_Msk)
        {
          /* DAA error */
          hi3c->State     = HAL_I3C_STATE_BUSY_DAA;
        }
        else
        {
          /* DAA success */
          hi3c->State     = HAL_I3C_STATE_READY;
          hi3c->ErrorCode = HAL_I3C_ERROR_NONE;
        }
      }
    }
  }

  return status;
}

/**
  * @brief  Controller assign dynamic address (send a broadcast ENTDAA CCC command) in interrupt mode.
  * @param  hi3c       : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @param  dynOption  : [IN]  Parameter indicates the Dynamic address assignment option.
  *                            It can be one value of @ref I3C_DYNAMIC_ADDRESS_OPTION_DEFINITION.
  * @retval HAL Status :       Value from HAL_StatusTypeDef enumeration.
  */
HAL_StatusTypeDef HAL_I3C_Ctrl_DynAddrAssign_IT(I3C_HandleTypeDef *hi3c, uint32_t dynOption)
{
  HAL_I3C_StateTypeDef handle_state;
  HAL_StatusTypeDef status = HAL_OK;

  UNUSED(dynOption);

  /* check on parameters */
  assert_param(IS_I3C_ENTDAA_OPTION(dynOption));

  /* check on the handle */
  if (hi3c == NULL)
  {
    status = HAL_ERROR;
  }
  else
  {
    /* Check the instance and the mode parameters */
    assert_param(IS_I3C_ALL_INSTANCE(hi3c->Instance));
    assert_param(IS_I3C_MODE(hi3c->Mode));

    /* Get I3C handle state */
    handle_state = hi3c->State;

    /* check on the Mode */
    if (hi3c->Instance != I3CM)
    {
      status = HAL_ERROR;
    }
    /* check on the State */
    else if (handle_state != HAL_I3C_STATE_READY)
    {
      status = HAL_BUSY;
    }
    else
    {
      /* Set handle transfer parameters */
      hi3c->ErrorCode = HAL_I3C_ERROR_NONE;
      hi3c->State     = HAL_I3C_STATE_BUSY_DAA;
      hi3c->XferISR   = I3C_Ctrl_DAA_ISR;

      SET_BIT(hi3c->Instance->SER, (I3C_SER_TESEN   | I3C_SER_RQRSEN));
      SET_BIT(hi3c->Instance->IER, (I3C_IER_TESIGIE | I3C_IER_RQRSIGIE ));

      /* Write ENTDAA CCC information in the control register */
      MODIFY_REG(hi3c->Instance->CMDR, 0xFFFFFFFF, hi3c->CmdValue);
    }
  }

  return status;
}

/**
  * @brief  Controller IBI handler interrupt function.
  * @param  hi3c       : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @param  itMasks    : [IN]  Flag Interrupt Masks flags to handle.
  * @retval HAL Status :       Value from HAL_StatusTypeDef enumeration.
  */
static HAL_StatusTypeDef I3C_Ctrl_IBI_ISR(I3C_HandleTypeDef *hi3c, uint32_t itMasks)
{
  if (hi3c->Instance == I3CM)
  {
    /* I3C Rx response status ------------------------------------*/
    if ((itMasks & I3C_ISR_IBITS) == I3C_ISR_IBITS)
    {
      /* IBI Command response value */
      hi3c->IbiValue = hi3c->Instance->IBIR;

      if ((hi3c->IbiValue & I3C_IBIR_ERROR) == RESET)
      {
        /* Call the Dynamic Address Assignment complete callback */
#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1U)
        hi3c->CtrlIBIReqCpltCallback(hi3c);
#else
        HAL_I3C_CtrlIBIReqCpltCallback(hi3c);
#endif /* USE_HAL_I3C_REGISTER_CALLBACKS == 1U */
      }
      else
      {
#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1)
        hi3c->ErrorCallback(hi3c);
#else
        HAL_I3C_ErrorCallback(hi3c);
#endif /* USE_HAL_I3C_REGISTER_CALLBACKS */
      }
    }
  }
  return HAL_OK;
}

/**
  * @brief  Controller hot join handler function.
  * @param  hi3c    : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @param  itMasks    : [IN]  Flag Interrupt Masks flags to handle.
  */
static HAL_StatusTypeDef I3C_Ctrl_HotJoin_ISR(I3C_HandleTypeDef *hi3c, uint32_t itMasks)
{
  HAL_StatusTypeDef status = HAL_OK;
  /* I3C target IBI end process event management ---------------------------------------------------------------------*/
  if (hi3c->State == HAL_I3C_STATE_BUSY_HJ)
  {
    /* I3C IBI interrupt Check */
    if ((itMasks & I3C_ISR_IBITS) != RESET)
    {
      hi3c->IbiValue = hi3c->Instance->IBIR;
      
      if (((hi3c->IbiValue >> 9U) & 0x7F) == 0x02)
      {
        hi3c->State    = HAL_I3C_STATE_READY;
        hi3c->XferISR  = NULL;
        hi3c->IbiValue = 0U;
      }
      else
      {
        status = HAL_ERROR;
      }
    }
  }
  return status;
}
/**
  * @}
  */

/** @defgroup I3C_Exported_Functions_Group6 Target operational functions.
  * @brief    I3C target operational functions.
  *
@verbatim
 =======================================================================================================================
                                    ##### Target operational functions #####
 =======================================================================================================================
    [..]  This subsection provides a set of functions allowing to manage target I3C operation.

         (+) Call the function HAL_I3C_Tgt_Transmit() to transmit private data in polling mode.
         (+) Call the function HAL_I3C_Tgt_Transmit_IT() to transmit private data in interrupt mode.
         (+) Call the function HAL_I3C_Tgt_Transmit_DMA() to transmit private data in DMA mode.
         (+) Call the function HAL_I3C_Tgt_Receive() to receive private data in polling mode.
         (+) Call the function HAL_I3C_Tgt_Receive_IT() to receive private data in interrupt mode.
         (+) Call the function HAL_I3C_Tgt_Receive_DMA() to receive private data in DMA mode.
         (+) Call the function HAL_I3C_Tgt_HotJoinReq() to send a Hot-Join request in polling mode.
         (+) Call the function HAL_I3C_Tgt_HotJoinReq_IT() to send a Hot-Join request in interrupt mode.
         (+) Call the function HAL_I3C_Tgt_IBIReq() to send an IBI request in polling mode.
         (+) Call the function HAL_I3C_Tgt_IBIReq_IT() to send an IBI request in interrupt mode.

         (+) Those functions are called only when mode is Target.

@endverbatim
  * @{
  */

/**
  * @brief  Target transmit private data in polling mode.
  * @param  hi3c       : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @param  pXferData  : [IN]  Pointer to an I3C_XferTypeDef structure that contains required transmission buffers
  *                            information (Pointer to the Tx buffer (TxBuf.pBuffer) and size of data
  *                            to transmit in bytes (TxBuf.Size)).
  * @param  timeout    : [IN]  Timeout duration in millisecond.
  * @retval HAL Status :       Value from HAL_StatusTypeDef enumeration.
  */
HAL_StatusTypeDef HAL_I3C_Tgt_Transmit(I3C_HandleTypeDef *hi3c, I3C_XferTypeDef *pXferData, uint32_t timeout)
{
  uint32_t tickstart;
  HAL_StatusTypeDef status = HAL_OK;
  HAL_I3C_StateTypeDef handle_state;

  /* check on the handle */
  if (hi3c == NULL)
  {
    status = HAL_ERROR;
  }
  else
  {
    /* Check the instance and the mode parameters */
    assert_param(IS_I3C_ALL_INSTANCE(hi3c->Instance));
    assert_param(IS_I3C_MODE(hi3c->Mode));

    /* Get I3C handle state */
    handle_state = hi3c->State;

    /* Check on user parameters */
    if ((pXferData == NULL) || (pXferData->TxBuf.pBuffer == NULL) || (pXferData->TxBuf.Size == 0U))
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_INVALID_PARAM;
      status = HAL_ERROR;
    }
    /* check on the Mode */
    if (hi3c->Instance != I3CS)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
      status = HAL_ERROR;
    }
    /* check on the State */
    else if (handle_state != HAL_I3C_STATE_READY)
    {
      status = HAL_BUSY;
    }
    /* Verify the dynamic address validity */
    else if (READ_BIT(hi3c->Instance->CR0, (I3C_CR0_DAV | I3C_CR0_SAV)) == 0U)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
      status = HAL_ERROR;
    }
    else
    {
      /* Set handle transfer parameters */
      hi3c->ErrorCode   = HAL_I3C_ERROR_NONE;
      hi3c->State       = HAL_I3C_STATE_BUSY_TX;
      hi3c->pXferData   = pXferData;
      hi3c->TxXferCount = pXferData->TxBuf.Size;

      /* Init tickstart for timeout management */
      tickstart = HAL_GetTick();

      /* Do while until FC (Frame Complete) is set or timeout */
      while(hi3c->TxXferCount > 0)
      {
        I3C_TransmitWordTreatment(hi3c);

        /* Check for the timeout */
        if (timeout != HAL_MAX_DELAY)
        {
          if (((HAL_GetTick() - tickstart) > timeout) || (timeout == 0U))
          {
            hi3c->ErrorCode = HAL_I3C_ERROR_TIMEOUT;
            status = HAL_TIMEOUT;

            break;
          }
        }
      }

      /* Set state to ready */
      hi3c->State = HAL_I3C_STATE_READY;
    }
  }

  return status;
}

/**
  * @brief  Target transmit private data in interrupt mode.
  * @param  hi3c       : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @param  pXferData  : [IN]  Pointer to an I3C_XferTypeDef structure that contains required transmission buffers
  *                            information (Pointer to the Tx buffer (TxBuf.pBuffer) and size of data
  *                            to transmit in bytes (TxBuf.Size)).
  * @retval HAL Status :       Value from HAL_StatusTypeDef enumeration.
  */
HAL_StatusTypeDef HAL_I3C_Tgt_Transmit_IT(I3C_HandleTypeDef *hi3c, I3C_XferTypeDef *pXferData)
{
  HAL_I3C_StateTypeDef handle_state;
  HAL_StatusTypeDef status = HAL_OK;

  /* check on the handle */
  if (hi3c == NULL)
  {
    status = HAL_ERROR;
  }
  else
  {
    /* Check the instance and the mode parameters */
    assert_param(IS_I3C_ALL_INSTANCE(hi3c->Instance));
    assert_param(IS_I3C_MODE(hi3c->Mode));

    /* Get I3C handle state */
    handle_state = hi3c->State;

    /* Check on user parameters */
    if ((pXferData == NULL) || (pXferData->TxBuf.pBuffer == NULL) || (pXferData->TxBuf.Size == 0U))
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_INVALID_PARAM;
      status = HAL_ERROR;
    }
    /* check on the Mode */
    else if (hi3c->Instance != I3CS)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
      status = HAL_ERROR;
    }
    /* check on the State */
    else if (handle_state != HAL_I3C_STATE_READY)
    {
      status = HAL_BUSY;
    }
    /* Verify the dynamic address validity */
    else if (READ_BIT(hi3c->Instance->CR0, I3C_CR0_DAV) != I3C_CR0_DAV)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;

      status = HAL_ERROR;
    }
    else
    {
      /* Set handle transfer parameters */
      hi3c->ErrorCode   = HAL_I3C_ERROR_NONE;
      hi3c->State       = HAL_I3C_STATE_BUSY_TX;
      hi3c->pXferData   = pXferData;
      hi3c->TxXferCount = pXferData->TxBuf.Size;
      hi3c->XferISR     = I3C_Tgt_Tx_ISR;

      /* Set word treatment function pointer */
      hi3c->ptrTxFunc = &I3C_TransmitWordTreatment;

      /* Enable Tx process interrupts */
      SET_BIT(hi3c->Instance->SER, I3C_SER_TXTSEN   | I3C_SER_TESEN   | I3C_SER_RQRSEN);
      SET_BIT(hi3c->Instance->IER, I3C_IER_TXTSIGIE | I3C_IER_TESIGIE | I3C_IER_RQRSIGIE);
    }
  }

  return status;
}

#if defined(HAL_DMA_MODULE_ENABLED)
/**
  * @brief  Target transmit private data in DMA mode.
  * @param  hi3c       : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @param  pXferData  : [IN]  Pointer to an I3C_XferTypeDef structure that contains required transmission buffers
  *                            information (Pointer to the Tx buffer (TxBuf.pBuffer) and size of data
  *                            to transmit in bytes (TxBuf.Size)).
  * @retval HAL Status :       Value from HAL_StatusTypeDef enumeration.
  */
HAL_StatusTypeDef HAL_I3C_Tgt_Transmit_DMA(I3C_HandleTypeDef *hi3c, I3C_XferTypeDef *pXferData)
{
  HAL_StatusTypeDef tx_dma_status;
  HAL_I3C_StateTypeDef handle_state;
  HAL_StatusTypeDef status = HAL_OK;
  uint32_t size_align_word;

  /* check on the handle */
  if (hi3c == NULL)
  {
    status = HAL_ERROR;
  }
  else
  {
    /* Check the instance and the mode parameters */
    assert_param(IS_I3C_ALL_INSTANCE(hi3c->Instance));
    assert_param(IS_I3C_MODE(hi3c->Mode));

    /* Get I3C handle state */
    handle_state = hi3c->State;

    /* Check on user parameters */
    if ((pXferData == NULL) || (pXferData->TxBuf.pBuffer == NULL) || (pXferData->TxBuf.Size == 0U))
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_INVALID_PARAM;
      status = HAL_ERROR;
    }
    /* Check on hdmatx handle */
    else if (hi3c->hdmatx == NULL)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_DMA_PARAM;
      status = HAL_ERROR;
    }
    /* check on the Mode */
    else if (hi3c->Instance != I3CS)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
      status = HAL_ERROR;
    }
    /* check on the State */
    else if (handle_state != HAL_I3C_STATE_READY)
    {
      status = HAL_BUSY;
    }
    /* Verify the dynamic address validity */
    else if (READ_BIT(hi3c->Instance->CR0, I3C_CR0_DAV) != I3C_CR0_DAV)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
      status = HAL_ERROR;
    }
    else
    {
      /* Set handle transfer parameters */
      hi3c->ErrorCode   = HAL_I3C_ERROR_NONE;
      hi3c->State       = HAL_I3C_STATE_BUSY_TX;
      hi3c->pXferData   = pXferData;
      hi3c->TxXferCount = pXferData->TxBuf.Size;
      hi3c->XferISR     = I3C_Tgt_Tx_DMA_ISR;

      /*------------------------------------ I3C DMA channel for the Tx Data -----------------------------------------*/
      if(hi3c->hdmatx->hdmax != NULL)
      {
        /* Set the I3C DMA transfer complete callback */
        hi3c->hdmatx->hdmax->XferCpltCallback            = I3C_DMAXDataTransmitCplt;

        /* Set the DMA error callback */
        hi3c->hdmatx->hdmax->XferErrorCallback           = I3C_DMAXError;

      /* Set the unused DMA callbacks to NULL */
        hi3c->hdmatx->hdmax->XferAbortCallback           = NULL;
        hi3c->hdmatx->hdmax->XferBlockCpltCallback       = NULL;
        hi3c->hdmatx->hdmax->XferDstTranCpltCallback     = NULL;
      }
      else
      {
        /* Set the I3C DMA transfer complete callback */
        hi3c->hdmatx->hdmah->XferCpltCallback            = I3C_DMAHDataTransmitCplt;
        /* Set the DMA error callback */
        hi3c->hdmatx->hdmah->XferErrorCallback           = I3C_DMAHError;

      /* Set the unused DMA callbacks to NULL */
        hi3c->hdmatx->hdmah->XferAbortCallback           = NULL;
        hi3c->hdmatx->hdmah->XferBlockCpltCallback       = NULL;
        hi3c->hdmatx->hdmah->XferHalfBlockCpltCallback   = NULL;
        hi3c->hdmatx->hdmah->XferDstTranCpltCallback     = NULL;
      }

      /* assert that DMA source and destination width are configured in word */
      assert_param(IS_I3C_DMASOURCEWORD_VALUE(hi3c->hdmatx->Init.SrcDataWidth));
      assert_param(IS_I3C_DMADESTINATIONWORD_VALUE(hi3c->hdmatx->Init.DestDataWidth));

      /* Check to align data size in words */
      if ((hi3c->pXferData->TxBuf.Size % 4U) == 0U)
      {
        /* Modify size to be multiple of 4 */
        size_align_word = ((hi3c->pXferData->TxBuf.Size) / 4U);
      }
      else
      {
        /* Keep the same size */
        size_align_word = (hi3c->pXferData->TxBuf.Size) / 4U + 1;
      }

      /* Enable the Tx data DMA channel */
      tx_dma_status = HAL_DMA_Start_IT(hi3c->hdmatx, (uint32_t)hi3c->pXferData->TxBuf.pBuffer,
                                         (uint32_t)&hi3c->Instance->DR, size_align_word);

      /* Check if DMA process is well started */
      if (tx_dma_status == HAL_OK)
      {
        /* Note : The I3C interrupts must be enabled after unlocking current process to avoid the risk
        of I3C interrupt handle execution before current process unlock */

        /* Enable Tx process interrupts */
        SET_BIT(hi3c->Instance->SER, I3C_SER_TESEN);
        SET_BIT(hi3c->Instance->IER, I3C_IER_TESIGIE);

        /* Update the number of remaining data bytes */
        hi3c->TxXferCount = 0U;

        /* Enable Tx data DMA Request */
        SET_BIT(hi3c->Instance->CR1, I3C_CR1_DMAEN);
      }
      else
      {
        if(hi3c->hdmatx->hdmax != NULL)
        {
          /* Set callback to NULL if DMA started */
          hi3c->hdmatx->hdmax->XferCpltCallback = NULL;
          hi3c->hdmatx->hdmax->XferErrorCallback = NULL;
        }
        else
        {
          /* Set callback to NULL if DMA started */
          hi3c->hdmatx->hdmah->XferCpltCallback = NULL;
          hi3c->hdmatx->hdmah->XferErrorCallback = NULL;
        }
        hi3c->ErrorCode = HAL_I3C_ERROR_DMA;
        status = HAL_ERROR;
      }
    }
  }

  return status;
}
#endif /* HAL_DMA_MODULE_ENABLED */

/**
  * @brief  Target receive private data in polling mode.
  * @param  hi3c       : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @param  pXferData  : [IN]  Pointer to an I3C_XferTypeDef structure that contains required reception buffers
  *                            information (Pointer to the Rx buffer (RxBuf.pBuffer) and size of data
  *                            to be received in bytes (RxBuf.Size)).
  * @param  timeout    : [IN]  Timeout duration in millisecond.
  * @retval HAL Status :       Value from HAL_StatusTypeDef enumeration.
  */
HAL_StatusTypeDef HAL_I3C_Tgt_Receive(I3C_HandleTypeDef *hi3c, I3C_XferTypeDef *pXferData, uint32_t timeout)
{
  uint32_t tickstart;
  HAL_StatusTypeDef status = HAL_OK;
  HAL_I3C_StateTypeDef handle_state;

  /* check on the handle */
  if (hi3c == NULL)
  {
    status = HAL_ERROR;
  }
  else
  {
    /* Check the instance and the mode parameters */
    assert_param(IS_I3C_ALL_INSTANCE(hi3c->Instance));
    assert_param(IS_I3C_MODE(hi3c->Mode));

    /* Get I3C handle state */
    handle_state = hi3c->State;

    /* Check on user parameters */
    if ((pXferData == NULL) || (pXferData->RxBuf.pBuffer == NULL) || (pXferData->RxBuf.Size == 0U))
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_INVALID_PARAM;
      status = HAL_ERROR;
    }
    /* check on the Mode */
    else if (hi3c->Instance != I3CS)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
      status = HAL_ERROR;
    }
    /* check on the State */
    else if (handle_state != HAL_I3C_STATE_READY)
    {
      status = HAL_BUSY;
    }
    /* Verify the dynamic address validity */
    else if ((READ_BIT(hi3c->Instance->CR0, (I3C_CR0_DAV | I3C_CR0_SAV))) == 0U)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
      status = HAL_ERROR;
    }
    else
    {
      /* Set handle transfer parameters */
      hi3c->ErrorCode   = HAL_I3C_ERROR_NONE;
      hi3c->State       = HAL_I3C_STATE_BUSY_RX;
      hi3c->pXferData   = pXferData;
      hi3c->RxXferSize  = pXferData->RxBuf.Size;
      hi3c->RxXferCount = pXferData->RxBuf.Size;

      /* Init tickstart for timeout management */
      tickstart = HAL_GetTick();

      /* Do while until Receive Complete or timeout */
      while (hi3c->RxXferCount > 0U)
      {
        I3C_ReceiveWordTreatment(hi3c);

        /* Check for the timeout */
        if (timeout != HAL_MAX_DELAY)
        {
          if (((HAL_GetTick() - tickstart) > timeout) || (timeout == 0U))
          {
            hi3c->ErrorCode = HAL_I3C_ERROR_TIMEOUT;
            status = HAL_TIMEOUT;

            break;
          }
        }
      }

      if (status == HAL_OK)
      {
        /* Set state to ready */
        hi3c->State = HAL_I3C_STATE_READY;
      }
    }
  }

  return status;
}

/**
  * @brief  Target receive private data in interrupt mode.
  * @param  hi3c       : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @param  pXferData  : [IN]  Pointer to an I3C_XferTypeDef structure that contains required reception buffers
  *                            information (Pointer to the Rx buffer (RxBuf.pBuffer) and size of data
  *                            to be received in bytes (RxBuf.Size)).
  * @retval HAL Status :       Value from HAL_StatusTypeDef enumeration.
  */
HAL_StatusTypeDef HAL_I3C_Tgt_Receive_IT(I3C_HandleTypeDef *hi3c, I3C_XferTypeDef *pXferData)
{
  HAL_I3C_StateTypeDef handle_state;
  HAL_StatusTypeDef status = HAL_OK;

  /* check on the handle */
  if (hi3c == NULL)
  {
    status = HAL_ERROR;
  }
  else
  {
    /* Check the instance and the mode parameters */
    assert_param(IS_I3C_ALL_INSTANCE(hi3c->Instance));
    assert_param(IS_I3C_MODE(hi3c->Mode));

    /* Get I3C handle state */
    handle_state = hi3c->State;

    /* Check on user parameters */
    if ((pXferData == NULL) || (pXferData->RxBuf.pBuffer == NULL) || (pXferData->RxBuf.Size == 0U))
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_INVALID_PARAM;
      status = HAL_ERROR;
    }
    /* check on the Mode */
    else if (hi3c->Instance != I3CS)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
      status = HAL_ERROR;
    }
    /* check on the State */
    else if (handle_state != HAL_I3C_STATE_READY)
    {
      status = HAL_BUSY;
    }
    /* Verify the dynamic address validity */
    else if ((READ_REG(hi3c->Instance->CR0) & I3C_CR0_DAV) != I3C_CR0_DAV)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
      status = HAL_ERROR;
    }
    else
    {
      /* Set handle transfer parameters */
      hi3c->ErrorCode   = HAL_I3C_ERROR_NONE;
      hi3c->State       = HAL_I3C_STATE_BUSY_RX;
      hi3c->pXferData   = pXferData;
      hi3c->RxXferCount = pXferData->RxBuf.Size;
      hi3c->RxXferSize  = pXferData->RxBuf.Size;
      hi3c->XferISR     = I3C_Tgt_Rx_ISR;

      /* Set word treatment function pointer */
      hi3c->ptrRxFunc = &I3C_ReceiveWordTreatment;

      /* Note : The I3C interrupts must be enabled after unlocking current process to avoid the risk
      of I3C interrupt handle execution before current process unlock */

      /* Enable Rx process interrupts */
      SET_BIT(hi3c->Instance->SER, I3C_SER_TESEN   | I3C_SER_RXTSEN   | I3C_SER_RQRSEN);
      SET_BIT(hi3c->Instance->IER, I3C_IER_TESIGIE | I3C_IER_RXTSIGIE | I3C_IER_RQRSIGIE);
    }
  }

  return status;
}

#if defined(HAL_DMA_MODULE_ENABLED)
/**
  * @brief  Target receive private data in DMA mode.
  * @param  hi3c       : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @param  pXferData  : [IN]  Pointer to an I3C_XferTypeDef structure that contains required reception buffers
  *                            information (Pointer to the Rx buffer (RxBuf.pBuffer) and size of data
  *                            to be received in bytes (RxBuf.Size)).
  * @retval HAL Status :       Value from HAL_StatusTypeDef enumeration.
  */
HAL_StatusTypeDef HAL_I3C_Tgt_Receive_DMA(I3C_HandleTypeDef *hi3c, I3C_XferTypeDef *pXferData)
{
  HAL_StatusTypeDef rx_dma_status;
  HAL_I3C_StateTypeDef handle_state;
  HAL_StatusTypeDef status = HAL_OK;
  uint32_t size_align_word;

  /* check on the handle */
  if (hi3c == NULL)
  {
    status = HAL_ERROR;
  }
  else
  {
    /* Check the instance and the mode parameters */
    assert_param(IS_I3C_ALL_INSTANCE(hi3c->Instance));
    assert_param(IS_I3C_MODE(hi3c->Mode));

    /* Get I3C handle state */
    handle_state = hi3c->State;

    /* Check on user parameters */
    if ((pXferData == NULL) || (pXferData->RxBuf.pBuffer == NULL) || (pXferData->RxBuf.Size == 0U))
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_INVALID_PARAM;
      status = HAL_ERROR;
    }
    /* Check on hdmarx handle */
    else if (hi3c->hdmarx == NULL)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_DMA_PARAM;
      status = HAL_ERROR;

    }
    /* check on the Mode */
    else if (hi3c->Instance != I3CS)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
      status = HAL_ERROR;
    }
    /* check on the State */
    else if (handle_state != HAL_I3C_STATE_READY)
    {
      status = HAL_BUSY;
    }
    /* Verify the dynamic address validity */
    else if (READ_BIT(hi3c->Instance->CR0, I3C_CR0_DAV) != I3C_CR0_DAV)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
      status = HAL_ERROR;
    }
    else
    {
      /* Set handle transfer parameters */
      hi3c->ErrorCode   = HAL_I3C_ERROR_NONE;
      hi3c->State       = HAL_I3C_STATE_BUSY_RX;
      hi3c->pXferData   = pXferData;
      hi3c->RxXferCount = pXferData->RxBuf.Size;
      hi3c->RxXferSize  = pXferData->RxBuf.Size;
      hi3c->XferISR     = I3C_Tgt_Rx_DMA_ISR;

      /*------------------------------------ I3C DMA channel for the Rx Data ---------------------------------------*/
      if(hi3c->hdmarx->hdmax != NULL)
      {
        /* Set the I3C DMA transfer complete callback */
        hi3c->hdmarx->hdmax->XferCpltCallback            = I3C_DMAXDataReceiveCplt;

        /* Set the DMA error callback */
        hi3c->hdmatx->hdmax->XferErrorCallback           = I3C_DMAXError;

      /* Set the unused DMA callbacks to NULL */
        hi3c->hdmarx->hdmax->XferAbortCallback           = NULL;
        hi3c->hdmarx->hdmax->XferBlockCpltCallback       = NULL;
        hi3c->hdmarx->hdmax->XferDstTranCpltCallback     = NULL;
      }
      else
      {
        /* Set the I3C DMA Destination transaction complete callback */

        /* Set the I3C DMA transfer complete callback */
        hi3c->hdmarx->hdmah->XferCpltCallback            = I3C_DMAHDataReceiveCplt;
        /* Set the DMA error callback */
        hi3c->hdmarx->hdmah->XferErrorCallback           = I3C_DMAHError;

      /* Set the unused DMA callbacks to NULL */
        hi3c->hdmarx->hdmah->XferAbortCallback           = NULL;
        hi3c->hdmarx->hdmah->XferBlockCpltCallback       = NULL;
        hi3c->hdmarx->hdmah->XferHalfBlockCpltCallback   = NULL;
        hi3c->hdmarx->hdmah->XferDstTranCpltCallback     = NULL;
      }

      /* assert that DMA source and destination width are configured in word */
      assert_param(IS_I3C_DMASOURCEWORD_VALUE(hi3c->hdmarx->Init.SrcDataWidth));
      assert_param(IS_I3C_DMADESTINATIONWORD_VALUE(hi3c->hdmarx->Init.DestDataWidth));

      /* Check to align data size in words */
      if ((hi3c->pXferData->RxBuf.Size % 4U) == 0U)
      {
        /* Keep the same size */
        size_align_word = (hi3c->pXferData->RxBuf.Size) / 4;
      }
      else
      {
        /* Modify size to be multiple of 4 */
        size_align_word = (hi3c->pXferData->RxBuf.Size) / 4 + 1;
      }

      /* Enable the Rx data DMA channel */
      rx_dma_status = HAL_DMA_Start_IT(hi3c->hdmarx, (uint32_t)&hi3c->Instance->DR,
                                       (uint32_t)hi3c->pXferData->RxBuf.pBuffer, size_align_word);
      if (rx_dma_status == HAL_OK)
      {
        /* Note : The I3C interrupts must be enabled after unlocking current process to avoid the risk
        of I3C interrupt handle execution before current process unlock */

        /* Enable Rx process interrupts */
        hi3c->Instance->SER |= (I3C_SER_TESEN   | I3C_SER_RQRSEN);
        hi3c->Instance->IER |= (I3C_IER_TESIGIE | I3C_IER_RQRSIGIE);

        /* Update the number of remaining data bytes */
        hi3c->RxXferCount = 0U;

        /* Enable Target DMA Request */
        SET_BIT(hi3c->Instance->CR1, I3C_CR1_DMAEN);
      }
      else
      {
        if (hi3c->hdmarx->hdmax != NULL)
        {
          /* Set callback to NULL if DMA started */
          hi3c->hdmarx->hdmax->XferCpltCallback = NULL;
          hi3c->hdmarx->hdmax->XferErrorCallback = NULL;
        }
        else
        {
          /* Set callback to NULL if DMA started */
          hi3c->hdmarx->hdmah->XferCpltCallback = NULL;
          hi3c->hdmarx->hdmah->XferErrorCallback = NULL;
        }
        hi3c->ErrorCode = HAL_I3C_ERROR_DMA;
        status = HAL_ERROR;
      }
    }
  }

  return status;
}
#endif /* HAL_DMA_MODULE_ENABLED */

/**
  * @brief  Target send hot join request in polling mode.
  * @param  hi3c       : [IN]     Pointer to an I3C_HandleTypeDef structure that contains the configuration
  *                               information for the specified I3C.
  * @param  pAddress   : [IN/OUT] Pointer to the target own dynamic address assigned by the controller.
  * @param  timeout    : [IN]     Timeout duration in millisecond.
  * @retval HAL Status :          Value from HAL_StatusTypeDef enumeration.
  */
HAL_StatusTypeDef HAL_I3C_Tgt_HotJoinReq(I3C_HandleTypeDef *hi3c, uint8_t *pAddress, uint32_t timeout)
{
  uint32_t tickstart = 0U;
  HAL_I3C_StateTypeDef handle_state;
  HAL_StatusTypeDef status = HAL_OK;

  /* check on the handle */
  if (hi3c == NULL)
  {
    status = HAL_ERROR;
  }
  else
  {
    /* Check the instance and the mode parameters */
    assert_param(IS_I3C_ALL_INSTANCE(hi3c->Instance));

    /* Get I3C handle state */
    handle_state = hi3c->State;

    /* Check on the pAddress value */
    if (pAddress == NULL)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_INVALID_PARAM;
      status = HAL_ERROR;
    }
    /* Check on the Mode */
    else if (hi3c->Instance != I3CS)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
      status = HAL_ERROR;
    }
    /* check on the State */
    else if (handle_state != HAL_I3C_STATE_READY)
    {
      status = HAL_BUSY;
    }
    else
    {
      /* Check on the hot join request feature */
      if (READ_BIT(hi3c->Instance->ESR, I3C_ESR_HJEN) != I3C_ESR_HJEN)
      {
        hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
        status = HAL_ERROR;
      }
    }

    if (status == HAL_OK)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_NONE;
      hi3c->State     = HAL_I3C_STATE_BUSY;

      /* Init tickstart for timeout management */
      tickstart = HAL_GetTick();

      /* Wait hot join completion confirmation flag */
      while (READ_BIT(hi3c->Instance->CR0, I3C_CR0_DAV) != 0U)
      {
        /* Check for the Timeout */
        if (timeout != HAL_MAX_DELAY)
        {
          if (((HAL_GetTick() - tickstart) > timeout) || (timeout == 0U))
          {
            hi3c->ErrorCode = HAL_I3C_ERROR_TIMEOUT;
            status = HAL_TIMEOUT;

            break;
          }
        }
      }
      /* Check the validity of the own dynamic address */
      if (status == HAL_OK)
      {
        /* Get assigned dynamic address */
        *pAddress = READ_BIT(hi3c->Instance->CR0, I3C_CR0_DA);
      }
      else
      {
        hi3c->ErrorCode = HAL_I3C_ERROR_DYNAMIC_ADDR;
        status = HAL_ERROR;
      }

      /* Set state to ready */
      hi3c->State = HAL_I3C_STATE_READY;
    }
  }

  return status;
}

/**
  * @brief  Target send hot join request in interrupt mode.
  * @param  hi3c       : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration
  *                            information for the specified I3C.
  * @retval HAL Status :       Value from HAL_StatusTypeDef enumeration.
  */
HAL_StatusTypeDef HAL_I3C_Tgt_HotJoinReq_IT(I3C_HandleTypeDef *hi3c)
{
  HAL_I3C_StateTypeDef handle_state;
  HAL_StatusTypeDef status = HAL_OK;

  /* check on the handle */
  if (hi3c == NULL)
  {
    status = HAL_ERROR;
  }
  else
  {
    /* Check the instance and the mode parameters */
    assert_param(IS_I3C_ALL_INSTANCE(hi3c->Instance));
    assert_param(IS_I3C_MODE(hi3c->Mode));

    /* Get I3C handle state */
    handle_state = hi3c->State;

    /* Check on the Mode */
    if (hi3c->Instance != I3CS)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
      status = HAL_ERROR;
    }
    /* check on the State */
    else if (handle_state != HAL_I3C_STATE_READY)
    {
      status = HAL_BUSY;
    }
    /* Check on the hot join request feature */
    else if (READ_BIT(hi3c->Instance->ESR, I3C_ESR_HJEN) != I3C_ESR_HJEN)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
      status = HAL_ERROR;
    }
    else
    {
      /* Update handle parameters */
      hi3c->ErrorCode = HAL_I3C_ERROR_NONE;
      hi3c->State     = HAL_I3C_STATE_BUSY;
      hi3c->XferISR   = I3C_Tgt_HotJoin_ISR;

      /* Enable dynamic address update and error interrupts */
      SET_BIT(hi3c->Instance->IER, I3C_IER_TESIGIE | I3C_IER_DAASIGIE);
      SET_BIT(hi3c->Instance->SER, I3C_SER_TESEN   | I3C_SER_DAASEN);
    }
  }

  return status;
}

/**
  * @brief  Target send IBI request in polling mode.
  * @param  hi3c        : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration
  *                             information for the specified I3C.
  * @param  timeout     : [IN]  Timeout duration in millisecond.
  * @retval HAL Status  :       Value from HAL_StatusTypeDef enumeration.
  */
HAL_StatusTypeDef HAL_I3C_Tgt_IBIReq(I3C_HandleTypeDef *hi3c, uint32_t timeout)
{
  uint32_t tickstart;
  HAL_I3C_StateTypeDef handle_state;
  HAL_StatusTypeDef status = HAL_OK;

  /* check on the handle */
  if (hi3c == NULL)
  {
    status = HAL_ERROR;
  }
  else
  {
    /* Check the instance and the mode parameters */
    assert_param(IS_I3C_ALL_INSTANCE(hi3c->Instance));

    /* Get I3C handle state */
    handle_state = hi3c->State;

    /* Check on the Mode */
    if (hi3c->Instance != I3CS)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
      status = HAL_ERROR;
    }
    /* check on the State */
    else if ((handle_state != HAL_I3C_STATE_READY) && (handle_state != HAL_I3C_STATE_LISTEN))
    {
      status = HAL_BUSY;
    }
    /* Verify the dynamic address validity */
    else if (READ_BIT(hi3c->Instance->CR0, I3C_CR0_DAV) != I3C_CR0_DAV)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
      status = HAL_ERROR;
    }
    else
    {
      /* Verify if IBI request feature is enabled*/
      if (READ_BIT(hi3c->Instance->ESR, I3C_ESR_SIREN) != 1U)
      {
        hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
        status = HAL_ERROR;
      }
    }

    if (status == HAL_OK)
    {
      /* Update handle parameters */
      hi3c->ErrorCode = HAL_I3C_ERROR_NONE;
      hi3c->State     = HAL_I3C_STATE_BUSY;

      if (status == HAL_OK)
      {
        /* Init tickstart for timeout management */
        tickstart = HAL_GetTick();

        /* Enable target interrupt request */
        SET_BIT(hi3c->Instance->IRR, I3C_IRR_SIR);

        /* Init tickstart for timeout management */
        tickstart = HAL_GetTick();

        while (READ_BIT(hi3c->Instance->IRR, I3C_IRR_IBIS) != I3C_IRR_IBIS_0)
        {
          /* Check for the Timeout */
          if (timeout != HAL_MAX_DELAY)
          {
            if (((HAL_GetTick() - tickstart) > timeout) || (timeout == 0U))
            {
              hi3c->ErrorCode = HAL_I3C_ERROR_TIMEOUT;
              status          = HAL_TIMEOUT;
              hi3c->State     = HAL_I3C_STATE_BUSY_IBI;

              break;
            }
          }
        }
      }
    }
  }

  return status;
}

/**
  * @brief  Target send IBI request in interrupt mode.
  * @param  hi3c        : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration
  *                             information for the specified I3C.
  * @retval HAL Status  :       Value from HAL_StatusTypeDef enumeration.
  */
HAL_StatusTypeDef HAL_I3C_Tgt_IBIReq_IT(I3C_HandleTypeDef *hi3c)
{
  HAL_I3C_StateTypeDef handle_state;
  HAL_StatusTypeDef status = HAL_OK;

  /* check on the handle */
  if (hi3c == NULL)
  {
    status = HAL_ERROR;
  }
  else
  {
    /* Check the instance and the mode parameters */
    assert_param(IS_I3C_ALL_INSTANCE(hi3c->Instance));
    assert_param(IS_I3C_MODE(hi3c->Mode));

    /* Get I3C handle state */
    handle_state = hi3c->State;

    /* Check on the Mode */
    if (hi3c->Instance != I3CS)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
      status = HAL_ERROR;
    }
    /* check on the State */
    else if ((handle_state != HAL_I3C_STATE_READY) && (handle_state != HAL_I3C_STATE_LISTEN))
    {
      status = HAL_BUSY;
    }
    /* Verify the dynamic address validity */
    else if (READ_BIT(hi3c->Instance->CR0, I3C_CR0_DAV) != I3C_CR0_DAV)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
      status = HAL_ERROR;
    }
    else
    {
      /* Verify if IBI request feature is enabled */
      if (READ_BIT(hi3c->Instance->ESR, I3C_ESR_SIREN) != 1U)
      {
        hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
        status = HAL_ERROR;
      }
    }

    if (status == HAL_OK)
    {
      /* Update handle parameters */
      hi3c->ErrorCode = HAL_I3C_ERROR_NONE;
      hi3c->State     = HAL_I3C_STATE_BUSY_IBI;
      hi3c->XferISR   = I3C_Tgt_IBI_ISR;
      
      SET_BIT(hi3c->Instance->IRR, I3C_IRR_SIR);

      /* Enable IBI end and error interrupts */
      SET_BIT(hi3c->Instance->IER, I3C_IER_IBIUSIGIE);
      SET_BIT(hi3c->Instance->SER, I3C_SER_IBIUSEN);
    }
  }

  return status;
}
/**
  * @}
  */

/** @defgroup I3C_Exported_Functions_Group7 Generic and Common functions.
  * @brief    I3C generic and common functions.
  *
@verbatim
 =======================================================================================================================
                                        ##### Generic and Common functions #####
 =======================================================================================================================
    [..]  This subsection provides a set of functions allowing to Abort transfer or to get in run-time the status
          of the peripheral.

         (+) Call the function HAL_I3C_Abort_IT() to abort the current transfer either in DMA or IT.
         (+) Call the function HAL_I3C_GetState() to get the I3C handle state.
         (+) Call the function HAL_I3C_GetError() to get the error code.
         (+) Call the function HAL_I3C_Get_ENTDAA_Payload_Info() to get BCR, DCR and PID information after ENTDAA.

@endverbatim
  * @{
  */

/**
  * @brief  Abort an I3C IT or DMA process communication with Interrupt.
  * @param  hi3c       : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration
  *                            information for the specified I3C.
  * @retval HAL Status :       Value from HAL_StatusTypeDef enumeration.
  */
HAL_StatusTypeDef HAL_I3C_Abort_IT(I3C_HandleTypeDef *hi3c)
{
  HAL_StatusTypeDef status = HAL_OK;

  /* check on the handle */
  if (hi3c == NULL)
  {
    status = HAL_ERROR;
  }
  else
  {
    if (hi3c->State != HAL_I3C_STATE_ABORT)
    {
      /* Set State at HAL_I3C_STATE_ABORT */
      hi3c->State     = HAL_I3C_STATE_ABORT;

      /* Disable Error Interrupts */
      CLEAR_BIT(hi3c->Instance->IER, I3C_IER_TESIGIE);
      CLEAR_BIT(hi3c->Instance->SER, I3C_SER_TESEN);

      hi3c->XferISR   = I3C_Abort_ISR;

      /* Flush the different Fifos to generate an automatic stop mode link to underflow or overflow detection timeout */
      /* Flush the content of Tx Fifo */
      CLEAR_BIT(hi3c->Instance->RSTR, I3C_RSTR_TXFRST);

      /* Flush the content of Rx Fifo */
      CLEAR_BIT(hi3c->Instance->RSTR, I3C_RSTR_RXFRST);

      /* Flush the content of Command Fifo */
      CLEAR_BIT(hi3c->Instance->RSTR, I3C_RSTR_CQRST);

      /* Flush the content of Response Fifo */
      CLEAR_BIT(hi3c->Instance->RSTR, I3C_RSTR_RQRST);

      /* Check on the I3C mode: Control and status FIFOs available only with controller mode */
      if (hi3c->Instance == I3CM)
      {
        /* Flush the content of IBI Status Fifo */
        CLEAR_BIT(hi3c->Instance->RSTR, I3C_RSTR_IBIQRST);
        /* Flush the content of IBI data Fifo */
        CLEAR_BIT(hi3c->Instance->RSTR, I3C_RSTR_IBIQRST);
      }

      /* Disable all DMA Requests */
      CLEAR_BIT(hi3c->Instance->CR1, I3C_CR1_DMAEN);

      if (hi3c->Instance == I3CM)
      {
        /* Note : The I3C interrupts must be enabled after unlocking current process
        to avoid the risk of I3C interrupt handle execution before current
        process unlock */
        CLEAR_BIT(hi3c->Instance->IER, I3C_IER_TESIGIE | I3C_IER_TXTSIGIE | I3C_IER_RXTSIGIE);
        CLEAR_BIT(hi3c->Instance->SER, I3C_SER_TESEN | I3C_SER_TXTSEN | I3C_SER_RXTSEN);
      }
      else
      {
        /* Note : The I3C interrupts must be enabled after unlocking current process
        to avoid the risk of I3C interrupt handle execution before current
        process unlock */
        CLEAR_BIT(hi3c->Instance->IER, I3C_IER_TESIGIE | I3C_IER_RXTSIGIE);
        CLEAR_BIT(hi3c->Instance->SER, I3C_SER_TESEN | I3C_SER_RXTSEN);
      }
    }
    else
    {
      return HAL_BUSY;
    }
  }

  return status;
}

/**
  * @brief  Return the I3C handle state.
  * @param  hi3c      : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration
  *                           information for the specified I3C.
  * @retval HAL State : [OUT] Value from HAL_I3C_StateTypeDef enumeration.
  */
HAL_I3C_StateTypeDef HAL_I3C_GetState(const I3C_HandleTypeDef *hi3c)
{
  return hi3c->State;
}

/**
  * @brief  Return the I3C error code.
  * @param  hi3c           : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration
  *                                information for the specified I3C.
  * @retval I3C Error Code : [OUT] Value from @ref I3C_ERROR_CODE_DEFINITION.
  */
uint32_t HAL_I3C_GetError(const I3C_HandleTypeDef *hi3c)
{
  return hi3c->ErrorCode;
}

/**
  * @brief  Get BCR, DCR and PID information after ENTDAA.
  * @param  hi3c     : [IN] Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                         for the specified I3C.
  * @param  ENTDAA_payload  :[IN] Payload received after ENTDAA
  * @param  pENTDAA_payload :[OUT] Pointer to an I3C_ENTDAAPayloadTypeDef structure that contains the BCR, DCR and PID
  *                          information.
  * @retval HAL Status : Value from HAL_StatusTypeDef enumeration.
  */
HAL_StatusTypeDef HAL_I3C_Get_ENTDAA_Payload_Info(I3C_HandleTypeDef *hi3c,
                                                  uint64_t ENTDAA_payload,
                                                  I3C_ENTDAAPayloadTypeDef *pENTDAA_payload)
{
  HAL_StatusTypeDef status = HAL_OK;
  uint32_t BCR;
  uint64_t PID;

  /* check on the handle */
  if (hi3c == NULL)
  {
    status = HAL_ERROR;
  }
  else
  {
    /* Check on user parameters */
    if (pENTDAA_payload == NULL)
    {
      /* Update handle error code parameter */
      hi3c->ErrorCode = HAL_I3C_ERROR_INVALID_PARAM;
      status = HAL_ERROR;
    }
    else
    {
      /* Get Bus Characterics */
      BCR = __HAL_I3C_GET_BCR(ENTDAA_payload);

      /* Retrieve BCR information */
      pENTDAA_payload->BCR.IBIPayload = __HAL_I3C_GET_IBI_PAYLOAD(BCR);
      pENTDAA_payload->BCR.IBIRequestCapable = __HAL_I3C_GET_IBI_CAPABLE(BCR);
      pENTDAA_payload->BCR.DeviceRole = __HAL_I3C_GET_CR_CAPABLE(BCR);
      pENTDAA_payload->BCR.AdvancedCapabilities = I3C_GET_ADVANCED_CAPABLE(BCR);
      pENTDAA_payload->BCR.OfflineCapable = I3C_GET_OFFLINE_CAPABLE(BCR);
      pENTDAA_payload->BCR.VirtualTargetSupport = I3C_GET_VIRTUAL_TGT(BCR);
      pENTDAA_payload->BCR.MaxDataSpeedLimitation = I3C_GET_MAX_DATA_SPEED_LIMIT(BCR);

      /* Get Device Characterics */
      pENTDAA_payload->DCR = I3C_GET_DCR(ENTDAA_payload);

      /* Get Provisioned ID */
      PID = I3C_GET_PID(ENTDAA_payload);

      /* Change PID from BigEndian to litlleEndian */
      PID = (uint64_t)((((uint64_t)I3C_BIG_TO_LITTLE_ENDIAN((uint32_t) PID) << 32)   |
                        ((uint64_t)I3C_BIG_TO_LITTLE_ENDIAN((uint32_t)(PID >> 32)))) >> 16);

      /* Retrieve PID information*/
      pENTDAA_payload->PID.MIPIMID = I3C_GET_MIPIMID(PID);
      pENTDAA_payload->PID.IDTSEL  = I3C_GET_IDTSEL(PID);
      pENTDAA_payload->PID.PartID  = I3C_GET_PART_ID(PID);
      pENTDAA_payload->PID.MIPIID  = I3C_GET_MIPIID(PID);
    }
  }

  return status;
}

/**
  * @}
  */

/**
  * @}
  */

/* Private functions -------------------------------------------------------------------------------------------------*/
/** @defgroup I3C_Private_Functions I3C Private Functions
  * @{
  */

/**
  * @brief  This function handles I3C event interrupt request.
  * @param  hi3c : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                      for the specified I3C.
  * @retval None
  */
void I3CM_Event_IRQHandler(struct __I3C_HandleTypeDef *hi3c) /* Derogation MISRAC2012-Rule-8.13 */
{
  uint32_t isrflags   = READ_REG(hi3c->Instance->ISR);
  uint32_t serits     = READ_REG(hi3c->Instance->SER);
  uint32_t ierits     = READ_REG(hi3c->Instance->IER);

  uint32_t it_masks   = (uint32_t)(isrflags & serits & ierits);

  /* I3C events treatment */
  if (hi3c->XferISR != NULL)
  {
    hi3c->XferISR(hi3c, it_masks);
  }
  else
  {
  }
}

/**
  * @brief  This function handles I3C event interrupt request.
  * @param  hi3c : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                      for the specified I3C.
  * @retval None
  */
void I3CS_Event_IRQHandler(struct __I3C_HandleTypeDef *hi3c) /* Derogation MISRAC2012-Rule-8.13 */
{
  uint32_t isrflags   = READ_REG(hi3c->Instance->ISR);
  uint32_t serits     = READ_REG(hi3c->Instance->SER);
  uint32_t ierits     = READ_REG(hi3c->Instance->IER);

  uint32_t it_masks   = (uint32_t)(isrflags & serits & ierits);

  /* I3C events treatment */
  if (hi3c->XferISR != NULL)
  {
    hi3c->XferISR(hi3c, it_masks);
  }
  else
  {
    /* I3C Dynamic Address Assgin Status ------------------------------------*/
    if ((it_masks & I3C_ISR_DAAS) == I3C_ISR_DAAS)
    {
      SET_BIT(hi3c->Instance->ISR, I3C_ISR_DAAS);
    }
  }
}

/**
  * @brief  I3C get error source.
  * @param  hi3c : [IN] Pointer to an I3C_HandleTypeDef structure that contains the configuration
  *                     information for the specified I3C.
  * @retval None
  */
void I3C_GetErrorSources(struct __I3C_HandleTypeDef *hi3c)
{
  uint32_t rspvalue = hi3c->RspValue;

  /* Check on the I3C Instance */
  if (READ_BIT(hi3c->Instance->ISR, I3C_ISR_TES) != RESET)
  {
    if (hi3c->Instance == I3CS)
    {
      /* I3C Response over_run/down_run error */
      if ((rspvalue & I3C_RSPR_ERRSTS) == HAL_I3C_RESPONSE_ERROR_OURE)
      {
        hi3c->ErrorCode |= HAL_I3C_RESPONSE_ERROR_OURE;
      }
      /* I3C Response Control Stop error */
      if ((rspvalue & I3C_RSPR_ERRSTS) == HAL_I3C_RESPONSE_ERROR_CSTOP)
      {
        hi3c->ErrorCode |= HAL_I3C_RESPONSE_ERROR_CSTOP;
      }
    }
    else
    {
      /* I3C Response crc error */
      if ((rspvalue & I3C_RSPR_ERRSTS) == HAL_I3C_RESPONSE_ERROR_CRC)
      {
        hi3c->ErrorCode |= HAL_I3C_RESPONSE_ERROR_CRC;
      }
      /* I3C Response frame error */
      if ((rspvalue & I3C_RSPR_ERRSTS) == HAL_I3C_RESPONSE_ERROR_FE)
      {
        hi3c->ErrorCode |= HAL_I3C_RESPONSE_ERROR_FE;
      }
      /* I3C Response broadcast NACK error */
      if ((rspvalue & I3C_RSPR_ERRSTS) == HAL_I3C_RESPONSE_ERROR_BNACK)
      {
        hi3c->ErrorCode |= HAL_I3C_RESPONSE_ERROR_BNACK;
      }
      /* I3C Response ENTDAA address error */
      if ((rspvalue & I3C_RSPR_ERRSTS) == HAL_I3C_RESPONSE_ERROR_ANACK)
      {
        hi3c->ErrorCode |= HAL_I3C_RESPONSE_ERROR_ANACK;
      }
      /* I3C Response I2C slave write NACK error */
      if ((rspvalue & I3C_RSPR_ERRSTS) == HAL_I3C_RESPONSE_ERROR_WNACK)
      {
        hi3c->ErrorCode |= HAL_I3C_RESPONSE_ERROR_WNACK;
      }
      /* I3C Response PEC error */
      if ((rspvalue & I3C_RSPR_ERRSTS) == HAL_I3C_RESPONSE_ERROR_PEC)
      {
        hi3c->ErrorCode |= HAL_I3C_RESPONSE_ERROR_PEC;
      }
    }
    /* I3C Response parity error */
    if ((rspvalue & I3C_RSPR_ERRSTS) == HAL_I3C_RESPONSE_ERROR_PE)
    {
      hi3c->ErrorCode |= HAL_I3C_RESPONSE_ERROR_PE;
    }
  }

  /* Check on the I3C Target error */
  if (READ_BIT(hi3c->Instance->ISR, I3C_ISR_CUS) != RESET)
  {
    /* I3C Rx FIFO Over-Run error */
    if (READ_BIT(hi3c->Instance->CCCSR, I3C_CCCSR_ORE) == 1U)
    {
      hi3c->ErrorCode |= HAL_I3C_ERROR_ORE;
    }
    /* I3C Rx FIFO Under-Run error */
    if (READ_BIT(hi3c->Instance->CCCSR, I3C_CCCSR_URE) == 1U)
    {
      hi3c->ErrorCode |= HAL_I3C_ERROR_URE;
    }

    /* I3C Frame error */
    if (READ_BIT(hi3c->Instance->CCCSR, I3C_CCCSR_FE) == 1U)
    {
      hi3c->ErrorCode |= HAL_I3C_ERROR_FE;
    }
    /* I3C Protocol error */
    if (READ_BIT(hi3c->Instance->CCCSR, I3C_CCCSR_PE) == 1U)
    {
      hi3c->ErrorCode |= HAL_I3C_ERROR_PE;
    }
    /* I3C Slave busy */
    if (READ_BIT(hi3c->Instance->CCCSR, I3C_CCCSR_SBUSY) == 1U)
    {
      hi3c->ErrorCode |= HAL_I3C_ERROR_SBUSY;
    }
  }
}

/**
  * @brief  Interrupt Sub-Routine which handles controller CCC Dynamic Address Assignment command in interrupt mode.
  * @param  hi3c       : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @param  itMasks    : [IN]  Flag Interrupt Masks flags to handle.
  * @retval HAL Status :       Value from HAL_StatusTypeDef enumeration.
  */
static HAL_StatusTypeDef I3C_Ctrl_DAA_ISR(struct __I3C_HandleTypeDef *hi3c, uint32_t itMasks)
{
  /* Check that a Dynamic Address Assignment process is ongoing */
  if (hi3c->State == HAL_I3C_STATE_BUSY_DAA)
  {
    if (hi3c->Instance == I3CM)
    {
      /* I3C Dynamic Address Assgin Status ------------------------------------*/
      if ((itMasks & I3C_ISR_RQRS) == I3C_ISR_RQRS)
      {
        /* Read ENTDAA Command response value */
        hi3c->RspValue = hi3c->Instance->RSPR;
        /* Check error status */
        if (((hi3c->RspValue >> I3C_RSPR_ERRSTS_Pos) == 0U))
        {
          CLEAR_BIT(hi3c->Instance->SER, (I3C_SER_TESEN   | I3C_SER_RQRSEN));
          CLEAR_BIT(hi3c->Instance->IER, (I3C_IER_TESIGIE | I3C_IER_RQRSIGIE));

          /* Set state to ready */
          hi3c->State = HAL_I3C_STATE_READY;

          /* Reset XferISR */
          hi3c->XferISR = NULL;
          hi3c->ErrorCode = HAL_I3C_ERROR_NONE;

          /* Call the Dynamic Address Assignment complete callback */
#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1U)
          hi3c->CtrlDAACpltCallback(hi3c);
#else
          HAL_I3C_CtrlDAACpltCallback(hi3c);
#endif /* USE_HAL_I3C_REGISTER_CALLBACKS == 1U */
        }
      }

      /* I3C Error Status ------------------------------------*/
      if ((itMasks & I3C_ISR_TES) == I3C_ISR_TES)
      {
        /* Clear Control transfer error */
        SET_BIT(hi3c->Instance->ISR, I3C_ISR_TES);
        /* Call the corresponding callback to inform upper layer of End of Transfer */
#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1)
        hi3c->ErrorCallback(hi3c);
#else
        HAL_I3C_ErrorCallback(hi3c);
#endif /* USE_HAL_I3C_REGISTER_CALLBACKS */
      }
    }
  }
  return HAL_OK;
}

/**
  * @brief  Interrupt Sub-Routine which handles target hot join event.
  * @param  hi3c       : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @param  itMasks    : [IN]  Flag Interrupt Masks flags to handle.
  * @retval HAL Status :       Value from HAL_StatusTypeDef enumeration.
  */
static HAL_StatusTypeDef I3C_Tgt_HotJoin_ISR(struct __I3C_HandleTypeDef *hi3c, uint32_t itMasks)
{
  /* I3C target receive a dynamic address update event management */
  if (I3C_CHECK_FLAG(itMasks, I3C_ISR_DAAS) != RESET)
  {
    /* Check the validity of the own dynamic address */
    if (READ_BIT(hi3c->Instance->CR0, I3C_CR0_DAV) == 1U)
    {
      /* Set state to ready */
      hi3c->State = HAL_I3C_STATE_READY;

      /* Reset XferISR */
      hi3c->XferISR = NULL;

      hi3c->ErrorCode = HAL_I3C_ERROR_NONE;

      /* Clear dynamic address update flag */
      CLEAR_BIT(hi3c->Instance->IER, I3C_IER_DAASIGIE | I3C_IER_TESIGIE);
      CLEAR_BIT(hi3c->Instance->SER, I3C_SER_DAASEN   | I3C_SER_TESEN);

#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1U)
      /* Call registered callback */
      hi3c->TgtHotJoinCallback(hi3c, (uint8_t)READ_BIT(hi3c->Instance->CR0, I3C_CR0_DA));
#else
      /* Asynchronous receive ENTDAA/RSTDAA/SETNEWDA CCC event Callback */
      HAL_I3C_TgtHotJoinCallback(hi3c, (uint8_t)READ_BIT(hi3c->Instance->CR0, I3C_CR0_DA));
#endif /* USE_HAL_I3C_REGISTER_CALLBACKS == 1U */
    }
    else
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_DYNAMIC_ADDR;

      /* Call error treatment function */
      I3C_ErrorTreatment(hi3c);
    }
  }
  
  /* I3C Error Status ------------------------------------*/
  if ((itMasks & I3C_ISR_TES) == I3C_ISR_TES)
  {
    /* Clear Control transfer error */
    SET_BIT(hi3c->Instance->ISR, I3C_ISR_TES);
    /* Call the corresponding callback to inform upper layer of End of Transfer */
#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1)
    hi3c->ErrorCallback(hi3c);
#else
    HAL_I3C_ErrorCallback(hi3c);
#endif /* USE_HAL_I3C_REGISTER_CALLBACKS */
  }
  return HAL_OK;
}

/**
  * @brief  Interrupt Sub-Routine which handles target IBI event.
  * @param  hi3c       : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @param  itMasks    : [IN]  Flag Interrupt Masks flags to handle.
  * @retval HAL Status :       Value from HAL_StatusTypeDef enumeration.
  */
static HAL_StatusTypeDef I3C_Tgt_IBI_ISR(struct __I3C_HandleTypeDef *hi3c, uint32_t itMasks)
{
  /* I3C target IBI end process event management ---------------------------------------------------------------------*/
  if (hi3c->State == HAL_I3C_STATE_BUSY_IBI)
  {
    /* I3C IBI interrupt Check */
    if ((itMasks & I3C_ISR_IBIUS) != RESET)
    {
      /* Call the Control Tx complete callback */
#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1U)
      hi3c->TgtIBIReqCpltCallback(hi3c);
#else
      HAL_I3C_TgtIBIReqCpltCallback(hi3c);
#endif /* USE_HAL_I3C_REGISTER_CALLBACKS == 1U */
    }
  }
  return HAL_OK;
}

/**
  * @brief  Interrupt Sub-Routine which handles target transmit data in Interrupt mode.
  * @param  hi3c       : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @param  itMasks    : [IN]  Flag Interrupt Masks flags to handle.
  * @retval HAL Status :       Value from HAL_StatusTypeDef enumeration.
  */
static HAL_StatusTypeDef I3C_Tgt_Tx_ISR(struct __I3C_HandleTypeDef *hi3c, uint32_t itMasks)
{
  /* Check that a Tx process is ongoing */
  if (hi3c->State == HAL_I3C_STATE_BUSY_TX)
  {
    /* I3C Tx FIFO not full interrupt Check */
    if ((itMasks & I3C_ISR_TXTS) != RESET)
    {
      if (hi3c->TxXferCount > 0U)
      {
        /* Call transmit treatment function */
        hi3c->ptrTxFunc(hi3c);
      }
    }

    /* I3C Tx response status ------------------------------------*/
    if ((itMasks & I3C_ISR_RQRS) == I3C_ISR_RQRS)
    {
      /* Read Tx Command response value */
      hi3c->RspValue = hi3c->Instance->RSPR;
      /* Check error status */
      if ((hi3c->RspValue & I3C_RSPR_ERRSTS) == RESET)
      {
        CLEAR_BIT(hi3c->Instance->SER, I3C_SER_RQRSEN);
        CLEAR_BIT(hi3c->Instance->IER, I3C_IER_RQRSIGIE);

        /* Set state to ready */
        hi3c->State = HAL_I3C_STATE_READY;
        hi3c->ErrorCode = HAL_I3C_ERROR_NONE;

        /* Reset XferISR */
        hi3c->XferISR = NULL;

        /* Call the Control Tx complete callback */
#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1U)
        hi3c->CtrlTxCpltCallback(hi3c);
#else
        HAL_I3C_CtrlTxCpltCallback(hi3c);
#endif /* USE_HAL_I3C_REGISTER_CALLBACKS == 1U */
      }
    }

    /* I3C Error Status ------------------------------------*/
    if ((itMasks & I3C_ISR_TES) == I3C_ISR_TES)
    {
      /* Clear Control transfer error */
      SET_BIT(hi3c->Instance->ISR, I3C_ISR_TES);

      /* Call the corresponding callback to inform upper layer of End of Transfer */
#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1)
      hi3c->ErrorCallback(hi3c);
#else
      HAL_I3C_ErrorCallback(hi3c);
#endif /* USE_HAL_I3C_REGISTER_CALLBACKS */
    }
  }
  return HAL_OK;
}

/**
  * @brief  Interrupt Sub-Routine which handles target receive data in Interrupt mode.
  * @param  hi3c       : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @param  itMasks    : [IN]  Flag Interrupt Masks flags to handle.
  * @retval HAL Status :       Value from HAL_StatusTypeDef enumeration.
  */
static HAL_StatusTypeDef I3C_Tgt_Rx_ISR(struct __I3C_HandleTypeDef *hi3c, uint32_t itMasks)
{
  uint32_t status = HAL_OK;

  /* Check that an Rx process is ongoing */
  if (hi3c->State == HAL_I3C_STATE_BUSY_RX)
  {
    /* I3C Rx FIFO not empty interrupt Check */
    if (READ_BIT(hi3c->Instance->ISR, I3C_ISR_RXTS) != RESET)
    {
      if (hi3c->RxXferCount > 0U)
      {
        /* Call receive treatment function */
        hi3c->ptrRxFunc(hi3c);
      }
    }
  }

  /* I3C in mode Response -------------------------------------------------*/
  if ((itMasks & I3C_ISR_RQRS) == I3C_ISR_RQRS)
  {
    hi3c->RspValue = READ_REG(hi3c->Instance->RSPR);

    /* Receive last word or words */
    if (hi3c->RxXferCount != 0)
    {
      I3C_ReceiveWordTreatment(hi3c);
    }
    
    /* Check error and transfer data size */
    if (((hi3c->RspValue & I3C_RSPR_ERRSTS) == RESET) && (((hi3c->RspValue & I3C_RSPR_DL)) == hi3c->RxXferSize))
    {
      /* I3C target frame complete event Check */
      if ((hi3c->RxXferCount == 0U))
      {
        /* Disable Rx process interrupts */
        CLEAR_BIT(hi3c->Instance->IER, I3C_SER_RXTSEN);
        CLEAR_BIT(hi3c->Instance->SER, I3C_IER_RXTSIGIE);

        hi3c->ErrorCode = HAL_I3C_ERROR_NONE;
        /* Set state to ready */
        hi3c->State     = HAL_I3C_STATE_READY;
        /* Reset XferISR */
        hi3c->XferISR = NULL;

        /* Call the receive complete callback to inform upper layer of End of Transfer */
  #if (USE_HAL_I3C_REGISTER_CALLBACKS == 1U)
        hi3c->TgtRxCpltCallback(hi3c);
  #else
        HAL_I3C_TgtRxCpltCallback(hi3c);
  #endif /* USE_HAL_I3C_REGISTER_CALLBACKS == 1U */
      }
    }
    else
    {
      /* Target receive error */
      status  = HAL_ERROR;
    }
  }

  /* I3C in mode Transmit error -------------------------------------------*/
  if ((itMasks & I3C_ISR_TES) == I3C_ISR_TES)
  {
    /* Clear transmit error flag */
    SET_BIT(hi3c->Instance ->ISR, I3C_ISR_TES);
    
    if ((hi3c->RspValue & I3C_RSPR_ERRSTS) != RESET)
    {
      /* Call the corresponding callback to inform upper layer of End of Transfer */
#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1)
      hi3c->ErrorCallback(hi3c);
#else
      HAL_I3C_ErrorCallback(hi3c);
#endif /* USE_HAL_I3C_REGISTER_CALLBACKS */
    }
  }
  
  return status;
}

#if defined(HAL_DMA_MODULE_ENABLED)
/**
  * @brief  Interrupt Sub-Routine which handles target transmit data in DMA mode.
  * @param  hi3c       : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @param  itMasks    : [IN]  Flag Interrupt Masks flags to handle.
  * @retval HAL Status :       Value from HAL_StatusTypeDef enumeration.
  */
static HAL_StatusTypeDef I3C_Tgt_Tx_DMA_ISR(struct __I3C_HandleTypeDef *hi3c, uint32_t itMasks)
{
  uint32_t status = HAL_OK;
  uint32_t dma_remain = 0U;

  /* Check that a Tx process is ongoing */
  if (hi3c->State == HAL_I3C_STATE_BUSY_TX)
  {
    /* I3C in mode Response -------------------------------------------------*/
    if ((itMasks & I3C_ISR_RQRS) != RESET)
    {
      hi3c->RspValue = READ_REG(hi3c->Instance->RSPR);
      /* I3C Target DMA transmit complete Check */
      if (hi3c->hdmatx->hdmax != NULL)
      {
        dma_remain = hi3c->hdmatx->hdmax->RemainLen;
      }
      else
      {
        dma_remain = hi3c->hdmatx->hdmah->RemainLen;
      }

      /* Check error and transfer data size */
      if ((((hi3c->RspValue & I3C_RSPR_ERRSTS) >> I3C_RSPR_ERRSTS_Pos) == RESET) && \
          (((hi3c->RspValue & I3C_RSPR_DL)     >> I3C_RSPR_DL_Pos) == hi3c->TxXferSize))
      {
        if (dma_remain == 0U)
        {
          /* Disable Rx process interrupts */
          CLEAR_BIT(hi3c->Instance->IER, I3C_SER_RXTSEN   | I3C_SER_TESEN);
          CLEAR_BIT(hi3c->Instance->SER, I3C_IER_RXTSIGIE | I3C_IER_TESIGIE);

          hi3c->ErrorCode = HAL_I3C_ERROR_NONE;

          /* Update the number of remaining data bytes */
          hi3c->TxXferCount = 0U;

          /* Set state to ready */
          hi3c->State     = HAL_I3C_STATE_READY;

          /* Reset XferISR */
          hi3c->XferISR = NULL;

          /* Clear RspStatus and RspValue value */
          hi3c->RspStatus = 0U;
          hi3c->RspValue  = 0U;

          /* Call the receive complete callback to inform upper layer of End of Transfer */
  #if (USE_HAL_I3C_REGISTER_CALLBACKS == 1U)
          hi3c->TgtTxCpltCallback(hi3c);
  #else
          HAL_I3C_TgtTxCpltCallback(hi3c);
  #endif /* USE_HAL_I3C_REGISTER_CALLBACKS == 1U */
        }
        else
        {
          /* Check response error */
          if ((hi3c->RspValue & I3C_RSPR_ERRSTS) != 0U)
          {
            hi3c->ErrorCode = HAL_I3C_ERROR_RESPONSE;
          }
          /* Check transfer size error */
          if ((hi3c->RspValue & I3C_RSPR_DL) != hi3c->TxXferSize)
          {
            hi3c->ErrorCode |= HAL_I3C_ERROR_SIZE;
          }
          /* Target receive error */
          status  = HAL_ERROR;
          /* Call the corresponding callback to inform upper layer of End of Transfer */
#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1)
          hi3c->ErrorCallback(hi3c);
#else
          HAL_I3C_ErrorCallback(hi3c);
#endif /* USE_HAL_I3C_REGISTER_CALLBACKS */
        }
      }
      else
      {
        /* Target receive error */
        status  = HAL_ERROR;
      }
    }

    /* I3C in mode Transmit error -------------------------------------------*/
    if ((itMasks & I3C_ISR_TES) != RESET)
    {
      /* Clear transmit error flag */
      SET_BIT(hi3c->Instance ->ISR, I3C_ISR_TES);
      
      if (hi3c->RspValue != 0)
      {
        /* Call the corresponding callback to inform upper layer of End of Transfer */
#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1)
        hi3c->ErrorCallback(hi3c);
#else
        HAL_I3C_ErrorCallback(hi3c);
#endif /* USE_HAL_I3C_REGISTER_CALLBACKS */
      }
    }
  }

  return status;
}

/**
  * @brief  Interrupt Sub-Routine which handles target receive data in DMA mode.
  * @param  hi3c       : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @param  itMasks    : [IN]  Flag Interrupt Masks flags to handle.
  * @retval HAL Status :       Value from HAL_StatusTypeDef enumeration.
  */
static HAL_StatusTypeDef I3C_Tgt_Rx_DMA_ISR(struct __I3C_HandleTypeDef *hi3c, uint32_t itMasks)
{
  uint32_t status = HAL_OK;
  uint32_t dma_remain = 0U;

  /* Check that a Rx process is ongoing */
  if (hi3c->State == HAL_I3C_STATE_BUSY_RX)
  {
    /* I3C in mode Response -------------------------------------------------*/
    if ((itMasks & I3C_ISR_RQRS) == I3C_ISR_RQRS)
    {
      /* Read Rx Command response value */
      hi3c->RspValue = READ_REG(hi3c->Instance->RSPR);
      /* I3C Target DMA receive complete Check */
      if (hi3c->hdmarx->hdmax != NULL)
      {
        dma_remain = hi3c->hdmarx->hdmax->RemainLen;
      }
      else
      {
        dma_remain = hi3c->hdmarx->hdmah->RemainLen;
      }

      /* Check error and transfer data size */
      if ((((hi3c->RspValue & I3C_RSPR_ERRSTS) >> I3C_RSPR_ERRSTS_Pos) == RESET) && \
          (((hi3c->RspValue & I3C_RSPR_DL)     >> I3C_RSPR_DL_Pos) == hi3c->RxXferSize))
      {
        /* Check if all data bytes are received */
        if (dma_remain == 0U)
        {
          /* Disable Rx process interrupts */
          CLEAR_BIT(hi3c->Instance->IER, I3C_IER_TESIGIE);
          CLEAR_BIT(hi3c->Instance->SER, I3C_SER_TESEN);

          hi3c->ErrorCode = HAL_I3C_ERROR_NONE;

          /* Update the number of remaining data bytes */
          hi3c->RxXferCount = 0U;

          /* Set state to ready */
          hi3c->State     = HAL_I3C_STATE_READY;

          /* Reset XferISR */
          hi3c->XferISR = NULL;

          /* Clear RspStatus and RspValue value */
          hi3c->RspStatus = 0U;
          hi3c->RspValue  = 0U;

          /* Call target receive complete callback to inform upper layer of End of Transfer */
  #if (USE_HAL_I3C_REGISTER_CALLBACKS == 1U)
          hi3c->TgtRxCpltCallback(hi3c);
  #else
          HAL_I3C_TgtRxCpltCallback(hi3c);
  #endif /* USE_HAL_I3C_REGISTER_CALLBACKS == 1U */
        }
        else
        {
          /* Check response error */
          if ((hi3c->RspValue & I3C_RSPR_ERRSTS) != 0U)
          {
            hi3c->ErrorCode = HAL_I3C_ERROR_RESPONSE;
          }
          /* Check transfer size error */
          if ((hi3c->RspValue & I3C_RSPR_DL) != hi3c->RxXferSize)
          {
            hi3c->ErrorCode |= HAL_I3C_ERROR_SIZE;
          }
          /* Target receive error */
          status  = HAL_ERROR;
          /* Call the corresponding callback to inform upper layer of End of Transfer */
#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1)
          hi3c->ErrorCallback(hi3c);
#else
          HAL_I3C_ErrorCallback(hi3c);
#endif /* USE_HAL_I3C_REGISTER_CALLBACKS */
        }
      }
      else
      {
        /* Target receive error */
        status  = HAL_ERROR;
      }
    }

    /* I3C in mode Transmit error -------------------------------------------*/
    if ((itMasks & I3C_ISR_TES) != RESET)
    {
      /* Clear transmit error flag */
      SET_BIT(hi3c->Instance ->ISR, I3C_ISR_TES);
      
      if (hi3c->RspValue != 0)
      {
        /* Call the corresponding callback to inform upper layer of End of Transfer */
#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1)
        hi3c->ErrorCallback(hi3c);
#else
        HAL_I3C_ErrorCallback(hi3c);
#endif /* USE_HAL_I3C_REGISTER_CALLBACKS */
      }
    }
  }
  return status;
}
#endif /* HAL_DMA_MODULE_ENABLED */

/**
  * @brief  Interrupt Sub-Routine which handles controller transmission in interrupt mode.
  * @param  hi3c       : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @param  itMasks    : [IN]  Flag Interrupt Masks flags to handle.
  * @retval HAL Status :       Value from HAL_StatusTypeDef enumeration.
  */
static HAL_StatusTypeDef I3C_Ctrl_Tx_ISR(struct __I3C_HandleTypeDef *hi3c, uint32_t itMasks)
{
  if (hi3c->Instance == I3CM)
  {
    /* Check that a Tx process is ongoing */
    if (hi3c->State == HAL_I3C_STATE_BUSY_TX)
    {
      /* I3C Tx FIFO not full interrupt Check */
      if ((I3C_CHECK_FLAG(itMasks, I3C_ISR_TXTS) != RESET))
      {
        if (hi3c->TxXferCount > 0U)
        {
          /* Call Transmit treatment function */
          hi3c->ptrTxFunc(hi3c);
        }
        else
        {
          /* Disable Tx process interrupts */
          CLEAR_BIT(hi3c->Instance->IER, I3C_SER_TXTSEN);
          CLEAR_BIT(hi3c->Instance->SER, I3C_IER_TXTSIGIE);
        
          /* Call the corresponding callback to inform upper layer of End of Transfer */
#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1)
          hi3c->ErrorCallback(hi3c);
#else
          HAL_I3C_ErrorCallback(hi3c);
#endif /* USE_HAL_I3C_REGISTER_CALLBACKS */
        }
      }
    }

    /* I3C Tx response status ------------------------------------*/
    if ((itMasks & I3C_ISR_RQRS) == I3C_ISR_RQRS)
    {
      /* Read Tx Command response value */
      hi3c->RspValue = hi3c->Instance->RSPR;
      /* Check error status */
      if ((hi3c->RspValue & I3C_RSPR_ERRSTS) == 0U)
      {
        if (hi3c->TxXferCount > 0)
        {
          /* Call receive treatment function */
          hi3c->ptrTxFunc(hi3c);
        }
        CLEAR_BIT(hi3c->Instance->SER, I3C_SER_RQRSEN);
        CLEAR_BIT(hi3c->Instance->IER, I3C_IER_RQRSIGIE);

        /* Set state to ready */
        hi3c->State = HAL_I3C_STATE_READY;
        hi3c->ErrorCode = HAL_I3C_ERROR_NONE;

        /* Reset XferISR */
        hi3c->XferISR = NULL;

        /* Call the Control Tx complete callback */
#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1U)
        hi3c->CtrlTxCpltCallback(hi3c);
#else
        HAL_I3C_CtrlTxCpltCallback(hi3c);
#endif /* USE_HAL_I3C_REGISTER_CALLBACKS == 1U */
      }
    }

    /* I3C Error Status ------------------------------------*/
    if ((itMasks & I3C_ISR_TES) == I3C_ISR_TES)
    {
      /* Clear Control transfer error */
      SET_BIT(hi3c->Instance->ISR, I3C_ISR_TES);

      /* Call the corresponding callback to inform upper layer of End of Transfer */
#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1)
      hi3c->ErrorCallback(hi3c);
#else
      HAL_I3C_ErrorCallback(hi3c);
#endif /* USE_HAL_I3C_REGISTER_CALLBACKS */
    }
  }
  return HAL_OK;
}

/**
  * @brief  Interrupt Sub-Routine which handles controller reception in interrupt mode.
  * @param  hi3c       : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @param  itMasks    : [IN]  Flag Interrupt Masks flags to handle.
  * @retval HAL Status :       Value from HAL_StatusTypeDef enumeration.
  */
static HAL_StatusTypeDef I3C_Ctrl_Rx_ISR(struct __I3C_HandleTypeDef *hi3c, uint32_t itMasks)
{
  /* Check that an Rx process is ongoing */
  if (hi3c->State == HAL_I3C_STATE_BUSY_RX)
  {
    /* I3C Rx FIFO not empty interrupt Check */
    if ((itMasks & I3C_ISR_RXTS) == I3C_ISR_RXTS)
    {
      if (hi3c->RxXferCount > 0U)
      {
        /* Call receive treatment function */
        hi3c->ptrRxFunc(hi3c);
      }
      else
      {
        /* Disable Rx process interrupts */
        CLEAR_BIT(hi3c->Instance->IER, I3C_SER_RXTSEN);
        CLEAR_BIT(hi3c->Instance->SER, I3C_IER_RXTSIGIE);
      
        /* Call the corresponding callback to inform upper layer of End of Transfer */
#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1)
        hi3c->ErrorCallback(hi3c);
#else
        HAL_I3C_ErrorCallback(hi3c);
#endif /* USE_HAL_I3C_REGISTER_CALLBACKS */
      }
    }
  }

  /* I3C Rx response status ------------------------------------*/
  if ((itMasks & I3C_ISR_RQRS) == I3C_ISR_RQRS)
  {
    /* Read Rx Command response value */
    hi3c->RspValue = hi3c->Instance->RSPR;
    /* Check error status */
    if ((hi3c->RspValue & I3C_RSPR_ERRSTS) == 0U)
    {
      if (hi3c->RxXferCount > 0)
      {
        /* Call receive treatment function */
        hi3c->ptrRxFunc(hi3c);
      }
      CLEAR_BIT(hi3c->Instance->SER, I3C_SER_RQRSEN);
      CLEAR_BIT(hi3c->Instance->IER, I3C_IER_RQRSIGIE);

      /* Set state to ready */
      hi3c->State = HAL_I3C_STATE_READY;
      hi3c->ErrorCode = HAL_I3C_ERROR_NONE;

      /* Reset XferISR */
      hi3c->XferISR = NULL;

      /* Call the Control Rx complete callback */
#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1U)
      hi3c->CtrlRxCpltCallback(hi3c);
#else
      HAL_I3C_CtrlRxCpltCallback(hi3c);
#endif /* USE_HAL_I3C_REGISTER_CALLBACKS == 1U */
    }
  }

  /* I3C Error Status ------------------------------------*/
  if ((itMasks & I3C_ISR_TES) == I3C_ISR_TES)
  {
    /* Clear Control transfer error */
    SET_BIT(hi3c->Instance->ISR, I3C_ISR_TES);

    /* Call the corresponding callback to inform upper layer of End of Transfer */
#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1)
    hi3c->ErrorCallback(hi3c);
#else
    HAL_I3C_ErrorCallback(hi3c);
#endif /* USE_HAL_I3C_REGISTER_CALLBACKS */
  }
  return HAL_OK;
}

#if defined(HAL_DMA_MODULE_ENABLED)
/**
  * @brief  Interrupt Sub-Routine which handles controller transmit data in DMA mode.
  * @param  hi3c       : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @param  itMasks    : [IN]  Flag Interrupt Masks flags to handle.
  * @retval HAL Status :       Value from HAL_StatusTypeDef enumeration.
  */
static HAL_StatusTypeDef I3C_Ctrl_Tx_DMA_ISR(struct __I3C_HandleTypeDef *hi3c, uint32_t itMasks)
{
  uint32_t dma_remain;
  /* Check that a Tx process is ongoing */
  if (hi3c->State == HAL_I3C_STATE_BUSY_TX)
  {
    /* I3C Tx response status ------------------------------------*/
    if ((itMasks & I3C_ISR_RQRS) == I3C_ISR_RQRS)
    {
      /* Read Tx Command response value */
      hi3c->RspValue = hi3c->Instance->RSPR;
      /* I3C Control frame complete event Check */
      if (hi3c->hdmatx->hdmax != NULL)
      {
        dma_remain = hi3c->hdmatx->hdmax->RemainLen;
      }
      else
      {
        dma_remain = hi3c->hdmatx->hdmah->RemainLen;
      }

      /* Check if all data bytes are transmitted */
      if (dma_remain == 0U)
      {
        if ((hi3c->RspValue & I3C_RSPR_ERRSTS) == 0U)
        {
          /* Disable Tx process interrupts */
          CLEAR_BIT(hi3c->Instance->IER, I3C_IER_TESIGIE);
          CLEAR_BIT(hi3c->Instance->SER, I3C_SER_TESEN);

          /* Set state to ready */
          hi3c->State = HAL_I3C_STATE_READY;

          /* Reset XferISR */
          hi3c->XferISR = NULL;

          hi3c->ErrorCode = HAL_I3C_ERROR_NONE;

          /* Update the number of remaining data bytes */
          hi3c->TxXferCount = 0U;

          /* Clear RspStatus and RspValue value */
          hi3c->RspStatus = 0U;
          hi3c->RspValue  = 0U;

          /* Call controller transmit complete callback to inform upper layer of End of Transfer */
#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1U)
          hi3c->CtrlTxCpltCallback(hi3c);
#else
          HAL_I3C_CtrlTxCpltCallback(hi3c);
#endif /* USE_HAL_I3C_REGISTER_CALLBACKS == 1U */
        }
        else
        {
          /* Call the corresponding callback to inform upper layer of End of Transfer */
#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1)
          hi3c->ErrorCallback(hi3c);
#else
          HAL_I3C_ErrorCallback(hi3c);
#endif /* USE_HAL_I3C_REGISTER_CALLBACKS */
        }
      }
      else
      {
        hi3c->ErrorCode = HAL_I3C_ERROR_SIZE;

        /* Call error treatment function */
        I3C_ErrorTreatment(hi3c);
      }
    }
  }

  /* I3C Error Status ------------------------------------*/
  if ((itMasks & I3C_ISR_TES) == I3C_ISR_TES)
  {
    /* Clear Control transfer error */
    SET_BIT(hi3c->Instance->ISR, I3C_ISR_TES);

    /* Call the corresponding callback to inform upper layer of End of Transfer */
#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1)
    hi3c->ErrorCallback(hi3c);
#else
    HAL_I3C_ErrorCallback(hi3c);
#endif /* USE_HAL_I3C_REGISTER_CALLBACKS */
  }
  return HAL_OK;
}

/**
  * @brief  Interrupt Sub-Routine which handles controller receive data in DMA mode.
  * @param  hi3c       : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @param  itMasks    : [IN]  Flag Interrupt Masks flags to handle.
  * @retval HAL Status :       Value from HAL_StatusTypeDef enumeration.
  */
static HAL_StatusTypeDef I3C_Ctrl_Rx_DMA_ISR(struct __I3C_HandleTypeDef *hi3c, uint32_t itMasks)
{
  uint32_t dma_remain;
  /* Check that a Rx process is ongoing */
  if (hi3c->State == HAL_I3C_STATE_BUSY_RX)
  {
    /* I3C Rx response status ------------------------------------*/
    if ((itMasks & I3C_ISR_RQRS) == I3C_ISR_RQRS)
    {
      /* Read Rx Command response value */
      hi3c->RspValue = hi3c->Instance->RSPR;
      /* I3C Control frame complete event Check */
      if (hi3c->hdmarx->hdmax != NULL)
      {
        dma_remain = hi3c->hdmarx->hdmax->RemainLen;
      }
      else
      {
        dma_remain = hi3c->hdmarx->hdmah->RemainLen;
      }
      
      /* Check if all data bytes are transmitted */
      if (dma_remain == 0U)
      {
        if ((hi3c->RspValue & I3C_RSPR_ERRSTS) == 0U)
        {
          /* Disable Rx process interrupts */
          CLEAR_BIT(hi3c->Instance->IER, I3C_IER_TESIGIE);
          CLEAR_BIT(hi3c->Instance->SER, I3C_SER_TESEN);

          /* Set state to ready */
          hi3c->State = HAL_I3C_STATE_READY;

          /* Reset XferISR */
          hi3c->XferISR = NULL;

          hi3c->ErrorCode = HAL_I3C_ERROR_NONE;

          /* Update the number of remaining data bytes */
          hi3c->TxXferCount = 0U;

          /* Clear RspStatus and RspValue value */
          hi3c->RspStatus = 0U;
          hi3c->RspValue  = 0U;

          /* Call Target transmit complete callback to inform upper layer of End of Transfer */
  #if (USE_HAL_I3C_REGISTER_CALLBACKS == 1U)
          hi3c->CtrlRxCpltCallback(hi3c);
  #else
          HAL_I3C_CtrlRxCpltCallback(hi3c);
  #endif /* USE_HAL_I3C_REGISTER_CALLBACKS == 1U */
        }
        else
        {
          /* Call the corresponding callback to inform upper layer of End of Transfer */
#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1)
          hi3c->ErrorCallback(hi3c);
#else
          HAL_I3C_ErrorCallback(hi3c);
#endif /* USE_HAL_I3C_REGISTER_CALLBACKS */
        }
      }
      else
      {
        hi3c->ErrorCode = HAL_I3C_ERROR_SIZE;

        /* Call error treatment function */
        I3C_ErrorTreatment(hi3c);
      }
    }
  }

  /* I3C Error Status ------------------------------------*/
  if ((itMasks & I3C_ISR_TES) == I3C_ISR_TES)
  {
    /* Clear Control transfer error */
    SET_BIT(hi3c->Instance->ISR, I3C_ISR_TES);

    /* Call the corresponding callback to inform upper layer of End of Transfer */
#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1)
    hi3c->ErrorCallback(hi3c);
#else
    HAL_I3C_ErrorCallback(hi3c);
#endif /* USE_HAL_I3C_REGISTER_CALLBACKS */
  }
  return HAL_OK;
}

#endif /* HAL_DMA_MODULE_ENABLED */

/**
  * @brief  Interrupt Sub-Routine which handles abort process in interrupt mode.
  * @param  hi3c       : [IN]  Pointer to an I3C_HandleTypeDef structure that contains the configuration information
  *                            for the specified I3C.
  * @param  itMasks    : [IN]  Flag Interrupt Masks flags to handle.
  * @retval HAL Status :       Value from HAL_StatusTypeDef enumeration.
  */
static HAL_StatusTypeDef I3C_Abort_ISR(struct __I3C_HandleTypeDef *hi3c, uint32_t itMasks)
{
  /* Check that an Abort process is ongoing */
  if (hi3c->State == HAL_I3C_STATE_ABORT)
  {
    /* I3C Rx FIFO not empty interrupt Check */
    if (I3C_CHECK_FLAG(itMasks, I3C_ISR_RXTS) != RESET)
    {
      /* Flush remaining Rx data */
      SET_BIT(hi3c->Instance->RSTR, I3C_RSTR_RXFRST);
    }

    /* I3C Abort frame complete event Check */
    /* Evenif abort is called, the Frame completion can arrive if abort is requested at the end of the processus */
    /* Evenif completion occurs, treat this end of processus as abort completion process */
    if (hi3c->RspValue != RESET)
    {
      /* Call error treatment function */
      I3C_ErrorTreatment(hi3c);
    }
  }
  return HAL_OK;
}


#if defined(HAL_DMA_MODULE_ENABLED)
/**
  * @brief  DMA I3C transmit data process complete callback.
  * @param  hdma : [IN] Pointer to a DMA_HandleTypeDef structure that contains the configuration information
  *                     for the specified DMA channel.
  * @retval None
  */
static void I3C_DMAXDataTransmitCplt(DMAX_HandleTypeDef *hdma)
{
  /* Get the address of the I3C handle : Derogation MISRAC2012-Rule-11.5 */
  I3C_HandleTypeDef *hi3c = (I3C_HandleTypeDef *)(((DMAX_HandleTypeDef *)hdma)->Parent);

  /* Disable Tx DMA Request */
  CLEAR_BIT(hi3c->Instance->CR1, I3C_CR1_DMAEN);
}

/**
  * @brief  DMA I3C receive data process complete callback.
  * @param  hdma : [IN] Pointer to a DMA_HandleTypeDef structure that contains the configuration information
  *                     for the specified DMA channel.
  * @retval None
  */
static void I3C_DMAXDataReceiveCplt(DMAX_HandleTypeDef *hdma)
{
  /* Get the address of the I3C handle : Derogation MISRAC2012-Rule-11.5 */
  I3C_HandleTypeDef *hi3c = (I3C_HandleTypeDef *)(((DMAX_HandleTypeDef *)hdma)->Parent);

  /* Disable Rx DMA Request */
  CLEAR_BIT(hi3c->Instance->CR1, I3C_CR1_DMAEN);
}

/**
  * @brief  DMA I3C communication error callback.
  * @param  hdma : [IN] Pointer to a DMA_HandleTypeDef structure that contains the configuration information
  *                     for the specified DMA channel.
  * @retval None
  */
static void I3C_DMAXError(DMAX_HandleTypeDef *hdma)
{
  /* Just to solve MisraC error then to be removed */
  /* Derogation MISRAC2012-Rule-11.5 */
  I3C_HandleTypeDef *hi3c = (I3C_HandleTypeDef *)(((DMAX_HandleTypeDef *)hdma)->Parent);

  hi3c->ErrorCode |= HAL_I3C_ERROR_DMA;
}

/**
  * @brief DMA I3C communication abort callback to be called at end of DMA Abort procedure.
  * @param  hdma : [IN] Pointer to a DMA_HandleTypeDef structure that contains the configuration information
  *                     for the specified DMA channel.
  * @retval None
  */
static void I3C_DMAXAbort(DMAX_HandleTypeDef *hdma)
{
  /* Derogation MISRAC2012-Rule-11.5 */
  I3C_HandleTypeDef *hi3c = (I3C_HandleTypeDef *)(((DMAX_HandleTypeDef *)hdma)->Parent);

  /* Reset Tx DMA AbortCpltCallback */
  if (hi3c->hdmatx != NULL)
  {
    hi3c->hdmatx->hdmax->XferAbortCallback = NULL;
  }

  /* Reset Rx DMA AbortCpltCallback */
  if (hi3c->hdmarx != NULL)
  {
    hi3c->hdmarx->hdmax->XferAbortCallback = NULL;
  }

  I3C_TreatErrorCallback(hi3c);
}
#endif /* HAL_DMA_MODULE_ENABLED */

#if defined(HAL_DMA_MODULE_ENABLED)
/**
  * @brief  DMA I3C transmit data process complete callback.
  * @param  hdma : [IN] Pointer to a DMA_HandleTypeDef structure that contains the configuration information
  *                     for the specified DMA channel.
  * @retval None
  */
static void I3C_DMAHDataTransmitCplt(DMAH_HandleTypeDef *hdma)
{
  /* Get the address of the I3C handle : Derogation MISRAC2012-Rule-11.5 */
  I3C_HandleTypeDef *hi3c = (I3C_HandleTypeDef *)(((DMAH_HandleTypeDef *)hdma)->Parent);

  /* Disable Tx DMA Request */
  CLEAR_BIT(hi3c->Instance->CR1, I3C_CR1_DMAEN);
}

/**
  * @brief  DMA I3C receive data process complete callback.
  * @param  hdma : [IN] Pointer to a DMA_HandleTypeDef structure that contains the configuration information
  *                     for the specified DMA channel.
  * @retval None
  */
static void I3C_DMAHDataReceiveCplt(DMAH_HandleTypeDef *hdma)
{
  /* Get the address of the I3C handle : Derogation MISRAC2012-Rule-11.5 */
  I3C_HandleTypeDef *hi3c = (I3C_HandleTypeDef *)(((DMAH_HandleTypeDef *)hdma)->Parent);

  /* Disable Rx DMA Request */
  CLEAR_BIT(hi3c->Instance->CR1, I3C_CR1_DMAEN);
}

/**
  * @brief  DMA I3C communication error callback.
  * @param  hdma : [IN] Pointer to a DMA_HandleTypeDef structure that contains the configuration information
  *                     for the specified DMA channel.
  * @retval None
  */
static void I3C_DMAHError(DMAH_HandleTypeDef *hdma)
{
  /* Just to solve MisraC error then to be removed */
  /* Derogation MISRAC2012-Rule-11.5 */
  I3C_HandleTypeDef *hi3c = (I3C_HandleTypeDef *)(((DMAH_HandleTypeDef *)hdma)->Parent);

  hi3c->ErrorCode |= HAL_I3C_ERROR_DMA;
}

/**
  * @brief DMA I3C communication abort callback to be called at end of DMA Abort procedure.
  * @param  hdma : [IN] Pointer to a DMA_HandleTypeDef structure that contains the configuration information
  *                     for the specified DMA channel.
  * @retval None
  */
static void I3C_DMAHAbort(DMAH_HandleTypeDef *hdma)
{
  /* Derogation MISRAC2012-Rule-11.5 */
  I3C_HandleTypeDef *hi3c = (I3C_HandleTypeDef *)(((DMAH_HandleTypeDef *)hdma)->Parent);

  /* Reset Tx DMA AbortCpltCallback */
  if (hi3c->hdmatx != NULL)
  {
    hi3c->hdmatx->hdmah->XferAbortCallback = NULL;
  }

  /* Reset Rx DMA AbortCpltCallback */
  if (hi3c->hdmarx != NULL)
  {
    hi3c->hdmarx->hdmah->XferAbortCallback = NULL;
  }

  I3C_TreatErrorCallback(hi3c);
}
#endif /* HAL_DMA_MODULE_ENABLED */

/**
  * @brief  I3C transmit by word.
  * @param  hi3c : [IN] Pointer to an I3C_HandleTypeDef structure that contains the configuration
  *                     information for the specified I3C.
  * @retval None
  */
static void I3C_TransmitWordTreatment(I3C_HandleTypeDef *hi3c)
{
  /* Check TX FIFO not empty flag */
  while (READ_BIT(hi3c->Instance->BSR1, I3C_BSR1_TXBEL) != RESET)
  {
    /* Store received bytes in the Tx buffer */
    hi3c->Instance->DR = *((uint32_t *)hi3c->pXferData->TxBuf.pBuffer);
    
    if (hi3c->TxXferCount > 4U)
    {
      hi3c->pXferData->TxBuf.pBuffer += 4;
      hi3c->TxXferCount -= 4;
    }
    else
    {
      /* Decrement remaining bytes counter */
      hi3c->TxXferCount = 0;

      /* Disable Tx interrupt enable */
      CLEAR_BIT(hi3c->Instance->IER, I3C_IER_TXTSIGIE);
      CLEAR_BIT(hi3c->Instance->SER, I3C_SER_TXTSEN);
      break;
    }
  }
}

/**
  * @brief  I3C receive by word.
  * @param  hi3c : [IN] Pointer to an I3C_HandleTypeDef structure that contains the configuration
  *                     information for the specified I3C.
  * @retval None
  */
static void I3C_ReceiveWordTreatment(I3C_HandleTypeDef *hi3c)
{
  uint32_t last_data;

  /* Check RX FIFO not empty flag */
  while (READ_BIT(hi3c->Instance->BSR1, I3C_BSR1_RXBLR) != RESET)
  {
    /* Store received bytes in the Rx buffer */
    if (hi3c->RxXferCount >= 4)
    {
      /* Store received bytes in the Rx buffer */
      *((uint32_t *)hi3c->pXferData->RxBuf.pBuffer) = hi3c->Instance->DR;

      /* Increment Buffer pointer */
      hi3c->pXferData->RxBuf.pBuffer += 4;
      /* Decrement remaining bytes counter */
      hi3c->RxXferCount -= 4;
    }
    else
    {
      last_data = hi3c->Instance->DR;

      while (hi3c->RxXferCount)
      {
        *((uint8_t *)hi3c->pXferData->RxBuf.pBuffer) = (last_data & 0xFF);
        hi3c->pXferData->RxBuf.pBuffer ++;
        hi3c->RxXferCount --;
        /* Reset counter as last modulo word Rx data received */
        last_data >>= 8;
      }
    }
    
    if (hi3c->RxXferCount == 0U)
    {
      /* Disable Rx interrupt enable */
      CLEAR_BIT(hi3c->Instance->IER, I3C_IER_RXTSIGIE);
      CLEAR_BIT(hi3c->Instance->SER, I3C_SER_RXTSEN);
    }
  }
}

/**
  * @brief  I3C error treatment.
  * @param  hi3c : [IN] Pointer to an I3C_HandleTypeDef structure that contains the configuration
  *                     information for the specified I3C.
  * @retval None
  */
static void I3C_ErrorTreatment(I3C_HandleTypeDef *hi3c)
{
  HAL_I3C_StateTypeDef tmpstate = hi3c->State;
  uint32_t dmaabortongoing = 0U;

  /* Check on the state */
  if (tmpstate == HAL_I3C_STATE_BUSY)
  {
    /* Set state to ready */
    hi3c->State = HAL_I3C_STATE_READY;

    /* Reset XferISR */
    hi3c->XferISR = NULL;

    /* Disable all interrupts related to busy state */
    CLEAR_BIT(hi3c->Instance->IER, I3C_IER_TESIGIE | I3C_ISR_IBIUS);
    CLEAR_BIT(hi3c->Instance->SER, I3C_SER_TESEN | I3C_SER_IBIUSEN);
  }
  else
  {
    /* Disable all interrupts related to busy Tx and Rx state */
    CLEAR_BIT(hi3c->Instance->IER, I3C_IER_TESIGIE | I3C_IER_TXTSIGIE | I3C_IER_RXTSIGIE);
    CLEAR_BIT(hi3c->Instance->SER, I3C_SER_TESEN | I3C_SER_TXTSEN | I3C_SER_RXTSEN);

    /* Reset Tx counter */
    hi3c->TxXferCount = 0U;

    /* Reset Rx counter */
    hi3c->RxXferCount = 0U;

    /* Reset Tx function pointer */
    hi3c->ptrTxFunc = NULL;

    /* Reset Rx function pointer */
    hi3c->ptrRxFunc = NULL;

    /* Reset Context pointer */
    hi3c->pXferData = NULL;

    /* Flush all FIFOs */
    /* Flush the content of Tx Fifo */
    SET_BIT(hi3c->Instance->RSTR, I3C_RSTR_TXFRST);

    /* Flush the content of Rx Fifo */
    SET_BIT(hi3c->Instance->RSTR, I3C_RSTR_RXFRST);

#if defined(HAL_DMA_MODULE_ENABLED)

    /* Abort RX DMA transfer if any */
    if (hi3c->hdmarx != NULL)
    {
      /* Disable Rx DMA Request */
      CLEAR_BIT(hi3c->Instance->CR1, I3C_CR1_DMAEN);

      /* Check DMA state */
      if (HAL_DMA_GetState(hi3c->hdmarx) != HAL_DMA_STATE_READY)
      {
        /* Set the I3C DMA Abort callback : will lead to call HAL_I3C_AbortCpltCallback()
           at end of DMA abort procedure */
        if (hi3c->hdmarx->hdmax != NULL)
        {
          hi3c->hdmarx->hdmax->XferAbortCallback = I3C_DMAXAbort;
        }
        else
        {
          hi3c->hdmarx->hdmah->XferAbortCallback = I3C_DMAHAbort;
        }

        /* DMA abort on going */
        dmaabortongoing = 1U;

        /* Abort DMA RX */
        if (HAL_DMA_Abort_IT(hi3c->hdmarx) != HAL_OK)
        {
          if (hi3c->hdmarx->hdmax != NULL)
          {
            /* Call Directly XferAbortCallback function in case of error */
            hi3c->hdmarx->hdmax->XferAbortCallback(hi3c->hdmarx->hdmax);
          }
          else
          {
            /* Call Directly XferAbortCallback function in case of error */
            hi3c->hdmarx->hdmah->XferAbortCallback(hi3c->hdmarx->hdmah);
          }
        }
      }
    }

    /* Abort TX DMA transfer if any */
    if (hi3c->hdmatx != NULL)
    {
      /* Disable Tx DMA Request */
      CLEAR_BIT(hi3c->Instance->CR1, I3C_CR1_DMAEN);

      /* Check DMA state */
      if (HAL_DMA_GetState(hi3c->hdmatx) != HAL_DMA_STATE_READY)
      {
        /* Set the I3C DMA Abort callback : will lead to call HAL_I3C_AbortCpltCallback()
           at end of DMA abort procedure */
        if (hi3c->hdmatx->hdmax != NULL)
        {
          hi3c->hdmatx->hdmax->XferAbortCallback = I3C_DMAXAbort;
        }
        else
        {
          hi3c->hdmatx->hdmah->XferAbortCallback = I3C_DMAHAbort;
        }

        /* DMA abort on going */
        dmaabortongoing = 1U;

        /* Abort DMA TX */
        if (HAL_DMA_Abort_IT(hi3c->hdmatx) != HAL_OK)
        {
          if (hi3c->hdmatx->hdmax != NULL)
          {
            /* Call Directly XferAbortCallback function in case of error */
            hi3c->hdmatx->hdmax->XferAbortCallback(hi3c->hdmatx->hdmax);
          }
          else
          {
            /* Call Directly XferAbortCallback function in case of error */
            hi3c->hdmatx->hdmah->XferAbortCallback(hi3c->hdmatx->hdmah);
          }
        }
      }
    }
#endif /* HAL_DMA_MODULE_ENABLED */
  }

  /* Call Error callback if there is no DMA abort on going */
  if (dmaabortongoing == 0U)
  {
    I3C_TreatErrorCallback(hi3c);
  }
}

/**
  * @brief  I3C Error callback treatment.
  * @param  hi3c : [IN] Pointer to an I3C_HandleTypeDef structure that contains the configuration
  *                     information for the specified I3C.
  * @retval None
  */
static void I3C_TreatErrorCallback(I3C_HandleTypeDef *hi3c)
{
  if (hi3c->State == HAL_I3C_STATE_ABORT)
  {
    /* Set state to ready */
    hi3c->State = HAL_I3C_STATE_READY;

    /* Reset XferISR */
    hi3c->XferISR = NULL;

    /* Call the corresponding callback to inform upper layer of End of Transfer */
#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1)
    hi3c->AbortCpltCallback(hi3c);
#else
    HAL_I3C_AbortCpltCallback(hi3c);
#endif /* USE_HAL_I3C_REGISTER_CALLBACKS */
  }
  else
  {
    /* Set state to ready */
    hi3c->State = HAL_I3C_STATE_READY;

    /* Reset XferISR */
    hi3c->XferISR = NULL;

    /* Call the corresponding callback to inform upper layer of End of Transfer */
#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1)
    hi3c->ErrorCallback(hi3c);
#else
    HAL_I3C_ErrorCallback(hi3c);
#endif /* USE_HAL_I3C_REGISTER_CALLBACKS */
  }
}

/**
  * @}
  */

#endif /* HAL_I3C_MODULE_ENABLED */

/**
  * @}
  */

/**
  * @}
  */
