/* kernel.c - Main kernel file for NEXUS OS
   Freestanding x86_64 kernel.
*/

#include <stdint.h>

/* Provided by limine.c - verifies the bootloader honoured our base revision. */
extern int limine_base_revision_supported(void);

/* COM1 serial port base address (16550-compatible UART) */
#define COM1 0x3F8

/* Read a byte from an I/O port */
static inline uint8_t inb(uint16_t port)
{
    uint8_t data;
    __asm__ volatile ("inb %%dx, %0" : "=a" (data) : "d" (port));
    return data;
}

/* Write a byte to an I/O port */
static inline void outb(uint16_t port, uint8_t data)
{
    __asm__ volatile ("outb %0, %%dx" : : "a" (data), "d" (port));
}

/* Initialize the COM1 UART for polled 115200 8N1 operation.
 *
 * Sequence (16550 register offsets from COM1):
 *   1. Disable all UART interrupts          -> IER (COM1+1) = 0x00
 *   2. Set DLAB to access the divisor latch -> LCR (COM1+3) = 0x80
 *   3. Program divisor 1 (115200 baud)      -> DLL (COM1+0) = 0x01
 *                                             DLM (COM1+1) = 0x00
 *   4. Clear DLAB and select 8N1            -> LCR (COM1+3) = 0x03
 *   5. Enable + clear FIFOs, 14-byte trigger -> FCR (COM1+2) = 0xC7
 *
 * Interrupts remain disabled (IER = 0) because transmission is polled.
 */
static void serial_init(void)
{
    outb(COM1 + 1, 0x00);   /* Disable UART interrupts (IER = 0)        */
    outb(COM1 + 3, 0x80);   /* Enable DLAB (LCR bit 7)                  */
    outb(COM1 + 0, 0x01);   /* Divisor low byte  = 1 -> 115200 baud     */
    outb(COM1 + 1, 0x00);   /* Divisor high byte = 0                    */
    outb(COM1 + 3, 0x03);   /* Clear DLAB, 8 data bits, no parity, 1 stop bit (8N1) */
    outb(COM1 + 2, 0xC7);   /* Enable FIFO, clear them, 14-byte threshold */
}

/* Send one character to COM1, translating '\n' to CRLF. */
void serial_putchar(char c)
{
    if (c == '\n') {
        while (!(inb(COM1 + 5) & 0x20));   /* Wait until THR empty */
        outb(COM1, '\r');
    }
    while (!(inb(COM1 + 5) & 0x20));       /* Wait until THR empty */
    outb(COM1, (uint8_t)c);
}

/* Print a NUL-terminated string to the serial console. */
void print_string(const char *str)
{
    while (*str) {
        serial_putchar(*str++);
    }
}

/* Architecture initialization - set up GDT, IDT, exceptions, interrupt controllers.
 * Still a stub; interrupts are intentionally left disabled. */
void arch_init(void)
{
}

/* Memory management initialization - set up physical memory manager, virtual
 * memory, kernel heap. Still a stub. */
void mm_init(void)
{
}

/* Kernel entry point. Called from start() in entry.c.
 * Takes no arguments: the Limine protocol does not pass register arguments. */
void kernel_main(void)
{
    /* Bring up the serial console before any output. */
    serial_init();

    /* Verify the bootloader complied with our requested Limine base revision.
     * If it did not, refuse to continue rather than run with wrong assumptions. */
    if (!limine_base_revision_supported()) {
        print_string("NEXUS OS: unsupported Limine base revision\n");
        for (;;) {
            __asm__ volatile("hlt");
        }
    }

    /* Stage 1: architecture initialization (GDT/IDT/exceptions) - stub. */
    arch_init();

    /* Stage 2: memory management initialization - stub. */
    mm_init();

    /* Stage 3: boot banner over COM1. */
    print_string("NEXUS OS v0.1.0\n");
    print_string("Architecture: x86_64\n");
    print_string("Bootloader: Limine\n");

    /* Interrupts remain disabled: no IDT is installed yet. */

    /* Main kernel loop. */
    for (;;) {
        __asm__ volatile("hlt");
    }
}
