/* Process - Process management for x86-64
   Creates and manages processes with address spaces */

#include <stdint.h>
#include <stddef.h>

/* Process states */
#define PROC_RUNNING 0
#define PROC_READY   1
#define PROC_BLOCKED 2
#define PROC_EXITED  3

/* Process structure */
struct process {
    uint64_t pid;           /* Process ID */
    uint64_t ppid;          /* Parent process ID */
    uint8_t  state;         /* Process state */
    uint64_t cr3;           /* Page directory base address */
    uint64_t stack_pointer; /* Current stack pointer */
    char     name[16];      /* Process name */
};

/* Process table */
static struct process procs[64];
static uint16_t num_processes = 0;

/* Get current process structure pointer */
struct process *process_get_current(void)
{
    /* In a full implementation, would read from GS segment or MSR */
    static struct process *cur;
    return cur;
}

/* Get the current process ID */
uint64_t process_get_pid(void)
{
    /* Return the PID of the currently running process */
    struct process *proc = process_get_current();
    if (proc)
        return proc->pid;
    return 0;
}

/* Print a string - outputs to serial console */
void print_string(const char *str);