# NEXUS OS

**An independent, open-source, AI-first operating system.**

NEXUS OS is an experimental operating system project built from the ground up, with the long-term goal of combining a custom operating-system kernel with local, adaptive artificial intelligence.

The vision is to create an operating system where AI is not simply an application running on top of the system, but an optional, deeply integrated component that helps users interact with, understand, and manage their computing environment.

> **Status:** Early development — kernel bring-up and initial boot milestone achieved.

---

## Vision

Most operating systems were designed around traditional application-based computing. NEXUS explores a different approach: an operating system designed with AI as a first-class capability.

The long-term vision includes:

- **Independent kernel:** A custom operating-system kernel rather than a Linux distribution or a modified existing OS.
- **Local AI:** Run language models locally without requiring cloud services.
- **Adaptive intelligence:** Analyze available hardware and recommend suitable AI models and configurations.
- **AI-native interaction:** A system-wide assistant and an intelligent terminal.
- **Agent framework:** A controlled framework for AI-powered tools, automation, and workflows.
- **Privacy-first design:** Keep inference and personal data processing on the user's machine wherever possible.

AI will remain optional. The operating system should remain usable without an AI runtime.

## Current Development Status

NEXUS OS is in its earliest development stage. The initial focus is establishing a reliable x86-64 kernel foundation.

### Implemented

- [x] Freestanding x86-64 kernel written in C.
- [x] NASM assembly entry-point integration.
- [x] Limine bootloader integration.
- [x] Higher-half kernel linking.
- [x] COM1 serial output using a 16550 UART.
- [x] CMake-based kernel build system.
- [x] Bootable ISO generation.
- [x] UEFI boot testing using QEMU and OVMF.
- [x] First successful kernel boot.

### In Progress / Planned

- [ ] Global Descriptor Table (GDT) initialization and validation.
- [ ] Interrupt Descriptor Table (IDT) and interrupt handling.
- [ ] Physical memory management.
- [ ] Virtual memory and paging.
- [ ] Kernel heap allocation.
- [ ] Basic process and thread management.
- [ ] Scheduler implementation.
- [ ] System call interface.
- [ ] Basic device drivers.
- [ ] Filesystem support.
- [ ] User-space environment.
- [ ] NEXUS Terminal.
- [ ] NEXUS Adaptive Intelligence (NAI).
- [ ] NEXUS Agent Framework (NAF).
- [ ] Local AI inference runtime.
- [ ] Graphical desktop environment.

*The roadmap is evolving. Planned features are not necessarily implemented or functional yet.*

## Architecture

The initial architecture targets x86-64 systems.

| Component | Technology / Approach |
|---|---|
| Architecture | x86-64 |
| Kernel language | C |
| Assembly | NASM |
| Bootloader | Limine |
| Boot protocol | Limine |
| Executable format | ELF64 |
| Build system | CMake |
| Compiler | Clang / LLVM |
| Linker | LLD |
| Emulator | QEMU |
| Firmware testing | UEFI / OVMF |

### Planned AI Architecture

The AI subsystem is intended to consist of two major components:

**1. NEXUS Adaptive Intelligence (NAI)**

Responsible for understanding the host machine's capabilities and managing local AI runtimes.

Planned responsibilities:

- Hardware profiling and benchmarking.
- Model discovery and compatibility evaluation.
- Model recommendations.
- Model download and management.
- Runtime configuration and optimization.

**2. NEXUS Agent Framework (NAF)**

Responsible for providing a controlled interface between AI models and operating-system capabilities.

Planned responsibilities:

- Native system tool APIs.
- Tool registration and schemas.
- Permission management.
- Agent execution and orchestration.
- Conversation and execution history.
- Future MCP compatibility.

The goal is to make AI capable of interacting with the operating system through explicit, permission-controlled interfaces rather than unrestricted command execution.

## Project Structure

The repository is organized around the kernel, boot configuration, and development scripts.

```text
NEXUS OS/
├── boot/
│   └── config/
│       └── limine.cfg
├── kernel/
│   ├── arch/
│   │   └── x86_64/
│   │       ├── boot/
│   │       ├── gdt/
│   │       ├── idt/
│   │       ├── interrupts/
│   │       └── paging/
│   ├── lib/
│   ├── mm/
│   ├── process/
│   ├── sched/
│   ├── syscall/
│   ├── kernel.c
│   └── limine.c
├── scripts/
│   ├── build-iso.ps1
│   └── fetch-limine.ps1
├── third_party/
│   └── limine/
│       └── limine.h
├── CMakeLists.txt
├── kernel.ld
├── limine.conf
├── build_kernel.bat
└── .gitignore
```

## Building and Testing

Development is currently performed on Windows using a native Windows toolchain and PowerShell.

### Prerequisites

- Windows 10/11
- Git
- CMake
- Ninja
- LLVM / Clang with LLD
- NASM
- QEMU
- xorriso
- PowerShell

The Limine binaries are downloaded by the project's fetch script rather than committed to the repository.

### Build

Clone the repository:

```powershell
git clone https://github.com/YOUR_USERNAME/nexus-os.git
cd nexus-os
```

Fetch the pinned Limine binaries:

```powershell
.\scripts\fetch-limine.ps1
```

Build the kernel using the configured CMake build system:

```powershell
cmake -S . -B build -G Ninja
cmake --build build
```

Generate the bootable ISO:

```powershell
.\scripts\build-iso.ps1
```

The generated ISO is placed in the `build/` directory.

*Build instructions and prerequisites may change as development progresses. The commands above describe the intended development workflow; they have not yet been validated as a complete clean-machine setup.*

### Testing

NEXUS OS is currently tested using QEMU with UEFI firmware provided by OVMF.

The first successful boot produced serial output confirming kernel execution:

```text
NEXUS OS v0.1.0
Architecture: x86_64
Bootloader: Limine
```

The initial kernel is headless, so a blank QEMU display is expected. Serial output is currently used to observe kernel execution.

## Development Philosophy

NEXUS is a long-term engineering project. Development will prioritize:

1. Correctness over premature feature development.
2. Small, independently testable milestones.
3. A custom kernel rather than adapting an existing general-purpose OS.
4. Local-first AI capabilities.
5. Explicit permissions and controlled system access.
6. Open development and transparent documentation.

## Contributing

NEXUS OS is currently in very early development. Contributions, suggestions, technical discussions, and constructive feedback are welcome.

Before submitting substantial changes, please open an issue to discuss the proposed feature or modification.

## License

The project license has not yet been selected. A license will be added in a future update.

Third-party components, including Limine, remain subject to their respective licenses.

---

**NEXUS OS — Building an operating system for the next era of computing.**
