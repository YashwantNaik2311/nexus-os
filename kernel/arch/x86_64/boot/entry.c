/* entry.c - Kernel entry point for the Limine boot protocol.
 *
 * The Limine protocol calls the kernel entry point as a plain `void (*)(void)`
 * function. It does NOT pass a magic number or command-line address in
 * registers (that is the Multiboot convention, not Limine). Any boot
 * information is obtained later through Limine request/response structures.
 *
 * The entry function is kept minimal: transfer control to kernel_main() and,
 * if it ever returns, halt the CPU with interrupts disabled.
 */

void kernel_main(void);

void start(void)
{
    /* Hand control to the C kernel. */
    kernel_main();

    /* kernel_main must never return; halt safely if it does. */
    __asm__ volatile("cli");
    for (;;) {
        __asm__ volatile("hlt");
    }
}
