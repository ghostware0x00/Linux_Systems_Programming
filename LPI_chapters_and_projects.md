# The Linux Programming Interface (LPI) Roadmap
**Focus:** Linux System Programming, Kernel Development, Rootkits/Bootkits & Malware Analysis

Understanding how user-space programs interact with the kernel via system calls is essential before writing Loadable Kernel Modules (LKMs) or analyzing how rootkits hook and subvert those exact mechanisms. Rather than reading all 64 chapters cover-to-cover, focus on the core chapters covering file I/O, processes, memory, signals, IPC, and sockets, paired with hands-on C milestone projects.

---

## Tier 1: Mandatory Core (Foundations of System Programming)
These chapters cover the fundamental abstractions every Linux system programmer and security researcher must master.

| Chapter Group                                | Key Concepts                                                                             | Milestone Project to Build in C                                                                                                                                                                | Security & Kernel Relevance                                                                                                                      |
| :------------------------------------------- | :--------------------------------------------------------------------------------------- | :--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | :----------------------------------------------------------------------------------------------------------------------------------------------- |
| **Ch. 1–3**<br>Fundamentals                  | System calls, `errno`, `glibc` wrappers, basic data types                                | **Raw Syscall Wrapper:** Write a program that prints text and exits using `syscall()` directly (`SYS_write`, `SYS_exit`) instead of `printf()`.                                                | Malware often invokes direct syscalls to bypass userland API hooks placed by EDR tools.                                                          |
| **Ch. 4–5**<br>File I/O                      | `open()`, `read()`, `write()`, `close()`, `lseek()`, `ioctl()`                           | **Custom `tee` & Device Querier:** Build a clone of `tee` using raw file descriptors, plus a small tool that uses `ioctl()` to fetch terminal window dimensions (`TIOCGWINSZ`).                | `ioctl()` is the primary interface user-space programs use to talk to custom device drivers and kernel rootkits.                                 |
| **Ch. 6–7**<br>Processes & Memory Allocation | Virtual memory layout (stack, heap, text, data), environment variables, `brk()`/`sbrk()` | **Process Memory Map Inspector:** Write a program that prints the runtime addresses of its own text, data, BSS, heap, and stack segments, then parses `/proc/self/maps`.                       | Essential for understanding buffer overflows, ASLR, and memory injection layouts.                                                                |
| **Ch. 9–10**<br>Credentials & Time           | UID, EUID, SUID binaries, system clocks (monotonic vs. wall)                             | **SUID Privilege Auditor:** Write a scanner that walks `/usr/bin` to find SUID/SGID binaries and displays their real vs. effective user IDs.                                                   | SUID binaries are one of the most common local privilege escalation vectors on Linux.                                                            |
| **Ch. 12–14**<br>System Info & File Systems  | `/proc` and `/sys` pseudo-filesystems, `stat()`, inodes                                  | **Custom `ps` & Hidden Process Detector:** Parse `/proc/[pid]/status` and `/proc/[pid]/cmdline` to list running processes, and cross-check PIDs by brute-forcing `kill(pid, 0)`.               | Comparing `/proc` entries against `kill()` probes is a classic technique for detecting userland and basic LKM rootkits.                          |
| **Ch. 20–22**<br>Signals                     | `sigaction()`, signal handlers, signal masks, `sigprocmask()`                            | **Anti-Termination Daemon Skeleton:** Build a program that blocks `SIGINT` and `SIGTERM`, logs incoming signals with sender PID (`SA_SIGINFO`), and exits only on a custom `SIGUSR1` sequence. | Malware uses signal masking to resist termination and `SIGTRAP` handlers as a basic anti-debugging check.                                        |
| **Ch. 24–28**<br>Process Lifecycle           | `fork()`, `vfork()`, `clone()`, `execve()`, `waitpid()`, zombie/orphan processes         | **Mini-Shell:** Build a basic command-line shell supporting foreground/background execution (`&`), exit status reporting, and `PATH` resolution.                                               | Shows how parent-child process trees work—the primary telemetry EDRs use to spot suspicious execution chains (e.g., `nginx` spawning `/bin/sh`). |

---

## Tier 2: High Priority (Concurrency, IPC & Networking)
Malware, EDR agents, and multi-threaded daemons rely heavily on these mechanisms to communicate, inject code, and establish command-and-control (C2) channels.

