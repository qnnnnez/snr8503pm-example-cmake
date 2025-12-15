/*************************************************************************//**
 * @file     <Device>.h
 * @brief    CMSIS-Core(M) Device Peripheral Access Layer Header File for
 *           Device <Device>
 * @version  V1.0.0
 * @date     20. January 2021
 *****************************************************************************/
/*
 * Copyright (c) 2009-2021 Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Licensed under the Apache License, Version 2.0 (the License); you may
 * not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an AS IS BASIS, WITHOUT
 * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef DEVICE_SNR8503X_H
#define DEVICE_SNR8503X_H

#ifdef __cplusplus
extern "C" {
#endif


/* ========================================================================= */
/* ============           Interrupt Number Definition           ============ */
/* ========================================================================= */

typedef enum IRQn
{
/******  Cortex-M0 Processor Exceptions Numbers ***************************************************/
  NonMaskableInt_IRQn        = -14,    /*!< -14 Non Maskable Interrupt                             */
  HardFault_IRQn	     = -13,    /*!< -13 Cortex-M0 Hard Fault Interrupt                     */
  SVCall_IRQn                = -5,     /*!< -5 Cortex-M0 SV Call Interrupt                       */
  PendSV_IRQn                = -2,     /*!< -2 Cortex-M0 Pend SV Interrupt                       */
  SysTick_IRQn               = -1,     /*!< -1 Cortex-M0 System Tick Interrupt                   */

/******  CM0IKMCU Cortex-M0 specific Interrupt Numbers ********************************************/
  TIMER0_IRQn                = 0,	
  TIMER1_IRQn                = 1,    
  MCPWM0_IRQn                = 2,    
  MCPWM1_IRQn                = 3,   

  I2C_IRQn                   = 4,   
  SPI_IRQn                   = 5,	
  GPIO_IRQn                  = 6,   
  HALL_IRQn                  = 7,	

  UART_IRQn                  = 8,   
  CMP_IRQn                   = 9,
  ADC_IRQn                   = 10,
  DMA_IRQn                   = 11,

  WAKE_IRQn                  = 12,
  SW_IRQn                    = 13,

  CM0MCU_IRQ14_IRQn          = 14,
  CM0MCU_IRQ15_IRQn          = 15,
  CM0MCU_IRQ16_IRQn          = 16,
  CM0MCU_IRQ17_IRQn          = 17,
  CM0MCU_IRQ18_IRQn          = 18,
  CM0MCU_IRQ19_IRQn          = 19,
  CM0MCU_IRQ20_IRQn          = 20,
  CM0MCU_IRQ21_IRQn          = 21,
  CM0MCU_IRQ22_IRQn          = 22,
  CM0MCU_IRQ23_IRQn          = 23,
  CM0MCU_IRQ24_IRQn          = 24,
  CM0MCU_IRQ25_IRQn          = 25,
  CM0MCU_IRQ26_IRQn          = 26,
  CM0MCU_IRQ27_IRQn          = 27,
  CM0MCU_IRQ28_IRQn          = 28,
  CM0MCU_IRQ29_IRQn          = 29,
  CM0MCU_IRQ30_IRQn          = 30,
  CM0MCU_IRQ31_IRQn          = 31
} IRQn_Type;


/* ========================================================================= */
/* ============      Processor and Core Peripheral Section      ============ */
/* ========================================================================= */

/* ================ Start of section using anonymous unions ================ */
#if   defined (__CC_ARM)
  #pragma push
  #pragma anon_unions
#elif defined (__ICCARM__)
  #pragma language=extended
#elif defined(__ARMCC_VERSION) && (__ARMCC_VERSION >= 6010050)
  #pragma clang diagnostic push
  #pragma clang diagnostic ignored "-Wc11-extensions"
  #pragma clang diagnostic ignored "-Wreserved-id-macro"
#elif defined (__GNUC__)
  /* anonymous unions are enabled by default */
#elif defined (__TMS470__)
  /* anonymous unions are enabled by default */
#elif defined (__TASKING__)
  #pragma warning 586
#elif defined (__CSMC__)
  /* anonymous unions are enabled by default */
#else
  #warning Not supported compiler type
#endif


/* ================    Configuration of Core Peripherals    ================ */
/* ToDo: Set the defines according your Device */
/* ToDo: Define the correct core revision
         valid CMSIS core revision macro names are:
           __CM0_REV, __CM0PLUS_REV, __CM1_REV, __CM3_REV, __CM4_REV, __CM7_REV
           __CM23_REV, __CM33_REV, __CM35P_REV, __CM55_REV
           __SC000_REV, __SC300_REV */
#define __CM0_REV               0x0201U  /* Core Revision r2p1 */
/* ToDo: define the correct core features for the <Device> */
#define __Vendor_SysTickConfig  0U       /* Set to 1 if different SysTick Config is used */
#define __NVIC_PRIO_BITS        2U       /* Number of Bits used for Priority Levels */
#define __VTOR_PRESENT          1U       /* Set to 1 if VTOR is present */
#define __MPU_PRESENT           1U       /* Set to 1 if MPU is present */
#define __FPU_PRESENT           0U       /* Set to 1 if FPU is present */
#define __FPU_DP                0U       /* Set to 1 if FPU is double precision FPU (default is single precision FPU) */
#define __DSP_PRESENT           1U       /* Set to 1 if DSP extension are present */
#define __SAUREGION_PRESENT     1U       /* Set to 1 if SAU regions are present */
#define __PMU_PRESENT           1U       /* Set to 1 if PMU is present */
#define __PMU_NUM_EVENTCNT      8U       /* Set number of PMU Event Counters */
#define __ICACHE_PRESENT        0U       /* Set to 1 if I-Cache is present */
#define __DCACHE_PRESENT        0U       /* Set to 1 if D-Cache is present */
#define __DTCM_PRESENT          0U       /* Set to 1 if DTCM is present */


/* ToDo: Include the CMSIS core header file according your device.
         valid CMSIS core header files are:
           core_cm0.h, core_cm0plus.h, core_cm1.h, core_cm3.h, core_cm4.h, core_cm7.h
           core_cm23.h, core_cm33.h, core_cm35p.h, core_cm55.h
           core_sc000.h, core_sc300.h */
#include <core_cm0.h>                           /* Processor and core peripherals */
/* ToDo: Include your system_<Device>.h file
         replace '<Device>' with your device name */
//#include "system_<Device>.h"                    /* System Header */


/* ================  End of section using anonymous unions  ================ */
#if   defined (__CC_ARM)
  #pragma pop
#elif defined (__ICCARM__)
  /* leave anonymous unions enabled */
#elif (defined(__ARMCC_VERSION) && (__ARMCC_VERSION >= 6010050))
  #pragma clang diagnostic pop
#elif defined (__GNUC__)
  /* anonymous unions are enabled by default */
#elif defined (__TMS470__)
  /* anonymous unions are enabled by default */
#elif defined (__TASKING__)
  #pragma warning restore
#elif defined (__CSMC__)
  /* anonymous unions are enabled by default */
#else
  #warning Not supported compiler type
#endif

#endif
