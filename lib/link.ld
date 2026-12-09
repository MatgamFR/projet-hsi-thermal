/* Fichier : lib/link.ld */
ENTRY(Reset_Handler)

MEMORY
{
    FLASH (rx)        : ORIGIN = 0x00000000, LENGTH = 256K
    BSP_RAM (rwx)     : ORIGIN = 0x20000000, LENGTH = 8K   /* Interne BSP (buffers Ethernet + simu) */
    MMIO_RAM (rwx)    : ORIGIN = 0x20002000, LENGTH = 1K   /* Bloc HW_MMIO simulé (aligné 1 Ko) */
    RAM (rwx) : ORIGIN = 0x20003000, LENGTH = 4K   /* Sandbox (alignée 4 Ko) */
}

_estack       = ORIGIN(RAM) + LENGTH(RAM); /* 0x20004000 */
_sram = ORIGIN(RAM);                       /* 0x20003000 */

SECTIONS
{
    .text :
    {
        KEEP(*(.isr_vector))
        *(.text*)
        *(.rodata*)
        _etext = .;
    } > FLASH

    /* Buffers internes du BSP */
    .bsp_ram (NOLOAD) :
    {
        *(.bsp_ram*)
    } > BSP_RAM

    /* Bloc physique des registres MMIO simulés */
    .bsp_mmio_sec (NOLOAD) :
    {
        . = ALIGN(1024);
        KEEP(*(.bsp_mmio_sec))
    } > MMIO_RAM

    /* Variables globales initialisées */
    .data : AT (_etext)
    {
        _sdata = .;
        *(.data*)
        _edata = .;
    } > RAM

    /* Variables globales non initialisées + Watchdog en pied de pile */
    .bss (NOLOAD) :
    {
        _sbss = .;
        *(.bss*)
        *(COMMON)
        _ebss = .;
        . = ALIGN(4);
        _canary_addr = .;
        . = . + 4;
    } > RAM
}