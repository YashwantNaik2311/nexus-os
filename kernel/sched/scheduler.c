/* Scheduler - Preemptive scheduler for x86-64
   Manages thread/process execution and CPU time slicing */

#include <stdint.h>
#include <stddef.h>

/* Scheduler states */
#define SCHED_RUNNING 0
#define SCHED_READY   1
#define SCHED_BLOCKED 2
#define SCHED_DEAD    3

/* Thread control block */
struct tcb {
    uint64_t rsp;      /* Stack pointer */
    uint8_t  state;    /* Scheduler state */
    uint8_t  priority; /* Thread priority */
    uint16_t id;       /* Thread ID */
};

/* Print a string - outputs to serial console */
void print_string(const char *str);

/* Global scheduler state */
static struct tcb current_thread;
static struct tcb next_thread;
static struct tcb threads[256];  /* Maximum threads */
static uint16_t num_threads = 0;

/* Initialize the scheduler */
void sched_init(void)
{
    /* Set up the initial timer interrupt for preemption
       Will be connected to IRQ 0 (timer) after IDT is ready */

    /* Initialize the idle thread (index 0) */
    if (num_threads == 0) {
        threads[0].rsp = 0;
        threads[0].state = SCHED_RUNNING;
        threads[0].priority = 0;
        threads[0].id = 0;
        num_threads = 1;
    }

    current_thread = threads[0];
    next_thread = current_thread;

    print_string("SCHED: Initialized\n");
}

/* Schedule to the next thread - called from assembly context switch */
void sched_switch(void)
{
    /* Save current thread state */
    current_thread.rsp = (uint64_t)&current_thread + offsetof(struct tcb, rsp);

    /* Load next thread state */
    /* In a full implementation, would use task state segment (TSS)
       or just reload general-purpose registers */

    /* For now, just stay with current thread */
    (void)next_thread;
}

/* Yield CPU to another thread */
void sched_yield(void)
{
    /* Set next thread and trigger scheduler */
    /* Simple round-robin: advance to next thread index */
    if (num_threads > 1) {
        /* Cycle to next thread */
    }
    /* Trigger context switch via TSS or IPI */
    (void)num_threads;
}