| Chapter Group | Key Concepts | Milestone Project to Build in C | Security & Kernel Relevance |
| :--- | :--- | :--- | :--- |
| **Ch. 29–33**<br>Threads | POSIX threads (`pthreads`), mutexes, condition variables, thread safety | **Multi-Threaded Directory Hasher:** Build a thread-pool scanner that traverses a directory and computes file hashes concurrently using a synchronized work queue. | Teaches race condition prevention and locking mechanics before you deal with kernel spinlocks and mutexes. |
| **Ch. 34 & 37**<br>Process Groups & Daemons | Sessions (`setsid()`), controlling terminals, double-fork pattern | **Stealth Background Daemon:** Write a daemon that detaches from its terminal, closes standard file descriptors, locks a PID file, and writes heartbeats to `syslog`. | Persistence mechanisms and implants use this exact sequence to survive terminal closures without alerting users. |
| **Ch. 38–39**<br>Secure Privileged Programs & Capabilities | Fine-grained root capabilities (`CAP_NET_RAW`, `CAP_SYS_ADMIN`), `libcap` | **Capability Scanner:** Write a tool using `libcap` (or parsing `/proc/[pid]/status` `CapEff` bitmasks) to flag non-root processes holding dangerous capabilities. | Helps identify misconfigured binaries that grant root-equivalent powers without the SUID bit set. |
| **Ch. 41–42**<br>Shared Libraries | Dynamic linking, `dlopen()`, `LD_PRELOAD` | **Userland `LD_PRELOAD` Rootkit Hook:** Compile a shared library (`.so`) that intercepts `readdir()` or `open()` using `dlsym(RTLD_NEXT, ...)` to hide any file starting with `secret_`. | Demonstrates the exact mechanism behind userland rootkits—and prepares you to write detectors for `LD_PRELOAD` hijacking. |
| **Ch. 44, 48–50**<br>Pipes, Shared Memory & `mmap()` | `pipe()`, `dup2()`, shared user/kernel buffers, `mmap()`, `mprotect()` | **Fileless Payload Runner:** Allocate an anonymous memory region with `mmap()`, copy raw x86_64 shellcode (e.g., a harmless exit or write payload) into it, flip permissions with `mprotect(..., PROT_EXEC)`, and execute it via a function pointer. | Directly replicates how fileless malware and in-memory loaders execute payloads without touching disk. |
| **Ch. 56–61**<br>Sockets | TCP/UDP sockets, `socket()`, `bind()`, `connect()`, `epoll()`/`poll()`, raw packets | **Bind/Reverse Shell & Raw Packet Sniffer:** Build a TCP reverse shell redirecting stdin/stdout/stderr over a socket (`dup2()`), plus an `AF_PACKET` raw socket sniffer to inspect Ethernet/IP headers. | Covers Command-and-Control (C2) networking fundamentals and low-level packet inspection. |

---

## Tier 3: Specialized / Reference (Read as Needed)
These chapters provide targeted context for file monitoring and interactive remote shell internals.

| Chapter Group | Key Concepts | Milestone Project to Build in C | Security & Kernel Relevance |
| :--- | :--- | :--- | :--- |
| **Ch. 15, 18–19**<br>File Attributes, Directories & `inotify` | File metadata, directory traversal, `inotify_init()`, `inotify_add_watch()` | **Real-Time File Integrity Monitor (FIM):** Monitor `/etc` and `/tmp` using `inotify` to alert immediately whenever a file is created, modified, or executed. | Core component of host-based intrusion detection systems (HIDS) and EDR file sensors. |
| **Ch. 62 & 64**<br>Terminals & Pseudoterminals | Interactive shells, SSH sessions, `posix_openpt()`, `grantpt()`, `unlockpt()` | **PTY-Backed Remote Shell:** Upgrade your Ch. 56 reverse shell to allocate a pseudoterminal (`/dev/pts/X`) so interactive tools like `vim`, `sudo`, and `ssh` work remotely. | Explains how full interactive shells operate over network sockets and how SSH servers manage terminal sessions. |

---

## What You Can Skip
To save time and transition faster to kernel programming and malware analysis, skip legacy or application-specific topics:

* **System V IPC (Chapters 45–47):** Stick to POSIX IPC (Chapters 51–54) or `mmap()` unless maintaining legacy code.
* **POSIX Message Queues & Semaphores (Chapters 51–54):** Skim the concepts, as kernel concurrency uses its own primitives (`spinlocks`, `mutexes`, `RCU`).
* **Access Control Lists & Extended Attributes (Chapters 16–17):** Look up only if needed later.

---

## Suggested Study & Build Workflow
1. **Compile with strict warnings:** Use `gcc -Wall -Wextra -Werror` on every project to catch memory and type bugs early.
2. **Verify with `strace` and `gdb`:** Run `strace ./your_binary` on every milestone tool to observe and verify the exact kernel system calls being triggered under the hood.
3. **Transition to Kernel Space:** Once you finish Tier 1 and Tier 2—especially the `LD_PRELOAD` hook (Ch. 41–42) and `mmap()` fileless loader (Ch. 50)—move to Loadable Kernel Module (LKM) programming and eBPF, where you will implement and hook the exact syscalls you mastered in user space.
