#include <sys/mman.h>
#include <sys/types.h>

/**
 * @brief Dosyayı veya anonim bir bölgeyi sürecin sanal adres alanına haritalar.
 * @param addr Haritalamanın başlaması istenen sanal adres (Genelde NULL verilir, OS seçer).
 * @param len  Haritalanacak bölgenin bayt cinsinden uzunluğu.
 * @param prot Erişim koruma bayrakları (PROT_READ, PROT_WRITE, PROT_EXEC, PROT_NONE).
 * @param flags Haritalama öznitelikleri (MAP_SHARED, MAP_PRIVATE, MAP_ANONYMOUS/MAP_ANON).
 * @param fd   Haritalanacak dosyanın dosya tanımlayıcısı (Anonymous için -1 verilir).
 * @param offset Dosya içindeki kayma miktarı (Sayfa boyutunun katı olmalıdır).
 * @return Başarılı ise haritalanan alanın başlangıç sanal adresini döner, hata durumunda MAP_FAILED döner.
 */
void *mmap(void *addr, size_t len, int prot, int flags, int fd, off_t offset);

/**
 * @brief Haritalanan bellek bölgesindeki değişiklikleri diskteki dosyaya (backing store) senkronize eder.
 * @param flags MS_ASYNC (arka planda), MS_SYNC (anında yazma bekler) veya MS_INVALIDATE.
 */
int msync(void *addr, size_t len, int flags);

/**
 * @brief Belirtilen sanal bellek haritalamasını kaldırır.
 */
int munmap(void *addr, size_t len);

/**
 * @brief Belirtilen sanal sayfaların erişim izinlerini (RWX) dinamik olarak değiştirir.
 */
int mprotect(void *addr, size_t len, int prot);

/**
 * @brief Sayfaların hangilerinin o an fiziksel RAM'de (resident) olduğunu sorgular.
 * @param vec Her sayfa için 1 veya 0 değerini alan çıktı karakter dizisi/vektörü.
 */
int mincore(void *addr, size_t len, unsigned char *vec);