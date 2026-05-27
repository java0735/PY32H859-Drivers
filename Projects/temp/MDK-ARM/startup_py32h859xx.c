/******************************************************************************
 * @file    startup_py32h859xx.c
 * @author  MCU Application Team
 * @brief   CMSIS-Core Device Startup File for Cortex-M52 Device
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
#include "py32h8xx.h"

/*----------------------------------------------------------------------------
  External References
 *----------------------------------------------------------------------------*/
extern uint32_t __INITIAL_SP;
extern uint32_t __STACK_LIMIT;
#if defined (__ARM_FEATURE_CMSE) && (__ARM_FEATURE_CMSE == 3U)
extern uint32_t __STACK_SEAL;
#endif

extern __NO_RETURN void __PROGRAM_START(void);

/*----------------------------------------------------------------------------
  Internal References
 *----------------------------------------------------------------------------*/
__NO_RETURN void Reset_Handler  (void);
            void Default_Handler(void);

/*----------------------------------------------------------------------------
  Exception / Interrupt Handler
 *----------------------------------------------------------------------------*/
/* Exceptions */
void NMI_Handler               (void) __attribute__ ((weak, alias("Default_Handler")));
void HardFault_Handler         (void) __attribute__ ((weak));
void MemManage_Handler         (void) __attribute__ ((weak, alias("Default_Handler")));
void BusFault_Handler          (void) __attribute__ ((weak, alias("Default_Handler")));
void UsageFault_Handler        (void) __attribute__ ((weak, alias("Default_Handler")));
void SecureFault_Handler       (void) __attribute__ ((weak, alias("Default_Handler")));
void SVC_Handler               (void) __attribute__ ((weak, alias("Default_Handler")));
void DebugMon_Handler          (void) __attribute__ ((weak, alias("Default_Handler")));
void PendSV_Handler            (void) __attribute__ ((weak, alias("Default_Handler")));
void SysTick_Handler           (void) __attribute__ ((weak, alias("Default_Handler")));

