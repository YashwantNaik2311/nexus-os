/* kernel.ld - Linker script for the NEXUS OS x86_64 Limine kernel.
 *
 * Modelled on the official limine-c-template x86_64 linker script so that the
 * Limine request/response machinery works correctly:
 *   - a dedicated, writable PT_LOAD segment holds the Limine requests so the
 *     bootloader can scan them and write responses/base-revision state;
 *   - .text, .rodata, .data/.bss get their own segments with correct MMU flags;
 *   - the request sections are KEEP()'d so linking never discards them.
 *
 * The kernel is placed in the topmost 2 GiB, as required by the Limine protocol
 * (segments must be mapped at or above 0xffffffff80000000).
 */

OUTPUT_FORMAT(elf64-x86-64)
OUTPUT_ARCH(i386:x86-64)
ENTRY(start)

PHDRS
{
    limine_requests PT_LOAD FLAGS(0x06); /* Read, write */
    text            PT_LOAD FLAGS(0x05); /* Read, execute */
    rodata          PT_LOAD FLAGS(0x04); /* Read */
    data            PT_LOAD FLAGS(0x06); /* Read, write */
}

SECTIONS
{
    . = 0xffffffff80000000;

    /* Limine requests and base revision, in their own writable segment. */
    .limine_requests : {
        KEEP(*(.limine_requests_start))
        KEEP(*(.limine_requests))
        KEEP(*(.limine_requests_end))
    } :limine_requests

    . = ALIGN(CONSTANT(MAXPAGESIZE));

    .text : {
        *(.text .text.*)
    } :text

    . = ALIGN(CONSTANT(MAXPAGESIZE));

    .rodata : {
        *(.rodata .rodata.*)
    } :rodata

    .note.gnu.build-id : {
        *(.note.gnu.build-id)
    } :rodata

    . = ALIGN(CONSTANT(MAXPAGESIZE));

    .data : {
        *(.data .data.*)
    } :data

    /* .bss must be the last thing mapped into :data so no zero padding is
     * written into the file image. */
    .bss : {
        *(.bss .bss.*)
        *(COMMON)
    } :data

    /* Drop sections that can confuse some hosts/bootloaders, plus the GOT which
     * nothing in the kernel needs. */
    /DISCARD/ : {
        *(.eh_frame*)
        *(.note .note.*)
        *(.got .got.*)
    }
}
