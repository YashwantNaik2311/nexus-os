/* PMM - Physical Memory Manager
   Bitmap-based or managed physical page allocation for x86-64 */

#include <stdint.h>
#include <stddef.h>

/* Forward declarations of low-level init functions */
void arch_init(void);
void mm_init(void);
void sched_init(void);
void print_string(const char *str);
#define MAX_PHYS_PAGES 4096  /* Maximum 16GB with 4KB pages */

/* Bitmap tracking used/free pages */
static uint64_t phys_bitmap[(MAX_PHYS_PAGES + 63) / 64] = {0};

/* Number of physical pages available */
static uint64_t num_phys_pages;

/* E820 memory map entry */
struct e820_entry {
    uint64_t base;
    uint64_t length;
    uint32_t type;  /* 1 = RAM, 2 = reserved, etc. */
} e820_map[64];
static int e820_count;

/* Set the bitmap bit for a given physical page */
static inline void phys_set_bit(uint64_t page)
{
    phys_bitmap[page / 64] |= (1ULL << (page % 64));
}

/* Clear the bitmap bit for a given physical page */
static inline void phys_clear_bit(uint64_t page)
{
    phys_bitmap[page / 64] &= ~(1ULL << (page % 64));
}

/* Test if a physical page is marked as used */
static inline int phys_test_bit(uint64_t page)
{
    return (phys_bitmap[page / 64] >> (page % 64)) & 1;
}

/* Mark a physical page as allocated */
void phys_set_used(uint64_t page)
{
    phys_set_bit(page);
}

/* Mark a physical page as free */
void phys_set_free(uint64_t page)
{
    phys_clear_bit(page);
}

/* Get number of free physical pages */
uint64_t phys_get_free_count(void)
{
    uint64_t count = 0;
    for (uint64_t i = 0; i < MAX_PHYS_PAGES; i++) {
        if (!phys_test_bit(i)) count++;
    }
    return count;
}

/* Initialize the physical memory manager.
   Must be called after memory map is available from bootloader. */
void pmm_init(uint64_t mem_lower, uint64_t mem_upper)
{
    /* Calculate total memory in pages */
    /* mem_lower/mem_upper are in kilobytes from BIOS/E820 */

    /* Set up initial bitmap based on available RAM */
    num_phys_pages = (mem_upper - mem_lower) / 1024;

    /* Mark pages as used/reserved based on E820 map */
    /* For now, just mark all as free and count them */
    (void)mem_lower;
    (void)mem_upper;

    /* Print initialization message */
    print_string("PMM: Initialized\n");
}