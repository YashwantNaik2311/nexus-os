; boot/entry.asm - Kernel entry point
; Assembled with NASM, linked with LLD (cross-compiler)
;
; Provides the 'start' symbol expected by the linker script.
; Called by the Limine bootloader after ELF loading.

global start
global panic_callback

section .multiboot
align 4
    dd 0xe85517d4   ; Multiboot 2 magic value
    dd 0x00000000   ; Must be 0 (flags)
    dd 0x00000000   ; Tag table address (0 = use first entry)

section .text
start:
    ; Disable legacy interrupts - no IDT/GDT setup yet
    cli

    ; Set up stack pointer at 1MB mark (where Limine loads us)
    ; Stack grows downward, so set to end of available low memory
    mov esp, 0x100000

    ; Save kernel entry parameters
    mov [kernel_magic], edi
    mov [kernel_cmdline], esi

    ; Call the C kernel main
    call kernel_main

    ; If kernel_main returns, halt the CPU
    hlt
    jmp $

; Panic handler - called from C code when kernel panics
panic_callback:
    cli
    hlt
    jmp $