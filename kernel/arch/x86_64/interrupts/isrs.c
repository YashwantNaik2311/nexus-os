/* ISRs - Interrupt Service Routines
   Default handlers for CPU exceptions and IRQs */

#include <stdint.h>

/* Default handler for all 256 interrupt vectors */
static void default_isr(void)
{
    /* In a full implementation, this would:
       1. Save CPU registers
       2. Display the vector number on screen/serial
       3. Call the registered handler (if any)
       4. Execute EOI to PIC if IRQ
       5. Halt or reboot on unhandled exception */

    /* For now, just halt */
    __asm__ volatile("cli");
    __asm__ volatile("hlt");
}

/* Install default ISR handlers at all IDT vectors */
void isrs_install(void)
{
    /* Set up default handlers for all vectors */
    for (int i = 0; i < 256; i++) {
        /* In a full implementation, would use idt_set_gate() */
        /* to install the default_isr at vector i */
        (void)i;
    }
}

/* Exception handler declarations (vectors 0-19) */
/* These are called automatically by the CPU when exceptions occur */

void isr0_divide_error(void);   /* Division error - vector 0 */
void isr1_debug(void);          /* Debug exception - vector 1 */
void isr2_nmi(void);            /* Non-maskable interrupt - vector 2 */
void isr3_breakpoint(void);     /* Breakpoint - vector 3 */
void isr4_overflow(void);       /* Overflow - vector 4 */
void isr5_bound_check(void);    /* Bound check - vector 5 */
void isr6_invalid_opcode(void); /* Invalid opcode - vector 6 */
void isr7_device_not_available(void); /* Device not available - vector 7 */
void isr8_double_fault(void);   /* Double fault - vector 8 */
/* Vector 9: reserved (not used on x86-64) */
void isr10_invalid_tss(void);   /* Invalid TSS - vector 10 */
void isr11_segment_not_present(void); /* Segment not present - vector 11 */
void isr12_stack_segment_fault(void); /* Stack-segment fault - vector 12 */
void isr13_general_protection(void); /* General protection - vector 13 */
void isr14_page_fault(void);    /* Page fault - vector 14 */
/* Vectors 15-19: reserved */
/* Vector 20: x86 coprocessor error */

/* Common error code handling stubs (assembly entry points) */
/* These are referenced from the IDT gate descriptors */
extern void isr_stub_error_code(uint32_t error_code);
extern void isr_stub_no_error_code(void);