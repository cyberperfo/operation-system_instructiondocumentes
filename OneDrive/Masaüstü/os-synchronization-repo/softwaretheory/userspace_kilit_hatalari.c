/**
 * @file userspace_kilit_hatalari.c
 * @brief Demonstrating Logical Flaws in Naive Lock Schemes
 */

#include <stdio.h>
#include <stdbool.h>
#include <pthread.h>

// --- TUZAK 1: Kontrol ve Atamanın Atomik Olmaması (Try-2 Çöküşü) ---
volatile int naive_flag = 0;

void buggy_lock() {
    // HATA: İki thread aynı anda burayı 0 görüp döngüden çıkabilir!
    while (naive_flag == 1); 
    // Tam bu esnada context switch olursa karşılıklı dışlama çöker
    naive_flag = 1;         
}

void buggy_unlock() {
    naive_flag = 0;
}

// --- TUZAK 2: Kısırlık Döngüsü Paradoksu (Try-2'yi Düzeltme Denemesi) ---
pthread_mutex_t backup_mutex = PTHREAD_MUTEX_INITIALIZER;
volatile int protected_flag = 0;

void circular_dependency_lock() {
    // PARADOKS: Kilit mekanizması yazma amacımız zaten ham mutex'ten kurtulmakken
    // bayrağı korumak için içeriye tekrar pthread_mutex koymak lojik kısır döngüdür.
    pthread_mutex_lock(&backup_mutex);
    while (protected_flag == 1);
    protected_flag = 1;
    pthread_mutex_unlock(&backup_mutex);
}

int main() {
    printf("Senkronizasyon lojik hataları modülü yüklendi.\n");
    return 0;
}