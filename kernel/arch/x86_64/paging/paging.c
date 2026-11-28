/* Paging - Virtual memory page table management
   Four-level paging (PML4 -> PDP -> PD -> PT) for x86-64 */

#include <stdint.h>
#include <stddef.h>

/* Page table entries and flags */
#define PAGE_PRESENT 1
#define PAGE_WRITABLE (1 << 1)
#define PAGE_USER    (1 << 2)
#define PAGE_WRITE_THROUGH (1 << 3)
#define PAGE_CACHE_DISABLE (1 << 4)
#define PAGE_GLOBAL  (1 << 5)

/* Page size constants (4KB pages) */
#define PAGE_SIZE_4KB 4096
#define PAGE_FLAG_MASK 0xFFF

/* PML4 (Page Map Level 4) directory entry count */
#define PML4_ENTRIES 512
/* PDP (Page Directory Pointer) entries */
#define PDP_ENTRIES 512
/* PD (Page Directory) entries */
#define PD_ENTRIES 512
/* PT (Page Table) entries */
#define PT_ENTRIES 512

/* Virtual addresses for kernel mapping */
#define KERNEL_VIRTUAL_OFFSET 0xFFFF800000000000

/* PML4 directory - 512 entries */
static uint64_t pml4[PML4_ENTRIES] = {0};

/* Page directory pointer table - 512 entries each */
static uint64_t pdp[PML4_ENTRIES][PDP_ENTRIES] = {{0}};

/* Page directory - 512 entries each */
static uint64_t pd[PML4_ENTRIES][PD_ENTRIES] = {{0}};

/* Page table - 512 entries each */
static uint64_t pt[PML4_ENTRIES][PT_ENTRIES] = {{0}};

/* Initialize four-level paging structure */
void paging_init(void)
{
    /* Set up identity mapping for the first 2MB (4 pages)
       Maps physical address 0x00000000 -> virtual address 0xFFFF800000000000 */

    /* Set PML4 entry 0 to point to PDP */
    pml4[0] = (uint64_t)pdp | PAGE_PRESENT | PAGE_WRITABLE;

    /* Set PDP entry 0 to point to PD */
    pdp[0][0] = (uint64_t)pd | PAGE_PRESENT | PAGE_WRITABLE;

    /* Set PD entry 0 to point to PT */
    pd[0][0] = (uint64_t)pt | PAGE_PRESENT | PAGE_WRITABLE;

    /* Set PT entry 0 to map first 4KB page */
    pt[0][0] = (uint64_t)PAGE_PRESENT | PAGE_WRITABLE;

    /* Set PT entry 1 to map second 4KB page (physical 0x1000) */
    pt[0][1] = (1ULL | PAGE_PRESENT | PAGE_WRITABLE) << 12;

    /* Load the PML4 address into the CR3 register */
    /* cr3 = physical address of PML4 */
    __asm__ volatile ("mov %0, %%cr0" : : "r" (pml4) : "memory");

    /* Enable paging via CR0.PG bit */
    uint64_t cr0_val;
    __asm__ ("mov %%cr0, %0" : "=r" (cr0_val));
    cr0_val |= 0x80000000;
    __asm__ ("mov %0, %%cr0" : : "r" (cr0_val));
}