ENTRY(_start)

MEMORY
{
    FLASH (rx)  : ORIGIN = 0x00000000, LENGTH = 248K /* top 8K is the boot block */
    RAM   (rwx) : ORIGIN = 0x40000000, LENGTH = 16K
}

__stack_top = ORIGIN(RAM) + LENGTH(RAM) - 32; /* top 32 bytes used by IAP */
__irq_stack_top = __stack_top - 2K;

SECTIONS
{
    .text : { KEEP(*(.vectors)) *(.text*) *(.rodata*) . = ALIGN(4); } > FLASH
    .data : { __data_start = .; *(.data*) . = ALIGN(4); __data_end = .; } > RAM AT > FLASH
    __data_load = LOADADDR(.data);
    .bss (NOLOAD) : { __bss_start = .; *(.bss*) *(COMMON) . = ALIGN(4); __bss_end = .; } > RAM
    ASSERT(__bss_end < __irq_stack_top - 512, "RAM overflow")
}
