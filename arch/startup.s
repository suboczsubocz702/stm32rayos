.syntax unified
.cpu cortex-m7
.thumb

.extern main
.extern _estack
.extern _sidata
.extern _sdata
.extern _edata
.extern _sbss
.extern _ebss

.equ SCB_VTOR, 0xE000ED08

.section .isr_vector, "a", %progbits
.balign 1024
.global vector_table
.type vector_table, %object

vector_table:
    .word _estack
    .word Reset_Handler
    .word NMI_Handler
    .word HardFault_Handler
    .word MemManage_Handler
    .word BusFault_Handler
    .word UsageFault_Handler
    .word 0, 0, 0, 0
    .word SVC_Handler
    .word DebugMon_Handler
    .word 0
    .word PendSV_Handler
    .word SysTick_Handler

    /* External IRQ placeholders */
    .rept 240
        .word Default_Handler
    .endr

.size vector_table, . - vector_table

.section .text.Reset_Handler, "ax", %progbits
.global Reset_Handler
.type Reset_Handler, %function
.thumb_func

Reset_Handler:
    cpsid i

    /* Configure vector table address */
    ldr r0, =vector_table
    ldr r1, =SCB_VTOR
    str r0, [r1]
    dsb
    isb

    /* Copy .data from Flash to SRAM */
    ldr r0, =_sidata
    ldr r1, =_sdata
    ldr r2, =_edata

.Lcopy_data:
    cmp r1, r2
    bhs .Linit_bss

    ldr r3, [r0], #4
    str r3, [r1], #4

    b .Lcopy_data

    /* Initialize .bss */

.Linit_bss:
    ldr r0, =_sbss
    ldr r1, =_ebss
    movs r2, #0

.Lclear_bss:
    cmp r0, r1
    bhs .Lenter_main

    str r2, [r0], #4

    b .Lclear_bss

    /* Enter C environment */

.Lenter_main:
    cpsie i
    bl main

    /* Stop if main returns */

.Lmain_returned:
    cpsid i
    b .Lmain_returned

.size Reset_Handler, . - Reset_Handler
.ltorg

.section .text.Default_Handler, "ax", %progbits
.global Default_Handler
.type Default_Handler, %function
.thumb_func

Default_Handler:
    cpsid i

.Lhalt:
    b .Lhalt

.size Default_Handler, . - Default_Handler

.macro weak_handler name
    .weak \name
    .thumb_set \name, Default_Handler
.endm

weak_handler NMI_Handler
weak_handler HardFault_Handler
weak_handler MemManage_Handler
weak_handler BusFault_Handler
weak_handler UsageFault_Handler
weak_handler SVC_Handler
weak_handler DebugMon_Handler
weak_handler PendSV_Handler
weak_handler SysTick_Handler
