#-------------------------------------------------------------------------
# @file hardware_spinlocks.s
# @brief x86-64 Assembly Implementation of Atomic Test-And-Set using XCHG
#-------------------------------------------------------------------------

.global test_and_set

.text

# int test_and_set(volatile int *lock);
# Inputs:  rdi = pointer to the lock variable
# Outputs: eax = old value of the lock (0 if free, 1 if busy)
test_and_set:
    movl $1, %eax           # eax = 1 (BUSY state intent)
    xchgl %eax, (%rdi)      # ATOMIC EXCHANGE: Swap eax with memory at [rdi]
                            # implicitly invokes the LOCK prefix on x86 bus
    ret                     # Returns old value (0 means success, 1 means collision)