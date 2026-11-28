@echo off
set NEXUS_ROOT=C:\Users\yash\Desktop\NEXUS OS
set CLANG="C:\Users\yash\AppData\Local\Microsoft\WinGet\Packages\MartinStorsjo.LLVM-MinGW.UCRT_Microsoft.Winget.Source_8wekyb3d8bbwe\llvm-mingw-20261117-ucrt-x86_64\bin\clang.exe"
set NASM="C:\Users\yash\Desktop\NASM\nasm-3.02\nasm.exe"
set LLD="C:\Users\yash\AppData\Local\Microsoft\WinGet\Packages\MartinStorsjo.LLVM-MinGW.UCRT_Microsoft.Winget.Source_8wekyb3d8bbwe\llvm-mingw-20261117-ucrt-x86_64\bin\ld.lld.exe"

echo Building NEXUS OS kernel...

echo Compiling kernel.clang -c -target x86_64 -ffreestanding -O2 -mcmodel=small -Idraft C:\Users\yash\Desktop\NEXUS OS\kernel\kernel.c -o kernel.c.obj