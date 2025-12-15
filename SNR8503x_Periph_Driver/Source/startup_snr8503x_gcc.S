  .syntax unified
  .cpu cortex-m0
  .fpu softvfp
  .thumb

.global g_pfnVectors
.global Default_Handler
.global Reset_Handler

/* Linker script symbols */
.word _sidata
.word _sdata
.word _edata
.word _sbss
.word _ebss
.word _estack

/* Reset Handler */
.section .text.Reset_Handler
.type Reset_Handler, %function
Reset_Handler:
  ldr   r0, =_estack
  mov   sp, r0          /* Set stack pointer */

/* Copy Data Segment */
  ldr   r0, =_sdata
  ldr   r1, =_edata
  ldr   r2, =_sidata
  movs  r3, #0
  b     LoopCopyDataInit

CopyDataInit:
  ldr   r4, [r2, r3]
  str   r4, [r0, r3]
  adds  r3, r3, #4

LoopCopyDataInit:
  adds  r4, r0, r3
  cmp   r4, r1
  bcc   CopyDataInit

/* Zero Fill BSS Segment */
  ldr   r2, =_sbss
  ldr   r4, =_ebss
  movs  r3, #0
  b     LoopFillZerobss

FillZerobss:
  str   r3, [r2]
  adds  r2, r2, #4

LoopFillZerobss:
  cmp   r2, r4
  bcc   FillZerobss

/* Call SystemInit */
  ldr   r0, =SystemInit
  blx   r0

/* Call main */
  ldr   r0, =main
  blx   r0

/* Infinite Loop if main returns */
LoopForever:
  b     LoopForever
.size Reset_Handler, .-Reset_Handler

/* Vector Table */
.section .isr_vector, "a", %progbits
.type g_pfnVectors, %object
.size g_pfnVectors, .-g_pfnVectors

g_pfnVectors:
  .word _estack
  .word Reset_Handler
  .word NMI_Handler
  .word HardFault_Handler
  .word 0
  .word 0
  .word 0
  .word 0
  .word 0
  .word 0
  .word 0
  .word SVC_Handler
  .word 0
  .word 0
  .word PendSV_Handler
  .word SysTick_Handler

  /* External Interrupts */
  .word TIMER0_IRQHandler
  .word TIMER1_IRQHandler
  .word MCPWM0_IRQHandler
  .word MCPWM1_IRQHandler
  .word I2C_IRQHandler
  .word SPI_IRQHandler
  .word GPIO_IRQHandler
  .word HALL_IRQHandler
  .word UART_IRQHandler
  .word CMP_IRQHandler
  .word ADC_IRQHandler
  .word DMA_IRQHandler
  .word WAKE_IRQHandler
  .word SW_IRQHandler
  .word 0
  .word 0

  /* 16-19 */
  .word 0
  .word 0
  .word 0
  .word 0

  /* 20-23 */
  .word 0
  .word 0
  .word 0
  .word 0

  /* 24-27 */
  .word 0
  .word 0
  .word 0
  .word 0

  /* 28-31 */
  .word 0
  .word 0
  .word 0
  .word 0

/* Default Handler */
.section .text.Default_Handler,"ax",%progbits
Default_Handler:
Infinite_Loop:
  b Infinite_Loop
.size Default_Handler, .-Default_Handler

/* Weak Aliases */
.macro def_irq_handler handler_name
  .weak \handler_name
  .set  \handler_name, Default_Handler
.endm

def_irq_handler NMI_Handler
def_irq_handler HardFault_Handler
def_irq_handler SVC_Handler
def_irq_handler PendSV_Handler
def_irq_handler SysTick_Handler
def_irq_handler TIMER0_IRQHandler
def_irq_handler TIMER1_IRQHandler
def_irq_handler MCPWM0_IRQHandler
def_irq_handler MCPWM1_IRQHandler
def_irq_handler I2C_IRQHandler
def_irq_handler SPI_IRQHandler
def_irq_handler GPIO_IRQHandler
def_irq_handler HALL_IRQHandler
def_irq_handler UART_IRQHandler
def_irq_handler CMP_IRQHandler
def_irq_handler ADC_IRQHandler
def_irq_handler DMA_IRQHandler
def_irq_handler WAKE_IRQHandler
def_irq_handler SW_IRQHandler

