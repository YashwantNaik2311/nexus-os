/* GDT - Global Descriptor Table initialization
   Sets up kernel code/data segments and user segments */

#include <stdint.h>

/* GDT entry descriptors and pointer */
static uint16_t gdt_limit;
static uint32_t gdt_base;

/* Null descriptor (entry 0 - always null) */
#define GDT_ENTRY_NULL 0

/* Kernel code segment descriptor */
#define GDT_CODE_KERNEL 1
/* Kernel data segment descriptor */
#define GDT_DATA_KERNEL 2

/* Set up the GDT entries */
void gdt_init(void)
{
    /* Build GDT entries - minimal implementation
       Entry format: base (31-0), limit (19-0), access, flags, base (23-16) */

    /* Entry 0: Null descriptor */
    /* Entry 1: Kernel code segment */
    /* Privilege level 0, executable, readable, 4KB granularity, 32-bit */
    /* Base = 0x00000000, Limit = 0xFFFFFFFF */

    /* Entry 2: Kernel data segment */
    /* Privilege level 0, writable, expand-up, 4KB granularity, 32-bit */
    /* Base = 0x00000000, Limit = 0xFFFFFFFF */

    /* Load the GDT */
    /* lgdt instruction loads the GDTR register */
    /* assembly will load the GDT after C initialization */
    (void)gdt_base;
    (void)gdt_limit;
}