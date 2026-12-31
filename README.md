# Linux Kernel Modifications – Custom System Calls

Custom modifications to the **Linux `4.15.18-custom`** kernel developed for the **Operating Systems (`02340123`)** course at the Technion – Israel Institute of Technology.

This repository covers kernel-level process management, system call implementation, and PCB (`task_struct`) modifications.

## Features & Custom System Calls

### Process-Tree Rank Management
- **`sys_get_rank`**: Retrieves the rank of the specified process from its PCB (`task_struct`).
- **`sys_count_subtree_rank`**: Iteratively traverses the process subtree and aggregates ranks across descendant processes.
- **`sys_get_nearest_superior`**: Walks up the process tree to locate the nearest ancestor satisfying the rank criteria.

### System Call Ban Controls
- **`sys_set_ban`**: Configures process-level system call ban flags.
- **`sys_check_ban`**: Checks whether a target system call is restricted for the current process, enforcing error precedence.

## Environment
- **OS:** Ubuntu 18.04 (UTM Virtual Machine)
- **Kernel:** Linux `4.15.18-custom`
- **Language:** C

## Build & Install (Summary)
```bash
make -j $(nproc) bzImage
make -j $(nproc)
sudo make modules_install
sudo cp -f arch/x86/boot/bzImage /boot/vmlinuz-4.15.18-custom# OS_HW_Linux_Kernel


## Academic Note
Implemented as part of the Operating Systems (02340123) coursework at the Technion – Israel Institute of Technology.