void PVD_IRQHandler               (void) __attribute__ ((weak, alias("Default_Handler")));
void DTS_IRQHandler               (void) __attribute__ ((weak, alias("Default_Handler")));
void RCC_IRQHandler               (void) __attribute__ ((weak, alias("Default_Handler")));
void LOCKUP_IRQHandler            (void) __attribute__ ((weak, alias("Default_Handler")));
void CACHE_ECC_IRQHandler         (void) __attribute__ ((weak, alias("Default_Handler")));
void TCM_ECC_IRQHandler           (void) __attribute__ ((weak, alias("Default_Handler")));
void BCKRAM_ECC_IRQHandler        (void) __attribute__ ((weak, alias("Default_Handler")));
void FPU_IRQHandler               (void) __attribute__ ((weak, alias("Default_Handler")));
void FLASH_IRQHandler             (void) __attribute__ ((weak, alias("Default_Handler")));
void RTC_S_IRQHandler             (void) __attribute__ ((weak, alias("Default_Handler")));
void TAMP_IRQHandler              (void) __attribute__ ((weak, alias("Default_Handler")));
void RCC_S_IRQHandler             (void) __attribute__ ((weak, alias("Default_Handler")));
void FLASH_S_IRQHandler           (void) __attribute__ ((weak, alias("Default_Handler")));
void RTC_IRQHandler               (void) __attribute__ ((weak, alias("Default_Handler")));
void IWDG_IRQHandler              (void) __attribute__ ((weak, alias("Default_Handler")));
void WWDG_IRQHandler              (void) __attribute__ ((weak, alias("Default_Handler")));
void EXTI10_IRQHandler            (void) __attribute__ ((weak, alias("Default_Handler")));
void EXTI11_IRQHandler            (void) __attribute__ ((weak, alias("Default_Handler")));
void EXTI12_IRQHandler            (void) __attribute__ ((weak, alias("Default_Handler")));
void EXTI13_IRQHandler            (void) __attribute__ ((weak, alias("Default_Handler")));
void EXTI14_IRQHandler            (void) __attribute__ ((weak, alias("Default_Handler")));
void EXTI15_IRQHandler            (void) __attribute__ ((weak, alias("Default_Handler")));
void EXTI16_IRQHandler            (void) __attribute__ ((weak, alias("Default_Handler")));
void EXTI17_IRQHandler            (void) __attribute__ ((weak, alias("Default_Handler")));
void EXTI18_IRQHandler            (void) __attribute__ ((weak, alias("Default_Handler")));
void EXTI19_IRQHandler            (void) __attribute__ ((weak, alias("Default_Handler")));
void EXTI110_IRQHandler           (void) __attribute__ ((weak, alias("Default_Handler")));
void EXTI111_IRQHandler           (void) __attribute__ ((weak, alias("Default_Handler")));
void EXTI112_IRQHandler           (void) __attribute__ ((weak, alias("Default_Handler")));
void EXTI113_IRQHandler           (void) __attribute__ ((weak, alias("Default_Handler")));
void EXTI114_IRQHandler           (void) __attribute__ ((weak, alias("Default_Handler")));
void EXTI115_IRQHandler           (void) __attribute__ ((weak, alias("Default_Handler")));
void TES_IRQHandler               (void) __attribute__ ((weak, alias("Default_Handler")));
void TZC_IRQHandler               (void) __attribute__ ((weak, alias("Default_Handler")));
void OTFDEC_IRQHandler            (void) __attribute__ ((weak, alias("Default_Handler")));
void TEN_IRQHandler               (void) __attribute__ ((weak, alias("Default_Handler")));
void ADC1_IRQHandler              (void) __attribute__ ((weak, alias("Default_Handler")));
void ADC2_IRQHandler              (void) __attribute__ ((weak, alias("Default_Handler")));
void CSI1_IRQHandler              (void) __attribute__ ((weak, alias("Default_Handler")));
void CSI2_IRQHandler              (void) __attribute__ ((weak, alias("Default_Handler")));
void DAC1_IRQHandler              (void) __attribute__ ((weak, alias("Default_Handler")));
void DAC2_IRQHandler              (void) __attribute__ ((weak, alias("Default_Handler")));
void ESMC_IRQHandler              (void) __attribute__ ((weak, alias("Default_Handler")));
void PHAB_ERR_IRQHandler          (void) __attribute__ ((weak, alias("Default_Handler")));
void NPU0_IRQHandler              (void) __attribute__ ((weak, alias("Default_Handler")));
void VI200_MCM0_INT_IRQHandler    (void) __attribute__ ((weak, alias("Default_Handler")));
void VI200_CH0_IRQHandler         (void) __attribute__ ((weak, alias("Default_Handler")));
void VI200_CH1_IRQHandler         (void) __attribute__ ((weak, alias("Default_Handler")));
void DSI_IRQHandler               (void) __attribute__ ((weak, alias("Default_Handler")));
void DC_IRQHandler                (void) __attribute__ ((weak, alias("Default_Handler")));
void ISP_IRQHandler               (void) __attribute__ ((weak, alias("Default_Handler")));
void JPEG_IRQHandler              (void) __attribute__ ((weak, alias("Default_Handler")));
void VPU_IRQHandler               (void) __attribute__ ((weak, alias("Default_Handler")));
void ISP_MI_IRQHandler            (void) __attribute__ ((weak, alias("Default_Handler")));
void ISP_VI_IRQHandler            (void) __attribute__ ((weak, alias("Default_Handler")));
void GPU2D_IRQHandler             (void) __attribute__ ((weak, alias("Default_Handler")));
void GPU2D_SYS_IRQHandler         (void) __attribute__ ((weak, alias("Default_Handler")));
void GPU2D_ICACHE_IRQHandler      (void) __attribute__ ((weak, alias("Default_Handler")));
void DMAX_CH0_IRQHandler          (void) __attribute__ ((weak, alias("Default_Handler")));
void DMAX_CH1_IRQHandler          (void) __attribute__ ((weak, alias("Default_Handler")));
void DMAX_CH2_IRQHandler          (void) __attribute__ ((weak, alias("Default_Handler")));
void DMAX_CH3_IRQHandler          (void) __attribute__ ((weak, alias("Default_Handler")));
void DMAX_CH4_IRQHandler          (void) __attribute__ ((weak, alias("Default_Handler")));
void DMAX_CH5_IRQHandler          (void) __attribute__ ((weak, alias("Default_Handler")));
void DMAX_CH6_IRQHandler          (void) __attribute__ ((weak, alias("Default_Handler")));
void DMAX_CH7_IRQHandler          (void) __attribute__ ((weak, alias("Default_Handler")));
void DMAX_COM_IRQHandler          (void) __attribute__ ((weak, alias("Default_Handler")));
void DMAX_COM_S_IRQHandler        (void) __attribute__ ((weak, alias("Default_Handler")));
void DMAX_S_VIO_ERR_IRQHandler    (void) __attribute__ ((weak, alias("Default_Handler")));
void DMAH_CH0_IRQHandler          (void) __attribute__ ((weak, alias("Default_Handler")));
void DMAH_CH1_IRQHandler          (void) __attribute__ ((weak, alias("Default_Handler")));
void DMAH_CH2_IRQHandler          (void) __attribute__ ((weak, alias("Default_Handler")));
void DMAH_CH3_IRQHandler          (void) __attribute__ ((weak, alias("Default_Handler")));
void DMAH_CH4_IRQHandler          (void) __attribute__ ((weak, alias("Default_Handler")));
void DMAH_CH5_IRQHandler          (void) __attribute__ ((weak, alias("Default_Handler")));
void DMAH_CH6_IRQHandler          (void) __attribute__ ((weak, alias("Default_Handler")));
void DMAH_CH7_IRQHandler          (void) __attribute__ ((weak, alias("Default_Handler")));
void DMAH_CH8_IRQHandler          (void) __attribute__ ((weak, alias("Default_Handler")));
void DMAH_CH9_IRQHandler          (void) __attribute__ ((weak, alias("Default_Handler")));
void DMAH_CH10_IRQHandler         (void) __attribute__ ((weak, alias("Default_Handler")));
void DMAH_CH11_IRQHandler         (void) __attribute__ ((weak, alias("Default_Handler")));
void DMAH_CH12_IRQHandler         (void) __attribute__ ((weak, alias("Default_Handler")));
void DMAH_CH13_IRQHandler         (void) __attribute__ ((weak, alias("Default_Handler")));
void DMAH_CH14_IRQHandler         (void) __attribute__ ((weak, alias("Default_Handler")));
void DMAH_CH15_IRQHandler         (void) __attribute__ ((weak, alias("Default_Handler")));
void DMAH_CH16_IRQHandler         (void) __attribute__ ((weak, alias("Default_Handler")));
void DMAH_CH17_IRQHandler         (void) __attribute__ ((weak, alias("Default_Handler")));
void DMAH_CH18_IRQHandler         (void) __attribute__ ((weak, alias("Default_Handler")));
void DMAH_CH19_IRQHandler         (void) __attribute__ ((weak, alias("Default_Handler")));
void DMAH_CH20_IRQHandler         (void) __attribute__ ((weak, alias("Default_Handler")));
void DMAH_CH21_IRQHandler         (void) __attribute__ ((weak, alias("Default_Handler")));
void DMAH_CH22_IRQHandler         (void) __attribute__ ((weak, alias("Default_Handler")));
void DMAH_CH23_IRQHandler         (void) __attribute__ ((weak, alias("Default_Handler")));
void DMAH_CH24_IRQHandler         (void) __attribute__ ((weak, alias("Default_Handler")));
void DMAH_CH25_IRQHandler         (void) __attribute__ ((weak, alias("Default_Handler")));
void DMAH_CH26_IRQHandler         (void) __attribute__ ((weak, alias("Default_Handler")));
void DMAH_CH27_IRQHandler         (void) __attribute__ ((weak, alias("Default_Handler")));
void DMAH_CH28_IRQHandler         (void) __attribute__ ((weak, alias("Default_Handler")));
void DMAH_CH29_IRQHandler         (void) __attribute__ ((weak, alias("Default_Handler")));
void DMAH_CH30_IRQHandler         (void) __attribute__ ((weak, alias("Default_Handler")));
void DMAH_CH31_IRQHandler         (void) __attribute__ ((weak, alias("Default_Handler")));
void DMAH_COM_IRQHandler          (void) __attribute__ ((weak, alias("Default_Handler")));
void DMAH_COM_S_IRQHandler        (void) __attribute__ ((weak, alias("Default_Handler")));
void DMAH_S_VIO_ERR_IRQHandler    (void) __attribute__ ((weak, alias("Default_Handler")));
void I2C1_EVT_IRQHandler          (void) __attribute__ ((weak, alias("Default_Handler")));
void I2C1_ERR_IRQHandler          (void) __attribute__ ((weak, alias("Default_Handler")));
void I2C2_EVT_IRQHandler          (void) __attribute__ ((weak, alias("Default_Handler")));
void I2C2_ERR_IRQHandler          (void) __attribute__ ((weak, alias("Default_Handler")));
void I2C3_EVT_IRQHandler          (void) __attribute__ ((weak, alias("Default_Handler")));
void I2C3_ERR_IRQHandler          (void) __attribute__ ((weak, alias("Default_Handler")));
void I2C4_EVT_IRQHandler          (void) __attribute__ ((weak, alias("Default_Handler")));
void I2C4_ERR_IRQHandler          (void) __attribute__ ((weak, alias("Default_Handler")));
void I3C1_IRQHandler              (void) __attribute__ ((weak, alias("Default_Handler")));
void I3C2_IRQHandler              (void) __attribute__ ((weak, alias("Default_Handler")));
void I3C3_IRQHandler              (void) __attribute__ ((weak, alias("Default_Handler")));
void I3C4_IRQHandler              (void) __attribute__ ((weak, alias("Default_Handler")));
void TIM1_BRK_IRQHandler          (void) __attribute__ ((weak, alias("Default_Handler")));
void TIM1_UP_IRQHandler           (void) __attribute__ ((weak, alias("Default_Handler")));
void TIM1_TRG_COM_IRQHandler      (void) __attribute__ ((weak, alias("Default_Handler")));
void TIM1_CC_IRQHandler           (void) __attribute__ ((weak, alias("Default_Handler")));
void TIM2_IRQHandler              (void) __attribute__ ((weak, alias("Default_Handler")));
void TIM3_IRQHandler              (void) __attribute__ ((weak, alias("Default_Handler")));
void TIM4_IRQHandler              (void) __attribute__ ((weak, alias("Default_Handler")));
void TIM5_IRQHandler              (void) __attribute__ ((weak, alias("Default_Handler")));
void TIM6_IRQHandler              (void) __attribute__ ((weak, alias("Default_Handler")));
void TIM7_IRQHandler              (void) __attribute__ ((weak, alias("Default_Handler")));
void TIM8_BRK_IRQHandler          (void) __attribute__ ((weak, alias("Default_Handler")));
void TIM8_UP_IRQHandler           (void) __attribute__ ((weak, alias("Default_Handler")));
void TIM8_TRG_COM_IRQHandler      (void) __attribute__ ((weak, alias("Default_Handler")));
void TIM8_CC_IRQHandler           (void) __attribute__ ((weak, alias("Default_Handler")));
void TIM9_IRQHandler              (void) __attribute__ ((weak, alias("Default_Handler")));
void TIM10_IRQHandler             (void) __attribute__ ((weak, alias("Default_Handler")));
void TIM11_IRQHandler             (void) __attribute__ ((weak, alias("Default_Handler")));
void TIM12_IRQHandler             (void) __attribute__ ((weak, alias("Default_Handler")));
void TIM13_IRQHandler             (void) __attribute__ ((weak, alias("Default_Handler")));
void TIM14_IRQHandler             (void) __attribute__ ((weak, alias("Default_Handler")));
void TIM15_IRQHandler             (void) __attribute__ ((weak, alias("Default_Handler")));
void TIM16_IRQHandler             (void) __attribute__ ((weak, alias("Default_Handler")));
void TIM17_IRQHandler             (void) __attribute__ ((weak, alias("Default_Handler")));
void TIM18_IRQHandler             (void) __attribute__ ((weak, alias("Default_Handler")));
void LPTIM1_IRQHandler            (void) __attribute__ ((weak, alias("Default_Handler")));
void LPTIM2_IRQHandler            (void) __attribute__ ((weak, alias("Default_Handler")));
void DAI1_IRQHandler              (void) __attribute__ ((weak, alias("Default_Handler")));
void DAI2_IRQHandler              (void) __attribute__ ((weak, alias("Default_Handler")));
void DAO_INT1_IRQHandler          (void) __attribute__ ((weak, alias("Default_Handler")));
void DAO_INT2_IRQHandler          (void) __attribute__ ((weak, alias("Default_Handler")));
void SMC_IRQHandler               (void) __attribute__ ((weak, alias("Default_Handler")));
void SMC_MB1_IRQHandler           (void) __attribute__ ((weak, alias("Default_Handler")));
void SMC_MB2_IRQHandler           (void) __attribute__ ((weak, alias("Default_Handler")));
void SMC_ECC_IRQHandler           (void) __attribute__ ((weak, alias("Default_Handler")));
void SAI1_A_IRQHandler            (void) __attribute__ ((weak, alias("Default_Handler")));
void SAI1_B_IRQHandler            (void) __attribute__ ((weak, alias("Default_Handler")));
void SAI2_A_IRQHandler            (void) __attribute__ ((weak, alias("Default_Handler")));
void SAI2_B_IRQHandler            (void) __attribute__ ((weak, alias("Default_Handler")));
void SPI1_IRQHandler              (void) __attribute__ ((weak, alias("Default_Handler")));
void SPI2_IRQHandler              (void) __attribute__ ((weak, alias("Default_Handler")));
void SPI3_IRQHandler              (void) __attribute__ ((weak, alias("Default_Handler")));
void SPI4_IRQHandler              (void) __attribute__ ((weak, alias("Default_Handler")));
void SPI5_IRQHandler              (void) __attribute__ ((weak, alias("Default_Handler")));
void OSPI_IRQHandler              (void) __attribute__ ((weak, alias("Default_Handler")));
void USART1_IRQHandler            (void) __attribute__ ((weak, alias("Default_Handler")));
void USART2_IRQHandler            (void) __attribute__ ((weak, alias("Default_Handler")));
void USART3_IRQHandler            (void) __attribute__ ((weak, alias("Default_Handler")));
void UART4_IRQHandler             (void) __attribute__ ((weak, alias("Default_Handler")));
void UART5_IRQHandler             (void) __attribute__ ((weak, alias("Default_Handler")));
void USART6_IRQHandler            (void) __attribute__ ((weak, alias("Default_Handler")));
void UART7_IRQHandler             (void) __attribute__ ((weak, alias("Default_Handler")));
void UART8_IRQHandler             (void) __attribute__ ((weak, alias("Default_Handler")));
void UART9_IRQHandler             (void) __attribute__ ((weak, alias("Default_Handler")));
void LPUART1_IRQHandler           (void) __attribute__ ((weak, alias("Default_Handler")));
void PSRAM1_IRQHandler            (void) __attribute__ ((weak, alias("Default_Handler")));
void PSRAM2_IRQHandler            (void) __attribute__ ((weak, alias("Default_Handler")));
void PSRAM3_IRQHandler            (void) __attribute__ ((weak, alias("Default_Handler")));
void SDMMC1_IRQHandler            (void) __attribute__ ((weak, alias("Default_Handler")));
void SDMMC2_IRQHandler            (void) __attribute__ ((weak, alias("Default_Handler")));
void USBHS1_IRQHandler            (void) __attribute__ ((weak, alias("Default_Handler")));
void USBHS2_IRQHandler            (void) __attribute__ ((weak, alias("Default_Handler")));
void ETH1_IRQHandler              (void) __attribute__ ((weak, alias("Default_Handler")));
void FDCAN1_IT0_IRQHandler        (void) __attribute__ ((weak, alias("Default_Handler")));
void FDCAN1_IT1_IRQHandler        (void) __attribute__ ((weak, alias("Default_Handler")));
void FDCAN2_IT0_IRQHandler        (void) __attribute__ ((weak, alias("Default_Handler")));
void FDCAN2_IT1_IRQHandler        (void) __attribute__ ((weak, alias("Default_Handler")));
void EXTI32_IRQHandler            (void) __attribute__ ((weak, alias("Default_Handler")));
void EXTI33_IRQHandler            (void) __attribute__ ((weak, alias("Default_Handler")));
void DCMI_IRQHandler              (void) __attribute__ ((weak, alias("Default_Handler")));
void CTIO_IRQHandler              (void) __attribute__ ((weak, alias("Default_Handler")));
void CTII_IRQHandler              (void) __attribute__ ((weak, alias("Default_Handler")));

