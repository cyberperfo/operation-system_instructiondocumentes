/**
 * @file linux_futex_stub.c
 * @brief Simulation of Fast Userspace Mutexes (Futex architecture)
 */

#include <stdio.h>
#include <stdbool.h>

// Mocking the Linux kernel system call boundaries
#define FUTEX_WAIT 0
#define FUTEX_WAKE 1

int sys_futex(int *uaddr, int op, int val) {
    // Kernel space implementation details occur here
    return 0;
}

// Low level wrapper simulated
bool atomic_compare_and_swap(int *addr, int old_val, int new_val) {
    if (*addr == old_val) {
        *addr = new_val;
        return true; // Success
    }
    return false;
}

typedef struct {
    int val; // 0 = unlocked, 1 = locked
} futex_mutex_t;

void futex_mutex_lock(futex_mutex_t *m) {
    /* --- THE FAST PATH (Userspace) --- */
    // If lock is free, grab it instantly without switching to kernel mode!
    if (atomic_compare_and_swap(&m->val, 0, 1)) {
        return; 
    }
    
    /* --- THE SLOW PATH (Kernel Space) --- */
    // Collision detected, cascade down into the kernel and suspend the execution thread
    while (!atomic_compare_and_swap(&m->val, 0, 1)) {
        sys_futex(&m->val, FUTEX_WAIT, 1);
    }
}

void futex_mutex_unlock(futex_mutex_t *m) {
    m->val = 0;
    // Wake up one waiting process from the kernel thread wait pool
    sys_futex(&m->val, FUTEX_WAKE, 1);
}