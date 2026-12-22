# Low-Level Programming (Igor Zhirkov) — NASM & x86_64 Roadmap
**Focus:** 64-bit NASM Assembly, ELF Internals, Virtual Memory & Malware/Rootkit Foundations

To master 64-bit NASM assembly, ELF internals, and low-level execution alongside *The Linux Programming Interface* (LPI), focus on **Chapters 1–6, Chapters 14–15, and Appendices A & C**, building a hands-on assembly or C/ASM hybrid project for each stage.

---

## Core Assembly & Architecture Chapters

| Chapter | Key Concepts | Milestone Project to Code | Kernel, Rootkit & Malware Relevance |
| :--- | :--- | :--- | :--- |
| **Ch. 1 & App. A**<br>Architecture & `gdb` | Von Neumann architecture, registers, memory addressing, `gdb` register/stack inspection | **Register & Stack Visualizer:** Write a tiny assembly stub with hardcoded values in `rax`–`r9` and stack pushes, then step through it in `gdb` (`info registers`, `x/8gx $rsp`) to map exact byte offsets and endianness. | Malware analysis and kernel crash debugging rely entirely on reading register states and raw stack frames in a debugger. |
| **Ch. 2**<br>Assembly Language | NASM syntax, labels, jumps, loops, stack frames, callee/caller-saved registers | **Standalone `libc`-Free I/O Library (`libio.asm`):** Code `string_length`, `print_string`, `print_int`, `read_word`, and `parse_int` in pure 64-bit NASM using only `sys_read`, `sys_write`, and `sys_exit`. | Builds fluency in pointer arithmetic, null-terminated strings, and manual stack management—the exact primitives found inside raw shellcode. |
| **Ch. 3 & Ch. 4**<br>Legacy & Virtual Memory | CPU privilege rings (Ring 0 vs. Ring 3), GDT, 4-level page tables (`PML4`–`PT`), page faults | **Page Fault & Memory Permission Tester:** Write a program that maps memory pages with `mmap()` (read-only vs. read-write), inspects virtual-to-physical offsets via `/proc/self/pagemap`, and intentionally triggers a `SIGSEGV` page fault to inspect fault addresses. | Kernel rootkits and bootkits manipulate page table entries (e.g., clearing the Write-Protect bit or remapping read-only syscall tables) to patch kernel memory. |
| **Ch. 5**<br>Compilation Pipeline | ELF headers, sections (`.text`, `.data`, `.bss`, `.rodata`), symbol tables, static linking (`ld`) | **Assembly Linked-List Dictionary:** Implement a macro-driven key-value linked list across separate `.asm` files, assemble them into `.o` object files, inspect symbols with `readelf -s` and `objdump -d`, and link them with `ld`. | Understanding ELF sections, symbol resolution, and object linking is essential for analyzing Linux malware binaries and kernel modules (`.ko` files are ELF objects). |
| **Ch. 6 & App. C**<br>Interrupts & Syscalls | Interrupt Descriptor Table (IDT), traps/exceptions, `syscall`/`sysret` instructions | **Direct Syscall File Copier (`asm_cp`):** Build a command-line file copy utility in pure NASM that parses `argc`/`argv` directly off the initial stack (`[rsp]`) and invokes `sys_open`, `sys_read`, `sys_write`, and `sys_close`. | Teaches how user space passes arguments into Ring 0 via registers (`rdi`, `rsi`, `rdx`, `r10`, `r8`, `r9`)—directly preparing you to read kernel syscall handlers. |
| **Ch. 14**<br>C-to-Assembly Translation | System V AMD64 ABI, struct padding/alignment, inline assembly (`asm volatile`) | **C + NASM Hybrid XOR Crypter:** Write a C program that reads a binary payload into a buffer and calls an external NASM function (`xor_buffer(uint8_t *buf, size_t len, uint8_t key)`) linked into the binary to decrypt and run it. | Replicates how malware droppers and packers use fast assembly routines to decode obfuscated payloads in memory. |
| **Ch. 15**<br>Shared Objects & Code Models | Position-Independent Code (PIC), RIP-relative addressing (`[rel var]`), GOT/PLT | **Position-Independent Shellcode Generator:** Write a self-contained NASM payload using `rip`-relative addressing (zero hardcoded memory addresses or `.data` section dependencies), extract its raw `.text` machine bytes with `objcopy -O binary`, and execute it inside your LPI Ch. 50 `mmap()` runner. | Shellcode injected into remote processes or kernel space cannot rely on the OS loader to fix absolute addresses; it must be 100% position-independent. |

---

## Chapters You Can Skip
* **Chapter 7 (Forth Compiler):** Optional; skip unless you want extra assembly practice before moving to kernel programming.
* **Chapters 8–13 (Intro & Intermediate C11):** Skip if you already know C pointers, structs, and memory allocation, as *The Linux Programming Interface* covers C in a real Linux systems context.
* **Chapters 16–17 (Performance & Multithreading):** Skim only if interested; LPI Chapters 29–33 cover POSIX threads and synchronization in much greater depth.