/*----------------------------------------------------------------------------
  Exception / Interrupt Vector table
 *----------------------------------------------------------------------------*/

#if defined ( __GNUC__ )
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wpedantic"
#endif


extern const VECTOR_TABLE_Type __VECTOR_TABLE[];
       const VECTOR_TABLE_Type __VECTOR_TABLE[] __VECTOR_TABLE_ATTRIBUTE = {
  (VECTOR_TABLE_Type)(&__INITIAL_SP),       /*     Initial Stack Pointer */
  Reset_Handler,                            /*     Reset Handler */
  NMI_Handler,                              /* -14 NMI Handler */
  HardFault_Handler,                        /* -13 Hard Fault Handler */
  MemManage_Handler,                        /* -12 MPU Fault Handler */
  BusFault_Handler,                         /* -11 Bus Fault Handler */
  UsageFault_Handler,                       /* -10 Usage Fault Handler */
  SecureFault_Handler,                      /*  -9 Secure Fault Handler */
  0,                                        /*     Reserved */
  0,                                        /*     Reserved */
  0,                                        /*     Reserved */
  SVC_Handler,                              /*  -5 SVC Handler */
  DebugMon_Handler,                         /*  -4 Debug Monitor Handler */
  0,                                        /*     Reserved */
  PendSV_Handler,                           /*  -2 PendSV Handler */
  SysTick_Handler,                          /*  -1 SysTick Handler */

  /* Interrupts */
  PVD_IRQHandler,             
  DTS_IRQHandler,             
  RCC_IRQHandler,             
  LOCKUP_IRQHandler,          
  CACHE_ECC_IRQHandler,       
  TCM_ECC_IRQHandler,         
  BCKRAM_ECC_IRQHandler,      
  FPU_IRQHandler,             
  FLASH_IRQHandler,           
  RTC_S_IRQHandler,           
  TAMP_IRQHandler,            
    
    
  RCC_S_IRQHandler,           
  FLASH_S_IRQHandler,         
  RTC_IRQHandler,             
    
  IWDG_IRQHandler,            
  WWDG_IRQHandler,            
  EXTI10_IRQHandler,          
  EXTI11_IRQHandler,          
  EXTI12_IRQHandler,          
  EXTI13_IRQHandler,          
  EXTI14_IRQHandler,          
  EXTI15_IRQHandler,          
  EXTI16_IRQHandler,          
  EXTI17_IRQHandler,          
  EXTI18_IRQHandler,          
  EXTI19_IRQHandler,          
  EXTI110_IRQHandler,         
  EXTI111_IRQHandler,         
  EXTI112_IRQHandler,         
  EXTI113_IRQHandler,         
  EXTI114_IRQHandler,         
  EXTI115_IRQHandler,         
  TES_IRQHandler,             
  TZC_IRQHandler,             
  OTFDEC_IRQHandler,          
  TEN_IRQHandler,             
    
    
    
    
    
  ADC1_IRQHandler,            
  ADC2_IRQHandler,            
  CSI1_IRQHandler,            
  CSI2_IRQHandler,            
  DAC1_IRQHandler,            
  DAC2_IRQHandler,            
  ESMC_IRQHandler,            
  PHAB_ERR_IRQHandler,        
  NPU0_IRQHandler,            
    
  VI200_MCM0_INT_IRQHandler,  
  VI200_CH0_IRQHandler,       
  VI200_CH1_IRQHandler,       
  DSI_IRQHandler,             
  DC_IRQHandler,              
  ISP_IRQHandler,             
  JPEG_IRQHandler,            
  VPU_IRQHandler,             
  ISP_MI_IRQHandler,          
  ISP_VI_IRQHandler,          
  GPU2D_IRQHandler,           
  GPU2D_SYS_IRQHandler,       
  GPU2D_ICACHE_IRQHandler,    
  DMAX_CH0_IRQHandler,        
  DMAX_CH1_IRQHandler,        
  DMAX_CH2_IRQHandler,        
  DMAX_CH3_IRQHandler,        
  DMAX_CH4_IRQHandler,        
  DMAX_CH5_IRQHandler,        
  DMAX_CH6_IRQHandler,        
  DMAX_CH7_IRQHandler,        
  DMAX_COM_IRQHandler,        
  DMAX_COM_S_IRQHandler,      
  DMAX_S_VIO_ERR_IRQHandler,  
  DMAH_CH0_IRQHandler,        
  DMAH_CH1_IRQHandler,        
  DMAH_CH2_IRQHandler,        
  DMAH_CH3_IRQHandler,        
  DMAH_CH4_IRQHandler,        
  DMAH_CH5_IRQHandler,        
  DMAH_CH6_IRQHandler,        
  DMAH_CH7_IRQHandler,        
  DMAH_CH8_IRQHandler,        
  DMAH_CH9_IRQHandler,        
  DMAH_CH10_IRQHandler,       
  DMAH_CH11_IRQHandler,       
  DMAH_CH12_IRQHandler,       
  DMAH_CH13_IRQHandler,       
  DMAH_CH14_IRQHandler,       
  DMAH_CH15_IRQHandler,       
  DMAH_CH16_IRQHandler,       
  DMAH_CH17_IRQHandler,       
  DMAH_CH18_IRQHandler,       
  DMAH_CH19_IRQHandler,       
  DMAH_CH20_IRQHandler,       
  DMAH_CH21_IRQHandler,       
  DMAH_CH22_IRQHandler,       
  DMAH_CH23_IRQHandler,       
  DMAH_CH24_IRQHandler,       
  DMAH_CH25_IRQHandler,       
  DMAH_CH26_IRQHandler,       
  DMAH_CH27_IRQHandler,       
  DMAH_CH28_IRQHandler,       
  DMAH_CH29_IRQHandler,       
  DMAH_CH30_IRQHandler,       
  DMAH_CH31_IRQHandler,       
  DMAH_COM_IRQHandler,        
  DMAH_COM_S_IRQHandler,      
  DMAH_S_VIO_ERR_IRQHandler,  
  I2C1_EVT_IRQHandler,        
  I2C1_ERR_IRQHandler,        
  I2C2_EVT_IRQHandler,        
  I2C2_ERR_IRQHandler,        
  I2C3_EVT_IRQHandler,        
  I2C3_ERR_IRQHandler,        
  I2C4_EVT_IRQHandler,        
  I2C4_ERR_IRQHandler,        
  I3C1_IRQHandler,            
  I3C2_IRQHandler,            
  I3C3_IRQHandler,            
  I3C4_IRQHandler,            
  TIM1_BRK_IRQHandler,        
  TIM1_UP_IRQHandler,         
  TIM1_TRG_COM_IRQHandler,    
  TIM1_CC_IRQHandler,         
  TIM2_IRQHandler,            
  TIM3_IRQHandler,            
  TIM4_IRQHandler,            
  TIM5_IRQHandler,            
  TIM6_IRQHandler,            
  TIM7_IRQHandler,            
  TIM8_BRK_IRQHandler,        
  TIM8_UP_IRQHandler,         
  TIM8_TRG_COM_IRQHandler,    
  TIM8_CC_IRQHandler,         
  TIM9_IRQHandler,            
  TIM10_IRQHandler,           
  TIM11_IRQHandler,           
  TIM12_IRQHandler,           
  TIM13_IRQHandler,           
  TIM14_IRQHandler,           
  TIM15_IRQHandler,           
  TIM16_IRQHandler,           
  TIM17_IRQHandler,           
  TIM18_IRQHandler,           
  LPTIM1_IRQHandler,          
  LPTIM2_IRQHandler,          
    
  DAI1_IRQHandler,            
  DAI2_IRQHandler,            
  DAO_INT1_IRQHandler,        
  DAO_INT2_IRQHandler,        
    
  SMC_IRQHandler,             
  SMC_MB1_IRQHandler,         
  SMC_MB2_IRQHandler,         
  SMC_ECC_IRQHandler,         
  SAI1_A_IRQHandler,          
  SAI1_B_IRQHandler,          
  SAI2_A_IRQHandler,          
  SAI2_B_IRQHandler,          
    
  SPI1_IRQHandler,            
  SPI2_IRQHandler,            
  SPI3_IRQHandler,            
  SPI4_IRQHandler,            
  SPI5_IRQHandler,            
  OSPI_IRQHandler,            
  USART1_IRQHandler,          
  USART2_IRQHandler,          
  USART3_IRQHandler,          
  UART4_IRQHandler,           
  UART5_IRQHandler,           
  USART6_IRQHandler,          
  UART7_IRQHandler,           
  UART8_IRQHandler,           
  UART9_IRQHandler,           
    
  LPUART1_IRQHandler,         
  PSRAM1_IRQHandler,          
  PSRAM2_IRQHandler,          
  PSRAM3_IRQHandler,          
    
  SDMMC1_IRQHandler,          
  SDMMC2_IRQHandler,          
    
  USBHS1_IRQHandler,          
  USBHS2_IRQHandler,          
  ETH1_IRQHandler,            
  FDCAN1_IT0_IRQHandler,      
  FDCAN1_IT1_IRQHandler,      
  FDCAN2_IT0_IRQHandler,      
  FDCAN2_IT1_IRQHandler,      
  EXTI32_IRQHandler,          
  EXTI33_IRQHandler,          
    
    
  DCMI_IRQHandler,            
    
  CTIO_IRQHandler,            
  CTII_IRQHandler,            
};

