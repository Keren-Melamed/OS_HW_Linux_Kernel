# OS_HW_Linux_Kernel

Linux 4.15.18 Kernel Modifications: Process-Tree Ranks & Syscall Ban Controls

Implementation of custom Linux kernel system calls and process-level security controls on Linux 4.15.18, developed as part of the Operating Systems (234123) course at the Technion – Israel Institute of Technology.

Overview

This project extends the Linux 4.15.18 kernel with two core capabilities:

Process-Tree Rank Hierarchy: Adds process metadata and traversal syscalls to query hierarchical rank relationships across parent/child process trees.

Process-Level Syscall Ban Flags: Implements kernel-level restrictions that allow banning specific system calls per process.

Implemented System Calls

Process-Tree Rank Queries

sys_get_rank: Retrieves the rank of a given process.

sys_count_subtree_rank: Computes the aggregate rank across a process's descendant subtree.

sys_get_nearest_superior: Traverses upward through the process tree to locate the nearest ancestor (superior) matching the rank condition.

Syscall Access Controls

Added process-level syscall ban flags inside task_struct to track and enforce restricted system calls on a per-process basis.

Environment

Kernel Version: Linux 4.15.18

OS / Toolchain: Ubuntu 18.04 LTS, GCC, Make

Language: C

Academic Note

Developed for Operating Systems (234123) at the Technion – Israel Institute of Technology.
