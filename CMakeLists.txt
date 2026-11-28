cmake_minimum_required(VERSION 3.22)
project(NEXUS VERSION 0.1.0 LANGUAGES C)

# Locate clang (required for the x86_64-elf freestanding target).
find_program(CLANG_COMPILER clang REQUIRED)
message(STATUS "Using Clang compiler: ${CLANG_COMPILER}")

# Kernel source files
set(KERNEL_C_SRC
    kernel/kernel.c
    kernel/limine.c
    kernel/arch/x86_64/gdt/gdt.c
    kernel/arch/x86_64/idt/idt.c
    kernel/arch/x86_64/interrupts/isrs.c
    kernel/arch/x86_64/paging/paging.c
    kernel/mm/pmm.c
    kernel/sched/scheduler.c
    kernel/process/process.c
    kernel/syscall/syscall.c
    kernel/lib/string.c
    kernel/arch/x86_64/boot/entry.c
)

# Object library: compile only. add_executable is deliberately avoided because
# CMake's executable link logic injects Windows PE/COFF flags which LLD rejects
# when producing an ELF64 kernel.
add_library(nexus_objs OBJECT ${KERNEL_C_SRC})

target_compile_options(nexus_objs PRIVATE
    -target x86_64-elf
    -ffreestanding
    -fno-stack-protector
    -fno-pic
    -fno-pie
    -mno-red-zone
    -mcmodel=kernel
    -O2
    -Wall
    -Wextra
)

target_include_directories(nexus_objs PRIVATE
    ${CMAKE_SOURCE_DIR}/kernel/arch/x86_64
    ${CMAKE_SOURCE_DIR}/kernel/include
    ${CMAKE_SOURCE_DIR}/kernel/lib
    ${CMAKE_SOURCE_DIR}/third_party/limine
)

# Link the final ELF64 executable via the clang driver -> LLD, keeping CMake's
# Windows-specific linker flags out of the link line. -nostdlib avoids the C
# runtime and host libraries.
set(KERNEL_ELF ${CMAKE_BINARY_DIR}/nexus-kernel.elf64)

add_custom_command(
    OUTPUT ${KERNEL_ELF}
    COMMAND ${CLANG_COMPILER}
        --target=x86_64-elf
        -nostdlib
        -static
        -fuse-ld=lld
        -Wl,-T,${CMAKE_SOURCE_DIR}/kernel.ld
        -Wl,-e,start
        -Wl,--build-id=none
        $<TARGET_OBJECTS:nexus_objs>
        -o ${KERNEL_ELF}
    DEPENDS nexus_objs ${CMAKE_SOURCE_DIR}/kernel.ld
    COMMENT "Linking ELF64 kernel executable with LLD"
    VERBATIM
    COMMAND_EXPAND_LISTS
)

add_custom_target(nexus-kernel ALL DEPENDS ${KERNEL_ELF})

install(FILES ${KERNEL_ELF} DESTINATION /boot)

# --- ISO generation (pinned Limine v12.11.2 under third_party/limine) --------
# Build with: cmake --build <builddir> --target iso
set(LIMINE_BIN_DIR "${CMAKE_SOURCE_DIR}/third_party/limine/limine-binary")
set(LIMINE_TOOL    "${LIMINE_BIN_DIR}/limine-tool-windows-x86/limine.exe")
set(XORRISO_EXE    "C:/msys64/usr/bin/xorriso.exe" CACHE FILEPATH "Path to xorriso")

add_custom_target(iso
    COMMAND powershell -NoProfile -ExecutionPolicy Bypass
            -File "${CMAKE_SOURCE_DIR}/scripts/build-iso.ps1"
            -ProjectRoot "${CMAKE_SOURCE_DIR}"
            -KernelElf "${KERNEL_ELF}"
            -WorkDir "${CMAKE_BINARY_DIR}"
            -LimineDir "${LIMINE_BIN_DIR}"
            -LimineTool "${LIMINE_TOOL}"
            -Xorriso "${XORRISO_EXE}"
            -Version "${PROJECT_VERSION}"
    DEPENDS nexus-kernel
    WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
    COMMENT "Building bootable NEXUS OS Limine ISO"
    VERBATIM
)

message(STATUS "NEXUS OS Build Configuration")
message(STATUS "  Target: x86_64-elf freestanding")
message(STATUS "  Compiler: ${CLANG_COMPILER}")
message(STATUS "  Kernel output: ${KERNEL_ELF}")
message(STATUS "  ISO output:    ${CMAKE_BINARY_DIR}/nexus-os-v${PROJECT_VERSION}.iso")
