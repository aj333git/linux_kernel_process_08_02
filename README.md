# Linux Kernel Module: Current Task Context Inspector

## Overview

This project demonstrates how the Linux kernel tracks the **currently executing process** using the `current` pointer.

It provides insights into:
- Process identity (PID, name, parent)
- Execution context (process, interrupt, atomic)
- Credentials (UID, EUID)
- CPU and scheduling state
- Kernel memory structures (`task_struct`, stack)

This module is designed as a **beginner-friendly debugging and learning tool** for understanding kernel execution flow.

---

## Key Concepts

### `current` Pointer

- `current` is a macro that returns the `task_struct` of the **currently running process**
- It is architecture-specific and extremely fast (no lookup required)

---

### Execution Contexts

| Context | Description |
|--------|------------|
| Process Context | Normal execution (can sleep) |
| Interrupt Context | Interrupt handler (cannot sleep) |
| Atomic Context | Restricted execution (no blocking operations) |

---

### task_struct

Core structure representing a process in the kernel.

Contains:
- PID, TGID
- Process name
- State
- Parent process
- Scheduling info
- Memory pointers

---

## Features

- Detects execution context:
  - Process / Interrupt / Atomic
- Prints process details:
  - Name, PID, TGID
- Displays credentials:
  - UID, EUID
- Shows parent process info
- Displays task state
- Shows CPU and preemption info
- Prints kernel memory addresses:
  - `task_struct`
  - Kernel stack
- Works during:
  - Module load
  - Module unload

---

## Code Behavior

### Entry Point

```c
static int __init current_demo_init(void)
{
    show_ctx("module init");
    return 0;
}
```

- Runs when module is inserted
- Prints full process context

---

### Exit Point

```c
static void __exit current_demo_exit(void)
{
    show_ctx("module exit");
}
```

- Runs when module is removed

---

### Context Detection

```c
if (in_interrupt())
```

- Detects interrupt context

```c
if (in_atomic())
```

- Detects atomic (non-sleepable) context

---

### Process Info

```c
current->comm
task_pid_nr(current)
task_tgid_nr(current)
```

---

### Credentials

```c
current_uid()
current_euid()
```

Converted using:

```c
from_kuid(&init_user_ns, ...)
```

---

### Scheduling Info

```c
smp_processor_id()
preempt_count()
```

---

### Memory Info

```c
current
current->stack
```

---

## Build Instructions

### Compile

```bash
make
```

---

### Sign Module (Secure Boot)

```bash
sudo /usr/src/linux-headers-$(uname -r)/scripts/sign-file sha256 \
~/kernel_keys/MOK.key ~/kernel_keys/MOK.crt lkp_current_ctx.ko
```

---

## Usage

### Load Module

```bash
sudo insmod lkp_current_ctx.ko
```

---

### View Kernel Logs

```bash
dmesg | tail -10
```

---

### Live Logs (Recommended)

```bash
sudo dmesg -w
```

---

### Check Module Loaded

```bash
lsmod | grep current_ctx
```

---

### Remove Module

```bash
sudo rmmod lkp_current_ctx
```

---

## Debugging and Exploration

### Kernel Symbols

```bash
cat /proc/kallsyms | grep current
cat /proc/kallsyms | grep lkp_current_ctx
```

---

## Profiling with trace-cmd

### Record Scheduler Events

```bash
sudo trace-cmd record -e sched_switch
```

---

### Record for Limited Time

```bash
sudo timeout 2 trace-cmd record -e sched_switch
```

- Records silently into:
  ```
  trace.dat
  ```

---

### Verify File

```bash
ls -l trace.dat
```

---

### View Trace

```bash
sudo trace-cmd report
```

---

### Summary

- `trace-cmd record` → capture events → file (`trace.dat`)
- `trace-cmd report` → display events → terminal

---

## Sample Output

```
==== module init ====
Context       : Process context
Process name  : insmod
PID           : 1234
TGID          : 1234
UID           : 1000
EUID          : 0
Parent        : bash (PID: 1200)
State         : R
CPU           : 2
Preempt count : 0
task_struct   : 0xffff...
kernel stack  : 0xffff...
========================
```

---

## Learning Outcomes

This module helps students understand:

- How the kernel tracks the current process
- Execution contexts in kernel space
- Structure and role of `task_struct`
- Credential management in kernel
- CPU scheduling basics
- Kernel memory layout (task_struct, stack)
- Debugging using `dmesg` and `trace-cmd`

---

## Notes

- Safe and read-only inspection
- Ideal for beginners in kernel development
- Helps bridge theory and real kernel behavior

---

## Future Enhancements

- Hook into scheduler (`sched_switch`)
- Show live context switches
- Add `/proc` or `/sys` interface
- Convert into a full debugging toolkit
- Integrate with tracing frameworks (ftrace, perf)


