/**
 * @file kernel_locks_simulation.c
 * @brief Simulation of Kernel Space Lock Acquisition and Interleaving Controls
 */

#include <stdio.h>
#include <stdbool.h>

#define FREE 0
#define BUSY 1

void cli_disable_interrupts() { /* Low level x86 assembly mock */ }
void sti_enable_interrupts()  { /* Low level x86 assembly mock */ }
void yield_cpu_to_scheduler() { /* invoke context switch */ }

typedef struct {
    int state;
    int waiter_count;
} kernel_lock_t;

void acquire_kernel_lock(kernel_lock_t *lock) {
    // Lock the dispatcher window to build a multi-instruction atomic operation
    cli_disable_interrupts(); 
    
    if (lock->state == BUSY) {
        lock->waiter_count++;
        // Thread yields CPU with interrupts disabled.
        // Next thread's exit block will implicitly re-enable hardware interrupts.
        yield_cpu_to_scheduler(); 
    } else {
        lock->state = BUSY;
    }
    
    sti_enable_interrupts(); 
}

void release_kernel_lock(kernel_lock_t *lock) {
    cli_disable_interrupts();
    lock->state = FREE;
    sti_enable_interrupts();
}