/* Syscall - System call interface for x86-64
   Provides the gate through which user space requests kernel services */

#include <stdint.h>

/* Forward declarations */
void serial_putchar(char c);
uint64_t process_get_pid(void);

/* System call numbers */
#define SYS_WRITE 1
#define SYS_GETPID 61
#define SYS_EXIT 60

/* System call handler - called from assembly IDT gate 0x80 (or 0x80 in x86-64)
   Note: x86-64 typically uses syscall/sysret instructions, not int 0x80 */

uint64_t syscall_handler(uint64_t rax, uint64_t rbx, uint64_t rcx,
                         uint64_t rdx, uint64_t rsi, uint64_t rdi,
                         uint64_t rbp, uint64_t rsp,
                         uint64_t rip, uint64_t rflags)
{
    /* Dispatch based on system call number */
    switch (rax) {
    case SYS_WRITE: {
        /* Write to file descriptor */
        uint64_t fd = rbx;
        const char *buf = (const char *)rcx;
        uint64_t count = rdx;
        uint64_t written = 0;

        /* Simple implementation: write to stdout (fd=1) via serial */
        if (fd == 1) {
            for (uint64_t i = 0; i < count; i++) {
                serial_putchar(buf[i]);
                written++;
            }
        }
        return written;
    }

    case SYS_GETPID:
        return process_get_pid();

    case SYS_EXIT: {
        /* Halt the CPU - in a full OS, would terminate the process */
        __asm__ volatile("cli");
        __asm__ volatile("hlt");
        return 0;
    }

    default:
        /* Unknown system call - return -1 (error) */
        return (uint64_t)(-1);
    }
}