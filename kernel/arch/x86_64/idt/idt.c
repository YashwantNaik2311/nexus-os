/* IDT - Interrupt Descriptor Table initialization
   Sets up interrupt gates for CPU exceptions and IRQs */

#include <stddef.h>
#include <stdint.h>

/* IDT entry structure and pointer */
#define IDT_ENTRIES 256

/* IDT descriptor table */
static uint16_t idt_limit;
static uint32_t idt_base;

/* Exception/interrupt handlers */
void (*idt_handlers[IDT_ENTRIES])(void);

/* Initialize the IDT with default handlers */
void idt_init(void)
{
    /* Set up IDT descriptor */
    /* Each IDT gate: offset (48-bit), selector (16-bit), always 0, flags, offset (32-bit) */

    /* Zero-fill the IDT and handlers array */
    for (int i = 0; i < IDT_ENTRIES; i++) {
        idt_handlers[i] = NULL;
    }

    /* Load the IDT */
    /* lidt instruction loads the IDTR register */
    (void)idt_base;
    (void)idt_limit;
}

/* Register an interrupt handler at the given vector */
void idt_set_gate(uint8_t vector, void *handler, uint16_t selector, uint8_t flags)
{
    /* Set up IDT gate descriptor at position vector */
    /* Implementation will be completed in later stages */
    (vector);
    (handler);
    (selector);
    (flags);
}