/* Reset and exception vectors for LPC21xx in ARM state. */
    .syntax unified
    .arm

    .section .vectors, "ax"
    .global _start
_start:
    ldr pc, =reset_handler
    ldr pc, =hang
    ldr pc, =hang
    ldr pc, =hang
    ldr pc, =hang
    .word 0                     /* checksum, filled in by the flashing tool */
    ldr pc, [pc, #-0xFF0]       /* IRQ: jump to the address in VICVectAddr */
    ldr pc, =hang
    .ltorg

    .text
reset_handler:
    msr cpsr_c, #0xD2           /* IRQ mode, interrupts masked */
    ldr sp, =__irq_stack_top
    msr cpsr_c, #0xD3           /* supervisor mode, interrupts masked */
    ldr sp, =__stack_top

    ldr r0, =__data_load
    ldr r1, =__data_start
    ldr r2, =__data_end
1:  cmp r1, r2
    ldrlo r3, [r0], #4
    strlo r3, [r1], #4
    blo 1b

    ldr r1, =__bss_start
    ldr r2, =__bss_end
    mov r3, #0
2:  cmp r1, r2
    strlo r3, [r1], #4
    blo 2b

    bl main
hang:
    b hang
