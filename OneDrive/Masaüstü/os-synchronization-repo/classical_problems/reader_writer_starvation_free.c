/**
 * @file reader_writer_starvation_free.c
 * @brief Starvation-Free Reader-Writer Solution using Intent Registration
 */

#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

int reading_count = 0;
int writing_count = 0;
int waiting_writers = 0; // The "holding pen" registry counter

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cv = PTHREAD_COND_INITIALIZER;

void* writer_thread(void* arg) {
    pthread_mutex_lock(&mutex);
    waiting_writers++; // Register intent to write
    
    while (reading_count > 0 || writing_count > 0) {
        pthread_cond_wait(&cv, &mutex);
    }
    writing_count++;
    pthread_mutex_unlock(&mutex);

    /* --- CRITICAL SECTION: WRITE --- */
    printf("Writer is mutating the shared core data structure exclusivly.\n");
    usleep(100000);

    pthread_mutex_lock(&mutex);
    writing_count--;
    waiting_writers--; // Clear intent
    pthread_cond_broadcast(&cv); // Wake up blocked readers in holding pen
    pthread_mutex_unlock(&mutex);
    return NULL;
}

void* reader_thread(void* arg) {
    pthread_mutex_lock(&mutex);
    // CRITICAL BARRIER: Future readers wait if a writer has registered intent!
    while (waiting_writers > 0 || writing_count > 0) {
        pthread_cond_wait(&cv, &mutex);
    }
    reading_count++;
    pthread_mutex_unlock(&mutex);

    /* --- CRITICAL SECTION: READ --- */
    printf("Reader is reading snapshot. Concurrent readers active: %d\n", reading_count);
    usleep(50000);

    pthread_mutex_lock(&mutex);
    reading_count--;
    if (reading_count == 0) {
        pthread_cond_signal(&cv); // Wake up the starved writer
    }
    pthread_mutex_unlock(&mutex);
    return NULL;
}

int main() {
    pthread_t r1, r2, w1;
    pthread_create(&r1, NULL, reader_thread, NULL);
    pthread_create(&w1, NULL, writer_thread, NULL); // Will intercept future readers
    pthread_create(&r2, NULL, reader_thread, NULL);
    
    pthread_join(r1, NULL);
    pthread_join(w1, NULL);
    pthread_join(r2, NULL);
    return 0;
}