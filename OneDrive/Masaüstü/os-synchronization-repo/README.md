# İşletim Sistemleri Eşzamanlılık ve Senkronizasyon Havuzu

Bu repo, modern işletim sistemi çekirdeklerinde (Kernel) ve alt seviye sistem programlamada donanımsal yarış durumlarını (Race Conditions) ve kilitlenme (Deadlock/Livelock) krizlerini aşmak için kullanılan tüm senkronizasyon primitiflerinin derlenebilir kaynak kodlarını barındırır.

## Katman Hiyerarşisi ve Teorik Temeller

1. **Hardware (`/hardware`):** x86_64 mimarisinde atomik operasyonları (`XCHG`) assembly düzeyinde yöneterek önbellek tutarsızlıklarını engeller.
2. **Software Theory (`/software_theory`):** Peterson algoritması ile saf yazılımsal sınırları ve donanım reordering engellerini teorileştirir.
3. **Classical Problems (`/classical_problems`):** Üretici-Tüketici ile Yazıcı Açlığı (Starvation) içermeyen Okuyucu-Yazıcı çözümlerini Monitor ve Semafor kalıplarıyla içerir.
4. **Kernel Space (`/kernel_space`):** Linux `Futex` mimarisi (Fast Path/Slow Path) ve kısıtlı kesme kapatma metotlarını simüle eder.

### Derleme Notları
Assembly ve C dosyalarını GCC ile bağlamak için şu komut şablonunu kullanabilirsiniz:
```bash
gcc -O2 software_theory/peterson_sol.c -lpthread -o peterson
gcc -O2 hardware/hardware_spinlocks.s classical_problems/producer_consumer_semaphore.c -lpthread -o semaphore_buffer