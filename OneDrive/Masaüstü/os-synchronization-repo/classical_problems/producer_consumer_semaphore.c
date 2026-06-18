/**
 * @file producer_consumer_semaphore.c
 * @brief Optimized Ring Buffer with POSIX Semaphores and Bitwise Wrap-around
 */

#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define N 16 // Must be 2^i for bitwise masking

int buffer[N];
int in = 0, out = 0;

pthread_mutex_t lock_m = PTHREAD_MUTEX_INITIALIZER;
sem_countsem, spacesem; // countsem init to 0, spacesem init to N

void* enqueue(void* val) {
    long item = (long)val;
    
    sem_wait(&spacesem); // Wait until there is space
    pthread_mutex_lock(&lock_m);
    
    // Bitwise mask '& (N-1)' replaces expensive '% N' wrap around
    buffer[in & (N-1)] = item;
    printf("Enqueue item: %ld at index: %d\n", item, in & (N-1));
    in++;
    
    pthread_mutex_unlock(&lock_m);
    sem_post(&countsem); // Signal item availability
    
    return NULL;
}

int main() {
    sem_init(&countsem, 0, 0);
    sem_init(&spacesem, 0, N);
    
    pthread_t t[3];
    pthread_create(&t[0], NULL, enqueue, (void*)42);
    pthread_create(&t[1], NULL, enqueue, (void*)99);
    pthread_create(&t[2], NULL, enqueue, (void*)77);
    
    pthread_join(t[0], NULL);
    pthread_join(t[1], NULL);
    pthread_join(t[2], NULL);
    
    sem_destroy(&countsem);
    sem_destroy(&spacesem);
    return 0;
}