#if defined ( __GNUC__ )
#pragma GCC diagnostic pop
#endif

/*----------------------------------------------------------------------------
  Reset Handler called on controller reset
 *----------------------------------------------------------------------------*/
__NO_RETURN void Reset_Handler(void)
{
  __set_PSP((uint32_t)(&__INITIAL_SP));

  __set_MSPLIM((uint32_t)(&__STACK_LIMIT));
  __set_PSPLIM((uint32_t)(&__STACK_LIMIT));

#if defined (__ARM_FEATURE_CMSE) && (__ARM_FEATURE_CMSE == 3U)
  __TZ_set_STACKSEAL_S((uint32_t *)(&__STACK_SEAL));
#endif

  SystemInit();                             /* CMSIS System Initialization */
  __PROGRAM_START();                        /* Enter PreMain (C library entry point) */
}


#if defined(__ARMCC_VERSION) && (__ARMCC_VERSION >= 6010050)
  #pragma clang diagnostic push
  #pragma clang diagnostic ignored "-Wmissing-noreturn"
#endif

/*----------------------------------------------------------------------------
  Default Handler for Exceptions / Interrupts
 *----------------------------------------------------------------------------*/
void Default_Handler(void)
{
  while(1);
}

#if defined(__ARMCC_VERSION) && (__ARMCC_VERSION >= 6010050)
  #pragma clang diagnostic pop
#endif

