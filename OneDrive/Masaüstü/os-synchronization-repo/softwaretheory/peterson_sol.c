/**
 * @file peterson_sol.c
 * @brief Pure Software Synchronization for 2 Processes
 */

#include <stdio.h>
#include <stdbool.h>
#include <pthread.h>
#include <unistd.h>

volatile bool flag[2] = {false, false}; 
volatile int turn = 0;                  
int shared_counter = 0;

void* process_zero(void* arg) {
    for(int i = 0; i < 5; i++) {
        /* ENTRY SECTION */
        flag[0] = true;     
        turn = 1;           
        while (flag[1] && turn == 1) { /* spin-wait */ }

        /* CRITICAL SECTION */
        shared_counter++;
        printf("[P0] Incremented counter to: %d\n", shared_counter);
        usleep(100000);

        /* EXIT SECTION */
        flag[0] = false;    
        
        /* REMAINDER SECTION */
    }
    return NULL;
}

void* process_one(void* arg) {
    for(int i = 0; i < 5; i++) {
        /* ENTRY SECTION */
        flag[1] = true;     
        turn = 0;           
        while (flag[0] && turn == 0) { /* spin-wait */ }

        /* CRITICAL SECTION */
        shared_counter++;
        printf("[P1] Incremented counter to: %d\n", shared_counter);
        usleep(100000);

        /* EXIT SECTION */
        flag[1] = false;    
    }
    return NULL;
}

int main() {
    pthread_t t1, t2;
    pthread_create(&t1, NULL, process_zero, NULL);
    pthread_create(&t2, NULL, process_one, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    printf("Final Counter Value: %d\n", shared_counter);
    return 0;
}