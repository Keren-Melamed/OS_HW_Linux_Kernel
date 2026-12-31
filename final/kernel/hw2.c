#include <linux/linkage.h>
#include <linux/kernel.h>
#include <linux/sched.h>
#include <asm/current.h>
#include <linux/capability.h>
#include <linux/errno.h>
#include <linux/rcupdate.h>
#include <linux/rculist.h>
#include <linux/list.h>
#include <linux/pid.h>
#include <linux/cred.h>
#include <linux/uidgid.h>


asmlinkage long sys_hello(void) {
	printk("Hello, World!\n");
	return 0;
}

asmlinkage long sys_set_rank(pid_t pid, int rank){
	if (pid < 0 || rank < 0 || rank > 3){
			return -EINVAL;
	}
	struct task_struct *task = (pid == 0) ? current : pid_task(find_vpid(pid), PIDTYPE_PID);
	if (task == NULL){
			return -ESRCH;
	}
	if (uid_eq(current_euid(), GLOBAL_ROOT_UID) ||
	(current == task && current->rank >= rank) ||
	(current == task->real_parent && task->rank <= current->rank && rank <= current->rank)){
			task->rank = rank;
			return 0;
	}
	return -EPERM;
}

static struct task_struct* get_target_task(pid_t pid)
{
    if (pid == 0) {
        return current;
    }
    return find_task_by_vpid(pid);
}

long get_rank(struct task_struct *curr){
	return (long)curr->rank;
}

asmlinkage long sys_get_rank(pid_t pid){
	if(pid <0){
		return -EINVAL;
	}
	
	struct task_struct* proc = get_target_task(pid);
	if(!proc){
		return -ESRCH;
	}
	return get_rank(proc);
	
}

static long count_subtree_iter(struct task_struct *root, int min_rank)
{
    struct task_struct *curr = root;
    long count = 0;
	while (curr) {
        if (curr->exit_state == 0 && get_rank(curr) >= min_rank) {
            count++;
        }

        if (!list_empty(&curr->children)) {
            curr = list_first_entry(&curr->children, struct task_struct, sibling);
        } else {
            while (curr != root && curr->sibling.next == &curr->parent->children) {
                curr = curr->parent;
            }
            if (curr == root) {
                break;
            }
            curr = list_next_entry(curr, sibling);
        }
    }

    return count;
	
}

asmlinkage long sys_count_subtree_rank(pid_t pid, int min_rank){
	if(pid <0 || min_rank<0 ||min_rank >3){
		return -EINVAL;
	}
	
	struct task_struct *target = get_target_task(pid);
	if(!target){
		return -ESRCH;
	}
	
	return count_subtree_iter(target, min_rank);
}


asmlinkage long sys_get_nearest_superior(void){
	int rank = get_rank(current);
	struct task_struct *curr = current->parent;
	
	if(current->pid ==1){
		return -ESRCH;
	}

	while(curr-> pid != 1 && curr != curr->parent){
		if(get_rank(curr) > rank){
			return curr->pid;
		}
		curr = curr->parent;
	}
	
	if(curr->pid == 1 && get_rank(curr) > rank){
		return 1;
	}
	
	return -ESRCH;
}


