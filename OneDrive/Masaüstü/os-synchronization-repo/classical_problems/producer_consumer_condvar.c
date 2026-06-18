/**
 * @file producer_consumer_condvar.c
 * @brief Thread-safe Bounded Buffer using Mutex and Double Condition Variables (Monitor)
 */

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define BUFFER_SIZE 5

int buffer[BUFFER_SIZE];
int count = 0;
int in = 0;
int out = 0;

pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t notempty = PTHREAD_COND_INITIALIZER;
pthread_cond_t notfull = PTHREAD_COND_INITIALIZER;

void* producer(void* ptr) {
    for(int i = 0; i < 10; i++) {
        pthread_mutex_lock(&m);
        
        // Spurious wakeup koruması için daima 'while' döngüsü
        while (count >= BUFFER_SIZE) {
            pthread_cond_wait(&notfull, &m);
        }
        
        buffer[in] = rand() % 100;
        printf("Produced item: %d at slot %d\n", buffer[in], in);
        in = (in + 1) % BUFFER_SIZE;
        count++;
        
        pthread_cond_signal(&notempty); // Tüketiciyi uyandır
        pthread_mutex_unlock(&m);
        usleep(50000);
    }
    return NULL;
}

void* consumer(void* ptr) {
    for(int i = 0; i < 10; i++) {
        pthread_mutex_lock(&m);
        
        while (count == 0) {
            pthread_cond_wait(&notempty, &m);
        }
        
        int item = buffer[out];
        printf("Consumed item: %d from slot %d\n", item, out);
        out = (out + 1) % BUFFER_SIZE;
        count--;
        
        pthread_cond_signal(&notfull); // Üreticiyi uyandır
        pthread_mutex_unlock(&m);
        usleep(80000);
    }
    return NULL;
}

int main() {
    pthread_t prod_t, cons_t;
    pthread_create(&prod_t, NULL, producer, NULL);
    pthread_create(&cons_t, NULL, consumer, NULL);
    pthread_join(prod_t, NULL);
    pthread_join(cons_t, NULL);
    return 0;
}