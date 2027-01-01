# Linux Kernel Programming (2nd Edition) Roadmap
**Focus:** Kernel Internals, LKM Development, Device Drivers, EDR/Rootkit Mechanics & Malware Analysis

Unlike *The Linux Programming Interface* (where you invoke system calls from user space), this book teaches you how to write code that executes **inside** the kernel. Focus heavily on Parts 1, 2, and 3—skipping deep kernel build minutiae where possible—so you can build functional kernel modules, rootkit detectors, and custom drivers.

---

## Tier 1: Mandatory Core (Environment & LKM Foundations)
These chapters get your isolated VM lab running and teach you how to write, compile, and safely load your first kernel code.

| Chapter Group | Key Concepts | Milestone Project to Build in Kernel C | Security & Kernel Relevance |
| :--- | :--- | :--- | :--- |
| **Ch. 1–2**<br>Workspace & Building the Kernel | Kernel source tree layout, `.config`, `menuconfig`, building/booting a custom kernel in a VM | **Custom Debug Kernel Lab:** Configure and boot a custom kernel in QEMU/VirtualBox with `CONFIG_KPROBES`, `CONFIG_FTRACE`, and `CONFIG_DEBUG_INFO` enabled. | Malware analysts and kernel developers rely on custom debug-enabled VMs to trace rootkits and survive kernel panics safely. |
| **Ch. 3**<br>Writing Your First LKM (Part 1) | `module_init()`, `module_exit()`, `printk()` / `pr_info()`, `kbuild` Makefiles, `insmod`/`rmmod`, `dmesg` | **Kernel Telemetry Logger:** Build an LKM that logs the kernel version, current CPU core (`smp_processor_id()`), and timestamp on load/unload. | The foundational skeleton for every kernel-mode rootkit, EDR sensor, and custom driver. |
| **Ch. 4**<br>Writing Your First LKM (Part 2) | Module parameters (`module_param`), `EXPORT_SYMBOL`, kernel taint flags, `modinfo`, stack limits | **Configurable Stealth Watchdog:** Write an LKM accepting a target PID via `module_param` that checks whether `find_get_pid()` resolves it inside kernel space. | Shows how kernel modules inspect live kernel data structures directly—bypassing user-space `/proc` manipulation. |
| **Ch. 5**<br>Kernel Internals Essentials | Kernel vs. user space, `current` macro (`struct task_struct`), process context vs. atomic/interrupt context | **Kernel Process Tree Walker:** Write an LKM that uses `for_each_process(p)` and the `current` pointer to dump every running task's PID, TGID, UID, and `comm` name to `dmesg`. | Directly counters DKOM (Direct Kernel Object Manipulation) rootkits that unlink processes from `/proc` while leaving them in the task list. |

---

## Tier 2: High Priority (Memory, Scheduling & Synchronization)
Kernel bugs in memory management or locking cause immediate kernel panics or privilege escalation vulnerabilities. Master these before writing drivers or hooks.

| Chapter Group | Key Concepts | Milestone Project to Build in Kernel C | Security & Kernel Relevance |
| :--- | :--- | :--- | :--- |
| **Ch. 6–7**<br>Kernel Memory Management | Page allocator (`alloc_pages`), `kmalloc()`, `vmalloc()`, `kzalloc()`, `GFP_KERNEL` vs. `GFP_ATOMIC` | **Kernel Memory & Credential Dumper:** Allocate a kernel buffer with `kzalloc()`, safely copy process credential structs (`struct cred` UID/EUID/capabilities) into it, and free it cleanly without leaks. | Understanding `struct cred` in kernel memory is the exact foundation of kernel privilege escalation exploits (`commit_creds(prepare_kernel_cred(0))`). |
| **Ch. 8**<br>Slab Allocator & OOM | Slab/SLUB caches (`kmem_cache_create()`), object caching, memory leaks (`kmemleak`) | **Custom Event Cache:** Create a dedicated SLUB cache to store simulated process-creation audit events in kernel memory. | EDR kernel sensors use custom slab caches for high-speed, low-overhead event buffering; heap feng shui exploits also target SLUB caches. |
| **Ch. 9**<br>CPU Scheduling | Completely Fair Scheduler (CFS)/EEVDF, scheduling policies, `schedule()`, kernel threads (`kthread_run`) | **Kernel Background Integrity Thread:** Spawn a `kthread` that wakes up every 10 seconds to verify if any running process unexpectedly gained `uid == 0`. | Teaches how persistent kernel threads operate—used both by legitimate EDR watchdogs and kernel-mode rootkits. |
| **Ch. 11–12**<br>Kernel Synchronization | Mutexes, spinlocks (`spin_lock_irqsave`), atomic variables (`atomic_t`), Read-Copy-Update (RCU) | **RCU-Protected Process Allowlist:** Build a thread-safe module storing protected PIDs in an RCU-protected linked list (`list_head`) so multiple CPUs can read it lock-free. | Navigating kernel linked lists (`struct list_head`) safely with RCU is required to traverse loaded modules (`THIS_MODULE->list`) and detect hidden rootkits. |

---

## Tier 3: Specialized / Practical Interfaces (Drivers & Security Hooks)
Once you understand kernel memory and locking, build interfaces that let your user-space C tools communicate with your kernel modules.

| Chapter Group | Key Concepts | Milestone Project to Build in Kernel C | Security & Kernel Relevance |
| :--- | :--- | :--- | :--- |
| **Ch. 10 & 13**<br>User-Kernel Communication & Character Drivers | `copy_to_user()`, `copy_from_user()`, `miscdevice`, `/proc`, `sysfs`, `ioctl()` | **EDR Control Device (`/dev/edr_ctl`):** Build a `misc` character driver supporting `ioctl()` commands so a user-space C program can query hidden PIDs or toggle monitoring modes. | Replicates the exact architecture of real-world EDR agents (user-space daemon talking to a kernel driver via `ioctl`) and rootkit C2 interfaces. |
| **Post-Book Capstone**<br>Hooking & Integrity Detection | `kprobes`, `ftrace`, `kallsyms_lookup_name`, `THIS_MODULE` list inspection | **LKM Rootkit & Syscall Hook Detector:** Combine Ch. 5, 11, and 13 to write an LKM that scans loaded modules, checks for hidden LKMs removed from `lsmod`, and exposes alerts via `/dev/edr_ctl`. | Bridges your LPI user-space skills and *Linux Kernel Programming* knowledge into a portfolio-ready endpoint security project. |

---

## What You Can Skip or Skim
* **Deep Cross-Compilation & Embedded Board Flashing (parts of Ch. 2):** Skim unless you are targeting ARM/embedded boards right now; stick to x86_64 VM builds for faster iteration.
* **Legacy Kernel Synchronization Primitives (semaphores/rwlocks in Ch. 11):** Focus primarily on **mutexes**, **spinlocks**, **atomics**, and **RCU**, as those dominate modern 6.x/7.x kernels.

---

## Suggested Study & Build Workflow
1. **Never test on your bare-metal host:** Run everything inside a QEMU or VirtualBox VM with snapshots enabled so a single `NULL` pointer dereference doesn't cost you work.
2. **Use `printk` + `dmesg -w`:** Keep a terminal split open running `sudo dmesg -wH` while loading/unloading modules to watch kernel logs in real time.
3. **Pair with your LPI projects:** Connect your LPI **Ch. 5 `ioctl()` tool** and **Ch. 12 `ps` scanner** directly to your **Ch. 13 `miscdevice` driver** so your user-space C code and kernel-space C code talk to each other.
